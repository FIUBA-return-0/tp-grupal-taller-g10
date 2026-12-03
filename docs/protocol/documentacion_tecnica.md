# Protocolo de comunicación

El cliente y el servidor intercambian mensajes binarios sobre TCP. Cada mensaje empieza con un opcode de un byte que
indica qué campos debe leer el receptor. Este documento describe cómo se establece la conexión, cómo se procesan las
solicitudes y cómo se codifican los mensajes en ambos sentidos.

### Clases principales

En primer lugar mencionaremos las clases que fueron provistas por la cátedra:

- [Queue](../common/libs/queue.h) Implementacion de una cola con métodos bloqueantes y no bloqueantes para manejo de
  mensajes.
- [Socket](../common/libs/socket.h) Implementación de un socket para comunicación bloqueante entre procesos.
- [Resolver](../common/libs/resolver.h) Helper para la resolucion de hostnames y servnames.
- [Thread](../common/libs/thread.h) Clase base que ejecuta el método `run()` de cada subclase en un hilo propio.
  Permite consultar si el hilo sigue activo, solicitar su detención y esperar a que termine con `join()`.

> Las librerías se pueden encontrar en los siguientes
> respositorios: [socket](https://github.com/eldipa/hands-on-sockets-in-cpp), [Threads y Queues](https://github.com/eldipa/hands-on-threads)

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

`Acceptor` usa `AcceptorProtocol` para aceptar conexiones y crea un `ClientHandler` por cliente.
El handler comparte su `Protocol` con `Sender` y `Receiver`. La marca `<<thread>>` indica que la clase hereda de `Thread`.

```mermaid
classDiagram
    direction TB

    class Acceptor {
        <<thread>>
    }
    class Sender {
        <<thread>>
    }
    class Receiver {
        <<thread>>
    }
    class Party {
        <<thread>>
    }

    Acceptor *-- AcceptorProtocol
    Acceptor "1" *-- "0..*" ClientHandler
    ClientHandler *-- Sender
    ClientHandler *-- Receiver
    ClientHandler *-- State

    State <|-- LobbyState
    State <|-- PartyState
    LobbyState *-- LobbyVisitor
    PartyState ..> Party

    Party *-- PartyVisitor
    Party *-- GameState
```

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
`virtual std::unique_ptr<State> handleRequest(std::shared_ptr<IRequest> req)`.

- [LobbyState](../server/states/lobby_state.h) llama a `request.accept(visitor)` con su `LobbyVisitor`. Después
  obtiene el `PartyMembership` del visitor y, si contiene una cola de recepción de la partida, devuelve un
  `PartyState` a `ClientHandler`.
- [PartyState](../server/states/party_state.h) guarda el `PartyMembership` y la cola de salida del cliente.
  Encola las solicitudes de juego en la cola de recepción de la partida. Para `QuitPartyRequest`, también devuelve
  un `LobbyState`.

El siguiente flujo muestra la creación exitosa de una partida con `CREATE` y el envío de un mensaje con una
conexión activa a esa partida. Al entrar a una partida existente con `JOIN`, el mismo cambio de estado ocurre
al completar el ingreso. Si el jugador necesita personalizar su personaje, el cambio ocurre tras un
`CUSTOMIZE_CHARACTER` exitoso.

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
    GM-->>LV: PartyMembership
    L->>LV: getPartyMembership()
    LV-->>L: PartyMembership
    L->>LV: getUsername()
    LV-->>L: Nombre de usuario
    L->>PS: Construir con PartyMembership, GameMonitor, cola de salida y usuario
    L-->>H: Devolver PartyState
    Note over H,PS: ClientHandler reemplaza LobbyState por PartyState

    C->>R: SEND_MESSAGE por TCP
    Note over R: Protocol decodifica SendMessageRequest
    R->>H: handle(SendMessageRequest)
    H->>PS: isStillInParty()
    PS->>P: hasConnection(username, sender_queue)
    P-->>PS: true
    PS-->>H: true
    H->>PS: handleRequest(SendMessageRequest)
    PS->>Q: push(SendMessageRequest)
    PS-->>H: nullptr
    Note over H,PS: ClientHandler conserva PartyState

    Note over P: Party::processRequests() se ejecuta en el hilo de la partida
    P->>Q: try_pop()
    Q-->>P: SendMessageRequest
    P->>MR: accept(*party_visitor)
    MR->>PV: visit(SendMessageRequest)
    PV->>P: sendMessage(request)
    Note over P: Mensaje público a todos los conectados.<br/>Mensaje privado al destinatario y al remitente conectado.<br/>Si el destinatario está desconectado, se avisa al remitente.
```

Cada request/response se envía como un solo mensaje como
una tira de bytes. Para la lectura y parseo de datos se utilizaron las siguientes clases e interfaces:

- [Parseable](../common/parseable.h): interfaz de la que heredan los mensajes que seran enviados por socket ( y en
  consecuencia, por las colas). Obliga a sus subclases a implementar el metodo `std::vector<char> parse() ` que
  convierte cualquier clase en un mensaje enviable por socket.
- [BufferConstructor](../common/utils/buffer_constructor.h) permite abstraer la logica de convertir determinados tipos
  de datos a su represetnacion válida para ser enviada por socket. ofrece una interfaz para escribir strings, enteros
  con signo de 8, 16 y 32 bits. Estos enteros serán convertidos a big endian para su envio por red con la
  clase [Serializer](../common/utils/serializer.h).

En el lobby, `LobbyState` pasa las solicitudes a su `LobbyVisitor`, que procesa acciones como crear una partida,
unirse, consultar los mapas y personalizar el personaje. En la partida, `PartyState` encola las solicitudes.
`Party::processRequests()` las desencola y llama a `accept` con el `PartyVisitor` de la partida. Para
`SendMessageRequest`, el visitor llama a `Party::sendMessage()`.

## Formato de mensajes

algunas referencias:

- el primer campo siemprees un `uint8` que indica el [OPCODE](../common/opcodes.h) de la operacion
- `ui8/i8` : indican un entero de 8 bits sin signo y con signo respectivamente. Tambien se encuentran `ui16/i16' y '
  ui32/i32'
- `str`: representa un string que ocupará un espacio determinado según su largo. **siempre** se encuentra a continuacion
  de un `ui16`.
- `pos`: dos coordenadas `i16` en el orden x, y. En total ocupa 4 bytes.
- {campo} : Es un valor numérico que toma el valor del largo del campo.
- apariencia ocupa 4 bytes y contiene shirt:u8, pants:u8, hair:u8, extra:u8.
- `!` indica que el campo es opcional

### Requests del cliente al servidor

| Opcode                  | Campos                                               | Total en bytes                                                                                   |
| ----------------------- | ---------------------------------------------------- | ------------------------------------------------------------------------------------------------ |
| 0 MOVE                  | usuario:str, dx:i16, dy:i16                          | 7 + {usuario}                                                                                    |
| 1 CREATE                | usuario:str, partida:str, apariencia, mapa:str       | 11 + {usuario} + {partida} + {mapa}                                                              |
| 2 JOIN                  | usuario:str, codigo:str                              | 5 + {usuario} + {codigo}                                                                         |
| 5 SELECT_SLOT           | usuario:str, indice:u8                               | 4 + {usuario}                                                                                    |
| 6 SEND_MESSAGE          | sender:str, content:str, receiver:str!               | 5 + {sender} + {content} para públicos <br/> 7 + {sender} + {content} + {receiver} para privados |
| 8 GET_CATALOG           | usuario:str, npc:u8                                  | 4 + {usuario}                                                                                    |
| 9 NPC_INTERACT          | usuario:str, npc:u8                                  | 4 + {usuario}                                                                                    |
| 10 OPEN_CHAT            | usuario:str                                          | 3 + {usuario}                                                                                    |
| 12 BUY_ITEM             | usuario:str, npc:u8, item:u8, amount:u8              | 6 + {usuario}                                                                                    |
| 14 QUIT_PARTY           | usuario:str                                          | 3 + {usuario}                                                                                    |
| 21 SELL_ITEM            | usuario:str, npc:u8, slot:u8, item:u8, amount:u8     | 7 + {usuario}                                                                                    |
| 23 USE                  | usuario:str, position:pos, button:u8                 | 8 + {usuario}                                                                                    |
| 25 CUSTOMIZE_CHARACTER  | usuario:str (vacío), partida:str (vacío), apariencia | 9                                                                                                |
| 26 COMPLETE_BUNDLE      | usuario:str, bundle_type:u8                          | 4 + {usuario}                                                                                    |
| 27 COMPLETE_ALL_BUNDLES | usuario:str                                          | 3 + {usuario}                                                                                    |
| 28 MODIFY_GOLD          | usuario:str, additional_gold:i16                     | 5 + {usuario}                                                                                    |
| 29 SET_HP               | usuario:str, new_hp:i16                              | 5 + {usuario}                                                                                    |
| 30 SET_ENERGY           | usuario:str, new_energy:i16                          | 5 + {usuario}                                                                                    |
| 31 DONATE               | usuario:str, bundle:u8                               | 4 + {usuario}                                                                                    |
| 34 CHEST_PUT            | usuario:str, slot:u8                                 | 4 + {usuario}                                                                                    |
| 35 CHEST_TAKE           | usuario:str, index:u8                                | 4 + {usuario}                                                                                    |
| 36 CHEST_CLOSE          | usuario:str                                          | 3 + {usuario}                                                                                    |
| 37 SLEEP                | usuario:str                                          | 3 + {usuario}                                                                                    |
| 40 LEAVE_BED            | usuario:str                                          | 3 + {usuario}                                                                                    |
| 44 GIFT_ANSWER          | usuario:str, accepted:u8                             | 4 + {usuario}                                                                                    |
| 46 AVAILABLE_MAPS       | usuario:str                                          | 3 + {usuario}                                                                                    |

En `GIFT_ANSWER`, `accepted` vale 1 si se acepta el regalo y 0 si se rechaza.

### Responses del servidor al cliente

- `slotItem` ocupa 4 bytes y contiene item:u8, category:u8, quality:u8, quantity:u8.
- En las listas, N indica la cantidad de registros y ∑ suma el tamaño de cada registro.

| Opcode               | Campos                                                                                                                                                       | Total en bytes                                           |
| -------------------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------ | -------------------------------------------------------- |
| 0 MOVE               | usuario:str, position:pos                                                                                                                                    | 7 + {usuario}                                            |
| 3 PLAYER_STATUS      | usuario:str, hp:u16, max_hp:u16, energy:u16, max_energy:u16, 9 × slotItem, selected_slot:u8, gold:u16, state:u8                                              | 51 + {usuario}                                           |
| 4 GAME_STATE         | Ver [formato de GAME_STATE](#formato-de-game_state)                                                                                                          | 27 + {mapa} + ∑(bytes por registro)                      |
| 7 RECEIVE_MESSAGE    | sender:str, content:str, receiver:str (vacío si es público)                                                                                                  | 7 + {sender} + {content} + {receiver}                    |
| 8 GET_CATALOG        | npc:u8, cantidad:u16, N × (item:u8, category:u8, quality:u8, sell_price:u16, buy_price:u16)                                                                  | 4 + 7 × N                                                |
| 9 NPC_INTERACT       | npc:u8, cantidad:u16, N × comando:str                                                                                                                        | 4 + ∑(2 + {comando})                                     |
| 10 OPEN_CHAT         | usuario:str, cantidad:u16, N × (sender:str, content:str, receiver:str)                                                                                       | 5 + {usuario} + ∑(6 + {sender} + {content} + {receiver}) |
| 11 GET_MAP           | mapa:str, width:u8, height:u8, width × height cadenas terreno:str en orden de filas, cantidad_objetos:u16, N × (definition_id:str, position:pos)             | 7 + {mapa} + ∑(2 + {terreno}) + ∑(6 + {definition_id})   |
| 15 NEW_PLAYER        | usuario:str, partida:str, apariencia, codigo:str                                                                                                             | 11 + {usuario} + {partida} + {codigo}                    |
| 16 NEW_TILE          | position:pos, tile:str                                                                                                                                       | 7 + {tile}                                               |
| 18 CROP_CHANGE       | position:pos, seed:u8, state:u8                                                                                                                              | 7                                                        |
| 24 ACTION_RESULT     | usuario:str, action:u8, position:pos                                                                                                                         | 8 + {usuario}                                            |
| 32 EMPTY_CROP        | position:pos, tile:str                                                                                                                                       | 7 + {tile}                                               |
| 33 OPEN_CHEST        | 30 × slotItem                                                                                                                                                | 121                                                      |
| 39 FINISH_GAME       | Solo el opcode                                                                                                                                               | 1                                                        |
| 41 BUNDLE_INFO       | mapa:str, bundle_type:u8, completed:u8, cantidad_items:u8, lista de (item:u8, required:u16, current:u16), cantidad_objetivos:u8, lista de (goal:u8, done:u8) | 7 + {mapa} + 5 × cantidad_items + 2 × cantidad_objetivos |
| 43 GIFT_OFFER        | sender:str, slotItem                                                                                                                                         | 7 + {sender}                                             |
| 45 LEAVE_BUNDLE_ROOM | mapa:str                                                                                                                                                     | 3 + {mapa}                                               |
| 46 AVAILABLE_MAPS    | usuario:str, cantidad:u16, N × mapa:str                                                                                                                      | 5 + {usuario} + ∑(2 + {mapa})                            |

#### StatusResponse

Los siguientes opcodes tienen el mismo formato de respuesta. El opcode identifica la operación a la que corresponde el
resultado.

| Opcode                                                                                                                                                                                                              | Campos                 | Total en bytes |
| ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | ---------------------- | -------------- |
| 1 CREATE, 2 JOIN, 12 BUY_ITEM, 14 QUIT_PARTY, 21 SELL_ITEM, 25 CUSTOMIZE_CHARACTER, 28 MODIFY_GOLD, 29 SET_HP, 30 SET_ENERGY, 31 DONATE, 34 CHEST_PUT, 35 CHEST_TAKE, 37 SLEEP, 38 GO_TO_BED, 40 LEAVE_BED, 42 GIFT | status:u8, mensaje:str | 4 + {mensaje}  |

En `CREATE` y `CUSTOMIZE_CHARACTER`, el estado 0 indica éxito y el 1 indica error. En `JOIN`, el 0 indica que el ingreso
falló, el 1 que entró un jugador registrado, el 2 que debe personalizarse y el 3 que la partida está llena.

#### Formato de GAME_STATE

Después del opcode 4 se envían `day:u16, hour:u8, minute:u8`. A continuación se escriben las listas en el orden de la
tabla. Cada lista lleva su contador inmediatamente antes de sus registros, incluso si está vacía.

| Lista                   | Contador | Campos por registro                                                                                | Bytes por registro     |
| ----------------------- | -------- | -------------------------------------------------------------------------------------------------- | ---------------------- |
| Jugadores visibles      | u16      | usuario:str, position:pos                                                                          | 6 + {usuario}          |
| Jugadores de la partida | u16      | usuario:str, mapa:str, position:pos                                                                | 8 + {usuario} + {mapa} |
| Enemigos                | u16      | id:u32, type:u8, hp:u16, max_hp:u16, position:pos, last_action:u8                                  | 14                     |
| Animales                | u16      | id:u16, type:u8, position:pos, ready:u8                                                            | 8                      |
| Objetos caídos          | u16      | id:u32, position:pos, category:u8, item:u8, quantity:u8, quality:u8, sell_price:u16, buy_price:u16 | 16                     |
| Proyectiles             | u16      | id:u32, flame:u8, position:pos                                                                     | 9                      |
| Decoraciones            | u16      | id:u32, type:u8, position:pos, width:u8, height:u8                                                 | 11                     |
| Minerales               | u16      | type:u8, position:pos                                                                              | 5                      |
| NPC                     | u8       | type:u8, position:pos                                                                              | 5                      |

Al final se envían `dayphase:u8, mapa:str, cows:u8, chickens:u8`. El total es **27 + {mapa} + ∑(bytes por registro)**.
Los 27 bytes incluyen el opcode, la fecha y hora, los nueve contadores, la fase del día, el prefijo de longitud del mapa
actual y los dos contadores de animales de granja. [GameStateResponse](../common/responses/game_state_response.cpp)
