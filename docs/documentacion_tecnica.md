## Arquitectura

El proyecto tiene tres ejecutables. El cliente usa SDL para recibir eventos, enviar solicitudes y dibujar el estado
recibido. El servidor mantiene el estado de cada partida y decide el resultado de las acciones. El editor permite
modificar escenarios y exportar un mundo JSON que el servidor carga al iniciar la partida. La
carpeta [common](../common) contiene el protocolo, los mensajes y los tipos que comparten los ejecutables.

## Protocolo

----

### Clases principales

En primer lugar mencionaremos las clases que fueron provistas por la cátedra:

- [Queue](../common/libs/queue.h) Implementacion de una cola con métodos bloqueantes y no bloqueantes para manejo de
  mensajes.
- [Socket](../common/libs/socket.h) Implementación de un socket para comunicación bloqueante entre procesos.
- [Resolver](../common/libs/resolver.h) Helper para la resolucion de hostnames y servnames.
- [Thread](../common/libs/thread.h) Implementación de un thread ( que descripcion de mierda)

> mencionar acá el tema de los derechos.

El resto de clases fueron implementadas por los integrantes del equipo para su utilización en el trabajo practico:

- [Protocol](../common/protocol.h) funciona como abstracción del socket ofreciendo una interfaz para el envío y
  recepción de información directa, como la lectura de enteros y strings, como tambien de mensajes a través del `Parser`
  que almacena como atributo privado.
- [Receiver](../common/receiver.h) recibe mensajes de la conexión en un hilo dedicado a través de
  Protocol. Entrega cada mensaje a un manejador si está configurado o intenta colocarlo en la cola de recepción
- [Sender](../common/sender.h) envía mensajes por la conexión en un hilo dedicado. Extrae los mensajes de la cola de
  envío y los transmite a través de Protocol.
- [Acceptor](../server/acceptor.cpp) acepta conexiones y crea un [ClientHandler](../server/client_handler.cpp) para cada
  socket. Cada handler inicia un hilo receptor y un hilo emisor. Tiene
  un [AcceptorProtocol](../server/acceptor_protocol.h) para abstraer el socket y la aceptación de clientes.
- [GameMonitor](../server/game_monitor.cpp) coordina la creación y el ingreso a partidas, aplica el límite de jugadores
  y consulta el registro persistente. Serializa estas operaciones con un mutex. Al ingresar, reutiliza el hilo de la
  partida activa o construye y arranca una instancia de `Party` si hace falta.

La comunicación del protocolo se da a través de un socket TCP. El flujo de la conexión de un cliente se puede ver como:

```mermaid
sequenceDiagram
    participant C as Cliente
    participant A as Acceptor
    participant AP as AcceptorProtocol
    participant L as Socket de escucha
    participant H as ClientHandler
    participant R as Receiver
    participant S as Sender

    A->>AP: accept_client()
    AP->>L: accept()
    Note over AP,L: accept() espera una conexión entrante
    C->>L: Abrir conexión TCP
    L-->>AP: Devolver socket conectado al cliente
    AP-->>A: Devolver Protocol con el socket y RequestParser
    A->>H: Crear ClientHandler con el Protocol
    Note over H: Estado inicial LobbyState
    A->>H: launch()
    H->>R: start()
    H->>S: start()
```

Al inicializar el servidor, se crea un socket para recibir y se envía al Acceptor quien corre en su propio hilo. La
conexión es captada por `AcceptorProtocol` que se encuentra bloqueado en
el `acceptor.accept()` una vez se libera al recibir una conexión, devuelve el _protocolo del servidor_ que será usado
para crear un `ClientHandler`, la representación del cliente en el servidor. Tras aceptar la conexión, `Acceptor::reap`
limpia los clientes que ya terminaron y joinea sus hilos. por ultimo antes de volver a escuchar conexiones llama a
`ClientHandler::launch()` que se encarga de lanzar los hilos sender y receiver para cada cliente.

El ClientHandler se maneja con una _máquina de estados_ mejor llamado, **Patron State** donde expone un método que
handlea
la request recibida pero este delega a su **estado actual**, definido por un atributo privado llamado state. En este
caso contamos con dos estados que heredan de [State](../server/states/state.h) que fuerza a sus subclases a implementar
`virtual std::unique_ptr<State> handleRequest(std::shared_ptr<IRequest> req)`. En el servidor se utilizan dos estados:

- [LobbyState](../server/states/lobby_state.h): cuenta con su propio visitor (ver más adelante), una referencia a
  GameMonitor, quien gestiona todos los métodos referidos a unirse o crear una partida, y una sender queue.Su único
  método
  llama al accept que todas las requests implementan pasandole el visitor que tiene que usar . El LobbyVisitor tiene
  además un campo que se inicializa como nullptr que es el _party_queue_. Luego de cada request se evalúa si este valor
  cambió en cuyo caso se cambia de estado.
- [PartyState](../server/states/party_state.h): Almacena tanto la cola de partida  (cliente->servidor) como la de sender
  (servidor->cliente). Con la misma filosofía, si se ejecuta alguna request que requiera volver al lobby, este estado
  devuelve el proximo estado al que debería cambiarse. En este caso, si se sale de la partida, hay que volver a un
  estado
  de lobby.

Una vez establecida la conexion con una partida, las requests se manejan con el **patrón visitor**. Cada request delega
su manejo al visitor que le corresponda. Los unicos mensajes que son handleados por el LobbyVisitor son aquellos
referidos a crear y unirse a una partida, solicitar los mapas y modificar la apariencia de nuestro personaje. El resto
son handleadas por PartyState.

Asi, un flujo de conectar a una partida y enviar un mensaje se verían de la siguiente manera:

```mermaid
sequenceDiagram
    participant C as Cliente
    participant R as Receiver
    participant H as ClientHandler
    participant L as LobbyState
    participant CR as CreateRequest
    participant LV as LobbyVisitor
    participant GM as GameMonitor
    participant PS as PartyState
    participant Q as Cola de la partida
    participant P as Party
    participant MR as SendMessageRequest
    participant PV as PartyVisitor

    C->>R: CREATE por TCP
    Note over R: Protocol decodifica CreateRequest
    R->>H: handle(CreateRequest)
    H->>L: handleRequest(CreateRequest)
    L->>CR: accept(LobbyVisitor)
    CR->>LV: visit(CreateRequest)
    LV->>GM: create_party(...)
    GM->>P: Crear y arrancar la partida
    GM-->>LV: Devolver la cola de la partida
    L->>LV: getParty()
    LV-->>L: Devolver la cola de la partida
    L->>PS: Construir con la cola de la partida
    L-->>H: Devolver PartyState
    Note over H,PS: ClientHandler reemplaza LobbyState por PartyState

    C->>R: SEND_MESSAGE por TCP
    Note over R: Protocol decodifica SendMessageRequest
    R->>H: handle(SendMessageRequest)
    H->>PS: handleRequest(SendMessageRequest)
    PS->>Q: push(SendMessageRequest)
    PS-->>H: nullptr
    Note over H,PS: ClientHandler conserva PartyState

    P->>Q: try_pop()
    Q-->>P: SendMessageRequest
    P->>MR: accept(PartyVisitor)
    MR->>PV: visit(SendMessageRequest)
    PV->>P: sendMessage(request)
    Note over P: Encola ReceiveMessageResponse para cada jugador conectado
```

Cada request/response se envía como un solo mensaje como
una tira de bytes. Para la lectura y parseo de datos se utilizaron las siguientes clases e interfaces:

- [Parseable](../common/parseable.h): interfaz de la que heredan los mensajes que seran enviados por socket ( y por
  consecuencia, por las colas). Obliga a sus subclases a implementar el metodo `std::vector<char> parse() ` que
  convierte cualquier clase en un mensaje enviable por socket.
- [BufferConstructor](../common/utils/buffer_constructor.h) permite abstraer la logica de convertir determinados tipos
  de datos a su represetnacion válida para ser enviada por socket. ofrece una interfaz para escribir strings, enteros
  con signo de 8, 16 y 32 bits. Estos enteros serán convertidos a big endian para su envió por red con la
  clase [Serializer](../common/utils/serializer.h).
  Para el manejo de cada request se implementó tanto del lado del servidor como de cliente el Patrón visitor, que
  permitió minimizar el uso de clausulas if/else al momento de agregar 