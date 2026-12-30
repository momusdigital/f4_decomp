// Functions of game/ai/combat/CombatGroup in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "AITimer.h"
#include "AITimeStamp.h"
#include "Actor.h"
#include "BSPathingLocation.h"
#include "BSPointerHandle.h"
#include "BSReadWriteLock.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiPoint3.h"
#include "Setting.h"
#include <float.h>
#include <intrin.h>
#include <math.h>
#include "shared/HandleManager.h"
#include "shared/BGSEquipIndex.h"
#include "types/BGSWorldLocation.h"
#include "types/CombatBlackboard.h"

// @f4 0x14102b7f0  game/ai/combat/CombatGroup.cpp:3011
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern float AITimer_fTimer;
extern float DEG_360_CombatGroup;
extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;

extern SettingT<GameSettingCollection> fCombatSearchUpdateTime;
extern SettingT<GameSettingCollection> fCombatSearchAreaUpdateTime;
extern SettingT<GameSettingCollection> fCombatSearchSightRadius;

class CombatCluster;
class CombatDialogueManager;
class CombatGroupDetectionListener;
class CombatSearchDoor;
class CombatSearchLocation;
class Pathing;
class PlayerCharacter : public Actor {};

extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;
extern CombatDialogueManager* BSTSingletonSDMBase_pinstanceS_CombatDialogueManager;
extern PlayerCharacter* pPlayer_2;

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPointer& operator=(T* pObject) {
        if (m_pObject != pObject) {
            T* pOld = m_pObject;
            m_pObject = pObject;
            if (pObject) pObject->IncRefCount();
            if (pOld) pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

template <class T>
class CombatHandlePtr {
public:
    CombatHandlePtr(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hObject) {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(hObject, spObject);
        pObject = spObject.m_pObject;
    }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }
    NiPointer<T> spObject;
    T* pObject;
};

struct HandleEntry {
    uint32_t uiFlags;
    NiPointer<TESObjectREFR> spRef;
};

struct LocalHandleManager {
    BSReadWriteLock lock;
    HandleEntry entries[0x200000];
    bool Lookup(uint32_t bits, NiPointer<TESObjectREFR>& out);
};

extern LocalHandleManager* instance_pObjectArray_258;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& apOut);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& apOut)
{
    apOut = (T*)0;
    if (aHandle.iBits == 0)
        return false;
    LocalHandleManager* mgr = instance_pObjectArray_258;
    mgr->lock.LockForRead();
    uint32_t index = aHandle.iBits & 0x1fffff;
    uint32_t age = (aHandle.iBits >> 21) & 0x3ff;
    HandleEntry& entry = mgr->entries[index];
    T* resolved = 0;
    if ((entry.uiFlags & 0x3ff) == age && (entry.uiFlags & 0x40000000) != 0)
    {
        resolved = (T*)entry.spRef.m_pObject;
        if (resolved)
            apOut = resolved;
    }
    if (!resolved)
    {
        NiPointer<TESObjectREFR> temp;
        if (mgr->Lookup(aHandle.iBits, temp))
            apOut = (T*)temp.m_pObject;
        else
            aHandle.iBits = 0;
    }
    mgr->lock.UnlockRead();
    return apOut.m_pObject != 0;
}


bool BGSWorldLocation_IsLocationLoaded(const BGSWorldLocation* location);
bool Actor_DidPathingFail(Actor* actor);
bool Actor_IsWaitingOnPath(Actor* actor);
void Pathing_MakePathingLocation_BGSWorldLocation(Pathing* pathing, BSPathingLocation* out, const BGSWorldLocation* center);
void Pathing_MakePathingLocation_Actor(Pathing* pathing, BSPathingLocation* out, const Actor* actor);
bool BSPathingLocation_ResolveToClosestNavmeshAndTriangle(BSPathingLocation* location);
bool BSPathingLocation_ResolveNavMeshInfo(BSPathingLocation* location);
void BSPathingLocation_ctor_NiPoint3(BSPathingLocation* out, const NiPoint3* fireLoc, const BSPathingLocation* baseLoc);
void BSPathingLocation_operator_assign(BSPathingLocation* dst, const BSPathingLocation* src);
void BSPathingLocation_dtor(BSPathingLocation* location);
void BSPathingLocation_ctor_2(BSPathingLocation* dst, const BSPathingLocation* src);
bool BSPathing_ComputeLineOfSightMap(Pathing* pathing, void* gridMapPtr, void* locations, void* headings);
void CombatDialogueManager_StartDialogue_Actor_TESObjectREFR(CombatDialogueManager* mgr, Actor* speaker, TESObjectREFR* target, int a4, int a5, bool a6, float a7);

template <class T>
struct BSScrapArrayHelper {
    static inline void DestroyElements(T* data, uint32_t count) {
        for (uint32_t i = 0; i < count; ++i)
            BSPathingLocation_dtor(&data[i]);
    }
};

template <>
struct BSScrapArrayHelper<float> {
    static inline void DestroyElements(float*, uint32_t) {}
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    BSScrapArray(uint32_t uiInitialSize = 0) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        InitialReserve(functor, uiInitialSize, sizeof(T));
    }
    ~BSScrapArray() {
        if (data != 0) {
            BSScrapArrayHelper<T>::DestroyElements((T*)data, size);
            Deallocate();
            size = 0;
        }
    }
};

class BSPathingLOSGridMap {
public:
    BSPathingLOSGridMap();
    virtual ~BSPathingLOSGridMap();
    void Initialize(const BSPathingLocation& center, float radius);
    void ClearSeen();

    uint8_t NavMeshToLOSGridMap[0x30];
    float fPercentSeen;
    BSPathingLocation Center;
    float fRadius;
    float fSightRadius;
    BSReadWriteLock Lock;
    volatile long iRefCount;
};

template <class T, template <class> class RefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    const BSTSmartPointer& operator=(T* p);
    void Release() {
        T* old = pPtr;
        if (old) {
            pPtr = 0;
            if (_InterlockedDecrement(&old->iRefCount) == 0)
                delete old;
        }
    }
    T* pPtr;
};

template <class T>
struct CombatFlagsT {
    bool TestBit(uint32_t bit) const { return ((flags >> bit) & 1) != 0; }
    T flags;
};

class CombatActor {
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    float fWeightedDPS;
    float fCombatStrength;
    CombatFlagsT<unsigned int> Flags;
};


BGSEquipIndex* Actor_GetRangedWeaponEquipIndex(const Actor* actor, BGSEquipIndex* out);
bool Actor_GetCurrentFireLocation(const Actor* actor, BGSEquipIndex equipIndex, NiPoint3* out);
TESForm* TESObjectREFR_GetSpace(const TESObjectREFR* refr);
BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >* Actor_GetActorHandle(Actor* actor, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >* out);

class CombatTarget : public CombatActor {
public:
    uint32_t DetectionLevel;
    float fStealthPoints;
    BGSWorldLocation LastKnownLocation;
    BGSWorldLocation LastDetectedLocation;
    BGSWorldLocation LastSeenLocation;
    BGSWorldLocation LastVisibleLocation;
    BGSWorldLocation LastAttackLocation;
    BGSWorldLocation LastDetectedEventLocation;
    AITimeStamp fLastSeenTimeStamp;
    AITimeStamp fLastDetectedTimeStamp;
    AITimeStamp fLastKnownTimeStamp;
    AITimeStamp fLastAttackTimeStamp;
    AITimeStamp fLastDetectedEventTimeStamp;
    AITimeStamp fSuspectedTimeStamp;
    AITimeStamp fLostTimeStamp;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hDetectingMember;
    unsigned short usAttackerCount;
};

class CombatMember : public CombatActor {
public:
    NiPointer<CombatCluster> spCluster;
};

struct EmptyLambda {
    uint8_t dummy;
};

class CombatGroup;
CombatTarget* CombatGroup_GetCombatTargetForActor_BSPointerHandle_BSUntypedPointerHandle_21(CombatGroup* group, const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >* hTarget);

class CombatGroup {
public:
    void UpdateSearch();
    void ClearSearch();
    void StartSearch();
    bool UpdateSearchArea();
    Actor* FindRandomMember(Actor* exclude) const;
    CombatTarget* GetCombatTargetForActor(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget);
    void ForEachMemberT(const EmptyLambda& fn, Actor* exclude);

    unsigned int uiGroupID;
    unsigned int uiGroupNum;
    BSTArray<CombatTarget, BSTArrayHeapAllocator> TargetArray;
    BSTArray<CombatMember, BSTArrayHeapAllocator> MemberArray;
    NiPointer<CombatGroupDetectionListener> spDetectionListener;
    BSTArray<NiPointer<CombatCluster>, BSTArrayHeapAllocator> ClusterArray;
    AITimer CombatStrengthTimer;
    AITimer UpdateTimer;
    AITimer CombatMusicUpdateTimer;
    AITimer StealthPointUpdateTimer;
    CombatBlackboard* pCombatBlackboard;
    float fMemberTotalHealth;
    float fMemberWeightedDPS;
    float fMemberCombatStrength;
    float fTargetTotalHealth;
    float fTargetWeightedDPS;
    float fTargetCombatStrength;
    unsigned int uiSearchCount;
    BSTSmartPointer<BSPathingLOSGridMap, ::BSTSmartPointerIntrusiveRefCount> spPathingLOSGridMap;
    AITimer SearchUpdateTimer;
    AITimer SearchAreaUpdateTimer;
    AITimeStamp fSearchStartedTimeStamp;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hSearchingMember;
    BGSWorldLocation SearchCenter;
    float fSearchRadius;
    BSTArray<CombatSearchLocation, BSTArrayHeapAllocator> SearchLocations;
    BSTArray<CombatSearchDoor, BSTArrayHeapAllocator> SearchTeleportDoors;
    unsigned int uiInitializedMemberCount;
    unsigned int uiFleeingMemberCount;
    unsigned int uiNonFleeingMemberCount;
    char cCombatMusicState;
    BSReadWriteLock Lock;
};

static inline void StartTimer(AITimer& timer, float duration)
{
    timer.fStartTime = AITimer_fTimer;
    timer.fTargetTime = duration;
}

template <class T>
static inline T* ScrapArrayAddUninitialized(BSScrapArray<T>& arr)
{
    uint32_t idx;
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&arr);
        idx = arr.AddUninitialized(functor, arr.capacity, sizeof(T));
    }
    if (idx == 0xffffffff)
        return 0;
    return (T*)arr.data + idx;
}

template <class T>
static inline T* ScrapArrayAddNoIdxCheck(BSScrapArray<T>& arr)
{
    uint32_t idx;
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&arr);
        idx = arr.AddUninitialized(functor, arr.capacity, sizeof(T));
    }
    return (T*)arr.data + idx;
}

// src: PC_PDB_2019 0x14102b7f0
void CombatGroup::UpdateSearch()
{
    if (uiInitializedMemberCount != 0)
    {
        bool clearSearch = false;
        if (TargetArray.size == 0 || uiFleeingMemberCount >= uiInitializedMemberCount)
            clearSearch = true;
        if (uiSearchCount > 0)
        {
            if (clearSearch)
            {
                ClearSearch();
            }
            else
            {
                const uint32_t targetCount = TargetArray.size;
                for (uint32_t i = 0; i < targetCount; ++i)
                {
                    if (!((CombatTarget*)TargetArray.data)[i].Flags.TestBit(17))
                    {
                        ClearSearch();
                        EmptyLambda fn;
                        ForEachMemberT(fn, 0);
                        break;
                    }
                }
            }
        }
        else if (!clearSearch)
        {
            uint32_t lostCount = 0;
            uint32_t attackerTargetCount = 0;
            for (uint32_t i = 0; i < TargetArray.size; ++i)
            {
                if (((CombatTarget*)TargetArray.data)[i].Flags.TestBit(17))
                    ++lostCount;
                if (((CombatTarget*)TargetArray.data)[i].usAttackerCount != 0)
                    ++attackerTargetCount;
            }
            if (attackerTargetCount != 0 && lostCount == TargetArray.size)
                StartSearch();
        }
    }

    if (uiSearchCount > 0)
    {
        CombatHandlePtr<Actor> spsearchingMember(hSearchingMember);
        if (!spsearchingMember || Actor_DidPathingFail(spsearchingMember) || !Actor_IsWaitingOnPath(spsearchingMember))
            hSearchingMember.iBits = BSUntypedPointerHandle_21_5_hNull.iBits;

        if (AITimer_fTimer - SearchUpdateTimer.fStartTime >= SearchUpdateTimer.fTargetTime)
        {
            BSTSmartPointer<BSPathingLOSGridMap, ::BSTSmartPointerIntrusiveRefCount>& gridMap = spPathingLOSGridMap;
            if (gridMap.pPtr != 0 && gridMap.pPtr->fPercentSeen > 0.99f)
            {
                gridMap.pPtr->ClearSeen();
                ++uiSearchCount;
                SearchAreaUpdateTimer.fTargetTime = -1.0f;
            }

            bool areaUpdated = false;
            if (AITimer_fTimer - SearchAreaUpdateTimer.fStartTime >= SearchAreaUpdateTimer.fTargetTime)
            {
                areaUpdated = UpdateSearchArea();
                StartTimer(SearchAreaUpdateTimer, fCombatSearchAreaUpdateTime.Float());
            }

            if (BGSWorldLocation_IsLocationLoaded(&SearchCenter))
            {
                if (gridMap.pPtr == 0 || areaUpdated)
                {
                    BSPathingLocation searchPathingCenter;
                    Pathing_MakePathingLocation_BGSWorldLocation(BSTSingletonSDMBase_pinstanceS_Pathing, &searchPathingCenter, &SearchCenter);
                    if (BSPathingLocation_ResolveToClosestNavmeshAndTriangle(&searchPathingCenter))
                    {
                        if (gridMap.pPtr == 0)
                        {
                            BSPathingLOSGridMap* created = new BSPathingLOSGridMap();
                            gridMap = created;
                        }
                        searchPathingCenter.Location = SearchCenter.Point;
                        gridMap.pPtr->Initialize(searchPathingCenter, fSearchRadius);
                        gridMap.pPtr->fSightRadius = fCombatSearchSightRadius.Float();
                    }
                    BSPathingLocation_dtor(&searchPathingCenter);
                }
            }
            else
            {
                gridMap.Release();
            }

            if (gridMap.pPtr != 0)
            {
                const BSTArray<CombatMember, BSTArrayHeapAllocator>& members = MemberArray;
                const uint32_t memberCount = members.size;
                BSScrapArray<BSPathingLocation> memberLocationArray(memberCount);
                BSScrapArray<float> memberHeadingArray(memberCount);

                for (uint32_t i = 0; i < memberCount; ++i)
                {
                    const CombatMember& entry = ((CombatMember*)members.data)[i];
                    CombatHandlePtr<Actor> spmember(entry.hActor);
                    Actor* member = spmember;
                    if (member == 0)
                        continue;
                    TESForm* searchSpace = SearchCenter.pSpace;
                    if (TESObjectREFR_GetSpace(member) != searchSpace)
                        continue;
                    BSPathingLocation memberPathingLocation;
                    Pathing_MakePathingLocation_Actor(BSTSingletonSDMBase_pinstanceS_Pathing, &memberPathingLocation, member);
                    if (BSPathingLocation_ResolveNavMeshInfo(&memberPathingLocation))
                    {
                        if (member->nStance >= 2 && member->nStance <= 5 &&
                            (member->nGunState == 6 || member->nGunState == 8))
                        {
                            BGSEquipIndex equipIndex;
                            NiPoint3 currentFireLocation;
                            if (Actor_GetCurrentFireLocation(member, *Actor_GetRangedWeaponEquipIndex(member, &equipIndex), &currentFireLocation))
                            {
                                BSPathingLocation coverPathingLocation;
                                BSPathingLocation_ctor_NiPoint3(&coverPathingLocation, &currentFireLocation, &memberPathingLocation);
                                if (BSPathingLocation_ResolveNavMeshInfo(&coverPathingLocation))
                                    BSPathingLocation_operator_assign(&memberPathingLocation, &coverPathingLocation);
                                BSPathingLocation_dtor(&coverPathingLocation);
                            }
                        }
                        if (BSPathingLocation* dst = ScrapArrayAddUninitialized(memberLocationArray))
                            BSPathingLocation_ctor_2(dst, &memberPathingLocation);
                        typedef float (__fastcall* GetHeadingFn)(Actor*);
                        float heading = fmodf((*(GetHeadingFn**)member)[0x728 / 8](member), DEG_360_CombatGroup);
                        if (heading < 0.0f)
                            heading += DEG_360_CombatGroup;
                        if (float* headDst = ScrapArrayAddNoIdxCheck(memberHeadingArray))
                            *headDst = heading;
                    }
                    BSPathingLocation_dtor(&memberPathingLocation);
                }
                if (memberLocationArray.size != 0)
                    BSPathing_ComputeLineOfSightMap(BSTSingletonSDMBase_pinstanceS_Pathing, &gridMap, &memberLocationArray, &memberHeadingArray);
            }

            StartTimer(SearchUpdateTimer, fCombatSearchUpdateTime.Float());

            uint32_t hasTime = 1;
            Actor* randomMember = FindRandomMember(pPlayer_2);
            if (randomMember != 0)
            {
                CombatHandlePtr<Actor> sptarget(randomMember->hCurrentCombatTarget);
                Actor* targetActor = sptarget;
                if (targetActor != 0)
                {
                    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > actorHandle;
                    CombatTarget* combatTarget = CombatGroup_GetCombatTargetForActor_BSPointerHandle_BSUntypedPointerHandle_21(this, (const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >*)Actor_GetActorHandle(targetActor, &actorHandle));
                    if (combatTarget != 0)
                    {
                        if (combatTarget->fLastDetectedTimeStamp.fTimeStamp == -FLT_MAX &&
                            combatTarget->fLastAttackTimeStamp.fTimeStamp == -FLT_MAX)
                            hasTime = 0;
                        CombatDialogueManager_StartDialogue_Actor_TESObjectREFR(BSTSingletonSDMBase_pinstanceS_CombatDialogueManager, randomMember, targetActor, 5, (((uint8_t)hasTime) ? 1 : 0) + 0x3f, false, -1.0f);
                    }
                }
            }
        }
    }
}
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
