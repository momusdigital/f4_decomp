#include "f4_common.h"
#include "Actor.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "enums/SIT_SLEEP_STATE.h"

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

extern unsigned int BSUntypedPointerHandle_21_5_hNull;    // the null handle bits

enum PROCESS_TYPE { kHigh = 0, kMiddleHigh = 1, kMiddleLow = 2, kLow = 3 };

// src: PC_PDB_2019 (class key); only what this function needs
class AIProcess {
public:
    int GetProcessLevel() const { return ucProcessLevel; }
    PROCESS_TYPE GetLevel() const { return static_cast<PROCESS_TYPE>(ucProcessLevel); }

    char acUnknown000[0xdf];
    unsigned char ucProcessLevel;     // 0xdf
};

ObjectRefHandle* TESObjectREFR_GetHandle(TESObjectREFR* apRef, ObjectRefHandle* apResult);                 // TESObjectREFR::GetHandle (returns by value)
void AIProcess_SetFurniture(AIProcess* apProcess, Actor& arActor, const ObjectRefHandle* apFurniture);     // AIProcess::SetFurniture (handle by value; it has a copy ctor)
unsigned int* AIProcess_GetCurrentFurniture(AIProcess* apProcess, unsigned int* apResult);                       // AIProcess::GetOccupiedFurniture
bool AIProcess_CalculateFurnitureEntryPointandAnimation(AIProcess* apProcess, Actor& arActor, bool abFlag);                           // AIProcess::CalculateFurnitureEntryPointandAnimation
unsigned int AIProcess_GetFurnitureIndex(const AIProcess* apProcess);                                          // AIProcess::GetFurnitureIndex
bool TESObjectREFR_SetMarkerReserved(TESObjectREFR* apRef, unsigned int auiIndex, Actor* apActor, bool abReserve, bool abFlag);  // TESObjectREFR::SetMarkerReserved
void AIProcess_ClearFurniture(AIProcess* apProcess, Actor& arActor, int aeSitSleepState);                   // AIProcess::ClearFurniture

// src: PC_PDB_2019 0x140d79b80
// Actor::ReserveFurniture (Actor.h does not declare it)
bool Actor::ReserveFurniture(TESObjectREFR* apFurniture)
{
    bool bResult = false;
    int iLevel = pCurrentProcess ? pCurrentProcess->GetProcessLevel() : 0;
    if (iLevel <= 1) {
        ObjectRefHandle kHandle;
        AIProcess_SetFurniture(pCurrentProcess, *this, TESObjectREFR_GetHandle(apFurniture, &kHandle));
        if (*AIProcess_GetCurrentFurniture(pCurrentProcess, &kHandle.iBits) != BSUntypedPointerHandle_21_5_hNull
            && AIProcess_CalculateFurnitureEntryPointandAnimation(pCurrentProcess, *this, false)) {
            bResult = TESObjectREFR_SetMarkerReserved(apFurniture, AIProcess_GetFurnitureIndex(pCurrentProcess), this, true, false);
            if (!bResult)
                AIProcess_ClearFurniture(pCurrentProcess, *this, SIT_SLEEP_COUNT);
        }
    }
    return bResult;
}
