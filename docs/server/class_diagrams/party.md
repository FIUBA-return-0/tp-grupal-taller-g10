## `Party` y sus sistemas

`Party` es un `Thread` que corre el loop de la partida a 60 FPS. En cada tick:

1. Echa a los jugadores a los que no se les pudo mandar algo (`kickFailedConnections`) y les
   avisa con un `KickResponse` (`processPendingKicks`).
2. Saca las requests de `recv_queue` y las despacha con el `PartyVisitor` (`processRequests`).
3. Avanza el movimiento (`MovementSystem::update`) y el estado del mundo (`GameState::update`).
4. Le manda a cada jugador su estado (`sendStateToAll`).

`Party` tiene un método público por cada tipo de request (`move`, `useItem`, `buyItem`,
`sendMessage`, etc.); Cada request la resuelve un handler que recibe una
referencia a `GameState`, y `Party` solo manda la respuesta por `PlayerConnections`.

```mermaid
classDiagram
    direction LR

    class Thread {
        <<abstract>>
        +start()
        +join()
        +stop()
        +run()*
    }

    class Party {
        -shared_ptr~RecvQueue~ recv_queue
        +run()
        +connect(username, queue, party_name, appearances) shared_ptr~RecvQueue~
        +quitParty(QuitPartyRequest)
        +move(MoveRequest)
        +useItem(UseRequest)
        +sendMessage(SendMessageRequest)
        +buyItem(BuyItemRequest)
        -processRequests()
        -sendStateToAll()
        -broadcastDayChanges(DayChanges)
        -kickFailedConnections()
        -saveState()
    }

    class PartyVisitor {
        +visit(XRequest)
    }

    class RequestVisitor {
        <<interface>>
        +visit(XRequest)*
    }

    class ActionParser {
        +dispatch(ActionType, UseRequest) shared_ptr~IParseable~
    }

    class PlayerConnections {
        -unordered_map~string, shared_ptr~SenderQueue~~ queues
        -unordered_map~string, shared_ptr~SenderQueue~~ failed
        +add(username, queue) bool
        +send(username, msg)
        +broadcast(msg)
        +takeFailed() unordered_map
    }

    class MovementSystem {
        -unordered_map~string, Movement~ movements
        +setDirection(username, direction, now) optional~MapChange~
        +update(now) vector~MapChange~
    }

    class Market {
        -unordered_map~NPCType, NonPlayableCharacter~ npcs
        +getCatalog(NPCType) shared_ptr~IParseable~
        +itemTransaction(request) shared_ptr~IParseable~
        +advanceDay()
    }

    class GiftManager {
        -unordered_map~string, Offer~ pending
        +offer(username, pos) pair~string, item_t~
        +answer(receiver, accepted) vector~GiftNotice~
    }

    class CheatHandler {
        +modifyGold(ModifyGoldRequest) shared_ptr~StatusResponse~
        +setHP(SetHPRequest) shared_ptr~StatusResponse~
        +fillBundles()
    }

    class Chatlog {
        -vector~message_t~ history
        +send(message, connected) vector~string~
        +getHistoryFor(username) vector~message_t~
    }

    class PartyStore {
        +save(PartyData)
        +load() optional~PartyData~
    }

    class TOMLParser

    class GameState

    Thread <|-- Party
    RequestVisitor <|-- PartyVisitor
    TOMLParser <|-- PartyStore

    Party *-- PartyVisitor
    Party *-- ActionParser
    Party *-- PlayerConnections
    Party *-- GameState
    Party *-- MovementSystem
    Party *-- Market
    Party *-- GiftManager
    Party *-- CheatHandler
    Party *-- Chatlog
    Party *-- PartyStore

    PartyVisitor o-- Party : despacha a
    ActionParser o-- Party
    ActionParser o-- GameState
    MovementSystem o-- GameState
    Market o-- GameState
    GiftManager o-- GameState
    CheatHandler o-- GameState
```

### Qué hace cada uno

| Clase               | Responsabilidad                                                                                  |
|---------------------|--------------------------------------------------------------------------------------------------|
| `PartyVisitor`      | Recibe cada request de la cola y llama al método de `Party` que le corresponde (patrón Visitor). |
| `ActionParser`      | Traduce un click (`UseRequest`) a acción del juego y arma la respuesta.          |
| `PlayerConnections` | Guarda la cola de envío de cada jugador y envía las respuestas correspondientes. |
| `MovementSystem`    | Guarda la lógica de movimiento de los jugadores.         |
| `Market`            | Compra y venta con los NPCs.                                                                      |
| `GiftManager`       | Gestiona el sistema de regalos.                               |
| `CheatHandler`      | Cheats: oro, vida, energía y completar bundles.                                                   |
| `Chatlog`           | Historial del chat y a quién le llega cada mensaje (broadcast o privado).                          |
| `PartyStore`        | Guarda y carga la partida para manejar la persistencia.                                                          |


