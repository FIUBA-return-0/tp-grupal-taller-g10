# Imagenes, fuentes y sonidos (patron Flyweight)

Los managers guardan en memoria todo lo que usa el juego (imagenes, fuentes y sonidos) para cargarlo una sola vez y consultarlo cuando otros necesiten estos recursos.

Existen tres que viven en `Context` y que se comparten con todas las pantallas:
- TextureManager: guarda imagenes y spritesheets
- TextManager: guarda fuentes y textos ya dibujados
- SoundManager: guarda sonidos y musica

## Como usamos el patron Flyweight

> [Patron Flyweight](https://refactoring.guru/es/design-patterns/flyweight)

La idea es no tener la misma imagen cargada muchas veces. En vez de que cada componente cargue su propia textura, todos comparten la misma. Por ejemplo, las filas de la tienda (para comprar y para vender) muestran la moneda, y hay una sola textura de la moneda en memoria.

Esto funciona como una cache, si lo que pedis ya esta cargado te lo devuelve. En caso contrario, lo carga, lo guarda y te lo devuelve.

```mermaid
flowchart LR
    B1["ShopItemRow"] -- "get(COIN)" --> TEX
    B2["ShopSellRow"] -- "get(COIN)" --> TEX
    TEX["TextureManager"] --> T(["una sola textura<br/>de la moneda"])
```
## TextureManager

Por cada imagen guarda un `Sprite`: la textura, cuanto mide cada dibujito y cuantos hay (frames). Esto sirve para imagenes sueltas y para spritesheets.

Los componentes no guardan el `Sprite`, guardan un `SpriteRef`, que dice que imagen usar y que pedazo dibujar:

| Como se crea                     | Para que                                                   |
|----------------------------------|------------------------------------------------------------|
| `SpriteRef::solid(id)`           | La imagen entera           |
| `SpriteRef::sheet(id, col, row)` | Un cuadro del spritesheet (todos miden lo mismo)          |
| `SpriteRef::region(id, rect)`    | Un recorte, para cuando los dibujos miden distinto        |

## TextManager

Carga las fuentes y convierte texto en texturas para poder dibujarlo. Pasar un texto a textura es un proceso lento, entonces la primera vez que se pide uno lo dibuja y lo guarda (fuente-color-texto). En los frames siguientes devuelve el que ya tenia.

Ademas tenemos `renderLine`, que no guarda nada y lo usan el chat y las input boxes. Esos textos cambian todo el tiempo (cada mensaje, cada tecla), y si los guardaramos se llenaria la memoria de textos que no se vuelven a usar.

## SoundManager

Maneja dos tipos de audio:

- Efectos (`SoundID`): sonidos cortos, como botones, herramientas o pasos. Pueden sonar varios a la vez.
- Musica (`MusicID`): suena una sola cancion a la vez.

## UML

```mermaid
classDiagram
    direction LR
    class Context {
        +textures : TextureManager
        +texts : TextManager
        +sounds : SoundManager
    }
    class TextureManager {
        -sprites : unordered_map~TextureID, Sprite~
        +loadAllPreloaded(renderer)
        +get(id) Sprite&
    }
    class TextManager {
        -fonts : unordered_map~FontID, Font~
        -cache : unordered_map~string, Texture~
        +getText(renderer, font, color, text)
        +renderLine(font, color, text)
    }
    class SoundManager {
        -chunks : unordered_map~SoundID, Chunk~
        -musics : unordered_map~MusicID, Music~
        +play(id)
        +playAtVolume(id, volume)
        +playPlaylist(tracks, volume)
    }
    class SpriteRef {
        +solid(id)$
        +sheet(id, col, row)$
        +region(id, rect)$
        +source(sprite) Rect
    }
    Context *-- TextureManager
    Context *-- TextManager
    Context *-- SoundManager
    TextureManager *-- "*" Sprite
    SpriteRef ..> Sprite : elige que pedazo
```