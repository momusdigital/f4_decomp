// Functions of game/ai/AIProcess_MiddleHigh in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSSimpleList.h"
#include "ActorPackage.h"
#include "Actor.h"
#include "BSPointerHandle.h"
#include "AITimer.h"
#include "TESObjectREFR.h"
#include "NiPointer.h"
#include "shared/BGSEquipIndex.h"
#include "shared/HandleManager.h"
#include "types/BGSSoundKeywordMapping.h"
#include "types/TBO_InstanceData.h"
#include "types/TESFaction.h"
#include "types/REFR_LOCK.h"
#include "types/MiddleLowProcessData.h"
#include "types/MiddleHighProcessData.h"
#include "types/HighProcessData.h"
#include "types/BGSListForm.h"
#include "types/CachedValues.h"
#include "types/BSCloneReserver.h"
#include "enums/ACQUIRE_TYPE.h"
#include "enums/PACKAGE_PROCEDURE_TYPE.h"

// @f4 0x140e6eaf0  game/ai/AIProcess_MiddleHigh.cpp:703
namespace ns_EquippedWeaponData_ctor_Actor {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
BSTArrayHeapAllocator* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase* base);

extern volatile long NiRefObject_ms_uiObjects;  // live NiRefObject count

class NiRefObject
{
public:
    NiRefObject() : uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    uint32_t uiRefCount;
};

class EquippedItemData : public NiRefObject
{
public:
    virtual ~EquippedItemData();
};

class TESAmmo;
class MuzzleFlash;
class NiAVObject;
class QueuedFile;

class BGSAimModel : public TESForm
{
public:
    struct Data
    {
        float fMinConeDegrees;
    };

    Data AimModelData;  // +0x20
};

class AimModel
{
public:
    void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
    }
    void operator delete(void* memory);

    AimModel(Actor& arActor, const BGSAimModel::Data& arData);

    // Members not modelled yet; the object is 0xa0 bytes.
    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t rActor;
    uint64_t unk90;
    uint64_t unk98;
};

class TBO_InstanceData;

class BGSObjectInstance
{
public:
    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};

class TESObjectWEAP
{
public:
    struct InstanceData
    {
        uint64_t unk0;
        uint64_t SourceFiles_pArray;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t ObjectTemplate_ItemA_pBuffer;
        uint64_t unk40;
        uint64_t unk48;
        uint64_t unk50;
        uint64_t PreviewTransform_pTransform;
        uint64_t SoundTagComponent;
        uint64_t unk68;
        uint64_t strFullName_StringData_pData;
        uint64_t unk78;
        uint64_t cModel_pData;
        BGSAimModel* pAimModel;  // +0x88
        uint64_t pMaterialsA;
        uint64_t pAddonsA;
        uint64_t unka0;
        uint64_t pSwapForm;
        uint64_t unkb0;
        uint64_t unkb8;
        uint64_t TextureName_pData;
        uint64_t unkc8;
        uint64_t pFormEnchanting;
        uint64_t unkd8;
        uint64_t unke0;
        uint64_t pData;
        uint64_t unkf0;
        uint64_t pEquipSlot;
        uint64_t unk100;
        uint64_t unk108;
        uint64_t unk110;
        uint64_t Icon_TextureName_pData;
        uint64_t unk120;
        uint64_t pPickupSound;
        uint32_t unk130;
        uint8_t unk134;
        uint8_t unk135;
        uint8_t unk136;
        uint8_t eType;  // +0x137
    };

    // Base classes not modelled yet; weaponData starts at +0x198.
    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t pTexturesA;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t pSwapForm;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t TextureName_pData;
    uint64_t unkc8;
    uint64_t pFormEnchanting;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t pData;
    uint64_t unkf0;
    uint64_t pEquipSlot;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t Icon_TextureName_pData;
    uint64_t unk120;
    uint64_t pPickupSound;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t pBlockBashImpactDataSet;
    uint64_t pAltBlockMaterialType;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t pKeywordsA;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t pInstanceNamingRules;
    InstanceData weaponData;  // +0x198
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    T* GetObject() const { return (T*)pObject; }
    typename T::InstanceData* GetInstanceData() const { return (typename T::InstanceData*)pInstanceData; }
};


enum ATTACK_STATE_ENUM
{
    ATTACK_STATE_NONE = 0
};

template <class T>
class NiPointer
{
public:
    NiPointer() : pObject(0) {}

    T* pObject;
};

class BSSoundHandle
{
public:
    BSSoundHandle() : uiSoundID(0xffffffff), bAssumeSuccess(false), eState(0) {}

    uint32_t uiSoundID;
    bool bAssumeSuccess;
    uint8_t eState;
};

template <class T, class Allocator>
class BSTArray
{
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    Allocator allocator;
    BSTArrayBase base;
};

struct FireLocationEntry;

class EquippedWeaponData : public EquippedItemData
{
public:
    EquippedWeaponData(Actor* apActor, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex);
    virtual ~EquippedWeaponData();

    void PreloadWeapon(Actor* apActor, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon);
    void SetupFireSounds(const Actor& arActor, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon);
    void GenerateFireLocationData(const Actor& arActor, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex);

    TESAmmo* pAmmo;  // +0x10
    uint32_t uiAmmoCount;  // +0x18
    AimModel* pAimModel;  // +0x20
    MuzzleFlash* pMuzzleFlash;  // +0x28
    NiAVObject* pFireNode;  // +0x30
    ATTACK_STATE_ENUM eAttackState;  // +0x38
    BSTArray<FireLocationEntry, BSTArrayHeapAllocator> FireLocationArray;  // +0x40
    NiPointer<QueuedFile> spWeaponPreload;  // +0x58
    NiPointer<QueuedFile> spProjectilePreload;  // +0x60
    NiPointer<BSCloneReserver> spReserveProjectileClones;  // +0x68
    BSSoundHandle hIdleSound;  // +0x70
    BSSoundHandle hAttackSound;  // +0x78
    BSSoundHandle hReverbSound;  // +0x80
    BSSoundHandle hPrevAttack;  // +0x88
    BSSoundHandle hPrevReverb;  // +0x90
    const BGSSoundKeywordMapping* pAttackSoundData;  // +0x98
    bool bReverbSoundIsTail;  // +0xa0
};

class BGSAimModelStandIn;

// src: PC_PDB_2019 0x140e6eaf0
EquippedWeaponData::EquippedWeaponData(Actor* apActor, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex)
    : pAmmo(0), uiAmmoCount(0), pAimModel(0), pMuzzleFlash(0), pFireNode(0), eAttackState(ATTACK_STATE_NONE),
      pAttackSoundData(0), bReverbSoundIsTail(false)
{
    TESObjectWEAP::InstanceData* pData = arWeapon.GetInstanceData();
    BGSAimModel* pAimModelForm = pData ? pData->pAimModel : arWeapon.GetObject()->weaponData.pAimModel;
    pAimModel = pAimModelForm ? new AimModel(*apActor, pAimModelForm->AimModelData) : 0;
    PreloadWeapon(apActor, arWeapon);
    SetupFireSounds(*apActor, arWeapon);
    uint8_t eType = arWeapon.GetObject()->weaponData.eType;
    if (eType == 10 || eType == 11)
        GenerateFireLocationData(*apActor, arWeapon, aEquipIndex);
}
}   // namespace ns_EquippedWeaponData_ctor_Actor

// @f4 0x140e7b990  game/ai/AIProcess_MiddleHigh.cpp:7355
namespace ns_AIProcess_EvaluateOrderAcquireList_MiddleHigh {
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

template <class T>
class NiPointer
{
public:
    NiPointer() {}
    ~NiPointer()
    {
        if (pObject)
            pObject->DecRefCount();
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};


template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arOut);
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arOut);
};

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefHandleManager;
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorHandleManager;

static __forceinline bool ResolveRef(ObjectRefHandle& arHandle, NiPointer<TESObjectREFR>& arOut)
{
    arOut.pObject = 0;
    return RefHandleManager::GetSmartPointer(arHandle, arOut);
}

static __forceinline bool ResolveActor(const ActorHandle& arHandle, NiPointer<Actor>& arOut)
{
    arOut.pObject = 0;
    return ActorHandleManager::GetSmartPointer(arHandle, arOut);
}

class TESBoundObject : public TESForm {};
class TESActorBase : public TESForm {};
class TESNPC : public TESActorBase {};

class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;

    long iRefCount;
};

template <class T>
struct ExtraDataSmartPtr
{
    ExtraDataSmartPtr(const ExtraDataSmartPtr& arOther) : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            _InterlockedIncrement(&arOther.pPtr->iRefCount);
    }
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

class TESValueForm
{
public:
    static int GetFormValue(const TESForm* apForm, const TBO_InstanceData* apInstance);
};

enum PACKAGE_OBJECT_TYPE
{
    POT_NONE = 0
};

struct ObjectstoAcquire
{
    ObjectstoAcquire(const ObjectstoAcquire& arOther)
        : hRef(arOther.hRef)
        , pObject(arOther.pObject)
        , iamount(arOther.iamount)
        , iWantValue(arOther.iWantValue)
        , spExtra(arOther.spExtra)
        , eType(arOther.eType)
        , bSteal(arOther.bSteal)
        , bKill(arOther.bKill)
    {}

    static void* operator new(size_t auiSize)
    {
        return MemoryManager::Instance().Allocate(auiSize, 0, false);
    }

    ObjectRefHandle hRef;               // 0x00
    TESBoundObject* pObject;            // 0x08
    int iamount;                        // 0x10
    int iWantValue;                     // 0x14
    ExtraDataSmartPtr<ExtraDataList> spExtra; // 0x18
    int eType;                          // 0x20
    bool bSteal;                        // 0x24
    bool bKill;                         // 0x25
};

struct EvaluateForAcquire_Results
{
    Actor* pActor;                                         // 0x00
    class AIProcess* pProcess;                             // 0x08
    PACKAGE_OBJECT_TYPE eFormType;                         // 0x10
    TESBoundObject* pObjecttoAcquire;                      // 0x18
    TESFaction* pFactionToAcquire;                         // 0x20
    BSTArray<ObjectstoAcquire, BSScrapArrayAllocator> resultsA; // 0x28
};

class TESPackage : public TESForm
{
public:
    unsigned char pad_020[0x0a];
    unsigned short usFlags; // 0x2a
};

class ProcessLists
{
public:
    ActorHandle GetActorRefInHigh(TESNPC* apNPC, bool abFlag);
};

extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern TESBoundObject* pLockpick;

TESForm* TESObjectREFR_GetOwner(const TESObjectREFR* apRef);
float TESObjectREFR_GetDistanceFromReference(const TESObjectREFR* apRef, const TESObjectREFR* apOther, bool abA, bool abB);
unsigned int TESObjectREFR_GetGoldAmount(const TESObjectREFR* apRef);
bool Actor_CalculateSellsBuysObject(Actor* apActor, TESBoundObject* apObj, bool abA, bool abB, bool abC, bool abD);
bool Actor_HasObjects(const Actor* apActor, TESBoundObject* apObj, PACKAGE_OBJECT_TYPE aeType, int aiCount, unsigned int auiFlags, PACKAGE_OBJECT_TYPE& aeOut);
REFR_LOCK* TESObjectREFR_GetLock(const TESObjectREFR* apRef);
void TESObjectREFR_SetTargeted(TESObjectREFR* apRef, bool abFlag);

static inline Actor* AsActor(TESObjectREFR* apRef)
{
    return apRef->cFormType == 0x41 ? static_cast<Actor*>(apRef) : 0;
}

static inline bool IsDead(TESObjectREFR* apRef, bool abNotEssential)
{
    typedef bool (__fastcall *Fn)(TESObjectREFR*, bool);
    return (*reinterpret_cast<Fn**>(apRef))[0x600 / 8](apRef, abNotEssential);
}

static inline bool IsPlayerTeammate(Actor* apActor)
{
    typedef bool (__fastcall *Fn)(Actor*);
    return (*reinterpret_cast<Fn**>(apActor))[0x7f0 / 8](apActor);
}

static __forceinline void AddTail(BSSimpleList<ObjectstoAcquire*>& arList, ObjectstoAcquire* apItem)
{
    BSSimpleList<ObjectstoAcquire*>* pTail = &arList;
    while (pTail->m_pkNext)
        pTail = pTail->m_pkNext;
    if (pTail->m_item) {
        struct ListNode : BSSimpleList<ObjectstoAcquire*> {
            ListNode(ObjectstoAcquire* p) { m_item = p; m_pkNext = 0; }
            static void* operator new(size_t n) { return MemoryManager::Instance().Allocate(n, 0, false); }
        };
        pTail->m_pkNext = new ListNode(apItem);
    } else {
        pTail->m_item = apItem;
    }
}

class AIProcess
{
public:
    TESPackage* GetPackageThatIsRunning();

private:
    void EvaluateOrderAcquireList_MiddleHigh(EvaluateForAcquire_Results& arResults);
    void SortObjectListByType();
    void SortObjectListByDistance();

public:
    MiddleLowProcessData* pMiddleLow;                           // 0x00
    MiddleHighProcessData* pMiddleHigh;                          // 0x08
    HighProcessData* pHigh;                                // 0x10
    ActorPackage CurrentPackage;                // 0x18
    unsigned char pad_048[0x20];
    BSSimpleList<ObjectstoAcquire*> ObjectList; // 0x68
};

// src: PC_PDB_2019 0x140e7b990
void AIProcess::EvaluateOrderAcquireList_MiddleHigh(EvaluateForAcquire_Results& arResults)
{
    TESPackage* pPackage = GetPackageThatIsRunning();
    bool bAllowBuy;
    bool bAllowSteal;
    bool bAllowKill;
    if (pPackage) {
        unsigned short usFlags = pPackage->usFlags;
        bAllowBuy = ((usFlags >> 8) & 1) != 0;
        bAllowSteal = ((usFlags >> 10) & 1) != 0;
        bAllowKill = ((usFlags >> 9) & 1) != 0;
    } else {
        bAllowBuy = false;
        bAllowSteal = false;
        bAllowKill = false;
    }

    for (unsigned int i = 0; i < arResults.resultsA.size; ++i) {
        ObjectstoAcquire& rEntry = static_cast<ObjectstoAcquire*>(arResults.resultsA.data)[i];
        NiPointer<TESObjectREFR> spref;
        ResolveRef(rEntry.hRef, spref);
        TESBoundObject* pObj = rEntry.pObject;
        if (spref) {
            bool bAdd = true;
            bool bReady = false;
            if (!TESObjectREFR_GetOwner(spref) && !AsActor(spref)) {
                rEntry.iWantValue = static_cast<int>(TESObjectREFR_GetDistanceFromReference(arResults.pActor, spref, false, false));
                bReady = true;
            } else {
                TBO_InstanceData* pInst;
                if (rEntry.spExtra)
                    pInst = rEntry.spExtra->GetInstanceData();
                else
                    pInst = 0;
                int iValue = TESValueForm::GetFormValue(pObj, pInst);
                if (!IsDead(spref, false) && static_cast<int>(TESObjectREFR_GetGoldAmount(arResults.pActor)) >= iValue) {
                    Actor* pSeller = AsActor(spref);
                    if (!pSeller) {
                        TESNPC* pNPC = dynamic_cast<TESNPC*>(TESObjectREFR_GetOwner(spref));
                        if (pNPC) {
                            NiPointer<Actor> spSeller;
                            ResolveActor(BSTSingletonSDMBase_pinstanceS_ProcessLists->GetActorRefInHigh(pNPC, false), spSeller);
                            pSeller = spSeller;
                        }
                    }
                    if (pSeller && bAllowBuy && Actor_CalculateSellsBuysObject(pSeller, pObj, false, false, false, false)
                        && static_cast<int>(TESObjectREFR_GetGoldAmount(arResults.pActor)) >= iValue) {
                        if (!IsPlayerTeammate(arResults.pActor)) {
                            rEntry.eType = ACQUIRE_TYPE_BUY_NPC;
                            rEntry.iWantValue = static_cast<int>(TESObjectREFR_GetDistanceFromReference(arResults.pActor, spref, false, false));
                            bReady = true;
                        } else {
                            bAdd = false;
                        }
                    }
                }
                if (!bReady) {
                    if (AsActor(spref) && IsDead(spref, false))
                        bAdd = true;
                    if (bAllowSteal || bAllowKill) {
                        if (!AsActor(spref)) {
                            if (rEntry.eType == ACQUIRE_TYPE_NOOWNED_CONTAINER) {
                                rEntry.eType = ACQUIRE_TYPE_PICKPOCKET;
                                PACKAGE_OBJECT_TYPE eUseItem = POT_NONE;
                                if (!Actor_HasObjects(arResults.pActor, pLockpick, POT_NONE, 1, 0, eUseItem) && TESObjectREFR_GetLock(spref))
                                    bAdd = false;
                            } else {
                                rEntry.eType = ACQUIRE_TYPE_STEALGROUND;
                            }
                        } else if (bAllowSteal) {
                            if (!IsPlayerTeammate(arResults.pActor))
                                rEntry.eType = ACQUIRE_TYPE_PICKPOCKET;
                            else
                                bAdd = false;
                        } else if (bAllowKill) {
                            if (!IsPlayerTeammate(arResults.pActor))
                                rEntry.eType = ACQUIRE_TYPE_KILL;
                            else
                                bAdd = false;
                        }
                        rEntry.bSteal = bAllowSteal;
                        rEntry.bKill = bAllowKill;
                        bReady = bAdd;
                    }
                }
            }

            if (bReady) {
                TESObjectREFR_SetTargeted(spref, true);
                ObjectstoAcquire* pNew = new ObjectstoAcquire(rEntry);
                if (pNew)
                    AddTail(ObjectList, pNew);
            }
        }
    }

    SortObjectListByType();
    SortObjectListByDistance();
}
}   // namespace ns_AIProcess_EvaluateOrderAcquireList_MiddleHigh

// @f4 0x140e81200  game/ai/AIProcess_MiddleHigh.cpp:8157
namespace ns_AIProcess_ProcessAcquire_MiddleHigh {
// src: PC_PDB_2019 0x140e81200

struct ObjectstoAcquire;
template<> class BSSimpleList<ObjectstoAcquire*>
{
public:
    typedef void (*DeallocateFunction)(BSSimpleList* apNode, void* apArgument);
    void Remove(ObjectstoAcquire* const& arItem, DeallocateFunction apDeallocateFunction = nullptr, void* apArgument = nullptr);
    bool IsEmpty() const { return !m_pkNext && !m_item; }
    ObjectstoAcquire* m_item;
    BSSimpleList* m_pkNext;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

enum PACKAGE_OBJECT_TYPE
{
    PACKAGE_OBJECT_WORN_ITEMS = 17
};
enum ACQUIRE_OBJECT_TYPE
{
    ACQUIRE_TYPE_PICKPOCKET = 5
};
struct PACKAGE_DATA
{
    unsigned int iPackFlags;
    char cPackType;
};


class PackageTarget
{
public:
    int GetTargObjectType();
    ObjectRefHandle* GetTargReference(ObjectRefHandle* apResult);
};

class TESPackage : public TESForm
{
public:
    virtual bool IsActorAtLocation(Actor* apActor, bool abCheckRadius, float afRadius, bool abUnknown);
    int GetInitialTargetCount();
    PACKAGE_DATA PackData;
    unsigned char pad_0028[0x18];
    PackageTarget* pPackTarg;
    unsigned char pad_0048[0x78];
    int ePROCEDURE_TYPE;
};

struct ObjectstoAcquire
{
    ObjectRefHandle hRef;
    unsigned char pad_0004[0x1c];
    ACQUIRE_OBJECT_TYPE eType;
};


class TESBoundObject;

class AIProcess
{
public:
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
    ActorPackage CurrentPackage;
    float fHourLastProcessed;
    float fTimeAdjustmentsMade;
    unsigned int iDateLastProcessed;
    CachedValues* pCachedValues;
    int iNumberItemsActivate;
    BSSimpleList<ObjectstoAcquire*> ObjectList;
    BSSimpleList<TESObjectREFR*> GenericLocationsList;
    ObjectstoAcquire* pAcquireObject;
    ObjectstoAcquire* pSavedAcquireObject;
    float fEssentialDownTimer;
    float fDeathTime;
    float fTrackedDamage;
    TESBoundObject* pItemBeingUsed;
    AITimer fCombatDelayTimer;
    ObjectRefHandle hFollowTarget;
    ObjectRefHandle hTarget;
    ObjectRefHandle hGenericLocation;
    ObjectRefHandle hGenericSecondLocation;
    BGSListForm* pTargetFormList;
    unsigned int CurrentSpeakingTopicID;
    ObjectRefHandle hPatrolLocation;
    ObjectRefHandle hIdleTarget;
    short sFormListNumb;
    unsigned char ucLowProcessFlags;
    unsigned char ucProcessLevel;
    bool bSkippedTimeStampForPathing;
    bool bIgnoringCombat;
    bool bEndAlarmOnActor;
    bool bEscortingPlayer;
    bool bUpdateEditorDeadModel;
    bool bEditorDeadActive;
    bool InitializingPosition;

    TESPackage* GetPackageThatIsRunning();
    bool ProcessActivate_MiddleHigh(Actor* apActor, bool abActivate);
    int GetProcedureIndexRunning();
    void AddToProcedureIndexRunning(Actor* apActor, int aiIndex);
    void SetTarget(Actor* apActor, ObjectRefHandle* apTarget);
    bool CheckIfHasObject_LowOrMiddleHigh(Actor* apActor, int aiCount);
    void SetTargetForPackage(Actor* apActor);
    void ProcessBuyObject_MiddleHigh(Actor* apActor);
    void SetProcedureIndexRunning(int aiIndex);
private:
    void ProcessAcquire_MiddleHigh(Actor* apActor);
};

template <unsigned Bit>
inline bool TestFlag(unsigned int auiFlags)
{
    return ((auiFlags >> Bit) & 1) != 0;
}

extern const float real_bf800000;
void *TESObjectREFR_InitDefaultWorn(TESObjectREFR* apRef, bool abA, bool abB);

struct BSHandleEntry {
    uint32_t uiFlags;
    uint32_t uiPad;
    BSHandleRefObject* pObject;
};
extern BSHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template<class T0, class T1> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T0, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T0>& arPointer);
    static bool GetSmartPointer(const BSPointerHandle<T0, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T0>& arPointer);
};
template<class T0, class T1>
bool BSPointerHandleManagerInterface<T0, T1>::GetSmartPointer(
    BSPointerHandle<T0, BSUntypedPointerHandle<21, 5> >& arHandle,
    NiPointer<T0>& arPointer)
{
    uint32_t uiHandle = arHandle.iBits;
    if (uiHandle != 0)
    {
        uint32_t uiIndex = uiHandle & 0x1FFFFF;
        uint32_t uiAge = uiHandle & 0x3E00000;
        BSHandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        BSHandleRefObject* pObj = rEntry.pObject;
        arPointer = pObj ? static_cast<T0*>(pObj) : 0;
        uint32_t uiEntryFlags = rEntry.uiFlags;
        if (!(uiEntryFlags & 0x04000000) || (uiEntryFlags & 0x3E00000) != uiAge
            || (arPointer->BSHandleRefObject::GetRefCount() >> 11) != uiIndex)
        {
            arHandle.iBits = 0;
            arPointer = 0;
        }
    }
    else
    {
        arPointer = 0;
    }
    return arPointer != 0;
}
template<class T0, class T1>
bool BSPointerHandleManagerInterface<T0, T1>::GetSmartPointer(
    const BSPointerHandle<T0, BSUntypedPointerHandle<21, 5> >& arHandle,
    NiPointer<T0>& arPointer)
{
    uint32_t uiHandle = arHandle.iBits;
    if (uiHandle != 0)
    {
        uint32_t uiIndex = uiHandle & 0x1FFFFF;
        uint32_t uiAge = uiHandle & 0x3E00000;
        BSHandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        BSHandleRefObject* pObj = rEntry.pObject;
        arPointer = pObj ? static_cast<T0*>(pObj) : 0;
        uint32_t uiEntryFlags = rEntry.uiFlags;
        if (!(uiEntryFlags & 0x04000000) || (uiEntryFlags & 0x3E00000) != uiAge
            || (arPointer->BSHandleRefObject::GetRefCount() >> 11) != uiIndex)
        {
            arPointer = 0;
        }
    }
    else
    {
        arPointer = 0;
    }
    return arPointer != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> ObjectRefHandleManager;

inline Actor* AsActor(TESForm* apForm)
{
    return apForm->cFormType == 0x41 ? static_cast<Actor*>(apForm) : nullptr;
}

void AIProcess::ProcessAcquire_MiddleHigh(Actor* apActor)
{
    TESPackage* pPackage = GetPackageThatIsRunning();
    if (pPackage != nullptr)
    {
        int iTargetCount = 1;
        if (pPackage->pPackTarg != nullptr)
            iTargetCount = pPackage->GetInitialTargetCount();
        PackageTarget* pPackTarg = pPackage->pPackTarg;
        NiPointer<TESObjectREFR> sptarget;
        ObjectRefHandleManager::GetSmartPointer(this->hTarget, sptarget);
        if (pPackage->PackData.cPackType == 0 && pPackTarg != nullptr
            && pPackTarg->GetTargObjectType() == PACKAGE_OBJECT_WORN_ITEMS)
        {
            ProcessActivate_MiddleHigh(apActor, true);
            if (GetProcedureIndexRunning() > 1)
            {
                if (!this->ObjectList.IsEmpty())
                {
                    AddToProcedureIndexRunning(apActor, -1);
                    this->pAcquireObject = this->ObjectList.m_item;
                    this->ObjectList.Remove(this->pAcquireObject);
                    ObjectRefHandle ahRef = this->pAcquireObject->hRef;
                    SetTarget(apActor, &ahRef);
                }
                else
                {
                    TESObjectREFR_InitDefaultWorn(apActor, true, true);
                }
            }
            return;
        }
        if (CheckIfHasObject_LowOrMiddleHigh(apActor, iTargetCount))
        {
            MiddleHighProcessData* pMiddleHigh = this->pMiddleHigh;
            if (pMiddleHigh != nullptr && pMiddleHigh->RunOncePackage.pPackage != nullptr)
            {
                if (pPackage->ePROCEDURE_TYPE == PACKAGE_PROCEDURE_EXPLORE_ACQUIRE_GENERIC)
                    AddToProcedureIndexRunning(apActor, 2);
                else
                    AddToProcedureIndexRunning(apActor, 1);
            }
            else if (pPackage->IsActorAtLocation(apActor, false, real_bf800000, false)
                || pPackage->PackData.cPackType == 2)
            {
                if (pPackage->ePROCEDURE_TYPE == PACKAGE_PROCEDURE_EXPLORE_ACQUIRE_GENERIC)
                    AddToProcedureIndexRunning(apActor, 2);
                else
                    AddToProcedureIndexRunning(apActor, 1);
            }
            else
            {
                SetProcedureIndexRunning(0);
            }
        }
        else
        {
            if (sptarget == nullptr || TestFlag<5>(sptarget->iFormFlags) || TestFlag<11>(sptarget->iFormFlags))
            {
                SetTargetForPackage(apActor);
                ObjectRefHandleManager::GetSmartPointer(this->hTarget, sptarget);
            }
            if (sptarget == nullptr)
            {
                AddToProcedureIndexRunning(apActor, 1);
                return;
            }
            Actor* pTargetActor = AsActor(sptarget);
            if (pTargetActor != nullptr)
            {
                if (this->pAcquireObject != nullptr)
                {
                    if (this->pAcquireObject->eType == ACQUIRE_TYPE_PICKPOCKET)
                        ProcessActivate_MiddleHigh(apActor, false);
                    else
                        ProcessBuyObject_MiddleHigh(apActor);
                }
            }
            else if (this->pAcquireObject != nullptr)
            {
                ProcessActivate_MiddleHigh(apActor, false);
            }
            else
            {
                PackageTarget* pTarget = pPackage->pPackTarg;
                ObjectRefHandle result;
                const ObjectRefHandle& hPackTarget = *pTarget->GetTargReference(&result);
                NiPointer<TESObjectREFR> sppacktarget;
                ObjectRefHandleManager::GetSmartPointer(hPackTarget, sppacktarget);
                if (pTarget && sppacktarget && sppacktarget == sptarget)
                    ProcessActivate_MiddleHigh(apActor, true);
                else
                {
                    AddToProcedureIndexRunning(apActor, 1);
                    // Q14: this path leaves through the shared release of sptarget at the end of the block; a return
                    // here gets a release of its own.
                    goto Done;
                }
            }
            if (apActor->GetCurrentProcessType() != 1 || apActor->GetDesiredProcessLevel() != 1)
                return;
            if (CheckIfHasObject_LowOrMiddleHigh(apActor, iTargetCount))
            {
                MiddleHighProcessData* pMiddleHigh = this->pMiddleHigh;
                if (pMiddleHigh != nullptr && pMiddleHigh->RunOncePackage.pPackage != nullptr)
                {
                    if (pPackage->ePROCEDURE_TYPE == PACKAGE_PROCEDURE_EXPLORE_ACQUIRE_GENERIC)
                        AddToProcedureIndexRunning(apActor, 2);
                    else
                        AddToProcedureIndexRunning(apActor, 1);
                }
                else if (pPackage->IsActorAtLocation(apActor, false, real_bf800000, false)
                    || pPackage->PackData.cPackType == 2)
                {
                    if (pPackage->ePROCEDURE_TYPE == PACKAGE_PROCEDURE_EXPLORE_ACQUIRE_GENERIC)
                        AddToProcedureIndexRunning(apActor, 2);
                    else
                        AddToProcedureIndexRunning(apActor, 1);
                }
                else
                {
                    SetProcedureIndexRunning(0);
                }
            }
        Done:
            ;
        }
    }
}
}   // namespace ns_AIProcess_ProcessAcquire_MiddleHigh
