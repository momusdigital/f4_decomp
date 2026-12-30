// Workshop
// src: PC_PDB_2019
#pragma once

namespace Workshop
{
    enum StartWorkshopStatus : char
    {
        OK,
        NO_NEARBY_WORKSHOP,
        ALREADY_IN_WORKSHOP_MODE,
        ACTIVATION_BLOCKED,
        SWS_COUNT,
    };
}
