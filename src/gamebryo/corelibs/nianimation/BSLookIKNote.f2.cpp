// Functions of gamebryo/corelibs/nianimation/BSLookIKNote in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "types/BSAnimNote.h"
#include "types/BSLookIKNote.h"

// @f4 0x141c48d10  gamebryo/corelibs/nianimation/BSLookIKNote.cpp:138
// src: PC_PDB_2019 0x141c48d10




// Two look-IK notes are equal when the note data, the gain and the state all match.
bool BSLookIKNote::IsEqual(NiObject* apObject)
{
    BSLookIKNote* pNote = static_cast<BSLookIKNote*>(apObject);
    return BSAnimNote::IsEqual(apObject) && fGain == pNote->fGain && eState == pNote->eState;
}
