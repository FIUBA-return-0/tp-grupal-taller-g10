#ifndef OPCODES_H
#define OPCODES_H

enum Opcode {
    MOVE = 0,
    CREATE,
    JOIN,
    PLAYER_STATUS,
    NPC,
    GAME_STATE,
    SELECT_SLOT,
    SEND_MESSAGE,
    RECEIVE_MESSAGE,
    GET_CATALOG,
    NPC_INTERACT,
    OPEN_CHAT,
    GET_MAP,
    BUY_ITEM,
    FERTILIZE_EARTH
};

#endif
