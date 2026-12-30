#pragma once
#include "f4_common.h"

// stand-in: ProcessLists (only the AI processing switches are used here)
struct ProcessLists {
    // src: PC_PDB_2019
    enum LevelFlags
    {
        LOW = 1,
        MIDDLELOW,
        MIDDLEHIGH = 4,
        HIGH = 8,
        MIDDLES = 6,
        ALLLOW,
        ALL = 0xf,
    };

    uint8_t pad00[0x34];
    bool m_runMiddleHighProcess;        // 34
    bool m_runMiddleLowProcess;         // 35
    bool m_runSchedules;                // 36
};
