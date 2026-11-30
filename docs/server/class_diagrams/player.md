## `Player`

`Player` guarda la vida, la energía, el oro, la hotbar y la posición del jugador. 

```mermaid
classDiagram
    direction LR

    class Player {
        +position_t position
        +uint8_t selected_slot
        -string username
        -uint16_t current_hp
        -uint16_t current_energy
        -uint16_t gold
        -PlayerState status
        -array~item_t, INVENTORY_SLOTS~ hotbar
        -PlayerConfig config
        +changeMap(destination, pos)
        +takeDamage(amount)
        +updateEnergy(diff)
        +recoverForNewDay()
        +addItem(item_t)
        +take(item_t, max) uint8_t
        +getSelected()
        +consumeItem(slot)
        +updateGold(amount)
        +getCurrentStatus() shared_ptr~PlayerStatusResponse~
        +data() PlayerData
        +restoreState(PlayerData)
    }

    class Map
    class GameState
    class PlayerStatusResponse
    class PlayerData {
        <<struct>>
    }

    GameState *-- "0..*" Player
    Player o-- "1" Map : current_map
    Player ..> PlayerStatusResponse : getCurrentStatus()
    Player ..> PlayerData : data() / restoreState()
```
