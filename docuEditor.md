# Editor

La idea es la siguiente: el editor va a ser un estilo de drag&drop tipo _super mario maker_ donde todo es basicamente
una grilla gigante en el que el usuario puede elegir del costado una serie de "bloques" que va a poder usar para poner
en el mapa.
![img.png](img.png)

cuando se termine de editar un escenario ( granja, dungeon, centro comercial, etc) se va a pasar a otro. esto es
obligatorio ya que todos los mapas tienen estos componentes, por ende si el jugador quiere crear un mapa tiene que crear
**TODOS** los distintos escenarios.

En cuanto a lógica seria en principio simple por que lo que nosotros ponemos en cada espacio se va a traducir a una
matriz de _tiles_ que va a tener un `TileId` para cada una. Esto es lo que se va a expotar ( no se bien en que formato
de momento algo tipo hexadecimal, obj,json una cosa así).

```C++
using TileId = uint16_t me parece mas que suficiente

struct TileCell {
    TileId id;
};

struct TileDefinition {
    TextureID texture;
    bool can_be_farmed;
    bool is_collisionable;
    bool is_walkable;
};
// lo debería tener tanto el server como el cliente.
std::unordered_map<TileId,TileDefinition> tile_definitions;
```

> A pensar: podríamos tener distintas capas con distintas matrices ? una que sea para el terreno en sí, otra para
> decorations ( plantitas cositas asi ), otra para spawners (?), no se.

Respecto a pedir todos los escenarios antes de que permita exportar, se me ocurre:

```c++
enum Class ScenarioType{
    Granja,
    Dungeon,
    Centro
};

struct Scenario {
    ScenarioType type;
    Map map; // -> lo que va a diseñar el usuario
};

struct World {
    std::vector<Scenario> scenarios;
};
```

Lo bueno de esto es que el drag and drop basicamente sería calcular en que celda le corresponde caer y que al momento de
droppearlo, ponga el id de lo que droppeo en esa celda y chau.