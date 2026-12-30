#include "f4_common.h"
#include "BSSimpleList.h"
#include "ActorPackage.h"
#include "TESForm.h"
#include "Actor.h"
#include "NiPointer.h"
#include "shared/HandleManager.h"
#include "types/BGSIdleCollection.h"
#include "types/ExtraDataList.h"
#include "types/MiddleLowProcessData.h"
#include "types/MiddleHighProcessData.h"
#include "types/HighProcessData.h"
#include "types/PACKAGE_DATA.h"
#include "types/PACK_SCHED_DATA.h"

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;



// One slot of the engine's handle table.
struct HandleEntry
{
    unsigned int iBits;
    BSHandleRefObject* pPointer;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arOut)
    {
        unsigned int uiBits = arHandle.iBits;
        if (uiBits) {
            unsigned int uiIndex = uiBits & 0x1fffff;
            unsigned int uiAge = uiBits & 0x3e00000;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arOut = rEntry.pPointer ? static_cast<T*>(rEntry.pPointer) : 0;
            if (!(rEntry.iBits & 0x4000000) || (rEntry.iBits & 0x3e00000) != uiAge || (arOut->m_uiRefCount >> 11) != uiIndex) {
                arHandle.iBits = 0;
                arOut = 0;
            }
        } else {
            arOut = 0;
        }
        return arOut != 0;
    }
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arOut)
    {
        unsigned int uiBits = arHandle.iBits;
        if (uiBits) {
            unsigned int uiIndex = uiBits & 0x1fffff;
            unsigned int uiAge = uiBits & 0x3e00000;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arOut = rEntry.pPointer ? static_cast<T*>(rEntry.pPointer) : 0;
            if (!(rEntry.iBits & 0x4000000) || (rEntry.iBits & 0x3e00000) != uiAge || (arOut->m_uiRefCount >> 11) != uiIndex)
                arOut = 0;
        } else {
            arOut = 0;
        }
        return arOut != 0;
    }
};

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefHandleManager;

// The reference a handle names, held for the length of an expression.
static inline NiPointer<TESObjectREFR> GetRefFromHandle(const ObjectRefHandle& arHandle)
{
    NiPointer<TESObjectREFR> spRef;
    RefHandleManager::GetSmartPointer(arHandle, spRef);
    return spRef;
}

// Looks an object up by a copy of its handle.
template <class T>
static inline bool LookupByHandle(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahHandle, NiPointer<T>& arOut)
{
    return BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(static_cast<const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >&>(ahHandle), arOut);
}

enum PACKAGE_OBJECT_TYPE
{
    PACKAGE_OBJECT_TYPE_NONE = 0
};

enum PACK_TARG_TYPE
{
    PACK_TARG_TYPE_REF = 0,
    PACK_TARG_TYPE_ALIAS = 3
};

class AIProcess;
class PackageLocation;

// src: PC_PDB_2019 (PackageTarget)
class PackageTarget
{
    friend class AIProcess;

public:
    PACK_TARG_TYPE GetTargType() const;
    PACKAGE_OBJECT_TYPE GetTargObjectType() const;

private:
    ObjectRefHandle GetTargReference() const;
};



// src: PC_PDB_2019 (TESPackage)
class TESPackageData;
class TESConditionItem;
class TESCombatStyle;
class TESQuest;
class TESPackage : public TESForm
{
public:
    virtual bool IsActorAtLocation(Actor* apActor, bool abIgnoreDistance, float afExtraRadius, bool abInFurniture);   // slot 74 (+0x250)
    virtual void unresolved_vfunc_75();   // slot 75 (+0x258)
    virtual bool unresolved_vfunc_76(Actor* apActor, bool abA);   // slot 76 (+0x260)

    int GetInitialTargetCount();
    float GetPackageRadiusActorToRefTarget(Actor* apActor, bool abA);
    PackageLocation* GetPackageSearchLocation();
    static PACKAGE_OBJECT_TYPE GetObjectTypeFromForm(TESForm* apForm);

    PACKAGE_DATA PackData;              // 0x20
    TESPackageData* pPackData;                    // 0x30
    PackageLocation* pPackLoc;          // 0x38
    PackageTarget* pPackTarg;           // 0x40
    BGSIdleCollection* pIdleCollection;              // 0x48
    PACK_SCHED_DATA packSched;          // 0x50
    TESConditionItem* packConditions;               // 0x60
    TESCombatStyle* pCombatStyle;                 // 0x68
    TESQuest* pOwnerQuest;                  // 0x70
    unsigned char OnBegin[0x18];        // 0x78
    unsigned char OnEnd[0x18];          // 0x90
    unsigned char OnChange[0x18];       // 0xa8
    int ePROCEDURE_TYPE;                // 0xc0
    unsigned int uiRefCount;            // 0xc4
};


class TESBoundObject;

// src: PC_PDB_2019 (ObjectstoAcquire)
struct ObjectstoAcquire
{
    ObjectRefHandle hRef;        // 0x0
    TESBoundObject* pObject;     // 0x8
    int iamount;                 // 0x10
    int iWantValue;              // 0x14
    ExtraDataList* spExtra;               // 0x18
    int eType;                   // 0x20
    bool bSteal;                 // 0x24
    bool bKill;                  // 0x25
};

ObjectstoAcquire* ObjectstoAcquire_scalar_deleting_dtor(ObjectstoAcquire* apObject, unsigned int auiFlags);

// src: PC_PDB_2019 (PlayerCharacter)
class PlayerCharacter : public Actor
{
public:
    bool IsSleepingorResting();
    void InterruptSleep();

    unsigned char pad_490[0x96c];
    unsigned char ucPlayerFlags;   // 0xdfc
};

// The reference's virtual slots, as far as this needs them.  src: PC_PDB_2019 (TESObjectREFR vtable)
class RefSlots : public TESObjectREFR
{
public:
    virtual void unresolved_vfunc_74();
    virtual void unresolved_vfunc_75();
    virtual void unresolved_vfunc_76();
    virtual void unresolved_vfunc_77();
    virtual void unresolved_vfunc_78();
    virtual void unresolved_vfunc_79();
    virtual void unresolved_vfunc_80();
    virtual void unresolved_vfunc_81();
    virtual void unresolved_vfunc_82();
    virtual void unresolved_vfunc_83();
    virtual void unresolved_vfunc_84();
    virtual void unresolved_vfunc_85();
    virtual void unresolved_vfunc_86();
    virtual void unresolved_vfunc_87();
    virtual void unresolved_vfunc_88();
    virtual void unresolved_vfunc_89();
    virtual void unresolved_vfunc_90();
    virtual void unresolved_vfunc_91();
    virtual void unresolved_vfunc_92();
    virtual void unresolved_vfunc_93();
    virtual void unresolved_vfunc_94();
    virtual void unresolved_vfunc_95();
    virtual void unresolved_vfunc_96();
    virtual void unresolved_vfunc_97();
    virtual void unresolved_vfunc_98();
    virtual void unresolved_vfunc_99();
    virtual void unresolved_vfunc_100();
    virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102();
    virtual void unresolved_vfunc_103();
    virtual void unresolved_vfunc_104();
    virtual void unresolved_vfunc_105();
    virtual void unresolved_vfunc_106();
    virtual void unresolved_vfunc_107();
    virtual void unresolved_vfunc_108();
    virtual void unresolved_vfunc_109();
    virtual void unresolved_vfunc_110();
    virtual void unresolved_vfunc_111();
    virtual void unresolved_vfunc_112();
    virtual void unresolved_vfunc_113();
    virtual void unresolved_vfunc_114();
    virtual void unresolved_vfunc_115();
    virtual void unresolved_vfunc_116();
    virtual void unresolved_vfunc_117();
    virtual void unresolved_vfunc_118();
    virtual void unresolved_vfunc_119();
    virtual void unresolved_vfunc_120();
    virtual void unresolved_vfunc_121();
    virtual void unresolved_vfunc_122();
    virtual void unresolved_vfunc_123();
    virtual void unresolved_vfunc_124();
    virtual void unresolved_vfunc_125();
    virtual void unresolved_vfunc_126();
    virtual void unresolved_vfunc_127();
    virtual void unresolved_vfunc_128();
    virtual void unresolved_vfunc_129();
    virtual void unresolved_vfunc_130();
    virtual void unresolved_vfunc_131();
    virtual void unresolved_vfunc_132();
    virtual void unresolved_vfunc_133();
    virtual void unresolved_vfunc_134();
    virtual void unresolved_vfunc_135();
    virtual void unresolved_vfunc_136();
    virtual void unresolved_vfunc_137();
    virtual void unresolved_vfunc_138();
    virtual void unresolved_vfunc_139();
    virtual void unresolved_vfunc_140();
    virtual void unresolved_vfunc_141();
    virtual void unresolved_vfunc_142();
    virtual void unresolved_vfunc_143();
    virtual void unresolved_vfunc_144();
    virtual void unresolved_vfunc_145();
    virtual void unresolved_vfunc_146();
    virtual void unresolved_vfunc_147();
    virtual void unresolved_vfunc_148();
    virtual void unresolved_vfunc_149();
    virtual void unresolved_vfunc_150();
    virtual void unresolved_vfunc_151();
    virtual void unresolved_vfunc_152();
    virtual void unresolved_vfunc_153();
    virtual void unresolved_vfunc_154();
    virtual void unresolved_vfunc_155();
    virtual void unresolved_vfunc_156();
    virtual void unresolved_vfunc_157();
    virtual void unresolved_vfunc_158();
    virtual void unresolved_vfunc_159();
    virtual void unresolved_vfunc_160();
    virtual void unresolved_vfunc_161();
    virtual void unresolved_vfunc_162();
    virtual void unresolved_vfunc_163();
    virtual void unresolved_vfunc_164();
    virtual void unresolved_vfunc_165();
    virtual void unresolved_vfunc_166();
    virtual void unresolved_vfunc_167();
    virtual void unresolved_vfunc_168();
    virtual void unresolved_vfunc_169();
    virtual void unresolved_vfunc_170();
    virtual void unresolved_vfunc_171();
    virtual void unresolved_vfunc_172();
    virtual void unresolved_vfunc_173();
    virtual void unresolved_vfunc_174();
    virtual void unresolved_vfunc_175();
    virtual void unresolved_vfunc_176();
    virtual void unresolved_vfunc_177();
    virtual void unresolved_vfunc_178();
    virtual void unresolved_vfunc_179();
    virtual void unresolved_vfunc_180();
    virtual void unresolved_vfunc_181();
    virtual void unresolved_vfunc_182();
    virtual void unresolved_vfunc_183();
    virtual void unresolved_vfunc_184();
    virtual void unresolved_vfunc_185();
    virtual void unresolved_vfunc_186();
    virtual void unresolved_vfunc_187();
    virtual void unresolved_vfunc_188();
    virtual void unresolved_vfunc_189();
    virtual void unresolved_vfunc_190();
    virtual void unresolved_vfunc_191();
    virtual bool IsDead(bool abNotEssential) const;   // slot 192 (+0x600)
};

enum PROCESS_TYPE
{
    PROCESS_TYPE_NONE = -1
};

// The form as an actor, or null when it is not one.
static inline Actor* AsActor(TESObjectREFR* apRef)
{
    return apRef->cFormType == 0x41 ? static_cast<Actor*>(apRef) : 0;
}

// Tests one bit of a flag word by its number.
static inline bool TestFlagBit(const unsigned int& auiFlags, unsigned int auiBit)
{
    return ((auiFlags >> auiBit) & 1) != 0;
}

extern PlayerCharacter* pPlayer_2;
extern ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;
extern float real_43960000;
extern float real_bf800000;

bool TESObjectREFR_ActivateRef(TESObjectREFR* apRef, TESObjectREFR* apActivator, TESBoundObject* apObject, int aiCount, bool abA, bool abB, bool abC);
float TESObjectREFR_GetDistanceSqFromReference(const TESObjectREFR* apRef, const TESObjectREFR* apOther, bool abA, bool abB, bool abC);
PROCESS_TYPE Actor_GetCurrentProcessType(const Actor* apActor);
bool Actor_SetPathfindingGoal_TESObjectREFR(Actor* apActor, TESObjectREFR* apGoal, float afRadius, void* apAvoid);
bool Actor_IsPathing(const Actor* apActor);

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    bool SetTargetForPackage(Actor* apActor);
    void AddToProcedureIndexRunning(Actor* apActor, int aiAmount);
    bool EnterCombat(Actor* apActor, Actor* apTarget, Actor* apOther);
    void ClearTarget_MiddleHigh();

private:
    bool ProcessActivate_Low(Actor* apActor, bool abInterateindex);

public:
    MiddleLowProcessData* pMiddleLow;                  // 0x0
    MiddleHighProcessData* pMiddleHigh;                 // 0x8
    HighProcessData* pHigh;                       // 0x10
    ActorPackage CurrentPackage;       // 0x18
    unsigned char pad_048[0x18];
    int iNumberItemsActivate;          // 0x60
    unsigned char pad_064[0x24];
    ObjectstoAcquire* pAcquireObject;  // 0x88
    unsigned char pad_090[0x2c];
    ObjectRefHandle hTarget;           // 0xbc
};

// src: PC_PDB_2019 0x140e2fb40
bool AIProcess::ProcessActivate_Low(Actor* apActor, bool abInterateindex)
{
    TESPackage* pPackage = CurrentPackage.pPackage;
    NiPointer<TESObjectREFR> sptarget;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, sptarget);
    if (!sptarget || TestFlagBit(sptarget->iFormFlags, 5)) {
        SetTargetForPackage(apActor);
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, sptarget);
    }
    if (!sptarget) {
        if (abInterateindex)
            AddToProcedureIndexRunning(apActor, 2);
        goto fail;
    }

    PackageTarget* pPackTarg = pPackage->pPackTarg;
    if (pPackTarg->GetTargType() == PACK_TARG_TYPE_REF || pPackTarg->GetTargType() == PACK_TARG_TYPE_ALIAS)
        iNumberItemsActivate = 0;
    if (pPackage->PackData.cPackType == 9 && !pPackage->IsActorAtLocation(apActor, false, real_43960000, false))
        AddToProcedureIndexRunning(apActor, -2);

    float fRadius = CurrentPackage.pPackage->GetPackageRadiusActorToRefTarget(apActor, false);
    bool bProcessChanged = false;
    if (TESObjectREFR_GetDistanceSqFromReference(apActor, sptarget, false, false, true) > fRadius * fRadius && !Actor_IsPathing(apActor)) {
        PROCESS_TYPE eProcessType = Actor_GetCurrentProcessType(apActor);
        if (!Actor_SetPathfindingGoal_TESObjectREFR(apActor, sptarget, real_bf800000, 0))
            goto fail;
        if (Actor_GetCurrentProcessType(apActor) != eProcessType)
            bProcessChanged = true;
    }
    if (!bProcessChanged) {
    if (!pPackage->unresolved_vfunc_76(apActor, false))
        goto fail;

    if (abInterateindex) {
        TESBoundObject* pObject = 0;
        bool bDead = false;
        int iCount = 1;
        if (pAcquireObject) {
            NiPointer<TESObjectREFR> spref;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pAcquireObject->hRef, spref);
            if (!spref || static_cast<RefSlots*>(static_cast<TESObjectREFR*>(spref))->IsDead(false) || !AsActor(spref)) {
                pObject = pAcquireObject->pObject;
                iCount = pAcquireObject->iamount;
                iNumberItemsActivate -= iCount;
                if (static_cast<RefSlots*>(static_cast<TESObjectREFR*>(spref))->IsDead(false))
                    bDead = true;
            }
            if (iNumberItemsActivate <= 0)
                AddToProcedureIndexRunning(apActor, 2);
        }

        if (AsActor(sptarget) && !bDead) {
            if (!AsActor(sptarget))
                return true;
            if (sptarget == pPlayer_2 && pPlayer_2->IsSleepingorResting() && !(pPlayer_2->ucPlayerFlags & 8)) {
                pPlayer_2->InterruptSleep();
                goto fail;
            }
            ObjectstoAcquire* pAcquire = pAcquireObject;
            if (pAcquire) {
                if (pAcquire->bKill) {
                    EnterCombat(apActor, AsActor(sptarget), 0);
                    return true;
                }
                if (!pAcquire->bSteal)
                    return true;
                TESObjectREFR_ActivateRef(sptarget, apActor, pAcquire->pObject, iCount, false, false, false);
                if (pAcquireObject)
                    ObjectstoAcquire_scalar_deleting_dtor(pAcquireObject, 1);
                pAcquireObject = 0;
                if (pMiddleHigh)
                    ClearTarget_MiddleHigh();
                else
                    hTarget = BSUntypedPointerHandle_21_5_hNull;
                return true;
            }
            if (sptarget == pPlayer_2)
                return true;
            AddToProcedureIndexRunning(apActor, 2);
            goto fail;
        }
        TESObjectREFR_ActivateRef(sptarget, apActor, pObject, iCount, false, false, false);
        if (pAcquireObject)
            ObjectstoAcquire_scalar_deleting_dtor(pAcquireObject, 1);
        pAcquireObject = 0;
        if (pMiddleHigh)
            ClearTarget_MiddleHigh();
        else
            hTarget = BSUntypedPointerHandle_21_5_hNull;
        AddToProcedureIndexRunning(apActor, 2);
        return true;
    }

    if (!AsActor(sptarget)) {
        TESObjectREFR_ActivateRef(sptarget, apActor, 0, 1, false, false, false);
        return true;
    }
    if (pPackage->PackData.cPackType == 2) {
        apActor->pCurrentProcess->AddToProcedureIndexRunning(apActor, 2);
        return true;
    }
    if (sptarget == pPlayer_2 && pPlayer_2->IsSleepingorResting() && !(pPlayer_2->ucPlayerFlags & 8)) {
        pPlayer_2->InterruptSleep();
    fail:
        return false;
    }
    return true;

    }
    return true;
}
