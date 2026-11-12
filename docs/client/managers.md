## Managers de recursos

Los managers guardan en memoria los recursos del juego (imagenes, fuentes, y sonidos) para cargarlos **una sola vez** y que cualquier componente los pida por **ID**, sin leer archivos ni crear texturas propias.

Cada manager funciona como una **cache**, es decir, si el recurso ya esta en memoria lo devuelve, y si no, lo carga o lo crea y lo guarda para la proxima vez.

Todos siguen el mismo patron:
1. Cada recurso se identifica con un enum (`TextureID`, `FontID`).
2. Se cargan al iniciar, en `Application::loadPreloadedResources()`.
3. Viven dentro de `Context`, que se comparte con todas las pantallas.
4. Los componentes los reciben por referencia y piden el recurso por su ID.

```mermaid
flowchart LR
    APP["Application<br/>loadPreloadedResources()"]

    subgraph CTX["Context"]
        TEX["TextureManager"]
        TXT["TextManager"]
        AUD["AudioManager"]
    end

    APP -->|"loadTexture()"| TEX
    APP -->|"loadFont()"| TXT
    APP -->|"loadAudio()"| AUD
```

## Patrón Flyweight

Los managers aplican el patron **Flyweight**, en donde en lugar de que cada componente tenga su propia copia de la textura, **muchos componentes comparten un único objeto**. Por ejemplo, todos los botones, e iconos que usan `TextureID::COIN` apuntan a la misma textura en memoria.

> [**Patron Flyweight**](https://refactoring.guru/es/design-patterns/flyweight)

### TextureManager

Carga cada imagen del disco una vez y la guarda asociada a un `TextureID`. Lo que guarda es un `Sprite`: la textura mas el tamaño de cada frame y la cantidad de frames, lo que permite usar tanto imagenes *sueltas* como *spritesheets de animacion*.

#### Metodos:

- `loadTexture(renderer, id, path, frame_w, frame_h, frame_count)`: carga un **spritesheet**, indicando el tamaño y la cantidad de frames.
- `loadTexture(renderer, id, path)`: carga una **imagen entera**, el frame es toda la imagen (1 frame).
- `get(id)`: devuelve el `Sprite&` compartido asociado al ID.


### TextManager

Controla las fuentes y convierte texto en texturas listas para dibujar. Como renderizar un texto es costoso, funciona como una cache que se **llena a demanda**: la primera vez que se pide un texto lo *renderiza*, lo guarda con la clave **fuente + color + texto**, y en los frames siguientes devuelve la misma textura.

#### Metodos:

- `loadFont(id, path, size)`: carga una fuente TTF con un tamaño y la asocia a un `FontID`
- `getText(renderer, font, color, text)`: devuelve la textura del texto. La crea la primera vez y despues la toma de la cache.
- `getTextSize(font, text)`: mide el texto en píxeles sin crear ninguna textura.
- `renderLine(font, color, text)`: devuelve una `Surface` **sin cachear**. La usa `MultilineLabel`, que arma sus propias texturas linea a linea.