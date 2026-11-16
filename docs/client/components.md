## UIComponent 

`UIComponent` es la clase base abstracta de todos los elementos de la interfaz
gráfica del cliente: botones, textos, imagenes, paneles, etc, y define lo que todos tienen en comun.

Cada componente es, básicamente, **un rectangulo en pantalla** que:

1. Tiene posición y tamaño (`x`, `y`, `width`, `height`) y puede estar visible u oculto.
2. Sabe **dibujarse** (`draw`).
3. Sabe **reaccionar a eventos** de SDL, como clicks o teclas (`handleEvent`).

## Herencia

| Interfaz        | Qué exige                    | Para         que                                                      |
|-----------------|------------------------------|---------------------------------------------------------------|
| `IRenderable`   | `draw(renderer)`             | Poder dibujarse en pantalla. Cada hija lo implementa.         |
| `IEventHandler` | `handleEvent(event)`         | Poder reaccionar a eventos. Devuelve `true` si lo consumio.   |

**Obs**: `handleEvent` ya viene implementado por defecto en `UIComponent` (devuelve
`false`) para que los componentes **pasivos** como `Label` o
`Image` no tengan que implementarlo. Solo los **interactivos** (`Button`,
`InputBox`, `Panel`) lo overridean.

## Patron de diseño

Para diseñar los componentes utilizamos el patron **Composite**. 

> [**Patron Composite**](https://refactoring.guru/es/design-patterns/composite)

`Panel` es un `UIComponent` y a su vez tiene un vector de `UIComponent` (children). Como un hijo puede ser otro `Panel`, los componentes se organizan en forma de arbol. A continuacion, se muestra el arbol de la `Screen main menu`:

```mermaid
flowchart TD
    S["MainMenu<br/>(Screen)"] --> P["Panel<br/>1920x1080"]
    P --> I1["Image<br/>fondo"]
    P --> L1["LinearLayout COLUMN<br/>gap EVENLY"]
    L1 --> I2["Image<br/>logo"]
    L1 --> L2["LinearLayout ROW<br/>gap FIXED 155"]
    L2 --> B1["Button<br/>New"]
    L2 --> B2["Button<br/>Load"]
    L2 --> B3["Button<br/>Co-op"]
    L2 --> B4["Button<br/>Exit"]

    classDef pantalla fill:#e8e8e8,stroke:#555,color:#000
    classDef compuesto fill:#cfe3ff,stroke:#2b6cb0,color:#000
    classDef hoja fill:#d9f2d9,stroke:#2f855a,color:#000
    class S pantalla
    class P,L1,L2 compuesto
    class I1,I2,B1,B2,B3,B4 hoja
```

## Diagrama UML

```mermaid
classDiagram
    direction TB
    class IRenderable {
        <<interface>>
        +draw(renderer)*
    }
    class IEventHandler {
        <<interface>>
        +handleEvent(event)*
    }
    class UIComponent {
        <<abstract>>
        #x
        #y
        #width
        #height
        #visible
        +setPosition(x, y)
        +isMouseOver(mx, my)
        +handleEvent(event)
    }
    class Panel {
        -children
        +addComponent(component)
        +updateLayout()
    }
    class FormField {
        -input : InputBox*
        +getText()
    }

    IRenderable <|.. UIComponent
    IEventHandler <|.. UIComponent

    UIComponent <|-- Label
    UIComponent <|-- MultilineLabel
    UIComponent <|-- Image
    UIComponent <|-- Button
    UIComponent <|-- InputBox
    UIComponent <|-- Panel
    Panel <|-- LinearLayout
    LinearLayout <|-- FormField

    FormField --> InputBox : input
```