#include "f4_common.h"
#define BSTARRAY_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "AITimer.h"
#include "ActorPackage.h"
#include "BSPointerHandle.h"
#include "BSSimpleList.h"
#include "Actor.h"
#include "BSScrapArray.h"
#include "NiPointer.h"
#include "Setting.h"
#include "shared/TESPackageData.h"
#include "types/TESCombatStyle.h"
#include "types/BGSIdleCollection.h"
#include "types/TESConditionItem.h"
#include "types/Calendar.h"
#include "types/PackageLocation.h"
#include "types/ExtraDataList.h"
#include "types/IVisitProcedures.h"
#include "types/BGSListForm.h"
#include "types/CachedValues.h"
#include "types/HighProcessData.h"
#include "types/MiddleHighProcessData.h"
#include "types/MiddleLowProcessData.h"
#include "types/ObjectstoAcquire.h"
#include "shared/BGSPackageDataList.h"

// src: PC_PDB_2019 0x140e282a0 (function name, parameters and locals)
// The package layout below is inferred from its use during the update; the visitor layout is the PDB's.
class TESWorldSpace;
class TESQuest;
class PlayerCharacter : public Actor {};
extern NiPointer<PlayerCharacter> pPlayer;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
extern const ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;
// src: PC_PDB_2019 0x14000ac90 (GetSmartPointer below: proven body over the shared NiPointer, kept copy
// 0x14000ac90; the unit sees it)
template<class Handle>
class BSPointerHandleManager
{
public:
    struct Entry
    {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {};
extern HandleManager::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template<class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > Handle;
    static bool GetSmartPointer(const Handle& handle, NiPointer<T>& result)
    {
        const unsigned int bits = handle.iBits;
        if (bits) {
            const unsigned int index = bits & 0x1fffff;
            const unsigned int age = bits & 0x3e00000;
            const typename Manager::Entry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
            BSHandleRefObject* object = entry.spPointer;
            result = static_cast<T*>(object);
            if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != age
                || (result->m_uiRefCount >> 11) != index)
                result = nullptr;
        } else {
            result = nullptr;
        }
        return result != nullptr;
    }
    static ObjectRefHandle CreateHandle(T*);
};
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefHandles;

// src: PC_PDB_2019 BSPointerHandleSmartPointer
template<class Interface>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer() {}
    explicit BSPointerHandleSmartPointer(const ObjectRefHandle& handle)
    {
        Interface::GetSmartPointer(handle, *this);
    }
    ~BSPointerHandleSmartPointer() {}
};

// src: PC_PDB_2019 0x14000aac0 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetHandle);
// proven body, kept copy 0x14000aac0
inline ObjectRefHandle GetHandle(TESObjectREFR* ref)
{
    if (ref && !(ref->m_uiRefCount & 0x3ff))
        return BSUntypedPointerHandle_21_5_hNull;
    return RefHandles::CreateHandle(ref);
}

// one form-flag bit; inlined everywhere, no kept copy
inline bool TestFormFlag(const TESForm* form, unsigned int bit)
{
    return ((form->iFormFlags >> bit) & 1) != 0;
}

// TESForm::IsActor's test (src: PDB 1.10.155), written over the reference
inline Actor* AsActor(TESObjectREFR* ref)
{
    return ref->cFormType == 65 ? static_cast<Actor*>(ref) : NULL;
}

// src: reasoned extension for the reference virtuals absent from Actor
class PackageActor : public Actor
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
    virtual void* GetActiveScene();
};

template<class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray() {}
    ~BSScrapArray()
    {
        if (this->QBuffer()) {
            this->Deallocate();
            this->size = 0;
        }
    }
    T& operator[](unsigned int index) { return static_cast<T*>(this->QBuffer())[index]; }
};

template<class T, class Compare, class Alloc>
unsigned int ArrayPartitionRecursive(BSTArray<T, Alloc>&, Compare&, unsigned int, unsigned int);
template<class T, class Compare, class Alloc>
void ArrayQuickSortRecursive(BSTArray<T, Alloc>&, Compare&, unsigned int, unsigned int);
extern int TESPackage_ComparePackageSchedules(TESPackage*, TESPackage*);

// src: PC_PDB_2019 0x140e332f0 (QuickSort<TESPackage*, int(TESPackage*, TESPackage*), BSScrapArrayAllocator>);
// proven body, kept copy 0x140e332f0
template<class T, class Compare, class Alloc>
inline void QuickSort(BSTArray<T, Alloc>& arArray, Compare& arCompare)
{
    if (arArray.size > 1) {
        unsigned int last = arArray.size - 1;
        if (last > 0) {
            unsigned int pivot = ArrayPartitionRecursive(arArray, arCompare, 0, last);
            if (pivot > 0)
                ArrayQuickSortRecursive(arArray, arCompare, 0, pivot - 1);
            if (pivot < arArray.size - 1)
                ArrayQuickSortRecursive(arArray, arCompare, pivot + 1, last);
        }
    }
}

// src: PC_PDB_2019 0x14072a770
// Only the constructor and condition evaluator access the context fields.
struct ConditionCheckParams
{
    ConditionCheckParams(TESObjectREFR*, TESObjectREFR*, const TESForm*);
    TESObjectREFR* pSubject;
    TESObjectREFR* pTarget;
    const TESForm* pSource;
    TESQuest* pQuest;
    TESPackage* pPackage;
    TESForm* pEvent;
    TESForm* pEventData;
    TESForm* pKeyword;
    TESForm* pLocation;
    TESForm* pScene;
    TESForm* pAction;
    TESForm* pItem;
    TESObjectREFR* pLinkedRef;
    TESObjectREFR* pCombatTarget;
};
class TESCondition
{
public:
    bool IsTrue(ConditionCheckParams&) const;
    TESConditionItem* pHead;
};


enum PACKAGE_OBJECT_TYPE {};
class PackageTarget
{
public:
    PACKAGE_OBJECT_TYPE GetTargObjectType() const;
    friend class AIProcess;
private:
    ObjectRefHandle GetTargReference() const;
};

// src: reasoned from the target, location and procedure used for each package type
enum PTYPE
{
    kActivate = 0, kFollow = 1, kTravel = 3, kWander = 4,
    kEat = 5, kSleep = 6, kGuard = 14, kProcedureTree = 18
};

class TESPackage : public TESForm
{
public:
    const NiPoint3 GetLocationCoord(Actor*);
    TESWorldSpace* GetLocationWorld(Actor*);
    bool GetOncePerDay();
    bool GetUnlockDoorsAtEnd();

    unsigned int flags;
    signed char type;
    unsigned char interruptOverride;
    unsigned char preferredSpeed;
    unsigned char behaviorFlags;
    unsigned short interruptFlags;
    unsigned short procedureType;
    TESPackageData* pPackageData;
    PackageLocation* pLocation;
    PackageTarget* pTarget;
    BGSIdleCollection* pIdles;
    int startMonth;
    int startDay;
    int startHour;
    int duration;
    TESCondition conditions;
    TESCombatStyle* pCombatStyle;
    TESQuest* pOwningQuest;
};


// src: PC_PDB_2019 0x140716e10
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
    virtual void unresolved_vfunc_1() const;
    virtual void unresolved_vfunc_2() const;
    virtual void unresolved_vfunc_3() const;
    virtual void unresolved_vfunc_4() const;
    virtual void unresolved_vfunc_5() const;
    virtual void unresolved_vfunc_6() const;
    virtual const NiPoint3& GetLocation() const;
    virtual TESObjectCELL* GetCell() const;
    virtual TESWorldSpace* GetWorldSpace() const;
};
class ActorPackageData
{
public:
    virtual ~ActorPackageData();
    BGSPackageDataList data;
};
struct AIWorldLocationContext
{
    Actor* pActor;
    BGSPackageDataList* pData;
    TESQuest* pQuest;
};
class IPackageDataAIWorldLocationHandle
{
public:
    virtual ~IPackageDataAIWorldLocationHandle();
    virtual const IAIWorldLocation* AllocateLocation(AIWorldLocationContext&) const;
};
// src: PC_PDB_2019 BGSVisitProceduresInitActorLocation (members at their offsets; the size, 0x28)
class BGSVisitProceduresInitActorLocation : public IVisitProcedures
{
public:
    BGSVisitProceduresInitActorLocation()
        : pInitialLocation(NULL), pInitialTarget(NULL), bRandomizeLocationInInterior(false),
          bRandomizeLocationAtPerimeter(false), bPreferredTrisOnly(false), bLookingForSafePos(false),
          bAllowMovingToSafePos(true), bLocationFound(false) {}
    virtual ~BGSVisitProceduresInitActorLocation();

    const IAIWorldLocation* pInitialLocation;
    const IPackageDataAIWorldLocationHandle* pInitialTarget;
    ObjectRefHandle hInitialRef;
    bool bRandomizeLocationInInterior;
    bool bRandomizeLocationAtPerimeter;
    bool bPreferredTrisOnly;
    bool bLookingForSafePos;
    bool bAllowMovingToSafePos;
    bool bLocationFound;
};

namespace AIProcessUtils
{
    bool UnLockDoorsatLocation(TESObjectREFR*, int64_t);
}
class TESDataHandler
{
public:
    void EnumReferencesCloseToPoint(TESObjectCELL*, const NiPoint3&, float, const NiPoint3&,
                                    float, bool (*)(TESObjectREFR*, int64_t), int64_t);
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern Calendar* BSTSingletonSDMBase_pinstanceS_Calendar;
extern float appTimer_fDelta;
extern float AIProcess_fCurrentGameHour;
extern int AIProcess_iCurrentGameYear;
extern int AIProcess_eCurrentGameMonth;
extern signed char AIProcess_cCurrentGameDay;

// src: PC_PDB_2019 0x140e282a0
// The shared classes currently omit these member declarations.
extern void Actor_GetMissedPacks(const Actor*, BSScrapArray<TESPackage*>&);
extern void Actor_UnlockLockDoorsProcedure(Actor*);
extern void TESObjectREFR_SetLocationOnReference(TESObjectREFR*, const NiPoint3&);
extern TESObjectCELL* TESPackage_GetLocationCell(TESPackage*, Actor*);
extern bool TESObjectREFR_ActivateRef(TESObjectREFR*, TESObjectREFR*, TESBoundObject*, int, bool, bool, bool);
extern TESWorldSpace* TESObjectREFR_GetWorldSpace(TESObjectREFR*);
extern TESForm* PackageTarget_GetTargObject(const PackageTarget*);
extern char Calendar_GetDay(Calendar*);
extern void Actor_SetRunOnceExtraPackage(Actor*, TESPackage*, char);
extern void ActorPackage_Clear(ActorPackage*, Actor&);
extern void TESObjectREFR_MoveRefToNewSpace(TESObjectREFR*, TESObjectCELL*, TESWorldSpace*);

// src: PC_PDB_2019 AutoMemContext (bscore/memorycontexttracker.h; the member, the constructor's parameters)
// the enumerators are not in the PDB facts
enum MEM_CONTEXT {};

class AutoMemContext
{
public:
    // proven body, kept copy 0x1400078e0; the file and line parameters are unused in this build
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        iOldMemContext = static_cast<MEM_CONTEXT>(etMemContextS);
        etMemContextS = memContext;
    }
    ~AutoMemContext() { Leave(); }
    // proven body, kept copy 0x140007bd0
    void Leave() { etMemContextS = iOldMemContext; }

    MEM_CONTEXT iOldMemContext;
};


// src: PC_PDB_2019 AIProcess (members at their offsets; the size, 0xe8; the methods and their parameters)
class AIProcess
{
public:
    void UpdateMissedPackages(Actor* apActor, bool abActionflag);
    void PackageDone(Actor* apActor, TESPackage* apPackage);
    void SetCurrentPackage(TESPackage* apPackage, Actor* apActor);
    void ProcessGuard(Actor* apActor);
    ActorPackage* GetActorPackageThatIsRunning();
    bool VisitProcedureTree(Actor& arActor, ActorPackage& arPackage, IVisitProcedures& arVisitor, float afValue, bool, bool, bool);
    void ClearCurrentDataforProcess(Actor* apActor);

    // src: PC_PDB_2019 0x14042b0d0; proven body, kept copy 0x14042b0d0
    TESPackage* GetCurrentPackage() { return CurrentPackage.pPackage; }

    // src: PC_PDB_2019 0x140e2b890; proven body, kept copy 0x140e2b890
    void SetGenericLocation(TESObjectREFR* apRef) { hGenericLocation = GetHandle(apRef); }

    // The setter of the low-process flag 0x80. It has no kept copy and no known name; its seven siblings on the
    // same byte (SetTargetActivated 0x140e2b850, SetCurrentActionComplete 0x140e2a1f0, SetIsAggressor 0x140e2a4f0, ...)
    // have this body with their own mask.
    void SetLowProcessFlag80(bool abSet)
    {
        if (abSet)
            ucLowProcessFlags |= 0x80;
        else
            ucLowProcessFlags &= ~0x80;
    }

private:
    TESObjectREFR* GetLocationForPackage(Actor* apActor, TESPackage* apPackage, bool);

public:
    MiddleLowProcessData* pMiddleLow;   // 0x0
    MiddleHighProcessData* pMiddleHigh;   // 0x8
    HighProcessData* pHigh;   // 0x10
    ActorPackage CurrentPackage;   // 0x18
    float fHourLastProcessed;   // 0x48
    float fTimeAdjustmentsMade;   // 0x4c
    unsigned int iDateLastProcessed;   // 0x50
    CachedValues* pCachedValues;   // 0x58
    int iNumberItemsActivate;   // 0x60
    BSSimpleList<ObjectstoAcquire*> ObjectList;   // 0x68
    BSSimpleList<TESObjectREFR*> GenericLocationsList;   // 0x78
    ObjectstoAcquire* pAcquireObject;   // 0x88
    ObjectstoAcquire* pSavedAcquireObject;   // 0x90
    float fEssentialDownTimer;   // 0x98
    float fDeathTime;   // 0x9c
    float fTrackedDamage;   // 0xa0
    TESBoundObject* pItemBeingUsed;   // 0xa8
    AITimer fCombatDelayTimer;   // 0xb0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hFollowTarget;   // 0xb8
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hTarget;   // 0xbc
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hGenericLocation;   // 0xc0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hGenericSecondLocation;   // 0xc4
    BGSListForm* pTargetFormList;   // 0xc8
    unsigned int CurrentSpeakingTopicID;   // 0xd0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hPatrolLocation;   // 0xd4
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hIdleTarget;   // 0xd8
    short sFormListNumb;   // 0xdc
    unsigned char ucLowProcessFlags;   // 0xde
    unsigned char ucProcessLevel;   // 0xdf
    bool bSkippedTimeStampForPathing;   // 0xe0
    bool bIgnoringCombat;   // 0xe1
    bool bEndAlarmOnActor;   // 0xe2
    bool bEscortingPlayer;   // 0xe3
    bool bUpdateEditorDeadModel;   // 0xe4
    bool bEditorDeadActive;   // 0xe5
    bool InitializingPosition;   // 0xe6
};
static_assert(sizeof(AIProcess) == 0xe8, "AIProcess");

// AIProcess::UpdateMissedPackages
// src: PC_PDB_2019 0x140e282a0
void AIProcess::UpdateMissedPackages(Actor* apActor, bool abActionflag)
{
    AutoMemContext context(static_cast<MEM_CONTEXT>(111), false, NULL, 0);
    if (apActor && !static_cast<PackageActor*>(apActor)->GetActiveScene()) {
        BSScrapArray<TESPackage*> missedPacksA;
        Actor_GetMissedPacks(apActor, missedPacksA);
        TESObjectCELL* cell = NULL;
        TESWorldSpace* world = NULL;
        bool badPosition = false;
        QuickSort(missedPacksA, TESPackage_ComparePackageSchedules);

        const unsigned int count = missedPacksA.size;
        for (unsigned int i = 0; i < count; ++i) {
                TESPackage* pack = missedPacksA[i];
                BSPointerHandleSmartPointer<RefHandles> sptargetRef;
                if (pack->pTarget)
                    RefHandles::GetSmartPointer(pack->pTarget->GetTargReference(), sptargetRef);
                SetLowProcessFlag80(false);
                ConditionCheckParams paramdata(apActor, sptargetRef, pack);
                if (pack->conditions.IsTrue(paramdata)) {
                    if (abActionflag)
                        PackageDone(apActor, GetCurrentPackage());
                    SetCurrentPackage(pack, apActor);
                    Actor_UnlockLockDoorsProcedure(apActor);
                    if (GetCurrentPackage()) {
                        SetGenericLocation(GetLocationForPackage(apActor, GetCurrentPackage(), false));
                    }

                    switch (pack->type) {
                    case kEat:
                    case kSleep:
                        TESObjectREFR_SetLocationOnReference(apActor, pack->GetLocationCoord(apActor));
                        cell = TESPackage_GetLocationCell(pack, apActor);
                        world = pack->GetLocationWorld(apActor);
                        if (pack->pLocation && pack->pLocation->GetAsInteriorCell(*apActor))
                            badPosition = true;
                        else
                            badPosition = false;
                        break;
                    case kActivate:
                        if (!pack->pTarget) {
                            TESObjectREFR_SetLocationOnReference(apActor, pack->GetLocationCoord(apActor));
                            cell = TESPackage_GetLocationCell(pack, apActor);
                            world = pack->GetLocationWorld(apActor);
                            badPosition = false;
                        } else {
                            BSPointerHandleSmartPointer<RefHandles> spref(pack->pTarget->GetTargReference());
                            if (spref && !TestFormFlag(spref, 5)) {
                                TESObjectREFR_SetLocationOnReference(apActor, spref->data.Location);
                                badPosition = true;
                                if (!AsActor(spref) && !TestFormFlag(spref, 11) && !TestFormFlag(spref, 5))
                                    TESObjectREFR_ActivateRef(spref, apActor, NULL, 1, false, false, false);
                                cell = spref->pParentCell;
                                world = TESObjectREFR_GetWorldSpace(spref);
                            } else {
                                TESObjectREFR_SetLocationOnReference(apActor, pack->GetLocationCoord(apActor));
                                cell = TESPackage_GetLocationCell(pack, apActor);
                                world = pack->GetLocationWorld(apActor);
                                badPosition = false;
                            }
                        }
                        break;
                    case kTravel:
                    case kWander:
                        TESObjectREFR_SetLocationOnReference(apActor, pack->GetLocationCoord(apActor));
                        cell = TESPackage_GetLocationCell(pack, apActor);
                        world = pack->GetLocationWorld(apActor);
                        if (pack->pLocation && pack->pLocation->GetLocReference())
                            badPosition = true;
                        else
                            badPosition = false;
                        break;
                    case kFollow:
                        if (pack->pTarget && (pack->pTarget->GetTargReference().iBits || PackageTarget_GetTargObject(pack->pTarget)
                                              || pack->pTarget->GetTargObjectType())) {
                            BSPointerHandleSmartPointer<RefHandles> spref(pack->pTarget->GetTargReference());
                            if (spref && !TestFormFlag(spref, 5) && spref != pPlayer) {
                                TESObjectREFR_SetLocationOnReference(apActor, spref->data.Location);
                                cell = spref->pParentCell;
                                world = TESObjectREFR_GetWorldSpace(spref);
                                badPosition = false;
                            }
                        }
                        break;
                    case kGuard:
                        ProcessGuard(apActor);
                        break;
                    case kProcedureTree: {
                        ActorPackage* running = GetActorPackageThatIsRunning();
                        BGSVisitProceduresInitActorLocation initActorLocationVisitor;
                        VisitProcedureTree(*apActor, *running, initActorLocationVisitor,
                                      appTimer_fDelta, true, false, true);
                        const IAIWorldLocation* location = initActorLocationVisitor.pInitialLocation;
                        const IPackageDataAIWorldLocationHandle* handle = initActorLocationVisitor.pInitialTarget;
                        if (location) {
                            TESObjectREFR_SetLocationOnReference(apActor, location->GetLocation());
                            cell = location->GetCell();
                            world = location->GetWorldSpace();
                            badPosition = false;
                        } else if (handle) {
                            ActorPackageData* packageData = GetActorPackageThatIsRunning()->pData;
                            AIWorldLocationContext locContext;
                            locContext.pActor = apActor;
                            locContext.pData = &packageData->data;
                            locContext.pQuest = pack->pOwningQuest;
                            location = handle->AllocateLocation(locContext);
                            TESObjectREFR_SetLocationOnReference(apActor, location->GetLocation());
                            cell = location->GetCell();
                            world = location->GetWorldSpace();
                            badPosition = false;
                            delete location;
                        }
                        break;
                    }
                    }

                    Actor_UnlockLockDoorsProcedure(apActor);
                    if (pack->GetOncePerDay())
                        Actor_SetRunOnceExtraPackage(apActor, pack, Calendar_GetDay(BSTSingletonSDMBase_pinstanceS_Calendar));
                    if (pack->GetUnlockDoorsAtEnd()) {
                        BSTSingletonSDMBase_pinstanceS_TESDataHandler->EnumReferencesCloseToPoint(
                            apActor->pParentCell, apActor->data.Location, 5000.0f,
                            apActor->data.Location, 5000.0f, AIProcessUtils::UnLockDoorsatLocation,
                            reinterpret_cast<int64_t>(apActor));
                    }
                    fHourLastProcessed = AIProcess_fCurrentGameHour;
                    fTimeAdjustmentsMade = 0.0f;
                    iDateLastProcessed = (((AIProcess_iCurrentGameYear << 4) | AIProcess_eCurrentGameMonth) << 9) | AIProcess_cCurrentGameDay;
                }
        }
        if (cell || world) {
            if (badPosition)
                apActor->spExtraList.pPtr->AddBadPositionExtra();
            ActorPackage_Clear(&CurrentPackage, *apActor);
            ClearCurrentDataforProcess(apActor);
            TESObjectREFR_MoveRefToNewSpace(apActor, cell, world);
        }
    }
    SetLowProcessFlag80(false);
}
