// BGSSandbox
// src: PC_PDB_2019
#pragma once

namespace BGSSandbox
{
    enum STATE
    {
        STATE_MOVING_TO_SANDBOX_AREA,
        STATE_GETTING_UP,
        STATE_MOVING,
        STATE_DOINGSTUFF,
        STATE_TESTING_FURNITURE_PATHS,
        NUM_STATES,
    };

    enum PROCEDURE
    {
        PROCEDURE_NONE = -1,
        PROCEDURE_SIT,
        PROCEDURE_SLEEP,
        PROCEDURE_EAT,
        PROCEDURE_EAT_SITTING,
        PROCEDURE_WANDER,
        PROCEDURE_USE_IDLE_MARKER,
        PROCEDURE_OTHER_FURNITURE,
        NUM_PROCEDURES,
    };
}
