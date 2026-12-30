// Functions of Havok/behavior/behavior/statemachine/hkbStateListener in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkbStateListener.h"

// @f4 0x1418bc6f0  Havok/behavior/behavior/statemachine/hkbStateListener.cpp:13

// The base listener cannot be copied.
// src: PC_PDB_2019 0x1418bc6f0
hkbStateListener* hkbStateListener::clone()
{
    return NULL;
}
