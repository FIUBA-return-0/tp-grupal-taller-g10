# Documentacion tecnica del Cliente

## Indice

- [Introduccion](#introduccion)
- [Organizacion de las carpetas](#organizacion-de-las-carpetas)
- [Hilos y colas](#hilos-y-colas)
- [Clases principales](#clases-principales)
- [Main loop](#main-loop)
- [Flujo de una respuesta hasta la pantalla](#flujo-de-una-respuesta-hasta-la-pantalla)
- [Recursos y archivos](#recursos-y-archivos)
- [Otras documentaciones y diagramas](#otras-documentaciones-y-diagramas)

## Introduccion

El cliente fue desarrollado utilizando SDL2pp. Se encarga de mostrar el juego y de avisarle al servidor cada accion que hace el jugador. El cliente no decide nada (es *dummy*), no chequea si te podes mover en cierta direccion, ni el daño que haces, etc. De toda esa logica se encarga el servidor, el cliente solo dibuja y envia requests.

## Organizacion de las carpetas

| Carpeta      | Que contiene                                                          |
|--------------|------------------------------------------------------------------|
| `app/`       | `Application` (el loop y los hilos), `Window` y `Context`       |
| `network/`   | `ServerConnector` y `ResponseVisitor`                           |
| `state/`     | `GameState`, el estado del juego del lado del cliente. Son solo datos, no dibuja nada |
| `input/`     | Todo lo relacionado al teclado y mouse + los cheats                        |
| `ui/`        | Pantallas, botones, HUD, ventanas y el mundo                    |
| `render/`    | Animaciones y utils para dibujar el mapa                        |
| `resources/` | 'Cache' y carga de imagenes, fuentes y sonidos                            |

## Hilos y colas

El cliente usa 3 hilos (mas uno que dura solo mientras el jugador se conecta):

| Hilo         | Clase             | Que rol cumple                                                                 |
|--------------|-------------------|--------------------------------------------------------------------------|
| Principal    | `Application`     | El loop del juego que lee el teclado, procesa respuestas y dibuja |
| De Conexion     | `ServerConnector` | Se conecta al servidor. Lo pusimos en otro hilo para que la pantalla de carga no se trabe mientras conecta. Cuando termina, muere |
| Receiver     | `Receiver`        | Se queda esperando mensajes del servidor y los mete en la cola de `responses` |
| Sender       | `Sender`          | Se queda esperando en la cola `requests` y manda lo que tenga al servidor |

Ademas hay dos colas:
- de requests
- de responses

El hilo principal nunca se queda esperando al servidor. Usamos `try_push` y `try_pop` para no bloquear. Si no hay nada en la cola, sigue con el frame. De esta forma el juego no se congela si el servidor tarda.

```mermaid
flowchart LR
    MAIN["Hilo principal<br/>(Application)"]
    REQ[("requests")]
    RES[("responses")]
    SND["Sender"]
    RCV["Receiver"]
    SRV[["Servidor"]]

    MAIN -- "try_push" --> REQ
    REQ -- "pop" --> SND
    SND -- "send" --> SRV
    SRV -- "recv" --> RCV
    RCV -- "try_push" --> RES
    RES -- "try_pop" --> MAIN
```

### Cierre del cliente

Para cerrar el cliente de forma ordenada (*gracefully*) lo hacemos con `shutdownNetworkThreads` en `Application`:

1. **Cerramos las dos colas** (`requests->close()` y `responses->close()`). El Sender estaba bloqueado en `pop()`. Al cerrarse la cola, `pop()` tira una excepcion, el Sender la atrapa y sale de su loop.
2. **Les avisamos a los hilos que terminen** (`receiver->stop()` y `sender->stop()`). Asi `should_keep_running()` pasa a `false` y, cuando se despierten, no vuelven a entrar al loop.
3. **Hacemos `shutdown` del socket** (`protocol->shutdown()`). El Receiver estaba bloqueado en `recv()`. Con el socket cerrado, `recv()` falla, el Receiver sale de su loop y, como ya le hicimos `stop()`, no lo toma como una desconexion del servidor.
4. **Esperamos a que terminen** (`receiver->join()` y `sender->join()`) y liberamos todo.

Todo esto puede darse en dos situaciones distintas:

- **Cuando el jugador cierra el juego**
- **Cuando se cae el servidor**

## Clases principales

```mermaid
classDiagram
    direction LR
    class Application {
        -screen_manager : ScreenManager
        -ctx : Context
        -receiver : Receiver
        -sender : Sender
        +connect(user, host, port)
        +run()
    }
    class Context {
        +textures, texts, sounds
        +send(request)
        +navigate(screen_id)
    }
    class ScreenManager {
        -actual_screen : Screen
        -pending_transition
        +requestTransition(id)
        +update()
    }
    class Screen {
        <<abstract>>
        +handleEvent(event)
        +draw(renderer)
        +asResponseHandler()
        +asUpdatable()
    }
    class GameScreen {
        +handleResponse(response)
        +update(delta_time)
    }
    class GameState {
        +reconcile...()
        +consume...Events()
        +get...()
    }
    class GameStateVisitor
    class GameUIVisitor
    class WorldView {
        +update(delta_time)
        +draw(renderer)
    }

    Application *-- Context
    Application *-- ScreenManager
    Application *-- Receiver
    Application *-- Sender
    ScreenManager o-- Screen
    Screen --> Context
    Screen <|-- GameScreen
    Screen <|-- MainMenu
    Screen <|-- LoadingScreen
    GameScreen *-- GameState
    GameScreen *-- GameStateVisitor
    GameScreen *-- GameUIVisitor
    GameScreen *-- WorldView
    GameStateVisitor --> GameState : modifica
    WorldView --> GameState : lee
```

- `Application`: crea la ventana, carga los recursos, arranca los hilos y corre el loop.

- `Context`: lo comparten todas las pantallas (screens). Tiene las imagenes, fuentes y sonidos, el nombre del jugador, el codigo de la partida y algunas funciones como `send` (para mandar algo al servidor) y `navigate` (cambiar de pantalla). Lo hicimos asi para que las screens se abstraigan de `Application`.

- `ScreenManager`: tiene la pantalla que se esta mostrando. Cuando una pantalla quiere cambiar a otra, se llama a `ctx.navigate()`, y el cambio se hace recien en el **frame siguiente**. Si lo hicieramos en ese momento, podriamos borrar la pantalla mientras todavia se esta ejecutando su codigo y romperia.

- `Screen`: la clase base de todas las pantallas. No todas necesitan lo mismo: el menu no recibe mensajes del servidor, el juego si. Por eso cada una implementa solo las interfaces que usa (`IResponseHandler`, `IUpdatable`), y `asResponseHandler()` / `asUpdatable()` devuelven `nullptr` si no la tiene.

- `GameScreen`: la pantalla del juego. Tiene el estado (`GameState`), los visitors que procesan los mensajes y las vistas que dibujan (`WorldView`, el HUD, las ventanas).

## Main loop

Esto es lo que hace `Application::run()` en cada frame:

```mermaid
sequenceDiagram
    participant A as Application
    participant SM as ScreenManager
    participant E as EventPumper
    participant Q as Cola responses
    participant S as Pantalla actual

    loop cada frame (a 60 fps)
        A->>SM: update() (si habia un cambio de pantalla, lo hace)
        A->>E: pumpEvents()
        E->>S: handleEvent(event)
        loop mientras haya respuestas
            A->>Q: try_pop()
            A->>S: handleResponse(response)
        end
        A->>S: update(delta_time)
        A->>S: draw(renderer)
        A->>A: present() y espera lo que falte del frame
    end
```

Observacion: `delta_time` es cuanto tiempo paso desde el frame anterior. Lo usamos para las animaciones y para que el personaje se mueva suave, asi va a la misma velocidad aunque algun frame tarde mas. De esta forma evitamos que se vaya 'teletransportando/pegando saltos' por el mapa.

## Flujo de una respuesta hasta la pantalla

El servidor manda muchos tipos de mensajes (como `GameStateResponse`, `ChestContentResponse`, etc) y cada uno se maneja de una forma distinta. Para no tener un monton de `ifs` preguntando de que tipo es cada uno, usamos el patron [Visitor](https://refactoring.guru/es/design-patterns/visitor). Cada respuesta tiene un metodo `accept(visitor)` que llama a `visitor.visit(*this)`, y asi se ejecuta el `visit` que corresponde a ese tipo.

`GameScreen` le pasa cada respuesta a dos visitors:

- `GameStateVisitor`: actualiza los datos del juego (`GameState`): donde esta cada jugador, los enemigos, los cultivos, el inventario, etc.
- `GameUIVisitor`: abre o actualiza las ventanas: chat, tienda, cofre, bundles, pantalla de fin.

Como ejemplo, tomamos el moverse:

```mermaid
sequenceDiagram
    participant M as MovementInputHandler
    participant SND as Sender (hilo)
    participant SRV as Servidor
    participant RCV as Receiver (hilo)
    participant G as GameScreen
    participant GS as GameState
    participant W as WorldView

    M->>SND: tocamos W → ctx.send(MoveRequest(0, -1))
    SND->>SRV: send()
    Note over SRV: chequea colisiones y mueve<br/>mientras la tecla siga apretada
    SRV->>RCV: GameStateResponse
    RCV->>G: (por la cola responses) handleResponse()
    G->>GS: GameStateVisitor actualiza jugadores,<br/>enemigos, drops, menas, etc
    G->>W: update(delta_time)
    W->>GS: lee las posiciones nuevas
    W->>W: agrega/saca personajes y los mueve suave
    G->>W: draw(renderer)
```

## Recursos y archivos

Para ejecutar el cliente hay que ejecutar en la terminal `./client`, esto abre la pantalla de conexion. `./client <usuario> <host> <puerto>` se conecta directo.

En cuanto a recursos, las imagenes, fuentes y sonidos se cargan desde la carpeta `assets/`. La ruta de cada imagen y sonido esta en `texture_catalog.h`, `sound_catalog.h` y `music_catalog.h`, cada una con un ID. Para agregar una imagen nueva hay que sumar el ID al enum y una linea al catalogo. 

Por ultimo, todo se carga una sola vez al arrancar y se comparte entre todos los componentes, asi no tenemos la misma imagen cargada mil veces. Esta seccion se explica con mas detalle en [managers.md](managers.md).

## Otras documentaciones y diagramas

Algunas partes del cliente las explicamos aparte, con su propio UML:

- [Componentes de la interfaz (patron Composite)](components.md)
- [Imagenes, fuentes y sonidos (patron Flyweight)](managers.md)
- [Teclado, foco y cheats (patron Command)](keyboard.md)
- [Movimiento suave de las entidades (patron Template Method)](movement.md)
- [Decisiones de diseño](decisiones_de_disenio.md)