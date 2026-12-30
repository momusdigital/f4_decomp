#pragma once
#include "f4_common.h"

// src: PDB 1.10.155 (struct BSTaskManagerTaskCycleComleteEvent, the size, 0x4 [sic: the PDB's spelling])
struct BSTaskManagerTaskCycleComleteEvent
{
    unsigned int NotifyThread;
};
