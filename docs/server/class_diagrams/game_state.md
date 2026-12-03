## `GameState`

`GameState` es el estado completo de la partida. Con las acciones que recibe de `Party` y los cambios que ocurren constantemente, actualiza el estado de juego para todos los jugadores.


```mermaid
classDiagram
    direction LR

    class GameState {
        -unordered_map~string, PlayerData~ saved_players
        +addPlayer(username) bool
        +removePlayer(username)
        +getPlayer(username) Player&
        +update() DayChanges
        +getGameState(username) shared_ptr~GameStateResponse~
        +resolveAction(username, pos, ClickButton) ActionType
        +plant(username, pos) ItemType
        +harvest(username, pos)
        +attack(username, pos)
        +donateBundle(username, BundleType)
        +placeDecoration(username, pos)
        +data() PartyData
        +restoreState(PartyData)
    }

    class Player
    class DayManager
    class Farm
    class Town
    class CommunityCenter
    class Dungeon
    class House
    class Map
    class RewardSystem
    class DecorationManager
    class ActionResolver
    class GameStateSerializer

    GameState *-- "0..*" Player
    GameState *-- DayManager
    GameState *-- Farm
    GameState *-- Town
    GameState *-- CommunityCenter
    GameState *-- Dungeon
    GameState *-- "0..*" House
    GameState *-- "0..*" Map : bundle_rooms
    GameState *-- RewardSystem
    GameState *-- DecorationManager
    GameState ..> ActionResolver : resolveAction()
    GameState ..> GameStateSerializer : data() / restoreState()
```

