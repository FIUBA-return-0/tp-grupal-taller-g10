## Sistemas de `GameState`

Son clases que colaboran con el `GameState` para manejar toda la lógica del juego. 

```mermaid
classDiagram
    direction LR

    class GameState
    class Farm
    class House
    class CommunityCenter
    class Player

    class DayManager {
        -TimeOfDay time
        -uint16_t current_day
        +update() DayChanges
        +goToBed(username) shared_ptr~StatusResponse~
        +sleep(username) shared_ptr~StatusResponse~
        -startNewDay() DayChanges
    }

    class RewardSystem {
        +donateBundle(Player&, BundleType)
        +rewardEnemyBundleIfCompleted(was_completed)
    }

    class DecorationManager {
        +placeDecoration(Player&, pos, occupied)
        +removeDecoration(Player&, pos)
        +openChest(Player&, pos) Chest&
    }

    class ActionResolver {
        +resolve(username, pos, ClickButton) ActionType
    }

    class GameStateSerializer {
        +save(GameState&) PartyData$
        +restore(GameState&, PartyData)$
    }

    GameState *-- DayManager
    GameState *-- RewardSystem
    GameState *-- DecorationManager
    GameState ..> ActionResolver : resolveAction()
    GameState ..> GameStateSerializer : data() / restoreState()

    DayManager o-- GameState
    ActionResolver o-- GameState
    RewardSystem o-- CommunityCenter
    RewardSystem o-- Farm
    RewardSystem o-- "0..*" Player
    RewardSystem o-- DayManager
    DecorationManager o-- Farm
    DecorationManager o-- "0..*" House
```

### Qué hace cada uno

| Clase                 | Responsabilidad                                                                                          |
|-----------------------|----------------------------------------------------------------------------------------------------------|
| `DayManager`          | Reloj del juego, cambio de día, camas y sueño. Al empezar un día nuevo devuelve los `DayChanges`.         |
| `RewardSystem`        | Cuando se completa un bundle, entrega la recompensa (items, oro, animales, bonus de mercado o de stats).   |
| `DecorationManager`   | Poner y sacar decoraciones, y abrir/cerrar cofres, en la granja o en las casas.            |
| `ActionResolver`      | Decide qué acción es un click según lo que hay en la celda y lo que tiene seleccionado el jugador en la hotbar.          |
| `GameStateSerializer` | Pasa el `GameState` a `PartyData` para guardarlo, y lo restaura al cargar una partida.                   |

