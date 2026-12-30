// Functions of game/ai/ActionInterpreter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "TESObjectREFR.h"
#include "TESForm.h"

// @f4 0x140d6d820  game/ai/ActionInterpreter.cpp:22
char* BSFixedString_QString(char*);
char* TESIdleManager_GetIdleToPlay_BGSActionData(char*, char*);
extern char* BSTSingletonSDMBase_pinstanceS_TESIdleManager;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool ActionInterpreter_InterpretAction(char* arData)
{
    char* result1 = BSFixedString_QString((arData + 0x28));
    if (result1 != 0) {
        uint8_t value2 = *result1;
        if (value2 != 0) {
            return true;
        }
        char* value3 = BSTSingletonSDMBase_pinstanceS_TESIdleManager;
        char* result4 = TESIdleManager_GetIdleToPlay_BGSActionData(value3, arData);
        bool value5 = result4 != 0;
        if (value5 == 0) {
            *reinterpret_cast<uint32_t*>((arData + 0x38)) = 0xFFFFFFFF;
        }
        return value5;
    }
    char* value6 = BSTSingletonSDMBase_pinstanceS_TESIdleManager;
    char* result7 = TESIdleManager_GetIdleToPlay_BGSActionData(value6, arData);
    bool value8 = result7 != 0;
    if (value8 == 0) {
        *reinterpret_cast<uint32_t*>((arData + 0x38)) = 0xFFFFFFFF;
    }
    return value8;
}
