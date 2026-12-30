// Functions of game/magic/SummonCreatureEffect in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include "Setting.h"
#include "Actor.h"
#include "MagicTarget.h"
#include <new>
#include "shared/HandleManager.h"
#include "NiPointer.h"

// @f4 0x140c853d0  game/magic/SummonCreatureEffect.cpp:440
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
// SummonCreatureEffect::Start: picks where the summoned creature appears and starts the placement visual there.
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS



// One slot of the global reference handle table.  src: reasoned
struct HandleEntry
{
    unsigned int uiBits;          // 0x0: age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;   // 0x8
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];   // the handle table of HandleManager

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer, kept copy 0x140023870)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle, NiPointer<T>& aspObject)
    {
        unsigned int uiHandle = ahHandle.iBits;
        if (uiHandle)
        {
            unsigned int uiIndex = uiHandle & 0x1fffff;
            unsigned int uiAge = uiHandle & 0x3e00000;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3e00000) != uiAge
                || (aspObject->m_uiRefCount >> 11) != uiIndex)
                aspObject = 0;
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

// src: PC_PDB_2019 (ActiveEffectReferenceEffectController, 0x48 bytes)
class ActiveEffectReferenceEffectController
{
public:
    virtual ~ActiveEffectReferenceEffectController();
};

// src: PC_PDB_2019 (SummonPlacementEffect, a reference-counted temporary effect, 0xa0 bytes)
class SummonPlacementEffect : public NiRefObject
{
public:
    SummonPlacementEffect(NiPoint3& arLocation, ActiveEffectReferenceEffectController& arController);
    virtual void UnknownVirtual02();
    virtual void UnknownVirtual03();
    virtual void UnknownVirtual04();
    virtual void UnknownVirtual05();
    virtual void UnknownVirtual06();
    virtual void UnknownVirtual07();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual09();
    virtual void UnknownVirtual0A();
    virtual void UnknownVirtual0B();
    virtual void UnknownVirtual0C();
    virtual void UnknownVirtual0D();
    virtual void UnknownVirtual0E();
    virtual void UnknownVirtual0F();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual11();
    virtual void UnknownVirtual12();
    virtual void UnknownVirtual13();
    virtual void UnknownVirtual14();
    virtual void UnknownVirtual15();
    virtual void UnknownVirtual16();
    virtual void UnknownVirtual17();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual19();
    virtual void UnknownVirtual1A();
    virtual void UnknownVirtual1B();
    virtual void UnknownVirtual1C();
    virtual void UnknownVirtual1D();
    virtual void UnknownVirtual1E();
    virtual void UnknownVirtual1F();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual21();
    virtual void UnknownVirtual22();
    virtual void UnknownVirtual23();
    virtual void UnknownVirtual24();
    virtual void UnknownVirtual25();
    virtual void UnknownVirtual26();
    virtual void UnknownVirtual27();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual29();
    virtual void UnknownVirtual2A();
    virtual void UnknownVirtual2B();
    virtual void UnknownVirtual2C();
    virtual void UnknownVirtual2D();
    virtual void UnknownVirtual2E();
    virtual void UnknownVirtual2F();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual31();
    virtual void UnknownVirtual32();
    virtual void UnknownVirtual33();
    virtual void UnknownVirtual34();
    virtual void UnknownVirtual35();
    virtual void UnknownVirtual36();
    virtual void UnknownVirtual37();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual39();
    virtual void StartPlacement();   // src: reasoned (slot 58)

    unsigned char ucPlacementData[0xa0 - 0x10];   // 0x10
};

// src: PC_PDB_2019 (ProcessLists)
class ProcessLists
{
public:
    void AddTempEffect(SummonPlacementEffect* apEffect);
};
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;
Actor* MagicTarget_GetTargetAsActor(MagicTarget* apTarget);   // MagicTarget::GetTargetAsActor

extern const NiPoint3 NiPoint3_ZERO;   // all-zero point
extern SettingT<GameSettingCollection> fSummonDistanceCheckThreshold;

// src: PC_PDB_2019 (ActiveEffect: the reference effect controller at 0x10, the target at 0x58)
class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    virtual void Start();

    void* pUnknown08;                                       // 0x8
    ActiveEffectReferenceEffectController kController;     // 0x10
    unsigned char ucControllerData[0x48 - 0x8];             // 0x18
    MagicTarget* pTarget;                                    // 0x58
    unsigned char ucActiveEffectData[0x98 - 0x60];          // 0x60
};

// src: PC_PDB_2019 (SummonCreatureEffect, 200 bytes)
class SummonCreatureEffect : public ActiveEffect
{
public:
    virtual void Start();
    bool GetBestSummonLocation(Actor* apActor, NiPoint3& arLocation);

    NiPoint3 AppearLocation;                                // 0x98
    NiPoint3 AppearRotation;                                // 0xa4
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hSummonedCreature;   // 0xb0
    NiPointer<SummonPlacementEffect> spSummonVisual;        // 0xb8
    bool bPlacement;                                        // 0xc0
    bool bSummonStarted;                                    // 0xc1
    bool bSummonVisualPlaced;                               // 0xc2
};

// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)

class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = eContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};

// src: PC_PDB_2019 0x140c853d0
void SummonCreatureEffect::Start()
{
    AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(92), false, 0, 0);
    if (pTarget)
    {
        Actor* sptarget = MagicTarget_GetTargetAsActor(pTarget);
        if (sptarget)
        {
            bool bfound = false;
            ActorState* pstate = sptarget;
            unsigned int uiState = pstate->nFlyState;
            if (!(uiState == 0 || uiState == 5) || sptarget->nFlyState == 5)
            {
                NiPointer<Actor> spcombatTarget;
                BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >(sptarget->hCurrentCombatTarget), spcombatTarget);
                if (spcombatTarget)
                    bfound = GetBestSummonLocation(spcombatTarget, AppearLocation);
            }
            if (!bfound)
            {
                NiPoint3& rlocation = AppearLocation;
                if (rlocation.x == NiPoint3_ZERO.x && rlocation.y == NiPoint3_ZERO.y && rlocation.z == NiPoint3_ZERO.z)
                {
                    if (!GetBestSummonLocation(sptarget, rlocation))
                        rlocation = sptarget->data.Location;
                }
                else
                {
                    NiPoint3 kOffset = rlocation - sptarget->data.Location;
                    float fdistSq = kOffset.x * kOffset.x + kOffset.y * kOffset.y + kOffset.z * kOffset.z;
                    float fthreshold = fSummonDistanceCheckThreshold.uValue.f;
                    if (fdistSq < fthreshold * fthreshold)
                    {
                        NiPoint3 defaultLocation;
                        if (GetBestSummonLocation(sptarget, defaultLocation))
                        {
                            NiPoint3 kDefaultOffset = defaultLocation - sptarget->data.Location;
                            float fdefaultSq = kDefaultOffset.x * kDefaultOffset.x + kDefaultOffset.y * kDefaultOffset.y + kDefaultOffset.z * kDefaultOffset.z;
                            if (fdefaultSq > fdistSq)
                                rlocation = defaultLocation;
                        }
                    }
                }
            }
            AppearRotation = sptarget->data.Angle;
            void* pMemory = MemoryManager::Instance().Allocate(sizeof(SummonPlacementEffect), 0, false);
            spSummonVisual = pMemory ? new (pMemory) SummonPlacementEffect(AppearLocation, kController) : 0;
            if (spSummonVisual)
            {
                BSTSingletonSDMBase_pinstanceS_ProcessLists->AddTempEffect(spSummonVisual);
                spSummonVisual->StartPlacement();
            }
        }
    }
}
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
