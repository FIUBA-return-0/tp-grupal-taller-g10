# Componentes de la interfaz (patron Composite)

## UIComponent

Todo lo que se ve en pantalla hereda de `UIComponent`:
- botones
- textos
- imagenes
- paneles
- las ventanas del HUD
- los personajes del mundo

Un `UIComponent` es un rectangulo en la pantalla que:

- tiene posicion y tamaño (`x`, `y`, `width`, `height`) y puede estar visible o no,
- se sabe dibujar (`draw`),
- puede reaccionar a un evento, como un click o una tecla (`handleEvent`).

`handleEvent` ya viene implementado y devuelve `false`. Esto es asi para que los componentes que no son interactivos, como un `Label` o una `Image`, no lo tengan que implementar. Los que si reaccionan lo pisan como `Button`, `InputBox`, `Panel`, etc.

Ademas, otros componentes suman alguna de estas interfaces:

- `IUpdatable` (`update(delta_time)`): para los que cambian con el tiempo, como los personajes animados.
- `IFocusable` (`getFocus()`, `looseFocus()`): para las ventanas que toman el teclado mientras estan abiertas, como el chat o la tienda.

## Como usamos el patron Composite

> [Patron Composite](https://refactoring.guru/es/design-patterns/composite)

`Panel` es un `UIComponent`, pero ademas tiene adentro una lista de `UIComponent` (sus hijos). Como un hijo puede ser otro `Panel`, se arma un arbol.

Cuando a un `Panel` le piden que se dibuje, el le pide lo mismo a cada uno de sus hijos, y con los eventos pasa igual. Por eso una pantalla entera se dibuja con un solo `draw()`, sin saber que tiene adentro.

`LinearLayout` es un `Panel` que ademas acomoda a sus hijos solo:

- en fila (`ROW`) o en columna (`COLUMN`),
- con un espacio fijo entre ellos (`FIXED`) o repartiendo el espacio libre en partes iguales (`EVENLY`),
- alineados al principio, al centro o al final (`START`, `CENTER`, `END`).

Asi no calculamos a mano la posicion de cada boton: si agregamos uno, el resto se reacomoda solo.

Por ejemplo, el arbol del menu principal:

```mermaid
flowchart TD
    S["MainMenu<br/>(Screen)"] --> P["Panel<br/>pantalla completa"]
    P --> I1["Image<br/>fondo"]
    P --> L1["LinearLayout COLUMN<br/>EVENLY"]
    L1 --> I2["Image<br/>logo"]
    L1 --> L2["LinearLayout ROW<br/>FIXED 130"]
    L2 --> B1["Button<br/>New"]
    L2 --> B2["Button<br/>Join"]
    L2 --> B3["Button<br/>Exit"]

    classDef pantalla fill:#e8e8e8,stroke:#555,color:#000
    classDef compuesto fill:#cfe3ff,stroke:#2b6cb0,color:#000
    classDef hoja fill:#d9f2d9,stroke:#2f855a,color:#000
    class S pantalla
    class P,L1,L2 compuesto
    class I1,I2,B1,B2,B3 hoja
```

En azul los que tienen hijos y en verde las hojas del arbol.

## Componentes basicos

| Componente        | Que es                                                                 |
|-------------------|------------------------------------------------------------------------|
| `Label`           | Un texto de una linea                                                 |
| `Image`           | Una imagen                                                            |
| `MinimapMapImage` | Una `Image` del mapa en chiquito, con los jugadores dibujados encima  |
| `Button`          | Una imagen clickeable      |
| `InputBox`        | Para escribir texto.                                          |
| `Panel`           | Un contenedor de otros componentes                                    |
| `LinearLayout`    | Un `Panel` que acomoda a sus hijos en fila o en columna               |
| `FormField`       | Un titulo y una caja de texto juntos, para los formularios.            |
| `MapSelector`     | La lista para elegir el mapa, con scroll y su barrita.                 |

Los botones son reutilizables ya que al crearlos reciben una funcion (`std::function<void()>`) que se llama cuando se hace click (on_action).

```cpp
// en MainMenu: los tres botones son iguales, solo cambia la imagen y la funcion
bottom_buttons->addComponent(makeButton(TextureID::BUTTON_NEW, [this]() { this->newGame(); }));
bottom_buttons->addComponent(makeButton(TextureID::BUTTON_JOIN, [this]() { this->joinGame(); }));
bottom_buttons->addComponent(makeButton(TextureID::BUTTON_EXIT, [this]() { this->exitGame(); }));
```

## Componentes del juego

Las ventanas del HUD, los overlays y los personajes tambien son `UIComponent`, asi que se meten en un `Panel` y se dibujan igual que un boton.

| Grupo                     | Clases                                                                 |
|---------------------------|------------------------------------------------------------------------|
| HUD (`ui/hud/`)           | inventario, barras de vida y energia, reloj, chat, tienda, cofre, bundles |
| Overlays (`ui/overlays/`) | menu de pausa, minimapa, pasar el dia, fin del juego, regalo           |
| Mundo (`ui/world/`)       | `WorldView`, los personajes (`EntityView`) y los NPCs                  |

## Diagrama UML

```mermaid
classDiagram
    direction TB
    class UIComponent {
        <<abstract>>
        #x
        #y
        #width
        #height
        #visible
        +draw(renderer)*
        +handleEvent(event) bool
        +setPosition(x, y)
        +isMouseOver(mx, my)
    }
    class Panel {
        #children : vector~UIComponent~
        +addComponent(component)
        +updateLayout()
    }
    class LinearLayout {
        -axis
        -gap_mode
        +updateLayout()
    }
    class Button {
        -on_click : function
    }
    class FormField {
        +getText()
    }
    class IFocusable {
        <<interface>>
        +getFocus()
        +looseFocus()
    }

    UIComponent <|-- Label
    UIComponent <|-- Image
    UIComponent <|-- Button
    UIComponent <|-- InputBox
    UIComponent <|-- MapSelector
    UIComponent <|-- Panel
    Panel <|-- LinearLayout
    LinearLayout <|-- FormField
    FormField --> InputBox
    Panel o-- "*" UIComponent : children

    UIComponent <|-- ShopView
    UIComponent <|-- ChatView
    IFocusable <|.. ShopView
    IFocusable <|.. ChatView
    Button <|-- NPCView
    UIComponent <|-- EntityView
    EntityView <|-- PlayerView
```