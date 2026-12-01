## El mundo: lugares y mapas

Cada lugar del mundo (`Farm`, `Town`, `House`, `CommunityCenter`, cada nivel del `Dungeon`) es
dueño de su propio `Map`, que tiene las celdas bloqueadas, la tierra trabajada, los teleports y
los items dropeados. El lugar agrega lo que es propio de él: la granja los cultivos y animales, el
centro comunitario los bundles, la mina los enemigos y minerales.


```mermaid
classDiagram
    direction TB

    class GameState

    class Map {
        -unordered_set~position_t~ blocked_cells
        -unordered_set~position_t~ fertilized_cells
        -unordered_set~position_t~ planted_cells
        -unordered_map~position_t, Teleport~ teleports
        -unordered_map~position_t, vector~dropped_item_t~~ dropped_items
        +move_player(Player&, offset_x, offset_y) position_t
        +plant(pos)
        +dropItem(pos, drop)
        +pickDrop(Player&)
    }

    class Decoratable {
        <<abstract>>
        #Decorations decorations
        #decoratedMap() Map&*
        +placeDecoration(config, pos, id, occupied, owner)
        +removeDecoration(pos) ItemType
        +chestAt(pos) Chest&
    }

    class Farm {
        +plant(pos, Crop)
        +harvestAt(pos) Harvest
        +updateDay() DayChanges
        +updateAnimals()
    }

    class House {
        -bool decoratable
        +data() HouseData
    }

    class Town

    class CommunityCenter {
        -CropsBundle crops_bundle
        -MetalsBundle metals_bundle
        -AnimalProductsBundle animal_products_bundle
        -MoneyBundle money_bundle
        -EnemyBundle enemy_bundle
        +donate(Player&, BundleType) bool
        +collect(BundleType) Reward
        +isCompleted(BundleType) bool
        +allCompleted() bool
    }

    class Dungeon {
        -EnemySpawner spawner
        +update(players, config, ids)
        +damageEnemy(level, pos, dmg) HitResult$
        +hitMineral(level, player, pos, players, config, ids)
    }

    class DungeonLevel {
        <<struct>>
        +vector~Projectile~ projectiles
        +Mine mine
    }

    class Crop {
        +water()
        +update()
    }

    class Animal
    class Enemy

    GameState *-- Farm
    GameState *-- Town
    GameState *-- CommunityCenter
    GameState *-- Dungeon
    GameState *-- "0..*" House

    Decoratable <|-- Farm
    Decoratable <|-- House

    Farm *-- Map
    Town *-- Map
    House *-- Map
    CommunityCenter *-- Map
    Dungeon *-- "10" DungeonLevel
    DungeonLevel *-- Map
    DungeonLevel *-- "0..*" Enemy

    Farm *-- "0..*" Crop
    Farm *-- "0..*" Animal
```

### Qué hace cada uno

| Clase             | Responsabilidad                                                                                           |
|-------------------|-----------------------------------------------------------------------------------------------------------|
| `Map`             | Celdas de un mapa: por dónde se puede caminar, tierra fertilizada/plantada, teleports e items dropeados.   |
| `Decoratable`     | Decoraciones de un mapa.    |
| `Farm`            | Cultivos, animales y decoraciones de la granja. `updateDay()` seca la tierra y hace crecer los cultivos.  |
| `House` / `Town`  | Mapas de las casas y del pueblo.                                                        |
| `CommunityCenter` | Progreso de los bundles y las recompensas de cada uno.                                                    |
| `Dungeon`         | Los 10 niveles de la dungeon: enemigos, proyectiles y minerales.                                             |


