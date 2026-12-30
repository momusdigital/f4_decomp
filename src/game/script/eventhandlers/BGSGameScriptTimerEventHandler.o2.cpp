// Functions of game/script/eventhandlers/BGSGameScriptTimerEventHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"

// @f4 0x142bfba60
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameScriptTimerEventHandler()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}

// @f4 0x142bfbaf0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSGameScriptTimerEventHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptTimerEventHandler() { BSFixedString_dtor(&sBaseObjectNameC_BGSGameScriptTimerEventHandler); }

// @f4 0x142bfbb00
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSGameScriptTimerEventHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptTimerEventHandler() { BSFixedString_dtor(&sEmptyStateNameC_BGSGameScriptTimerEventHandler); }

// @f4 0x142bfbb10
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnTimerEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnTimerEventC() { BSFixedString_dtor(&sOnTimerEventC); }

// @f4 0x142bfbb20
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnTimerGameTimeEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnTimerGameTimeEventC() { BSFixedString_dtor(&sOnTimerGameTimeEventC); }

// @f4 0x142bfbb30
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSGameScriptTimerEventHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptTimerEventHandler() { BSFixedString_dtor(&sSelfVarNameC_BGSGameScriptTimerEventHandler); }

// @f4 0x142bfbb40
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSGameScriptTimerEventHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptTimerEventHandler() { BSFixedString_dtor(&sStateVarNameC_BGSGameScriptTimerEventHandler); }

// @f4 0x142bfbb50
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSGameScriptTimerEventHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptTimerEventHandler() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSGameScriptTimerEventHandler); }
