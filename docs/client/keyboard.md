# Teclado, foco y cheats (patron Command)

## Comandos para las teclas

> [Patron Command](https://refactoring.guru/es/design-patterns/command)

Evitamos tener un `switch` gigante con un `case` por tecla, que crece cada vez que se agrega un control.

Como alternativa, cada accion es un objeto `Command` con un solo metodo, `execute()`. El `KeyBinder` es un diccionario que dice que comando ejecuta cada tecla. Cuando llega una tecla, la busca y, si tiene algo asignado, lo ejecuta.

```cpp
// en GameScreen::configureControls()
keybinder.registerCommand(SDL_SCANCODE_T, KeyAction::DOWN,
                          std::make_unique<CallbackCommand>([this] { toggleChat(); }));
keybinder.registerCommand(SDL_SCANCODE_ESCAPE, KeyAction::DOWN,
                          std::make_unique<CallbackCommand>([this] { openPauseMenu(); }));
```

Ademas, cada lugar que necesita teclas tiene su propio `KeyBinder`:

| Donde                | Teclas                                                      |
|----------------------|-------------------------------------------------------------|
| `Application`        | F11: pantalla completa (anda en todas las pantallas)       |
| `ConnectionScreen`   | Tab: pasar al siguiente campo - Enter: conectarse           |
| `GameScreen`         | T: chat - M: minimapa - Esc: pausa - 1 a 9: slot del inventario |

El movimiento (WASD) no usa comandos sino `MovementInputHandler`, porque tiene que saber que teclas estan apretadas al mismo tiempo y mandarle la direccion al servidor solo cuando cambia. Si mandara un mensaje por cada frame con la tecla apretada, saturaria al servidor.

## Cheats

Los cheats usan la misma idea. Se escriben en el chat empezando con `/`, por ejemplo `/hp 100` o `/gold 500`:

1. El `ChatController` ve que el mensaje empieza con el prefijo `/` y, en vez de mandarlo al chat, se lo pasa al `CheatBinder`.
2. El `CheatBinder` separa el texto en palabras: la primera es el nombre del cheat y el resto, los argumentos.
3. Busca el cheat por nombre y llama a su `execute(ctx, args)`. Cada cheat chequea sus argumentos y manda el pedido al servidor.

```cpp
// en GameScreen::configureCheats()
cheat_binder.registerCheat("hp", std::make_unique<HPCheat>());
cheat_binder.registerCheat("gold", std::make_unique<GoldCheat>());
```

Al implementarlo de esta forma si el dia de mañana quisieramos agregar un cheat nuevo, se hace una clase que herede de `CheatCommand` y se registra con un nombre.

## Foco

En el juego hay muchas cosas que quieren el teclado/mouse: el personaje, el chat, el cofre, etc. El `FocusManager` se encarga de que solo una a la vez tenga el foco, y solo esa recibe las teclas.

- `transitionFocus(nuevo)`: le saca el foco al que lo tenia (`looseFocus()`) y se lo da al nuevo (`getFocus()`).
- `transitionToDefault()`: le devuelve el foco al juego, o sea al `KeyBinder`.
- Cuando el foco deja el juego, frena al personaje (`movement_input_handler.stop()`). Si no, abrir la tienda mientras caminabas lo dejaria caminando solo.

Ejemplo con el chat:

```mermaid
sequenceDiagram
    participant U as Jugador
    participant KB as KeyBinder
    participant FM as FocusManager
    participant C as ChatView

    U->>KB: aprieta T
    KB->>FM: toggleChat() → onChatOpened()<br/>transitionFocus(chat)
    FM->>KB: looseFocus() (se frena el personaje)
    FM->>C: getFocus() (arranca a recibir texto)
    U->>C: escribe "hola wasd"
    Note over C: las teclas van al chat,<br/>el personaje no se mueve
    U->>C: aprieta Esc
    C->>FM: returnFocusToGame()<br/>transitionToDefault()
    FM->>KB: getFocus()
```

## Diagrama UML

```mermaid
classDiagram
    direction LR
    class Command {
        <<interface>>
        +execute(ctx)
    }
    class CallbackCommand {
        -callback : function
        +execute(ctx)
    }
    class KeyBinder {
        -registered_key_down_commands : unordered_map~tecla, Command~
        -registered_key_up_commands : unordered_map~tecla, Command~
        +registerCommand(tecla, accion, command)
        +handleEvent(event) bool
    }
    class CheatCommand {
        <<interface>>
        +execute(ctx, args) bool
    }
    class CheatBinder {
        -cheats : unordered_map~nombre, CheatCommand~
        +registerCheat(nombre, cheat)
        +execute(texto) bool
    }
    class FocusManager {
        -current_focused : IFocusable
        -default_f : IFocusable
        +transitionFocus(next_f, next_eh)
        +transitionToDefault()
        +handleEvent(event) bool
    }
    class IFocusable {
        <<interface>>
        +getFocus()
        +looseFocus()
    }

    Command <|.. CallbackCommand
    KeyBinder o-- "*" Command
    CheatCommand <|.. HPCheat
    CheatCommand <|.. GoldCheat
    CheatCommand <|.. EnergyCheat
    CheatBinder o-- "*" CheatCommand
    FocusManager --> IFocusable : tiene el foco
    IFocusable <|.. KeyBinder
    IFocusable <|.. ChatView
    IFocusable <|.. ShopView
```