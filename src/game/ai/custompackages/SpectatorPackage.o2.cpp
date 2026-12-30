// Functions of game/ai/custompackages/SpectatorPackage in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "TESObjectREFR.h"
#include "types/TESPackage.h"

// @f4 0x140f59c70  game/ai/custompackages/SpectatorPackage.cpp:506
namespace ns_SpectatorPackage_LookAtCombatants {
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis() throw();

    volatile long refCount;
};


class Actor
{
public:
    char pad00[0x1a];
    uint8_t baseType;
    char pad1b[5];
    BSHandleRefObject refObject;
    char pad30[0x2d0];
    class AIProcess* pCurrentProcess;
};

class AIProcess
{
public:
    void SetActionHeadTrackTarget(Actor* apActor, TESObjectREFR* apTarget);
    void ClearActionHeadTrackTarget(Actor* apActor, bool abSkipDelay);
};

struct ActorHandle
{
    uint32_t index;
};

struct NiPointerActor
{
    Actor* object;
};

__declspec(noalias) bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle& handle, NiPointerActor& out) throw();

struct SpectatorThreatInfo
{
    uint32_t pad0;
    ActorHandle hActor;
    char pad08[0x18];
};

struct SpectatorThreatArray
{
    SpectatorThreatInfo* data;
    uint32_t capacity;
    uint32_t pad10;
    uint32_t size;
};


class SpectatorPackage : public TESPackage
{
public:
    void LookAtCombatants(Actor* apActor, bool bflag);

    char pad_c8[0xf0 - 0xc8];
    SpectatorThreatArray ThreatInfoList;
};

// src: PC_PDB_2019 0x140f59c70
void SpectatorPackage::LookAtCombatants(Actor* apActor, bool bflag)
{
    NiPointerActor sptarget;
    Actor* target = 0;
    Actor* valid = 0;
    if (bflag && ThreatInfoList.size > 0)
    {
        ActorHandle handle;
        handle.index = ThreatInfoList.data[0].hActor.index;
        sptarget.object = valid;
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(handle, sptarget);
        target = sptarget.object;
        valid = target;
        if (valid)
        {
            valid = target->baseType == 0x41 ? target : 0;
            if (valid)
            {
                apActor->pCurrentProcess->SetActionHeadTrackTarget(apActor, (TESObjectREFR*)valid);
                BSHandleRefObject* ref = &target->refObject;
                long oldRef = _InterlockedExchangeAdd(&ref->refCount, -1);
                if (((oldRef - 1) & 0x3ff) == 0)
                    ref->DeleteThis();
                return;
            }
            BSHandleRefObject* ref = &target->refObject;
            long oldRef = _InterlockedExchangeAdd(&ref->refCount, -1);
            if (((oldRef - 1) & 0x3ff) == 0)
                ref->DeleteThis();
        }
    }
    apActor->pCurrentProcess->ClearActionHeadTrackTarget(apActor, true);
}
}   // namespace ns_SpectatorPackage_LookAtCombatants
