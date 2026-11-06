# Return 0; Valley (client)

## 1. Entendiendo el flujo
### Interfaces principales
#### [IRenderable](../ui/i_renderable.h)
Método principal:
```cpp
void draw(SDL2pp::Renderer& renderer)
```

La implementan todos los UIComponents, panels, screens y toda cosa que use el renderer para mostrarse, esto hace que, por polimorfismo, todo lo que se meta a un panel, cuando se hace panel.draw, se dibuje.

#### [IEventHandler](../input/i_event_handler.h)
Método principal:
```cpp
bool handleEvent(const SDL_Event& event)
```

La implementa todo el arbol de eventos, haciendo que lo que llega desde el `EventPumper`, por polimorfismo, pasa para la Screen (excepto por los globalCommands (`F11`)), de la Screen a los panels, etc.
