// PositionPlayerEvent: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct PositionPlayerEvent
{
public:
    // src: PC_PDB_2019
    enum EVENT_TYPE
    {
        PRE_POSITION_PLAYER,
        POSITION_PLAYER_PRE_UPDATE_PACKAGES,
        POSITION_PLAYER_POST_UPDATE_PACKAGES,
        POST_POSITION_PLAYER,
        FINISH_POSITION_PLAYER,
    };

    int eType;   // 0x0
    bool bNoLoadScreen;   // 0x4
};   // 0x8
