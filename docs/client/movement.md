# Movimiento suave de las entidades (interpolacion)

## El problema que encontramos

El servidor mueve a los personajes de a un tile y manda la posicion nueva en cada tick. Si el cliente los dibujara justo en esa posicion, se verian "saltando" de un tile al otro.

Para que se vean caminar, el cliente no los teletransporta: cada frame los acerca un poquito a la posicion que mando el servidor.

## InterpolatedPosition

Esta clase guarda dos posiciones:

- `target`: la ultima posicion que mando el servidor (adonde tiene que llegar).
- `current`: donde lo estamos dibujando ahora.

Cuando llega una posicion nueva solo se cambia el `target` (`setTarget`). Despues, en cada frame, `approach(delta_time)` acerca `current` al `target`:

```cpp
void InterpolatedPosition::approach(float delta_time) {
    const float t = 1.0f - std::exp(-APPROACH_RATE * delta_time);
    current.x += (target.x - current.x) * t;
    current.y += (target.y - current.y) * t;

    if (std::abs(target.x - current.x) < snap_distance)
        current.x = target.x;
    if (std::abs(target.y - current.y) < snap_distance)
        current.y = target.y;
}
```

- `t` es qué porcentaje del camino le falta recorrer en este frame.
- Cuando esta lejos se mueve rapido, y cuando esta cerca, mas despacio.
- Cuando ya esta muy cerca (menos de medio pixel), se "pega" al `target`, para que no quede acercandose para siempre.

La `Camera` sigue la posicion interpolada del jugador, no la del servidor. Por eso la pantalla tambien se desplaza suave en vez de saltar.

## EntityView

`PlayerView`, `EnemyView` y `AnimalView` heredan de `EntityView`, que tiene la `InterpolatedPosition` y el animador de frames.

`EntityView::update` es igual para todos y es `final`, o sea, ninguna hija lo puede pisar:

```cpp
void EntityView::update(float delta_time) {
    const WorldAssetPosition offset = position.offsetToTarget();
    position.approach(delta_time);   // 1. moverse (igual para todos)
    animate(delta_time, offset);     // 2. animarse (cada una a su manera)
}
```

Esto es el patron [Template Method](https://refactoring.guru/es/design-patterns/template-method): el padre fija los pasos y las hijas solo completan el que cambia (`animate`).

Cada hija usa el `offset` (cuanto le falta para llegar) para elegir su animacion:

- Si el `offset` es chico, esta quieta y se muestra el primer frame.
- Si no, esta caminando: se elige para donde mira (arriba, abajo, izquierda o derecha) segun el `offset` y se avanzan los frames de la caminata.

## Secuencia

```mermaid
sequenceDiagram
    participant SRV as Servidor
    participant GS as GameState
    participant W as WorldView
    participant P as PlayerView
    participant IP as InterpolatedPosition
    participant CAM as Camera

    SRV->>GS: GameStateResponse (posicion nueva)
    Note over W: en cada frame
    W->>GS: getPlayersModels()
    W->>P: setTarget(posicion nueva)
    P->>IP: setTarget()
    W->>P: update(delta_time)
    P->>IP: approach(delta_time)
    P->>P: animate(delta_time, offset)
    W->>CAM: follow(posicion interpolada del jugador)
    W->>P: projectOntoScreen(camera)
    W->>P: draw(renderer)
```

## Diagrama UML

```mermaid
classDiagram
    direction LR
    class InterpolatedPosition {
        -target : WorldAssetPosition
        -current : WorldAssetPosition
        -snap_distance : float
        +setTarget(pos)
        +approach(delta_time)
        +offsetToTarget()
        +get()
    }
    class EntityView {
        <<abstract>>
        #position : InterpolatedPosition
        #animator : FrameAnimator
        +setTarget(pos)
        +update(delta_time) final
        +projectOntoScreen(camera)
        #animate(delta_time, offset)*
    }
    class Camera {
        +follow(player_pos)
        +isVisible(pos, w, h)
    }

    UIComponent <|-- EntityView
    IUpdatable <|.. EntityView
    EntityView *-- InterpolatedPosition
    EntityView <|-- PlayerView
    EntityView <|-- EnemyView
    EntityView <|-- AnimalView
    ProjectileView *-- InterpolatedPosition
    EntityView ..> Camera : se proyecta
```