// Functions of game/ai/PlayerCharacter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MagicTarget.h"
#include "BSReadWriteLock.h"
#include "Actor.h"
#include "TESObjectREFR.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "AIProcess.h"
#include "BSSimpleList.h"
#include <new>
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSSpinLock.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "Setting.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiPointer.h"
#include <float.h>
#include <string.h>
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include <type_traits>
#include <stddef.h>
#include <stdint.h>
#include "BSPointerHandle.h"
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include <cstdint>
#include "shared/BSIntToType.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/SubgraphIdentifier.h"
#include "shared/HandleManager.h"
#include "shared/BSTValueRequestEvent.h"
#include "BSTSingletonImplicit.h"
#include "shared/SubgraphHandle.h"
#include "NiAVObject.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "shared/CombatTarget.h"
#include "shared/RefObject.h"
#include "shared/TESModel.h"
#include "shared/BGSPackageDataList.h"
#include "shared/BSPathingLockData.h"
#include "shared/BSTArrayIteratorBase.h"
#include "shared/BSTArrayIterator.h"
#include "SEX.h"
#include "shared/BSPointerHandleManagerInterface.h"
#include "shared/TESObjectWEAP.h"
#include "BSExtraData.h"
#include "types/BGSKeyword.h"
#include "IMovementInterface.h"
#include "types/SubtitleManager.h"
#include "types/BSAnimationGraphManager.h"
#include "types/BGSScene.h"
#include "types/ScrapHeap.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/EffectShaderData.h"
#include "types/DoorTeleportData.h"
#include "types/BGSEquipSlot.h"
#include "types/BGSBehaviorRootData.h"
#include "types/BGSTransform.h"
#include "types/LOADED_REF_DATA.h"
#include "types/ExtraDataList.h"
#include "types/Projectile.h"
#include "types/TESFaction.h"
#include "types/BGSAnimationSequencer.h"
#include "types/BGSDialogueBranch.h"
#include "types/BGSLocation.h"
#include "types/DialogueResponse.h"
#include "types/TBO_InstanceData.h"
#include "types/BGSObjectInstanceExtra.h"
#include "types/NiNode.h"
#include "types/ModelReferenceEffect.h"
#include "types/PlayerCamera.h"
#include "types/BGSStoryEvent.h"
#include "types/TeleportPath.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/DialoguePackage.h"
#include "types/BGSSaveLoadGame.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/QueuedChildren.h"
#include "types/TESPackage.h"
#include "types/TESTopicInfo.h"
#include "types/WeaponAnimationGraphManagerHolder.h"
#include "enums/BSContainer.h"
#include "enums/COMMAND_TYPE.h"
#include "enums/INTERACTION_EXIT.h"
#include "enums/PACKAGE_OBJECT_TYPE.h"
#include "enums/PLAYER_ACTION.h"
#include "enums/RESET_3D_FLAGS.h"
#include "enums/SCENE_ACTION_PLAYER_RESPONSE_TYPE.h"
#include "enums/UI_MESSAGE_TYPE.h"

// @f4 0x140e99540  game/ai/PlayerCharacter.cpp:4944
namespace ns_PlayerCharacter_Sleep {
struct Object3
{
    uint8_t pad0[0x180];
    struct Object4* m180;
};

struct Object4
{
    uint8_t pad0[0x1a];
    uint8_t m1a;
};

struct SmartPtr
{
    TESObjectREFR* ptr;
    SmartPtr() : ptr(0) {}
    ~SmartPtr()
    {
        if (ptr)
            ptr->DecRefCount();
    }
};

class PlayerCharacter : public Actor
{
public:
    uint8_t pad490[0x6dc];
    unsigned int uiSleepSeconds;
    uint8_t padb70[0x28d];
    uint8_t b0 : 1;
    uint8_t b1 : 1;
    uint8_t bSleeping : 1;
};

extern unsigned char bSleepInterruptedS;
extern void* BSTSingletonSDMBase_pinstanceS_Calendar;
extern float real_3d2aaaab;
void* BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(void*, void*) throw();
float Calendar_GetDaysPassedExact(void*);
void TESObjectREFR_Events_SendSleepStartEvent(float, float, void*);
void Actor_ApplySpell(void*, void*, void*, void*);
uint32_t* AIProcess_GetCurrentFurniture(void*, uint32_t*) throw();

void PlayerCharacter_Sleep(PlayerCharacter* __restrict apThis, int aiHours)
{
    bSleepInterruptedS = 0;
    int seconds = aiHours * 0xe10;
    if (seconds < 0)
        seconds = 0;
    apThis->uiSleepSeconds = seconds;
    apThis->bSleeping = (seconds != 0);
    uint32_t tmp;
    uint32_t* handle = AIProcess_GetCurrentFurniture(apThis->pCurrentProcess, &tmp);
    SmartPtr spfurptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handle, &spfurptr);
    if (spfurptr.ptr != 0)
    {
        Object3* furn = (Object3*)spfurptr.ptr->data.pObjectReference;
        if (furn != 0 && furn->m180 != 0 && furn->m180->m1a == 0x19)
        {
            Actor_ApplySpell(apThis, furn->m180, apThis, furn);
        }
    }
    float daysPassed = Calendar_GetDaysPassedExact(BSTSingletonSDMBase_pinstanceS_Calendar);
    if (apThis->bSleeping)
    {
        TESObjectREFR_Events_SendSleepStartEvent(daysPassed, (float)aiHours * real_3d2aaaab + daysPassed, &spfurptr);
    }
}
}   // namespace ns_PlayerCharacter_Sleep

// @f4 0x140e996f0  game/ai/PlayerCharacter.cpp:4997
namespace ns_PlayerCharacter_WakeUp {





struct SmartPtr {
    NiPointer<TESObjectREFR> reference;
};

bool ResolveHandle(const uint32_t*, SmartPtr&);
uint32_t* AIProcess_GetCurrentFurnitureHandle(void*, uint32_t*);

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle {
public:
    explicit BSPointerHandle(uint32_t value) { this->value = value; }
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

class AIProcess {
public:
    void SetPlayerBed(ObjectRefHandle);
};

class Actor : public TESObjectREFR {
public:
    void RestoreFullHealthAndConditions();

protected:
    unsigned char actorData[0x300 - sizeof(TESObjectREFR)];
    AIProcess* currentProcess;
};

class PlayerCharacter : public Actor {
public:
    void WakeUp();

private:
    unsigned char playerData[0xb6c - sizeof(Actor)];
    float restTimer;
    unsigned char restState[0xdfd - 0xb70];
    unsigned char restFlags;
};

class ProcessLists {
public:
    void Update3DAfterResting();
    void ChangeProcessLevelTempList();
};

class BGSSaveLoadManager {
public:
    enum QUEUED_TASK { kAutoSave = 1 };
    void QueueSaveLoadTask(QUEUED_TASK);
};

namespace TESObjectREFR_Events {
void SendSleepStopEvent(bool interrupted, const NiPointer<TESObjectREFR>& bed);
void SendWaitStopEvent(bool interrupted);
}

extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern BGSSaveLoadManager* pSaveLoadManager;
extern bool bsleep; // True for sleep, false for waiting.
extern bool bSleepInterruptedS; // Rest was interrupted.
extern uint32_t BSUntypedPointerHandle_21_5_hNull; // Empty reference handle.
extern bool bSaveOnRest_uValue_str; // Save on rest.
extern bool bSaveOnWait_uValue_str; // Save on wait.
extern int iDifficultySetting_G_uValue_str; // Configured difficulty.
extern bool bStroud_uValue_str; // Survival difficulty enabled.

inline bool IsSurvivalDifficulty()
{
    int difficulty = iDifficultySetting_G_uValue_str;
    if (difficulty <= 6) {
        if (difficulty < 0)
            return false;
        if (difficulty >= 5)
            difficulty = 5 + static_cast<int>(bStroud_uValue_str != false);
    } else {
        difficulty = 5 + static_cast<int>(bStroud_uValue_str != false);
    }
    return difficulty == 6;
}

// src: PC_PDB_2019 0x140e996f0
void PlayerCharacter::WakeUp()
{
    restFlags &= ~4;
    restTimer = 0.0f;
    BSTSingletonSDMBase_pinstanceS_ProcessLists->Update3DAfterResting();
    BSTSingletonSDMBase_pinstanceS_ProcessLists->ChangeProcessLevelTempList();
    if (bsleep) {
        RestoreFullHealthAndConditions();
        uint32_t furnitureHandle;
        const uint32_t* handle = AIProcess_GetCurrentFurnitureHandle(currentProcess, &furnitureHandle);
        SmartPtr spfurptr;
        ResolveHandle(handle, spfurptr);
        TESObjectREFR_Events::SendSleepStopEvent(bSleepInterruptedS, spfurptr.reference);
        currentProcess->SetPlayerBed(ObjectRefHandle(BSUntypedPointerHandle_21_5_hNull));
        bSleepInterruptedS = false;
        if (bSaveOnRest_uValue_str || IsSurvivalDifficulty())
            pSaveLoadManager->QueueSaveLoadTask(BGSSaveLoadManager::kAutoSave);
    } else {
        TESObjectREFR_Events::SendWaitStopEvent(bSleepInterruptedS);
        if (bSaveOnWait_uValue_str && !IsSurvivalDifficulty())
            pSaveLoadManager->QueueSaveLoadTask(BGSSaveLoadManager::kAutoSave);
    }
    bsleep = true;
}
}   // namespace ns_PlayerCharacter_WakeUp

// @f4 0x140e99ac0  game/ai/PlayerCharacter.cpp:14641
namespace ns_PlayerCharacter_ShowShield {
class MemoryManager {
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* allocation, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}


class TESFileArray;
class TESForm {
public:
    enum FormType { kArmor = 0x1d, kLight = 0x22 };
    unsigned char GetFormType() const { return formType; }

private:
    const void* vtable;
    const TESFileArray* sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

class TESObjectARMA;
class BGSTextureSet;

struct BGSObjectInstance {
    TESForm* object;
    TBO_InstanceData* instanceData;
};

class HandleListHead {
public:
    struct HandleList;
};

struct BIPOBJECT {
    BGSObjectInstance parent;
    BGSObjectInstanceExtra* modExtra;
    TESObjectARMA* armorAddon;
    TESModel* part;
    BGSTextureSet* skinTexture;
    NiAVObject* partClone;
    HandleListHead::HandleList* handleList;
    WeaponAnimationGraphManagerHolder* objectGraphManager;
    ModelReferenceEffect* hitEffect;
    bool skinned;
};

enum BIPED_OBJECT : int { kNoBipedObject = -1, kBipedObjectCount = 44 };

class BipedAnim {
public:
    ~BipedAnim();
    void IncRef() { _InterlockedIncrement(&refCount); }
    long DecRef() { return _InterlockedDecrement(&refCount); }
    static void operator delete(void* allocation) { MemoryManager::GetSingleton().Deallocate(allocation, false); }
    BIPOBJECT* GetBipedObject(BIPED_OBJECT slot) { return objects + slot; }

private:
    volatile long refCount;
    NiNode* root;
    BIPOBJECT objects[kBipedObjectCount];
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other) : value(other.value)
    {
        if (other.value)
            other.value->IncRef();
    }
    ~BSTSmartPointer()
    {
        if (value && value->DecRef() == 0)
            delete value;
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* next = other.value;
        if (next != value) {
            T* previous = value;
            value = next;
            if (value)
                value->IncRef();
            if (previous && previous->DecRef() == 0)
                delete previous;
        }
        return *this;
    }
    T* get() const { return value; }
    T* operator->() const { return value; }

private:
    T* value;
};

class TESObjectREFR {
public:
    const BSTSmartPointer<BipedAnim>& GetBiped(bool firstPerson) const { return vtable->getBiped(this, firstPerson); }

private:
    struct VTable {
        void* precedingGetBiped[0x508 / sizeof(void*)];
        const BSTSmartPointer<BipedAnim>& (*getBiped)(const TESObjectREFR*, bool);
    };
    const VTable* vtable;
};

class Actor : public TESObjectREFR {};

// Looks up the shield slot on the actor reference's base form and race.
extern "C" BIPED_OBJECT TESObjectREFR_GetShieldObject(const TESObjectREFR*);

class PlayerCharacter : public Actor {
public:
    void ShowShield();
};

inline void ShowShieldObject(const BSTSmartPointer<BipedAnim>& biped, BIPED_OBJECT slot)
{
    if (!biped.get())
        return;
    BIPOBJECT* shield = biped->GetBipedObject(slot);
    if (!shield)
        return;
    NiAVObject* clone = shield->partClone;
    if (clone && shield->parent.object) {
        const unsigned char type = shield->parent.object->GetFormType();
        if (type == TESForm::kArmor || type == TESForm::kLight)
            clone->SetAppCulled(false);
    }
}

// src: PC_PDB_2019 0x140e99ac0
void PlayerCharacter::ShowShield()
{
    const BIPED_OBJECT slot = TESObjectREFR_GetShieldObject(this);
    if (slot != kNoBipedObject) {
        BSTSmartPointer<BipedAnim> biped = GetBiped(false);
        ShowShieldObject(biped, slot);
        biped = GetBiped(true);
        ShowShieldObject(biped, slot);
    }
}
}   // namespace ns_PlayerCharacter_ShowShield

// @f4 0x140e99ed0  game/ai/PlayerCharacter.cpp:11345
namespace ns_PlayerCharacter_InitiateVampireFeedPackage {
class Actor;
class TESPackage;
class MovementControllerNPC
{
public:
    void SetAIDriven();
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }

    T* pObject;
};

class BSHandleRefObject : public NiRefObject
{
public:
    uint32_t QRefCount() const { return m_uiRefCount & 0x3FF; }
};

class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x18];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiHandle(arHandle.uiHandle) {}

    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle) {}
    explicit BSPointerHandle(T* apObject);
};


// The handle that refers to no object.
extern BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
    // An object that is being destroyed (no references left) gets the null handle.
    static BSPointerHandle<T> GetHandle(T* apObject)
    {
        if (apObject && apObject->QRefCount() == 0)
        {
            return BSUntypedPointerHandle_21_5_hNull;
        }
        return CreateHandle(apObject);
    }
};

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefHandleManager;

// Builds the handle of an object.
template <class T, class Handle>
inline BSPointerHandle<T, Handle>::BSPointerHandle(T* apObject) : Handle(BSPointerHandleManagerInterface<T, HandleManager>::GetHandle(apObject))
{
}

enum PTYPE
{
    PTYPE_FIND = 0x1B,
    PTYPE_VAMPIRE_FEED = 0x25
};

enum PACK_LOC_TYPE
{
    PACK_LOC_NEAR_REFERENCE = 0
};

enum PACK_TARG_TYPE
{
    PACK_TARG_SPECIFIC_REFERENCE = 0
};

class PackageLocation
{
public:
    PackageLocation();
    virtual ~PackageLocation();

    void SetLocType(PACK_LOC_TYPE aeType);
    void SetLocReference(TESObjectREFR* apRef);

    uint8_t pad08[0x20];
};

class PackageTarget
{
public:
    PackageTarget();
    ~PackageTarget();

    void SetTargType(PACK_TARG_TYPE aeType);
    void SetTargReference(BSPointerHandle<TESObjectREFR> ahRef);
    void SetTargValue(int aiValue);

    uint8_t pad00[0x18];
};

class TESPackage
{
public:
    static TESPackage* CreatePackage(PTYPE aeType);

    void SetPackageLocation(const PackageLocation* apLocation);
    void SetPackageTarget(PackageTarget* apTarget);
    void CalculateProcedureType(TESObjectREFR* apRef);
    PackageTarget* GetPackageTarget() const { return pPackTarget; }

    uint8_t pad00[0x20];
    uint32_t uiPackFlags;
    uint8_t pad24[0x1C];
    PackageTarget* pPackTarget;
    uint8_t pad48[0x78];
    uint32_t eProcedureType;
};

class AIProcess
{
public:
    void SetRunOncePackage(TESPackage* apPackage, Actor* apActor);
    void ClearActionHeadTrackTarget(Actor* apActor, bool abClear);
    void ComputeLastTimeProcessed();
    void SetFurniture(Actor& arActor, BSPointerHandle<TESObjectREFR> ahFurniture);
    void SetFurnitureMarkerID(uint32_t auiMarkerID);
    void SetFurnitureEntryPosition(const NiPoint3& arPosition);
    void SetFurnitureEntryAngle(float afAngle);
    uint32_t GetFurnitureIndex() const;
    float GetFurnitureEntryAngle() const;
};

// AIProcess::GetOccupiedFurnitureMarkerID
uint32_t AIProcess_GetFurnitureMarkerID(const AIProcess* apProcess);
// AIProcess::GetFurnitureEntryPosition
const NiPoint3& AIProcess_GetFurnitureEntryPosition(const AIProcess* apProcess);
// Stores the furniture index on the process.
void AIProcess_SetFurnitureIndex(AIProcess* apProcess, uint32_t auiIndex);

class Actor : public TESObjectREFR
{
public:
    virtual void Unk_001();
    virtual void Unk_002();
    virtual void Unk_003();
    virtual void Unk_004();
    virtual void Unk_005();
    virtual void Unk_006();
    virtual void Unk_007();
    virtual void Unk_008();
    virtual void Unk_009();
    virtual void Unk_00A();
    virtual void Unk_00B();
    virtual void Unk_00C();
    virtual void Unk_00D();
    virtual void Unk_00E();
    virtual void Unk_00F();
    virtual void Unk_010();
    virtual void Unk_011();
    virtual void Unk_012();
    virtual void Unk_013();
    virtual void Unk_014();
    virtual void Unk_015();
    virtual void Unk_016();
    virtual void Unk_017();
    virtual void Unk_018();
    virtual void Unk_019();
    virtual void Unk_01A();
    virtual void Unk_01B();
    virtual void Unk_01C();
    virtual void Unk_01D();
    virtual void Unk_01E();
    virtual void Unk_01F();
    virtual void Unk_020();
    virtual void Unk_021();
    virtual void Unk_022();
    virtual void Unk_023();
    virtual void Unk_024();
    virtual void Unk_025();
    virtual void Unk_026();
    virtual void Unk_027();
    virtual void Unk_028();
    virtual void Unk_029();
    virtual void Unk_02A();
    virtual void Unk_02B();
    virtual void Unk_02C();
    virtual void Unk_02D();
    virtual void Unk_02E();
    virtual void Unk_02F();
    virtual void Unk_030();
    virtual void Unk_031();
    virtual void Unk_032();
    virtual void Unk_033();
    virtual void Unk_034();
    virtual void Unk_035();
    virtual void Unk_036();
    virtual void Unk_037();
    virtual void Unk_038();
    virtual void Unk_039();
    virtual void Unk_03A();
    virtual void Unk_03B();
    virtual void Unk_03C();
    virtual void Unk_03D();
    virtual void Unk_03E();
    virtual void Unk_03F();
    virtual void Unk_040();
    virtual void Unk_041();
    virtual void Unk_042();
    virtual void Unk_043();
    virtual void Unk_044();
    virtual void Unk_045();
    virtual void Unk_046();
    virtual void Unk_047();
    virtual void Unk_048();
    virtual void Unk_049();
    virtual void Unk_04A();
    virtual void Unk_04B();
    virtual void Unk_04C();
    virtual void Unk_04D();
    virtual void Unk_04E();
    virtual void Unk_04F();
    virtual void Unk_050();
    virtual void Unk_051();
    virtual void Unk_052();
    virtual void Unk_053();
    virtual void Unk_054();
    virtual void Unk_055();
    virtual void Unk_056();
    virtual void Unk_057();
    virtual void Unk_058();
    virtual void Unk_059();
    virtual void Unk_05A();
    virtual void Unk_05B();
    virtual void Unk_05C();
    virtual void Unk_05D();
    virtual void Unk_05E();
    virtual void Unk_05F();
    virtual void Unk_060();
    virtual void Unk_061();
    virtual void Unk_062();
    virtual void Unk_063();
    virtual void Unk_064();
    virtual void Unk_065();
    virtual void Unk_066();
    virtual void Unk_067();
    virtual void Unk_068();
    virtual void Unk_069();
    virtual void Unk_06A();
    virtual void Unk_06B();
    virtual void Unk_06C();
    virtual void Unk_06D();
    virtual void Unk_06E();
    virtual void Unk_06F();
    virtual void Unk_070();
    virtual void Unk_071();
    virtual void Unk_072();
    virtual void Unk_073();
    virtual void Unk_074();
    virtual void Unk_075();
    virtual void Unk_076();
    virtual void Unk_077();
    virtual void Unk_078();
    virtual void Unk_079();
    virtual void Unk_07A();
    virtual void Unk_07B();
    virtual void Unk_07C();
    virtual void Unk_07D();
    virtual void Unk_07E();
    virtual void Unk_07F();
    virtual void Unk_080();
    virtual void Unk_081();
    virtual void Unk_082();
    virtual void Unk_083();
    virtual void Unk_084();
    virtual void Unk_085();
    virtual void Unk_086();
    virtual void Unk_087();
    virtual void Unk_088();
    virtual void Unk_089();
    virtual void Unk_08A();
    virtual void Unk_08B();
    virtual void Unk_08C();
    virtual void Unk_08D();
    virtual void Unk_08E();
    virtual void Unk_08F();
    virtual void Unk_090();
    virtual void Unk_091();
    virtual void Unk_092();
    virtual void Unk_093();
    virtual void Unk_094();
    virtual void Unk_095();
    virtual void Unk_096();
    virtual void Unk_097();
    virtual void Unk_098();
    virtual void Unk_099();
    virtual void Unk_09A();
    virtual void Unk_09B();
    virtual void Unk_09C();
    virtual void Unk_09D();
    virtual void Unk_09E();
    virtual void Unk_09F();
    virtual void Unk_0A0();
    virtual void Unk_0A1();
    virtual void Unk_0A2();
    virtual void Unk_0A3();
    virtual void Unk_0A4();
    virtual void Unk_0A5();
    virtual void Unk_0A6();
    virtual void Unk_0A7();
    virtual void Unk_0A8();
    virtual void Unk_0A9();
    virtual void Unk_0AA();
    virtual void Unk_0AB();
    virtual void Unk_0AC();
    virtual void Unk_0AD();
    virtual void Unk_0AE();
    virtual void Unk_0AF();
    virtual void Unk_0B0();
    virtual void Unk_0B1();
    virtual void Unk_0B2();
    virtual void Unk_0B3();
    virtual void Unk_0B4();
    virtual void Unk_0B5();
    virtual void Unk_0B6();
    virtual void Unk_0B7();
    virtual void Unk_0B8();
    virtual void Unk_0B9();
    virtual void Unk_0BA();
    virtual void Unk_0BB();
    virtual void Unk_0BC();
    virtual void Unk_0BD();
    virtual void Unk_0BE();
    virtual void Unk_0BF();
    virtual void Unk_0C0();
    virtual void Unk_0C1();
    virtual void Unk_0C2();
    virtual void Unk_0C3();
    virtual void Unk_0C4();
    virtual void Unk_0C5();
    virtual void Unk_0C6();
    virtual void Unk_0C7();
    virtual void Unk_0C8();
    virtual void Unk_0C9();
    virtual void Unk_0CA();
    virtual void Unk_0CB();
    virtual void Unk_0CC();
    virtual void Unk_0CD();
    virtual void Unk_0CE();
    virtual void Unk_0CF();
    virtual void Unk_0D0();
    virtual void Unk_0D1();
    virtual void Unk_0D2();
    virtual void Unk_0D3();
    virtual void Unk_0D4();
    virtual void Unk_0D5();
    virtual void Unk_0D6();
    virtual void Unk_0D7();
    virtual void Unk_0D8();
    virtual void Unk_0D9();
    virtual void Unk_0DA();
    virtual void Unk_0DB();
    virtual void Unk_0DC();
    virtual void Unk_0DD();
    virtual void Unk_0DE();
    virtual void Unk_0DF();
    virtual void Unk_0E0();
    virtual void Unk_0E1();
    virtual void Unk_0E2(bool abValue);
    virtual void InitiateVampireFeedPackage(Actor* apTarget, TESObjectREFR* apFurniture);
    virtual void Unk_0E4();
    virtual void Unk_0E5();
    virtual void Unk_0E6();
    virtual void Unk_0E7();
    virtual void Unk_0E8();
    virtual void Unk_0E9();
    virtual void Unk_0EA();
    virtual void Unk_0EB();
    virtual void Unk_0EC();
    virtual void Unk_0ED();
    virtual void Unk_0EE();
    virtual void Unk_0EF();
    virtual void Unk_0F0();
    virtual void Unk_0F1();
    virtual void Unk_0F2();
    virtual void Unk_0F3();
    virtual void Unk_0F4();
    virtual void Unk_0F5();
    virtual void Unk_0F6();
    virtual void Unk_0F7();
    virtual void Unk_0F8();
    virtual void Unk_0F9();
    virtual void PutCreatedPackage(TESPackage* apPackage, bool abTempPackage, bool abCreated, bool abAllowFromFurniture);

    const BSTSmartPointer<MovementControllerNPC>& QMovementControllerNPC() const;
    void StopSprinting();

    uint8_t pad30[0x2D0];
    AIProcess* pCurrentProcess;
};

class PlayerCharacter : public Actor
{
public:
    virtual void InitiateVampireFeedPackage(Actor* apTarget, TESObjectREFR* apFurniture);

    uint8_t pad308[0x748];
    int iVampireFeedDetection;
    uint8_t padA54[0x3AA];
    uint8_t ucPlayerFlags;
};


// The player camera singleton.
extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;

class PlayerControls
{
public:
    uint8_t pad00[0x88];
    bool bControlsEnabled;
    uint8_t pad89[0x1C8];
    // Set while the player runs a vampire feed; blocks starting another one.
    bool bVampireFeeding;
};

// The player controls singleton.
extern PlayerControls* BSTSingletonSDMBase_pinstanceS_PlayerControls;

// Starts a vampire feed on apTarget: the player gets a feed package aimed at the target and takes over the
// target's furniture slot, the target gets a find package, and the camera switches to third person.
// src: PC_PDB_2019 0x140e99ed0
void PlayerCharacter::InitiateVampireFeedPackage(Actor* apTarget, TESObjectREFR* apFurniture)
{
    if (!BSTSingletonSDMBase_pinstanceS_PlayerControls->bVampireFeeding)
    {
        BSPointerHandle<TESObjectREFR> ahTarget(apTarget);
        iVampireFeedDetection = 0;
        QMovementControllerNPC()->SetAIDriven();
        StopSprinting();
        BSTSingletonSDMBase_pinstanceS_PlayerControls->bControlsEnabled = false;
        ucPlayerFlags |= 2;
        pCurrentProcess->SetRunOncePackage(nullptr, this);
        pCurrentProcess->ClearActionHeadTrackTarget(this, false);
        TESPackage* pFeedPackage = TESPackage::CreatePackage(PTYPE_VAMPIRE_FEED);
        pFeedPackage->uiPackFlags |= 6;
        PackageLocation loc;
        loc.SetLocType(PACK_LOC_NEAR_REFERENCE);
        loc.SetLocReference(this);
        pFeedPackage->SetPackageLocation(&loc);
        PackageTarget newPTarget;
        pFeedPackage->SetPackageTarget(&newPTarget);
        pFeedPackage->eProcedureType = 0x1B;
        pFeedPackage->GetPackageTarget()->SetTargType(PACK_TARG_SPECIFIC_REFERENCE);
        pFeedPackage->GetPackageTarget()->SetTargReference(ahTarget);
        pFeedPackage->GetPackageTarget()->SetTargValue(0);
        pCurrentProcess->ComputeLastTimeProcessed();
        Unk_0E2(true);
        pCurrentProcess->SetFurniture(*this, RefHandleManager::GetHandle(apFurniture));
        uint32_t uiMarkerID = AIProcess_GetFurnitureMarkerID(apTarget->pCurrentProcess);
        pCurrentProcess->SetFurnitureMarkerID(uiMarkerID);
        const NiPoint3& kEntryPosition = AIProcess_GetFurnitureEntryPosition(apTarget->pCurrentProcess);
        pCurrentProcess->SetFurnitureEntryPosition(kEntryPosition);
        float fEntryAngle = apTarget->pCurrentProcess->GetFurnitureEntryAngle();
        pCurrentProcess->SetFurnitureEntryAngle(fEntryAngle);
        uint32_t uiIndex = apTarget->pCurrentProcess->GetFurnitureIndex();
        AIProcess_SetFurnitureIndex(pCurrentProcess, uiIndex);
        PutCreatedPackage(pFeedPackage, false, true, false);
        TESPackage* pFindPackage = TESPackage::CreatePackage(PTYPE_FIND);
        pFindPackage->uiPackFlags |= 4;
        pFindPackage->CalculateProcedureType(nullptr);
        apTarget->PutCreatedPackage(pFindPackage, true, true, false);
        BSTSingletonSDMBase_pinstanceS_PlayerCamera->StartTempForced3rdPerson();
        BSTSingletonSDMBase_pinstanceS_PlayerControls->bVampireFeeding = true;
    }
}
}   // namespace ns_PlayerCharacter_InitiateVampireFeedPackage

// @f4 0x140e9a510  game/ai/PlayerCharacter.cpp:10934
namespace ns_PlayerCharacter_CheckForClosestConversation {


class TESObjectREFR
{
public:
    float GetDistanceSqFromReference(const TESObjectREFR* apRef, bool abIgnoreZ, bool abFlag2, bool abFlag3) const;

    uint64_t uiFormData[4];
    BSHandleRefObject kHandleRef;
};

class Actor : public TESObjectREFR
{
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->kHandleRef.DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    unsigned int iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

class DialoguePackage
{
public:
    BSPointerHandle<Actor> GetActorStartedConversation() const;
    BSPointerHandle<Actor> GetTargetOfConversation() const;
};

class PlayerCharacter : public Actor
{
public:
    void CheckForClosestConversation(Actor* apSpeaker, Actor* apTarget, DialoguePackage* apDialogPack);

    char pad30[0x9f8 - 0x30];
    DialoguePackage* pClosestConversation;
};

extern NiPointer<PlayerCharacter> pPlayer;

inline NiPointer<Actor> GetActorPointer(const BSPointerHandle<Actor>& arHandle)
{
    NiPointer<Actor> spActor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arHandle, spActor);
    return spActor;
}

// src: PC_PDB_2019 0x140e9a510
void PlayerCharacter::CheckForClosestConversation(Actor* apSpeaker, Actor* apTarget, DialoguePackage* apDialogPack)
{
    float fNewDist = apSpeaker->GetDistanceSqFromReference(pPlayer, false, false, true);
    float fTargetDist = apTarget->GetDistanceSqFromReference(pPlayer, false, false, true);
    if (!(fTargetDist >= fNewDist))
        fNewDist = fTargetDist;

    float fCloseDist = 3.402823466e+38f;
    if (pPlayer->pClosestConversation) {
        NiPointer<Actor> spcloseactor = GetActorPointer(pPlayer->pClosestConversation->GetActorStartedConversation());
        NiPointer<Actor> sptargetactor = GetActorPointer(pPlayer->pClosestConversation->GetTargetOfConversation());
        if (spcloseactor)
            fCloseDist = spcloseactor->GetDistanceSqFromReference(pPlayer, false, false, true);
        if (sptargetactor) {
            float fDist = sptargetactor->GetDistanceSqFromReference(pPlayer, false, false, true);
            if (!(fDist >= fCloseDist))
                fCloseDist = fDist;
        }
    }

    if (apTarget == pPlayer || apSpeaker == pPlayer) {
        pPlayer->pClosestConversation = 0;
    } else if ((!pPlayer->pClosestConversation && !(fNewDist > 1440000.0f)) || (pPlayer->pClosestConversation && fCloseDist >= fNewDist)) {
        pPlayer->pClosestConversation = apDialogPack;
    }
}
}   // namespace ns_PlayerCharacter_CheckForClosestConversation

// @f4 0x140e9e7a0  game/ai/PlayerCharacter.cpp:3886
namespace ns_PlayerCharacter_UpdateFreeCamera {

extern "C" __declspec(thread) unsigned int etMemContextS;

class MemoryContextScope
{
public:
    explicit MemoryContextScope(unsigned int context) : previous(etMemContextS)
    {
        etMemContextS = context;
    }
    ~MemoryContextScope() { etMemContextS = previous; }
private:
    unsigned int previous;
};

class TESCameraState
{
public:
    unsigned int QID() const
    {
        return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x20);
    }
};
class PlayerCamera
{
public:
    void UpdateFreeCamera();
    bool IsFreeRotation() const
    {
        const TESCameraState* state = CurrentState();
        return state ? state->QID() >= 8 : false;
    }
    const TESCameraState* CurrentState() const
    {
        return *reinterpret_cast<TESCameraState* const*>(reinterpret_cast<const char*>(this) + 0x28);
    }
};

class NiLight;
class PlayerCharacter : public Actor
{
public:
    void UpdateFreeCamera(float afDelta, bool abFreezeTime);
    void PlayerSleep();
    NiLight*& PipboyLight()
    {
        return *reinterpret_cast<NiLight**>(reinterpret_cast<char*>(this) + 0xC48);
    }
    bool SleepRequested() const
    {
        return (*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 0xDFD) & 4) != 0;
    }
};

extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern PlayerCharacter* pPlayer_2;

struct EquippedItemUpdate
{
    float* deltaTime;
    PlayerCharacter* player;
};

extern void AIProcess_RandomlyPlaySpecialIdles(AIProcess*, Actor*); // RandomlyPlaySpecialIdles
extern void AIProcess_ClearCurrentPackage(AIProcess*, Actor&); // ClearCurrentPackage
extern TESPackage* AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(AIProcess*); // GetRunOncePackage
extern void AIProcess_ClearRunOncePackage(AIProcess*, Actor&); // ClearRunOncePackage
extern void TESObjectREFR_SetNoCollision(TESObjectREFR*, bool); // SetNoCollision
extern void Actor_Update(Actor*, float); // Actor::Update
extern void AIProcess_ForEachEquippedItem_lambda_bb364c99(AIProcess*, unsigned char, EquippedItemUpdate***); // ForEachEquippedItem
extern void AIProcess_CheckForExpiredDetectionEvent(AIProcess*); // CheckForExpiredDetectionEvent
extern void AIProcess_CalculateLightValue(AIProcess*, Actor*, bool); // CalculateLightValue

// src: PC_PDB_2019 0x140e9e7a0
void PlayerCharacter::UpdateFreeCamera(float afDelta, bool abFreezeTime)
{
    MemoryContextScope context(0x66);
    PipboyLight() = nullptr;
    BSTSingletonSDMBase_pinstanceS_PlayerCamera->UpdateFreeCamera();

    if (!abFreezeTime)
    {
        if (BSTSingletonSDMBase_pinstanceS_PlayerCamera->IsFreeRotation())
            AIProcess_RandomlyPlaySpecialIdles(pCurrentProcess, this);

        if (pPlayer_2->pCurrentProcess->CurrentPackage.pPackage)
            AIProcess_ClearCurrentPackage(pPlayer_2->pCurrentProcess, *pPlayer_2);

        if (AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(pPlayer_2->pCurrentProcess))
            AIProcess_ClearRunOncePackage(pPlayer_2->pCurrentProcess, *pPlayer_2);

        if (SleepRequested())
            PlayerSleep();

        TESObjectREFR_SetNoCollision(this, false);
        Actor_Update(this, afDelta);
        EquippedItemUpdate update = { &afDelta, this };
        EquippedItemUpdate* action = &update;
        EquippedItemUpdate** callback = &action;
        AIProcess_ForEachEquippedItem_lambda_bb364c99(pCurrentProcess, 0x2b, &callback);
        AIProcess_CheckForExpiredDetectionEvent(pCurrentProcess);
        AIProcess_CalculateLightValue(pCurrentProcess, this, false);
    }
}
}   // namespace ns_PlayerCharacter_UpdateFreeCamera

// @f4 0x140e9f220  game/ai/PlayerCharacter.cpp:8149
namespace ns_PlayerCharacter_AddPlayerAddItemEvent {

enum AQUIRE_TYPE : int;

class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();
    enum FormType { kNPC = 0x2d };
    unsigned char GetFormType() const { return formType; }

private:
    const TESFileArray* sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

class TESObject : public TESForm {};
class TESNPC : public TESForm {};
class TESFaction : public TESForm {};



class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    BGSLocation* GetCurrentLocation() const;
};

class Actor : public TESObjectREFR {
public:
    static Actor* FindActorOwner(TESFaction* faction);
};

struct SmartPtr {
    SmartPtr() : object(0) {}
    TESObjectREFR* get() const { return object; }

    TESObjectREFR* object;
};

bool ResolveHandle(const unsigned int* handle, SmartPtr& result);

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned int value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public Handle {};

template <class T>
Actor* ResolveOwner(const BSPointerHandle<T>& handle, SmartPtr& owner)
{
    const unsigned int value = handle.value;
    ResolveHandle(&value, owner);
    return static_cast<Actor*>(owner.get());
}

class OwnerReference {
public:
    OwnerReference() : actor(0) {}
    ~OwnerReference()
    {
        if (actor)
            actor->DecRefCount();
    }

    void Adopt(Actor* reference) { actor = reference; }
    Actor* get() const { return actor; }

private:
    Actor* actor;
};

class ProcessLists {
public:
    BSPointerHandle<Actor> GetActorRefInHigh(TESNPC* npc, bool includeDisabled);
    BSPointerHandle<Actor> GetActorRefInHigh(TESFaction* faction, bool includeDisabled, bool allowNonOwners);
};

extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;

class TESValueForm {
public:
    static int GetFormValue(const TESForm* form, const TBO_InstanceData* data);
};

class BGSAddToPlayerInventoryEvent {
public:
    BGSAddToPlayerInventoryEvent(TESObjectREFR* owner, BGSLocation* location, TESObjectREFR* source, TESForm* item,
                                 AQUIRE_TYPE acquisition, unsigned int value);

private:
    BSPointerHandle<TESObjectREFR> owner;
    BSPointerHandle<TESObjectREFR> source;
    BGSLocation* location;
    TESForm* item;
    AQUIRE_TYPE acquisition;
    unsigned int value;
};


class BGSStoryEventManager : public BSTSingletonImplicit<BGSStoryEventManager> {
    friend class PlayerCharacter;

protected:
    unsigned int AddEvent(unsigned int eventID, const void* event);
};

extern unsigned int BGSAddToPlayerInventoryEvent_uiIndex;

class PlayerCharacter : public Actor {
public:
    void AddPlayerAddItemEvent(TESObject* item, TESForm* owner, TESObjectREFR* source, AQUIRE_TYPE acquisition);
};

// src: PC_PDB_2019 0x140e9f220
void PlayerCharacter::AddPlayerAddItemEvent(TESObject* pObject, TESForm* apOwner, TESObjectREFR* apContainer, AQUIRE_TYPE aeType)
{
    OwnerReference ownerReference;
    SmartPtr powner;
    if (apOwner) {
        ProcessLists* processes = BSTSingletonSDMBase_pinstanceS_ProcessLists;
        if (apOwner->GetFormType() == TESForm::kNPC) {
            ownerReference.Adopt(ResolveOwner(processes->GetActorRefInHigh(static_cast<TESNPC*>(apOwner), false),
                                              powner));
        } else {
            TESFaction* faction = static_cast<TESFaction*>(apOwner);
            ownerReference.Adopt(ResolveOwner(processes->GetActorRefInHigh(faction, false, false), powner));
            if (!ownerReference.get()) {
                if (Actor* actor = Actor::FindActorOwner(faction)) {
                    actor->IncRefCount();
                    ownerReference.Adopt(actor);
                    powner.object = actor;
                }
            }
        }
    }

    const unsigned int value = TESValueForm::GetFormValue(pObject, 0);
    BGSAddToPlayerInventoryEvent addEvent(ownerReference.get(), GetCurrentLocation(), apContainer, pObject, aeType, value);
    BGSStoryEventManager::QInstance().AddEvent(BGSAddToPlayerInventoryEvent_uiIndex, &addEvent);
}
}   // namespace ns_PlayerCharacter_AddPlayerAddItemEvent

// @f4 0x140e9f440  game/ai/PlayerCharacter.cpp:5190
namespace ns_PlayerCharacter_ResetHavokPhysics {
class hknpBSWorld;
class bhkWorld {
public:
    hknpBSWorld* GetWorldNP() const { return worldNP; }

private:
    uint8_t worldState[0x60];
    hknpBSWorld* worldNP;
};

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;
extern "C" void hknpBSWorld_markForWrite(hknpBSWorld* world);
extern "C" void hknpBSWorld_unmarkForWrite(hknpBSWorld* world);
extern "C" void hknpBSWorld_unmarkForRead(hknpBSWorld* world);

class bhkWorldLock {
public:
    explicit bhkWorldLock(bhkWorld* world) : mode(kWrite)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            if (world) {
                lockedWorld = world->GetWorldNP();
                if (lockedWorld)
                    hknpBSWorld_markForWrite(lockedWorld);
                return;
            }
        } else {
            mode = kNone;
        }
        lockedWorld = nullptr;
    }

    explicit bhkWorldLock(hknpBSWorld* world) : lockedWorld(world), mode(kWrite)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            if (lockedWorld)
                hknpBSWorld_markForWrite(lockedWorld);
        } else {
            lockedWorld = nullptr;
            mode = kNone;
        }
    }

    ~bhkWorldLock()
    {
        if (lockedWorld) {
            if (mode == kRead)
                hknpBSWorld_unmarkForRead(lockedWorld);
            else
                hknpBSWorld_unmarkForWrite(lockedWorld);
        }
    }

private:
    enum Mode { kRead, kWrite, kNone };
    hknpBSWorld* lockedWorld;
    Mode mode;
};

class CFilter {
public:
    void SetCollisionGroup(uint32_t group) { filter = (filter & 0xffffu) | (group << 16); }

private:
    uint32_t filter;
};

class bhkNPCollisionObject {
public:
    CFilter GetCollisionFilterInfo() const;
    void SetCollisionFilterInfo(CFilter filter)
    {
        (*reinterpret_cast<const VTable* const*>(this))->setCollisionFilterInfo(this, filter);
    }

private:
    struct VTable {
        void* precedingSlots[0x180 / sizeof(void*)];
        void (*setCollisionFilterInfo)(bhkNPCollisionObject*, CFilter);
    };
};

class bhkCharacterController : public bhkNPCollisionObject {
public:
    void SetCollisionGroup(uint32_t group);
    bhkWorld* GetWorld() const { return (*reinterpret_cast<const VTable* const*>(this))->getWorld(this); }

private:
    struct VTable {
        void* precedingSlots[0x200 / sizeof(void*)];
        bhkWorld* (*getWorld)(const bhkCharacterController*);
    };
};

extern "C" hknpBSWorld* bhkNPCollisionObject_GetWorld(bhkNPCollisionObject* object);

class AIProcess {
public:
    bhkNPCollisionObject* GetPoseBound() const;
};

class Actor {
public:
    virtual void ResetHavokPhysics();
    bhkCharacterController* GetCharController() const;

protected:
    uint8_t actorState[0x300 - sizeof(void*)];
    AIProcess* currentProcess;
};

class PlayerCharacter : public Actor {
public:
    void ResetHavokPhysics() override;
};

// src: PC_PDB_2019 0x140e9f440
void PlayerCharacter::ResetHavokPhysics()
{
    const uint32_t playerCollisionGroup = 8;
    Actor::ResetHavokPhysics();
    bhkCharacterController* controller = GetCharController();
    if (controller) {
        const bhkWorldLock lock(controller->GetWorld());
        controller->SetCollisionGroup(playerCollisionGroup);
    }

    if (currentProcess) {
        bhkNPCollisionObject* poseBound = currentProcess->GetPoseBound();
        if (poseBound) {
            const bhkWorldLock lock(bhkNPCollisionObject_GetWorld(poseBound));
            CFilter poseFilter = poseBound->GetCollisionFilterInfo();
            poseFilter.SetCollisionGroup(playerCollisionGroup);
            poseBound->SetCollisionFilterInfo(poseFilter);
        }
    }
}
}   // namespace ns_PlayerCharacter_ResetHavokPhysics

// @f4 0x140ea4040  game/ai/PlayerCharacter.cpp:7165
namespace ns_PlayerCharacter_AddQuestStageItem {
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
protected:
    static void UpdateInitState(char*, unsigned int*);

public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void* Allocate(size_t size, unsigned int alignment, bool aligned);
};

enum MEM_CONTEXT { kQuestMemoryContext = 0x66 };
extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext {
public:
    AutoMemContext(MEM_CONTEXT context, bool, const char*, int) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }
    ~AutoMemContext() { etMemContextS = previousContext; }

private:
    MEM_CONTEXT previousContext;
};

class Script {
public:
    static bool GetProcessScripts();
};

struct QUEST_DATA {
    uint32_t delay;
    union {
        unsigned short flags;
        struct {
            unsigned char runtimeFlags;
            unsigned char persistenceFlags;
        } flagBytes;
    };
    unsigned char priority;
    unsigned char type;
};

class TESQuest {
public:
    bool EnsureQuestStarted(bool& startDelayed, bool immediate);
    bool IsRunning() const { return (data.flagBytes.runtimeFlags & 1) != 0; }
    bool CanRepeatStages() const { return (static_cast<unsigned char>(data.flags >> 3) & 1) != 0; }

private:
    char questFormData[0xf0];
    QUEST_DATA data;
};

class TESQuestStageItem {
public:
    enum { kStartQuest = 1 };

    char conditions[8];
    TESQuest* nextQuest;
    uint32_t logEntry;
    unsigned char flags;
    TESQuest* owningQuest;
};

class PlayerCharacter {
public:
    bool AddQuestStageItem(TESQuestStageItem* stageItem);

private:
    typedef BSSimpleList<TESQuestStageItem*> QuestStageList;
    char playerData[0x7c8];
    QuestStageList questStageItems;
};

// src: PC_PDB_2019 0x140ea4040
bool PlayerCharacter::AddQuestStageItem(TESQuestStageItem* stageItem)
{
    AutoMemContext context(kQuestMemoryContext, false, __FILE__, __LINE__);
    if (!stageItem)
        return false;

    QuestStageList* head = &questStageItems;
    for (const QuestStageList* node = head; node;) {
        const TESQuestStageItem* item = node->m_item;
        if (!item)
            break;
        node = node->m_pkNext;
        if (item == stageItem && !item->owningQuest->CanRepeatStages())
            return false;
    }

    if (head->m_item) {
        void* storage = MemoryManager::GetSingleton().Allocate(sizeof(QuestStageList), 0, false);
        QuestStageList* node;
        if (storage) {
            const auto previousItem = head->m_item;
            node = new (storage) QuestStageList;
            node->m_pkNext = 0;
            node->m_item = previousItem;
        } else {
            node = nullptr;
        }
        node->m_pkNext = head->m_pkNext;
        head->m_pkNext = node;
        head->m_item = stageItem;
    } else {
        head->m_item = stageItem;
    }

    if (Script::GetProcessScripts() && (stageItem->flags & TESQuestStageItem::kStartQuest)) {
        TESQuest* nextQuest = stageItem->nextQuest;
        if (nextQuest && !nextQuest->IsRunning()) {
            bool startDelayed = false;
            nextQuest->EnsureQuestStarted(startDelayed, false);
        }
    }
    return true;
}
}   // namespace ns_PlayerCharacter_AddQuestStageItem

// @f4 0x140ea4b10  game/ai/PlayerCharacter.cpp:7454
namespace ns_PlayerCharacter_CheckForQuestTargetUpdate {
// src: PC_PDB_2019 0x140ea4b10 (function name, parameter and locals)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (TObject, TUntyped, Manager, TData, TLookup, TStored, TStorage, THashPolicy, TAllocator, CHUNK, TTraits, TTable) are ours; bytes no
// member names are gaps named by their offset)

class HandleManager;
class TeleportPath;
class MapMarkerData;
class TESQuest;
class QuestTargetArray;
namespace BGSMod { namespace Template { class Item; } }

// src: PDB 1.10.155 (member, the default and copy constructors, the destructor, the assignment from a pointer, the
// dereference, getPtr, the comparison with a pointer and the conversion, Acquire and Release)
template <class TObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    ~NiPointer() { Release(m_pObject); }
    NiPointer& operator=(TObject* apObject)
    {
        if (m_pObject != apObject)
        {
            TObject* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }
    operator TObject*() const { return m_pObject; }
    TObject* operator->() const { return m_pObject; }
    TObject* getPtr() const { return m_pObject; }
    bool operator!=(TObject* pObject) const { return m_pObject != pObject; }
protected:
    TObject* Acquire(TObject* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }
    void Release(TObject* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }
    TObject* m_pObject;
};

// src: PDB 1.10.155 (the class template, its nested class Entry: the members, IsValid, QAge and IsInUse)
template <class TUntyped>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PDB 1.10.155 (base over the untyped handle, the copy constructor and its parameter)
template <class TObject, class TUntyped>
class BSPointerHandle : public TUntyped
{
public:
    BSPointerHandle(const BSPointerHandle& arOther) : TUntyped(arOther) {}
};

// src: PDB 1.10.155 (the interface: GetSmartPointer and its parameters); GetSmartPointer as the engine's header
// defines it, with the bodies of the game's own copies of this instance (0x14000ab60 and 0x14000ac90): the handle's
// entry gives the object, kept only while the entry is in use, of the handle's age, and still names that entry; the
// non-const overload also clears a stale handle
template <class TObject, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<TObject, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<TObject>& spSmartPointerOut)
    {
        if (aHandle.iBits != 0)
        {
            const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = static_cast<TObject*>(rentry.spPointer.getPtr());
            if (!rentry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
            {
                aHandle.iBits = 0;
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
    static bool GetSmartPointer(const BSPointerHandle<TObject, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<TObject>& spSmartPointerOut)
    {
        if (aHandle.iBits != 0)
        {
            const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = rentry.spPointer.getPtr();
            if (!rentry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
                spSmartPointerOut = 0;
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (base over NiPointer<TESObjectREFR>, the constructors and their parameters)
class TESObjectREFR;
template <class Manager>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        Manager::GetSmartPointer(ahHandle, *this);
    }
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        Manager::GetSmartPointer(ahHandle, *this);
    }
};

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}

namespace BSCRC32
{
    // src: PDB 1.10.155 (function templates CRC)
    template <class TCRCData>
    unsigned int CRC(const TCRCData& aData, unsigned int aInitialValue, BSIntToType<8>)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, *&aData, aInitialValue);
        return uiCRC;
    }
    template <class TCRCData>
    unsigned int CRC(const TCRCData& aData, unsigned int aInitialValue)
    {
        return CRC(aData, aInitialValue, BSIntToType<sizeof(TCRCData)>());
    }
}

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: members, QKey, QValue)
template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    const TLookupKey& QKey() const { return Key; }
    const TMappedValue& QValue() const { return Value; }
private:
    TLookupKey Key;
    TMappedValue Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: base, pNext, QKey, QValue)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }
    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const { return BSCRC32::CRC(aKey, 0); }
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: bases, the nested functor, members, HashToIndex, HashToEntry, GetAt, SetAt and their parameters)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;
    struct NoOpPreviousValueFunctor
    {
    };
    template <class TPreviousValueFunctor>
    bool SetAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, const ValueType& aValue, TPreviousValueFunctor& arPreviousValueHandler);
    unsigned int HashToIndex(unsigned int aHash) const { return aHash & (uiSize - 1); }
    const EntryType* HashToEntry(const EntryType* apTable, unsigned int aHash) const { return &apTable[HashToIndex(aHash)]; }
    const EntryType* GetAt(const EntryType* apTable, unsigned int aHashValue, const KeyType& aKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = HashToEntry(apTable, aHashValue);
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->QKey() == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }
protected:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: bases, table, GetAtImpl, SetAtImpl, ForEachImpl, Rehash and their parameters)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
protected:
    template <class TFunctor>
    void ForEachImpl(TFunctor& aFunctor) const;
    bool GetAtImpl(const KeyType& aKey, ValueType& aValue) const
    {
        const unsigned int uiHash = this->Hash(aKey);
        const typename TTraits::EntryType* pEntry = this->GetAt(pTable, uiHash, aKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            aValue = pEntry->QValue();
        return bFound;
    }
    bool SetAtImpl(const KeyType& aKey, const ValueType& aValue)
    {
        const unsigned int uiHash = this->Hash(aKey);
        typename BSTScatterTableKernel<TTraits>::NoOpPreviousValueFunctor functor;
        while (!this->SetAt(pTable, uiHash, aKey, aValue, functor))
            Rehash();
        return true;
    }
private:
    void Rehash();
    typename TTraits::EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable: base)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy, template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
};

// src: PDB 1.10.155 (struct template BSTDefaultScatterTable: base)
template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
{
};

// src: PDB 1.10.155 (struct template BSTHashMapTraits; typedef names are ours)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: bases, GetAt, SetAt, ForEach and their parameters)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    bool GetAt(const typename TTraits::KeyType& aKey, typename TTraits::ValueType& aValue) const { return this->GetAtImpl(aKey, aValue); }
    bool SetAt(const typename TTraits::KeyType& aKey, const typename TTraits::ValueType& aValue) { return this->SetAtImpl(aKey, aValue); }
    template <class TFunctor>
    void ForEach(TFunctor& aFunctor) const { this->ForEachImpl(aFunctor); }
};

// src: PDB 1.10.155 (class template BSTHashMap: base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

// src: PDB 1.10.155 (bases; the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    bool BuildPathToTarget(TESObjectREFR* apTargetRef, TeleportPath* apOutResultPath, bool abIgnoreLocks, bool abUseStraightLinePathing);
    MapMarkerData* GetMapMarkerData();
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
    unsigned char unknown030[0x110 - 0x30];
};

// src: PDB 1.10.155 (base; the size, 0x490)
class Actor : public TESObjectREFR
{
public:
    unsigned char unknown110[0x490 - 0x110];
};

// src: PDB 1.10.155 (bases and the members used, at their offsets, the bit fields; the size, 0xe10)
class PlayerCharacter : public Actor
{
public:
    unsigned char unknown490[0x630 - 0x490];
    BSSpinLock QuestTargetLock;
    unsigned char unknown638[0x7f0 - 0x638];
    BSTHashMap<TESQuest*, QuestTargetArray*, BSTDefaultScatterTable> QuestTargets;
    unsigned char unknown820[0xbc4 - 0x820];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hPlayerMapMarker;
    TeleportPath* pPlayerMarkerPath;
    unsigned char unknownbd0[0xd90 - 0xbd0];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hLastUsedPowerArmor;
    TeleportPath* pLastUsedPowerArmorMarkerPath;
    unsigned char unknownda0[0xdfc - 0xda0];
    bool bInsideMemoryHUDMode : 1;
    bool bXPSyncedWithHUDNotification : 1;
    bool bTravelUseDoor : 1;
    bool bTransporting : 1;
    bool bOverAutoAimTarget : 1;
    bool bShowQuestItemsInInventory : 1;
    bool bHostileDetection : 1;
    bool bEscaping : 1;
    bool bForceQuestTargetRepath : 1;
    bool bSpeaking : 1;
    bool bIsSleeping : 1;
    bool bActorinSneakRange : 1;
    bool bGreetingPlayer : 1;
    bool bBeenAttacked : 1;
    bool bAllowEGMCacheClear : 1;
    bool bAiControlledToPos : 1;
    bool bAiControlledFromPos : 1;
    bool bAiControlledPackage : 1;
    bool bReturnToLastKnownGoodPosition : 1;
    bool bBeingChased : 1;
    bool bIs3rdPersonModelShown : 1;
    bool bHideFirstPersonGeometry : 1;
    bool bInsufficientChargeMessageShownL : 1;
    bool bInsufficientChargeMessageShownR : 1;
    bool bTarget3DDistant : 1;
    bool bPlayerInCombat : 1;
    bool bAttemptedYieldInCurrentCombat : 1;
    bool bCurrentAlchemyIsPoison : 1;
    bool bPositioning : 1;
    bool bCrimeReporting : 1;
    bool bHealthTutorialShown : 1;
    bool bMagickaTutorialShown : 1;
    unsigned char unknowne00[0xe10 - 0xe00];
    void CheckForQuestTargetUpdate(TESObjectREFR* apMovingRef);
};

// src: PDB 1.10.155 (the player object global)
extern NiPointer<PlayerCharacter> pPlayer;

// src: PDB 1.10.155 (members, the default constructor; the size, 0x68)
struct ConditionCheckParams
{
    ConditionCheckParams();
    TESObjectREFR* pActionRef;
    TESObjectREFR* pTargetRef;
    const TESQuest* pScopeQuest;
    const BGSStoryEvent* pScopeEvent;
    Actor* pScopeActor;
    const BGSPackageDataList* pRunningPackageData;
    BGSMod::Template::Item* pObjectTemplateItem;
    const TESForm* pExtraForms[5];
    unsigned int uiExtraFormCount;
    bool bOutDispFailure;
};

// src: PDB 1.10.155 (class template BSTEventSource: Notify and its parameter; the size, 0x58)
template <class TEvent>
class BSTEventSource
{
public:
    void Notify(const TEvent& arEvent);
    unsigned char unknown000[0x58];
};

// src: PDB 1.10.155 (namespace CustomMarkerUpdate: its nested Event)
namespace CustomMarkerUpdate
{
    // src: PDB 1.10.155 (the nested Event and its default constructor)
    struct Event
    {
        Event() {}
    };
    namespace
    {
        // src: PC_PDB_2019 0x140ec2880
        BSTEventSource<Event>& QEventSource();
    }
}

// src: PDB 1.10.155 (namespace TravelMarkerStateChange: its nested Event, members, the constructor and its parameters)
namespace TravelMarkerStateChange
{
    // src: PDB 1.10.155 (the nested Event, its members and its constructor)
    struct Event
    {
        Event(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahMarkerRef, const MapMarkerData* apData, const unsigned int aSelectedMarkerIndex, const bool aDiscovered)
            : hMarkerRef(ahMarkerRef), pData(apData), SelectedMarkerIndex(aSelectedMarkerIndex), Discovered(aDiscovered)
        {
        }
        const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hMarkerRef;
        const MapMarkerData* pData;
        const unsigned int SelectedMarkerIndex;
        const bool Discovered;
    };
    namespace
    {
        // src: PC_PDB_2019 0x140ec3aa0
        BSTEventSource<Event>& QEventSource();
    }
    // src: PDB 1.10.155 (NotifyOfChange and its parameters)
    void NotifyOfChange(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahMarkerRef, const MapMarkerData* apData, const unsigned int aSelectedMarkerIndex, const bool Discovered)
    {
        QEventSource().Notify(Event(ahMarkerRef, apData, aSelectedMarkerIndex, Discovered));
    }
}

namespace
{
    // src: PDB 1.10.155 (members pMovingRef, eResult and ParamData, the constructor and its parameter, the call operator and its parameters; the size, 0x78)
    class CheckForQuestTargetsUpdateFunctor
    {
    public:
        CheckForQuestTargetsUpdateFunctor(TESObjectREFR* apCheckRef);
        BSContainer::ForEachResult operator()(TESQuest* apQuest, QuestTargetArray* apTargetList);
        TESObjectREFR* pMovingRef;
        BSContainer::ForEachResult eResult;
        ConditionCheckParams ParamData;
    };
}

// @f4-second-body 0x140ed8660
CheckForQuestTargetsUpdateFunctor::CheckForQuestTargetsUpdateFunctor(TESObjectREFR* apCheckRef) : pMovingRef(apCheckRef), ParamData()
{
    eResult = pMovingRef ? BSContainer::Continue : BSContainer::Stop;
}

// src: PC_PDB_2019 0x140ea4b10
void PlayerCharacter::CheckForQuestTargetUpdate(TESObjectREFR* apMovingRef)
{
    if (apMovingRef == pPlayer)
    {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spplayerMapMarker(hPlayerMapMarker);
        if (spplayerMapMarker)
        {
            BuildPathToTarget(spplayerMapMarker, pPlayerMarkerPath, false, false);
            CustomMarkerUpdate::QEventSource().Notify(CustomMarkerUpdate::Event());
        }
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sppowerArmorMapMarker(hLastUsedPowerArmor);
        if (sppowerArmorMapMarker)
        {
            BuildPathToTarget(sppowerArmorMapMarker, pLastUsedPowerArmorMarkerPath, false, false);
            CustomMarkerUpdate::QEventSource().Notify(CustomMarkerUpdate::Event());
        }
        bForceQuestTargetRepath = true;
    }
    else
    {
        BSAutoLock<BSSpinLock> lock(QuestTargetLock);
        CheckForQuestTargetsUpdateFunctor checkFunc(apMovingRef);
        QuestTargets.ForEach(checkFunc);
        if (apMovingRef)
        {
            MapMarkerData* pData = apMovingRef->GetMapMarkerData(); // the moving reference's map marker data, tested and then passed to the notification (the PDB lists no such local)
            if (pData)
                TravelMarkerStateChange::NotifyOfChange(apMovingRef->GetHandle(), pData, 0, false);
        }
    }
}
}   // namespace ns_PlayerCharacter_CheckForQuestTargetUpdate

// @f4 0x140ea53f0  game/ai/PlayerCharacter.cpp:7494
namespace ns_PlayerCharacter_RemoveQuestTargets {
// src: PC_PDB_2019 0x140ea53f0

extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destsz, const void* src, size_t count);

namespace BSCRC32 {
    void GenerateCRC(uint32_t& a_crc, uint64_t a_val, uint32_t a_seed);
}

struct Entry {
    uint64_t key;
    uint64_t val;
    Entry* next;
};

class Host {
public:
    void Remove(uint64_t a_key);

    uint8_t m_unk00[0x630];
    BSSpinLock m_lock;
    uint8_t m_unk638[0x7fc - 0x638];
    uint32_t m_capacity;
    uint32_t m_freeCount;
    uint32_t m_unk804;
    Entry* m_sentinel;
    uint64_t m_unk810;
    Entry* m_entries;
};

void Host::Remove(uint64_t apQuest) {
    BSAutoLock<BSSpinLock> guard(m_lock);
    uint32_t hash;
    BSCRC32::GenerateCRC(hash, apQuest, 0);
    if (!m_entries) {
        return;
    }
    Entry* entry = &m_entries[hash & (m_capacity - 1)];
    if (!entry->next) {
        return;
    }
    Entry* prev = nullptr;
    do {
        if (entry->key == apQuest) {
            Entry* next = entry->next;
            if (next == m_sentinel) {
                if (prev) {
                    prev->next = m_sentinel;
                }
                entry->next = nullptr;
            } else {
                entry->next = nullptr;
                memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
                next->next = nullptr;
            }
            ++m_freeCount;
            break;
        }
        prev = entry;
        entry = entry->next;
    } while (entry != m_sentinel);
}
}   // namespace ns_PlayerCharacter_RemoveQuestTargets

// @f4 0x140ea54f0  game/ai/PlayerCharacter.cpp:7657
namespace ns_PlayerCharacter_GetTotalDistanceToTarget {
namespace BSPathing { enum DOOR_LOCK_DISPOSITION { DLD_NONE = 0 }; }
class BSPathingLocation;
void BSPathingLocation_dtor(BSPathingLocation*);
class BSPathingLocation {
public:
    char data[0x30];
    BSPathingLocation() {}
    ~BSPathingLocation() { BSPathingLocation_dtor(this); }
};
class Pathing {
public:
    BSPathingLocation* MakePathingLocation(BSPathingLocation* out, const TESObjectREFR* apRef);
    BSPathingLocation* MakePathingLocation(BSPathingLocation* out, const Actor* apActor);
    float ComputeTeleportDoorPathLength(const BSPathingLocation* a, const BSPathingLocation* b, float f, BSPathingLockData* pLock, BSPathing::DOOR_LOCK_DISPOSITION e);
};
extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;
extern float real_7f7fffff;
class PlayerCharacter : public Actor {
public:
    float GetTotalDistanceToTarget(TESObjectREFR* apTargetRef);
};
// src: PC_PDB_2019 0x140ea54f0
float PlayerCharacter::GetTotalDistanceToTarget(TESObjectREFR* apTargetRef)
{
    if (apTargetRef) {
        Pathing* pPathing = BSTSingletonSDMBase_pinstanceS_Pathing;
        BSPathingLocation t, a;
        BSPathingLocation* pt = pPathing->MakePathingLocation(&t, apTargetRef);
        float r = pPathing->ComputeTeleportDoorPathLength(pPathing->MakePathingLocation(&a, this), pt, 0.0f, 0, BSPathing::DLD_NONE);
        return r;
    }
    return real_7f7fffff;
}
}   // namespace ns_PlayerCharacter_GetTotalDistanceToTarget

// @f4 0x140ea72f0  game/ai/PlayerCharacter.cpp:7602
namespace ns_PlayerCharacter_SetLastUsedPowerArmor {
// Reference handles and smart pointers, with BSPointerHandleManagerInterface::GetSmartPointer's body visible as in the
// game's headers (its callers are compiled knowing it does not keep the pointer it fills).

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& ahHandle) : kHandle(ahHandle.kHandle) {}

    BSPointerHandle& operator=(const BSPointerHandle& ahHandle)
    {
        kHandle = ahHandle.kHandle;
        return *this;
    }

    bool operator==(const BSPointerHandle& ahHandle) const { return kHandle.uiHandle == ahHandle.kHandle.uiHandle; }

    Handle kHandle;
};


template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* get() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager
{
public:
    // One entry per handle index: the age (bits 21-25) and in-use flag (bit 26) of the handle using it, and the object.
    struct Entry
    {
        unsigned int uiBits;
        BSHandleRefObject* pObject;
    };
};

extern HandleManager::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[]; // the handle table

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(static_cast<BSHandleRefObject*>(arspPointer.get())->m_uiRefCount) >> 11) != uiIndex)
            arspPointer = 0;
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

// The same, and a handle that no longer names its object is cleared.
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(static_cast<BSHandleRefObject*>(arspPointer.get())->m_uiRefCount) >> 11) != uiIndex)
        {
            ahHandle.kHandle.uiHandle = 0;
            arspPointer = 0;
        }
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}




extern BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull; // the null reference handle

namespace CustomMarkerUpdate
{
    struct Event
    {
    };
}

template <class Event>
class BSTEventSource
{
public:
    void Notify(const Event& arEvent);
};

BSTEventSource<CustomMarkerUpdate::Event>* CustomMarkerUpdate_QEventSource(); // CustomMarkerUpdate's QEventSource (in an anonymous namespace)

class PlayerCharacter : public Actor
{
public:
    void SetLastUsedPowerArmor(const BSPointerHandle<TESObjectREFR>& arLastPowerArmorRef);

    // The last used power armor (offset 0xd90) and the path to it (offset 0xd98) are not in the shared headers yet.
    BSPointerHandle<TESObjectREFR>& QLastUsedPowerArmor() { return *reinterpret_cast<BSPointerHandle<TESObjectREFR>*>(reinterpret_cast<char*>(this) + 0xd90); }
    TeleportPath* QPowerArmorPath() const { return *reinterpret_cast<TeleportPath* const*>(reinterpret_cast<const char*>(this) + 0xd98); }
};

// src: PC_PDB_2019 0x140ea72f0
void PlayerCharacter::SetLastUsedPowerArmor(const BSPointerHandle<TESObjectREFR>& arLastPowerArmorRef)
{
    NiPointer<TESObjectREFR> splastPARef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arLastPowerArmorRef, splastPARef);
    if (splastPARef)
    {
        QLastUsedPowerArmor() = arLastPowerArmorRef;
        BuildPathToTarget(splastPARef, QPowerArmorPath(), false, false);
        CustomMarkerUpdate::Event kEvent;
        CustomMarkerUpdate_QEventSource()->Notify(kEvent);
    }
    else
    {
        QLastUsedPowerArmor() = BSUntypedPointerHandle_21_5_hNull;
        QPowerArmorPath()->Clear();
        CustomMarkerUpdate::Event kEvent;
        CustomMarkerUpdate_QEventSource()->Notify(kEvent);
    }
}
}   // namespace ns_PlayerCharacter_SetLastUsedPowerArmor

// @f4 0x140eab920  game/ai/PlayerCharacter.cpp:9026
namespace ns_PlayerCharacter_InitLoadGame {
class ActorValueInfo;
class Actor;

class TESForm {
public:
    virtual ~TESForm();
    static TESForm* GetFormByNumericID(unsigned int formID);

private:
    unsigned char formData[0x20 - sizeof(void*)];
};



extern BGSSaveLoadGame* pSaveLoadGame;
extern SettingT<GameSettingCollection> fMagicTelekinesisBaseDistance;
extern SettingT<GameSettingCollection> fMagicUnitsPerFoot;

class BGSEntryPoint {
public:
    enum ENTRY_POINT { kModTelekinesisDistance = 23 };
    static bool HandleEntryPoint(ENTRY_POINT entryPoint, Actor* actor, ...);
};


class ActorValue : public BSTSingletonImplicit<ActorValue> {
public:
    unsigned char beforeTelekinesis[0x258];
    ActorValueInfo* telekinesis;
};



class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& actorValue) const;
};

class TESObjectREFRStorage : public TESForm, public BSHandleRefObject {
    unsigned char beforeActorValueOwner[0x58 - sizeof(TESForm) - sizeof(BSHandleRefObject)];
};

class TESObjectREFR : public TESObjectREFRStorage, public ActorValueOwner {
    unsigned char remainingReferenceData[0x110 - 0x60];
};


enum FLY_STATE { kHovering = 2 };

class Actor : public TESObjectREFR {
public:
    virtual void InitLoadGame(BGSLoadFormBuffer* loadBuffer);
    bool GetMount(NiPointer<Actor>& mount) const;
    FLY_STATE GetFlyState() const { return static_cast<FLY_STATE>((stateFlags >> 14) & 7); }

private:
    unsigned char beforeStateFlags[0x130 - sizeof(TESObjectREFR)];
    unsigned int stateFlags;
};

union LoadedDialoguePackage {
    unsigned int formID;
    DialoguePackage* package;
};

class PlayerCharacter : public Actor {
public:
    void InitLoadGame(BGSLoadFormBuffer* loadBuffer) override;

private:
    unsigned char beforeDialoguePackages[0x9f8 - sizeof(Actor)];
    LoadedDialoguePackage dialoguePackage;
    LoadedDialoguePackage queuedDialoguePackage;
    unsigned char beforeTelekinesisDistance[0xcd4 - 0xa08];
    float telekinesisDistance;
    unsigned char beforePlayerFlags[0xe00 - 0xcd8];
    bool : 4;
    bool wasOnHoveringMount : 1;
};

// src: PC_PDB_2019 0x140eab920
void PlayerCharacter::InitLoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    Actor::InitLoadGame(apLoadGameBuffer);
    dialoguePackage.package = dynamic_cast<DialoguePackage*>(TESForm::GetFormByNumericID(
        pSaveLoadGame->GetChangedFormID(dialoguePackage.formID)));
    queuedDialoguePackage.package = dynamic_cast<DialoguePackage*>(TESForm::GetFormByNumericID(
        pSaveLoadGame->GetChangedFormID(queuedDialoguePackage.formID)));

    const ActorValueInfo& telekinesis = *ActorValue::QInstance().telekinesis;
    const ActorValueOwner& values = *this;
    if (values.GetActorValue(telekinesis) > 0.0f) {
        telekinesisDistance = fMagicTelekinesisBaseDistance.uValue.f;
        BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::kModTelekinesisDistance, this, &telekinesisDistance);
        telekinesisDistance *= fMagicUnitsPerFoot.uValue.f;
    } else {
        telekinesisDistance = 0.0f;
    }

    NiPointer<Actor> spmount;
    wasOnHoveringMount = GetMount(spmount) && spmount->GetFlyState() == kHovering;
}
}   // namespace ns_PlayerCharacter_InitLoadGame

// @f4 0x140eabaa0  game/ai/PlayerCharacter.cpp:9046
namespace ns_PlayerCharacter_FinishLoadGame {
class AIProcess;
class Actor;
class BGSInstancedQuestObjective;
class BGSLoadFormBuffer;
class BGSLocation;
class BSSceneGraph;
class ExtraDataList;
class ExtraDismemberedLimbs;
class NiAVObject;
class NiCamera;
class NiPoint3;
class PlayerCamera;
class PlayerCharacter;
class TESObjectREFR;
class UIMessageQueue;
extern void Actor_FinishLoadGame(Actor *self,
                          class BGSLoadFormBuffer *apLoadGameBuffer);
extern void TESObjectREFR_SetScale(TESObjectREFR *self, float afNewscale);
extern void PlayerCharacter_UpdateCamera(PlayerCharacter *self);
extern bool PlayerCamera_QCameraEquals(PlayerCamera const *self, unsigned int auiState);
extern void PlayerCamera_UpdateFreeCamera(PlayerCamera *self);
extern bool PlayerCharacter_CreateMouseSpring(PlayerCharacter *self, class TESObjectREFR *apObject,
                          int aeGrabType, float afHoldDistance,
                          class NiAVObject *apFuzzyAVObject,
                          class NiPoint3 const &arPickContactPoint);
extern void PlayerCharacter_SetLastKnownGoodPosition(PlayerCharacter *self);
extern void PlayerCharacter_RefreshMapMarkerArray(PlayerCharacter *self);
extern void BGSInstancedQuestObjective_RefreshState(BGSInstancedQuestObjective *self);
extern void PlayerCharacter_UpdatePlayerCombat(PlayerCharacter *self, float afDelta);
extern void AIProcess_Set3DUpdateFlag(AIProcess *self, int aeFlag);
extern float Actor_GetHealthPercentage(Actor const *self);
extern void TESAudio_UpdatePlayerHeartbeatSound(float afHealthPct);
extern bool Actor_GetMount(Actor const *self, void *arspMount);
extern bool Actor_Dismount(Actor *self, int aeExitType);
extern class BGSLocation *TESObjectREFR_GetCurrentLocation(TESObjectREFR const *self);
extern void Actor_MoveMountToMarker(class Actor &arMount, class TESObjectREFR &arMarker);
extern float PlayerCamera_GetDefaultFOV(PlayerCamera const *self);
extern void BSShaderUtil_SetCameraFOV_BSSceneGraph(class BSSceneGraph *apSceneGraph, float afFOV,
                          bool abForce, class NiCamera *apCamera,
                          bool abSetLODMult);
extern class BSFixedString const &InterfaceStrings_QScopeMenu();
extern void UIMessageQueue_AddMessage(UIMessageQueue *self,
                          class BSFixedString const &arMenu, int aeType);
extern void RadioManager_EnablePlayerRadio(bool abEnable, bool abPlayOnOffSound);
extern void PlayerCharacter_ShowPipboyLight(PlayerCharacter *self, bool abShow,
                          bool abSkipEffects);
extern bool PowerArmor_QActorInPowerArmor(class Actor const &arActor);
extern void PlayerCharacter_EnablePowerArmorInteriorSounds(PlayerCharacter *self);
extern void PerkUtilities_PreloadGrenadeTrajectory();
extern void PlayerCharacter_SynchronizePlayerLevelAndExperience(PlayerCharacter *self);
extern void AIProcess_SetCommandType(AIProcess *self, int aeType);
extern class ExtraDismemberedLimbs *ExtraDataList_GetDismembermentExtra(ExtraDataList *self);
extern void ExtraDataList_RemoveDismembermentExtra(ExtraDataList *self);

class BGSLoadFormBuffer {
public:
  char pad[0x40];
  unsigned changeFlags;
  bool TestFlag(unsigned bit) const { return ((changeFlags >> bit) & 1) != 0; }
};
class TESQuest {
public:
  char pad[0x50];
  unsigned currentInstanceID;
};
struct BGSQuestObjective {
  void *text;
  TESQuest *pOwner;
};
class BGSInstancedQuestObjective {
public:
  BGSQuestObjective *Objective;
  unsigned InstanceID, eState;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  typedef BSTArrayIterator<T> Iterator;
  Iterator begin() const {
    T *first;
    if (!size)
      first = 0;
    else
      first = static_cast<T *>(data);
    return Iterator(first);
  }
  Iterator end() const {
    T *last;
    if (!size)
      last = nullptr;
    else
      last = static_cast<T *>(data) + size;
    return Iterator(last);
  }
};
typedef BSTArray<BGSInstancedQuestObjective> ObjectiveArray;
struct ActorMethods {
  void *pad[0x600 / 8];
  bool (*IsDead)(Actor *, bool);
  void *pad608[(0x8d8 - 0x608) / 8];
  void (*CheckTempModifiers)(Actor *);
};
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  volatile long refCount;
  void DecRefCount() {
    if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
      DeleteThis();
  }
};
class TESForm {
public:
  virtual ~TESForm();
  char pad08[0x20 - 8];
  ActorMethods *Methods() { return *reinterpret_cast<ActorMethods **>(this); }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char pad30[0x100 - 0x30];
  ExtraDataList *extraList;
  unsigned short usRefScale;
  char pad10a[0x110 - 0x10a];
};
class Actor : public TESObjectREFR {
public:
  char pad110[0x134 - 0x110];
  unsigned stateFlags;
  char pad138[0x300 - 0x138];
  AIProcess *pCurrentProcess;
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  NiPointer(const NiPointer &src) : ptr(src.ptr) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->DecRefCount();
    }
  }
  ~NiPointer() {
    if (ptr)
      ptr->DecRefCount();
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    RefrHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
                  NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        handle.value = 0;
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
class BGSLocation {
public:
  char pad[0x50];
  BGSLocation *parentLocation;
  char pad58[0x7c - 0x58];
  RefrHandle horseMarker;
};
extern unsigned BSUntypedPointerHandle_21_5_hNull;
extern const float real_3c23d70a, real_bf800000;
extern float fPlayerHealthHeartbeatSlow_uValue_str, fLowHealthIModTimer, fPlayerCharacterDrawSheatheTimeoutG_uValue_str;
extern bool bLowHealthIModEnabled_uValue_str, bshouldPlayLowHealthIMod, RadioEnableQueued, bStartPipboyLight;
extern NiPoint3 NiPoint3_ZERO;
extern BSSceneGraph *Main_spWorldRoot;
extern UIMessageQueue *BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern PlayerCamera *BSTSingletonSDMBase_pinstanceS_PlayerCamera;
struct SaveLoadState {
  char pad[0x360];
  unsigned flags;
  bool TestFlag(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
};
extern SaveLoadState *pSaveLoadGame;
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned id) : previous(etMemContextS) { etMemContextS = id; }
  ~MemoryContext() { etMemContextS = previous; }
};
class PlayerCharacter : public Actor {
public:
  char pad308[0x7d8 - 0x308];
  ObjectiveArray listObjectives;
  char pad7f0[0xb1c - 0x7f0];
  ActorHandle hActorDoingPlayerCommand;
  char padb20[0xb5c - 0xb20];
  RefrHandle hGrabbedObject;
  float fGrabObjectWeight, fGrabDistance;
  char padb68[0xc48 - 0xb68];
  float dropAngleMod, lastDropAngleMod;
  char padc50[0xcc0 - 0xc50];
  float drawSheatheSafetyTimer;
  char padcc4[0xce8 - 0xcc4];
  int grabType;
  char padcec[0xdfd - 0xcec];
  unsigned char forceQuestTargetRepath : 1;
  unsigned char : 1;
  unsigned char isSleeping : 1;
  unsigned char : 5;
  unsigned char : 4;
  unsigned char is3rdPersonModelShown : 1;
  void UpdateFreeCamera(float afDelta, bool abFreezeTime);
  Actor *GetActorDoingPlayerCommand() {
    NiPointer<Actor> actor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
        hActorDoingPlayerCommand, actor);
    return actor.ptr;
  }
  virtual void FinishLoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
};

struct TESCameraState {
  char pad[0x20];
  unsigned uiID;
};
class PlayerCamera {
public:
  char pad[0x28];
  TESCameraState *currentState;
};
class TESPackage;
class AIProcess {
public:
  char pad[0x20];
  TESPackage* high;
};
extern PlayerCharacter *pPlayer_2;
extern void AIProcess_RandomlyPlaySpecialIdles(AIProcess *, Actor *);
extern void AIProcess_ClearCurrentPackage(AIProcess *, Actor &);
extern void *AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(AIProcess *);
extern void AIProcess_ClearRunOncePackage(AIProcess *, Actor &);
extern void PlayerCharacter_PlayerSleep(PlayerCharacter *);
extern void TESObjectREFR_SetNoCollision(TESObjectREFR *, bool);
extern void Actor_Update(Actor *, float);
extern void AIProcess_CheckForExpiredDetectionEvent(AIProcess *);
extern void AIProcess_CalculateLightValue(AIProcess *, Actor *, bool);
struct EquippedItemUpdate {
  float &delta;
  PlayerCharacter *player;
};
struct EquippedItemCallback {
  const EquippedItemUpdate &visit;
};
struct EquippedItemFilter {
  const EquippedItemCallback &callback;
};
extern void AIProcess_ForEachEquippedItem_lambda_bb364c99(AIProcess *, unsigned char,
                          const EquippedItemFilter &);
inline void PlayerCharacter::UpdateFreeCamera(float afDelta,
                                              bool abFreezeTime) {
  MemoryContext context(0x66);
  lastDropAngleMod = dropAngleMod = 0.0f;
  PlayerCamera_UpdateFreeCamera(BSTSingletonSDMBase_pinstanceS_PlayerCamera);
  if (!abFreezeTime) {
    if (BSTSingletonSDMBase_pinstanceS_PlayerCamera->currentState && BSTSingletonSDMBase_pinstanceS_PlayerCamera->currentState->uiID >= 8)
      AIProcess_RandomlyPlaySpecialIdles(pCurrentProcess, this);
    if (pPlayer_2->pCurrentProcess->high)
      AIProcess_ClearCurrentPackage(pPlayer_2->pCurrentProcess, *pPlayer_2);
    if (AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(pPlayer_2->pCurrentProcess))
      AIProcess_ClearRunOncePackage(pPlayer_2->pCurrentProcess, *pPlayer_2);
    if (isSleeping)
      PlayerCharacter_PlayerSleep(this);
    TESObjectREFR_SetNoCollision(this, false);
    Actor_Update(this, afDelta);
    EquippedItemUpdate visitor = {afDelta, this};
    EquippedItemCallback callback = {visitor};
    EquippedItemFilter filter = {callback};
    AIProcess_ForEachEquippedItem_lambda_bb364c99(pCurrentProcess, 0x2b, filter);
    AIProcess_CheckForExpiredDetectionEvent(pCurrentProcess);
    AIProcess_CalculateLightValue(pCurrentProcess, this, false);
  }
}
// src: PC_PDB_2019 0x140eabaa0
void PlayerCharacter::FinishLoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
  Actor_FinishLoadGame(this, apLoadGameBuffer);
  if (apLoadGameBuffer->TestFlag(4))
    TESObjectREFR_SetScale(this, usRefScale * real_3c23d70a);
  PlayerCharacter_UpdateCamera(this);
  if (PlayerCamera_QCameraEquals(BSTSingletonSDMBase_pinstanceS_PlayerCamera, 3)) {
    UpdateFreeCamera(0.0f, true);
  }
  NiPointer<TESObjectREFR> spgrab;
  BSPointerHandleManagerInterface<
      TESObjectREFR, HandleManager>::GetSmartPointer(hGrabbedObject, spgrab);
  if (spgrab.ptr && grabType != 2)
    PlayerCharacter_CreateMouseSpring(this, spgrab.ptr, grabType, fGrabDistance, 0, NiPoint3_ZERO);
  PlayerCharacter_SetLastKnownGoodPosition(this);
  PlayerCharacter_RefreshMapMarkerArray(this);
  for (auto &objective : listObjectives) {
    if (objective.Objective->pOwner->currentInstanceID ==
        objective.InstanceID) {
      BGSInstancedQuestObjective_RefreshState(&objective);
      objective.InstanceID = objective.Objective->pOwner->currentInstanceID;
    }
  }
  forceQuestTargetRepath = true;
  PlayerCharacter_UpdatePlayerCombat(this, 0.0f);
  Methods()->CheckTempModifiers(this);
  AIProcess_Set3DUpdateFlag(pCurrentProcess, RESET_MODEL);
  float health = Actor_GetHealthPercentage(this);
  TESAudio_UpdatePlayerHeartbeatSound(health);
  bool lowHealth = bLowHealthIModEnabled_uValue_str && !(health > fPlayerHealthHeartbeatSlow_uValue_str);
  if (lowHealth != bshouldPlayLowHealthIMod) {
    bshouldPlayLowHealthIMod = lowHealth;
    if (lowHealth)
      fLowHealthIModTimer = real_bf800000;
  }
  unsigned state = (stateFlags >> 1) & 7;
  if (state == 2 || state == 5)
    drawSheatheSafetyTimer = fPlayerCharacterDrawSheatheTimeoutG_uValue_str;
  if (pSaveLoadGame->TestFlag(6)) {
    NiPointer<Actor> spmount;
    if (Actor_GetMount(this, &spmount)) {
      Actor_Dismount(this, INTERACTION_EXIT_QUICK);
      NiPointer<TESObjectREFR> spmountmarker;
      auto loc = TESObjectREFR_GetCurrentLocation(this);
      while (loc && loc->horseMarker.value == BSUntypedPointerHandle_21_5_hNull)
        loc = loc->parentLocation;
      if (loc) {
        const RefrHandle handle = loc->horseMarker;
        BSPointerHandleManagerInterface<
            TESObjectREFR, HandleManager>::GetSmartPointer(handle,
                                                           spmountmarker);
      }
      if (spmountmarker.ptr)
        Actor_MoveMountToMarker(*spmount.ptr, *spmountmarker.ptr);
    }
  }
  BSSceneGraph *graph = Main_spWorldRoot;
  BSShaderUtil_SetCameraFOV_BSSceneGraph(graph, PlayerCamera_GetDefaultFOV(BSTSingletonSDMBase_pinstanceS_PlayerCamera), true, 0, false);
  UIMessageQueue *queue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
  UIMessageQueue_AddMessage(queue, InterfaceStrings_QScopeMenu(), UIMT_FORCE_HIDE);
  if (RadioEnableQueued) {
    RadioManager_EnablePlayerRadio(true, false);
    RadioEnableQueued = false;
  }
  if (bStartPipboyLight) {
    PlayerCharacter_ShowPipboyLight(this, true, false);
    bStartPipboyLight = false;
  }
  if (PowerArmor_QActorInPowerArmor(*this) && !is3rdPersonModelShown)
    PlayerCharacter_EnablePowerArmorInteriorSounds(this);
  PerkUtilities_PreloadGrenadeTrajectory();
  PlayerCharacter_SynchronizePlayerLevelAndExperience(this);
  if (!GetActorDoingPlayerCommand())
    AIProcess_SetCommandType(pCurrentProcess, COMMAND_NONE);
  if (ExtraDataList_GetDismembermentExtra(extraList) && !Methods()->IsDead(this, false))
    ExtraDataList_RemoveDismembermentExtra(extraList);
}
}   // namespace ns_PlayerCharacter_FinishLoadGame

// @f4 0x140eacd10  game/ai/PlayerCharacter.cpp:17261
namespace ns_PlayerCharacter_SaveSharedPlayerData {
// src: PC_PDB_2019 0x140eacd10 (PlayerCharacter::SaveSharedPlayerData, Game/AI/PlayerCharacter.cpp)
// Streams the player's NPC data and writes it to SharedPlayer.dat.

class TESNPC;

// src: PC_PDB_2019 (TESFileCollection)
class TESFileCollection
{
public:
    ~TESFileCollection();

    char unk00[0x30];
};

namespace BSStreamer
{
    // src: PC_PDB_2019 (BSStreamer::ScrapAllocator)
    class ScrapAllocator
    {
    public:
        ~ScrapAllocator() { Free(); }

        char* pBuffer;      // 00
        uint64_t uiSize;    // 08
        char* pCurrent;     // 10
        uint64_t uiFlags;   // 18

    protected:
        void Free();
    };

    // src: PC_PDB_2019 (BSStreamer::BGSFormStreamer)
    class BGSFormStreamer : public ScrapAllocator
    {
    public:
        BGSFormStreamer(unsigned int auiSize, bool abFlag);

        void WriteHeader();

        TESFileCollection Files;   // 20
        char unk50[0x10];
    };
}

// src: PC_PDB_2019 (NiFile::OpenMode)
class NiFile
{
public:
    enum OpenMode
    {
        READ_ONLY = 0,
        WRITE_ONLY = 1,
        APPEND_ONLY = 2
    };
};

// src: RTTI (BSFile); slot names from the vtable and the shared symbol map
class BSFile
{
public:
    BSFile(const char* apName, NiFile::OpenMode aeMode, unsigned __int64 auiBufferSize, bool abTextMode);
    virtual ~BSFile();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual unsigned __int64 DoWrite(const void* apBuffer, unsigned int auiBytes);
    virtual void Seek(__int64 aiOffset, int aiWhence);
    virtual unsigned __int64 GetFileSize() const;
    virtual bool Open(bool abBackground, bool abQuiet);

    unsigned __int64 Write(const void* apBuffer, unsigned int auiBytes)
    {
        unsigned __int64 uiWritten = DoWrite(apBuffer, auiBytes);
        uiAbsoluteCurrentPos += uiWritten;
        return uiWritten;
    }

    unsigned __int64 uiAbsoluteCurrentPos;   // 08
    char unk10[0x1b0 - 0x10];
};

// src: RTTI (Actor)
class Actor
{
public:
    TESNPC* GetNPC() const;
};

// src: PC_PDB_2019 (TESNPC)
class TESNPC
{
public:
    void SaveSharedPlayerData(BSStreamer::BGSFormStreamer& arStreamer) const;
};

// src: RTTI (PlayerCharacter)
class PlayerCharacter : public Actor
{
public:
    void SaveSharedPlayerData() const;
};

void PlayerCharacter::SaveSharedPlayerData() const
{
    BSStreamer::BGSFormStreamer buffer(0x1000, false);
    buffer.WriteHeader();
    GetNPC()->SaveSharedPlayerData(buffer);

    BSFile outfile("SharedPlayer.dat", NiFile::WRITE_ONLY, 0x2800, false);
    if (outfile.Open(false, false))
        outfile.Write(buffer.pBuffer, (unsigned int)(buffer.pCurrent - buffer.pBuffer));
}
}   // namespace ns_PlayerCharacter_SaveSharedPlayerData

// @f4 0x140eacde0  game/ai/PlayerCharacter.cpp:17279
namespace ns_PlayerCharacter_LoadSharedPlayerDataOnActor {
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual operator bool() const = 0;
    virtual void Seek(int64_t) = 0;
    virtual uint64_t GetPosition() const;
    struct BufferInfo;
    virtual void GetBufferInfo(BufferInfo&);

    size_t Read(void* buffer, size_t size)
    {
        const size_t count = DoRead(buffer, size);
        position += count;
        return count;
    }

protected:
    virtual size_t DoRead(void*, size_t) = 0;
    virtual size_t DoWrite(const void*, size_t) = 0;

private:
    size_t position;
};

class NiFile : public NiBinaryStream {
public:
    enum OpenMode { kOpenOnRequest };
    virtual bool Open(bool, bool);
    virtual size_t GetFileSize() const;

private:
    unsigned char fileState[0x160];
};

class BSFile : public NiFile {
public:
    BSFile(const char*, OpenMode, size_t, bool);
    ~BSFile() override;
    operator bool() const override;
    void Seek(int64_t) override;
    bool Open(bool, bool) override;
    size_t GetFileSize() const override;

protected:
    size_t DoRead(void*, size_t) override;
    size_t DoWrite(const void*, size_t) override;

private:
    unsigned char archiveState[0x40];
};

class TESFile;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

class TESFileCollection {
public:
    ~TESFileCollection();

private:
    BSTArray<TESFile*> files;
    BSTArray<TESFile*> smallFiles;
};

namespace BSStreamer {
class ScrapAllocator {
public:
    ~ScrapAllocator() { Free(); }
    unsigned char* GetBuffer() const { return buffer; }

protected:
    void Free();

private:
    unsigned char* buffer;
    unsigned int size;
    unsigned int allocatorPadding;
};

template <class Allocator> class BaseT : public Allocator {
private:
    unsigned char* cursor;
    unsigned short version;
};

class BGSFormStreamer : public BaseT<ScrapAllocator> {
public:
    BGSFormStreamer(unsigned int, bool);
    void ReadHeader();

private:
    TESFileCollection files;
    bool missingFiles;
};
}

enum RESET_3D_FLAGS { kResetSharedPlayerAppearance = 0x3b };

class AIProcess {
public:
    void Set3DUpdateFlag(RESET_3D_FLAGS);
};

class TESNPC {
public:
    void LoadSharedPlayerData(const BSStreamer::BGSFormStreamer&);
};

class Actor {
public:
    TESNPC* GetNPC() const;

    unsigned char actorData[0x300];
    AIProcess* pCurrentProcess;
};

class PlayerCharacter : public Actor {
public:
    static void LoadSharedPlayerDataOnActor(Actor&);
};

static_assert(sizeof(BSFile) == 0x1b0, "File layout");
static_assert(sizeof(BSStreamer::BGSFormStreamer) == 0x58, "Form streamer layout");

// src: PC_PDB_2019 0x140eacde0
void PlayerCharacter::LoadSharedPlayerDataOnActor(Actor& arActor)
{
    BSFile infile("SharedPlayer.dat", NiFile::kOpenOnRequest, 0x2800, false);
    if (infile.Open(false, false)) {
        const size_t size = infile.GetFileSize();
        BSStreamer::BGSFormStreamer buffer(static_cast<unsigned int>(size), false);
        if (infile.Read(buffer.GetBuffer(), size) == size) {
            buffer.ReadHeader();
            arActor.GetNPC()->LoadSharedPlayerData(buffer);
            if (arActor.pCurrentProcess)
                arActor.pCurrentProcess->Set3DUpdateFlag(kResetSharedPlayerAppearance);
        }
    }
}
}   // namespace ns_PlayerCharacter_LoadSharedPlayerDataOnActor

// @f4 0x140ead060  game/ai/PlayerCharacter.cpp:4505
namespace ns_PlayerCharacter_DoLoopingActivate {
// Reference handles and smart pointers, with BSPointerHandleManagerInterface::GetSmartPointer's body visible as in the
// game's headers (its callers are compiled knowing it does not keep the pointer it fills).

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& ahHandle) : kHandle(ahHandle.kHandle) {}

    BSPointerHandle& operator=(const BSPointerHandle& ahHandle)
    {
        kHandle = ahHandle.kHandle;
        return *this;
    }

    bool operator==(const BSPointerHandle& ahHandle) const { return kHandle.uiHandle == ahHandle.kHandle.uiHandle; }

    Handle kHandle;
};


template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* get() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager
{
public:
    // One entry per handle index: the age (bits 21-25) and in-use flag (bit 26) of the handle using it, and the object.
    struct Entry
    {
        unsigned int uiBits;
        BSHandleRefObject* pObject;
    };
};

extern HandleManager::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[]; // the handle table

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(static_cast<BSHandleRefObject*>(arspPointer.get())->m_uiRefCount) >> 11) != uiIndex)
            arspPointer = 0;
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

// The same, and a handle that no longer names its object is cleared.
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(static_cast<BSHandleRefObject*>(arspPointer.get())->m_uiRefCount) >> 11) != uiIndex)
        {
            ahHandle.kHandle.uiHandle = 0;
            arspPointer = 0;
        }
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

class TESBoundObject;


class Actor : public TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR> GetInteractionHandle() const;
};

class ViewCasterBase
{
public:
    BSPointerHandle<TESObjectREFR> QActivatePickRef() const;
};

extern ViewCasterBase* BSTSingletonSDMBase_pinstanceS_ViewCaster; // ViewCaster::pinstanceS (the crosshair's view caster)

class PlayerCharacter : public Actor
{
public:
    void DoLoopingActivate();

    // The looping activation's reference (offset 0xa5c) is not in the shared headers yet.
    BSPointerHandle<TESObjectREFR> QLoopingActivateRef() const
    {
        return *reinterpret_cast<const BSPointerHandle<TESObjectREFR>*>(reinterpret_cast<const char*>(this) + 0xa5c);
    }
};

// src: PC_PDB_2019 0x140ead060
void PlayerCharacter::DoLoopingActivate()
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(QLoopingActivateRef(), spref);
    if (!spref)
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(GetInteractionHandle(), spref);
    if (!spref)
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(BSTSingletonSDMBase_pinstanceS_ViewCaster->QActivatePickRef(), spref);
    if (spref)
        spref->ActivateRef(this, 0, 1, false, false, true);
}
}   // namespace ns_PlayerCharacter_DoLoopingActivate

// @f4 0x140ead140  game/ai/PlayerCharacter.cpp:4564
namespace ns_PlayerCharacter_ActivateReference {
// src: PC_PDB_2019 0x140ead140

class ScrapHeap;
class BSScrapArrayAllocator
{
public:
    void Deallocate();

    ScrapHeap* pHeap;
    void* pBuffer;
    uint32_t uiBufferSize;
};

void BSTArrayBase_ctor(BSTArrayBase* apArray);
void BSTArrayBase_dtor(BSTArrayBase* apArray);
bool BSTArrayBase_InitialReserve(BSTArrayBase* apArray, const BSTArrayBase::IAllocatorFunctor& aFunctor, uint32_t auiCount, uint32_t auiItemSize);

template <class T>
__forceinline void DestructItems(T* apItems, uint32_t auiCount)
{
    if (auiCount) { uint64_t i = auiCount; do { apItems->~T(); ++apItems; } while (--i); }
}

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    BSScrapArray()
    {
        pHeap = 0;
        pBuffer = 0;
        uiBufferSize = 0;
        BSTArrayBase_ctor(this);
    }
    BSScrapArray(uint32_t auiCount)
    {
        pHeap = 0;
        pBuffer = 0;
        uiBufferSize = 0;
        BSTArrayBase_ctor(this);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        BSTArrayBase_InitialReserve(this, functor, auiCount, sizeof(T));
    }
    __forceinline ~BSScrapArray()
    {
        T* pItems = (T*)pBuffer;
        if (pItems)
        {
            const uint32_t n = size; for (uint32_t i = 0; i < n; ++i) { pItems->~T(); ++pItems; }


            BSScrapArrayAllocator::Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

class BSFixedString
{
public:
    ~BSFixedString();
    const char* data;
};

namespace AnimationSystemUtils
{
    class UtilsClipData
    {
    public:
        ~UtilsClipData();
        char pad00[0x20];
    };
}

namespace InteractionUtils
{
    struct InteractionData
    {
        BSScrapArray<AnimationSystemUtils::UtilsClipData> Clips;
        void* pData;
        BSFixedString strName;
        uint64_t uiFlags;
    };
}

struct EVENT_COLLECT_FILTER
{
    EVENT_COLLECT_FILTER();
    uint32_t uiFlags;

};

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}
    bool IsNull() const { return uiHandle == 0; }
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
};

class TESObjectREFR;
class TESRace;
class TESBoundObject;
class Actor;

enum EXTRA_FLAGS_ENUM { EXTRA_FLAG_ACTIVATING = 1, EXTRA_FLAG_BLOCKED = 2, EXTRA_FLAG_NO_INTERACTION = 8 };
enum SOUND_LEVEL { SOUND_LEVEL_QUIET = 2, SOUND_LEVEL_NORMAL = 4 };

class BGSAnimationSubGraphDataSingleton
{
public:
    enum Role { ROLE_FURNITURE = 2 };
};

namespace InteractionUtils
{
    bool CollectInteractionData(const TESRace& arRace, SEX aeSex, bool abFirstOnly, BGSAnimationSubGraphDataSingleton::Role aeRole, unsigned int auiFlags, const TESObjectREFR* apActor, const TESObjectREFR& arTarget, const EVENT_COLLECT_FILTER* apFilter, BSScrapArray<InteractionData>& arData);
}

namespace PowerArmor
{
    TESRace* GetPowerArmorRace();
}

namespace SendHUDMessage
{
    void ShowHUDMessage(const char* apMessage, const char* apSound, bool abThrottle, bool abWarning);
}

namespace UIUtils
{
    void PlayMenuSound(const BGSSoundDescriptorForm* apSound, bool abFlag);
}

class AiFormulas
{
public:
    static int GetSoundLevelValue(SOUND_LEVEL aeLevel, float afValue);
};

struct Cached;
Cached* GetCached();
bool DispatchToRegistryObserver(void* apRef);
int GetExtraDataStackCount(const void* apList);

class ExtraDataList
{
public:
    void SetExtraFlag(EXTRA_FLAGS_ENUM aeFlag, bool abSet);
    bool GetExtraFlag(EXTRA_FLAGS_ENUM aeFlag) const;
    BSPointerHandle<TESObjectREFR> GetOpenCloseActivateRef();
};


class TESObjectCELL;
class DoorTeleportData
{
public:
    TESObjectCELL* pLinkedDoor;
    uint32_t hDoor;
};

class TESForm
{
public:
    char pad00[0x1a];
    uint8_t formType;
};

class TESObjectREFR
{
public:
    virtual void Slot000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Slot005();
    virtual void Slot006();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Slot050();
    virtual void Slot051();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Slot076();
    virtual void Slot077();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual BGSScene* GetCurrentScene() const;
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void Slot112();
    virtual void Slot113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void Slot139();
    virtual void Slot140();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual TESRace* GetVisualsRace() const;

    bool IsActivationBlocked() const;
    bool IsFurniture() const;
    bool ActivateRef(TESObjectREFR* apActivator, TESBoundObject* apObject, int aiCount, bool abDefault, bool abFromScript, bool abLooping);
    DoorTeleportData* GetTeleport() const;
    void DisableInputForPlayer(const char* apReason, unsigned int auiFlags);

    bool GetExtraFlag(EXTRA_FLAGS_ENUM aeFlag) const { return pExtraList->GetExtraFlag(aeFlag); }
    const ExtraDataList* GetExtraList() const { return pExtraList; }
    Actor* AsActor() { return formType == 0x41 ? (Actor*)this : 0; }

    char pad08[0x1a - 8];
    uint8_t formType;
    char pad1b[0xe0 - 0x1b];
    TESForm* pObjectReference;
    char pade8[0x100 - 0xe8];
    ExtraDataList* pExtraList;
    char pad108[0x134 - 0x108];
    uint32_t uiRefFlags;
};

class Actor : public TESObjectREFR
{
public:
    SEX GetAnimationSex() const;
    bool IsSneaking() const;
    void SetActionSoundValue(int aiValue);

    bool IsChild() const { return (uiFlags >> 1) & 1; }

    char pad138[0x418 - 0x138];
    TESRace* pRace;
    char pad420[0x43c - 0x420];
    uint32_t uiFlags;
};


template <class Interface>
class BSPointerHandleSmartPointer
{
public:
    TESObjectREFR* get() const { return pObject; }
    TESObjectREFR* operator->() const { return pObject; }
    TESObjectREFR* pObject;
};

class PlayerCharacter : public Actor
{
public:
    bool ActivateReference(BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >& aspActivateRef);
    Actor* GetActorDoingPlayerCommand();
    bool CloseEnoughForPlayerToActivate(const TESObjectREFR* apRef) const;
protected:
    bool AIControlledActivate();
public:
    char pad440[0xa1c - 0x440];
    float fBusyTimer;
    char pada20[0xdfe - 0xa20];
    uint8_t cPlayerFlags;
};

struct PlayerControls
{
    char pad00[0x8a];
    bool bBlockActivate;
};

extern PlayerControls* BSTSingletonSDMBase_pinstanceS_PlayerControls;
extern TESObjectREFR* pLastActivatedRef;
extern SettingT<GameSettingCollection> sFailedActivation;
extern SettingT<GameSettingCollection> sPADisallowed;
extern SettingT<GameSettingCollection> sPARequired;
extern SettingT<GameSettingCollection> fTeleportDoorActivatePlayerBusyTimer;
extern float AITimer_fTimer;
extern const float real_3f800000;

bool PlayerCharacter::ActivateReference(BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >& aspActivateRef)
{
    bool bClearActivating = false;
    bool bActivated = false;
    if (!(uiRefFlags & 0xc0000) && aspActivateRef.get() && !aspActivateRef->IsActivationBlocked()
        && (aspActivateRef->IsFurniture() || (aspActivateRef->AsActor() && aspActivateRef->AsActor()->IsChild())))
    {
        BSScrapArray<InteractionUtils::InteractionData> entryData(9);
        EVENT_COLLECT_FILTER filter;
        TESRace* pRace = GetVisualsRace();
        if (pRace)
            InteractionUtils::CollectInteractionData(*pRace, GetAnimationSex(), DispatchToRegistryObserver(aspActivateRef.get()), BGSAnimationSubGraphDataSingleton::ROLE_FURNITURE, 0x8a, this, *aspActivateRef.get(), &filter, entryData);
        if (!(entryData.size > 0))
        {
            aspActivateRef->pExtraList->SetExtraFlag(EXTRA_FLAG_ACTIVATING, true);
            bClearActivating = true;
            if (!aspActivateRef->GetExtraList()->GetExtraFlag(EXTRA_FLAG_NO_INTERACTION))
            {
                TESRace* pOtherRace = (pRace == PowerArmor::GetPowerArmorRace()) ? this->pRace : PowerArmor::GetPowerArmorRace();
                Actor* pCommanded = GetActorDoingPlayerCommand();
                if (pOtherRace)
                    InteractionUtils::CollectInteractionData(*pOtherRace, GetAnimationSex(), DispatchToRegistryObserver(aspActivateRef.get()), BGSAnimationSubGraphDataSingleton::ROLE_FURNITURE, 0x8a, this, *aspActivateRef.get(), &filter, entryData);
                if (!(entryData.size > 0))
                    SendHUDMessage::ShowHUDMessage(sFailedActivation.uValue.str, 0, true, true);
                else if (!pCommanded)
                {
                    if (pOtherRace == PowerArmor::GetPowerArmorRace())
                        SendHUDMessage::ShowHUDMessage(sPARequired.uValue.str, 0, true, true);
                    else
                        SendHUDMessage::ShowHUDMessage(sPADisallowed.uValue.str, 0, true, true);
                }

            }
        }
    }
    if (cPlayerFlags & 2)
        AIControlledActivate();
    else if (!BSTSingletonSDMBase_pinstanceS_PlayerControls->bBlockActivate)
    {
        if (aspActivateRef.get() && aspActivateRef->pExtraList->GetOpenCloseActivateRef().IsNull() && !aspActivateRef->GetExtraList()->GetExtraFlag(EXTRA_FLAG_BLOCKED))
        {
            TESObjectREFR* pRef = aspActivateRef.get();
            bActivated = pRef->ActivateRef(this, 0, (short)GetExtraDataStackCount(pRef->pExtraList), false, false, false);
            if (bActivated && (!GetActorDoingPlayerCommand() || CloseEnoughForPlayerToActivate(aspActivateRef.get())))
            {
                DoorTeleportData* pTeleport = aspActivateRef->GetTeleport();
                if (pTeleport && pTeleport->hDoor && !pTeleport->pLinkedDoor)
                {
                    fBusyTimer = fTeleportDoorActivatePlayerBusyTimer.uValue.f + AITimer_fTimer;
                    DisableInputForPlayer("BusyActivatingTeleportDoor", 0x924);
                }
            }
            BGSScene* pScene = aspActivateRef->GetCurrentScene();
            if (pScene && pScene->QAllowDialogueCamera())
                pLastActivatedRef = aspActivateRef.get();
        }
        if (aspActivateRef.get() && bActivated)
        {
            if (aspActivateRef->pObjectReference->formType != 0x20 || !aspActivateRef->GetTeleport())
                SetActionSoundValue(AiFormulas::GetSoundLevelValue(IsSneaking() ? SOUND_LEVEL_QUIET : SOUND_LEVEL_NORMAL, real_3f800000));
        }
        else
            UIUtils::PlayMenuSound((const BGSSoundDescriptorForm*)GetCached(), true);
    }
    if (bClearActivating)
        aspActivateRef->pExtraList->SetExtraFlag(EXTRA_FLAG_ACTIVATING, false);
    return bActivated;
}
}   // namespace ns_PlayerCharacter_ActivateReference

// @f4 0x140ead610  game/ai/PlayerCharacter.cpp:16495
namespace ns_PlayerCharacter_TryUnlockObject {
class TESBoundObject : public TESForm {};
class ActorValueInfo;
class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
  virtual float GetActorValue(const ActorValueInfo &) const;
};
class ActorValue {
public:
  ActorValueInfo *otherValues[46];
  ActorValueInfo *pPERCEPTION;
};
class TESFullName : public BaseFormComponent {
public:
  virtual unsigned GetFullNameLength() const;
  virtual const char *GetFullName() const;
};
class TESKey {
public:
  char boundObject[0x68];
  TESFullName fullName;
};
struct REFR_LOCK {
  unsigned char cBaseLevel;
  TESKey *pKey;
};
class ExtraLock {
public:
  char extraData[0x18];
  REFR_LOCK *pLock;
};
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(void *) throw();
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
struct SmallAllocator16 {
  SmallAllocator16() {
    capacity = 0;
    local = 1;
  }
  unsigned capacity : 31;
  unsigned local : 1;
  union {
    void *heap;
    unsigned char buffer[16];
  };
  void *GetData() { return local ? buffer : heap; }
};

class SmallUIntArray : public SmallAllocator16, public BSTArrayBase {
public:
  SmallUIntArray() { BSTArrayBase_ctor(this); }
  ~SmallUIntArray() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
};
struct RemoveItemData {
  RemoveItemData(TESBoundObject *object, int count)
      : object(object), count(count), reason(0), pOtherContainer(0),
        pDropLoc(0), pRotate(0) {}
  SmallUIntArray stackData;
  TESBoundObject *object;
  int count;
  unsigned reason;
  void *pOtherContainer;
  void *pDropLoc;
  void *pRotate;
};

class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refCount;
};
struct BGSObjectInstance {
  TESForm *object;
  TBO_InstanceData *instance;
  BGSObjectInstance(TESForm *, TBO_InstanceData *) throw();
  ~BGSObjectInstance() {
    TBO_InstanceData *p = instance;
    if (p && !_InterlockedDecrement(&p->refCount))
      delete p;
  }
};

class BGSLocation;
class TESTopicInfo;
class BGSAnimationSequencer;
class TESPackage;
class BGSScene;
class DialogueResponse;
class BGSDialogueBranch;
class ActorCause;
struct ObjectRefHandle {
  unsigned handle;
  ObjectRefHandle() {}
  ObjectRefHandle(const ObjectRefHandle &other) : handle(other.handle) {}
};
class TESObjectREFR : public TESForm {
public:
  virtual void Predestroy();
  virtual void PreModelLoaderQueueing();
  virtual BGSLocation *GetEditorLocation() const;
  virtual bool GetEditorLocation(NiPoint3 &a_originalLocation,
                                 NiPoint3 &a_originalAngle,
                                 TESForm *&a_locationFormOut,
                                 TESForm *a_locationForm);
  virtual bool IsTalking() const;
  virtual void ForceEditorLocation(BGSLocation *a_location);
  virtual void Update3DPosition(bool a_warp);
  virtual void UpdateSoundCallBack(bool a_endSceneAction);
  virtual bool SetDialoguewithPlayer(bool a_flag, bool a_forceGreet,
                                     TESTopicInfo *a_topicInfo);
  virtual void AddDynamicIdleCRC(unsigned a_crc);
  virtual void GetPreviousDynamicIdleCRCS(unsigned *a_crcs,
                                          unsigned a_requestSize) const;
  virtual bool GetFullLODRef() const;
  virtual void SetFullLODRef(bool a_val);
  virtual BGSAnimationSequencer *GetSequencer() const;
  virtual bool QCanUpdateSync() const;
  virtual bool GetAllowPromoteToPersistent() const;
  virtual bool DoesFloat() const;
  virtual TESPackage *CheckForCurrentAliasPackage();
  virtual BGSScene *GetCurrentScene() const;
  virtual void SetCurrentScene(BGSScene *a_scene);
  virtual bool UpdateInDialogue(DialogueResponse *a_response, bool);
  virtual BGSDialogueBranch *GetExclusiveBranch() const;
  virtual void SetExclusiveBranch(BGSDialogueBranch *a_exclusiveBranch);
  virtual void StopCurrentDialogue(bool a_force);
  virtual void FadeCurrentDialogue();
  virtual void PauseCurrentDialogue();
  virtual void ResumeCurrentDialogue();
  virtual void SetActorCause(ActorCause *a_actorCause);
  virtual ActorCause *GetActorCause() const;
  virtual float GetActorWidthOrRefDiameter() const;
  virtual float GetActorHeightOrRefBound() const;
  virtual NiPoint3 GetStartingAngle();
  virtual NiPoint3 GetStartingLocation();
  virtual void SetStartingPosition(const NiPoint3 &a_position);
  virtual void UpdateRefLight(float a_delta);
  virtual ObjectRefHandle RemoveItem(RemoveItemData &a_data);

  char interfaces[0x58 - 0x20];
  ActorValueOwner actorValues;
  char referenceData[0xe0 - 0x60];
  TESBoundObject *pObjectReference;
};
class Actor : public TESObjectREFR {};
class PlayerCharacter : public Actor {
public:
  bool TryUnlockObject(TESObjectREFR *apLockedRef, bool abAutoAttempt);
};
extern bool Actor_HasObjects(Actor const *self, class TESBoundObject *apObj,
                          int aeFormID, int ainumber, unsigned int aId,
                          void *aeMatchId) throw();
extern struct REFR_LOCK *TESObjectREFR_GetLock(TESObjectREFR const *self) throw();
extern class ExtraLock *TESObjectREFR_GetExtraLock_TESObjectREFR_ExtraData(TESObjectREFR *self) throw();
extern int REFR_LOCK_GetLockLevel(REFR_LOCK const *self,
                         class TESObjectREFR *apOwner) throw();
extern int BSsprintf_char_uint64(char *apDest, unsigned __int64 auiSize,
                         char const *apFormat, ...) throw();
extern void SendHUDMessage_ShowHUDMessage(char const *apcMessageA, char const *apcSoundA,
                          bool abThrottle, bool abWarning) throw();
extern bool REFR_LOCK_IsInaccessible(int aeLevel) throw();
extern bool GamePlayFormulas_CanPickLockGateCheck(int aeLockLevel) throw();
extern class ActorValue &BSTSingletonImplicit_ActorValue_QInstance() throw();
extern int REFR_LOCK_GetLevel(REFR_LOCK const *self,
                         class TESObjectREFR *apOwner) throw();
extern float GamePlayFormulas_GetForceLockChance(float afPlayerPerception, int aiLockLevel) throw();
extern bool BGSEntryPoint_HandleEntryPoint(int arg0, class Actor *arg1, ...) throw();
extern float BSRandom_Float0To1() throw();
extern class TESForm *TESObjectREFR_GetOwner(TESObjectREFR const *self) throw();
extern void Actor_TrespassAlarm(Actor *self, class TESObjectREFR *apRef,
                          class TESForm *apOwnership, int aiCrime) throw();
extern void REFR_LOCK_SetLocked(REFR_LOCK *self, bool abLocked) throw();
extern void TESObjectREFR_AddLockChange(TESObjectREFR *self) throw();
extern float GamePlayFormulas_GetLockXPReward(int aeLockLevel) throw();
extern void Actor_RewardExperience(Actor *self, float afAmount, bool abDirect,
                          class TESObjectREFR *apActionTarget,
                          class TESObjectWEAP *apKillWeapon) throw();
extern void LockpickingMenu_OpenLockpickingMenu(class TESObjectREFR *apLockedRef) throw();

extern Actor *pPlayer_2;
extern TESBoundObject *pLockpick;
extern const char *sAutoLockPickKeyOnly_uValue_str, *sAutoLockPickNoKey_uValue_str, *sAutoLockPickInaccessible_uValue_str,
    *sAutoLockPickTerminal_uValue_str;
extern const char *sAutoLockPickNoPicks_uValue_str, *sAutoLockPickGateFail_uValue_str, *sAutoLockPickContainer_uValue_str,
    *sAutoLockPickDoor_uValue_str, *sAutoLockPickBrokePick_uValue_str;

// src: PC_PDB_2019 0x140ead610
bool PlayerCharacter::TryUnlockObject(TESObjectREFR *apLockedRef,
                                      bool abAutoAttempt) {
  bool unlocked = false;
  if (apLockedRef) {
    int eUseItem;
    bool hasPick = Actor_HasObjects(this, pLockpick, POTYPE_NONE, 1, 0, &eUseItem);
    REFR_LOCK *lock = TESObjectREFR_GetLock(apLockedRef);
    ExtraLock *extraLock = TESObjectREFR_GetExtraLock_TESObjectREFR_ExtraData(apLockedRef);
    if (lock && extraLock) {
      int level = REFR_LOCK_GetLockLevel(lock, 0);
      if (level == 4) {
        if (lock->pKey) {
          char message[260];
          const char *format = sAutoLockPickKeyOnly_uValue_str;
          BSsprintf_char_uint64(message, sizeof(message), format,
                        lock->pKey->fullName.GetFullName());
          SendHUDMessage_ShowHUDMessage(message, 0, true, true);
        } else {
          SendHUDMessage_ShowHUDMessage(sAutoLockPickNoKey_uValue_str, 0, true, true);
        }
      } else if (REFR_LOCK_IsInaccessible(level)) {
        SendHUDMessage_ShowHUDMessage(sAutoLockPickInaccessible_uValue_str, 0, true, true);
      } else if (level == 6) {
        SendHUDMessage_ShowHUDMessage(sAutoLockPickTerminal_uValue_str, 0, true, true);
      } else if (!hasPick) {
        SendHUDMessage_ShowHUDMessage(sAutoLockPickNoPicks_uValue_str, 0, true, true);
      } else if (!GamePlayFormulas_CanPickLockGateCheck(level)) {
        SendHUDMessage_ShowHUDMessage(sAutoLockPickGateFail_uValue_str, 0, true, true);
      } else if (abAutoAttempt) {
        ActorValueInfo *perception = BSTSingletonImplicit_ActorValue_QInstance().pPERCEPTION;
        float fchance = GamePlayFormulas_GetForceLockChance(actorValues.GetActorValue(*perception),
                                      REFR_LOCK_GetLevel(lock, 0));
        BGSObjectInstance objectInstance(apLockedRef, 0);
        BGSEntryPoint_HandleEntryPoint(91, pPlayer_2, &objectInstance, &fchance);
        float chance = fchance;
        if (!(BSRandom_Float0To1() > chance)) {
          switch (apLockedRef->pObjectReference->cFormType) {
          case 31:
            SendHUDMessage_ShowHUDMessage(sAutoLockPickContainer_uValue_str, 0, true, true);
            break;
          case 32:
            SendHUDMessage_ShowHUDMessage(sAutoLockPickDoor_uValue_str, 0, true, true);
            break;
          }
          if (TESObjectREFR_GetOwner(apLockedRef))
            Actor_TrespassAlarm(this, apLockedRef, TESObjectREFR_GetOwner(apLockedRef), -1);
          REFR_LOCK_SetLocked(extraLock->pLock, false);
          TESObjectREFR_AddLockChange(apLockedRef);
          Actor_RewardExperience(this, GamePlayFormulas_GetLockXPReward(level), false, 0, 0);
          unlocked = true;
        } else {
          SendHUDMessage_ShowHUDMessage(sAutoLockPickBrokePick_uValue_str, 0, true, true);
          RemoveItemData data(pLockpick, 1);
          RemoveItem(data);
        }
      } else {
        LockpickingMenu_OpenLockpickingMenu(apLockedRef);
      }
    }
  }
  return unlocked;
}
}   // namespace ns_PlayerCharacter_TryUnlockObject

// @f4 0x140eb0c20  game/ai/PlayerCharacter.cpp:10409
#pragma push_macro("VSLOT")
namespace ns_PlayerCharacter_HavokActivateDroppedReference {
#define VSLOT(n) virtual void VirtualSlot##n();


struct hknpMotionPropertiesId
{
    enum Preset
    {
        STATIC = 0,
        DYNAMIC,
        KEYFRAMED,
        FROZEN,
        DEBRIS,
        NUM_PRESETS
    };
};

class hknpBSWorld
{
public:
    void markForWrite();   // markForWrite
    void hknpBSWorld_markForRead();   // markForRead
    void unmarkForWrite();   // unmarkForWrite
    void unmarkForRead();   // unmarkForRead
};

class bhkWorld
{
public:
    static bool SetMotion(NiAVObject* apObject, hknpMotionPropertiesId::Preset aePreset, bool abRecurse, bool abForce, bool abAllowActivate);
    static bool Activate(NiAVObject* apObject, bool abActivate, bool abRecurse, bool abForce);

    uint8_t pad00[0x60];
    hknpBSWorld* pWorld;   // 60
};

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

// stand-in for the scoped hknpBSWorld access lock (same form as verified 0x141dcb240)
class bhkWorldLock
{
public:
    enum LockType
    {
        kRead = 0,
        kWrite = 1,
        kNone = 2
    };

    void Lock()
    {
        if (eType == kRead)
            pWorld->hknpBSWorld_markForRead();
        else
            pWorld->markForWrite();
    }

    bhkWorldLock(hknpBSWorld* apWorld, LockType aeType) : pWorld(apWorld), eType(aeType)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            if (pWorld)
                Lock();
        }
        else
        {
            pWorld = 0;
            eType = kNone;
        }
    }

    ~bhkWorldLock()
    {
        if (pWorld)
        {
            if (eType == kRead)
                pWorld->unmarkForRead();
            else
                pWorld->unmarkForWrite();
        }
    }

    hknpBSWorld* pWorld;
    LockType eType;
};

class TESObjectCELL
{
public:
    bhkWorld* GetHavokWorld();
};



template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    bool operator!() const { return kHandle.iHandle == 0; }
    bool operator==(const BSPointerHandle& arRhs) const { return kHandle.iHandle == arRhs.kHandle.iHandle; }
    void Reset() { kHandle.iHandle = 0; }

    Handle kHandle;
};

// BSSimpleList<T> (layout as include/BSSimpleList.h: m_item +0, m_pkNext +8). Written here because the shared header
// does not declare the destructor, RemoveAll, the heap operator delete or Remove yet.
template <class T>
class BSSimpleList
{
public:
    ~BSSimpleList() { RemoveAll(0, 0); }

    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    bool IsEmpty() const { return !m_pkNext && !m_item; }

    void RemoveAll(void (*apDeallocateFn)(BSSimpleList<T>*, void*), void* apArg);

    __forceinline void Remove(const T& item)
    {
        if (!item)
            return;
        if (IsEmpty())
            return;
        BSSimpleList<T>* pNode = this;
        BSSimpleList<T>* pPrev = this;
        for (; pNode; pPrev = pNode, pNode = pNode->m_pkNext)
        {
            if (pNode->m_item == item)
                break;
        }
        if (!pNode)
            return;
        if (pNode == this)
        {
            BSSimpleList<T>* pNext = m_pkNext;
            if (pNext)
            {
                m_pkNext = pNext->m_pkNext;
                m_item = pNext->m_item;
                pNext->m_pkNext = 0;
                delete pNext;
            }
            else
            {
                m_item.Reset();
            }
        }
        else
        {
            pPrev->m_pkNext = pNode->m_pkNext;
            pNode->m_pkNext = 0;
            delete pNode;
        }
    }

    T m_item;
    BSSimpleList<T>* m_pkNext;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    VSLOT(74) VSLOT(75) VSLOT(76) VSLOT(77) VSLOT(78) VSLOT(79)
    VSLOT(80) VSLOT(81) VSLOT(82) VSLOT(83) VSLOT(84) VSLOT(85) VSLOT(86) VSLOT(87) VSLOT(88) VSLOT(89)
    VSLOT(90) VSLOT(91) VSLOT(92) VSLOT(93) VSLOT(94) VSLOT(95) VSLOT(96) VSLOT(97) VSLOT(98) VSLOT(99)
    VSLOT(100) VSLOT(101) VSLOT(102) VSLOT(103) VSLOT(104) VSLOT(105) VSLOT(106) VSLOT(107) VSLOT(108) VSLOT(109)
    VSLOT(110) VSLOT(111) VSLOT(112) VSLOT(113) VSLOT(114) VSLOT(115) VSLOT(116) VSLOT(117) VSLOT(118) VSLOT(119)
    VSLOT(120) VSLOT(121) VSLOT(122) VSLOT(123) VSLOT(124) VSLOT(125) VSLOT(126) VSLOT(127) VSLOT(128) VSLOT(129)
    VSLOT(130) VSLOT(131) VSLOT(132) VSLOT(133) VSLOT(134) VSLOT(135) VSLOT(136) VSLOT(137) VSLOT(138) VSLOT(139)
    virtual NiAVObject* Get3D() const;   // +0x460

    uint8_t pad030[0xb8 - 0x30];
    TESObjectCELL* pParentCell;   // B8
};


template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // noalias: the caller never reloads the smart pointer after this call (NOALIAS-ON-ADDRESS-TAKER recipe, as verified 0x140811bc0)
    static __declspec(noalias) bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointerOut);
};

class PlayerCharacter : public TESObjectREFR
{
public:
    void HavokActivateDroppedReference();

    uint8_t pad0c0[0x880 - 0xc0];
    BSSimpleList<BSPointerHandle<TESObjectREFR> > DroppedRefList;   // 880
};

// src: PC_PDB_2019 0x140eb0c20
void PlayerCharacter::HavokActivateDroppedReference()
{
    if (DroppedRefList.IsEmpty())
        return;
    hknpBSWorld* pWorld = (pParentCell && pParentCell->GetHavokWorld()) ? pParentCell->GetHavokWorld()->pWorld : 0;
    BSSimpleList<BSPointerHandle<TESObjectREFR> >* pPrev = &DroppedRefList;
    BSSimpleList<BSPointerHandle<TESObjectREFR> >* pNode = &DroppedRefList;
    while (pNode && !pNode->IsEmpty())
    {
        NiPointer<TESObjectREFR> spref;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pNode->m_item, spref);
        if (spref && !spref->Get3D())
        {
            pPrev = pNode;
            pNode = pNode->m_pkNext;
        }
        else
        {
            if (spref)
            {
                NiAVObject* p3D = spref->Get3D();
                bhkWorldLock lock(pWorld, bhkWorldLock::kWrite);
                bhkWorld::SetMotion(p3D, hknpMotionPropertiesId::DYNAMIC, true, true, true);
                bhkWorld::Activate(p3D, true, true, false);
            }
            DroppedRefList.Remove(pNode->m_item);
            pNode = pPrev->m_pkNext;
        }
    }
}
}   // namespace ns_PlayerCharacter_HavokActivateDroppedReference
#pragma pop_macro("VSLOT")

// @f4 0x140eb18d0  game/ai/PlayerCharacter.cpp:10474
namespace ns_PlayerCharacter_IsPlayerFollower {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : kHandle(arHandle.kHandle) {}
    bool operator==(const BSPointerHandle& arHandle) const { return kHandle.uiBits == arHandle.kHandle.uiBits; }

    Handle kHandle;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int auiIndex) const { return static_cast<T*>(data)[auiIndex]; }
};


// src: PC_PDB_2019 (BSAutoReadAndWriteLockPolicy: the read side)
template <class T>
struct BSAutoReadLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

class Actor;

// src: PC_PDB_2019 (ExtraDataList: its lock at 0x20)
class ExtraDataList
{
public:
    char cData00[0x20];
    BSReadWriteLock kExtraRWLock;   // 0x20
};

// src: PC_PDB_2019 (BSExtraData)
class BSExtraData
{
};

BSExtraData* GetFollowerExtraData(const ExtraDataList* apList);

// src: PC_PDB_2019 (ExtraFollower: its followers at 0x18, 8 bytes each with the handle first)
class ExtraFollower : public BSExtraData
{
public:
    struct FollowerInfo
    {
        BSPointerHandle<Actor> hFollower;
        float fFollowDistance;
    };

    char cData00[0x18];
    BSTArray<FollowerInfo> FollowersA;   // 0x18
};

// src: PC_PDB_2019 (Actor)
class Actor
{
public:
    BSPointerHandle<Actor> GetActorHandle();
};

// src: PC_PDB_2019 (PlayerCharacter: its extra data at 0x100)
class PlayerCharacter
{
public:
    bool IsPlayerFollower(Actor* apActor);

    char cData000[0x100];
    ExtraDataList* pExtraList;   // 0x100
};

extern PlayerCharacter* pPlayer_2;   // the player

// Whether the actor is among the player's followers.
// src: PC_PDB_2019 0x140eb18d0
bool PlayerCharacter::IsPlayerFollower(Actor* apActor)
{
    bool bFollower = false;
    if (apActor)
    {
        BSAutoLock<BSReadWriteLock, BSAutoReadLockPolicy> kLock(pPlayer_2->pExtraList->kExtraRWLock);
        const ExtraDataList* pExtraList = pPlayer_2->pExtraList;
        ExtraFollower* pExtraFollower = static_cast<ExtraFollower*>(GetFollowerExtraData(pExtraList));
        if (pExtraFollower)
        {
            const BSPointerHandle<Actor> hapact = apActor->GetActorHandle();
            for (unsigned int i = 0; !bFollower && i < pExtraFollower->FollowersA.size; ++i)
                bFollower = pExtraFollower->FollowersA[i].hFollower == hapact;
        }
    }
    return bFollower;
}
}   // namespace ns_PlayerCharacter_IsPlayerFollower

// @f4 0x140eb1a20  game/ai/PlayerCharacter.cpp:10561
namespace ns_PlayerCharacter_HaveFollowersRecheckPackages {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* allocator;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct ScrapFunctor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

extern void BSTArrayBase_ctor(BSTArrayBase* self) throw();
extern void BSTArrayBase_dtor(BSTArrayBase* self) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase* self, BSTArrayBase::IAllocatorFunctor& arFunctor, unsigned int auiReserveSize, unsigned int auiElemSize) throw();
extern unsigned int BSTArrayBase_AddUninitialized(BSTArrayBase* self, BSTArrayBase::IAllocatorFunctor& arFunctor, unsigned int auiAllocSize, unsigned int auiElemSize) throw();
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* self) throw();

struct BSTArrayIteratorBase {
    ~BSTArrayIteratorBase() {}
};
template <class T> struct BSTArrayIterator : BSTArrayIteratorBase {
    T* current;
    explicit BSTArrayIterator(T* p) : current(p) {}
    T& operator*() const { return *current; }
    BSTArrayIterator& operator++() {
        ++current;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return current != other.current; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> Iterator;
    Iterator begin() const {
        T* first;
        if (!size)
            first = 0;
        else
            first = static_cast<T*>(this->data);
        return Iterator(first);
    }
    Iterator end() const {
        T* last;
        if (!size)
            last = 0;
        else
            last = static_cast<T*>(this->data) + size;
        return Iterator(last);
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    BSScrapArray() {
        this->allocator = 0;
        this->data = 0;
        this->capacity = 0;
        BSTArrayBase_ctor(this);
    }
    ~BSScrapArray() {
        if (this->data) {
            BSScrapArrayAllocator_Deallocate(this);
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    void Reserve(uint32_t count) {
        ScrapFunctor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        BSTArrayBase_InitialReserve(this, reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), count, sizeof(T));
    }
    void push_back(const T& item) {
        uint32_t capacity = this->capacity;
        ScrapFunctor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = BSTArrayBase_AddUninitialized(this, reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff)
            new (static_cast<T*>(this->data) + index) T(item);
    }
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long refCount;
    void DeleteThisNoThrow() throw() { DeleteThis(); }
    void Release() {
        unsigned remaining = _InterlockedExchangeAdd(&refCount, -1) - 1;
        if (!(remaining & 0x3ff))
            DeleteThisNoThrow();
    }
};

template <class T> class NiPointer {
public:
    T* ptr;
    NiPointer() : ptr(0) {}
    T* get() const { return ptr; }
    void Set(T* value) {
        T* old = ptr;
        if (old != value) {
            if (value)
                _InterlockedIncrement(&value->refCount);
            ptr = value;
            if (old)
                old->Release();
        }
    }
    ~NiPointer() {
        if (ptr)
            ptr->Release();
    }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    unsigned value;
};
class Actor;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;

class BSAutoReadLock {
    BSReadWriteLock* lock;

public:
    BSAutoReadLock(BSReadWriteLock* p) : lock(p) { lock->LockForRead(); }
    ~BSAutoReadLock() {
        if (lock)
            lock->UnlockRead();
    }
};

class ExtraFollower : public BSExtraData {
public:
    struct FollowerInfo {
        ActorHandle hActor;
        float fIntendedFollowDistance;
    };
    BSTArray<FollowerInfo, BSTArrayHeapAllocator> ActorFollowerArray;
};
class ExtraDataList {
public:
    char extraData[0x20];
    BSReadWriteLock lock;
};
BSExtraData* GetFollowerExtraData(const ExtraDataList* apList) throw();

class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();
    TESFileArray* sourceFiles;
    unsigned flags;
    unsigned formID;
    char formState[8];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    char referenceData[0xd0];
    ExtraDataList* extraList;
};
class AIProcess {
public:
    bool CheckforNewPackage(Actor* apActor, bool abFlag) throw();
};
class Actor : public TESObjectREFR {
public:
    char actorData[0x300 - 0x108];
    AIProcess* currentProcess;
};
class PlayerCharacter : public Actor {
public:
    void HaveFollowersRecheckPackages();
};

struct HandleEntry {
    unsigned state;
    BSHandleRefObject* object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>>& aHandle, NiPointer<T>& spSmartPointerOut) throw()
    {
        unsigned value = aHandle.value;
        if (!value) {
            spSmartPointerOut.Set(0);
        } else {
            unsigned index = value & 0x1fffff;
            HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
            spSmartPointerOut.Set(static_cast<T*>(entry.object));
            if (!(entry.state & 0x4000000) || ((entry.state ^ value) & 0x3e00000) != 0 ||
                (static_cast<unsigned>(spSmartPointerOut.get()->refCount) >> 11) != index) {
                aHandle.value = 0;
                spSmartPointerOut.Set(0);
            }
        }
        return spSmartPointerOut.get() != 0;
    }
};

// src: PC_PDB_2019 0x140eb1a20
void PlayerCharacter::HaveFollowersRecheckPackages() {
    BSScrapArray<ActorHandle> followerArrayA;
    followerArrayA.Reserve(2);
    {
        BSAutoReadLock guard(&extraList->lock);
        ExtraFollower* followers = static_cast<ExtraFollower*>(GetFollowerExtraData(extraList));
        if (followers) {
            for (auto& info : followers->ActorFollowerArray)
                followerArrayA.push_back(info.hActor);
        }
    }
    for (auto& handle : followerArrayA) {
        NiPointer<Actor> spfollower;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spfollower);
        if (spfollower.ptr && spfollower.ptr->currentProcess)
            spfollower.ptr->currentProcess->CheckforNewPackage(spfollower.ptr, true);
    }
}
}   // namespace ns_PlayerCharacter_HaveFollowersRecheckPackages

// @f4 0x140eb2070  game/ai/PlayerCharacter.cpp:11047
namespace ns_PlayerCharacter_AttemptYield {
// src: PC_PDB_2019 0x140eb2070 (function name, parameter and locals; class layouts)

class Actor;
class CombatGroup;
class PlayerCharacter;

// Stand-in: the handle, with the copy constructor that makes a by-value handle go through a copy.
template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) { this->iBits = arHandle.iBits; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// Stand-in: the crime list node with its out-of-line destructor and the heap delete.
class Crime;
template <>
class BSSimpleList<Crime*>
{
public:
    ~BSSimpleList();
    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    // Q14: the list's empty test, head removal and item removal as inline members of the stand-in
    __forceinline bool IsEmpty() const { return !m_pkNext && !m_item; }

    __forceinline void RemoveHead()
    {
        BSSimpleList<Crime*>* pNext = m_pkNext;
        if (pNext)
        {
            m_pkNext = pNext->m_pkNext;
            m_item = pNext->m_item;
            pNext->m_pkNext = 0;
            delete pNext;
        }
        else
        {
            m_item = 0;
        }
    }

    __forceinline void Remove(Crime* const& arItem)
    {
        if (!arItem)
            return;
        if (IsEmpty())
            return;
        BSSimpleList<Crime*>* pNode = this;
        BSSimpleList<Crime*>* pPrevious = this;
        for (; pNode; pPrevious = pNode, pNode = pNode->m_pkNext)
        {
            if (pNode->m_item == arItem)
            {
                if (pNode == this)
                {
                    RemoveHead();
                }
                else
                {
                    pPrevious->m_pkNext = pNode->m_pkNext;
                    pNode->m_pkNext = 0;
                    delete pNode;
                }
                return;
            }
        }
    }

    Crime* m_item;
    BSSimpleList<Crime*>* m_pkNext;
};

class Crime
{
public:
    ~Crime();
    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    uint64_t uiUnk00;      // 00
    ActorHandle hCriminal; // 08
    uint32_t uiUnk0C;
    uint64_t uiUnk10, uiUnk18, uiUnk20, uiUnk28, uiUnk30, uiUnk38, uiUnk40, uiUnk48, uiUnk50, uiUnk58;
    TESFaction* pFaction;  // 60
};


class TESPackage
{
public:
    uint64_t uiUnk00, uiUnk08, uiUnk10, uiUnk18;
    uint32_t uiUnk20;
    char cPackageType;     // 24
};

class SpectatorPackage : public TESPackage
{
public:
    void RemoveActorAsThreatSourceOrTarget(Actor& arActor);
};

class FleePackage : public TESPackage
{
public:
    void RemoveAvoidedRef(ObjectRefHandle ahRef);
};


// Stand-in: Actor with the virtual slots and the members used here.
class Actor : public TESObjectREFR
{
public:
    virtual void Unk04A(); virtual void Unk04B(); virtual void Unk04C(); virtual void Unk04D(); virtual void Unk04E();
    virtual void Unk04F(); virtual void Unk050(); virtual void Unk051(); virtual void Unk052(); virtual void Unk053();
    virtual void Unk054(); virtual void Unk055(); virtual void Unk056(); virtual void Unk057(); virtual void Unk058();
    virtual void Unk059(); virtual void Unk05A(); virtual void Unk05B(); virtual void Unk05C(); virtual void Unk05D();
    virtual void Unk05E(); virtual void Unk05F(); virtual void Unk060(); virtual void Unk061(); virtual void Unk062();
    virtual void Unk063(); virtual void Unk064(); virtual void Unk065(); virtual void Unk066(); virtual void Unk067();
    virtual void Unk068(); virtual void Unk069(); virtual void Unk06A(); virtual void Unk06B(); virtual void Unk06C();
    virtual void Unk06D(); virtual void Unk06E(); virtual void Unk06F(); virtual void Unk070(); virtual void Unk071();
    virtual void Unk072(); virtual void Unk073(); virtual void Unk074(); virtual void Unk075(); virtual void Unk076();
    virtual void Unk077(); virtual void Unk078(); virtual void Unk079(); virtual void Unk07A(); virtual void Unk07B();
    virtual void Unk07C(); virtual void Unk07D(); virtual void Unk07E(); virtual void Unk07F(); virtual void Unk080();
    virtual void Unk081(); virtual void Unk082(); virtual void Unk083(); virtual void Unk084(); virtual void Unk085();
    virtual void Unk086(); virtual void Unk087(); virtual void Unk088(); virtual void Unk089(); virtual void Unk08A();
    virtual void Unk08B(); virtual void Unk08C(); virtual void Unk08D(); virtual void Unk08E(); virtual void Unk08F();
    virtual void Unk090(); virtual void Unk091(); virtual void Unk092(); virtual void Unk093(); virtual void Unk094();
    virtual void Unk095(); virtual void Unk096(); virtual void Unk097(); virtual void Unk098(); virtual void Unk099();
    virtual void Unk09A(); virtual void Unk09B(); virtual void Unk09C(); virtual void Unk09D(); virtual void Unk09E();
    virtual void Unk09F(); virtual void Unk0A0(); virtual void Unk0A1(); virtual void Unk0A2(); virtual void Unk0A3();
    virtual void Unk0A4(); virtual void Unk0A5(); virtual void Unk0A6(); virtual void Unk0A7(); virtual void Unk0A8();
    virtual void Unk0A9(); virtual void Unk0AA(); virtual void Unk0AB(); virtual void Unk0AC(); virtual void Unk0AD();
    virtual void Unk0AE(); virtual void Unk0AF(); virtual void Unk0B0(); virtual void Unk0B1(); virtual void Unk0B2();
    virtual void Unk0B3(); virtual void Unk0B4(); virtual void Unk0B5(); virtual void Unk0B6(); virtual void Unk0B7();
    virtual void Unk0B8(); virtual void Unk0B9(); virtual void Unk0BA(); virtual void Unk0BB(); virtual void Unk0BC();
    virtual void Unk0BD(); virtual void Unk0BE(); virtual void Unk0BF(); virtual void Unk0C0(); virtual void Unk0C1();
    virtual void Unk0C2(); virtual void Unk0C3(); virtual void Unk0C4(); virtual void Unk0C5(); virtual void Unk0C6();
    virtual void Unk0C7(); virtual void Unk0C8(); virtual void Unk0C9(); virtual void Unk0CA(); virtual void Unk0CB();
    virtual void Unk0CC(); virtual void Unk0CD(); virtual void Unk0CE(); virtual void Unk0CF(); virtual void Unk0D0();
    virtual void Unk0D1(); virtual void Unk0D2(); virtual void Unk0D3(); virtual void Unk0D4(); virtual void Unk0D5();
    virtual void Unk0D6(); virtual void Unk0D7(); virtual void Unk0D8(); virtual void Unk0D9(); virtual void Unk0DA();
    virtual void Unk0DB(); virtual void Unk0DC(); virtual void Unk0DD(); virtual void Unk0DE(); virtual void Unk0DF();
    virtual void Unk0E0(); virtual void Unk0E1(); virtual void Unk0E2(); virtual void Unk0E3(); virtual void Unk0E4();
    virtual void Unk0E5(); virtual void Unk0E6(); virtual void Unk0E7(); virtual void Unk0E8(); virtual void Unk0E9();
    virtual void Unk0EA(); virtual void Unk0EB(); virtual void Unk0EC(); virtual void Unk0ED(); virtual void Unk0EE();
    virtual void Unk0EF(); virtual void Unk0F0(); virtual void Unk0F1(); virtual void Unk0F2();
    virtual void SetCombatGroup(CombatGroup* apCombatGroup);  // slot 0xf3 (+0x798)
    virtual void Unk0F4(); virtual void Unk0F5(); virtual void Unk0F6(); virtual void Unk0F7(); virtual void Unk0F8();
    virtual void Unk0F9(); virtual void Unk0FA(); virtual void Unk0FB(); virtual void Unk0FC(); virtual void Unk0FD();
    virtual void Unk0FE(); virtual void Unk0FF();
    virtual void StopCombat();                                // slot 0x100 (+0x800)

    bool GetShouldAttackActor(Actor* apOther, char acReason);
    bool IsAngryWithPlayer();
    TESPackage* GetCurrentPackage() const;
    void EvaluatePackage(bool abImmediate, bool abResetAI);
    void InitiateAlarm(Crime* apCrime, int aiAlarmType, bool abForce, Actor* apAlarmTarget);
    void AddBackCrime(Crime* apCrime);

    // Q14: the one-bit flag at 0x2d0 bit 26 read through an inline accessor
    bool IsCommandedActor() const { return ((uiFlags2D0 >> 26) & 1) != 0; }

    uint64_t uiUnk110, uiUnk118, uiUnk120, uiUnk128, uiUnk130, uiUnk138, uiUnk140, uiUnk148, uiUnk150, uiUnk158;
    uint64_t uiUnk160, uiUnk168, uiUnk170, uiUnk178, uiUnk180, uiUnk188, uiUnk190, uiUnk198, uiUnk1A0, uiUnk1A8;
    uint64_t uiUnk1B0, uiUnk1B8, uiUnk1C0, uiUnk1C8, uiUnk1D0, uiUnk1D8, uiUnk1E0, uiUnk1E8, uiUnk1F0, uiUnk1F8;
    uint64_t uiUnk200, uiUnk208, uiUnk210, uiUnk218, uiUnk220, uiUnk228, uiUnk230, uiUnk238, uiUnk240, uiUnk248;
    uint64_t uiUnk250, uiUnk258, uiUnk260, uiUnk268, uiUnk270, uiUnk278, uiUnk280, uiUnk288, uiUnk290, uiUnk298;
    uint64_t uiUnk2A0, uiUnk2A8, uiUnk2B0, uiUnk2B8, uiUnk2C0, uiUnk2C8;
    uint32_t uiFlags2D0;   // 2d0
    uint32_t uiUnk2D4;
    uint64_t uiUnk2D8;
};

struct CombatMember
{
    ActorHandle hMember;   // 00 (0xd0 bytes)
    uint32_t uiUnk04;
    uint64_t uiUnk08, uiUnk10, uiUnk18, uiUnk20, uiUnk28, uiUnk30, uiUnk38, uiUnk40, uiUnk48, uiUnk50, uiUnk58;
    uint64_t uiUnk60, uiUnk68, uiUnk70, uiUnk78, uiUnk80, uiUnk88, uiUnk90, uiUnk98, uiUnkA0, uiUnkA8, uiUnkB0;
    uint64_t uiUnkB8, uiUnkC0, uiUnkC8;
    // Q14: the handle returned by value, so the lookup takes a copy
    ActorHandle GetMemberHandle() const { return hMember; }
};

struct CombatTarget
{
    ActorHandle hTarget;   // 00 (0x18 bytes)
    uint32_t uiUnk04;
    uint64_t uiUnk08, uiUnk10;
    // Q14: the handle returned by value, so the lookup takes a copy
    ActorHandle GetTargetHandle() const { return hTarget; }
};

class CombatGroup
{
public:
    void CopyTargets(CombatGroup* apGroup);
    bool IsTarget(Actor* apActor) const;
    bool AddMember(Actor* apActor);
    void RemoveTarget(Actor* apActor);
    void RemoveMember(Actor* apActor);

    uint64_t uiUnk00;                    // 00
    BSTArray<CombatMember, BSTArrayHeapAllocator> MemberA;      // 08
    BSTArray<CombatTarget, BSTArrayHeapAllocator> TargetA;      // 20
};

class CombatManager
{
public:
    CombatGroup* CreateCombatGroup();

    uint64_t uiUnk00;          // 00
    void* pGroupArrayVtbl;     // 08
    CombatGroup** ppGroups;    // 10
    uint16_t usMaxGroups;      // 18
    uint16_t usGroupCount;     // 1a
};

class ProcessLists
{
public:
    BSSimpleList<Crime*>* RemoveCrimesForYieldCheck(float afTime);
    BSSimpleList<ActorHandle>* GetAliveActorList();
    void AddtoGlobalCrimeList(Crime* apCrime);
};

class CombatDialogueManager
{
public:
    bool StartDialogue(Actor* apSpeaker, TESObjectREFR* apTarget, int aiType, int aiSubtype, bool abForce, float afDelay) const;
};

class PlayerCharacter : public Actor
{
public:
    unsigned int AttemptYield(bool abArrestYield);

    uint64_t uiUnk2E0, uiUnk2E8, uiUnk2F0, uiUnk2F8;
    uint64_t uiUnk300[0xe6];  // 300..a30
    unsigned int iJailSentence;  // a30
    uint32_t uiUnkA34;
    uint64_t uiUnkA38[0x48];   // a38..c78
    CombatGroup* pCombatGroup;   // c78
    uint64_t uiUnkC80, uiUnkC88, uiUnkC90, uiUnkC98, uiUnkCA0, uiUnkCA8;
    uint32_t uiUnkCB0;
    uint32_t uiUnkCB4;
    float fYieldTimer;           // cb8
    uint32_t uiUnkCBC;
    uint64_t uiUnkCC0[0x27];   // cc0..df8
    uint32_t uiUnkDF8;
    bool bInsideMemoryHUDMode : 1;           // dfc
    bool bXPSyncedWithHUDNotification : 1;
    bool bTravelUseDoor : 1;
    bool bTransporting : 1;
    bool bOverAutoAimTarget : 1;
    bool bShowQuestItemsInInventory : 1;
    bool bHostileDetection : 1;
    bool bEscaping : 1;
    uint8_t ucUnkDFD;
    uint8_t ucUnkDFE;
    bool bTarget3DDistant : 1;               // dff
    bool bPlayerInCombat : 1;
    bool bAttemptedYieldInCurrentCombat : 1;
    bool bCurrentAlchemyIsPoison : 1;
    bool bPositioning : 1;
    bool bCrimeReporting : 1;
    bool bHealthTutorialShown : 1;
    bool bMagickaTutorialShown : 1;
};

template <class Handle> class BSPointerHandleManager;
template <>
class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arspSmartPointerOut)
    {
        if (arHandle.iBits)
        {
            const unsigned int uiEntryIndex = arHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = arHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            arspSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (arspSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
                arspSmartPointerOut = 0;
        }
        else
        {
            arspSmartPointerOut = 0;
        }
        return arspSmartPointerOut != 0;
    }

    // Q14: stand-in for the inlined lookup: true only for a live handle, which leaves the pointer set
    __forceinline static bool LookupSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arspSmartPointerOut)
    {
        if (!arHandle.iBits)
            return false;
        const unsigned int uiEntryIndex = arHandle.iBits & 0x1fffff;
        const unsigned int uiEntryAge = arHandle.iBits & 0x3e00000;
        const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
        arspSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
        if (!rEntry.IsValid(uiEntryAge) || (arspSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
        {
            arspSmartPointerOut = 0;
            return false;
        }
        return true;
    }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorHandleManager;

extern NiPointer<PlayerCharacter> pPlayer;
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;          // ProcessLists::pinstanceS
extern CombatManager* BSTSingletonSDMBase_pinstanceS_CombatManager;         // CombatManager::pinstanceS
extern CombatDialogueManager* BSTSingletonSDMBase_pinstanceS_CombatDialogueManager; // CombatDialogueManager::pinstanceS
extern ObjectRefHandle hPlayer_2;        // the player's reference handle
// Q14: the largest float as a namespace-scope constant (read from memory, not hoisted)
static const float NI_INFINITY = FLT_MAX;

extern SettingT<GameSettingCollection> fCombatYieldTime;
extern SettingT<GameSettingCollection> fCombatYieldRetryTime;

// src: PC_PDB_2019 0x140eb2070
unsigned int PlayerCharacter::AttemptYield(bool abArrestYield)
{
    unsigned int uiYieldCount = 0;
    // Q14: the early tests nested around the body, with a return of their own for the main path
    if (!pPlayer->bEscaping && !(pPlayer->iJailSentence > 0) && fYieldTimer <= 0.0f)
    {
        BSSimpleList<Crime*>* pCrimeList = BSTSingletonSDMBase_pinstanceS_ProcessLists->RemoveCrimesForYieldCheck(fCombatYieldTime.Float());
        if (pCrimeList)
        {
            CombatGroup* pPlayerGroup = pCombatGroup;
            bPlayerInCombat = false;
            CombatGroup* pNewGroup = 0;
            pCombatGroup = 0;
            unsigned int uiPlayerTargetCount = pPlayerGroup ? pPlayerGroup->TargetA.size : 0;
            unsigned int uiAllyCount = 0;
            for (unsigned int i = 0; i < uiPlayerTargetCount; ++i)
            {
                NiPointer<Actor> spplayerMember;
                ActorHandleManager::GetSmartPointer(static_cast<CombatTarget*>(pPlayerGroup->TargetA.data)[i].GetTargetHandle(), spplayerMember);
                if (spplayerMember && spplayerMember != pPlayer && !spplayerMember->IsCommandedActor())
                    ++uiAllyCount;
            }
            if (uiAllyCount)
            {
                pNewGroup = BSTSingletonSDMBase_pinstanceS_CombatManager->CreateCombatGroup();
                pNewGroup->CopyTargets(pPlayerGroup);
            }

            unsigned int uiGroupCount = BSTSingletonSDMBase_pinstanceS_CombatManager->usGroupCount;
            for (unsigned int uiGroup = 0; uiGroup < uiGroupCount; ++uiGroup)
            {
                CombatGroup* pGroup = BSTSingletonSDMBase_pinstanceS_CombatManager->ppGroups[uiGroup];
                if (!pGroup || pGroup == pPlayerGroup || pGroup == pNewGroup || !pGroup->IsTarget(this))
                    continue;

                bool bCanYield = true;
                bool bKeepFighting = false;
                unsigned int uiTargetCount = pGroup->TargetA.size;
                for (unsigned int i = 0; i < uiTargetCount; ++i)
                {
                    NiPointer<Actor> spmember;
                    ActorHandleManager::GetSmartPointer(static_cast<CombatTarget*>(pGroup->TargetA.data)[i].GetTargetHandle(), spmember);
                    if (!spmember)
                        continue;
                    if (spmember->GetShouldAttackActor(this, 0))
                    {
                        bKeepFighting = true;
                        break;
                    }
                    if (bCanYield && uiAllyCount)
                    {
                        for (unsigned int j = 0; j < uiPlayerTargetCount; ++j)
                        {
                            NiPointer<Actor> spplayerMember;
                            ActorHandleManager::GetSmartPointer(static_cast<CombatTarget*>(pPlayerGroup->TargetA.data)[j].GetTargetHandle(), spplayerMember);
                            if (!(spplayerMember && spplayerMember != pPlayer && !spplayerMember->IsCommandedActor()))
                                continue;
                            if (spmember->GetShouldAttackActor(spplayerMember, 0) || spplayerMember->GetShouldAttackActor(spmember, 0))
                            {
                                bCanYield = false;
                                break;
                            }
                        }
                    }
                }
                if (bKeepFighting)
                    continue;

                Actor* pClosest = 0;
                float fClosestDistance = NI_INFINITY;
                float fX = data.Location.x;
                float fY = data.Location.y;
                float fZ = data.Location.z;

                if (pPlayerGroup)
                {
                    for (unsigned int i = 0; i < uiPlayerTargetCount; ++i)
                    {
                        NiPointer<Actor> spplayerMember;
                        ActorHandleManager::GetSmartPointer(static_cast<CombatTarget*>(pPlayerGroup->TargetA.data)[i].GetTargetHandle(), spplayerMember);
                        if (!spplayerMember)
                            continue;
                        if (bCanYield || spplayerMember->IsCommandedActor() || spplayerMember == pPlayer)
                            pGroup->RemoveTarget(spplayerMember);
                        else if (pNewGroup)
                            pNewGroup->AddMember(spplayerMember);
                    }
                }
                else
                {
                    pGroup->RemoveTarget(this);
                }

                for (unsigned int i = 0; i < pGroup->MemberA.size; ++i)
                {
                    NiPointer<Actor> spmember;
                    ActorHandleManager::GetSmartPointer(static_cast<CombatMember*>(pGroup->MemberA.data)[i].GetMemberHandle(), spmember);
                    if (spmember && spmember->IsCommandedActor() && !spmember->IsAngryWithPlayer())
                    {
                        pGroup->RemoveTarget(spmember);
                        --i;
                        spmember->StopCombat();
                    }
                }

                unsigned int i = 0;
                for (size_t uiIdx = 0; i < uiTargetCount; ++i, ++uiIdx)
                {
                    NiPointer<Actor> sptarget;
                    size_t off; if (i == 0) off = uiIdx * 3; else off = uiIdx * 3;
                    if (!ActorHandleManager::LookupSmartPointer(reinterpret_cast<const ActorHandle*>(static_cast<const uint64_t*>(pGroup->TargetA.data) + off)[0], sptarget))
                        continue;
                    ++uiYieldCount;
                    if (pPlayerGroup)
                        pPlayerGroup->RemoveTarget(sptarget);
                    if (bCanYield && pNewGroup)
                        pNewGroup->RemoveTarget(sptarget);

                    float fDeltaX = fX - sptarget->data.Location.x;
                    float fDeltaY = fY - sptarget->data.Location.y;
                    float fDeltaZ = fZ - sptarget->data.Location.z;
                    float fDistance = fDeltaY * fDeltaY + fDeltaX * fDeltaX + fDeltaZ * fDeltaZ;
                    if (!(fDistance >= fClosestDistance))
                    {
                        pClosest = sptarget;
                        fClosestDistance = fDistance;
                    }

                    // Q14: the removal branch written first
                    if (!abArrestYield)
                    {
                        BSSimpleList<Crime*>* pPrevious = 0;
                        BSSimpleList<Crime*>* pNode = pCrimeList;
                        while (pNode && !pNode->IsEmpty())
                        {
                            Crime* pCrime = pNode->m_item;
                            bool bRemoved = false;
                            if (pCrime)
                            {
                                NiPointer<Actor> spcriminal;
                                ActorHandleManager::LookupSmartPointer(pCrime->hCriminal, spcriminal);
                                if (spcriminal == sptarget)
                                {
                                    if (pCrime->pFaction)
                                        pCrime->pFaction->RemoveResistArrestTimeStamp();
                                    delete pCrime;
                                    bRemoved = true;
                                }
                            }
                            if (pCrime && !bRemoved)
                            {
                                pPrevious = pNode;
                                pNode = pNode->m_pkNext;
                            }
                            else if (pPrevious)
                            {
                                pPrevious->Remove(pNode->m_item);
                                pNode = pPrevious->m_pkNext;
                            }
                            else
                            {
                                pNode->RemoveHead();
                            }
                        }
                    }
                    else
                    {
                        for (BSSimpleList<Crime*>* pNode = pCrimeList; pNode; pNode = pNode->m_pkNext)
                        {
                            if (pNode->m_item)
                                sptarget->InitiateAlarm(pNode->m_item, 0, false, 0);
                        }
                    }
                }

                if (pClosest && !abArrestYield)
                    BSTSingletonSDMBase_pinstanceS_CombatDialogueManager->StartDialogue(pClosest, this, 3, 0x30, true, -1.0f);
            }

            for (BSSimpleList<ActorHandle>* pAliveNode = BSTSingletonSDMBase_pinstanceS_ProcessLists->GetAliveActorList(); pAliveNode; pAliveNode = pAliveNode->m_pkNext)
            {
                    NiPointer<Actor> spmember;
                    ActorHandleManager::GetSmartPointer(pAliveNode->m_item, spmember);
                    if (spmember)
                    {
                        TESPackage* pPackage = spmember->GetCurrentPackage();
                        if (pPackage)
                        {
                            bool bEvaluate = true;
                            // Q14: an if/else chain on the package type, not a switch
                            const int iPackageType = pPackage->cPackageType;
                            if (iPackageType == 0x18)
                                static_cast<SpectatorPackage*>(pPackage)->RemoveActorAsThreatSourceOrTarget(*pPlayer);
                            else if (iPackageType == 0x16)
                                static_cast<FleePackage*>(pPackage)->RemoveAvoidedRef(hPlayer_2);
                            else if (iPackageType != 0x0a)
                                bEvaluate = false;
                            if (bEvaluate)
                                spmember->EvaluatePackage(false, false);
                        }
                    }

                    for (BSSimpleList<Crime*>* pNode = pCrimeList; pNode; pNode = pNode->m_pkNext)
                    {
                        Crime* pCrime = pNode->m_item;
                        if (!pCrime)
                            continue;
                        NiPointer<Actor> spcriminal;
                        if (ActorHandleManager::LookupSmartPointer(pCrime->hCriminal, spcriminal))
                        {
                            Actor* pCriminal = spcriminal->cFormType == 0x41 ? static_cast<Actor*>(spcriminal) : 0;
                            if (pCriminal)
                                pCriminal->AddBackCrime(pCrime);
                            else
                                BSTSingletonSDMBase_pinstanceS_ProcessLists->AddtoGlobalCrimeList(pCrime);
                        }
                    }

                    if (pNewGroup)
                    {
                        unsigned int uiNewTargetCount = pNewGroup->TargetA.size;
                        for (unsigned int i = 0; i < uiNewTargetCount; ++i)
                        {
                            NiPointer<Actor> sptarget;
                            if (ActorHandleManager::LookupSmartPointer(static_cast<CombatTarget*>(pNewGroup->TargetA.data)[i].hTarget, sptarget))
                            {
                                sptarget->SetCombatGroup(pNewGroup);
                                pPlayerGroup->RemoveMember(sptarget);
                            }
                        }
                    }
            }

            if (uiYieldCount)
                fYieldTimer = fCombatYieldRetryTime.Float();
            pCombatGroup = pPlayerGroup;
        }
    }
    return uiYieldCount;
}
}   // namespace ns_PlayerCharacter_AttemptYield

// @f4 0x140eb3540  game/ai/PlayerCharacter.cpp:10733
namespace ns_PlayerCharacter_RemovePlayerAction {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};





// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

// The reference a handle names, kept alive while the pointer is held.
inline NiPointer<TESObjectREFR> GetSmartPointer(BSPointerHandle<TESObjectREFR>& arHandle)
{
    NiPointer<TESObjectREFR> spRefr;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arHandle, spRefr);
    return spRefr;
}

// src: PC_PDB_2019 (PLAYER_ACTION; only the count is used here)
enum PLAYER_ACTION
{
    PLAYER_ACTION_COUNT = 15
};

// src: PC_PDB_2019 (PlayerCharacter, 3600 bytes: PlayerActionObjectsA at 0xa64, eMostRecentAction at 0xb18)
class PlayerCharacter
{
public:
    // One recent player action, linked to the one before it (12 bytes; field names assumed).
    struct PlayerActionObject
    {
        float fTimer;                              // 0x00
        BSPointerHandle<TESObjectREFR> hRef;       // 0x04
        PLAYER_ACTION eNext;                       // 0x08
    };

    void RemovePlayerAction(PLAYER_ACTION aeAction, TESObjectREFR* apActObject);

    char cData00[0xa64];
    PlayerActionObject PlayerActionObjectsA[PLAYER_ACTION_COUNT];   // 0xa64
    PLAYER_ACTION eMostRecentAction;                                // 0xb18
};

// Takes the action off the list of recent actions (only when it was done on the given object, if one is given).
// src: PC_PDB_2019 0x140eb3540
void PlayerCharacter::RemovePlayerAction(PLAYER_ACTION aeAction, TESObjectREFR* apActObject)
{
    PLAYER_ACTION ePrev = PLAYER_ACTION_COUNT;
    PLAYER_ACTION eCurrent = eMostRecentAction;
    while (eCurrent < PLAYER_ACTION_COUNT)
    {
        PlayerActionObject& rAction = PlayerActionObjectsA[eCurrent];
        if (eCurrent == aeAction && (!apActObject || apActObject == GetSmartPointer(rAction.hRef)))
        {
            if (eCurrent == eMostRecentAction)
                eMostRecentAction = rAction.eNext;
            else
                PlayerActionObjectsA[ePrev].eNext = rAction.eNext;
            eCurrent = rAction.eNext;
            rAction.fTimer = -1.0f;
            rAction.eNext = static_cast<PLAYER_ACTION>(PLAYER_ACTION_COUNT + 1);
        }
        else
        {
            ePrev = eCurrent;
            eCurrent = rAction.eNext;
        }
    }
}
}   // namespace ns_PlayerCharacter_RemovePlayerAction

// @f4 0x140eb37b0  game/ai/PlayerCharacter.cpp:12024
namespace ns_PlayerCharacter_ClearAutoAim {
template <class T>
struct BSTValueOptional {
    bool operator==(const T& a_value) const { return hasValue && value == a_value; }
    BSTValueOptional& operator=(const T& a_value)
    {
        if (hasValue) {
            value = a_value;
        } else {
            value = a_value;
            hasValue = true;
        }
        return *this;
    }

    T value;
    bool hasValue;
};

class PlayerAutoAimActorEvent;

template <class E>
class BSTValueEventSource {
public:
    void BroadcastEvent();
    __forceinline void SetValue(const uint32_t& a_value)
    {
        BSAutoLock<BSSpinLock> guard(lock);
        const bool changed = !(value == a_value);
        if (changed & changed) {
            value = a_value;
            BroadcastEvent();
        }
    }

    uint64_t unk00;
    BSTValueOptional<uint32_t> value;   // +0x08
    BSSpinLock lock;                    // +0x10
};

class PlayerCharacter {
public:
    void ClearAutoAim();

    uint8_t unk000[0xc50];
    BSTValueEventSource<PlayerAutoAimActorEvent> source;   // +0xc50
};

extern const uint32_t BSUntypedPointerHandle_21_5_hNull;

struct ActorHandle {
    ActorHandle() : bits(BSUntypedPointerHandle_21_5_hNull) {}
    uint32_t bits;
};

// src: PC_PDB_2019 0x140eb37b0
// Sets the auto-aim actor event source's value to the empty handle and broadcasts it when it changed.
void PlayerCharacter::ClearAutoAim()
{
    ActorHandle empty;
    source.SetValue(empty.bits);
}
}   // namespace ns_PlayerCharacter_ClearAutoAim

// @f4 0x140eb4250  game/ai/PlayerCharacter.cpp:12945
namespace ns_PlayerCharacter_GetCrimeGoldValue {

// Holds a read lock for its scope.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : rLock(arLock) { rLock.LockForRead(); }
    ~BSAutoReadLock() { rLock.UnlockRead(); }

    BSReadWriteLock& rLock;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

struct BSTDefaultScatterTable;

// src: PC_PDB_2019 (BSTHashMap over a scatter table: the capacity at 0x0c, the end-of-chain entry at 0x18, the entries at 0x28)
template <class Key, class Value, class Table>
class BSTHashMap
{
public:
    struct Entry
    {
        Key kKey;
        Value kValue;
        Entry* pNext;
    };

    // Copies the key's value to arValue; whether the key is in the map.
    bool GetAt(const Key& arKey, Value& arValue) const
    {
        Entry* pEntry = Find(arKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->kValue;
        return bFound;
    }

    // The entry of the key, or null.
    __forceinline Entry* Find(const Key& arKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, reinterpret_cast<unsigned __int64>(arKey), 0);
        Entry* pFound = 0;
        if (pEntries)
        {
            Entry* pEntry = &pEntries[uiCRC & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == arKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    char cData00[0x0c];
    unsigned int uiCapacity;   // 0x0c
    char cData10[0x08];
    Entry* pSentinel;          // 0x18
    char cData20[0x08];
    Entry* pEntries;           // 0x28
};

class TESFaction;

// src: PC_PDB_2019 (PlayerCharacter: the crime gold by faction at 0x638)
class PlayerCharacter
{
public:
    // A faction's crime gold (names assumed).
    struct CrimeGoldStruct
    {
        CrimeGoldStruct() : iNonViolentCur(0), iViolentCur(0) {}

        // The bounty now: both kinds, each counted only when positive.
        unsigned int GetTotal() const
        {
            unsigned int uiNonViolent = 0;
            if (iNonViolentCur > 0)
                uiNonViolent = iNonViolentCur;
            unsigned int uiViolent = 0;
            if (iViolentCur > 0)
                uiViolent = iViolentCur;
            return uiNonViolent + uiViolent;
        }

        int iNonViolentCur;      // 0x00
        int iViolentCur;         // 0x04
        int iNonViolentInfamy;   // 0x08
        int iViolentInfamy;      // 0x0c
    };

    virtual unsigned int GetCrimeGoldValue(const TESFaction* apFaction) const;

    char cData008[0x638 - 0x08];
    BSTHashMap<const TESFaction*, CrimeGoldStruct, BSTDefaultScatterTable> CrimeGoldMap;   // 0x638
};

extern BSReadWriteLock CrimeGoldMapLock;   // the crime gold lock

// The faction's crime gold: the non-violent plus the violent bounty, each counted only when positive.
// src: PC_PDB_2019 0x140eb4250
unsigned int PlayerCharacter::GetCrimeGoldValue(const TESFaction* apFaction) const
{
    unsigned int uiGold = 0;
    if (apFaction)
    {
        BSAutoReadLock kLock(CrimeGoldMapLock);
        CrimeGoldStruct pgoldstruct;
        CrimeGoldMap.GetAt(apFaction, pgoldstruct);
        uiGold = pgoldstruct.GetTotal();
    }
    return uiGold;
}
}   // namespace ns_PlayerCharacter_GetCrimeGoldValue

// @f4 0x140eb44f0  game/ai/PlayerCharacter.cpp:12894
namespace ns_PlayerCharacter_GetTotalAccumulatedCrimeGold {

// Holds a read lock for its scope.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : rLock(arLock) { rLock.LockForRead(); }
    ~BSAutoReadLock() { rLock.UnlockRead(); }

    BSReadWriteLock& rLock;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

class TESFaction;

// src: PC_PDB_2019 (Crime::CrimeGoldStruct: the gold owed for each kind of crime; names assumed)
struct CrimeGoldStruct
{
    CrimeGoldStruct() : uiNonViolentCur(0), uiViolentCur(0) {}

    unsigned int uiNonViolentInfamy;   // 0x00
    unsigned int uiViolentInfamy;      // 0x04
    unsigned int uiNonViolentCur;      // 0x08
    unsigned int uiViolentCur;         // 0x0c
};

// src: PC_PDB_2019 (BSTHashMap<const TESFaction*, CrimeGoldStruct>: its capacity at 0x0c, the end marker at 0x18, the entries at 0x28)
class CrimeGoldMap
{
public:
    struct Entry
    {
        const TESFaction* pKey;   // 0x00
        CrimeGoldStruct kValue;   // 0x08
        Entry* pNext;             // 0x18
    };

    // Copies the faction's value out; false when the faction has none.
    bool GetAt(const TESFaction* apKey, CrimeGoldStruct& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(apKey), 0);
        const Entry* pEntry = Find(apKey, uiHash);
        const bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->kValue;
        return bFound;
    }

private:
    const Entry* Find(const TESFaction* apKey, unsigned int auiHash) const
    {
        const Entry* pFound = 0;
        if (pEntries)
        {
            const Entry* pEntry = &pEntries[auiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->pKey == apKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pEndMarker);
            }
        }
        return pFound;
    }

    char cData00[0x0c];
    unsigned int uiCapacity;   // 0x0c
    char cData10[0x18 - 0x10];
    Entry* pEndMarker;         // 0x18
    char cData20[0x28 - 0x20];
    Entry* pEntries;           // 0x28
};

extern BSReadWriteLock CrimeGoldMapLock;   // the lock of the player's crime gold

// src: PC_PDB_2019 (PlayerCharacter: the crime gold by faction at 0x638)
class PlayerCharacter
{
public:
    unsigned int GetTotalAccumulatedCrimeGold(const TESFaction* apFaction) const;

    char cData00[0x638];
    CrimeGoldMap kCrimeGold;   // 0x638
};

// The gold the player owes the faction for both kinds of crime.
// src: PC_PDB_2019 0x140eb44f0
unsigned int PlayerCharacter::GetTotalAccumulatedCrimeGold(const TESFaction* apFaction) const
{
    unsigned int uiTotal = 0;
    if (apFaction)
    {
        BSAutoReadLock kLock(CrimeGoldMapLock);
        CrimeGoldStruct pgoldstruct;
        kCrimeGold.GetAt(apFaction, pgoldstruct);
        uiTotal = pgoldstruct.uiNonViolentCur + pgoldstruct.uiViolentCur;
    }
    return uiTotal;
}
}   // namespace ns_PlayerCharacter_GetTotalAccumulatedCrimeGold

// @f4 0x140eb4bd0  game/ai/PlayerCharacter.cpp:12768
namespace ns_PlayerCharacter_ClearAllCrimeGold {
// PlayerCharacter::ClearAllCrimeGold (0x140eb4bd0): wipes the player's current bounty with a faction and reports it.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    template <class> friend class BSTScatterTableKernel;

    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

private:
    void Rehash();

protected:
    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    entry_type* GetNewEntry(entry_type* apEntries);

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor);

    __forceinline void SetAt(const key_type& akKey, const value_type& akValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, akKey, akValue, kFunctor))
            this->Rehash();
    }
};

// Stores the value under the key; false when the table must grow first.
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pBucket = &apEntries[auiHash & (this->uiCapacity - 1)];
    if (!pBucket->pNext)
    {
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
        pBucket->pNext = this->pSentinel;
        --this->uiFree;
        return true;
    }
    entry_type* pEntry = pBucket;
    do
    {
        if (pEntry->kKey == akKey)
        {
            pEntry->kValue = akValue;
            return true;
        }
        pEntry = pEntry->pNext;
    } while (pEntry != this->pSentinel);

    entry_type* pFree = GetNewEntry(apEntries);
    if (!pFree)
        return false;
    entry_type* pHome = &apEntries[typename Traits::hash_policy()(pBucket->kKey) & (this->uiCapacity - 1)];
    if (pBucket == pHome)
    {
        pFree->kKey = akKey;
        pFree->kValue = akValue;
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
    }
    else
    {
        entry_type* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
        pPrev->pNext = pFree;
        pBucket->pNext = this->pSentinel;
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
    }
    return true;
}

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
};


class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};


// A faction's bounty on the player: the gold owed now, and the infamy that stays.
struct CrimeGoldStruct
{
    CrimeGoldStruct() : uiNonViolentCur(0), uiViolentCur(0), uiNonViolentInfamy(0), uiViolentInfamy(0) {}

    unsigned int uiNonViolentCur;       // 00
    unsigned int uiViolentCur;          // 04
    unsigned int uiNonViolentInfamy;    // 08
    unsigned int uiViolentInfamy;       // 0c
};

template <class Event>
class BSTEventSource
{
public:
    void Notify(const Event& arEvent);
};

namespace Bounty
{
    struct Event
    {
        const TESFaction* pFaction;     // 00
        unsigned int uiNewBounty;       // 08
        unsigned int uiOldBounty;       // 0c
    };
}

BSTEventSource<Bounty::Event>* Bounty_QEventSource();    // the bounty event source

// the lock over the crime gold tables
extern BSReadWriteLock CrimeGoldMapLock;

class PlayerCharacter
{
public:
    virtual void ClearAllCrimeGold(TESFaction* apFaction);

    char cPad008[0x630];
    BSTHashMap<const TESFaction*, CrimeGoldStruct> CrimeGoldMap;     // 638
};

// src: PC_PDB_2019 0x140eb4bd0
void PlayerCharacter::ClearAllCrimeGold(TESFaction* apFaction)
{
    unsigned int uiOldBounty;
    {
        CrimeGoldStruct pgoldstruct;
        BSAutoWriteLock kLock(&CrimeGoldMapLock);
        CrimeGoldMap.GetValue(apFaction, pgoldstruct);
        uiOldBounty = pgoldstruct.uiViolentCur + pgoldstruct.uiNonViolentCur;
        pgoldstruct.uiNonViolentCur = 0;
        pgoldstruct.uiViolentCur = 0;
        CrimeGoldMap.SetAt(apFaction, pgoldstruct);
    }
    {
        Bounty::Event kEvent = { apFaction, 0, uiOldBounty };
        Bounty_QEventSource()->Notify(kEvent);
    }
}
}   // namespace ns_PlayerCharacter_ClearAllCrimeGold

// @f4 0x140eb5240  game/ai/PlayerCharacter.cpp:13143
namespace ns_PlayerCharacter_GoToInteriorPrison {
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() {
    if (((unsigned)_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
      DeleteThis();
  }
  volatile long uiRefCount;
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned iBits;
};


struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef T ObjectType;
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > HandleType;
  static bool GetSmartPointer(const HandleType &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const HandleType &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

template <class Interface>
class BSPointerHandleSmartPointer
    : public NiPointer<typename Interface::ObjectType> {
public:
  BSPointerHandleSmartPointer(typename Interface::HandleType aHandle) throw() {
    Interface::GetSmartPointer(aHandle, *this);
  }
};

class TESObjectCELL;
class Actor;
class TESWorldSpace;
class ProcessLists;
class TES;
class TESForm {
public:
  virtual ~TESForm();
  virtual void GetFormComponentType();
  virtual void InitializeDataComponent();
  virtual void ClearDataComponent();
  virtual void InitComponent();
  virtual void Virtual005();
  virtual void Virtual006();
  virtual void InitializeData();
  virtual void ClearData();
  virtual void Load();
  virtual void LoadPartial();
  virtual void LoadEdit();
  virtual void CreateDuplicateForm();
  virtual void AddChange();
  virtual void RemoveChange();
  virtual void FindInFileFast();
  virtual void CheckSaveGame();
  virtual void SaveGame();
  virtual void LoadGame();
  virtual void InitLoadGame();
  virtual void FinishLoadGame();
  virtual void Revert();
  virtual void InitItemImpl();
  virtual void GetRevertFile();
  virtual void GetDescriptionOwnerFile();
  virtual void GetSavedFormType();
  virtual void GetFormDetailedString();
  virtual void GetKnown();
  virtual void GetRandomAnim();
  virtual void GetPlayable();
  virtual void IsHeadingMarker();
  virtual void IsHeadtrackMarker();
  virtual void GetDangerous();
  virtual void QHasCurrents();
  virtual void GetObstacle();
  virtual void QIsLODLandObject();
  virtual void GetOnLocalMap();
  virtual void GetMustUpdate();
  virtual void SetOnLocalMap();
  virtual void GetIgnoredBySandbox();
  virtual void SetDelete();
  virtual void SetAltered();
  virtual void SaveObjectBound();
  virtual void LoadObjectBound();
  virtual void SavePreviewTransform();
  virtual void LoadPreviewTransform();
  virtual void IsBoundObject();
  virtual void IsObject();
  virtual void IsMagicItem();
  virtual void IsWater();
  virtual void Virtual050();
  virtual void Virtual051();
  virtual void GetRefCount();
  virtual void GetTextForParsedSubTag();
  virtual void Copy();
  virtual void BelongsInGroup();
  virtual void CreateGroupData();
  virtual void GetFormEditorIDLength();
  virtual void GetFormEditorID();
  virtual void SetFormEditorID();
  virtual void IsParentForm();
  virtual void IsParentFormTree();
  virtual void IsFormTypeChild();
  virtual void LoopingActivate();
  virtual void Activate();
  virtual void SetFormID();
  virtual void GetObjectTypeName();
  virtual void QAvailableInGame();
  virtual void GetObjectTemplate();
  virtual void GetPreviewTransform();
  virtual void GetSoundTagComponent();
  virtual void GetFilledSlots();
  virtual void GetFilledSlotsImpl();
  virtual void GetDesirability();
  virtual void Predestroy();
  virtual void PreModelLoaderQueueing();
  virtual void Virtual076();
  virtual void Virtual077();
  virtual void IsTalking();
  virtual void ForceEditorLocation();
  virtual void Update3DPosition();
  virtual void UpdateSoundCallBack();
  virtual void SetDialoguewithPlayer();
  virtual void AddDynamicIdleCRC();
  virtual void GetPreviousDynamicIdleCRCS();
  virtual void GetFullLODRef();
  virtual void SetFullLODRef();
  virtual void GetSequencer();
  virtual void QCanUpdateSync();
  virtual void GetAllowPromoteToPersistent();
  virtual void DoesFloat();
  virtual void CheckForCurrentAliasPackage();
  virtual void GetCurrentScene();
  virtual void SetCurrentScene();
  virtual void UpdateInDialogue();
  virtual void GetExclusiveBranch();
  virtual void SetExclusiveBranch();
  virtual void StopCurrentDialogue();
  virtual void FadeCurrentDialogue();
  virtual void PauseCurrentDialogue();
  virtual void ResumeCurrentDialogue();
  virtual void SetActorCause();
  virtual void GetActorCause();
  virtual void GetActorWidthOrRefDiameter();
  virtual void GetActorHeightOrRefBound();
  virtual void GetStartingAngle();
  virtual void GetStartingLocation();
  virtual void SetStartingPosition();
  virtual void UpdateRefLight();
  virtual void RemoveItem();
  virtual void AddWornOutfitImpl();
  virtual void AddWornItem();
  virtual void Virtual112();
  virtual void Virtual113();
  virtual void SetEquipStateLocked();
  virtual void SendContainerChangedEvent();
  virtual void UnequipArmorFromSlot();
  virtual void RemoveAllObjectsWorn();
  virtual void PostRemoveWornObject();
  virtual void Set3DUpdateFlag();
  virtual void ClearAll3DUpdateFlags();
  virtual void AdjustItemWeight();
  virtual void AddObjecttoContainer();
  virtual void GetLookingAtLocation();
  virtual void GetMagicCaster();
  virtual void GetMagicTarget();
  virtual void IsChild();
  virtual void GetTemplateActorBase();
  virtual void SetTemplateActorBase();
  virtual void GetFaceNodeSkinned();
  virtual void GetFaceNode();
  virtual void ClampToGround();
  virtual void DetachHavok();
  virtual void InitHavok();
  virtual void Load3D();
  virtual void Release3DRelatedData();
  virtual void Set3D();
  virtual void ShouldBackgroundClone();
  virtual void IsReadyForAttach();
  virtual void Virtual139();
  virtual void Virtual140();
  virtual void GetFullyLoaded3D();
  virtual void Is3rdPersonVisible();
  virtual void PopulateGraphProjectsToLoad();
  virtual void GetTESModel();
  virtual void GetVisualsRace();
  virtual void GetPhysicsTransform();
  virtual void GetBoundMin();
  virtual void GetBoundMax();
  virtual void GetBehaviorRootNameOverrides();
  virtual void GetBehaviorRootNameReplacement();
  virtual void GetBehaviorRootData();
  virtual void OnHeadInitialized();
  virtual void InitNonNPCAnimation();
  virtual void CheckAndFixSkinAndBoneOrder();
  virtual void ModifyAnimationUpdateData();
  virtual void ShouldSaveAnimationOnUnloading();
  virtual void ShouldSaveAnimationOnSaving();
  virtual void ShouldPerformRevert();
  virtual void UpdateAnimation();
  virtual void CollectPickNodes();
  virtual void Virtual161();
  virtual void Virtual162();
  virtual void GetCurrentBiped();
  virtual void SetBiped();
  virtual void AttachWeapon();
  virtual void RemoveWeapon();
  virtual void CreateInventoryList();
  virtual void DestroyInventoryList();
  virtual void SetRunsInLow();
  virtual void SetObjectReference();
  virtual void MoveHavok();
  virtual void GetLinearVelocity();
  virtual void ApplyMovementDelta();
  virtual void SetActionComplete();
  virtual void SetMovementComplete();
  virtual void Disable();
  virtual void ResetInventory();
  virtual void GetCurrent3D();
  virtual void Virtual179();
  virtual void Virtual180();
  virtual void Virtual181();
  virtual void Virtual182();
  virtual void OnAddCellPerformQueueReference();
  virtual void DoMoveToHigh();
  virtual void TryMoveToMiddleLow();
  virtual void TryChangeSkyCellActorsProcessLevel();
  virtual void SetDisplayGeometry();
  virtual void TryUpdateActorLastSeenTime();
  virtual void SaveGameTest();
  virtual void GetSaveParentCell();
  virtual void SetParentCell();
  virtual void IsDead();
  virtual void ProcessInWater();
  virtual void ApplyCurrent();
  virtual void GetDecalGroup();
  virtual void InitDefaultWornImpl();
  virtual void HasKeywordHelper();
  virtual void PlayPickUpSound();
  virtual void GetHeading();
  virtual void SetAvoidanceDisabled();
  virtual void DrawWeaponMagicHands();
  virtual void SetPosition();
  virtual void KillDying();
  virtual void Resurrect();
  virtual void PutActorInChairBedQuick();
  virtual void PutActorOnMountQuick();
  virtual void Update();
  virtual void UpdateNoAI();
  virtual void UpdateMotionDrivenState();
  virtual void UpdateCharacterControllerSimulationSettings();
  virtual void PotentiallyFixRagdollState();
  virtual void UpdateNonRenderSafe();
  virtual void ShouldHandleEquipNow();
  virtual void SetCrimeGoldValue();
  virtual void ModCrimeGoldValue();
  virtual void RemoveCrimeGoldValue();
  virtual void GetCrimeGoldValue();
  virtual void GoToPrison();
  virtual void ServePrisonTime();
  virtual void PayFine();
  virtual void GetCurrentEyeLevel();
  virtual void SetInDialoguewithPlayer();
  virtual void GetCannibal();
  virtual void SetCannibal();
  virtual void GetVampireFeed();
  virtual void SetVampireFeed();
  virtual void InitiateVampireFeedPackage();
  virtual void InitiateCannibalPackage();
  virtual void GetEyeHeading();
  virtual void GetEyeAngles();
  virtual void GetEyeVector();
  virtual void SetRefraction();
  virtual void GetAcrobatics();
  virtual void Get3DUpdateFlag();
  virtual void DropObject();
  virtual void PickUpObject();
  virtual void AttachArrow();
  virtual void DetachArrow();
  virtual void ReloadWeapon();
  virtual void UseAmmo();
  virtual void CalculateCachedOwnerIsInCombatantFaction();
  virtual void GetCombatGroup();
  virtual void SetCombatGroup();
  virtual void CheckValidTarget();
  virtual void InitiateDialogue();
  virtual void EndDialogue();
  virtual void SetUpTalkingActivatorActor();
  virtual void InitiateFlee();
  virtual void InitiateGetUpPackage();
  virtual void PutCreatedPackage();
  virtual void UpdateAlpha();
  virtual void SetAlpha();
  virtual void GetAlpha();
  virtual void IsInCombat();
  virtual void UpdateCombat();
  virtual void StopCombat();
  virtual void GetUsesAttackPercents();
  virtual void GetPowerAttackPercent();
  virtual void WeaponSwingCallBack();
  virtual void SetActorStartingPosition();
  virtual void SetLifeState();
  virtual void HasBeenAttacked();
  virtual void SetBeenAttacked();
  virtual void UseSkill();
  virtual void IsAtPoint();
  virtual void IsInFaction();
  virtual void HasPerkEntries();
  virtual void ForEachPerkEntry();
  virtual void ApplyPerksFromBase();
  virtual void StartPowerAttackCoolDown();
  virtual void IsPowerAttackCoolingDown();
  virtual void HandleHealthDamage();
  virtual void QSpeakingDone();
  virtual void SetSpeakingDone();
  virtual void CalculateLOSLocation();
  virtual void CreateMovementController();
  virtual void ShouldPivotToFaceCamera();
  virtual void GetSpeakingAnimArchType();
  virtual void KillImpl();
  virtual void DoReparentWeapon();
  virtual void DrinkPotion();
  virtual void CheckCast();
  virtual void CheckTempModifiers();
  virtual void SetLastRiddenMount();
  virtual BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetMountHandle();
  char pad08[0x18];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char pad30[0xe0 - 0x30];
};
class DoorTeleportData {
public:
  const NiPoint3 &GetTeleportPosition() throw();
  const NiPoint3 &GetTeleportRotation() throw();
  TESWorldSpace *GetTeleportWorldSpace() throw();
  TESObjectCELL *GetTeleportCell() throw();
  char pad00[8];
  BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > linkedDoor;
};
extern DoorTeleportData *TESObjectREFR_GetTeleport(const TESObjectREFR *self) throw();  // TESObjectREFR::GetTeleport

class TESFaction {
public:
  char pad00[0x60];
  TESObjectREFR *pInteriorJailMarker;
};

class TESObjectCELL {
public:
  char pad00[0x40];
  unsigned short usCellFlags;
  char pad42[2];
  char cCellState;
  bool IsInterior() const { return (usCellFlags & 1) != 0; }
  void SetDetachTime(unsigned aiTime, bool abForce) throw();
  void HandleExpiredReferences() throw();
};
extern unsigned TESObjectCELL_GetDetachTime(TESObjectCELL *self) throw();  // TESObjectCELL::GetDetachTime

class ProcessLists {
public:
  void MoveActorsToJailMarker(TESObjectREFR *apDoor, TESObjectREFR *apMarkercheck, bool abSetWaiting) throw();
};
extern ProcessLists *BSTSingletonSDMBase_pinstanceS_ProcessLists;
class TES {
public:
  bool IsCellLoaded(TESObjectCELL *apCell, bool abIgnorebuffered) throw();
};
extern TES *tes_2;

enum INTERACTION_EXIT { INTERACTION_EXIT_2 = 2 };
class Actor : public TESObjectREFR {
public:
  bool IsOnMount() const throw();
  bool Dismount(INTERACTION_EXIT aeExitType) throw();
  bool PlaceMountAtClosestMountMarker(Actor *apMount) throw();
};

class PLAYER_TARGET_LOC {
public:
  TESWorldSpace *world;
  TESObjectCELL *interior;
  DoorTeleportData *transitionTel;
  NiPoint3 location;
  NiPoint3 angle;
  char pad30[0x54 - 0x30];
  bool resetWeather;
  bool allowAutoSave;
  bool preventLoadMenu;
  bool skyTransition;
  bool isValid;
private:
  friend class PlayerCharacter;
  void Reset() throw();
};

typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefManager;

class PlayerCharacter : public Actor {
public:
  char padE0[0x8e8 - 0xe0];
  PLAYER_TARGET_LOC kQueuedTargetLoc;
  char pad948[0xa28 - 0x948];
  TESFaction *pCurrentPrisonFaction;
  char padA30[0xdfc - 0xa30];
  unsigned char ucFlagsDFC;
  char padDFD[3];
  unsigned char ucFlagsE00;
  void GoToInteriorPrison();
};

// src: PC_PDB_2019 0x140eb5240
void PlayerCharacter::GoToInteriorPrison() {
  ucFlagsDFC |= 8;
  TESFaction *pfaction = pCurrentPrisonFaction;
  if (pfaction) {
    TESObjectREFR *pjailMarker = pfaction->pInteriorJailMarker;
    if (pjailMarker) {
      DoorTeleportData *pteleport = TESObjectREFR_GetTeleport(pjailMarker);
      BSPointerHandleSmartPointer<RefManager> spinsideprison(pteleport->linkedDoor);
      BSTSingletonSDMBase_pinstanceS_ProcessLists->MoveActorsToJailMarker(pjailMarker, 0, true);
      if (IsOnMount())
        Dismount(INTERACTION_EXIT_2);
      NiPointer<Actor> spmount;
      ActorManager::GetSmartPointer(GetMountHandle(), spmount);
      if (spmount)
        PlaceMountAtClosestMountMarker(spmount);
      kQueuedTargetLoc.Reset();
      kQueuedTargetLoc.location = pteleport->GetTeleportPosition();
      kQueuedTargetLoc.angle.z = pteleport->GetTeleportRotation().z;
      kQueuedTargetLoc.angle.x = pteleport->GetTeleportRotation().x;
      kQueuedTargetLoc.resetWeather = true;
      kQueuedTargetLoc.world = pteleport->GetTeleportWorldSpace();
      TESObjectCELL *pcell = pteleport->GetTeleportCell();
      if (pcell && pcell->IsInterior()) {
        if (TESObjectCELL_GetDetachTime(pcell) || pcell->cCellState == 8) {
          pcell->SetDetachTime(0xffffffff, false);
          if (tes_2->IsCellLoaded(pcell, false))
            pcell->HandleExpiredReferences();
        }
        kQueuedTargetLoc.interior = pcell;
      }
      kQueuedTargetLoc.isValid = true;
    }
  }
  ucFlagsDFC &= ~8;
  ucFlagsE00 &= ~2;
}
}   // namespace ns_PlayerCharacter_GoToInteriorPrison

// @f4 0x140eb6050  game/ai/PlayerCharacter.cpp:4264
namespace ns_PlayerCharacter_SayCommand {
// src: PC_PDB_2019 0x140eb6050 (function name)
// src: PDB 1.10.155 (class, struct, member, enumeration and layout of the stand-in types; untouched ranges are gaps named by their offset)

// src: PDB 1.10.155 (enumeration COMMAND_TYPE)
enum COMMAND_TYPE
{
    COMMAND_NONE = 0,
    COMMAND_CALL = 1,
    COMMAND_FOLLOW = 2,
    COMMAND_MOVE = 3,
    COMMAND_ATTACK = 4,
    COMMAND_INSPECT = 5,
    COMMAND_RETRIEVE = 6,
    COMMAND_STAY = 7,
    COMMAND_RELEASE = 8,
    COMMAND_HEAL = 9,
    COMMAND_ASSIGN = 10,
    COMMAND_RIDE = 11,
    COMMAND_ENTER = 12,
    COMMAND_COUNT = 13
};

// src: PDB 1.10.155 (enumeration DIALOGUE_TYPE)
enum DIALOGUE_TYPE
{
    DT_COMMANDDIALOGUE = 1,
    DT_FAVORS = 4
};

// src: PDB 1.10.155 (enumeration DIALOGUE_SUBTYPE)
enum DIALOGUE_SUBTYPE
{
    DST_COMMANDDIALOGUE_CALL = 4,
    DST_COMMANDDIALOGUE_FOLLOW = 5,
    DST_COMMANDDIALOGUE_MOVE = 6,
    DST_COMMANDDIALOGUE_ATTACK = 7,
    DST_COMMANDDIALOGUE_INSPECT = 8,
    DST_COMMANDDIALOGUE_RETRIEVE = 9,
    DST_COMMANDDIALOGUE_STAY = 10,
    DST_COMMANDDIALOGUE_RELEASE = 11,
    DST_COMMANDDIALOGUE_HEAL = 14,
    DST_COMMANDDIALOGUE_ASSIGN = 15,
    DST_COMMANDDIALOGUE_ENTER = 16,
    DST_FAVOR_AGREE = 19,
    DST_FAVOR_REFUSE = 20
};

// src: PDB 1.10.155 (enumeration OBJECT_ACTION)
enum OBJECT_ACTION
{
    OBJECT_ACTION_USE_DEFAULT = 1,
    OBJECT_ACTION_ACTIVATE = 2,
    OBJECT_ACTION_OPEN = 4,
    OBJECT_ACTION_OPEN_BY_DEFAULT = 8
};

// src: PDB 1.10.155 (enumeration COMMAND_REFUSAL_TYPE)
enum COMMAND_REFUSAL_TYPE
{
    COMMAND_REFUSAL_NONE = 0,
    COMMAND_REFUSAL_ANY = 1,
    COMMAND_REFUSAL_IMPOSSIBLE = 2,
    COMMAND_REFUSAL_MORAL = 3,
    COMMAND_REFUSAL_COUNT = 4
};

class Actor;
struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent
{
    struct Event;
}
namespace ActorValueEvents
{
    struct ActorValueChangedEvent;
}

// src: PDB 1.10.155 (base over the shared NiRefObject, IncRefCount, DecRefCount and QHandleEntryIndex): the low ten bits
// of the count are the references, the bits from eleven up the object's handle entry; a private stand-in because the
// shared header declares no QHandleEntryIndex
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};

// src: PDB 1.10.155 (member, the default, pointer and copy constructors, the destructor, the assignment from a pointer, the
// dereference, getPtr, the comparison with a pointer and the conversion, Acquire and Release)
template <class TObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(TObject* apObject) : m_pObject(apObject) { Acquire(apObject); }
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(TObject* apObject)
    {
        if (m_pObject != apObject)
        {
            TObject* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }

    operator TObject*() const { return m_pObject; }
    TObject* operator->() const { return m_pObject; }
    TObject* getPtr() const { return m_pObject; }
    bool operator!=(TObject* pObject) const { return m_pObject != pObject; }

protected:
    TObject* Acquire(TObject* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(TObject* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    TObject* m_pObject;
};

// src: PDB 1.10.155 (the class template: its member, IsBitwiseNull, QIndex and QAge)
template <int iIndexBits, int iAgeBits>
class BSUntypedPointerHandle
{
public:
    bool IsBitwiseNull() const { return iBits == 0; }
    unsigned int QIndex() const { return iBits & ((1 << iIndexBits) - 1); }
    unsigned int QAge() const { return iBits & (((1 << iAgeBits) - 1) << iIndexBits); }

    unsigned int iBits;
};

// src: PDB 1.10.155 (the class template, its nested class Entry: the members, IsValid, QAge and IsInUse)
template <class TUntyped>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PDB 1.10.155 (the class template, the copy constructor)
template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& ahThat) : Handle(ahThat) {}
    BSPointerHandle& operator=(unsigned int aiBits)
    {
        this->iBits = aiBits;
        return *this;
    }
};

// src: PDB 1.10.155 (the interface: GetSmartPointer and its parameters); GetSmartPointer as the engine's header
// defines it, with the body of the game's own copy of this instance: the handle's entry gives the object,
// kept only while the entry is in use, of the handle's age, and still names that entry
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            const unsigned int uiEntryIndex = aHandle.QIndex();
            const unsigned int uiEntryAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(rentry.spPointer.getPtr());
            if (!rentry.IsValid(uiEntryAge) || spSmartPointerOut->QHandleEntryIndex() != uiEntryIndex)
            {
                aHandle = 0;
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (class: the destructor slot, virtual slots 1 to 73 by their vtable offsets, CheckInGameFormFlags and its
// parameter, the members, the size, 0x20; a private stand-in because the shared TESForm header declares no CheckInGameFormFlags)
class TESForm
{
public:
    virtual ~TESForm();
    virtual void unknownVirtual008();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void unknown028();
    virtual void unknown030();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void unknown190();
    virtual void unknown198();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();

    bool CheckInGameFormFlags(unsigned short ausFlags) const { return (sInGameFormFlags & ausFlags) != 0; }

    unsigned char unknown008[0x8];
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
    unsigned char unknown01b[0x5];
};

// src: PDB 1.10.155 (class template BSTOptional: the members AlignedBuffer and hasValue, QBuffer, QValue and QHasValue)
template <class T>
class BSTOptional
{
public:
    BSTOptional() : hasValue(false) {}

    bool IsEqualValue(const T& arValue) const;
    void SetValue(const T& arValue);
    bool SetValueIfDifferent(const T& arValue);
    T& QValue() { return *QBuffer(); }
    const T& QValue() const { return *static_cast<const T*>(QBuffer()); }
    bool QHasValue() const { return hasValue; }

    typename std::aligned_storage<sizeof(T), __alignof(T)>::type AlignedBuffer;
    bool hasValue;

private:
    void* QBuffer() { return &AlignedBuffer; }
    const void* QBuffer() const { return &AlignedBuffer; }
    void Create(const T& arValue);
};

class PlayerCommandTypeEvent;

// src: PDB 1.10.155 (class BSTValueEventSource: base, OptionalValue and DataLock, SetValueIfDifferent, SetValue, QValue, QHasValue, ClearValue, ClearValueIfHasValue, BroadcastEvent and QDataLock)
template <class TEvent>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<TEvent> >
{
public:
    bool SetValueIfDifferent(const COMMAND_TYPE& arValue);
    void SetValue(const COMMAND_TYPE& arValue);
    const COMMAND_TYPE& QValue() const { return OptionalValue.QValue(); }
    bool QHasValue() const;
    void ClearValue();
    void ClearValueIfHasValue();
    void BroadcastEvent();
    BSSpinLock& QDataLock() const;

    BSTOptional<COMMAND_TYPE> OptionalValue;
    BSSpinLock DataLock;
};

class AIProcess;

// src: PDB 1.10.155 (class: the bases up to 0xb8 in the PDB's order, virtual slots 74 to 97 (the GetEditorLocation overload pair in
// descending slot order), CalculateWouldDoFavor, SetAction and SetActionRef with their parameters, the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner,
    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual bool GetEditorLocation(NiPoint3&, NiPoint3&, TESForm*&, TESForm*);
    virtual BGSLocation* GetEditorLocation() const;
    virtual bool IsTalking() const;
    virtual void ForceEditorLocation(BGSLocation*);
    virtual void Update3DPosition(bool);
    virtual void UpdateSoundCallBack(bool);
    virtual bool SetDialoguewithPlayer(bool, bool, TESTopicInfo*);
    virtual void AddDynamicIdleCRC(unsigned int);
    virtual void GetPreviousDynamicIdleCRCS(unsigned int*, unsigned int) const;
    virtual bool GetFullLODRef() const;
    virtual void SetFullLODRef(bool);
    virtual BGSAnimationSequencer* GetSequencer() const;
    virtual bool QCanUpdateSync() const;
    virtual bool GetAllowPromoteToPersistent() const;
    virtual bool DoesFloat() const;
    virtual TESPackage* CheckForCurrentAliasPackage();
    virtual BGSScene* GetCurrentScene() const;
    virtual void SetCurrentScene(BGSScene*);
    virtual bool UpdateInDialogue(DialogueResponse*, bool);
    virtual BGSDialogueBranch* GetExclusiveBranch() const;
    virtual void SetExclusiveBranch(BGSDialogueBranch*);
    virtual void StopCurrentDialogue(bool abForce);

    COMMAND_REFUSAL_TYPE CalculateWouldDoFavor(Actor* apActor);
    void SetAction(OBJECT_ACTION type);
    void SetActionRef(TESObjectREFR* apRefIn);

    unsigned char GetRevertFile[0x110 - 0xb8];
};

// src: PDB 1.10.155 (class AIProcess: ProcessGreet and its parameters, the size, 0xe8; a private stand-in because the shared
// AIProcess header declares no methods)
class AIProcess
{
public:
    bool ProcessGreet(Actor* apActor, DIALOGUE_TYPE aeType, DIALOGUE_SUBTYPE aeSubtype, TESObjectREFR* apTarget, BGSDialogueBranch* apBranch, bool abForceSub, bool abStop, bool abQue, bool abSayCallBack);
    // AIProcess::SetDoingCommand (src: PDB 1.10.155): the shared map names another function at this address
    void SetDoingCommand(bool bDoingCommand);
    // AIProcess::IsDoingCommand (src: PDB 1.10.155): the shared map names another function at this address
    bool IsDoingCommand() const;

    unsigned char unknown000[0xe8];
};

// src: PDB 1.10.155 (base, the member pCurrentProcess at its offset, InitiateFavorPackage and its parameters, the size, 0x490)
class Actor : public TESObjectREFR
{
public:
    void InitiateFavorPackage(TESObjectREFR* apRef, COMMAND_TYPE aeType);

    unsigned char GetObstacle[0x300 - 0x110];
    AIProcess* pCurrentProcess;
    unsigned char unknown308[0x490 - 0x308];
};

// src: PDB 1.10.155 (namespace, SendCommandModeGiveCommand and SendActivate with their parameters)
namespace TESObjectREFR_Events
{
    void SendCommandModeGiveCommand(const NiPointer<TESObjectREFR>& ahActor, const NiPointer<TESObjectREFR>& ahTarget, int aiCommandValue);
    void SendActivate(const NiPointer<TESObjectREFR>& ahObjectActivated, const NiPointer<TESObjectREFR>& ahActionRef);
}

// src: PDB 1.10.155 (class, base, members hActorDoingPlayerCommand, PlayerCurrentCommandType and pCommandTarget, SayCommand, the size, 0xe10)
class PlayerCharacter : public Actor
{
public:
    void SayCommand();

    unsigned char unknown490[0xb1c - 0x490];
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActorDoingPlayerCommand;
    BSTValueEventSource<PlayerCommandTypeEvent> PlayerCurrentCommandType;
    unsigned char unknownb38[0xd28 - 0xb38];
    TESObjectREFR* pCommandTarget;
    unsigned char unknownd30[0xe10 - 0xd30];
};

// pPlayer (src: PDB 1.10.155)
extern NiPointer<PlayerCharacter> pPlayer_2;

void PlayerCharacter::SayCommand()
{
    DIALOGUE_SUBTYPE eDialogueSubtype = DST_COMMANDDIALOGUE_MOVE;
    Actor* pActor = 0;
    {
        NiPointer<Actor> spActor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(pPlayer_2->hActorDoingPlayerCommand, spActor);
        pActor = spActor.getPtr();
    }
    switch (PlayerCurrentCommandType.QValue())
    {
    case COMMAND_CALL:
        eDialogueSubtype = DST_COMMANDDIALOGUE_CALL;
        break;
    case COMMAND_FOLLOW:
        eDialogueSubtype = DST_COMMANDDIALOGUE_FOLLOW;
        break;
    case COMMAND_ATTACK:
        eDialogueSubtype = DST_COMMANDDIALOGUE_ATTACK;
        break;
    case COMMAND_INSPECT:
        eDialogueSubtype = DST_COMMANDDIALOGUE_INSPECT;
        break;
    case COMMAND_RETRIEVE:
        eDialogueSubtype = DST_COMMANDDIALOGUE_RETRIEVE;
        break;
    case COMMAND_STAY:
        eDialogueSubtype = DST_COMMANDDIALOGUE_STAY;
        break;
    case COMMAND_RELEASE:
        eDialogueSubtype = DST_COMMANDDIALOGUE_RELEASE;
        break;
    case COMMAND_HEAL:
        eDialogueSubtype = DST_COMMANDDIALOGUE_HEAL;
        break;
    case COMMAND_ASSIGN:
        eDialogueSubtype = DST_COMMANDDIALOGUE_ASSIGN;
        break;
    case COMMAND_ENTER:
        eDialogueSubtype = DST_COMMANDDIALOGUE_ENTER;
        break;
    }
    pPlayer_2->StopCurrentDialogue(false);
    if (!pCurrentProcess->ProcessGreet(this, DT_COMMANDDIALOGUE, eDialogueSubtype, pActor, 0, false, false, false, false) && pActor)
    {
        NiPointer<TESObjectREFR> spactor = pActor;
        NiPointer<TESObjectREFR> target = pCommandTarget;
        COMMAND_TYPE eCommandType = PlayerCurrentCommandType.QValue();  // Q14: the current command type, read once for both event calls, kept for the bytes (the PDB lists no such local; reading it at each call makes the target DIFFER)
        TESObjectREFR_Events::SendCommandModeGiveCommand(spactor, target, eCommandType);
        if (target.getPtr())
        {
            if (target->CheckInGameFormFlags(0x10))
            {
                pActor->pCurrentProcess->ProcessGreet(pActor, DT_FAVORS, DST_FAVOR_REFUSE, pPlayer_2.getPtr(), 0, false, false, true, false);
                pActor->pCurrentProcess->SetDoingCommand(false);
            }
            else if (target->CalculateWouldDoFavor(pActor) == COMMAND_REFUSAL_NONE)
            {
                pActor->InitiateFavorPackage(target.getPtr(), eCommandType);
            }
        }
        if (target.getPtr() == pActor)
        {
            TESObjectREFR_Events::SendActivate(NiPointer<TESObjectREFR>(target), NiPointer<TESObjectREFR>(pActor));
            SetAction(OBJECT_ACTION_ACTIVATE);
            SetActionRef(pActor);
        }
        if (pActor->pCurrentProcess->IsDoingCommand())
        {
            pActor->pCurrentProcess->ProcessGreet(pActor, DT_FAVORS, DST_FAVOR_AGREE, pPlayer_2.getPtr(), 0, false, false, true, false);
        }
    }
}
}   // namespace ns_PlayerCharacter_SayCommand

// @f4 0x140eb63a0  game/ai/PlayerCharacter.cpp:4341
namespace ns_PlayerCharacter_EvaluateAndSetCommandTypeForTarget {
// src: PC_PDB_2019 0x140eb63a0 (function name, parameter)
// src: PDB 1.10.155 (class, struct, member, enumeration and layout of the stand-in types; untouched ranges are gaps named by their offset)

// src: PDB 1.10.155 (enumeration COMMAND_TYPE)
enum COMMAND_TYPE
{
    COMMAND_NONE = 0,
    COMMAND_CALL = 1,
    COMMAND_FOLLOW = 2,
    COMMAND_MOVE = 3,
    COMMAND_ATTACK = 4,
    COMMAND_INSPECT = 5,
    COMMAND_RETRIEVE = 6,
    COMMAND_STAY = 7,
    COMMAND_RELEASE = 8,
    COMMAND_HEAL = 9,
    COMMAND_ASSIGN = 10,
    COMMAND_RIDE = 11,
    COMMAND_ENTER = 12,
    COMMAND_COUNT = 13
};

struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent
{
    struct Event;
}
namespace ActorValueEvents
{
    struct ActorValueChangedEvent;
}

// src: PDB 1.10.155 (base over the shared NiRefObject, IncRefCount, DecRefCount and QHandleEntryIndex): the low ten bits
// of the count are the references, the bits from eleven up the object's handle entry; a private stand-in because the
// shared header declares no QHandleEntryIndex
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};

// src: PDB 1.10.155 (member, the default and copy constructors, the destructor, the assignment from a pointer, the
// dereference, getPtr, the comparison with a pointer and the conversion, Acquire and Release)
template <class TObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(TObject* apObject)
    {
        if (m_pObject != apObject)
        {
            TObject* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }

    operator TObject*() const { return m_pObject; }
    TObject* operator->() const { return m_pObject; }
    TObject* getPtr() const { return m_pObject; }
    bool operator!=(TObject* pObject) const { return m_pObject != pObject; }

protected:
    TObject* Acquire(TObject* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(TObject* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    TObject* m_pObject;
};

// src: PDB 1.10.155 (the class template: its member, IsBitwiseNull, QIndex and QAge)
template <int iIndexBits, int iAgeBits>
class BSUntypedPointerHandle
{
public:
    bool IsBitwiseNull() const { return iBits == 0; }
    unsigned int QIndex() const { return iBits & ((1 << iIndexBits) - 1); }
    unsigned int QAge() const { return iBits & (((1 << iAgeBits) - 1) << iIndexBits); }

    unsigned int iBits;
};

// src: PDB 1.10.155 (the class template, its nested class Entry: the members, IsValid, QAge and IsInUse)
template <class TUntyped>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PDB 1.10.155 (the class template, the copy constructor)
template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& ahThat) : Handle(ahThat) {}
    BSPointerHandle& operator=(unsigned int aiBits)
    {
        this->iBits = aiBits;
        return *this;
    }
};

// src: PDB 1.10.155 (the interface: GetSmartPointer and its parameters); GetSmartPointer as the engine's header
// defines it, with the body of the game's own copy of this instance: the handle's entry gives the object,
// kept only while the entry is in use, of the handle's age, and still names that entry
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            const unsigned int uiEntryIndex = aHandle.QIndex();
            const unsigned int uiEntryAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(rentry.spPointer.getPtr());
            if (!rentry.IsValid(uiEntryAge) || spSmartPointerOut->QHandleEntryIndex() != uiEntryIndex)
            {
                aHandle = 0;
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (class, the bases up to 0xb8 in the PDB's order; the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner,
    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    unsigned char unknown0b8[0x110 - 0xb8];
};

// src: PDB 1.10.155 (base; the size, 0x490)
class Actor : public TESObjectREFR
{
public:
    unsigned char unknown110[0x490 - 0x110];
};

// src: PDB 1.10.155 (class template BSTOptional: the members AlignedBuffer and hasValue, IsEqualValue, SetValue, Create, QBuffer, QValue,
// QHasValue and SetValueIfDifferent with their parameters)
template <class T>
class BSTOptional
{
public:
    BSTOptional() : hasValue(false) {}

    bool IsEqualValue(const T& arValue) const;
    void SetValue(const T& arValue);
    bool SetValueIfDifferent(const T& arValue);
    T& QValue() { return *static_cast<T*>(QBuffer()); }
    const T& QValue() const { return *static_cast<const T*>(QBuffer()); }
    bool QHasValue() const { return hasValue; }

    typename std::aligned_storage<sizeof(T), __alignof(T)>::type AlignedBuffer;
    bool hasValue;

private:
    void* QBuffer() { return &AlignedBuffer; }
    const void* QBuffer() const { return &AlignedBuffer; }
    void Create(const T& arValue);
};

template <class T>
bool BSTOptional<T>::IsEqualValue(const T& arValue) const { return hasValue && QValue() == arValue; }

template <class T>
void BSTOptional<T>::SetValue(const T& arValue)
{
    if (hasValue)
        QValue() = arValue;
    else
        Create(arValue);
}

template <class T>
bool BSTOptional<T>::SetValueIfDifferent(const T& arValue)
{
    bool bResult = !IsEqualValue(arValue);
    if (bResult)
        SetValue(arValue);
    return bResult;
}

template <class T>
void BSTOptional<T>::Create(const T& arValue)
{
    new (QBuffer()) T(arValue);
    hasValue = true;
}

class PlayerCommandTypeEvent;

// src: PDB 1.10.155 (class BSTValueEventSource: base, OptionalValue and DataLock, SetValueIfDifferent, BroadcastEvent and QDataLock)
template <class TEvent>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<TEvent> >
{
public:
    bool SetValueIfDifferent(const COMMAND_TYPE& arValue)
    {
        BSAutoLock<BSSpinLock> autoLock(DataLock);
        const bool bChanged = OptionalValue.SetValueIfDifferent(arValue);
        if (bChanged)
            BroadcastEvent();
        return bChanged;
    }
    void BroadcastEvent();
    BSSpinLock& QDataLock() const { return const_cast<BSSpinLock&>(DataLock); }

    BSTOptional<COMMAND_TYPE> OptionalValue;
    BSSpinLock DataLock;
};

// src: PDB 1.10.155 (class, base, members hActorDoingPlayerCommand and PlayerCurrentCommandType)
class PlayerCharacter : public Actor
{
public:
    COMMAND_TYPE EvaluateForCommandType(Actor* apActor, TESObjectREFR* apTarget) const;
    void EvaluateAndSetCommandTypeForTarget(TESObjectREFR* apTarget);

    unsigned char unknown490[0xb1c - 0x490];
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActorDoingPlayerCommand;
    BSTValueEventSource<PlayerCommandTypeEvent> PlayerCurrentCommandType;
    unsigned char unknownb38[0xe10 - 0xb38];
};

void PlayerCharacter::EvaluateAndSetCommandTypeForTarget(TESObjectREFR* apTarget)
{
    Actor* pActor = 0;
    {
        NiPointer<Actor> spActor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActorDoingPlayerCommand, spActor);
        pActor = spActor.getPtr();
    }
    COMMAND_TYPE eCommandType = EvaluateForCommandType(pActor, apTarget);
    PlayerCurrentCommandType.SetValueIfDifferent(eCommandType);
}
}   // namespace ns_PlayerCharacter_EvaluateAndSetCommandTypeForTarget

// @f4 0x140eb76e0  game/ai/PlayerCharacter.cpp:14142
namespace ns_PlayerCharacter_RefreshMapMarkerArray {
class TESWorldSpace;
class TESObjectREFR {
public:
    TESWorldSpace* GetWorldspace();
};

class Actor : public TESObjectREFR {};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
    uint32_t handle;
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5>> class BSPointerHandle : public Handle {};

template <class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
};

typedef BSTArray<BSPointerHandle<TESObjectREFR>> MapMarkerArray;
class TESWorldSpace {
public:
    TESWorldSpace* GetParentWorldSimple() const;
    void BuildMapMarkerList(MapMarkerArray& markers, bool includeHidden);
};

template <class T> class BSTEventSource {
public:
    void Notify(const T& event);
};
namespace LocationMarkerArrayUpdate {
struct Event { bool worldspaceChanged; };
}
extern "C" BSTEventSource<LocationMarkerArrayUpdate::Event>* LocationMarkerArrayUpdate_QEventSource();

class PlayerCharacter : public Actor {
public:
    void RefreshMapMarkerArray();
    void ClearMapMarkerArray();

private:
    unsigned char playerState[0x738];
    MapMarkerArray mapMarkerArray;
    unsigned char mapMarkerState[0x160];
    TESWorldSpace* mapMarkerWorldSpace;
};

extern "C" PlayerCharacter* pPlayer_2;
extern "C" BSSpinLock MapMarkerLock;

// src: PC_PDB_2019 0x140eb76e0
void PlayerCharacter::RefreshMapMarkerArray()
{
    BSAutoLock<BSSpinLock> lock(MapMarkerLock);
    TESWorldSpace* worldSpace = pPlayer_2->GetWorldspace();
    if ((worldSpace && mapMarkerWorldSpace != worldSpace) || (mapMarkerWorldSpace && mapMarkerArray.empty())) {
        bool sharesWorldSpace = false;
        for (TESWorldSpace* cached = mapMarkerWorldSpace; !sharesWorldSpace && cached;
             cached = cached->GetParentWorldSimple()) {
            for (TESWorldSpace* current = worldSpace; !sharesWorldSpace && current;
                 current = current->GetParentWorldSimple())
                sharesWorldSpace = current == cached;
        }

        ClearMapMarkerArray();
        if (worldSpace)
            mapMarkerWorldSpace = worldSpace;
        TESWorldSpace* root = mapMarkerWorldSpace;
        while (root->GetParentWorldSimple())
            root = root->GetParentWorldSimple();
        root->BuildMapMarkerList(mapMarkerArray, false);

        LocationMarkerArrayUpdate::Event event = { !sharesWorldSpace };
        LocationMarkerArrayUpdate_QEventSource()->Notify(event);
    }
}
}   // namespace ns_PlayerCharacter_RefreshMapMarkerArray

// @f4 0x140eb7a80  game/ai/PlayerCharacter.cpp:14451
namespace ns_PlayerCharacter_SetAssumedIdentity {
// src: PC_PDB_2019 0x140eb7a80

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    uint32_t QRefCount() const { return m_uiRefCount & 0x3ff; }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};


class Actor;

template <int A, int B>
class BSUntypedPointerHandle {
public:
    uint32_t iHandle;
};

extern BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {
public:
    BSPointerHandle() {}
    void Reset() { this->iHandle = BSUntypedPointerHandle_21_5_hNull.iHandle; }
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* m_pObject;
};


template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
    static BSPointerHandle<T> CreateHandle(T* apObject);
};

class Actor : public TESForm, public BSHandleRefObject {
public:
    void ClearCachedFactionFightReaction(bool abAll);

    // A handle to this actor, or the null handle when nothing references it yet.
    BSPointerHandle<Actor> GetHandle()
    {
        BSPointerHandle<Actor> hHandle;
        if (QRefCount() == 0) {
            hHandle.Reset();
            return hHandle;
        }
        return BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(this);
    }
};

// The actor a handle refers to, if any.
inline NiPointer<Actor> GetActor(const BSPointerHandle<Actor>& arHandle)
{
    NiPointer<Actor> spActor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arHandle, spActor);
    return spActor;
}

class PlayerCharacter : public Actor {
public:
    void SetAssumedIdentity(Actor* apAssumedIdentity);

    uint8_t unk30[0xcec - 0x30];
    BSPointerHandle<Actor> hAssumedIdentity;
};

// Replaces the actor whose identity the player has assumed; faction reactions are recomputed once.
void PlayerCharacter::SetAssumedIdentity(Actor* apAssumedIdentity)
{
    bool bCleared = false;
    if (GetActor(hAssumedIdentity)) {
        hAssumedIdentity.Reset();
        ClearCachedFactionFightReaction(true);
        bCleared = true;
    }
    if (apAssumedIdentity) {
        hAssumedIdentity = apAssumedIdentity->GetHandle();
        if (!bCleared)
            ClearCachedFactionFightReaction(true);
    }
}
}   // namespace ns_PlayerCharacter_SetAssumedIdentity

// @f4 0x140eb7c50  game/ai/PlayerCharacter.cpp:14498
namespace ns_PlayerCharacter_IsInFaction {
// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// The base of every form.  src: RTTI (TESForm), PC_PDB_2019 (layout)
class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();

    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// An actor.  src: RTTI (Actor), PC_PDB_2019 (Actor::IsInFaction at vtable slot 0x850)
class Actor : public TESObjectREFR {
public:
    // vtable slots 0x008-0x848 are not used here
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();
    virtual void Unk0b8();
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();
    virtual void Unk0f8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1a0();
    virtual void Unk1a8();
    virtual void Unk1b0();
    virtual void Unk1b8();
    virtual void Unk1c0();
    virtual void Unk1c8();
    virtual void Unk1d0();
    virtual void Unk1d8();
    virtual void Unk1e0();
    virtual void Unk1e8();
    virtual void Unk1f0();
    virtual void Unk1f8();
    virtual void Unk200();
    virtual void Unk208();
    virtual void Unk210();
    virtual void Unk218();
    virtual void Unk220();
    virtual void Unk228();
    virtual void Unk230();
    virtual void Unk238();
    virtual void Unk240();
    virtual void Unk248();
    virtual void Unk250();
    virtual void Unk258();
    virtual void Unk260();
    virtual void Unk268();
    virtual void Unk270();
    virtual void Unk278();
    virtual void Unk280();
    virtual void Unk288();
    virtual void Unk290();
    virtual void Unk298();
    virtual void Unk2a0();
    virtual void Unk2a8();
    virtual void Unk2b0();
    virtual void Unk2b8();
    virtual void Unk2c0();
    virtual void Unk2c8();
    virtual void Unk2d0();
    virtual void Unk2d8();
    virtual void Unk2e0();
    virtual void Unk2e8();
    virtual void Unk2f0();
    virtual void Unk2f8();
    virtual void Unk300();
    virtual void Unk308();
    virtual void Unk310();
    virtual void Unk318();
    virtual void Unk320();
    virtual void Unk328();
    virtual void Unk330();
    virtual void Unk338();
    virtual void Unk340();
    virtual void Unk348();
    virtual void Unk350();
    virtual void Unk358();
    virtual void Unk360();
    virtual void Unk368();
    virtual void Unk370();
    virtual void Unk378();
    virtual void Unk380();
    virtual void Unk388();
    virtual void Unk390();
    virtual void Unk398();
    virtual void Unk3a0();
    virtual void Unk3a8();
    virtual void Unk3b0();
    virtual void Unk3b8();
    virtual void Unk3c0();
    virtual void Unk3c8();
    virtual void Unk3d0();
    virtual void Unk3d8();
    virtual void Unk3e0();
    virtual void Unk3e8();
    virtual void Unk3f0();
    virtual void Unk3f8();
    virtual void Unk400();
    virtual void Unk408();
    virtual void Unk410();
    virtual void Unk418();
    virtual void Unk420();
    virtual void Unk428();
    virtual void Unk430();
    virtual void Unk438();
    virtual void Unk440();
    virtual void Unk448();
    virtual void Unk450();
    virtual void Unk458();
    virtual void Unk460();
    virtual void Unk468();
    virtual void Unk470();
    virtual void Unk478();
    virtual void Unk480();
    virtual void Unk488();
    virtual void Unk490();
    virtual void Unk498();
    virtual void Unk4a0();
    virtual void Unk4a8();
    virtual void Unk4b0();
    virtual void Unk4b8();
    virtual void Unk4c0();
    virtual void Unk4c8();
    virtual void Unk4d0();
    virtual void Unk4d8();
    virtual void Unk4e0();
    virtual void Unk4e8();
    virtual void Unk4f0();
    virtual void Unk4f8();
    virtual void Unk500();
    virtual void Unk508();
    virtual void Unk510();
    virtual void Unk518();
    virtual void Unk520();
    virtual void Unk528();
    virtual void Unk530();
    virtual void Unk538();
    virtual void Unk540();
    virtual void Unk548();
    virtual void Unk550();
    virtual void Unk558();
    virtual void Unk560();
    virtual void Unk568();
    virtual void Unk570();
    virtual void Unk578();
    virtual void Unk580();
    virtual void Unk588();
    virtual void Unk590();
    virtual void Unk598();
    virtual void Unk5a0();
    virtual void Unk5a8();
    virtual void Unk5b0();
    virtual void Unk5b8();
    virtual void Unk5c0();
    virtual void Unk5c8();
    virtual void Unk5d0();
    virtual void Unk5d8();
    virtual void Unk5e0();
    virtual void Unk5e8();
    virtual void Unk5f0();
    virtual void Unk5f8();
    virtual void Unk600();
    virtual void Unk608();
    virtual void Unk610();
    virtual void Unk618();
    virtual void Unk620();
    virtual void Unk628();
    virtual void Unk630();
    virtual void Unk638();
    virtual void Unk640();
    virtual void Unk648();
    virtual void Unk650();
    virtual void Unk658();
    virtual void Unk660();
    virtual void Unk668();
    virtual void Unk670();
    virtual void Unk678();
    virtual void Unk680();
    virtual void Unk688();
    virtual void Unk690();
    virtual void Unk698();
    virtual void Unk6a0();
    virtual void Unk6a8();
    virtual void Unk6b0();
    virtual void Unk6b8();
    virtual void Unk6c0();
    virtual void Unk6c8();
    virtual void Unk6d0();
    virtual void Unk6d8();
    virtual void Unk6e0();
    virtual void Unk6e8();
    virtual void Unk6f0();
    virtual void Unk6f8();
    virtual void Unk700();
    virtual void Unk708();
    virtual void Unk710();
    virtual void Unk718();
    virtual void Unk720();
    virtual void Unk728();
    virtual void Unk730();
    virtual void Unk738();
    virtual void Unk740();
    virtual void Unk748();
    virtual void Unk750();
    virtual void Unk758();
    virtual void Unk760();
    virtual void Unk768();
    virtual void Unk770();
    virtual void Unk778();
    virtual void Unk780();
    virtual void Unk788();
    virtual void Unk790();
    virtual void Unk798();
    virtual void Unk7a0();
    virtual void Unk7a8();
    virtual void Unk7b0();
    virtual void Unk7b8();
    virtual void Unk7c0();
    virtual void Unk7c8();
    virtual void Unk7d0();
    virtual void Unk7d8();
    virtual void Unk7e0();
    virtual void Unk7e8();
    virtual void Unk7f0();
    virtual void Unk7f8();
    virtual void Unk800();
    virtual void Unk808();
    virtual void Unk810();
    virtual void Unk818();
    virtual void Unk820();
    virtual void Unk828();
    virtual void Unk830();
    virtual void Unk838();
    virtual void Unk840();
    virtual void Unk848();
    virtual bool IsInFaction(const TESFaction* apFaction) const;
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};


// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = rEntry.spPointer.m_pObject;
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// A NiPointer that takes its object from a handle.
// src: PC_PDB_2019 BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor,HandleManager> >
template <class Interface>
class BSPointerHandleSmartPointer;

template <class T, class Manager>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, Manager> > : public NiPointer<T> {
public:
    explicit BSPointerHandleSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(ahHandle, *this);
    }
};

// The player.  src: PC_PDB_2019 PlayerCharacter (hAssumedIdentity at 0xcec)
class PlayerCharacter : public Actor {
public:
    virtual bool IsInFaction(const TESFaction* apFaction) const;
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
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t pParentCell;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t data_pObjectReference;
    uint64_t unke8;
    uint64_t pLoadedData;
    uint64_t pInventoryList;
    uint64_t spExtraList_pPtr;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t pPostUpdateDispelList;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t pEditorLocForm;
    uint64_t pEditorLocation;
    uint64_t pCurrentProcess;
    uint64_t pActorMover;
    uint64_t pSpeakingAnimArchType;
    uint64_t spMovementController_pPtr;
    uint64_t pInitialPackage;
    uint64_t pCombatController;
    uint64_t pVendorFaction;
    uint64_t AVStorage_BaseValuesA_pBuffer;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t AVStorage_ModifiersA_pBuffer;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t pExclusiveBranch;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t pCastPowerItems;
    uint64_t pSelectedPower;
    uint64_t pRace;
    uint64_t pPerks;
    uint64_t spBiped_pPtr;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4a0;
    uint64_t unk4a8;
    uint64_t unk4b0;
    uint64_t unk4b8;
    uint64_t unk4c0;
    uint64_t unk4c8;
    uint64_t unk4d0;
    uint64_t unk4d8;
    uint64_t unk4e0;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk4f0;
    uint64_t unk4f8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t pSinksA_pBuffer;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5a0;
    uint64_t unk5a8;
    uint64_t unk5b0;
    uint64_t unk5b8;
    uint64_t unk5c0;
    uint64_t unk5c8;
    uint64_t unk5d0;
    uint64_t unk5d8;
    uint64_t unk5e0;
    uint64_t unk5e8;
    uint64_t unk5f0;
    uint64_t unk5f8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t CrimeGoldMap_pTerminator;
    uint64_t unk658;
    uint64_t CrimeGoldMap_pTable;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t StolenItemValueMap_pTerminator;
    uint64_t unk688;
    uint64_t StolenItemValueMap_pTable;
    uint64_t unk698;
    uint64_t unk6a0;
    uint64_t unk6a8;
    uint64_t unk6b0;
    uint64_t unk6b8;
    uint64_t unk6c0;
    uint64_t unk6c8;
    uint64_t unk6d0;
    uint64_t unk6d8;
    uint64_t FactionOwnerFriendsMap_pTerminator;
    uint64_t unk6e8;
    uint64_t FactionOwnerFriendsMap_pTable;
    uint64_t unk6f8;
    uint64_t unk700;
    uint64_t unk708;
    uint64_t unk710;
    uint64_t unk718;
    uint64_t unk720;
    uint64_t unk728;
    uint64_t unk730;
    uint64_t CurrentMapMarkers_pBuffer;
    uint64_t unk740;
    uint64_t unk748;
    uint64_t VelocityArray_pBuffer;
    uint64_t unk758;
    uint64_t unk760;
    uint64_t RunesCast_pBuffer;
    uint64_t unk770;
    uint64_t unk778;
    uint64_t pAnimationImageSpaceModifierA_pBuffer;
    uint64_t unk788;
    uint64_t unk790;
    uint64_t pAnimationImageSpaceInstanceA_pBuffer;
    uint64_t unk7a0;
    uint64_t unk7a8;
    uint64_t PlayerLights_pBuffer;
    uint64_t unk7b8;
    uint64_t unk7c0;
    uint64_t listQuestLog_m_item;
    uint64_t listQuestLog_m_pkNext;
    uint64_t listObjectives_pBuffer;
    uint64_t unk7e0;
    uint64_t unk7e8;
    uint64_t unk7f0;
    uint64_t unk7f8;
    uint64_t unk800;
    uint64_t QuestTargets_pTerminator;
    uint64_t unk810;
    uint64_t QuestTargets_pTable;
    uint64_t unk820;
    uint64_t unk828;
    uint64_t unk830;
    uint64_t CurrentSayOnceInfosMap_pTerminator;
    uint64_t unk840;
    uint64_t CurrentSayOnceInfosMap_pTable;
    uint64_t unk850;
    uint64_t unk858;
    uint64_t unk860;
    uint64_t CurrentSpeechRepeatMap_pTerminator;
    uint64_t unk870;
    uint64_t CurrentSpeechRepeatMap_pTable;
    uint64_t unk880;
    uint64_t DroppedRefList_m_pkNext;
    uint64_t unk890;
    uint64_t unk898;
    uint64_t RandomDoorSpaceMap_m_ppkHashTable;
    uint64_t unk8a8;
    uint64_t pCachedWorldspace;
    uint64_t unk8b8;
    uint64_t unk8c0;
    uint64_t unk8c8;
    uint64_t unk8d0;
    uint64_t unk8d8;
    uint64_t unk8e0;
    uint64_t kQueuedTargetLoc_pWorld;
    uint64_t kQueuedTargetLoc_pInterior;
    uint64_t kQueuedTargetLoc_pTransitionTel;
    uint64_t unk900;
    uint64_t unk908;
    uint64_t unk910;
    uint64_t kQueuedTargetLoc_pWalkThroughDoor;
    uint64_t kQueuedTargetLoc_pfnArrivalFunc;
    uint64_t kQueuedTargetLoc_iArrivalFuncData;
    uint64_t unk930;
    uint64_t unk938;
    uint64_t unk940;
    uint64_t QueuedFlightLoc_pWorld;
    uint64_t QueuedFlightLoc_pInterior;
    uint64_t QueuedFlightLoc_pTransitionTel;
    uint64_t unk960;
    uint64_t unk968;
    uint64_t unk970;
    uint64_t QueuedFlightLoc_pWalkThroughDoor;
    uint64_t QueuedFlightLoc_pfnArrivalFunc;
    uint64_t QueuedFlightLoc_iArrivalFuncData;
    uint64_t unk990;
    uint64_t unk998;
    uint64_t unk9a0;
    uint64_t unk9a8;
    uint64_t unk9b0;
    uint64_t unk9b8;
    uint64_t pFlightMountPathingSolution;
    uint64_t pFlightMountPreloadCell;
    uint64_t unk9d0;
    uint64_t RumorTopicInfoList_pBuffer;
    uint64_t unk9e0;
    uint64_t unk9e8;
    uint64_t unk9f0;
    uint64_t pClosestConversation;
    uint64_t pAIConversationRunning;
    uint64_t unka08;
    uint64_t unka10;
    uint64_t unka18;
    uint64_t spIronsightsDOFInstance_m_pObject;
    uint64_t pCurrentPrisonFaction;
    uint64_t unka30;
    uint64_t spAutoAimDebugSphere_m_pObject;
    uint64_t pCurrHolotape;
    uint64_t unka48;
    uint64_t unka50;
    uint64_t unka58;
    uint64_t unka60;
    uint64_t unka68;
    uint64_t unka70;
    uint64_t unka78;
    uint64_t unka80;
    uint64_t unka88;
    uint64_t unka90;
    uint64_t unka98;
    uint64_t unkaa0;
    uint64_t unkaa8;
    uint64_t unkab0;
    uint64_t unkab8;
    uint64_t unkac0;
    uint64_t unkac8;
    uint64_t unkad0;
    uint64_t unkad8;
    uint64_t unkae0;
    uint64_t unkae8;
    uint64_t unkaf0;
    uint64_t unkaf8;
    uint64_t unkb00;
    uint64_t unkb08;
    uint64_t unkb10;
    uint64_t unkb18;
    uint64_t unkb20;
    uint64_t unkb28;
    uint64_t unkb30;
    uint64_t GrabSpringA_pBuffer;
    uint64_t unkb40;
    uint64_t unkb48;
    uint64_t unkb50;
    uint64_t unkb58;
    uint64_t unkb60;
    uint64_t unkb68;
    uint64_t sp1stPersonBipedAnim_pPtr;
    uint64_t sp1stPerson3D_m_pObject;
    uint64_t p1stPersonTorso;
    uint64_t p1stPersonEye;
    uint64_t unkb90;
    uint64_t unkb98;
    uint64_t unkba0;
    uint64_t unkba8;
    uint64_t unkbb0;
    uint64_t unkbb8;
    uint64_t unkbc0;
    uint64_t pPlayerMarkerPath;
    uint64_t unkbd0;
    uint64_t pDefaultClass;
    uint64_t unkbe0;
    uint64_t unkbe8;
    uint64_t unkbf0;
    uint64_t unkbf8;
    uint64_t pPendingPoison;
    uint64_t iLastPlayingTimeUpdate;
    uint64_t iTotalPlayingTime;
    uint64_t unkc18;
    uint64_t pLastKnownGoodLocation;
    uint64_t sp1stPersonLight_m_pObject;
    uint64_t sp3rdPersonLight_m_pObject;
    uint64_t spPipboyLight_m_pObject;
    uint64_t spNiPipboyLight_m_pObject;
    uint64_t unkc48;
    uint64_t unkc50;
    uint64_t unkc58;
    uint64_t unkc60;
    uint64_t unkc68;
    uint64_t spTargeted3D_m_pObject;
    uint64_t pCombatGroup;
    uint64_t ActorsToDisplayOnTheHUDArray_pBuffer;
    uint64_t unkc88;
    uint64_t unkc90;
    uint64_t LastOneHandItemArray_pBuffer;
    uint64_t unkca0;
    uint64_t unkca8;
    uint64_t unkcb0;
    uint64_t unkcb8;
    uint64_t unkcc0;
    uint64_t pCurrentLocation;
    uint64_t unkcd0;
    uint64_t unkcd8;
    uint64_t unkce0;
    uint32_t eGrabType;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAssumedIdentity;
};

// The player is in a faction when the actor whose identity the player has assumed is in it; otherwise the player's own
// factions count.
// src: PC_PDB_2019 0x140eb7c50
bool PlayerCharacter::IsInFaction(const TESFaction* apFaction) const
{
    Actor* pIdentity = BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> >(hAssumedIdentity);
    if (pIdentity) {
        return pIdentity->IsInFaction(apFaction);
    }
    return Actor::IsInFaction(apFaction);
}
}   // namespace ns_PlayerCharacter_IsInFaction

// @f4 0x140eb8c50  game/ai/PlayerCharacter.cpp:15693
namespace ns_PlayerCharacter_SetLastDialogueInput {
class Actor;
class MovementControllerNPC;
class PlayerCamera;
class PlayerCharacter;
class TESObjectREFR;

template <unsigned Bits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void DecRefCount() throw() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->DecRefCount();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pOld = ptr;
    if (pOld != apObject) {
      if (apObject)
        _InterlockedIncrement(&apObject->refCount);
      ptr = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) throw();
};

template <class T> class BSTSmartPointer {
public:
  T *ptr;
};

class ExtraSayToTopicInfo {
public:
  char data[0x51];
  bool bVoicePaused;
};

extern void AIProcess_SkipRestofGreeting(AIProcess *self) throw();
extern ExtraSayToTopicInfo *ExtraDataList_GetSayToExtra(ExtraDataList const *self) throw();
extern bool PlayerCamera_GetDialogueCameraEnteredFrom1stP(PlayerCamera *self) throw();
extern const BSTSmartPointer<MovementControllerNPC> &Actor_QMovementControllerNPC(Actor const *self) throw();
extern bool MovementControllerNPC_GetControlsDriven(MovementControllerNPC const *self) throw();
extern void PlayerCharacter_StartDialogueRotation(PlayerCharacter *self, TESObjectREFR *apRef, bool abForce) throw();
extern bool PlayerCharacter_TryDialogueCamera(PlayerCharacter *self, bool abForceResume, bool abPlayerIsSpeaker) throw();


class TESForm {
public:
  virtual ~TESForm();
  char formData[8];
  unsigned formFlags, formID;
  unsigned short inGameFlags;
  unsigned char formType;
  char tail[5];
};

struct RefMethods {
  void *formMethods[78];
  bool (*IsTalking)(const TESObjectREFR *);
  void *referenceMethods[92 - 79];
  BGSScene *(*GetCurrentScene)(const TESObjectREFR *);
  void *sceneMethods[98 - 93];
  void (*StopCurrentDialogue)(Actor *);
  void *actorMethods[142 - 99];
  bool (*IsInDialogueWithPlayer)(const Actor *);
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0x100 - 0x30];
  ExtraDataList *spExtraList;
  RefMethods *methods() const { return *reinterpret_cast<RefMethods *const *>(this); }
  bool IsTalking() const throw() { return methods()->IsTalking(this); }
  BGSScene *GetCurrentScene() const throw() { return methods()->GetCurrentScene(this); }
  void StopCurrentDialogue() throw();
  bool IsInDialogueWithPlayer() const throw();
  Actor *AsActor() throw();
};

class Actor : public TESObjectREFR {
public:
  char actorData[0x2d0 - 0x108];
  unsigned m_uFlags;
  char secondaryFlags[0x300 - 0x2d4];
  AIProcess *pCurrentProcess;
  bool TestBoolFlag(unsigned auiBit) const throw() { return ((m_uFlags >> auiBit) & 1) != 0; }
  const BSTSmartPointer<MovementControllerNPC> &QMovementControllerNPC() const throw() { return Actor_QMovementControllerNPC(this); }
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.value;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.ptr);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.ptr != 0;
}

inline Actor *TESObjectREFR::AsActor() throw() { return formType == 0x41 ? static_cast<Actor *>(this) : 0; }
inline void TESObjectREFR::StopCurrentDialogue() throw() { methods()->StopCurrentDialogue(static_cast<Actor *>(this)); }
inline bool TESObjectREFR::IsInDialogueWithPlayer() const throw() { return methods()->IsInDialogueWithPlayer(static_cast<const Actor *>(this)); }

enum SCENE_ACTION_PLAYER_RESPONSE_TYPE {};

class MenuTopicManager {
public:
  char data[0x14];
  ObjectRefHandle hSpeaker;
  char state[0x56 - 0x18];
  bool bDialogueCameraActive;
};

class PlayerCharacter : public Actor {
public:
  char playerData[0xd3c - 0x308];
  SCENE_ACTION_PLAYER_RESPONSE_TYPE eLastDialogueInput;
  char playerTail[0xe01 - 0xd40];
  unsigned char cPlayerFlags;

  void SetLastDialogueInput(SCENE_ACTION_PLAYER_RESPONSE_TYPE aeInput);
};

extern MenuTopicManager *BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
extern PlayerCamera *BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern PlayerCharacter *pPlayer_2;
extern bool bDialogueCameraEnable_uValue_str;

// src: PC_PDB_2019 0x140eb8c50
void PlayerCharacter::SetLastDialogueInput(SCENE_ACTION_PLAYER_RESPONSE_TYPE aeInput) {
  if (aeInput != SAPR_NONE) {
    NiPointer<TESObjectREFR> spspeaker;
    ObjectRefHandle hSpeaker(BSTSingletonSDMBase_pinstanceS_MenuTopicManager->hSpeaker);
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hSpeaker, spspeaker);
    if (spspeaker.ptr) {
      Actor *pActor = spspeaker.ptr->AsActor();
      if (pActor)
        pActor->m_uFlags |= 0x1000;
      if (spspeaker.ptr->IsTalking()) {
        if (pActor) {
          AIProcess_SkipRestofGreeting(pActor->pCurrentProcess);
          pActor->StopCurrentDialogue();
        } else {
          ExtraSayToTopicInfo *pSayTo = ExtraDataList_GetSayToExtra(spspeaker.ptr->spExtraList);
          if (pSayTo)
            pSayTo->bVoicePaused = true;
        }
      }
      if (pPlayer_2->IsInDialogueWithPlayer() && !PlayerCamera_GetDialogueCameraEnteredFrom1stP(BSTSingletonSDMBase_pinstanceS_PlayerCamera) &&
          pPlayer_2->QMovementControllerNPC().ptr &&
          MovementControllerNPC_GetControlsDriven(pPlayer_2->QMovementControllerNPC().ptr))
        PlayerCharacter_StartDialogueRotation(pPlayer_2, spspeaker.ptr, true);
    }
    if (bDialogueCameraEnable_uValue_str) {
      BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bDialogueCameraActive = true;
      cPlayerFlags |= 0x40;
      PlayerCharacter_TryDialogueCamera(this, true, true);
    }
  }
  eLastDialogueInput = aeInput;
  if (TestBoolFlag(3))
    GetCurrentScene()->SetInputActionsScene();
}
}   // namespace ns_PlayerCharacter_SetLastDialogueInput

// @f4 0x140eb9ff0  game/ai/PlayerCharacter.cpp:16377
#pragma push_macro("SLOT")
#pragma push_macro("SLOTS_16")
#pragma push_macro("SLOTS_2")
#pragma push_macro("SLOTS_32")
#pragma push_macro("SLOTS_4")
#pragma push_macro("SLOTS_64")
#pragma push_macro("SLOTS_8")
namespace ns_PlayerCharacter_StartCommandHealTarget {
class Actor;
class TESObjectREFR;
class TESBoundObject;

enum COMMAND_TYPE { kCommandHeal = 9 };
enum DEFAULT_OBJECT { kHealTeammateIdle = 0x2b };
enum ITEM_REMOVE_REASON { kRemove = 0 };

class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

protected:
    BSTSmallArrayHeapAllocatorCore() : capacity(0), usingInlineStorage(1) {}

    unsigned int capacity : 31;
    unsigned int usingInlineStorage : 1;
    union {
        unsigned int* heap;
        unsigned int inlineStorage[4];
    };
};

extern "C" void BSTArrayBase_ctor(BSTArrayBase* array);
extern "C" void BSTArrayBase_dtor(BSTArrayBase* array);

class StackIDArray : private BSTSmallArrayHeapAllocatorCore, private BSTArrayBase {
public:
    StackIDArray() { BSTArrayBase_ctor(this); }
    ~StackIDArray()
    {
        if (usingInlineStorage || heap) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
    unsigned int bits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle();
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pointer(nullptr) {}
    BSTSmartPointer(const BSTSmartPointer& other);
    ~BSTSmartPointer();

private:
    T* pointer;
};




#define SLOT(n) virtual void Unmodeled##n();
#define SLOTS_2(n) SLOT(n##a) SLOT(n##b)
#define SLOTS_4(n) SLOTS_2(n##a) SLOTS_2(n##b)
#define SLOTS_8(n) SLOTS_4(n##a) SLOTS_4(n##b)
#define SLOTS_16(n) SLOTS_8(n##a) SLOTS_8(n##b)
#define SLOTS_32(n) SLOTS_16(n##a) SLOTS_16(n##b)
#define SLOTS_64(n) SLOTS_32(n##a) SLOTS_32(n##b)

class TESObjectREFR {
public:
    struct RemoveItemData {
        RemoveItemData(TESBoundObject* item, int itemCount, ITEM_REMOVE_REASON reason)
            : object(item), count(itemCount), removeReason(reason), destination(nullptr), dropLocation(nullptr),
              dropRotation(nullptr) {}

        StackIDArray stackIDs;
        TESBoundObject* object;
        int count;
        ITEM_REMOVE_REASON removeReason;
        TESObjectREFR* destination;
        const NiPoint3* dropLocation;
        const NiPoint3* dropRotation;
    };

    void IncRefCount() { handleObject.IncRefCount(); }
    void DecRefCount() { handleObject.DecRefCount(); }

    TESBoundObject* GetObjectReference() const { return baseObject; }
    SLOTS_64(A)
    SLOTS_32(B)
    SLOTS_8(C)
    SLOTS_4(D)
    SLOT(E)
    virtual BSPointerHandle<TESObjectREFR> RemoveItem(RemoveItemData& data);
    SLOTS_8(F)
    SLOTS_4(G)
    virtual void AddObjecttoContainer(TESBoundObject* item, BSTSmartPointer<ExtraDataList> extra, int count,
                                      TESObjectREFR* source, ITEM_REMOVE_REASON reason);

private:
    unsigned char beforeHandleObject[0x18];
    BSHandleRefObject handleObject;
    unsigned char beforeBaseObject[0xe0 - 0x30];
    TESBoundObject* baseObject;
};

class AIProcess {
public:
    void SetCommandType(COMMAND_TYPE command);
    bool FindSpecialIdletoPlay(Actor& actor, DEFAULT_OBJECT idle, TESBoundObject* object, TESObjectREFR* target);
};

namespace ActorUtils {
TESBoundObject* GetHealObjectForTarget(const TESObjectREFR& target, bool requireAvailableItem);
}
namespace TESObjectREFR_Events {
void SendOnPlayerHealTeammate(const NiPointer<TESObjectREFR>& target);
}

class Actor : public TESObjectREFR {
protected:
    unsigned char beforeProcess[0x300 - sizeof(TESObjectREFR)];
    AIProcess* currentProcess;
};

class PlayerCharacter : public Actor {
public:
    void StartCommandHealTarget(Actor& target);
    bool FinishCommandHealTarget();
    void SetActorDoingPlayerCommand(Actor* target);
    void SayCommand();
};

// src: PC_PDB_2019 0x140eb9ff0
void PlayerCharacter::StartCommandHealTarget(Actor& arActor)
{
    currentProcess->SetCommandType(kCommandHeal);
    TESBoundObject* healObject = ActorUtils::GetHealObjectForTarget(arActor, false);
    RemoveItemData removeData(healObject, 1, kRemove);
    RemoveItem(removeData);
    arActor.AddObjecttoContainer(healObject, BSTSmartPointer<ExtraDataList>(), 1, nullptr, kRemove);
    SetActorDoingPlayerCommand(&arActor);
    SayCommand();
    if (!currentProcess->FindSpecialIdletoPlay(*this, kHealTeammateIdle, arActor.GetObjectReference(), &arActor))
        FinishCommandHealTarget();
    TESObjectREFR_Events::SendOnPlayerHealTeammate(NiPointer<TESObjectREFR>(&arActor));
}
}   // namespace ns_PlayerCharacter_StartCommandHealTarget
#pragma pop_macro("SLOT")
#pragma pop_macro("SLOTS_16")
#pragma pop_macro("SLOTS_2")
#pragma pop_macro("SLOTS_32")
#pragma pop_macro("SLOTS_4")
#pragma pop_macro("SLOTS_64")
#pragma pop_macro("SLOTS_8")

// @f4 0x140ebaa70  game/ai/PlayerCharacter.cpp:16662
namespace ns_PlayerCharacter_GetCanTravelToDestByFlyingMount {

class TESWorldSpace;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword);
    TESWorldSpace* GetWorldspace();
};

// The engine's intrusive smart pointer.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }

    T* m_pObject;
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iBits(arOther.iBits) {}
    bool operator==(const BSUntypedPointerHandle& arOther) const { return iBits == arOther.iBits; }

    unsigned int iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

// One slot of the handle manager's table: the handle's age and in-use bits, and the object it stands for.
struct HandleEntry
{
    bool IsInUse() const { return (uiBits >> 26) & 1; }
    unsigned int QAge() const { return uiBits & 0x3e00000; }

    unsigned int uiBits;
    BSHandleRefObject* pObject;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Looks a handle up; clears the handle and the pointer when the handle is stale. The game compiles this template
    // member out of line in every file that uses it, and the caller depends on its body being visible: the compiler can then see
    // that it keeps no pointer to arSmartPointer, so the caller holds the reference in a register across its calls.
    // The body follows the game's function but is not checked byte for byte here.
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
    {
        const unsigned int uiBits = arHandle.iBits;
        if (uiBits)
        {
            const unsigned int uiIndex = uiBits & 0x1fffff;
            const unsigned int uiAge = uiBits & 0x3e00000;
            const HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arSmartPointer = static_cast<T*>(rEntry.pObject);
            if (!rEntry.IsInUse() || rEntry.QAge() != uiAge || (arSmartPointer.m_pObject->m_uiRefCount >> 11) != uiIndex)
            {
                arHandle.iBits = 0;
                arSmartPointer = 0;
            }
        }
        else
        {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }
};

class Actor : public TESObjectREFR
{
public:
    bool GetMount(NiPointer<Actor>& arspMount) const;
    bool CanFly() const;
};

class PlayerCharacter : public Actor
{
public:
    bool GetCanTravelToDestByFlyingMount(ObjectRefHandle ahDest) const;
};

// src: PC_PDB_2019 0x140ebaa70
// Whether the player's mount can fly and the destination (or the reference it links to) is in the player's worldspace.
bool PlayerCharacter::GetCanTravelToDestByFlyingMount(ObjectRefHandle ahDest) const
{
    bool bCanTravel = false;
    NiPointer<Actor> spmount;
    GetMount(spmount);
    if (spmount && spmount->CanFly())
    {
        NiPointer<TESObjectREFR> sptravelDestination;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahDest, sptravelDestination);
        if (sptravelDestination)
        {
            TESObjectREFR* pLinkedRef = sptravelDestination->GetLinkedRef(0);
            if (pLinkedRef)
                sptravelDestination = pLinkedRef;
            bCanTravel = sptravelDestination->GetWorldspace() == const_cast<PlayerCharacter*>(this)->GetWorldspace();
        }
    }
    return bCanTravel;
}
}   // namespace ns_PlayerCharacter_GetCanTravelToDestByFlyingMount

// @f4 0x140ebabb0  game/ai/PlayerCharacter.cpp:16690
namespace ns_PlayerCharacter_AddPlayerLight {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};


class NiLight : public NiRefObject {
};


// A pair of values.  src: PC_PDB_2019 BSTTuple
template <class T1, class T2>
class BSTTuple {
public:
    BSTTuple(const T1& first, const T2& second) : first(first), second(second) {}
    bool operator==(const BSTTuple& other) const { return first == other.first && second == other.second; }

    T1 first;
    T2 second;
};

// A BSTArray on the heap allocator.  src: PC_PDB_2019 PlayerCharacter::PlayerLights (field type)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < size && index == 0xffffffff; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<T*>(data) + index) T(item);
        }
    }
};

// The player.  src: PC_PDB_2019 PlayerCharacter (PlayerLights at 0x7b0)
class TESFileArray;
class TESObjectCELL;
class TESBoundObject;
class LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;
class TESForm;
class BGSLocation;
class AIProcess;
class ActorMover;
class BGSKeyword;
class MovementControllerNPC;
class TESPackage;
class CombatController;
class TESFaction;
class BGSDialogueBranch;
class CastPowerItem;
class TESRace;
class Perks;
class BipedAnim;
class PlayerCharacter {
public:
    void AddPlayerLight(const NiPointer<NiLight>& aspLight, bool abFirstPerson);

    void* vtable;
    TESFileArray* SourceFiles_pArray;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* pPendingUnregistersA_pBuffer;
    void* unka0;
    void* unka8;
    void* unkb0;
    TESObjectCELL* pParentCell;
    void* unkc0;
    void* unkc8;
    void* unkd0;
    void* unkd8;
    TESBoundObject* data_pObjectReference;
    void* unke8;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    ExtraDataList* spExtraList_pPtr;
    void* unk108;
    void* unk110;
    void* pPostUpdateDispelList;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    void* unk198;
    void* unk1a0;
    void* unk1a8;
    void* unk1b0;
    void* unk1b8;
    void* unk1c0;
    void* unk1c8;
    void* unk1d0;
    void* unk1d8;
    void* unk1e0;
    void* unk1e8;
    void* unk1f0;
    void* unk1f8;
    void* unk200;
    void* unk208;
    void* unk210;
    void* unk218;
    void* unk220;
    void* unk228;
    void* unk230;
    void* unk238;
    void* unk240;
    void* unk248;
    void* unk250;
    void* unk258;
    void* unk260;
    void* unk268;
    void* unk270;
    void* unk278;
    void* unk280;
    void* unk288;
    void* unk290;
    void* unk298;
    void* unk2a0;
    void* unk2a8;
    void* unk2b0;
    void* unk2b8;
    void* unk2c0;
    void* unk2c8;
    void* unk2d0;
    void* unk2d8;
    void* unk2e0;
    void* unk2e8;
    TESForm* pEditorLocForm;
    BGSLocation* pEditorLocation;
    AIProcess* pCurrentProcess;
    ActorMover* pActorMover;
    BGSKeyword* pSpeakingAnimArchType;
    MovementControllerNPC* spMovementController_pPtr;
    TESPackage* pInitialPackage;
    CombatController* pCombatController;
    TESFaction* pVendorFaction;
    void* AVStorage_BaseValuesA_pBuffer;
    void* unk340;
    void* unk348;
    void* AVStorage_ModifiersA_pBuffer;
    void* unk358;
    void* unk360;
    void* unk368;
    BGSDialogueBranch* pExclusiveBranch;
    void* unk378;
    void* unk380;
    void* unk388;
    void* unk390;
    void* unk398;
    void* unk3a0;
    void* unk3a8;
    void* unk3b0;
    void* unk3b8;
    void* unk3c0;
    void* unk3c8;
    void* unk3d0;
    void* unk3d8;
    void* unk3e0;
    void* unk3e8;
    void* unk3f0;
    void* unk3f8;
    void* unk400;
    CastPowerItem* pCastPowerItems;
    TESForm* pSelectedPower;
    TESRace* pRace;
    Perks* pPerks;
    BipedAnim* spBiped_pPtr;
    void* unk430;
    void* unk438;
    void* unk440;
    void* unk448;
    void* unk450;
    void* unk458;
    void* unk460;
    void* unk468;
    void* unk470;
    void* unk478;
    void* unk480;
    void* unk488;
    void* unk490;
    void* unk498;
    void* unk4a0;
    void* unk4a8;
    void* unk4b0;
    void* unk4b8;
    void* unk4c0;
    void* unk4c8;
    void* unk4d0;
    void* unk4d8;
    void* unk4e0;
    void* pPendingRegistersA_pBuffer;
    void* unk4f0;
    void* unk4f8;
    void* unk500;
    void* unk508;
    void* unk510;
    void* unk518;
    void* unk520;
    void* pSinksA_pBuffer;
    void* unk530;
    void* unk538;
    void* unk540;
    void* unk548;
    void* unk550;
    void* unk558;
    void* unk560;
    void* unk568;
    void* unk570;
    void* unk578;
    void* unk580;
    void* unk588;
    void* unk590;
    void* unk598;
    void* unk5a0;
    void* unk5a8;
    void* unk5b0;
    void* unk5b8;
    void* unk5c0;
    void* unk5c8;
    void* unk5d0;
    void* unk5d8;
    void* unk5e0;
    void* unk5e8;
    void* unk5f0;
    void* unk5f8;
    void* unk600;
    void* unk608;
    void* unk610;
    void* unk618;
    void* unk620;
    void* unk628;
    void* unk630;
    void* unk638;
    void* unk640;
    void* unk648;
    void* CrimeGoldMap_pTerminator;
    void* unk658;
    void* CrimeGoldMap_pTable;
    void* unk668;
    void* unk670;
    void* unk678;
    void* StolenItemValueMap_pTerminator;
    void* unk688;
    void* StolenItemValueMap_pTable;
    void* unk698;
    void* unk6a0;
    void* unk6a8;
    void* unk6b0;
    void* unk6b8;
    void* unk6c0;
    void* unk6c8;
    void* unk6d0;
    void* unk6d8;
    void* FactionOwnerFriendsMap_pTerminator;
    void* unk6e8;
    void* FactionOwnerFriendsMap_pTable;
    void* unk6f8;
    void* unk700;
    void* unk708;
    void* unk710;
    void* unk718;
    void* unk720;
    void* unk728;
    void* unk730;
    void* CurrentMapMarkers_pBuffer;
    void* unk740;
    void* unk748;
    void* VelocityArray_pBuffer;
    void* unk758;
    void* unk760;
    void* RunesCast_pBuffer;
    void* unk770;
    void* unk778;
    void* pAnimationImageSpaceModifierA_pBuffer;
    void* unk788;
    void* unk790;
    void* pAnimationImageSpaceInstanceA_pBuffer;
    void* unk7a0;
    void* unk7a8;
    BSTArray<BSTTuple<NiPointer<NiLight>, bool> > PlayerLights;
};

// src: PC_PDB_2019 0x140ebabb0
void PlayerCharacter::AddPlayerLight(const NiPointer<NiLight>& aspLight, bool abFirstPerson)
{
    BSTTuple<NiPointer<NiLight>, bool> kLight(aspLight, abFirstPerson);
    if (PlayerLights.GetItemIndex(kLight) == 0xffffffff) {
        PlayerLights.Add(kLight);
    }
}
}   // namespace ns_PlayerCharacter_AddPlayerLight

// @f4 0x140ebada0  game/ai/PlayerCharacter.cpp:4043
namespace ns_PlayerCharacter_UpdateLastKnownGoodNavmeshPosition {


class NiPoint3A
{
public:
    NiPoint3A& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    float x;
    float y;
    float z;
    float pad;
};

class BSPathingLocation
{
public:
    BSPathingLocation();
    ~BSPathingLocation();

    NiPoint3 kLocation;
    uint8_t pad0C[0x1C];
    uint16_t usTriangleIndex;
    uint8_t pad2A[0x6];
};

class Actor;

class AIProcess
{
public:
    bool GetCachedPathingLocation(const Actor& arActor, BSPathingLocation& arLocation);
};

class Actor
{
public:
    uint8_t pad00[0x20];
    BSHandleRefObject refCountObj;
    uint8_t pad30[0x2D0];
    AIProcess* currentProcess;
    uint8_t pad308[0x408];
    NiPoint3A LastKnownGoodNavmeshPosition;

    void IncRefCount()
    {
        refCountObj.IncRefCount();
    }

    void DecRefCount()
    {
        refCountObj.DecRefCount();
    }

    bool GetMount(NiPointer<Actor>& arMount) const;
};

class PlayerCharacter : public Actor
{
public:
    void UpdateLastKnownGoodNavmeshPosition();
};

// src: PC_PDB_2019 0x140ebada0
void PlayerCharacter::UpdateLastKnownGoodNavmeshPosition()
{
    NiPointer<Actor> spactorToMove;
    if (!GetMount(spactorToMove))
    {
        spactorToMove = this;
    }

    BSPathingLocation pathingLoc;
    currentProcess->GetCachedPathingLocation(*this, pathingLoc);
    if (pathingLoc.usTriangleIndex != 0xFFFF)
    {
        LastKnownGoodNavmeshPosition = pathingLoc.kLocation;
    }
}
}   // namespace ns_PlayerCharacter_UpdateLastKnownGoodNavmeshPosition

// @f4 0x140ebc170  game/ai/PlayerCharacter.cpp:12538
namespace ns_PlayerCharacter_ProcessEvent_TESHitEvent {
class ActorValueInfo;
class TESObjectREFR : public TESForm {
public:
    struct Methods {
        void* formAndReferenceMethods[192];
        bool (*IsDead)(const TESObjectREFR*, bool);
        void* actorMethods[71];
        void (*UseSkill)(TESObjectREFR*, ActorValueInfo*, float, TESForm*);
    };
    const Methods* MethodsTable() const { return *reinterpret_cast<const Methods* const*>(this); }
    const char* GetDisplayFullName();
};
class TESObjectWEAP : public TESForm {
public:
    char weaponComponents[0x198-0x20];
    struct Data { char properties[0x137]; char eType; } WeaponData;
};
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long refCount;
};
class BGSObjectInstance {
public:
    BGSObjectInstance(const BGSObjectInstance&);
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
    ~BGSObjectInstance() {
        TBO_InstanceData* data = spInstanceData;
        if (data && !_InterlockedDecrement(&data->refCount)) delete data;
    }
};
struct HitData {
    enum FlagIndex { CriticalHit = 3, SneakAttack = 11 };
    char impactAndSource[0x58];
    BGSObjectInstance Weapon;
    char damageValues[0xb0-0x68];
    float fSneakAttackBonus;
    char damageMultipliers[0xc4-0xb4];
    unsigned uiFlags;
    bool HasFlag(unsigned bit) const { return ((uiFlags >> bit) & 1) != 0; }
};
class TESHitEvent {
public:
    TESObjectREFR* GetTarget() const;
    TESObjectREFR* GetCause() const;
    HitData hitData;
    char remainingHitDataAndHandles[0x100-sizeof(HitData)];
    bool bUsesHitData;
};
enum BSEventNotifyControl { kContinue, kStop };
template<class Event> class BSTEventSource;
template<class Event> class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const Event&, BSTEventSource<Event>*);
};
class Actor : public TESObjectREFR {
public:
    char actorState[0x490-sizeof(TESForm)];
};
class MenuOpenCloseEvent;
class MenuModeChangeEvent;
class UserEventEnabledEvent;
class OtherEventEnabledEvent;
class PlayerCharacter : public Actor, public BSTEventSink<MenuOpenCloseEvent>,
    public BSTEventSink<MenuModeChangeEvent>, public BSTEventSink<UserEventEnabledEvent>,
    public BSTEventSink<OtherEventEnabledEvent>, public BSTEventSink<TESHitEvent> {
protected:
    virtual BSEventNotifyControl ProcessEvent(const TESHitEvent&, BSTEventSource<TESHitEvent>*);
};
extern SettingT<GameSettingCollection> sCriticalStrike, sSuccessfulSneakAttackMain, sSuccessfulSneakAttackEnd;
extern SettingT<GameSettingCollection> fSneakAttackSkillUsageMelee, fSneakAttackSkillUsageRanged;
class ActorValue { public: char skills[0x228]; ActorValueInfo* pSNEAK; };
namespace SendHUDMessage { void ShowHUDMessage(const char*, const char*, bool, bool); }
extern void SendHUDMessage_ShowHitIndicator();
extern int FormatTextBuffer(char*, size_t, const char*, ...);
namespace CriticalHitEvent {
struct Event { PlayerCharacter* attacker; TESForm* weapon; bool sneak; };
}
template<class Event> class BSTEventSource { public: void Notify(const Event&); };
extern BSTEventSource<CriticalHitEvent::Event>& CriticalHitEvent_QEventSource();

namespace CriticalHitEvent {
inline void Send(PlayerCharacter* attacker, TESForm* weapon, bool sneak) {
    if (attacker) {
        Event event = {attacker, weapon, sneak};
        CriticalHitEvent_QEventSource().Notify(event);
    }
}
}

// src: PC_PDB_2019 0x140ebc170
BSEventNotifyControl PlayerCharacter::ProcessEvent(const TESHitEvent& arEvent, BSTEventSource<TESHitEvent>*) {
    TESObjectREFR* target = arEvent.GetTarget();
    if (target && this == arEvent.GetCause() && this != target &&
        (target->cFormType == 65 ? target : 0) && !target->MethodsTable()->IsDead(target, false) && arEvent.bUsesHitData) {
        if (arEvent.hitData.HasFlag(HitData::CriticalHit)) {
            char pstring[500] = "";
            const char* message = sCriticalStrike.uValue.str;
            FormatTextBuffer(pstring, sizeof(pstring), "%s %s", message, target->GetDisplayFullName());
            SendHUDMessage::ShowHUDMessage(pstring, "UISneakAttack", true, true);
            CriticalHitEvent::Send(this, arEvent.hitData.Weapon.pObject, false);
        }
        if (arEvent.hitData.HasFlag(HitData::SneakAttack)) {
            char pstring[500] = "";
            BGSObjectInstance weapon(arEvent.hitData.Weapon);
            TESObjectWEAP* pweap = static_cast<TESObjectWEAP*>(weapon.pObject);
            float usage = pweap && pweap->WeaponData.eType == 7 ? fSneakAttackSkillUsageRanged.uValue.f : fSneakAttackSkillUsageMelee.uValue.f;
            ActorValueInfo* skill = BSTSingletonImplicit<ActorValue>::QInstance().pSNEAK;
            MethodsTable()->UseSkill(this, skill, usage, pweap);
            FormatTextBuffer(pstring, sizeof(pstring), "%s %.1f%s", sSuccessfulSneakAttackMain.uValue.str,
                arEvent.hitData.fSneakAttackBonus, sSuccessfulSneakAttackEnd.uValue.str);
            SendHUDMessage::ShowHUDMessage(pstring, "UISneakAttack", true, true);
            CriticalHitEvent::Send(this, weapon.pObject, true);
        }
        SendHUDMessage_ShowHitIndicator();
    }
    return kContinue;
}
}   // namespace ns_PlayerCharacter_ProcessEvent_TESHitEvent

// @f4 0x140ebc3f0  game/ai/PlayerCharacter.cpp:12691
#pragma push_macro("REFR_SLOT")
#pragma push_macro("REFR_SLOTS")
namespace ns_PlayerCharacter_ProcessEvent_UserEventEnabledEvent {
enum BSEventNotifyControl { kContinue };
enum DEFAULT_OBJECT { kActionSheathe = 0x39 };
enum ACTOR_ACTION_TYPE { kMovementAction = 1 };

class ActionInput {
public:
    enum ACTIONPRIORITY { kNormal = 1 };
};

class PlayerControls {
public:
    bool DoAction(DEFAULT_OBJECT action, ActionInput::ACTIONPRIORITY priority);
};

class TESObjectREFR;
class BGSScene {
public:
    void EvaluateOutsideActorAction(const TESObjectREFR* actor, ACTOR_ACTION_TYPE type, bool disabled);
};


class UserEventEnabledEvent {
public:
    enum Flag { kMovement = 1, kFighting = 0x40, kSneaking = 0x80 };
    uint32_t enabled;
    uint32_t previouslyEnabled;
    uint32_t reason;
};

template <class T> class BSTEventSource {
public:
    void Notify(const T& event);
};

template <class T> class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& event, BSTEventSource<T>* source) = 0;
};

struct PickRefStateChangedEvent {
    bool refresh;
    bool force;
};

class BSTGlobalEvent {
public:
    template <class T> class EventSource {
    public:
        EventSource(void* registrar);

        char registration[0x10];
        BSTEventSource<T> source;
    };
    char header[0x10];
    char registrar;
};

typedef BSTGlobalEvent::EventSource<PickRefStateChangedEvent> PickRefEventSource;
extern "C" BSTGlobalEvent* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern "C" PickRefEventSource* BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent;
extern "C" char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PickRefStateChangedEvent[];
extern "C" PlayerControls* BSTSingletonSDMBase_pinstanceS_PlayerControls;

class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    // The inherited virtual methods before the scene accessor.
#define REFR_SLOT(n) virtual void ReservedReferenceMethod##n()
#define REFR_SLOTS(n) REFR_SLOT(n##0); REFR_SLOT(n##1); REFR_SLOT(n##2); REFR_SLOT(n##3); REFR_SLOT(n##4); REFR_SLOT(n##5); REFR_SLOT(n##6); REFR_SLOT(n##7); REFR_SLOT(n##8); REFR_SLOT(n##9)
    REFR_SLOTS(0);
    REFR_SLOTS(1);
    REFR_SLOTS(2);
    REFR_SLOTS(3);
    REFR_SLOTS(4);
    REFR_SLOTS(5);
    REFR_SLOTS(6);
    REFR_SLOTS(7);
    REFR_SLOTS(8);
    REFR_SLOT(90);
#undef REFR_SLOTS
#undef REFR_SLOT
    virtual BGSScene* GetCurrentScene();
};

class Actor : public TESObjectREFR {
public:
    void StopSneaking();
    int GetWeaponState() const { return weaponState; }

protected:
    char referenceState[0x134 - sizeof(TESObjectREFR)];
    uint32_t stateFlag : 1;
    uint32_t weaponState : 3;
    uint32_t otherStateFlags : 28;
    char actorProcessState[0x300 - 0x138];
    AIProcess* currentProcess;
    char otherActorState[0x4a0 - 0x308];
};

class PlayerCharacter : public Actor, public BSTEventSink<UserEventEnabledEvent> {
protected:
    virtual BSEventNotifyControl ProcessEvent(const UserEventEnabledEvent& event, BSTEventSource<UserEventEnabledEvent>* source);
};

// src: PC_PDB_2019 0x140ebc3f0
BSEventNotifyControl PlayerCharacter::ProcessEvent(const UserEventEnabledEvent& arEvent, BSTEventSource<UserEventEnabledEvent>*)
{
    if (arEvent.reason != 2) {
        if (!(arEvent.enabled & UserEventEnabledEvent::kSneaking))
            StopSneaking();
        if (!(arEvent.enabled & UserEventEnabledEvent::kFighting) && (arEvent.previouslyEnabled & UserEventEnabledEvent::kFighting) && GetWeaponState() >= 3)
            BSTSingletonSDMBase_pinstanceS_PlayerControls->DoAction(kActionSheathe, ActionInput::kNormal);
    }

    AIProcess* process = currentProcess;
    if (process) {
        const bool wasMoving = (arEvent.previouslyEnabled & UserEventEnabledEvent::kMovement) != 0;
        const bool canMove = (arEvent.enabled & UserEventEnabledEvent::kMovement) != 0;
        if (arEvent.reason == 3 || process->GetIgnoringCombat()) {
            BGSScene* scene = GetCurrentScene();
            if (!canMove && wasMoving) {
                if (scene)
                    scene->EvaluateOutsideActorAction(this, kMovementAction, true);
                process->SetIgnoringCombat(true);
            } else if (canMove && !wasMoving) {
                if (scene)
                    scene->EvaluateOutsideActorAction(this, kMovementAction, false);
                process->SetIgnoringCombat(false);
            }
        }
    }

    PickRefStateChangedEvent refresh = {true, true};
    PickRefEventSource* source = BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent;
    if (!source) {
        source = new (BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PickRefStateChangedEvent) PickRefEventSource(&BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->registrar);
        BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent = source;
    }
    source->source.Notify(refresh);
    return kContinue;
}
}   // namespace ns_PlayerCharacter_ProcessEvent_UserEventEnabledEvent
#pragma pop_macro("REFR_SLOT")
#pragma pop_macro("REFR_SLOTS")

// @f4 0x140ebd5d0  game/ai/PlayerCharacter.cpp:12178
#pragma push_macro("RESERVED_128")
#pragma push_macro("RESERVED_16")
#pragma push_macro("RESERVED_2")
#pragma push_macro("RESERVED_32")
#pragma push_macro("RESERVED_4")
#pragma push_macro("RESERVED_64")
#pragma push_macro("RESERVED_8")
#pragma push_macro("RESERVED_SLOT")
namespace ns_PlayerCharacter_UpdateWhenAIControlledOrDead {
class Actor;
class TESObjectREFR;
class TESObjectCELL;
class AIProcess;

// Virtual slots outside the parts of the interfaces used here.
#define RESERVED_SLOT(prefix, n) virtual void prefix##n();
#define RESERVED_2(p, n) RESERVED_SLOT(p, n##0) RESERVED_SLOT(p, n##1)
#define RESERVED_4(p, n) RESERVED_2(p, n##0) RESERVED_2(p, n##1)
#define RESERVED_8(p, n) RESERVED_4(p, n##0) RESERVED_4(p, n##1)
#define RESERVED_16(p, n) RESERVED_8(p, n##0) RESERVED_8(p, n##1)
#define RESERVED_32(p, n) RESERVED_16(p, n##0) RESERVED_16(p, n##1)
#define RESERVED_64(p, n) RESERVED_32(p, n##0) RESERVED_32(p, n##1)
#define RESERVED_128(p, n) RESERVED_64(p, n##0) RESERVED_64(p, n##1)

class TESForm {
    RESERVED_128(FormVirtual, 0)
    RESERVED_8(FormVirtual, 10)
    RESERVED_4(FormVirtual, 110)
    RESERVED_2(FormVirtual, 1110)
    char formData[0x18];
};


class ReferenceEventSinks {
protected:
    virtual ~ReferenceEventSinks();
    uint64_t eventSinks[3];
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* keyword, const void* context) const;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject, public ReferenceEventSinks, public IKeywordFormBase {
public:
    void ReenableInputForPlayer();
    void SetNoCollision(bool disabled);

protected:
    char referenceData[0x60];
    TESObjectCELL* parentCell;
    char referenceTail[0x50];
};


enum SIT_SLEEP_STATE {
    kNormal = 0,
    kWaitingToSit = 2,
    kSitting = 3,
    kWaitingToSleep = 6,
    kSleeping = 7
};

enum FLY_STATE : unsigned {
    kNotFlying = 0,
    kLanded = 5
};

enum LIFE_STATE : unsigned {
    kDying = 1,
    kDead = 2
};

class ActorState {
    RESERVED_32(StateVirtual, 0)
    RESERVED_4(StateVirtual, 10)

public:
    virtual SIT_SLEEP_STATE DoGetSitSleepState() const;

    FLY_STATE GetFlyState() const { return flyState; }
    LIFE_STATE GetLifeState() const { return lifeState; }
    unsigned GetFurnitureState() const { return furnitureState; }

private:
    unsigned movementModes : 14;
    FLY_STATE flyState : 3;
    LIFE_STATE lifeState : 4;
    unsigned otherMovementModes : 11;
    unsigned otherState : 18;
    unsigned furnitureState : 2;
    unsigned otherState2 : 12;
};

template <class T>
class NiPointer {
public:
    enum OWNERSHIP { kAdoptReference };

    NiPointer() : pointer(0) {}
    NiPointer(T* ownedReference, OWNERSHIP) : pointer(ownedReference) {}
    ~NiPointer() {
        if (pointer) {
            pointer->DecRefCount();
        }
    }
    T* get() const { return pointer; }
    operator T*() const { return pointer; }
    T* operator->() const { return pointer; }

private:
    NiPointer(const NiPointer&);
    NiPointer& operator=(const NiPointer&);

    T* pointer;
};

struct SmartPtr {
    TESObjectREFR* pointer;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy>
class BSTSmartPointer {
public:
    T* get() const { return pointer; }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

struct BSPathingFaceTarget {
    enum MODE : unsigned { kNone = 0 };

    MODE mode;
    NiPoint3 position;
    float yaw;
    float leftTolerance;
    float rightTolerance;
};


class IMovementSetState : public IMovementInterface {
public:
    virtual void SetFaceTargetWithBlend(const BSPathingFaceTarget& target, float speed, float duration);
    virtual void SetFaceTarget(const BSPathingFaceTarget& target);
};

class MovementControllerNPC {
public:
    RESERVED_SLOT(ControllerVirtual, 0)
    RESERVED_SLOT(ControllerVirtual, 1)
    RESERVED_SLOT(ControllerVirtual, 2)
    virtual IMovementInterface* GetInterface(const BSFixedString& name);
    void SetControlsDriven();
    void SetAIDriven();
};

class TESPackage {
public:
    enum PACKAGE_TYPE : unsigned char { kGetUp = 0x1a };

    char packageData[0x24];
    PACKAGE_TYPE type;
};

class AIProcess {
public:
    bool IsCurrentFurnitureSubgraphFinishedLoading(const Actor& actor) const;
    bool IsInstantInteractionInProgress() const;
    bool IsPackageDone(Actor* actor) const;
    void ClearRunOncePackage(Actor& actor);
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState {
public:
    virtual bool ShouldProcessInSpecialCamera() const;
    RESERVED_32(ActorVirtual, 0)
    RESERVED_16(ActorVirtual, 10)
    RESERVED_SLOT(ActorVirtual, 110)
    virtual bool IsDead(bool dying) const;
    RESERVED_4(ActorVirtual, 1110)
    RESERVED_2(ActorVirtual, 11110)
    RESERVED_SLOT(ActorVirtual, 111110)
    virtual void SetPlayerControlsEnabled(bool enabled);
    virtual void Update(float delta);

    bool GetMount(NiPointer<Actor>& mount) const;
    bool MountIsOnGroundOrAbsent(NiPointer<Actor>& mount) const {
        return !GetMount(mount) || mount->GetFlyState() == kNotFlying || mount->GetFlyState() == kLanded;
    }
    const BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount>& QMovementControllerNPC() const;
    void HandleFailedInteractionPackage();
    void StopInteractingQuick(bool stopAnimation, bool resetInteraction, bool force);
    void StopSprinting();
    void Process(float delta);
    bool DetachCharController();

protected:
    char actorData[0x198];
    uint32_t actorStatusFlags;
    char processData[0x2c];
    AIProcess* currentProcess;
    char actorTail[0x2a8];
};

#undef RESERVED_SLOT
#undef RESERVED_2
#undef RESERVED_4
#undef RESERVED_8
#undef RESERVED_16
#undef RESERVED_32
#undef RESERVED_64
#undef RESERVED_128

class PlayerCharacter : public Actor {
public:
    void UpdateCamera();
    void SetAIControlledToPosition(bool controlled);
    void SetAIControlledFromPosition(bool controlled);
    void SetAIControlledPackage(bool controlled);

protected:
    void UpdateWhenAIControlledOrDead(float delta);

private:
    char playerData[0x780];
    TESObjectREFR* packageDoor;
    char playerTail[0xc5];
    struct ToPositionFlags {
        unsigned char otherFlags : 7;
        bool aiControlled : 1;
    } toPosition;
    struct ControlFlags {
        bool fromPosition : 1;
        bool byPackage : 1;
        unsigned char otherFlags : 6;
    } aiControl;
};

class PlayerControls {
public:
    char controlsData[0x88];
    bool sprinting;
};

class TESCameraState {
public:
    char stateData[0x20];
    unsigned id;
};

class PlayerCamera {
public:
    char cameraData[0x28];
    TESCameraState* currentState;
    void StopFurnitureMode(bool force);
    bool QCameraAtLeast(unsigned id) const { return currentState ? currentState->id >= id : false; }

private:
    friend class PlayerCharacter;
    bool QCameraEquals(unsigned id) const;
};


class BGSSaveLoadManager {
public:
    enum QUEUED_TASK { kReloadLatestSave = 4 };

    bool HasMostRecentSaveGame();
    void QueueSaveLoadTask(QUEUED_TASK task);
};

class Main {
public:
    char mainData[0x25];
    bool returnToMainMenu;
};

enum WARNING_TYPES { kReloadAfterDeath = 0x1a };

class IMessageBoxCallback {
public:
    IMessageBoxCallback() : refCount(0) {}
    virtual ~IMessageBoxCallback();
    virtual void Run(unsigned char button) = 0;

private:
    unsigned refCount;
};

void* AllocateDefaultAlignedBytes(size_t size);

class DefaultMessageBoxCallback : public IMessageBoxCallback {
public:
    typedef void (*Callback)(unsigned char);

    explicit DefaultMessageBoxCallback(Callback function) : function(function) {}
    virtual ~DefaultMessageBoxCallback();
    virtual void Run(unsigned char button);
    void* operator new(size_t size) throw() { return AllocateDefaultAlignedBytes(size); }

private:
    Callback function;
};

class MessageMenuManager {
public:
    void Create(const char* title, const char* detail, IMessageBoxCallback* callback, WARNING_TYPES warning,
                const char* first, const char* second, const char* third, const char* fourth, bool allowCancel);
};

class BGSOpenCloseForm {
public:
    static bool SetOpenState(TESObjectREFR* reference, bool open, bool immediate);
};

class TESObjectCELL {
public:
    void AttachObjectToMultibounds(TESObjectREFR* reference, bool add, bool updateBounds);
};

namespace PowerArmor {
void SwitchToPowerArmor(Actor& actor, TESObjectREFR* reference, bool force);
}

TESPackage* AIProcess_GetPackageThatIsRunning_2(const AIProcess* process);
TESPackage* AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(const AIProcess* process);
bool Actor_IsPathingComplete(const Actor* actor);
const BGSKeyword* PowerArmor_GetFurnitureKeyword();
extern const char str_empty[];
unsigned* AIProcess_GetCurrentFurnitureHandle(void* process, unsigned* handle);
bool ResolveHandle(const unsigned* handle, SmartPtr& reference);
void PlayerCharacter_DeathMenu(unsigned char button);

extern float fAiControlTimer;
extern bool bShowDeathMessage;
extern const BSFixedString IMovementSetState_TypeString;
extern const NiPoint3 NiPoint3_INFINITY_POINT3;
extern SettingT<GameSettingCollection> fTimerForPlayerFurnitureEnter;
extern SettingT<GameSettingCollection> fPlayerDeathReloadTime;
extern float fplayerDeathReloadTime;
extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern PlayerControls* BSTSingletonSDMBase_pinstanceS_PlayerControls;
extern SubtitleManager* BSTSingletonSDMBase_pinstanceS_SubtitleManager;
extern BGSSaveLoadManager* pSaveLoadManager;
extern Main* appMain;
extern MessageMenuManager* BSTSingletonSDMBase_pinstanceS_MessageMenuManager;
extern SettingT<GameSettingCollection> sMiscPlayerDeadLoadOption;
extern SettingT<GameSettingCollection> sMiscPlayerDeadMenuOption;
extern SettingT<GameSettingCollection> sMiscPlayerDeadMessage;

inline void PlayerCharacter::SetAIControlledToPosition(bool controlled) {
    ToPositionFlags flags = toPosition;
    if (flags.aiControlled && !controlled) {
        fAiControlTimer = 0.0f;
    }
    if (controlled) {
        actorStatusFlags &= ~0x10000u;
    }
    flags.aiControlled = controlled;
    toPosition = flags;
    SetPlayerControlsEnabled(!aiControl.fromPosition && !toPosition.aiControlled && !aiControl.byPackage);
}

inline void PlayerCharacter::SetAIControlledFromPosition(bool controlled) {
    ControlFlags flags = aiControl;
    if (flags.fromPosition && !controlled) {
        fAiControlTimer = 0.0f;
    }
    flags.fromPosition = controlled;
    aiControl = flags;
    if (controlled) {
        actorStatusFlags &= ~0x10000u;
    }
    SetPlayerControlsEnabled(!aiControl.fromPosition && !toPosition.aiControlled && !aiControl.byPackage);
}

inline void PlayerCharacter::SetAIControlledPackage(bool controlled) {
    if (controlled) {
        QMovementControllerNPC()->SetAIDriven();
        StopSprinting();
        BSTSingletonSDMBase_pinstanceS_PlayerControls->sprinting = false;
    } else {
        ReenableInputForPlayer();
        QMovementControllerNPC()->SetControlsDriven();
    }
    aiControl.byPackage = controlled;
}

// src: PC_PDB_2019 0x140ebd5d0
void PlayerCharacter::UpdateWhenAIControlledOrDead(float afDelta) {
    const SIT_SLEEP_STATE sitSleep = DoGetSitSleepState();
    if (toPosition.aiControlled) {
        NiPointer<Actor> spmount;
        if (MountIsOnGroundOrAbsent(spmount) &&
            !aiControl.byPackage &&
            (GetFurnitureState() != 1 || currentProcess->IsCurrentFurnitureSubgraphFinishedLoading(*this))) {
            fAiControlTimer += afDelta;
        }
        if ((currentProcess->IsPackageDone(this) ||
             ((sitSleep == kWaitingToSit || sitSleep == kSitting || sitSleep == kSleeping) || !AIProcess_GetPackageThatIsRunning_2(currentProcess))) &&
            !currentProcess->IsInstantInteractionInProgress()) {
            SetAIControlledToPosition(false);
            if (AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(currentProcess) && AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(currentProcess)->type != TESPackage::kGetUp) {
                currentProcess->ClearRunOncePackage(*this);
            }
            if (GetFurnitureState() == 0) {
                SetAIControlledPackage(false);
            }
        }
        if (Actor_IsPathingComplete(this) && aiControl.byPackage && QMovementControllerNPC().get()) {
            IMovementSetState* const setState =
                static_cast<IMovementSetState*>(QMovementControllerNPC()->GetInterface(IMovementSetState_TypeString));
            if (setState) {
                const BSPathingFaceTarget noTarget = {BSPathingFaceTarget::kNone, NiPoint3_INFINITY_POINT3, 0.0f, FLT_MAX, FLT_MAX};
                setState->SetFaceTarget(noTarget);
            }
        }
    } else if (aiControl.fromPosition) {
        NiPointer<Actor> spmount;
        if (MountIsOnGroundOrAbsent(spmount)) {
            fAiControlTimer += afDelta;
        }
        if (sitSleep == kNormal && !currentProcess->IsInstantInteractionInProgress()) {
            SetAIControlledFromPosition(false);
            if (AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(currentProcess) && AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(currentProcess)->type == TESPackage::kGetUp) {
                currentProcess->ClearRunOncePackage(*this);
            }
        }
    }

    if (fAiControlTimer > fTimerForPlayerFurnitureEnter.uValue.f &&
        (sitSleep == kNormal || (aiControl.fromPosition && sitSleep == kSitting))) {
        unsigned furnitureHandle;
        const unsigned* handle = AIProcess_GetCurrentFurnitureHandle(currentProcess, &furnitureHandle);
        SmartPtr spref = {0};
        ResolveHandle(handle, spref);
        const NiPointer<TESObjectREFR> furniture(spref.pointer, NiPointer<TESObjectREFR>::kAdoptReference);
        if (furniture) {
            furniture->ReenableInputForPlayer();
            const BGSKeyword* const powerArmorKeyword = PowerArmor_GetFurnitureKeyword();
            if (furniture->HasKeyword(powerArmorKeyword, nullptr)) {
                PowerArmor::SwitchToPowerArmor(*this, furniture, false);
            }
        }
        HandleFailedInteractionPackage();
        if (IsDead(false) || sitSleep == kNormal) {
            currentProcess->ClearRunOncePackage(*this);
            SetAIControlledToPosition(false);
            SetAIControlledPackage(false);
        }
        BSTSingletonSDMBase_pinstanceS_PlayerCamera->StopFurnitureMode(false);
        StopInteractingQuick(true, true, true);
        fAiControlTimer = 0.0f;
        return;
    }

    if (!BSTSingletonSDMBase_pinstanceS_PlayerCamera->QCameraEquals(5)) {
        const PlayerCamera* const camera = BSTSingletonSDMBase_pinstanceS_PlayerCamera;
        const bool specialCamera = camera->QCameraAtLeast(8) || camera->QCameraEquals(7);
        if (!specialCamera || ShouldProcessInSpecialCamera()) {
            Process(afDelta);
        }
    }

    const float deathReloadDelay = fPlayerDeathReloadTime.uValue.f;
    if (deathReloadDelay > 0.0f) {
        const LIFE_STATE lifeState = GetLifeState();
        if (lifeState == kDying || lifeState == kDead) {
            if (!(fplayerDeathReloadTime >= 0.0f)) {
                fplayerDeathReloadTime = deathReloadDelay;
            }
            fplayerDeathReloadTime -= afDelta;
            if (!(fplayerDeathReloadTime >= 0.0f)) {
                fplayerDeathReloadTime = -1.0f;
                BSTSingletonSDMBase_pinstanceS_SubtitleManager->KillSubtitles();
                if (pSaveLoadManager->HasMostRecentSaveGame()) {
                    pSaveLoadManager->QueueSaveLoadTask(BGSSaveLoadManager::kReloadLatestSave);
                } else {
                    appMain->returnToMainMenu = true;
                }
            }
        } else {
            fplayerDeathReloadTime = -1.0f;
        }
    } else if (GetLifeState() == kDead && !bShowDeathMessage) {
        DetachCharController();
        if (pSaveLoadManager->HasMostRecentSaveGame()) {
            DefaultMessageBoxCallback* callback = new DefaultMessageBoxCallback(PlayerCharacter_DeathMenu);
            BSTSingletonSDMBase_pinstanceS_MessageMenuManager->Create(str_empty, sMiscPlayerDeadMessage.uValue.str, callback, kReloadAfterDeath,
                                  sMiscPlayerDeadLoadOption.uValue.str, sMiscPlayerDeadMenuOption.uValue.str, 0, 0,
                                  false);
        } else if (!pSaveLoadManager->HasMostRecentSaveGame()) {
            appMain->returnToMainMenu = true;
        }
        bShowDeathMessage = true;
    }

    Actor::Update(afDelta);
    UpdateCamera();
    if (parentCell) {
        parentCell->AttachObjectToMultibounds(this, true, false);
    }
    if (packageDoor && currentProcess->IsPackageDone(this)) {
        BGSOpenCloseForm::SetOpenState(packageDoor, false, true);
        packageDoor = 0;
        SetAIControlledPackage(false);
        SetNoCollision(false);
    }
}
}   // namespace ns_PlayerCharacter_UpdateWhenAIControlledOrDead
#pragma pop_macro("RESERVED_128")
#pragma pop_macro("RESERVED_16")
#pragma pop_macro("RESERVED_2")
#pragma pop_macro("RESERVED_32")
#pragma pop_macro("RESERVED_4")
#pragma pop_macro("RESERVED_64")
#pragma pop_macro("RESERVED_8")
#pragma pop_macro("RESERVED_SLOT")

// @f4 0x140ebf810  game/ai/PlayerCharacter.cpp:5518
#pragma push_macro("CH")
namespace ns_PlayerCharacter_CreateAnimationChannels {
class PlayerCharacter;

extern bool Actor_CreateAnimationChannels(void *self, void *arChannelA);
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);
extern void *MemoryManager_Allocate(MemoryManager *self, unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired);
extern unsigned int BSTArray_Add_PlayerPitchDeltaSmoothedChannel(void *self, void *aP0);
extern unsigned int BSTArray_Add_PlayerDirectionSmoothedChannel(void *self, void *aP0);
extern unsigned int BSTArray_Add_PlayerFirstSpeedSmoothedChannel(void *self, void *aP0);
extern unsigned int BSTArray_Add_PlayerControllerXSumChannel(void *self, void *aP0);
extern unsigned int BSTArray_Add_PlayerControllerYSumChannel(void *self, void *aP0);
extern unsigned int BSTArray_Add_PlayerControllerYSmoothedChannel(void *self, void *aP0);
extern unsigned int BSTArray_Add_PlayerControllerXSmoothedChannel(void *self, void *aP0);
extern unsigned int BSTArray_Add_PlayerControllerXRawChannel(void *self, void *aP0);
extern unsigned int BSTArray_Add_PlayerControllerYRawChannel(void *self, void *aP0);

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class BSFixedString {
public:
    BSFixedString(const char *s);
    BSFixedString(const BSFixedString &o);
    ~BSFixedString();
    const char *data;
};

struct BSTSmartPointerIntrusiveRefCount {
    BSTSmartPointerIntrusiveRefCount() : refCount(0) {}
    uint32_t refCount;
};

class BSAnimationGraphChannel : public BSTSmartPointerIntrusiveRefCount {
public:
    BSAnimationGraphChannel(const BSFixedString &n) : name(n), iValue(0) {}
    virtual ~BSAnimationGraphChannel();
    static void *operator new(size_t size) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate((MemoryManager *)MemoryManager_Instance_cbuffer, size, 0, false);
    }
    BSFixedString name;
    uint32_t iValue;
};

template <class A, class T> class PlayerPitchDeltaSmoothedChannel {
public:
    PlayerPitchDeltaSmoothedChannel();
    virtual ~PlayerPitchDeltaSmoothedChannel();
    char pad[0x18];
};
template <class A, class T> class PlayerDirectionSmoothedChannel {
public:
    PlayerDirectionSmoothedChannel();
    float pad[2];
};
template <class A, class T> class PlayerFirstSpeedSmoothedChannel {
public:
    PlayerFirstSpeedSmoothedChannel();
    virtual ~PlayerFirstSpeedSmoothedChannel();
    char pad[0x20];
};
template <class A, class T> class PlayerControllerXSumChannel {
public:
    PlayerControllerXSumChannel();
    float pad[2];
};
template <class A, class T> class PlayerControllerYSumChannel {
public:
    PlayerControllerYSumChannel();
    float pad[2];
};
template <class A, class T> class PlayerControllerYSmoothedChannel {
public:
    PlayerControllerYSmoothedChannel();
    virtual ~PlayerControllerYSmoothedChannel();
    char pad[0x18];
};
template <class A, class T> class PlayerControllerXSmoothedChannel {
public:
    PlayerControllerXSmoothedChannel();
    virtual ~PlayerControllerXSmoothedChannel();
    char pad[0x18];
};
template <class A, class T> class PlayerControllerXRawChannel {};
template <class A, class T> class PlayerControllerYRawChannel {};

template <class A, class T, template <class, class> class Impl>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel, public Impl<A, T> {
public:
    __forceinline BSTAnimationGraphDataChannel(const BSFixedString &n, A *o) : BSAnimationGraphChannel(n), owner(o) { iValue = 0; }
    A *owner;
};

#define CH(Impl) BSTAnimationGraphDataChannel<Actor, float, Impl>

bool PlayerCharacter_CreateAnimationChannels(PlayerCharacter* self, void *arChannelA) {
    char *base = (char *)self;
    if (Actor_CreateAnimationChannels(self, arChannelA)) {
    BSTArray_Add_PlayerPitchDeltaSmoothedChannel(arChannelA, new CH(PlayerPitchDeltaSmoothedChannel)(BSFixedString("PitchDeltaSmoothed"), (Actor *)(base - 0x48)));
    BSTArray_Add_PlayerDirectionSmoothedChannel(arChannelA, new CH(PlayerDirectionSmoothedChannel)(BSFixedString("DirectionSmoothed"), (Actor *)(base - 0x48)));
    BSTArray_Add_PlayerFirstSpeedSmoothedChannel(arChannelA, new CH(PlayerFirstSpeedSmoothedChannel)(BSFixedString("FirstPersonSpeedSmoothed"), (Actor *)(base - 0x48)));
    BSTArray_Add_PlayerControllerXSumChannel(arChannelA, new CH(PlayerControllerXSumChannel)(BSFixedString("fControllerXSum"), (Actor *)(base - 0x48)));
    BSTArray_Add_PlayerControllerYSumChannel(arChannelA, new CH(PlayerControllerYSumChannel)(BSFixedString("fControllerYSum"), (Actor *)(base - 0x48)));
    BSTArray_Add_PlayerControllerYSmoothedChannel(arChannelA, new CH(PlayerControllerYSmoothedChannel)(BSFixedString("fControllerYSmoothed"), (Actor *)(base - 0x48)));
    BSTArray_Add_PlayerControllerXSmoothedChannel(arChannelA, new CH(PlayerControllerXSmoothedChannel)(BSFixedString("fControllerXSmoothed"), (Actor *)(base - 0x48)));
    BSTArray_Add_PlayerControllerXRawChannel(arChannelA, new CH(PlayerControllerXRawChannel)(BSFixedString("fControllerXRaw"), (Actor *)(base - 0x48)));
    BSTArray_Add_PlayerControllerYRawChannel(arChannelA, new CH(PlayerControllerYRawChannel)(BSFixedString("fControllerYRaw"), (Actor *)(base - 0x48)));
    return true;
    }
    return false;
}
}   // namespace ns_PlayerCharacter_CreateAnimationChannels
#pragma pop_macro("CH")

// @f4 0x140ec01a0  game/ai/PlayerCharacter.cpp:5785
namespace ns_PlayerCharacter_SetAnimationGraphManagerImpl {
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* get() const { return pPtr; }

private:
    T* pPtr;
};

extern "C" void BSTArrayBase_ctor(BSTArrayBase*);
extern "C" void BSTArrayBase_dtor(BSTArrayBase*);
extern "C" bool BSTArrayBase_InitialReserve(BSTArrayBase*, const BSTArrayBase::IAllocatorFunctor&, unsigned int, unsigned int);

class BSScrapArrayAllocator {
protected:
    BSScrapArrayAllocator() : scrapHeap(nullptr), data(nullptr), capacity(0) {}

    ScrapHeap* scrapHeap;
    void* data;
    unsigned int capacity;

public:
    void Deallocate();
};

template <class T>
class BSScrapArray : private BSScrapArrayAllocator, private BSTArrayBase {
public:
    explicit BSScrapArray(unsigned int count) : BSScrapArrayAllocator()
    {
        BSTArrayBase_ctor(this);
        BSTArrayBase_InitialReserve(this, BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), count, sizeof(T));
    }

    ~BSScrapArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

class BSTSmallArrayHeapAllocatorCore {
protected:
    enum : unsigned int { kLocal = 0x80000000u };
    unsigned int capacityAndFlags;

public:
    void Deallocate();
};

template <class T, unsigned int N>
class BSTSmallArrayHeapAllocator : private BSTSmallArrayHeapAllocatorCore {
protected:
    union {
        T* heap;
        unsigned char storage[sizeof(T) * N];
    };

    BSTSmallArrayHeapAllocator()
    {
        capacityAndFlags &= kLocal;
        capacityAndFlags |= kLocal;
    }

    const void* GetData() const { return capacityAndFlags & kLocal ? static_cast<const void*>(storage) : heap; }
    using BSTSmallArrayHeapAllocatorCore::Deallocate;
};

template <class T, unsigned int N>
class BSTSmallArray : private BSTSmallArrayHeapAllocator<T, N>, private BSTArrayBase {
public:
    BSTSmallArray() { BSTArrayBase_ctor(this); }

    ~BSTSmallArray()
    {
        if (this->GetData()) {
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    unsigned int GetSize() const { return size; }
};


class BGSAnimationSubGraphDataSingleton {
public:
    enum Role { kPipboy = 4 };
};

enum IO_TASK_PRIORITY { kImmediate = 0 };

class TESForm {
protected:
    virtual ~TESForm();

private:
    unsigned char formData[0x40];
};

class IAnimationGraphManagerHolder {
protected:
    virtual bool SetAnimationGraphManagerImpl(const BSTSmartPointer<BSAnimationGraphManager>& arspAnimGraphMgr);
};

class TESObjectREFR : public TESForm, public IAnimationGraphManagerHolder {};

class Actor : public TESObjectREFR {
protected:
    bool SetAnimationGraphManagerImpl(const BSTSmartPointer<BSAnimationGraphManager>& arspAnimGraphMgr) override;

private:
    unsigned char actorData[0x490 - 0x50];
};

class PlayerCharacter : public Actor {
protected:
    bool SetAnimationGraphManagerImpl(const BSTSmartPointer<BSAnimationGraphManager>& arspAnimGraphMgr) override;

private:
    unsigned char playerData[0x8C8 - 0x490];
    BSTSmallArray<SubgraphHandle, 2> PipboyAnimSubGraph;
};

namespace BGSAnimationSystemUtils {
bool RequestAnimationSubGraph(const Actor&, const BSAnimationGraphManager&, const BGSAnimationSubGraphDataSingleton::Role&,
                              const BSScrapArray<const IKeywordFormBase*>&, const IO_TASK_PRIORITY&,
                              BSTSmallArray<SubgraphHandle, 2>&, BSTSmallArray<SubgraphIdentifier, 2>&);
void ReleaseSubGraph(const Actor&, BSTSmallArray<SubgraphHandle, 2>&, bool);
}

// src: PC_PDB_2019 0x140ec01a0
bool PlayerCharacter::SetAnimationGraphManagerImpl(const BSTSmartPointer<BSAnimationGraphManager>& arspAnimGraphMgr)
{
    if (arspAnimGraphMgr.get()) {
        BSScrapArray<const IKeywordFormBase*> targetA(0);
        BSTSmallArray<SubgraphIdentifier, 2> subGraphID;
        BGSAnimationSystemUtils::RequestAnimationSubGraph(*this, *arspAnimGraphMgr.get(),
            BGSAnimationSubGraphDataSingleton::kPipboy, targetA, kImmediate, PipboyAnimSubGraph, subGraphID);
    } else if (PipboyAnimSubGraph.GetSize()) {
        BGSAnimationSystemUtils::ReleaseSubGraph(*this, PipboyAnimSubGraph, true);
    }
    return Actor::SetAnimationGraphManagerImpl(arspAnimGraphMgr);
}
}   // namespace ns_PlayerCharacter_SetAnimationGraphManagerImpl

// @f4 0x140ec0c60  game/ai/PlayerCharacter.cpp:10595
namespace ns_PlayerCharacter_UpdatePlayerActions {
class TESObjectREFR;
class Actor;
class PlayerCharacter;
class TESTopic;
class TESTopicInfo;
class DialogueItem;
class TESQuest;
class AIProcess; enum PLAYER_ACTION : int;
template<class T> class NiPointer;

template<class T,class Allocator=BSTArrayHeapAllocator> class BSTArray : public Allocator,public BSTArrayBase {};

template<unsigned int IndexBits,unsigned int AgeBits> class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : iBits(other.iBits) {}
    unsigned int iBits;
};
template<class T,class Base=BSUntypedPointerHandle<21,5> > class BSPointerHandle : public Base
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : Base(other) {}
    NiPointer<T> get() const;
};
template<class T> class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject) { if(m_pObject) m_pObject->IncRefCount(); }
    ~NiPointer() { if(m_pObject) m_pObject->DecRefCount(); }
    NiPointer& operator=(T* object)
    {
        T* old=m_pObject;
        if(old!=object)
        {
            if(object) object->IncRefCount();
            m_pObject=object;
            if(old) old->DecRefCount();
        }
        return *this;
    }
    T* m_pObject;
};
// Reasoned handle-table entry layout, used by the original resolver body.
struct PointerHandleEntry
{
    unsigned int flags;
    unsigned int unaccessedEntryState;
    BSHandleRefObject* object;
};
extern PointerHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[2097152];
template<class T,class Manager> class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle,NiPointer<T>& result)
    {
        const unsigned int bits=handle.iBits;
        if(bits!=0)
        {
            const unsigned int index=bits&0x1fffff;
            const unsigned int age=bits&0x3e00000;
            PointerHandleEntry& entry=BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
            result=static_cast<T*>(entry.object);
            if(!(entry.flags&0x4000000) || (entry.flags&0x3e00000)!=age || (result.m_pObject->m_uiRefCount>>11)!=index)
                result=0;
        }
        else result=0;
        return result.m_pObject!=0;
    }
};

template<class T,class Base> NiPointer<T> BSPointerHandle<T,Base>::get() const
{
    NiPointer<T> result;
    BSPointerHandleManagerInterface<T,HandleManager>::GetSmartPointer(*this,result);
    return result;
}

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};
class TESForm : public BaseFormComponent
{
public:
    unsigned char unaccessedSourceFiles[8];
    unsigned int iFormFlags,iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};
class TESObjectREFR : public TESForm,public BSHandleRefObject
{
public:
    // Unaccessed virtual slots are retained until the complete shared interface is available.
    virtual void ReservedReferenceVirtual01();
    virtual void ReservedReferenceVirtual02();
    virtual void ReservedReferenceVirtual03();
    virtual void ReservedReferenceVirtual04();
    virtual void ReservedReferenceVirtual05();
    virtual void ReservedReferenceVirtual06();
    virtual void ReservedReferenceVirtual07();
    virtual void ReservedReferenceVirtual08();
    virtual void ReservedReferenceVirtual09();
    virtual void ReservedReferenceVirtual10();
    virtual void ReservedReferenceVirtual11();
    virtual void ReservedReferenceVirtual12();
    virtual void ReservedReferenceVirtual13();
    virtual void ReservedReferenceVirtual14();
    virtual void ReservedReferenceVirtual15();
    virtual void ReservedReferenceVirtual16();
    virtual void ReservedReferenceVirtual17();
    virtual void ReservedReferenceVirtual18();
    virtual void ReservedReferenceVirtual19();
    virtual void ReservedReferenceVirtual20();
    virtual void ReservedReferenceVirtual21();
    virtual void ReservedReferenceVirtual22();
    virtual void ReservedReferenceVirtual23();
    virtual void ReservedReferenceVirtual24();
    virtual void ReservedReferenceVirtual25();
    virtual void ReservedReferenceVirtual26();
    virtual void ReservedReferenceVirtual27();
    virtual void ReservedReferenceVirtual28();
    virtual void ReservedReferenceVirtual29();
    virtual void ReservedReferenceVirtual30();
    virtual void ReservedReferenceVirtual31();
    virtual void ReservedReferenceVirtual32();
    virtual void ReservedReferenceVirtual33();
    virtual void ReservedReferenceVirtual34();
    virtual void ReservedReferenceVirtual35();
    virtual void ReservedReferenceVirtual36();
    virtual void ReservedReferenceVirtual37();
    virtual void ReservedReferenceVirtual38();
    virtual void ReservedReferenceVirtual39();
    virtual void ReservedReferenceVirtual40();
    virtual void ReservedReferenceVirtual41();
    virtual void ReservedReferenceVirtual42();
    virtual void ReservedReferenceVirtual43();
    virtual void ReservedReferenceVirtual44();
    virtual void ReservedReferenceVirtual45();
    virtual void ReservedReferenceVirtual46();
    virtual void ReservedReferenceVirtual47();
    virtual void ReservedReferenceVirtual48();
    virtual void ReservedReferenceVirtual49();
    virtual void ReservedReferenceVirtual50();
    virtual void ReservedReferenceVirtual51();
    virtual void ReservedReferenceVirtual52();
    virtual void ReservedReferenceVirtual53();
    virtual void ReservedReferenceVirtual54();
    virtual void ReservedReferenceVirtual55();
    virtual void ReservedReferenceVirtual56();
    virtual void ReservedReferenceVirtual57();
    virtual void ReservedReferenceVirtual58();
    virtual void ReservedReferenceVirtual59();
    virtual void ReservedReferenceVirtual60();
    virtual void ReservedReferenceVirtual61();
    virtual void ReservedReferenceVirtual62();
    virtual void ReservedReferenceVirtual63();
    virtual void ReservedReferenceVirtual64();
    virtual void ReservedReferenceVirtual65();
    virtual void ReservedReferenceVirtual66();
    virtual void ReservedReferenceVirtual67();
    virtual void ReservedReferenceVirtual68();
    virtual void ReservedReferenceVirtual69();
    virtual void ReservedReferenceVirtual70();
    virtual void ReservedReferenceVirtual71();
    virtual void ReservedReferenceVirtual72();
    virtual void ReservedReferenceVirtual73();
    virtual void ReservedReferenceVirtual74();
    virtual void ReservedReferenceVirtual75();
    virtual void ReservedReferenceVirtual76();
    virtual void ReservedReferenceVirtual77();
    virtual bool IsTalking() const;
    virtual void ReservedReferenceVirtual79();
    virtual void ReservedReferenceVirtual80();
    virtual void UpdateSoundCallBack(bool);
    virtual bool SetDialoguewithPlayer(bool,bool,TESTopicInfo*);
    virtual void ReservedReferenceVirtual83();
    virtual void ReservedReferenceVirtual84();
    virtual void ReservedReferenceVirtual85();
    virtual void ReservedReferenceVirtual86();
    virtual void ReservedReferenceVirtual87();
    virtual void ReservedReferenceVirtual88();
    virtual void ReservedReferenceVirtual89();
    virtual void ReservedReferenceVirtual90();
    virtual void ReservedReferenceVirtual91();
    virtual BGSScene* GetCurrentScene() const;
    TESTopicInfo* GetTopicInfoForPlayerGreeting();
    unsigned char unaccessedReferenceState[224];
};
class Actor : public TESObjectREFR
{
public:
    bool CanTalk();
    bool ReadMoreFlag(unsigned int bit) const { return (uiMoreFlags>>bit)&1; }
    bool StartGreetingPlayer(TESTopicInfo*,bool);
    void ForceDetect(Actor*,bool,float);
    void InterruptAttack();
    void InterruptCast(bool);
    unsigned char unaccessedActorBases[448];
    unsigned int m_uFlags;
    float fUpdateTargetTimer;
    unsigned char unaccessedEditorState[40];
    AIProcess* pCurrentProcess;
    unsigned char unaccessedActorStateBeforeDialogue[116];
    BSPointerHandle<TESObjectREFR> hDialogueItemTarget;
    unsigned char unaccessedActorStateBeforeMoreFlags[192];
    unsigned int uiMoreFlags;
    unsigned char unaccessedActorTail[76];
};
class PlayerCharacter : public Actor
{
public:
    struct PlayerActionObject
    {
        float fTimer;
        BSPointerHandle<TESObjectREFR> hRefObj;
        PLAYER_ACTION eNext;
    };
    unsigned char unaccessedPlayerStateBeforeActions[1492];
    PlayerActionObject PlayerActionObjectsA[15];
    PLAYER_ACTION eMostRecentAction;
    unsigned char unaccessedPlayerStateBeforeFlags[740];
    bool bStaminaTutorialShown:1;
    bool bGoToJailQueued:1;
    bool bDoorAutosaveQueued:1;
    bool bSprintToggled:1;
    bool bUseHighSpeedLoading:1;
    bool bSceneActionActive:1;
    bool bSayingHello:1;
    bool bDisabledRadio:1;
    unsigned char unaccessedPlayerTail[15];
protected:
    void UpdatePlayerActions();
};
class DialogueItem
{
public:
    DialogueItem();
    ~DialogueItem();
    bool FirstResponse();
    bool NextResponse();
    BSTArray<DialogueResponse*> lResponses;
    TESTopicInfo* pInfo;
    TESTopic* pTopic;
    TESQuest* pQuest;
    TESObjectREFR* pSpeaker;
    unsigned int CurrentResponse;
    bool bEndResponse,bCanSkip,bSubtitle;
};
class TESTopicInfo : public TESForm
{
public:
    BGSScene* GetScene() const;
    TESTopic* pParentTopic;
    unsigned char unaccessedTopicInfoState[40];
};
class TESTopic
{
public:
    bool InitDialogueItem(DialogueItem&,TESObjectREFR*,TESObjectREFR*,TESTopicInfo*,TESTopic*,BSSimpleList<DialogueItem*>*);
};
extern bool BGSScene_QPlayerDialogueScene(const BGSScene*);
class AIProcess
{
public:
    BSPointerHandle<TESObjectREFR> GetTarget();
    float GetAwarePlayerTimer() const;
    void SetTalkingtoPC(bool);
    void ClearDefaultHeadTrackTarget(Actor*);
};
class MenuTopicManager { public: TESObjectREFR* GetActorIsInDialogue(); };
class VATS { public: void QuitVATSPlayback(bool,bool,bool); };
extern PlayerCharacter* pPlayer_2;
extern MenuTopicManager* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
extern VATS* BSTSingletonSDMBase_pinstanceS_VATS;
extern float appTimer_fDelta;

// src: PC_PDB_2019 0x140ec0c60
void PlayerCharacter::UpdatePlayerActions()
{
    const PLAYER_ACTION endAction=static_cast<PLAYER_ACTION>(15);
    PLAYER_ACTION action=eMostRecentAction;
    PLAYER_ACTION previous=endAction;
    while(action<endAction)
    {
        PlayerActionObject& current=PlayerActionObjectsA[action];
        if(!(current.fTimer>0.0f) && action!=PLAYER_ACTION_Z_KEY_OBJECT && action!=PLAYER_ACTION_STAND_ON_TABLE_CHAIR)
        {
            if(previous!=endAction) PlayerActionObjectsA[previous].eNext=current.eNext;
            else eMostRecentAction=current.eNext;
            action=current.eNext;
            current.eNext=static_cast<PLAYER_ACTION>(16);
        }
        else
        {
            current.fTimer-=appTimer_fDelta;
            previous=action;
            action=current.eNext;
        }
    }
    NiPointer<TESObjectREFR> spactortarget=BSPointerHandle<TESObjectREFR>(hDialogueItemTarget).get();
    if(!IsTalking())
    {
        TESObjectREFR* target=spactortarget.m_pObject;
        if(target && !target->IsTalking() && pPlayer_2->bSayingHello)
        {
            bSayingHello=false;
            pCurrentProcess->ClearDefaultHeadTrackTarget(pPlayer_2);
            Actor* actorTarget=target->cFormType==65 ? static_cast<Actor*>(target) : 0;
            TESTopicInfo* greetingInfo=0;
            if(actorTarget)
            {
                if(actorTarget->CanTalk() && actorTarget->pCurrentProcess)
                {
                    AIProcess* process=actorTarget->pCurrentProcess;
                    process->SetTalkingtoPC(true);
                    if(!(process->GetAwarePlayerTimer()>0.0f)) greetingInfo=actorTarget->GetTopicInfoForPlayerGreeting();
                    DialogueItem greetDialogue;
                    bool initialized=false;
                    if(greetingInfo)
                        initialized=greetingInfo->pParentTopic->InitDialogueItem(greetDialogue,target,pPlayer_2,greetingInfo,0,0);
                    process->SetTalkingtoPC(false);
                    if(greetingInfo && GetCurrentScene())
                    {
                        BGSScene* currentScene=GetCurrentScene();
                        const bool dialogueFlag=currentScene->pTemplateScene ? BGSScene_QPlayerDialogueScene(currentScene->pTemplateScene) : ((currentScene->uiFlags>>5)&1)!=0;
                        if(dialogueFlag && greetingInfo->GetScene())
                        {
                            currentScene=GetCurrentScene();
                            if(greetingInfo->GetScene()!=currentScene) GetCurrentScene()->SetPlayerWalkAway(true);
                        }
                    }
                    if(initialized && greetDialogue.FirstResponse() && !greetDialogue.NextResponse() && !actorTarget->ReadMoreFlag(3))
                    {
                        actorTarget->ForceDetect(pPlayer_2,false,-1.0f);
                        actorTarget->StartGreetingPlayer(greetDialogue.pInfo,true);
                    }
                    else
                    {
                        InterruptAttack();
                        actorTarget->InterruptAttack();
                        NiPointer<TESObjectREFR> sptarget=process->GetTarget().get();
                        actorTarget->InterruptCast(false);
                        BSTSingletonSDMBase_pinstanceS_VATS->QuitVATSPlayback(false,false,false);
                        bool dialogueFlag=false;
                        if(target->GetCurrentScene())
                        {
                            BGSScene* currentScene=actorTarget->GetCurrentScene();
                            dialogueFlag=currentScene->pTemplateScene ? BGSScene_QPlayerDialogueScene(currentScene->pTemplateScene) : ((currentScene->uiFlags>>5)&1)!=0;
                        }
                        if(!dialogueFlag) actorTarget->StartGreetingPlayer(0,true);
                    }
                }
            }
            else if(!target->GetCurrentScene())
                target->SetDialoguewithPlayer(true,false,0);
        }
    }
    AIProcess* playerProcess=pPlayer_2->pCurrentProcess;
    NiPointer<TESObjectREFR> sptarg=playerProcess->GetTarget().get();
    if(sptarg.m_pObject && sptarg.m_pObject!=BSTSingletonSDMBase_pinstanceS_MenuTopicManager->GetActorIsInDialogue())
        sptarg.m_pObject->UpdateSoundCallBack(true);
}
static_assert(sizeof(TESForm)==32 && sizeof(BSHandleRefObject)==16 && sizeof(TESObjectREFR)==272,"reference bases");
static_assert(sizeof(Actor)==1168 && offsetof(Actor,pCurrentProcess)==768 && offsetof(Actor,hDialogueItemTarget)==892,"actor fields");
static_assert(offsetof(Actor,uiMoreFlags)==1088,"actor flags");
static_assert(sizeof(PlayerCharacter::PlayerActionObject)==12 && sizeof(PlayerCharacter)==3600,"player extents");
static_assert(offsetof(PlayerCharacter,PlayerActionObjectsA)==2660 && offsetof(PlayerCharacter,eMostRecentAction)==2840,"action chain");
static_assert(sizeof(DialogueItem)==64 && offsetof(DialogueItem,pInfo)==24,"dialogue layout");
static_assert(sizeof(BGSScene)==232 && offsetof(BGSScene,pTemplateScene)==176 && offsetof(BGSScene,uiFlags)==184,"scene layout");
}   // namespace ns_PlayerCharacter_UpdatePlayerActions

// @f4 0x140ec2230  game/ai/PlayerCharacter.cpp:6388
namespace ns_PlayerCharacter_OnInventoryItemRemoved {
extern __declspec(thread) unsigned int PlayerCharacter_ScopedInventoryChangeMessageContext_SuppressMessageCounter;


class BSAutoWriteLock {
public:
    BSAutoWriteLock(BSReadWriteLock* apLock) throw() : lock(apLock) { lock->LockForWrite(); }
    ~BSAutoWriteLock() throw() {
        if (lock)
            lock->UnlockWrite();
    }
    BSReadWriteLock* lock;
};

struct ScopedRemoveCounter {
    ScopedRemoveCounter() throw() { ++PlayerCharacter_ScopedInventoryChangeMessageContext_SuppressMessageCounter; }
    ~ScopedRemoveCounter() throw() { --PlayerCharacter_ScopedInventoryChangeMessageContext_SuppressMessageCounter; }
};

extern void BSTArrayBase_ctor(BSTArrayBase*) throw();
extern void BSTArrayBase_dtor(BSTArrayBase*) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(void*) throw();

struct SmallAllocator16 {
    SmallAllocator16() throw() {
        capacity = 0;
        local = 1;
    }
    unsigned capacity : 31;
    unsigned local : 1;
    union {
        void* heap;
        unsigned char buffer[16];
    };
    void* GetData() throw() { return local ? buffer : heap; }
};

class SmallUIntArray : public SmallAllocator16, public BSTArrayBase {
public:
    SmallUIntArray() throw() { BSTArrayBase_ctor(this); }
    ~SmallUIntArray() throw() {
        if (GetData()) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

class TESForm {
public:
    void* vtable;
    char formData[0x1a - 8];
    unsigned char formType;
};
class TESBoundObject : public TESForm {};
class TESAmmo : public TESBoundObject {
public:
    static bool GetReloadsWithAmmoRef(const TESAmmo* apAmmo) throw();
};
class TESObjectWEAP : public TESBoundObject {
public:
    char weaponData[0x200 - 0x20];
    TESAmmo* ammo;
};

class BGSInventoryItem {
public:
    TESBoundObject* object;
    void* stack;
};

class BGSInventoryList {
public:
    char listData[0x78];
    BSReadWriteLock rwLock;
};

class TESObjectREFR;
struct ObjectRefHandle {
    unsigned int value;
    ObjectRefHandle() throw() {}
};

class TESObjectREFR {
public:
    struct RemoveItemData {
        RemoveItemData(TESBoundObject* apObject, int aiCount, unsigned int aeReason, TESObjectREFR* apOtherContainer) throw()
            : object(apObject), count(aiCount), reason(aeReason), pOtherContainer(apOtherContainer), pDropLoc(0), pRotate(0) {}
        SmallUIntArray stackData;
        TESBoundObject* object;
        int count;
        unsigned int reason;
        TESObjectREFR* pOtherContainer;
        void* pDropLoc;
        void* pRotate;
    };
    struct Methods {
        void* precedingMethods[109];
        void (*RemoveItem)(TESObjectREFR*, ObjectRefHandle*, RemoveItemData&);
    };
    Methods* methods;
    char referenceData[0xf8 - 8];
    BGSInventoryList* inventoryList;

    unsigned int GetInventoryItemCount() const throw();
    const BGSInventoryItem* GetInventoryItemAt(unsigned int auiIndex) const throw();
};

class PlayerCharacter : public TESObjectREFR {
public:
    char playerData[0xd80 - 0x100];
    TESObjectREFR* ammoContainer;

    void OnInventoryItemRemoved(TESObjectREFR::RemoveItemData& arData);
};
extern PlayerCharacter* pPlayer_2;

// src: PC_PDB_2019 0x140ec2230
void PlayerCharacter::OnInventoryItemRemoved(TESObjectREFR::RemoveItemData& arData)
{
    TESBoundObject* object = arData.object;
    if (object && object->formType == 43 && ammoContainer && ammoContainer->inventoryList &&
        TESAmmo::GetReloadsWithAmmoRef(static_cast<TESObjectWEAP*>(object)->ammo)) {
        ScopedRemoveCounter counter;
        BSAutoWriteLock lock(&ammoContainer->inventoryList->rwLock);
        unsigned int count = ammoContainer->GetInventoryItemCount();
        while (count) {
            TESBoundObject* item = ammoContainer->GetInventoryItemAt(count - 1)->object;
            RemoveItemData removeData(item, 0x7fffffff, 4, pPlayer_2);
            ObjectRefHandle removed;
            ammoContainer->methods->RemoveItem(ammoContainer, &removed, removeData);
            count = ammoContainer->GetInventoryItemCount();
        }
    }
}
}   // namespace ns_PlayerCharacter_OnInventoryItemRemoved

// @f4 0x140ec3d70  game/ai/PlayerCharacter.cpp:16941
namespace ns_PerkUtilities_UpdateHighlightedObjects {
// PerkUtilities::UpdateHighlightedObjects (0x140ec3d70). src: PC_PDB_2019 (name, locals highlightObjectArena,
// previousHighlightedObjectMap, spvatsTarget; the callee names and template arguments bound in the map)


// src: PC_PDB_2019 (VatsEffectTarget, 0xa8 bytes: intrusively reference counted; constructor and destructor bound in the map)
class VatsEffectTarget
{
public:
    explicit VatsEffectTarget(NiAVObject* apTarget);   // 0x1401e7d70
    ~VatsEffectTarget();                              // 0x1401e7e60

    // src: reasoned (allocated through the engine's memory manager)
    void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    long uiRefCount;            // 0x0
    char cPad04[0xa8 - 4];      // the rest of the 0xa8 bytes (fields not modelled here)
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount: acquires and releases through the object's own count)
struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apPtr) { _InterlockedIncrement(&apPtr->uiRefCount); }
    template <class T>
    static void Release(T* apPtr)
    {
        if (apPtr && _InterlockedDecrement(&apPtr->uiRefCount) == 0)
            delete apPtr;
    }
};

// src: PC_PDB_2019 (BSTSmartPointer<T, RefManager>: one pointer)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    explicit BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
            RefManager::Acquire(pPtr);
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefManager::Release(pPtr);
    }

    T* pPtr;
};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: PC_PDB_2019 (TESObjectREFR); the virtual functions after TESForm's are numbered up to the one used (as the
// verified 0x1404318e0)
class TESObjectREFR : public TESForm
{
public:
    virtual void Virtual4a(); virtual void Virtual4b(); virtual void Virtual4c(); virtual void Virtual4d();
    virtual void Virtual4e(); virtual void Virtual4f(); virtual void Update3DPosition(); virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer(); virtual void AddDynamicIdleCRC(); virtual void GetPreviousDynamicIdleCRCS(); virtual void GetFullLODRef();
    virtual void SetFullLODRef(); virtual void GetSequencer(); virtual void QCanUpdateSync(); virtual void GetAllowPromoteToPersistent();
    virtual void Virtual5a(); virtual void Virtual5b(); virtual void Virtual5c(); virtual void Virtual5d();
    virtual void Virtual5e(); virtual void Virtual5f(); virtual void SetExclusiveBranch(); virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue(); virtual void PauseCurrentDialogue(); virtual void ResumeCurrentDialogue(); virtual void SetActorCause();
    virtual void GetActorCause(); virtual void GetActorWidthOrRefDiameter(); virtual void GetActorHeightOrRefBound(); virtual void GetStartingAngle();
    virtual void Virtual6a(); virtual void Virtual6b(); virtual void Virtual6c(); virtual void Virtual6d();
    virtual void Virtual6e(); virtual void Virtual6f(); virtual void Virtual70(); virtual void Virtual71();
    virtual void SetEquipStateLocked(); virtual void SendContainerChangedEvent(); virtual void UnequipArmorFromSlot(); virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject(); virtual void Set3DUpdateFlag(); virtual void ClearAll3DUpdateFlags(); virtual void AdjustItemWeight();
    virtual void Virtual7a(); virtual void Virtual7b(); virtual void Virtual7c(); virtual void Virtual7d();
    virtual void Virtual7e(); virtual void Virtual7f(); virtual void SetTemplateActorBase(); virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode(); virtual void ClampToGround(); virtual void DetachHavok(); virtual void InitHavok();
    virtual void Load3D(); virtual void Release3DRelatedData(); virtual void Set3D(); virtual void ShouldBackgroundClone();
    virtual void Virtual8a();
    // VS2012 lays out overloaded virtuals in reverse declaration order: Get3D() lands in slot 0x8c (+0x460)
    virtual NiAVObject* Get3D() const;                    // slot 0x8c (+0x460)  src: PC_PDB_2019 0x140405e50
    virtual NiAVObject* Get3D(bool abBackground) const;   // slot 0x8b (+0x458)  src: PC_PDB_2019 0x14042ad90

    ObjectRefHandle GetHandle();   // src: PC_PDB_2019 0x140411410
};

namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, unsigned int auiData, unsigned int auiSeed);   // 0x141b107a0
}


// src: PC_PDB_2019 (BSTScatterTable building blocks: an entry is the key/value storage, then the chain pointer)
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : public Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy;

template <class T, class Handle>
struct BSTScatterTableDefaultHashPolicy<BSPointerHandle<T, Handle> >
{
    unsigned int operator()(const BSPointerHandle<T, Handle>& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, akKey.iBits, 0);
        return uiHash;
    }
};

// src: PC_PDB_2019 (the two table allocators: the heap one keeps only the table, the scrap one also its scrap heap)
template <class Entry>
struct BSTScatterTableHeapAllocator
{
    void Deallocate(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    void* pPad00;      // 0x00
    Entry* pEntries;   // 0x08
};

template <class Entry>
class BSTScatterTableScrapAllocator
{
public:
    void Deallocate(void* apMemory) { pHeap->Deallocate(apMemory); }

    ScrapHeap* pHeap;   // 0x00
    Entry* pEntries;    // 0x08
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
    typedef Allocator AllocatorType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::EntryType Entry;

    // src: PC_PDB_2019 (the kernel's functor types named in the map)
    struct AlwaysMatchFunctor
    {
    };
    struct NoOpPreviousValueFunctor
    {
    };

    template <class Functor>
    bool ConditionalRemoveAt(Entry* apTable, unsigned int auiHash, const Key& akKey, Functor& aFunctor);
    template <class Functor>
    bool SetAt(Entry* apTable, unsigned int auiHash, const Key& akKey, const Value& aValue, Functor& aFunctor);

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    Entry* pSentinel;           // 0x10
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;
    typedef typename Kernel::Key Key;
    typedef typename Kernel::Value Value;
    typedef typename Kernel::Entry Entry;

    // src: PC_PDB_2019 (BSTScatterTableBase<>::Iterator: the current slot and the end of the table)
    struct Iterator
    {
        Iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        Entry* operator->() const { return pEntry; }
        bool operator!=(const Iterator& arOther) const { return pEntry != arOther.pEntry; }

        Entry* pEntry;
        Entry* pEnd;
    };

    // src: reasoned name (an empty slot below the end)
    static bool IsUnoccupied(const Entry* apEntry, const Entry* apEnd) { return apEntry < apEnd && !apEntry->pNext; }
    // the first occupied slot at or after apEntry (as the verified scatter-table walks)
    // Q14: the condition in an inline call keeps the game's top-tested loop
    static Entry* GetOccupied(Entry* apEntry, const Entry* apEnd)
    {
        while (IsUnoccupied(apEntry, apEnd))
            ++apEntry;
        return apEntry;
    }
    Iterator begin() const
    {
        Entry* pEntry = 0;
        Entry* pEnd = 0;
        if (kAllocator.pEntries)
        {
            pEntry = kAllocator.pEntries;
            pEnd = kAllocator.pEntries + this->uiCapacity;
            pEntry = GetOccupied(pEntry, pEnd);
        }
        Iterator it = { pEntry, pEnd };
        return it;
    }
    Iterator end() const
    {
        Entry* pEnd = kAllocator.pEntries ? kAllocator.pEntries + this->uiCapacity : 0;
        Iterator it = { pEnd, pEnd };
        return it;
    }

    unsigned int size() const { return this->uiCapacity - this->uiFree; }

    // src: reasoned names (the public entry points over the kernel and the private members)
    // (no name in the map: the pair callback the table is cleared with)
    static void BSTScatterTableKernel_NoOpFunctor_PlayerCharacter_2(const Key& akKey, const Value& aValue);
    void Clear() { KillTable(BSTScatterTableKernel_NoOpFunctor_PlayerCharacter_2, true); }
    bool RemoveAt(const Key& akKey)
    {
        typename Kernel::AlwaysMatchFunctor kFunctor;
        return this->ConditionalRemoveAt(kAllocator.pEntries, (*this)(akKey), akKey, kFunctor);
    }
    void SetAtImpl(const Key& akKey, const Value& aValue)
    {
        const unsigned int uiHash = (*this)(akKey);
        typename Kernel::NoOpPreviousValueFunctor kFunctor;
        while (!this->SetAt(kAllocator.pEntries, uiHash, akKey, aValue, kFunctor))
            Rehash();
    }

    ~BSTScatterTableBase() { KillTable(BSTScatterTableKernel_NoOpFunctor_PlayerCharacter_2, true); }

protected:
    explicit BSTScatterTableBase(unsigned int auiCapacity);
    bool QContainsKeyImpl(const Key& akKey) const;
    template <class Functor>
    void ForEachImpl(const Functor& aFunctor) const;

private:
    template <class Functor>
    void KillTable(Functor& aFunctor, bool abFreeTable);
    void Rehash();

public:
    typename Traits::AllocatorType kAllocator;   // 0x18
};

// src: PC_PDB_2019 0x140ed39b0 (this instance; the kept copy): calls the functor on each pair, destroys the entries, frees
// the table when asked and resets the counts
// @f4-second-body 0x140ed39b0
template <class Traits>
template <class Functor>
void BSTScatterTableBase<Traits>::KillTable(Functor& aFunctor, bool abFreeTable)
{
    if (kAllocator.pEntries)
    {
        unsigned int uiRemaining = this->uiCapacity;
        if (uiRemaining)
        {
            Entry* pEntry = kAllocator.pEntries;
            do
            {
                --uiRemaining;
                if (pEntry->pNext)
                {
                    Key kKey = pEntry->key;
                    aFunctor(kKey, pEntry->value);
                    pEntry->pNext = 0;
                    // Q14: the value's pointer is read before the chain clear and released after it (the game's
                    // order; the smart pointer's own destructor reads it after the store)
                    BSTSmartPointerIntrusiveRefCount::Release(pEntry->value.pPtr);
                }
                ++pEntry;
            } while (uiRemaining);
        }
        if (abFreeTable)
        {
            kAllocator.Deallocate(kAllocator.pEntries);
            this->uiCapacity = 0;
            kAllocator.pEntries = 0;
        }
    }
    else
    {
        this->uiCapacity = 0;
    }
    this->uiFree = this->uiCapacity;
    this->uiGood = this->uiCapacity;
}

// src: PC_PDB_2019 (BSTHashMap building blocks: the traits name the table, BSTHashMapBase derives from it)
template <class Key, class Value>
struct BSTDefaultScatterTable
{
    typedef BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > TableType;
};

template <class Key, class Value>
class BSTDefaultScrapScatterTable
{
public:
    typedef BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
        BSTScatterTableScrapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > TableType;
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef typename Table::TableType TableType;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::TableType
{
public:
    typedef typename Traits::TableType TableType;
    typedef typename TableType::Key Key;
    typedef typename TableType::Value Value;

    // src: PC_PDB_2019 (BSTHashMapBase<>::CopyKV: copies each pair into another map; out of line inside ForEachImpl)
    template <class OtherTraits>
    struct CopyKV
    {
        explicit CopyKV(BSTHashMapBase<OtherTraits>& arDest) : pDest(&arDest) {}

        BSTHashMapBase<OtherTraits>* pDest;
    };

    explicit BSTHashMapBase(unsigned int auiCapacity) : TableType(auiCapacity) {}

    bool QContainsKey(const Key& akKey) const { return this->QContainsKeyImpl(akKey); }

    template <class OtherTraits>
    void CopyTo(BSTHashMapBase<OtherTraits>& arDest) const { this->ForEachImpl(CopyKV<OtherTraits>(arDest)); }
};

typedef BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount> VatsEffectTargetPtr;
typedef BSTHashMapBase<BSTHashMapTraits<ObjectRefHandle, VatsEffectTargetPtr, BSTDefaultScatterTable<ObjectRefHandle, VatsEffectTargetPtr> > >
    HighlightMap;
typedef BSTHashMapBase<BSTHashMapTraits<ObjectRefHandle, VatsEffectTargetPtr, BSTDefaultScrapScatterTable<ObjectRefHandle, VatsEffectTargetPtr> > >
    ScrapHighlightMap;

// the highlighted-object map (a file static of PerkUtilities, no name in the map; its table part is PerkUtilities_HighlightedObjectMap_at_8)
extern HighlightMap PerkUtilities_HighlightedObjectMap;



// src: PC_PDB_2019 (BSTObjectArena<T, Allocator, N>: a chain of N-item pages; destructor bound in the map)
template <class T, class Allocator, unsigned int N>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        T aItems[N];
        Page* pNext;
    };

    BSTObjectArena()
    {
        ppNextLink = &pFirst;
        pReserved = 0;
        pEnd = 0;
        pFirst = 0;
        pLast = 0;
        pBegin = 0;
        uiSize = 0;
    }
    ~BSTObjectArena();   // 0x1402394e0

    T* EndPosition() const
    {
        T* pResult = pEnd;
        if (pLast && pEnd >= pLast->aItems + N && pLast->pNext)
            pResult = pLast->pNext->aItems;
        return pResult;
    }

    struct iterator
    {
        iterator(T* apItem, Page* apPage) : pItem(apItem), pPage(apPage) {}
        iterator& operator++()
        {
            ++pItem;
            if (pItem >= pPage->aItems + N)
            {
                pPage = pPage->pNext;
                if (pPage)
                    pItem = pPage->aItems;
            }
            return *this;
        }
        bool operator!=(const iterator& arOther) const { return pItem != arOther.pItem; }
        T& operator*() const { return *pItem; }

        T* pItem;
        Page* pPage;
    };
    iterator end() const { return iterator(EndPosition(), 0); }
    iterator begin() const { return pBegin == pEnd ? end() : iterator(pFirst ? pBegin : 0, pFirst); }

    Page* pFirst;          // 0x08
    Page** ppNextLink;     // 0x10
    Page* pLast;           // 0x18
    void* pReserved;       // 0x20
    T* pEnd;               // 0x28
    T* pBegin;             // 0x30
    unsigned int uiSize;   // 0x38
};

typedef BSTObjectArena<TESObjectREFR*, BSTObjectArenaScrapAlloc, 32> RefArena;

extern unsigned int VatsEffectControl_Targets_iSize;
extern float fPerkComponentRadarVATSBurstAmount_uValue_str;
extern float fPerkComponentRadarVATSBrightness_uValue_str;
extern float ImageSpaceEffectVatsTarget_fBurstAmount;
extern float ImageSpaceEffectVatsTarget_fBrightness;

// src: PC_PDB_2019 (VatsEffectControl: the static entry points bound in the map)
class VatsEffectControl
{
public:
    static void AddTarget(const VatsEffectTargetPtr& aspTarget);      // 0x1401e83e0
    static void RemoveTarget(const VatsEffectTargetPtr& aspTarget);   // 0x1401e85a0
    static void Enable(bool abA, bool abB);    // 0x1401e8220
    static void Disable(bool abA);             // 0x1401e82a0
};

namespace PerkUtilities
{
bool CanHighlightObjects();                          // 0x140ec79f0
void ClearHighlightedObjects();                      // 0x140ec4310
void GatherHighlightObjects(RefArena& arArena);      // 0x140ec76a0
void UpdateHighlightedObjects();
}


// src: PC_PDB_2019 0x140ec3d70
void PerkUtilities::UpdateHighlightedObjects()
{
    if (CanHighlightObjects())
    {
        ScrapHighlightMap previousHighlightedObjectMap(PerkUtilities_HighlightedObjectMap.size());
        previousHighlightedObjectMap.Clear();
        PerkUtilities_HighlightedObjectMap.CopyTo(previousHighlightedObjectMap);

        const unsigned int uiOldCount = previousHighlightedObjectMap.size();
        if (uiOldCount != 0 && !(VatsEffectControl_Targets_iSize > 0))
        {
            for (ScrapHighlightMap::Iterator it = previousHighlightedObjectMap.begin(), itEnd = previousHighlightedObjectMap.end(); it != itEnd; ++it)
                VatsEffectControl::AddTarget(it->value);
        }

        RefArena highlightObjectArena;
        GatherHighlightObjects(highlightObjectArena);

        for (RefArena::iterator it = highlightObjectArena.begin(), itEnd = highlightObjectArena.end(); it != itEnd; ++it)
        {
            TESObjectREFR* pRef = *it;
            if (PerkUtilities_HighlightedObjectMap.QContainsKey(pRef->GetHandle()))
            {
                previousHighlightedObjectMap.RemoveAt(pRef->GetHandle());
            }
            else
            {
                VatsEffectTargetPtr spvatsTarget(new VatsEffectTarget(pRef->Get3D()));
                VatsEffectControl::AddTarget(spvatsTarget);
                PerkUtilities_HighlightedObjectMap.SetAtImpl(pRef->GetHandle(), spvatsTarget);
            }

        }

        {
            for (ScrapHighlightMap::Iterator it = previousHighlightedObjectMap.begin(), itEnd = previousHighlightedObjectMap.end(); it != itEnd; ++it)
            {
                ObjectRefHandle hRef = it->key;
                PerkUtilities_HighlightedObjectMap.RemoveAt(hRef);
                VatsEffectControl::RemoveTarget(it->value);
            }
        }

        const unsigned int uiNewCount = PerkUtilities_HighlightedObjectMap.size();
        bool bChanged = false;
        bool bActive = false;
        if (uiOldCount != uiNewCount)
        {
            bChanged = true;
            bActive = (uiNewCount != 0);
        }
        if (bChanged)
        {
            if (bActive)
            {
                ImageSpaceEffectVatsTarget_fBurstAmount = fPerkComponentRadarVATSBurstAmount_uValue_str;
                ImageSpaceEffectVatsTarget_fBrightness = fPerkComponentRadarVATSBrightness_uValue_str;
                VatsEffectControl::Enable(false, true);
            }
            else
            {
                ImageSpaceEffectVatsTarget_fBurstAmount = 0.0f;
                ImageSpaceEffectVatsTarget_fBrightness = 1.0f;
                VatsEffectControl::Disable(true);
            }
        }
    }
    else
    {
        ClearHighlightedObjects();
    }
}
}   // namespace ns_PerkUtilities_UpdateHighlightedObjects

// @f4 0x140ec4a10  game/ai/PlayerCharacter.cpp:17222
namespace ns_PerkUtilities_PreloadGrenadeTrajectory {
// src: PC_PDB_2019 0x140ec4a10 (function name, the locals queuedModels and queuedTextures)
// src: PDB 1.10.155 (namespace, class, struct, enumeration, member, method, virtual function and template
// argument names, the layouts of the stand-in types; untouched ranges are gaps named by their offset)

// src: PDB 1.10.155 (enumerators)
enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_CRITICAL = 0,
    IO_TASK_PRIORITY_VERY_HIGH = 1,
    IO_TASK_PRIORITY_HIGH = 2,
    IO_TASK_PRIORITY_MID = 3,
    IO_TASK_PRIORITY_LOW = 4,
    IO_TASK_PRIORITY_VERY_LOW = 5,
    IO_TASK_PRIORITY_COUNT = 6,
    IO_TASK_PRIORITY_INVALID = 7,
    IO_TASK_PRIORITY_HIGHEST = 0,
    IO_TASK_PRIORITY_LOWEST = 5
};

// src: PDB 1.10.155 (enumerator)
enum ENUM_LOD_MULT
{
    LOD_MULT_NONE = 0
};

enum MEM_CONTEXT : int;
class QueuedFile;
class TESModel;
class ActorValueInfo;
struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent
{
    struct Event;
}
namespace ActorValueEvents
{
    struct ActorValueChangedEvent;
}

namespace BSStringPool
{
    class Entry;
}


// src: PDB 1.10.155 (members, IncRefCount and DecRefCount); the count is the task's own reference count
class IOTask
{
public:
    virtual ~IOTask();

    void IncRefCount() { _InterlockedIncrement(&iRefCount); }
    void DecRefCount()
    {
        const int ires1 = _InterlockedDecrement(&iRefCount);
        if (ires1 == 0) delete this;
    }

    uint8_t unknown008[0x28];
    volatile long iRefCount;   // 30
    int eState;               // 34
    bool bPausable;           // 38
    uint8_t unknown039[0x7];
};

// src: PDB 1.10.155 (base, members, the constructor, QueueMe); the size, 0x60
class QueuedFile : public IOTask
{
public:
    QueuedFile(IO_TASK_PRIORITY aePriority, QueuedFile* apParent, bool abPausable);
    void QueueMe();

    MEM_CONTEXT eContext;                 // 40
    uint8_t unknown044[0x4];
    NiPointer<QueuedFile> spParent;       // 48
    QueuedChildren* pChildren;            // 50
    volatile unsigned int uiState;        // 58
};

// src: PDB 1.10.155 (Acquire and Release over the task's reference count)
template <class T>
struct BSTSmartPointerGamebryoRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) apPtr->IncRefCount();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr) apPtr->DecRefCount();
    }
};

// src: PDB 1.10.155 (member, the constructors, the destructor, the assignment from a pointer)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr) { RefCountPolicy<T>::Acquire(apPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    BSTSmartPointer& operator=(T* apPtr)
    {
        T* pOldPtr = pPtr;
        RefCountPolicy<T>::Acquire(apPtr);
        pPtr = apPtr;
        RefCountPolicy<T>::Release(pOldPtr);
        return *this;
    }

    T* GetPtr() const { return pPtr; }
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

// src: PDB 1.10.155 (members, the constructor, the destructor, the dereference; the size, 0x20)
template <class T>
class BSAutoQueuedResourceCollection
{
public:
    BSAutoQueuedResourceCollection(IO_TASK_PRIORITY aePriority, QueuedFile* apParent)
        : spCollection(0), pParent(apParent), ePriority(aePriority)
    {
    }
    virtual ~BSAutoQueuedResourceCollection()
    {
        if (spCollection.GetPtr()) spCollection->QueueMe();
    }

    const BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount>& operator->();

    BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount> spCollection;   // 08
    QueuedFile* pParent;                                                     // 10
    IO_TASK_PRIORITY ePriority;                                              // 18
};

// src: PDB 1.10.155 (size, 0x30)
class TESModel
{
public:
    virtual ~TESModel();

    uint8_t unknown008[0x28];
};

// src: PDB 1.10.155 (base, the size, 0x40)
class BGSModelMaterialSwap : public TESModel
{
public:
    uint8_t unknown030[0x10];
};

// src: PDB 1.10.155 (base, the size, 0x68)
class TESBoundObject : public TESForm
{
public:
    uint8_t unknown020[0x48];
};

// src: PDB 1.10.155 (bases, the size, 0xe8)
class TESObjectSTAT : public TESBoundObject, public BGSModelMaterialSwap
{
public:
    uint8_t unknown0A8[0x40];
};

// src: PDB 1.10.155 (member, the size, 0x10)
class TESTexture
{
public:
    uint8_t unknown000[0x8];
    BSFixedString TextureName;   // 08
};


// src: PDB 1.10.155 (bases, members, the getters returning their textures; the size, 0x130)
class TESEffectShader : public TESForm, public TESModel
{
public:
    TESTexture* GetTextureShaderTexture() { return &TextureShaderTexture; }
    TESTexture* GetBlockOutTexture() { return &BlockOutTexture; }
    TESTexture* GetPaletteTexture() { return &PaletteTexture; }

    EffectShaderData Data;                // 50
    TESTexture TextureShaderTexture;      // f8
    TESTexture BlockOutTexture;           // 108
    TESTexture PaletteTexture;            // 118
    uint8_t unknown128[0x8];
};

// src: PDB 1.10.155 (base, members, QForm and QFormT; the size, 0x38)
class BGSDefaultObject : public TESForm
{
public:
    TESForm* QForm() const { return pForm; }
    template <class T>
    T* QFormT() const
    {
        return static_cast<T*>(pForm);
    }

    TESForm* pForm;               // 20
    unsigned char eType;          // 28
    uint8_t unknown029[0x7];
    BSFixedString cFormEditorID;  // 30
};

// the default object holding the grenade trajectory's model (PerkGrenadeTrajectoryObject_DO,
// src: PDB 1.10.155): a .data global the shared map does not name
extern BGSDefaultObject PerkGrenadeTrajectoryObject_DO;
// the default object holding the grenade trajectory's shader (PerkGrenadeTrajectoryShader_DO,
// src: PDB 1.10.155): a .data global the shared map does not name
extern BGSDefaultObject PerkGrenadeTrajectoryShader_DO;

namespace BSModelDB
{
    // src: PDB 1.10.155 (struct, members, the constructors)
    struct DBTraits
    {
        struct ArgsType
        {
            ArgsType();
            ArgsType(ENUM_LOD_MULT aeLODFadeMult, bool abPrepareAfterLoad, bool abFaceGenModel,
                     unsigned int auiTextureLoadLevel, bool abUseErrorMarker, bool abPerformProcess,
                     bool abCreateFadeNode, bool abLoadTextures)
                : eLODFadeMult(aeLODFadeMult), uiLoadLevel(auiTextureLoadLevel),
                  bPrepareAfterLoad(abPrepareAfterLoad), bFaceGenModel(abFaceGenModel),
                  bUseErrorMarker(abUseErrorMarker), bPerformProcess(abPerformProcess),
                  bCreateFadeNode(abCreateFadeNode), bLoadTextures(abLoadTextures)
            {
            }

            ENUM_LOD_MULT eLODFadeMult;      // 00
            unsigned int uiLoadLevel;        // 04
            bool bPrepareAfterLoad : 1;      // 08 bit 0
            bool bFaceGenModel : 1;          // bit 1
            bool bUseErrorMarker : 1;        // bit 2
            bool bPerformProcess : 1;        // bit 3
            bool bCreateFadeNode : 1;        // bit 4
            bool bLoadTextures : 1;          // bit 5
        };
    };

    // src: PDB 1.10.155 (base, the size, 0x70)
    class QueuedHandles : public QueuedFile
    {
    public:
        uint8_t unknown060[0x10];
    };
}

namespace TESModelDB
{
    // src: PDB 1.10.155 (base, AddRequest; the size, 0xd0)
    class TESQueuedHandles : public BSModelDB::QueuedHandles
    {
    public:
        void AddRequest(TESModel* apTESModel, const BSModelDB::DBTraits::ArgsType& arArgs);

        uint8_t unknown070[0x60];
    };
}

namespace BSTextureDB
{
    // src: PDB 1.10.155 (base, AddRequest; the size, 0xd0)
    class QueuedHandles : public QueuedFile
    {
    public:
        void AddRequest(const char* apNameText, bool abAllowSearch, bool abIsCubeMap, unsigned int auiLoadLevel,
                        bool abReplicateCubeMap, bool abIsSRGB, bool aAllowDegrade);

        uint8_t unknown060[0x70];
    };
}

class TESObjectCELL;

// src: PDB 1.10.155 (bases, the member, the size, 0x110); the slots before the derived classes by their offset
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner,
    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2A0();
    virtual void unknown2A8();
    virtual void unknown2B0();
    virtual void unknown2B8();
    virtual void unknown2C0();
    virtual void unknown2C8();
    virtual void unknown2D0();
    virtual void unknown2D8();
    virtual void unknown2E0();
    virtual void unknown2E8();
    virtual void unknown2F0();
    virtual void unknown2F8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3A0();
    virtual void unknown3A8();
    virtual void unknown3B0();
    virtual void unknown3B8();
    virtual void unknown3C0();
    virtual void unknown3C8();
    virtual void unknown3D0();
    virtual void unknown3D8();
    virtual void unknown3E0();
    virtual void unknown3E8();
    virtual void unknown3F0();
    virtual void unknown3F8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual void unknown458();
    virtual void unknown460();
    virtual void unknown468();
    virtual void unknown470();
    TESObjectCELL* pParentCell;   // b8
    uint8_t unknown0C0[0x50];
};

// src: PDB 1.10.155 (base, HasPerkEntries, the size, 0x490); the slots before it by their offset
class Actor : public TESObjectREFR
{
public:
    virtual void unknown478();
    virtual void unknown480();
    virtual void unknown488();
    virtual void unknown490();
    virtual void unknown498();
    virtual void unknown4A0();
    virtual void unknown4A8();
    virtual void unknown4B0();
    virtual void unknown4B8();
    virtual void unknown4C0();
    virtual void unknown4C8();
    virtual void unknown4D0();
    virtual void unknown4D8();
    virtual void unknown4E0();
    virtual void unknown4E8();
    virtual void unknown4F0();
    virtual void unknown4F8();
    virtual void unknown500();
    virtual void unknown508();
    virtual void unknown510();
    virtual void unknown518();
    virtual void unknown520();
    virtual void unknown528();
    virtual void unknown530();
    virtual void unknown538();
    virtual void unknown540();
    virtual void unknown548();
    virtual void unknown550();
    virtual void unknown558();
    virtual void unknown560();
    virtual void unknown568();
    virtual void unknown570();
    virtual void unknown578();
    virtual void unknown580();
    virtual void unknown588();
    virtual void unknown590();
    virtual void unknown598();
    virtual void unknown5A0();
    virtual void unknown5A8();
    virtual void unknown5B0();
    virtual void unknown5B8();
    virtual void unknown5C0();
    virtual void unknown5C8();
    virtual void unknown5D0();
    virtual void unknown5D8();
    virtual void unknown5E0();
    virtual void unknown5E8();
    virtual void unknown5F0();
    virtual void unknown5F8();
    virtual void unknown600();
    virtual void unknown608();
    virtual void unknown610();
    virtual void unknown618();
    virtual void unknown620();
    virtual void unknown628();
    virtual void unknown630();
    virtual void unknown638();
    virtual void unknown640();
    virtual void unknown648();
    virtual void unknown650();
    virtual void unknown658();
    virtual void unknown660();
    virtual void unknown668();
    virtual void unknown670();
    virtual void unknown678();
    virtual void unknown680();
    virtual void unknown688();
    virtual void unknown690();
    virtual void unknown698();
    virtual void unknown6A0();
    virtual void unknown6A8();
    virtual void unknown6B0();
    virtual void unknown6B8();
    virtual void unknown6C0();
    virtual void unknown6C8();
    virtual void unknown6D0();
    virtual void unknown6D8();
    virtual void unknown6E0();
    virtual void unknown6E8();
    virtual void unknown6F0();
    virtual void unknown6F8();
    virtual void unknown700();
    virtual void unknown708();
    virtual void unknown710();
    virtual void unknown718();
    virtual void unknown720();
    virtual void unknown728();
    virtual void unknown730();
    virtual void unknown738();
    virtual void unknown740();
    virtual void unknown748();
    virtual void unknown750();
    virtual void unknown758();
    virtual void unknown760();
    virtual void unknown768();
    virtual void unknown770();
    virtual void unknown778();
    virtual void unknown780();
    virtual void unknown788();
    virtual void unknown790();
    virtual void unknown798();
    virtual void unknown7A0();
    virtual void unknown7A8();
    virtual void unknown7B0();
    virtual void unknown7B8();
    virtual void unknown7C0();
    virtual void unknown7C8();
    virtual void unknown7D0();
    virtual void unknown7D8();
    virtual void unknown7E0();
    virtual void unknown7E8();
    virtual void unknown7F0();
    virtual void unknown7F8();
    virtual void unknown800();
    virtual void unknown808();
    virtual void unknown810();
    virtual void unknown818();
    virtual void unknown820();
    virtual void unknown828();
    virtual void unknown830();
    virtual void unknown838();
    virtual void unknown840();
    virtual void unknown848();
    virtual void unknown850();
    virtual bool HasPerkEntries(unsigned char acEntryPoint) const;

    uint8_t unknown110[0x380];
};

// src: PDB 1.10.155 (base, the size, 0xe10)
class PlayerCharacter : public Actor
{
public:
    uint8_t unknown490[0x980];
};

// the player (pPlayer, src: PDB 1.10.155): a .data global the shared map does not name
extern NiPointer<PlayerCharacter> pPlayer_2;

// the queued grenade trajectory preload (PerkUtilities::spGrenadeTrajectoryPreload, src: PDB 1.10.155):
// a .data global the shared map does not name
extern NiPointer<QueuedFile> PerkUtilities_spGrenadeTrajectoryPreload;

namespace PerkUtilities
{
    // src: PC_PDB_2019 0x140ec4a10
    void PreloadGrenadeTrajectory()
    {
        if (pPlayer_2->HasPerkEntries(0x85))
        {
            TESObjectSTAT* pGrenadeModel = PerkGrenadeTrajectoryObject_DO.QFormT<TESObjectSTAT>();
            TESEffectShader* pGrenadeShader = PerkGrenadeTrajectoryShader_DO.QFormT<TESEffectShader>();
            if (!PerkUtilities_spGrenadeTrajectoryPreload && pGrenadeModel && pGrenadeShader)
            {
                PerkUtilities_spGrenadeTrajectoryPreload = new QueuedFile(IO_TASK_PRIORITY_CRITICAL, 0, true);

                BSAutoQueuedResourceCollection<TESModelDB::TESQueuedHandles> queuedModels(
                    IO_TASK_PRIORITY_CRITICAL, PerkUtilities_spGrenadeTrajectoryPreload);
                queuedModels->AddRequest(pGrenadeModel,
                                         BSModelDB::DBTraits::ArgsType(LOD_MULT_NONE, true, false, 0, true, true, true, true));
                queuedModels->AddRequest(pGrenadeShader,
                                         BSModelDB::DBTraits::ArgsType(LOD_MULT_NONE, true, false, 0, true, true, false, true));

                BSAutoQueuedResourceCollection<BSTextureDB::QueuedHandles> queuedTextures(
                    IO_TASK_PRIORITY_CRITICAL, PerkUtilities_spGrenadeTrajectoryPreload);
                if (pGrenadeShader->GetTextureShaderTexture())
                {
                    const char* pTextureName = pGrenadeShader->TextureShaderTexture.TextureName.QString();
                    queuedTextures->AddRequest(pTextureName, true, false, 0, false, false, true);
                }
                if (pGrenadeShader->GetBlockOutTexture())
                {
                    const char* pTextureName = pGrenadeShader->BlockOutTexture.TextureName.QString();
                    queuedTextures->AddRequest(pTextureName, true, false, 0, false, false, true);
                }
                if (pGrenadeShader->GetPaletteTexture())
                {
                    const char* pTextureName = pGrenadeShader->PaletteTexture.TextureName.QString();
                    queuedTextures->AddRequest(pTextureName, true, false, 0, false, false, true);
                }
            }
        }
        else
        {
            PerkUtilities_spGrenadeTrajectoryPreload = 0;
        }
    }
}
}   // namespace ns_PerkUtilities_PreloadGrenadeTrajectory

// @f4 0x140ec5230  game/ai/PlayerCharacter.cpp:3625
namespace ns_PlayerCharacter_lambda_81a98a73_operator_call {

// A counted pointer to a reference-counted object.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
        {
            m_pObject->DecRefCount();
        }
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
            {
                apObject->IncRefCount();
            }
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
            {
                pOld->DecRefCount();
            }
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// TESObjectREFR::GetTeleport and TESObjectREFR::GetDistanceSqFromReference; the shared header does not declare them yet.
DoorTeleportData* TESObjectREFR_GetTeleport(const TESObjectREFR* apRef);
float TESObjectREFR_GetDistanceSqFromReference(const TESObjectREFR* apRef, const TESObjectREFR* apOther, bool abDisabledRefs, bool abIgnoreWorldspace,
                    bool abUse3D);

// The player.
extern TESObjectREFR* pPlayer_2;

// One slot of the handle manager's table: the handle's age and in-use bits, and the object it stands for.
struct HandleEntry
{
    bool IsInUse() const { return (uiBits >> 26) & 1; }
    unsigned int QAge() const { return uiBits & 0x3e00000; }

    unsigned int uiBits;
    BSHandleRefObject* pObject;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Q14: BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer, carried here as a body. The game
// compiles this template member in the same file, out of line, and the callback below depends on that: because the
// compiler can see that the function keeps no pointer to arSmartPointer, the callback holds the reference in a register
// across its calls. This body follows the game's function (look the handle up, check its age and index, clear both
// on a stale handle) but is not checked byte for byte; the unit's own definition replaces it.
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ObjectRefHandle& arHandle, NiPointer<TESObjectREFR>& arSmartPointer)
{
    const unsigned int uiBits = arHandle.iBits;
    if (uiBits)
    {
        const unsigned int uiIndex = uiBits & 0x1fffff;
        const unsigned int uiAge = uiBits & 0x3e00000;
        const HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        arSmartPointer = static_cast<TESObjectREFR*>(rEntry.pObject);
        if (!rEntry.IsInUse() || rEntry.QAge() != uiAge || (static_cast<BSHandleRefObject*>(arSmartPointer.m_pObject)->GetRefCount() >> 11) != uiIndex)
        {
            arHandle.iBits = 0;
            arSmartPointer = 0;
        }
    }
    else
    {
        arSmartPointer = 0;
    }
    return arSmartPointer != 0;
}

inline bool IsDisabled(const TESForm* apForm) { return (apForm->iFormFlags >> 11) & 1; }

// A scrap array of references kept sorted by distance from the player.
struct SortedRefArray : public BSScrapArrayAllocator, public BSTArrayBase
{
    // Orders two references by their distance from the player.
    static __forceinline int Compare(TESObjectREFR* apLeft, TESObjectREFR* apRight)
    {
        TESObjectREFR* pPlayer = pPlayer_2;
        return (int)(TESObjectREFR_GetDistanceSqFromReference(apLeft, pPlayer, false, false, true) - TESObjectREFR_GetDistanceSqFromReference(apRight, pPlayer, false, false, true));
    }

    __forceinline void InsertSorted(TESObjectREFR* apItem)
    {
        unsigned int uiIndex = 0xFFFFFFFF;
        int iLow = 0;
        if (size == 0)
        {
            uiIndex = 0;
        }
        else
        {
            int iHigh = size - 1;
            while (iLow <= iHigh && uiIndex == 0xFFFFFFFF)
            {
                unsigned int uiMiddle = iLow + ((iHigh - iLow) >> 1);
                int iResult = Compare(apItem, static_cast<TESObjectREFR**>(data)[uiMiddle]);
                if (iResult > 0)
                {
                    iLow = uiMiddle + 1;
                }
                else if (iResult < 0)
                {
                    iHigh = uiMiddle - 1;
                }
                else
                {
                    uiIndex = uiMiddle;
                }
            }
            if (uiIndex == 0xFFFFFFFF)
            {
                uiIndex = iLow;
            }
        }
        if (uiIndex != 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
            if (InsertUninitialized(functor, data, capacity, uiIndex, sizeof(TESObjectREFR*)))
            {
                new (&static_cast<TESObjectREFR**>(data)[uiIndex]) TESObjectREFR*(apItem);
            }
        }
    }
};

// The captures of the callback that collects the doors near the player.
struct NearbyDoorCollector
{
    BSContainer::ForEachResult operator()(const void* apKey, ObjectRefHandle& ahRef) const;

    const float* pfMaxDistanceSq;
    SortedRefArray* pDoors;
};

// A lambda's operator() in the game (PlayerCharacter.cpp); the closure's name and its two captures are reasoned.
// src: PC_PDB_2019 0x140ec5230
BSContainer::ForEachResult NearbyDoorCollector::operator()(const void* apKey, ObjectRefHandle& ahRef) const
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ahRef, spref);
    if (spref)
    {
        if (TESObjectREFR_GetTeleport(spref) && !(TESObjectREFR_GetDistanceSqFromReference(spref, pPlayer_2, false, false, true) >= *pfMaxDistanceSq) &&
            !IsDisabled(spref))
        {
            pDoors->InsertSorted(spref);
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_PlayerCharacter_lambda_81a98a73_operator_call

// @f4 0x140ec6ba0  game/ai/PlayerCharacter.cpp:13575
namespace ns_PlayerCharacter_lambda_a9a889ce_operator_call {
class TESBoundObject : public TESForm {};
class TESObjectLIGH : public TESBoundObject {
public:
    char components[0x148 - sizeof(TESBoundObject)];
    struct { int time; } data;
};
class NiLight : public NiRefObject {};
class BSLight : public NiRefObject {
public:
    char lightState[0xb8 - sizeof(NiRefObject)];
    NiLight* spLight;
};
template<class T> class NiPointer {
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    void operator=(T* p) {
        T* old = m_pObject;
        if (old != p) {
            if (p) p->IncRefCount();
            m_pObject = p;
            if (old) old->DecRefCount();
        }
    }
};
struct REFR_LIGHT {
    NiPointer<NiLight> spLight;
    NiPointer<BSLight> spBSLight;
    float fWantDimmer;
};
class PlayerCharacter : public Actor {
public:
    char playerState[0xc28 - sizeof(Actor)];
    BSLight* firstPersonLight;
    BSLight* thirdPersonLight;
};
struct NiAVObject { char nodeState[0x108]; unsigned flags; };
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long refCount;
};
class BGSObjectInstance;
extern void BGSObjectInstance_ctor_TESForm(BGSObjectInstance*, TESForm*, TBO_InstanceData*);
class BGSObjectInstance {
public:
    TESForm* object;
    TBO_InstanceData* instanceData;
    BGSObjectInstance(TESForm* form, TBO_InstanceData* data) {
        BGSObjectInstance_ctor_TESForm(this, form, data);
    }
    ~BGSObjectInstance() {
        TBO_InstanceData* data = instanceData;
        if (data && !_InterlockedDecrement(&data->refCount)) delete data;
    }
};
class ActorEquipManager;
extern ActorEquipManager* BSTSingletonSDMBase_pinstanceS_ActorEquipManager;
extern PlayerCharacter* pPlayer_2;
extern float appTimer_fDelta;
extern float BGSInventoryList_ModTorchTimer(BGSInventoryList*, float);
extern bool ActorEquipManager_UnequipObject(ActorEquipManager*, Actor*, const BGSObjectInstance&, unsigned, const BGSEquipSlot*, unsigned, bool, bool, bool, bool, const BGSEquipSlot*);
extern bool TESObjectREFR_GetLight(const TESObjectREFR*, REFR_LIGHT&);
extern void TESObjectLIGH_Update_NiPointer(TESObjectLIGH*, const NiPointer<NiLight>&, TESObjectREFR*, float);
template <class T, unsigned N>
class StackIndexStorage {
public:
  unsigned capacity : 31;
  unsigned local : 1;
  union {
    T *heap;
    T buffer[N];
  };
  const T *GetData() const { return local ? buffer : heap; }
};
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(StackIndexStorage<unsigned, 4> *);
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);
struct SmallStackArray : StackIndexStorage<unsigned, 4>, BSTArrayBase {
  SmallStackArray() {
    capacity = 0;
    local = 1;
    BSTArrayBase_ctor(this);
  }
  ~SmallStackArray() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
};
struct RemoveItemData {
  SmallStackArray StackDataA;
  TESBoundObject *pObject;
  int iNumber;
  unsigned eReason;
  TESObjectREFR *pOtherContainer;
  const NiPoint3 *pDropLoc;
  const NiPoint3 *pRotate;
  RemoveItemData(TESBoundObject *obj, int n, unsigned reason, TESObjectREFR *dst) : pObject(obj), iNumber(n), eReason(reason), pOtherContainer(dst), pDropLoc(0), pRotate(0) {}
};

struct PlayerMethods {
    void* formMethods[0x6d];
    unsigned* (*RemoveItem)(PlayerCharacter*, unsigned*, RemoveItemData&);
    void* referenceMethods[0x8b-0x6e];
    NiAVObject* (*Get3D)(PlayerCharacter*, bool);
};
inline const PlayerMethods& Methods(PlayerCharacter* actor) { return **reinterpret_cast<PlayerMethods**>(actor); }
struct EquippedItem {
    TESObjectLIGH* object;
    TBO_InstanceData* instanceData;
    BGSEquipSlot* slot;
};
struct lambda_a9a889ce7eb889ac65e5fa8e614b21d9 {
    PlayerCharacter* player;
    float* delta;
    int operator()(const EquippedItem& arEquippedItem) const;
};
// src: PC_PDB_2019 0x140ec6ba0
int lambda_a9a889ce7eb889ac65e5fa8e614b21d9::operator()(const EquippedItem& arEquippedItem) const {
    TESObjectLIGH* light = arEquippedItem.object;
    if (float(light->data.time) >= 0.0f &&
        (!player->pInventoryList || !(BGSInventoryList_ModTorchTimer(player->pInventoryList, -appTimer_fDelta) > 0.0f))) {
        ActorEquipManager_UnequipObject(BSTSingletonSDMBase_pinstanceS_ActorEquipManager, pPlayer_2, BGSObjectInstance(light, 0), 1, arEquippedItem.slot, ~0u, false, false, true, false, 0);
        RemoveItemData data(light, 1, 0, 0);
        unsigned removed;
        Methods(player).RemoveItem(player, &removed, data);
    }
    REFR_LIGHT lightData;
    if (TESObjectREFR_GetLight(player, lightData) && player->firstPersonLight && player->thirdPersonLight) {
        if (lightData.spLight.m_pObject == player->firstPersonLight->spLight && (Methods(player).Get3D(player, true)->flags & 1))
            lightData.spLight = player->thirdPersonLight->spLight;
        else if (lightData.spLight.m_pObject == player->thirdPersonLight->spLight && (Methods(player).Get3D(player, false)->flags & 1))
            lightData.spLight = player->firstPersonLight->spLight;
        TESObjectLIGH_Update_NiPointer(light, lightData.spLight, player, *delta);
    }
    return 1;
}
}   // namespace ns_PlayerCharacter_lambda_a9a889ce_operator_call

// @f4 0x140ec7bc0  game/ai/PlayerCharacter.cpp:17007
namespace ns_PerkUtilities_CreateGrenadeTrajectory {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned);

    static void* AllocAligned(size_t size, uint32_t alignment)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Allocate(size, alignment, true);
    }

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

class TESForm
{
public:
    virtual void VFunc000();
    void SetTemporary();

    uint64_t form08;
    uint64_t form10;
    uint64_t form18;
};


class NiPoint3
{
public:
    float x;
    float y;
    float z;

    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

class TESObjectREFR : public TESForm
{
public:
    TESObjectREFR();

    static void* operator new(size_t size)
    {
        return MemoryManager::AllocAligned(size, 0x10);
    }

    static void operator delete(void*);

    virtual void VFunc000(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent();
    virtual void InitComponent(); virtual void VFunc005(); virtual void VFunc006(); virtual void InitializeData();
    virtual void ClearData(); virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit();
    virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast();
    virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown();
    virtual void GetRandomAnim(); virtual void GetPlayable(); virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker();
    virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject();
    virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound();
    virtual void SavePreviewTransform(); virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject();
    virtual void IsMagicItem(); virtual void IsWater(); virtual void VFunc050(); virtual void VFunc051();
    virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup();
    virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID();
    virtual void IsParentForm(); virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate();
    virtual void Activate(); virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame();
    virtual void GetObjectTemplate(); virtual void GetPreviewTransform(); virtual void GetSoundTagComponent(); virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl(); virtual void GetDesirability(); virtual void Predestroy(); virtual void PreModelLoaderQueueing();
    virtual void VFunc076(); virtual void VFunc077(); virtual void IsTalking(); virtual void ForceEditorLocation();
    virtual void Update3DPosition(); virtual void UpdateSoundCallBack(); virtual void SetDialoguewithPlayer(); virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS(); virtual void GetFullLODRef(); virtual void SetFullLODRef(); virtual void GetSequencer();
    virtual void QCanUpdateSync(); virtual void GetAllowPromoteToPersistent(); virtual void DoesFloat(); virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene(); virtual void SetCurrentScene(); virtual void UpdateInDialogue(); virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch(); virtual void StopCurrentDialogue(); virtual void FadeCurrentDialogue(); virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue(); virtual void SetActorCause(); virtual void GetActorCause(); virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound(); virtual void GetStartingAngle(); virtual void GetStartingLocation(); virtual void SetStartingPosition();
    virtual void UpdateRefLight(); virtual void RemoveItem(); virtual void AddWornOutfitImpl(); virtual void AddWornItem();
    virtual void VFunc112(); virtual void VFunc113(); virtual void SetEquipStateLocked(); virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot(); virtual void RemoveAllObjectsWorn(); virtual void PostRemoveWornObject(); virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags(); virtual void AdjustItemWeight(); virtual void AddObjecttoContainer(); virtual void GetLookingAtLocation();
    virtual void GetMagicCaster(); virtual void GetMagicTarget(); virtual void IsChild(); virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase(); virtual void GetFaceNodeSkinned(); virtual void GetFaceNode(); virtual void ClampToGround();
    virtual void DetachHavok(); virtual void InitHavok(); virtual void Load3D(); virtual void Release3DRelatedData();
    virtual void Set3D(); virtual void ShouldBackgroundClone(); virtual void IsReadyForAttach(); virtual void VFunc139();
    virtual void VFunc140(); virtual void GetFullyLoaded3D(); virtual void Is3rdPersonVisible(); virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel(); virtual void GetVisualsRace(); virtual void GetPhysicsTransform(); virtual void GetBoundMin();
    virtual void GetBoundMax(); virtual void GetBehaviorRootNameOverrides(); virtual void GetBehaviorRootNameReplacement(); virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized(); virtual void InitNonNPCAnimation(); virtual void CheckAndFixSkinAndBoneOrder(); virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading(); virtual void ShouldSaveAnimationOnSaving(); virtual void ShouldPerformRevert(); virtual void UpdateAnimation();
    virtual void CollectPickNodes(); virtual void VFunc161(); virtual void VFunc162(); virtual void GetCurrentBiped();
    virtual void SetBiped(); virtual void AttachWeapon(); virtual void RemoveWeapon(); virtual void CreateInventoryList();
    virtual void DestroyInventoryList(); virtual void SetRunsInLow();
    virtual void SetObjectReference(TESForm* baseForm); // +0x550

    void SetLocationOnReference(const NiPoint3& location);

    BSHandleRefObject refHandle; // +0x20
    uint64_t refr30; uint64_t refr38; uint64_t refr40; uint64_t refr48;
    uint64_t refr50; uint64_t refr58; uint64_t refr60; uint64_t refr68;
    uint64_t refr70; uint64_t refr78; uint64_t refr80; uint64_t refr88;
    uint64_t refr90; uint64_t refr98; uint64_t refrA0; uint64_t refrA8;
    uint64_t refrB0; uint64_t refrB8; uint64_t refrC0; uint64_t refrC8;
    uint64_t refrD0; uint64_t refrD8; uint64_t refrE0; uint64_t refrE8;
    uint64_t refrF0; uint64_t refrF8; uint64_t refr100; uint64_t refr108;
};

// Check size: TESForm has no virtuals -> vtable is at +0x00, TESForm data at +0x08..0x27?
// Wait: let's fix layout so refHandle is at +0x20 and sizeof(TESObjectREFR) == 0x110!
class TESObjectCELL
{
public:
    void AddReference(TESObjectREFR* ref, bool flag);
};

class TESAmmo;
class BGSProjectile;

class TESObjectWEAP
{
public:
    struct InstanceData;
    BGSProjectile* GetProjectile(const TESAmmo* ammo, const InstanceData* instanceData) const;
};

template <class T>
class BGSObjectInstanceT
{
public:
    T* object;
    typename T::InstanceData* instanceData;
};

class BGSEquipIndex
{
public:
    BGSEquipIndex() : index(0) {}
    uint32_t index;
};


template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() { this->handle = 0; }
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* object);
};

class Actor
{
public:
    BGSEquipIndex GetWeaponEquipIndex(const BGSObjectInstanceT<TESObjectWEAP>& weapon) const;

    uint64_t actor00; uint64_t actor08; uint64_t actor10; uint64_t actor18;
    uint64_t actor20; uint64_t actor28; uint64_t actor30; uint64_t actor38;
    uint64_t actor40; uint64_t actor48; uint64_t actor50; uint64_t actor58;
    uint64_t actor60; uint64_t actor68; uint64_t actor70; uint64_t actor78;
    uint64_t actor80; uint64_t actor88; uint64_t actor90; uint64_t actor98;
    uint64_t actorA0; uint64_t actorA8; uint64_t actorB0;
    TESObjectCELL* parentCell;  // 0xb8
};

extern TESForm* PerkGrenadeTrajectoryObject_DO_pForm;
extern float fPerkGrenadeTrajectoryStartHeightOffset_uValue_str;
extern Actor* pPlayer_2;
extern uint32_t PerkUtilities_hGrenadeTrajectory;
extern BGSProjectile* PerkUtilities_pGrenadeProjectile;
extern uint32_t PerkUtilities_GrenadeEquipIndex;

namespace PerkUtilities
{
    void RemoveGrenadeTrajectory();
    void CreateGrenadeTrajectory(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon);
}

// src: PC_PDB_2019 0x140ec7bc0
void PerkUtilities::CreateGrenadeTrajectory(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon)
{
    RemoveGrenadeTrajectory();
    TESForm* baseForm = PerkGrenadeTrajectoryObject_DO_pForm;
    if (baseForm)
    {
        TESObjectREFR* ref = new TESObjectREFR();
        if (ref)
        {
            ref->refHandle.IncRefCount();
        }
        ref->SetTemporary();
        ref->SetObjectReference(baseForm);
        NiPoint3 loc(0.0f, 0.0f, fPerkGrenadeTrajectoryStartHeightOffset_uValue_str);
        ref->SetLocationOnReference(loc);
        pPlayer_2->parentCell->AddReference(ref, false);
        PerkUtilities_hGrenadeTrajectory = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(ref).handle;
        PerkUtilities_pGrenadeProjectile = arWeapon.object->GetProjectile(0, arWeapon.instanceData);
        PerkUtilities_GrenadeEquipIndex = pPlayer_2->GetWeaponEquipIndex(arWeapon).index;
        ref->refHandle.DecRefCount();
    }
}
}   // namespace ns_PerkUtilities_CreateGrenadeTrajectory

// @f4 0x140ec8640  game/ai/PlayerCharacter.cpp:17445
namespace ns_SpellExpiredFeedback_Request {
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    void* GetData() { return (capacity & 0x80000000) ? local : heap; }
    uint32_t GetCapacity() const { return capacity & ~0x80000000; }

    uint32_t capacity;
    union
    {
        void* heap;
        char local[N];
    };
};


struct BSAutoWriteLock
{
    explicit BSAutoWriteLock(BSReadWriteLock* l) throw() : lock(l) { lock->LockForWrite(); }
    ~BSAutoWriteLock() throw()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

class MagicItem;

extern BSReadWriteLock SpellExpiredFeedback_RWLock;
extern BSTSmallArrayHeapAllocator<32> SpellExpiredFeedback_DataA;
extern BSTArrayBase SpellExpiredFeedback_DataA_iSize;

struct MagicItem
{
    static void Request(MagicItem* apSpell);
};

// src: PC_PDB_2019 0x140ec8640
void MagicItem::Request(MagicItem* apSpell)
{
    BSAutoWriteLock guard(&SpellExpiredFeedback_RWLock);
    if (apSpell) {
        uint32_t found = 0xffffffff;
        uint32_t count = SpellExpiredFeedback_DataA_iSize.size;
        for (uint32_t i = 0; i < count; ++i) {
            if (found != 0xffffffff)
                return;
            if (((MagicItem**)SpellExpiredFeedback_DataA.GetData())[i] == apSpell)
                found = i;
        }
        if (found != 0xffffffff)
            return;
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<32> > functor(&SpellExpiredFeedback_DataA);
        uint32_t index = SpellExpiredFeedback_DataA_iSize.AddUninitialized(functor, SpellExpiredFeedback_DataA.GetCapacity(), sizeof(MagicItem*));
        if (index != 0xffffffff) {
            MagicItem** slot = &((MagicItem**)SpellExpiredFeedback_DataA.GetData())[index];
            if (slot)
                *slot = apSpell;
        }
    }
}
}   // namespace ns_SpellExpiredFeedback_Request

// @f4 0x140ec8ed0  game/ai/ProcessLists.h:437
namespace ns_PlayerCharacter_lambda_5f30213e_operator_call {

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};


// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = rEntry.spPointer.m_pObject;
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// What a container's visitor tells the loop after one item.  src: PC_PDB_2019 BSContainer::ForEachResult
namespace BSContainer {
enum ForEachResult {
    FOR_EACH_STOP = 0,
    FOR_EACH_CONTINUE = 1
};
}

// The visitor the handle lambda forwards each live actor to.
struct Unknown_Lambda {
    // src: PC_PDB_2019 0x14105a800 (a lambda's operator())
    BSContainer::ForEachResult PlayerCharacter_lambda_e5433ec1_operator_call(Actor& arActor) const;
};

// The captures of the lambda: the actor visitor, by reference.
struct LocalUnknown_Lambda {
    // Visits the handle's actor, if it still exists.
    BSContainer::ForEachResult PlayerCharacter_lambda_5f30213e_operator_call(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor) const;

    Unknown_Lambda& rFunctor;
};

// src: PC_PDB_2019 0x14105a8b0 (a lambda's operator())
BSContainer::ForEachResult LocalUnknown_Lambda::PlayerCharacter_lambda_5f30213e_operator_call(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor) const
{
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahActor, spactor);
    if (spactor) {
        return rFunctor.PlayerCharacter_lambda_e5433ec1_operator_call(*spactor);
    }
    return BSContainer::FOR_EACH_CONTINUE;
}
}   // namespace ns_PlayerCharacter_lambda_5f30213e_operator_call

// @f4 0x140ec93c0  shared/tesforms/world/BGSLoadedReferenceCollection.h:59
namespace ns_PlayerCharacter_lambda_8e9c9783_operator_call {
// addr: 0x14070dfe0
// src: reasoned; PC_PDB_2019 0x14070dfe0 (lambda operator() in BGSProcedureUseMagic, params __formal, ahRef, local spref)

struct BSHandleRefObject {
    virtual void V00();
    virtual void DeleteThis();
    long m_uiRefCount;
};

struct TESObjectREFR {
    char pad00[0x20];
    BSHandleRefObject handleRef;
};

template <class T>
struct NiPointer {
    T* m_pObject;

    ~NiPointer() throw() {
        if (m_pObject) {
            BSHandleRefObject* ref = &m_pObject->handleRef;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0) {
                ref->DeleteThis();
            }
        }
    }
};

struct Closure {
    void* pOwner;
};

bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const uint32_t& ahRef, TESObjectREFR*& aspOut);
int PlayerCharacter_lambda_b9221fcd_operator_call(void* apOwner, TESObjectREFR* apRef);

int PlayerCharacter_lambda_8e9c9783_operator_call(Closure* apThis, int, const uint32_t& ahRef) {
    TESObjectREFR* raw = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ahRef, raw);
    NiPointer<TESObjectREFR> spref;
    spref.m_pObject = raw;
    if (spref.m_pObject) {
        return PlayerCharacter_lambda_b9221fcd_operator_call(apThis->pOwner, spref.m_pObject);
    }
    return BSContainer::Continue;
}
}   // namespace ns_PlayerCharacter_lambda_8e9c9783_operator_call

// @f4 0x140eca400  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_0c7106c0 {
struct Sub { uint64_t pad0; void* key; };
struct Elem { Sub* sub; uint64_t pad1; };
struct Ctx {
    void* target;
    int operator()(const Elem& e, bool& remove) const {
        remove = (e.sub->key == target);
        return 1;
    }
};

struct Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    Elem* Data() const { return static_cast<Elem*>(data); }

    struct Iter {
        Elem* ptr;
        Iter(Elem* p) : ptr(p) {}
        ~Iter() {}
        bool operator!=(const Iter& o) const { return ptr != o.ptr; }
    };

    Iter begin() const { return Iter(size == 0 ? 0 : Data()); }
    Iter end() const { return Iter(size == 0 ? 0 : Data() + size); }

    void ForEachRemovable(Ctx& ctx, bool fastRemove);
};

// Iterates array entries and removes elements whose nested object matches the context key.
// src: PC_PDB_2019 0x140eca400
void Array::ForEachRemovable(Ctx& aFunctor, bool abRemoveFast) {
    Iter it = begin();
    int res = 1;
    while (it != end() && res == 1) {
        bool remove = false;
        res = aFunctor(*it.ptr, remove);
        if (remove) {
            uint32_t idx = static_cast<uint32_t>(it.ptr - Data());
            if (abRemoveFast) {
                uint32_t count = 1;
                uint32_t remain = size - idx - 1;
                if (remain < count) {
                    count = remain;
                }
                MoveItems(data, idx, size - count, count, sizeof(Elem));
                it.ptr = (--size == 0) ? 0 : (Data() + idx);
            } else {
                if (size == 1) {
                    if (data) {
                        size = 0;
                        it.ptr = 0;
                        continue;
                    }
                } else {
                    MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(Elem));
                    --size;
                }
                it.ptr = (size == 0) ? 0 : (Data() + idx);
            }
        } else {
            ++it.ptr;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_0c7106c0

// @f4 0x140eca550  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_91616393 {

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t m_handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    Handle m_handle;
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    void IncRefCount() {
        _InterlockedIncrement(&m_uiRefCount);
    }

    uint32_t QHandleIndex() const {
        return static_cast<uint32_t>(m_uiRefCount) >> 11;
    }

    long m_uiRefCount;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

class Actor : public TESObjectREFR {
public:
    bool IsFollowing(Actor* apTarget);
};


class BSPointerHandleManagerEntry {
public:
    uint32_t m_handle;
    BSHandleRefObject* m_pObject;
};

extern BSPointerHandleManagerEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// @f4-second-body 0x140023870
template <>
inline bool BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
    const BSPointerHandle<Actor>& arHandle,
    NiPointer<Actor>& arSmartPointer)
{
    uint32_t uiHandle = arHandle.m_handle.m_handle;
    if (uiHandle) {
        uint32_t uiIndex = uiHandle & 0x1fffff;
        uint32_t uiAge = uiHandle & 0x3e00000;
        BSPointerHandleManagerEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        arSmartPointer = static_cast<Actor*>(static_cast<TESObjectREFR*>(entry.m_pObject));
        if (!(entry.m_handle & 0x4000000) || (entry.m_handle & 0x3e00000) != uiAge ||
            arSmartPointer->QHandleIndex() != uiIndex) {
            arSmartPointer = 0;
        }
    } else {
        arSmartPointer = 0;
    }
    return arSmartPointer != 0;
}

class ExtraFollower {
public:
    struct FollowerInfo {
        BSPointerHandle<Actor> hFollower;
        float fFollowDistance;
    };
};

struct FollowerCheckFunctor {
    Actor* pTarget;
    uint32_t* pCount;

    bool operator()(const ExtraFollower::FollowerInfo& aInfo) const {
        bool bRemove = false;
        NiPointer<Actor> spActor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(aInfo.hFollower, spActor);
        if (spActor && spActor->IsFollowing(pTarget)) {
            ++(*pCount);
        } else {
            bRemove = true;
        }
        return bRemove;
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class const_iterator {
    public:
        const_iterator(T* apCurrent = 0) : pCurrent(apCurrent) {}
        ~const_iterator() {}

        bool operator!=(const const_iterator& arOther) const {
            return pCurrent != arOther.pCurrent;
        }

        const T& operator*() const { return *pCurrent; }

        T* pCurrent;
    };

    class iterator : public const_iterator {
    public:
        iterator(T* apCurrent = 0) : const_iterator(apCurrent) {}
        ~iterator() {}

        iterator& operator++() {
            ++this->pCurrent;
            return *this;
        }

        T& operator*() const { return *this->pCurrent; }
    };

    T* Data() const {
        return static_cast<T*>(this->data);
    }

    iterator begin() {
        return iterator(this->size == 0 ? 0 : Data());
    }

    iterator end() {
        return iterator(this->size == 0 ? 0 : Data() + this->size);
    }

    iterator EraseFast(iterator aPos) {
        uint32_t uiIndex = static_cast<uint32_t>(aPos.pCurrent - Data());
        uint32_t uiCount = 1;
        uint32_t uiRemaining = this->size - uiIndex - 1;
        if (uiRemaining < uiCount) {
            uiCount = uiRemaining;
        }
        MoveItems(this->data, uiIndex, this->size - uiCount, uiCount, sizeof(T));
        if (--this->size == 0) {
            return iterator(0);
        }
        return iterator(Data() + uiIndex);
    }

    iterator Erase(iterator aPos) {
        uint32_t uiIndex = static_cast<uint32_t>(aPos.pCurrent - Data());
        if (this->size == 1) {
            if (this->data) {
                this->size = 0;
            }
        } else {
            MoveItems(this->data, uiIndex, uiIndex + 1, this->size - uiIndex - 1, sizeof(T));
            --this->size;
        }
        if (this->size == 0) {
            return iterator(0);
        }
        return iterator(Data() + uiIndex);
    }

    // src: PC_PDB_2019 0x140eca550
    template <class Functor>
    void ConditionalRemove(const Functor& aFunctor, bool abRemoveFast);
};

// src: PC_PDB_2019 0x140eca550
template <>
template <>
void BSTArray<ExtraFollower::FollowerInfo, BSTArrayHeapAllocator>::ConditionalRemove<FollowerCheckFunctor>(
    const FollowerCheckFunctor& aFunctor,
    bool abRemoveFast)
{
    iterator curr = begin();
    while (this != 0 && curr != end()) {
        if (aFunctor(*curr)) {
            if (abRemoveFast) {
                curr = EraseFast(curr);
            } else {
                curr = Erase(curr);
            }
        } else {
            ++curr;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_91616393

// @f4 0x140eca990  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_BGSBehaviorRootData {

extern void BSFixedString_dtor(BSFixedString*);

struct PlayerCharacter {
    typedef bool (*VisibilityQuery)(const PlayerCharacter*);
    const VisibilityQuery* virtualTable;

    bool Is3rdPersonVisible() const { return virtualTable[142](this); }
};

namespace BSContainer {
    enum ForEachResult { Stop, Continue, SkipChildren };
}

struct BehaviorRootPredicate {
    const PlayerCharacter* player;
    BSContainer::ForEachResult operator()(const BGSBehaviorRootData& root, bool& arbRemove) const {
        arbRemove = root.bFirstPerson != !player->Is3rdPersonVisible();
        return BSContainer::Continue;
    }
};

template<class T>
class BSTArrayConstIterator {
public:
    explicit BSTArrayConstIterator(const T* current) : pCurrent(current) {}
    ~BSTArrayConstIterator() {}
    bool operator!=(const BSTArrayConstIterator& other) const {
        return pCurrent != other.pCurrent;
    }
    const T* pCurrent;
};

template<class T>
class BSTArrayIterator : public BSTArrayConstIterator<T> {
public:
    explicit BSTArrayIterator(T* current) : BSTArrayConstIterator<T>(current) {}
    ~BSTArrayIterator() {}
    BSTArrayIterator& operator++() { ++this->pCurrent; return *this; }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> Iterator;
    T* buffer() { return static_cast<T*>(this->QBuffer()); }
    Iterator at(unsigned index) {
        return Iterator(size == 0 ? nullptr : buffer() + index);
    }
    Iterator begin() { return Iterator(size == 0 ? nullptr : buffer()); }
    Iterator end() { return Iterator(size == 0 ? nullptr : buffer() + size); }
    void Remove(unsigned index, unsigned count);
    template<class Predicate> void ConditionalRemove(const Predicate&, bool);
};

// src: PC_PDB_2019 0x140eca990
template<> template<>
void BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator>::ConditionalRemove(
    const BehaviorRootPredicate& aFunctor, bool abRemoveFast)
{
    Iterator current = begin();
    BSContainer::ForEachResult result = BSContainer::Continue;
    while (result == BSContainer::Continue && current != end()) {
        bool shouldDelete = false;
        result = aFunctor(*current.pCurrent, shouldDelete);
        if (shouldDelete) {
            if (abRemoveFast) {
                unsigned index = static_cast<unsigned>(current.pCurrent - buffer());
                unsigned remaining = size - index - 1;
                unsigned moveCount = remaining < 1 ? remaining : 1;
                BGSBehaviorRootData& removed = buffer()[index];
                BSFixedString_dtor(&removed.BehaviorRootFilename);
                BSFixedString_dtor(&removed.IdleManagerRootToUse);
                MoveItems(buffer(), index, size - moveCount, moveCount, sizeof(removed));
                --size;
                current = at(index);
            } else {
                unsigned index = static_cast<unsigned>(current.pCurrent - buffer());
                Remove(index, 1);
                current = at(index);
            }
        } else {
            ++current;
        }
    }
}

}   // namespace ns_BSTArray_ConditionalRemove_BGSBehaviorRootData

// @f4 0x140ecdaa0  game/ai/ProcessLists.h:546
namespace ns_ProcessLists_ForAllActors_CheckGetMatchesPCLevelVisitor {

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};


// src: RTTI (TESBoundObject: TESForm at 0; 0x68 bytes)
// src: modding-community layout (the members)
class TESBoundObject : public TESForm
{
public:
    int16_t boundMin[3];        // 20  object bounds
    int16_t boundMax[3];        // 26
    uint32_t unk2C;             // 2c
    void* unk30;                // 30
    float unk38;                // 38
    uint32_t unk3C;             // 3c
    void* unk40;                // 40
    void* unk48;                // 48
    void* unk50;                // 50
    BGSTransform* PreviewTransform_pTransform;                // 58
    void* SoundTagComponent;                // 60
};

// src: RTTI (TESActorBaseData, the actor base data component of TESNPC)
// src: modding-community layout (the actor base flags at 08)
class TESActorBaseData
{
public:
    virtual ~TESActorBaseData();        // 00

    uint32_t actorBaseFlags;            // 08  bit 7: the level is a multiple of the player's level
};

// src: RTTI (TESNPC: TESBoundObject at 0, TESActorBaseData at 68; its other members are not used here)
class TESNPC : public TESBoundObject, public TESActorBaseData
{
};


// src: RTTI (Actor: its TESObjectREFR base is at 0)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140da4320
    TESNPC* GetNPC() const;
    // src: PC_PDB_2019 0x140df76a0
    void HandleUpdatePlayerLevel();
};

// src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks an actor up by its handle; the pointer comes back holding one reference)
inline NiPointer<Actor> LookupActorByHandle(const BSPointerHandle<Actor>& handle)
{
    NiPointer<Actor> spref;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (BSContainer::ForEachResult, the answer of a for-each callback)
// src: modding-community layout (the two values)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (CheckGetMatchesPCLevelVisitor; 1 byte, no members)
class CheckGetMatchesPCLevelVisitor
{
public:
    // src: reasoned body (lets every actor whose level follows the player's update it, then goes on to the next)
    BSContainer::ForEachResult operator()(const BSPointerHandle<Actor>& ahActor) const
    {
        // Q14: the lookup goes through an inline helper whose result is copied into the owning holder; a pointer
        // handed straight to GetSmartPointer and then to the holder gives two bytes more code.
        BSScopedHandleRef<Actor> spref(LookupActorByHandle(ahActor));
        if (spref) {
            TESNPC* pNPC = spref->GetNPC();
            // Q14: the flag is shifted down and tested as a byte; testing (actorBaseFlags & 0x80) tests the bit in
            // place and gives shorter code.
            if (pNPC && ((uint8_t)(pNPC->actorBaseFlags >> 7) & 1))
                spref->HandleUpdatePlayerLevel();
        }
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator>: the heap block at 00, then the count at 10)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    // src: reasoned name (walks the elements in order)
    struct const_iterator
    {
        const_iterator(const T* apElement) : pElement(apElement) {}
        bool operator!=(const const_iterator& arOther) const { return pElement != arOther.pElement; }
        const_iterator& operator++() { ++pElement; return *this; }
        const T& operator*() const { return *pElement; }

        const T* pElement;
    };

    // src: reasoned name (the first element, or null when the array is empty)
    // Q14: written as a null pointer that is set when the array has elements; the conditional expression
    // (size ? data : 0) builds the begin pointer in another order.
    const T* GetData() const
    {
        const T* pData = 0;
        if (size)
            pData = static_cast<const T*>(data);
        return pData;
    }

    const_iterator cbegin() const { return const_iterator(GetData()); }
    // Q14: the empty case comes first; with (size ? data + size : 0) the test is inverted and the blocks change places.
    const_iterator cend() const { return const_iterator(!size ? 0 : static_cast<const T*>(data) + size); }

    // src: reasoned body (calls the functor for every element until it asks to stop; the last answer is returned)
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        const_iterator it = cbegin();
        const_iterator itEnd = cend();
        for (; it != itEnd; ++it) {
            // Q14: the element is read through a const reference to the iterator; dereferencing the iterator
            // directly keeps it in a register, where the game keeps it on the stack and reloads it after the release.
            const const_iterator& itCurrent = it;
            eResult = functor(*itCurrent);
            if (eResult != BSContainer::kContinue)
                break;
        }
        return eResult;
    }
};

// src: PC_PDB_2019 (ProcessLists; 0x218 bytes, only the members up to the ones used here)
class ProcessLists
{
public:
    template <class Visitor>
    BSContainer::ForEachResult ForAllActors(const Visitor& aVisitor) const;

    void* pEventSinkVtbl;                                           // 00  BSTEventSink<PositionPlayerEvent>
    uint64_t uiSingletonPad;                                        // 08  BSTSingletonSDM base
    void* MovementSyncSema;                                         // 10
    float fCrimeUpdateTimer;                                        // 18
    float fRemoveExcessDeadTimer;                                   // 1c
    int iNumberHighActors;                                          // 20
    int iNumberFullyEnabledHighActors;                              // 24
    int iCrimeNumber;                                               // 28
    BSPointerHandle<Actor> hStatdetect;                             // 2c
    bool bRunDetection;                                             // 30
    bool bShowDetectionStats;                                       // 31
    bool bProcessHigh;                                              // 32
    bool bProcessLow;                                               // 33
    bool bProcessMHigh;                                             // 34
    bool bProcessMLow;                                              // 35
    bool bProcessSche;                                              // 36
    bool bShowSubtitle;                                             // 37
    bool bUpdatingLowList;                                          // 38
    float fSecondsPassedNoProcess;                                  // 3c
    BSTArray<BSPointerHandle<Actor> > HighActorHandleArray;         // 40
    BSTArray<BSPointerHandle<Actor> > LowActorHandleArray;          // 58
    BSTArray<BSPointerHandle<Actor> > MiddleHighActorHandleArray;   // 70
    BSTArray<BSPointerHandle<Actor> > MiddleLowActorHandleArray;    // 88
    BSTArray<BSPointerHandle<Actor> >* AllProcessArrays[4];         // a0  the four arrays above
};

// src: PC_PDB_2019 0x140ecdaa0
// Hands every actor of the four process lists to the visitor, until the visitor asks to stop.
template <>
BSContainer::ForEachResult ProcessLists::ForAllActors<CheckGetMatchesPCLevelVisitor>(
    const CheckGetMatchesPCLevelVisitor& aVisitor) const
{
    // Q14: the count is tested before the visitor's answer; with the answer tested first, or with a plain loop over
    // the four lists that returns early, the loop is laid out differently.
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (uint32_t i = 0; i < 4 && eResult == BSContainer::kContinue; ++i)
        eResult = AllProcessArrays[i]->ForEach(aVisitor);
    return eResult;
}
}   // namespace ns_ProcessLists_ForAllActors_CheckGetMatchesPCLevelVisitor

// @f4 0x140ecddd0  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_5f30213e {


// src: RTTI (MovementControllerNPC: intrusive ref count at +8)
class MovementControllerNPC
{
public:
    virtual ~MovementControllerNPC();
    // src: PC_PDB_2019 0x140f28da0
    bool GetControlsDriven() const;

    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    void DecRef()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0)
            delete this;
    }

    long uiRefCount;
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apObj)
    {
        if (apObj)
            apObj->IncRef();
    }
    static void Release(T* apObj)
    {
        if (apObj)
            apObj->DecRef();
    }
};

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& arOther) : pObject(arOther.pObject)
    {
        RefManager<T>::Acquire(arOther.pObject);
    }
    ~BSTSmartPointer()
    {
        RefManager<T>::Release(pObject);
    }

    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140dadbf0
    const BSTSmartPointer<MovementControllerNPC>& QMovementControllerNPC() const;
    // src: PC_PDB_2019 0x140d99110
    bool MoveToSafePoint(bool abForce);
};

// src: PC_PDB_2019 (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

struct HandleEntry
{
    uint32_t uiFlags;
    uint32_t uiPad;
    BSHandleRefObject* pObject;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
    NiPointer<T>& arSmartPointer)
{
    uint32_t uiHandle = arHandle.iBits;
    if (uiHandle != 0)
    {
        uint32_t uiIndex = uiHandle & 0x1FFFFF;
        uint32_t uiAge = uiHandle & 0x3E00000;
        HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        BSHandleRefObject* pObj = rEntry.pObject;
        arSmartPointer = pObj ? static_cast<T*>(pObj) : 0;
        uint32_t uiEntryFlags = rEntry.uiFlags;
        if ((uiEntryFlags & 0x04000000) && (uiEntryFlags & 0x3E00000) == uiAge)
        {
            if ((static_cast<uint32_t>(arSmartPointer.m_pObject->m_uiRefCount) >> 11) == uiIndex)
            {
                return arSmartPointer != 0;
            }
        }
        arHandle.iBits = 0;
        arSmartPointer = 0;
        return arSmartPointer != 0;
    }
    arSmartPointer = 0;
    return arSmartPointer != 0;
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

struct lambda_5f30213e88f720f5c33feba8a09438bf
{
};

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }

    T* pCurrent;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<const T> const_iterator;

    const_iterator begin() const
    {
        const T* p = 0;
        if (size != 0)
            p = static_cast<const T*>(this->data);
        return const_iterator(p);
    }

    const_iterator end() const
    {
        return const_iterator(size == 0 ? 0 : static_cast<const T*>(this->data) + size);
    }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const;
};

// src: PC_PDB_2019 0x140ecddd0
template <>
template <>
BSContainer::ForEachResult
BSTArray<ActorHandle, BSTArrayHeapAllocator>::ForEach<lambda_5f30213e88f720f5c33feba8a09438bf>(
    const lambda_5f30213e88f720f5c33feba8a09438bf& functor) const
{
    (void)functor;
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    const_iterator it = begin();
    const_iterator itEnd = end();
    for (; it != itEnd; ++it)
    {
        ActorHandle hActor = *it;
        NiPointer<Actor> spActor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, spActor);
        if (spActor)
        {
            BSTSmartPointer<MovementControllerNPC> spController = spActor->QMovementControllerNPC();
            if (!spController || !spController->GetControlsDriven())
                spActor->MoveToSafePoint(false);
        }
    }
    return eResult;
}
}   // namespace ns_BSTArray_ForEach_lambda_5f30213e

// @f4 0x140ecf710  game/ai/AIProcess.h:1438
namespace ns_AIProcess_ForEachEquippedItem_lambda_3ca1d188 {
struct Flagged {
    uint8_t unk00[0x1a];
    uint8_t kind;              // +0x1a
};

struct Target {
    uint8_t unk00[0x30];
    void* link;                // +0x30
};

struct Entry {
    Flagged* owner;  // +0x00
    uint8_t unk08[0x18];
    Target* target;  // +0x20
};

struct EntryArray {
    Entry* begin()
    {
        Entry* first = 0;
        if (size) {
            first = data;
        }
        return first;
    }
    Entry* end()
    {
        Entry* last;
        if (!size) {
            last = 0;
        } else {
            last = data + size;
        }
        return last;
    }

    Entry* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;             // +0x10
};

class AIProcess {
public:
    BSSpinLock* GetEquippedItemArrayLock();
    EntryArray* GetEquippedItemArray();
    uint32_t ForEachEquippedItem(uint8_t aeFormType);
};

// AIProcess::ForEachEquippedItem<lambda> in the 2019 build's symbols (a lambda instantiation has no name to give
// it here). Clears the link of every equipped item of that form type, under the process lock; always continues.
uint32_t AIProcess::ForEachEquippedItem(uint8_t aeFormType)
{
    BSAutoLock<BSSpinLock> guard(GetEquippedItemArrayLock());
    EntryArray* entries = GetEquippedItemArray();
    if (entries) {
        for (Entry* it = entries->begin(), *last = entries->end(); it != last; ++it) {
            if (it->owner->kind == aeFormType) {
                it->target->link = 0;
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_3ca1d188

// @f4 0x140ecfb60  game/ai/AIProcess.h:1438
namespace ns_AIProcess_ForEachEquippedItem_lambda_dce27d52 {
struct Flagged {
    uint8_t unk00[0x1a];
    uint8_t kind;              // +0x1a
};

struct Target {
    uint8_t unk00[0x30];
    void* link;                // +0x30
};

struct Entry {
    Flagged* owner;  // +0x00
    uint8_t unk08[0x18];
    Target* target;  // +0x20
};

struct EntryArray {
    Entry* begin()
    {
        Entry* first = 0;
        if (size) {
            first = data;
        }
        return first;
    }
    Entry* end()
    {
        Entry* last;
        if (!size) {
            last = 0;
        } else {
            last = data + size;
        }
        return last;
    }

    Entry* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;             // +0x10
};

class AIProcess {
public:
    BSSpinLock* GetEquippedItemArrayLock();
    EntryArray* GetEquippedItemArray();
    uint32_t ForEachEquippedItem(uint8_t aeFormType);
};

// AIProcess::ForEachEquippedItem<lambda> in the 2019 build's symbols (a lambda instantiation has no name to give
// it here). Clears the link of every equipped item of that form type, under the process lock; always continues.
uint32_t AIProcess::ForEachEquippedItem(uint8_t aeFormType)
{
    BSAutoLock<BSSpinLock> guard(GetEquippedItemArrayLock());
    EntryArray* entries = GetEquippedItemArray();
    if (entries) {
        for (Entry* it = entries->begin(), *last = entries->end(); it != last; ++it) {
            if (it->owner->kind == aeFormType) {
                it->target->link = 0;
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_dce27d52

// @f4 0x140ed03f0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_8e9c9783 {
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    BSUntypedPointerHandle() : uiHandle(0) {}
    uint32_t uiHandle;  // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};


// Struct name is a guess: one slot of the handle table.
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

namespace BSContainer
{
    enum ForEachResult { kStop, kContinue };
}

// Name is a guess: the inner lambda's closure type; PlayerCharacter_lambda_b9221fcd_operator_call is its operator().
class ReferenceVisitor;
BSContainer::ForEachResult PlayerCharacter_lambda_b9221fcd_operator_call(const ReferenceVisitor&, TESObjectREFR*);

// Name is ours: the original is the anonymous <lambda_8e9c97839660dcfa8356dace601e28bc>.
struct VisitReferenceHandle
{
    const ReferenceVisitor& visitor;
    BSContainer::ForEachResult operator()(unsigned int, BSPointerHandle<TESObjectREFR> handle) const
    {
        NiPointer<TESObjectREFR> ref;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, ref);
        return ref ? PlayerCharacter_lambda_b9221fcd_operator_call(visitor, ref) : BSContainer::kContinue;
    }
};

template <class K, class V> struct BSTScatterTableDefaultKVStorage
{
    K key;
    V value;
};
template <class K, class V, template <class, class> class S>
struct BSTScatterTableEntry : S<K,V> { BSTScatterTableEntry* pNext; };
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, template <class, class> class S, class Hash, class Alloc, unsigned N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<K,V,S> entry_type;
    typedef Hash hash_policy_type;
    typedef Alloc allocator_type;
};
template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    typename Traits::entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typedef typename Traits::entry_type Entry;
    Entry* pTable;

    struct Iterator
    {
        const Entry* current;
        const Entry* limit;

        bool IsFree() const
        {
            return current < limit ? current->pNext == 0 : false;
        }

        void operator++()
        {
            do { ++current; } while (IsFree());
        }

        Iterator(const BSTScatterTableBase& table) : current(0), limit(0)
        {
            if (table.pTable)
            {
                limit = table.pTable + table.uiSize;
                current = table.pTable;
                while (IsFree())
                    ++current;
            }
        }
    };

    // src: PC_PDB_2019 0x140ed03f0
    template <class F> void ForEachImpl(const F& aFunctor) const
    {
        Iterator it(*this);
        const Entry* end = pTable ? pTable + this->uiSize : 0;
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (; it.current != end && result == BSContainer::kContinue; ++it)
            result = aFunctor(it.current->key, it.current->value);
    }

};

typedef BSPointerHandle<TESObjectREFR> RefHandle;
typedef BSTScatterTableEntry<unsigned, RefHandle, BSTScatterTableDefaultKVStorage> RefEntry;
typedef BSTScatterTableTraits<unsigned, RefHandle, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned>, BSTScatterTableHeapAllocator<RefEntry>, 8> RefTraits;

template void BSTScatterTableBase<RefTraits>::ForEachImpl(const VisitReferenceHandle&) const;
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_8e9c9783

// @f4 0x140ed0610  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_e15454ee {

// src: PC_PDB_2019 (BSContainer::ForEachResult, the answer of a for-each callback)
// src: reasoned name (the enumerators: 1 lets the walk go on)
namespace BSContainer
{
    enum ForEachResult
    {
        FOR_EACH_STOP = 0,
        FOR_EACH_CONTINUE = 1
    };
}

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: PC_PDB_2019 (TESObjectCELL)

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);    // src: PC_PDB_2019 0x14000ab60
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};


// src: PC_PDB_2019 (BSTObjectArena<T,BSTObjectArenaScrapAlloc,32>)
template <class T, class Alloc, unsigned int PageSize>
class BSTObjectArena
{
public:
    // src: reasoned name (appends one item in the next free slot of the arena)
    void PushBack(const T& arItem)
    {
        void* pSlot = Reserve();
        if (pSlot)
            *static_cast<T*>(pSlot) = arItem;
    }

private:
    void* Reserve();    // src: PC_PDB_2019 0x14024b470
};

typedef BSTObjectArena<TESObjectREFR*, BSTObjectArenaScrapAlloc, 32> RefArena;

// src: PC_PDB_2019 (PerkUtilities)
namespace PerkUtilities
{
    bool CheckComponentRadarDistance(TESObjectREFR& arRef, float afDistance);  // src: PC_PDB_2019 0x140ec7590
}

// src: PC_PDB_2019 (FavoritesManager)
class FavoritesManager
{
public:
    bool DoesItemProvideComponentForFavoritedItem(const TESBoundObject* apItem) const;    // src: PC_PDB_2019 0x1412707b0
};

// src: PC_PDB_2019 (FavoritesManager::pinstanceS)
extern FavoritesManager* BSTSingletonSDMBase_pinstanceS_FavoritesManager;

// src: reasoned name (the closure of the outer lambda: the search radius and the result arena, both by reference)
struct ComponentRadarSearch
{
    float& rfRadius;            // 00
    RefArena& rFoundRefs;       // 08
};

// src: PC_PDB_2019 (<lambda_e15454ee7c98f4f52d50859e6b3f00c4>, a lambda of Game/AI/PlayerCharacter.cpp)
// src: reasoned name (the closure type; it holds the enclosing closure it was written in)
struct lambda_e15454ee7c98f4f52d50859e6b3f00c4
{
    ComponentRadarSearch* pOuter;

    BSContainer::ForEachResult operator()(const uint32_t&, BSPointerHandle<TESObjectREFR>& ahRef) const
    {
        // Look the reference up by its handle.
        // Q14: the looked-up pointer is copied into a second holder that owns the release; one owning holder handed
        // straight to the lookup compiles to a function of another size.
        NiPointer<TESObjectREFR> spLookup;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, spLookup);
        BSScopedHandleRef<TESObjectREFR> spref(spLookup);
        if (spref) {
            // Q14: the enclosing closure is read into a local first; read through the member at each use, the
            // function comes out at another size.
            ComponentRadarSearch* pSearch = pOuter;
            // A reference within radar range whose base object gives a component of a favorited item is kept.
            if (PerkUtilities::CheckComponentRadarDistance(*spref, pSearch->rfRadius)
                && BSTSingletonSDMBase_pinstanceS_FavoritesManager->DoesItemProvideComponentForFavoritedItem(spref->data.pObjectReference)) {
                pSearch->rFoundRefs.PushBack(spref.m_pObject);
            }
        }
        return BSContainer::FOR_EACH_CONTINUE;
    }
};

// src: PC_PDB_2019 (BSTScatterTableDefaultHashPolicy<Key>)
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key,Value,BSTScatterTableDefaultKVStorage>: key 0, value 04, chain link 08)
// src: modding-community layout (a slot is free while its chain link is empty)
template <class Key, class Value, class KVStorage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 04
    BSTScatterTableEntry* pNext;    // 08
};

// src: PC_PDB_2019 (BSTScatterTableTraits<Key,Value,KVStorage,HashPolicy,Allocator,8>)
template <class Key, class Value, class KVStorage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<Key, Value, KVStorage> EntryType;
};

// src: PC_PDB_2019 (BSTScatterTableBase<Traits>; 0x28 bytes, the entries at 20)
// src: modding-community layout (the BSTScatterTableKernel members)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::EntryType EntryType;

    // src: reasoned name (walks the used slots; it stops at the end of the slot array)
    struct const_iterator
    {
        const_iterator(EntryType* apEntry, EntryType* apEnd) : pEntry(apEntry), pEnd(apEnd) {}

        const EntryType& operator*() const { return *pEntry; }
        const EntryType* operator->() const { return pEntry; }
        const_iterator& operator++()
        {
            do {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pEntry != arOther.pEntry; }

        EntryType* pEntry;
        EntryType* pEnd;
    };

    // src: reasoned name (the first used slot, or no slot when the table has no slot array)
    const_iterator begin() const
    {
        const_iterator it(0, 0);
        if (pTable) {
            it.pEnd = pTable + uiCapacity;
            it.pEntry = pTable;
            // Q14: the search for the first used slot stops through a found flag; the plain
            // 'while (entry < end && entry is free) ++entry;' is compiled with its test moved to the bottom.
            bool bFound = false;
            while (!bFound && it.pEntry < it.pEnd) {
                if (it.pEntry->pNext)
                    bFound = true;
                else
                    ++it.pEntry;
            }
        }
        return it;
    }

    // src: reasoned name (one past the last slot, or no slot when the table has no slot array)
    const_iterator end() const
    {
        EntryType* pEnd = pTable ? pTable + uiCapacity : 0;
        return const_iterator(pEnd, pEnd);
    }

    template <class F>
    void ForEachImpl(const F& aFunctor) const;

    uint32_t uiPad00;           // 00
    uint32_t uiCapacity;        // 04  number of slots
    uint32_t uiFree;            // 08  number of free slots
    uint32_t uiLastFree;        // 0c
    void* pSentinel;            // 10
    void* pAllocatorPad;        // 18
    EntryType* pTable;          // 20
};

typedef BSPointerHandle<TESObjectREFR> RefHandle;
typedef BSTScatterTableEntry<uint32_t, RefHandle, BSTScatterTableDefaultKVStorage> RefHandleEntry;
typedef BSTScatterTableBase<BSTScatterTableTraits<uint32_t, RefHandle, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<uint32_t>, BSTScatterTableHeapAllocator<RefHandleEntry>, 8> > RefHandleTable;

// src: PC_PDB_2019 0x140ed0610
// Calls the functor with the key and a copy of the handle of every used slot of the table.
template <class Traits>
template <class F>
void BSTScatterTableBase<Traits>::ForEachImpl(const F& aFunctor) const
{
    for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it) {
        RefHandle hValue = it->value;
        aFunctor(it->key, hValue);
    }
}

template void RefHandleTable::ForEachImpl<lambda_e15454ee7c98f4f52d50859e6b3f00c4>(
    const lambda_e15454ee7c98f4f52d50859e6b3f00c4& aFunctor) const;
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_e15454ee

// @f4 0x140ed0870  shared/tesforms/world/TESObjectREFR.h:1031
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_6dd04e6c {
struct Manager;
struct Inner {
    char pad_00[0x20];
};
struct BGSInventoryList {
    char pad_00[0x58];
    Inner DataA;
    BSReadWriteLock RWLock;
};
struct Pair {
    void* first;
    void* second;
};
struct TESObjectREFR {
    char pad_00[0xf8];
    BGSInventoryList* pInventoryList;
    void ForEachInventoryItem(void* value, bool skip);
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_6dd04e6c(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_1a84d0e7(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    BSReadWriteLock* lock;
    LockHold(BSReadWriteLock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR::ForEachInventoryItem(void* arFunctor, bool abSkipIfOriginalContainer) {
    BGSInventoryList* owner = pInventoryList;
    if (owner) {
        LockHold hold(&owner->RWLock);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_6dd04e6c(&owner->DataA, arFunctor);
    } else if (!abSkipIfOriginalContainer) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = arFunctor;
            TESContainer_ForEachContainerObject_lambda_1a84d0e7(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_6dd04e6c

// @f4 0x140ed0900  shared/tesforms/world/TESObjectREFR.h:1031
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_f1ce30c4 {
struct Manager;
struct Inner {
    char pad_00[0x20];
};
struct BGSInventoryList {
    char pad_00[0x58];
    Inner DataA;
    BSReadWriteLock RWLock;
};
struct Pair {
    void* first;
    void* second;
};
struct TESObjectREFR {
    char pad_00[0xf8];
    BGSInventoryList* pInventoryList;
    void ForEachInventoryItem(void* value, bool skip);
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_f1ce30c4(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_1027b657(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    BSReadWriteLock* lock;
    LockHold(BSReadWriteLock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR::ForEachInventoryItem(void* arFunctor, bool abSkipIfOriginalContainer) {
    BGSInventoryList* owner = pInventoryList;
    if (owner) {
        LockHold hold(&owner->RWLock);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_f1ce30c4(&owner->DataA, arFunctor);
    } else if (!abSkipIfOriginalContainer) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = arFunctor;
            TESContainer_ForEachContainerObject_lambda_1027b657(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_f1ce30c4

// @f4 0x140ed0990  shared/tesforms/world/TESObjectREFR.h:1004
namespace ns_TESObjectREFR_ForEachInventoryItem_StatInventoryVisitor {
struct Manager;
struct Inner {
    char pad_00[0x20];
};
struct BGSInventoryList {
    char pad_00[0x58];
    Inner DataA;
    BSReadWriteLock RWLock;
};
struct Pair {
    void* first;
    void* second;
};
struct TESObjectREFR {
    char pad_00[0xf8];
    BGSInventoryList* pInventoryList;
    void ForEachInventoryItem(void* value, bool skip);
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);
void BSTArray_ForEach_StatInventoryVisitor(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_b3337e21(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    BSReadWriteLock* lock;
    LockHold(BSReadWriteLock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR::ForEachInventoryItem(void* arFunctor, bool abSkipIfOriginalContainer) {
    BGSInventoryList* owner = pInventoryList;
    if (owner) {
        LockHold hold(&owner->RWLock);
        BSTArray_ForEach_StatInventoryVisitor(&owner->DataA, arFunctor);
    } else if (!abSkipIfOriginalContainer) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = arFunctor;
            TESContainer_ForEachContainerObject_lambda_b3337e21(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_StatInventoryVisitor

// @f4 0x140ed0c90  game/ai/combat/CombatGroup.h:596
namespace ns_CombatGroup_ForEachMemberT_lambda_620b808c {
class TESObjectCELL;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    uint32_t QHandleIndex() const { return (uint32_t)m_uiRefCount >> 11; }

    long m_uiRefCount;          // 08
};

// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members)
class TESFileArray;

// src: PC_PDB_2019 (NiPoint3)

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class BGSInventoryList;
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t pSinksA_pBuffer;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t pPendingRegistersA_pBuffer;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t pPendingUnregistersA_pBuffer;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 30-byte block: a 16-byte rotation, a 16-byte position
    // and the base object)
    TESObjectCELL* parentCell;              // b8
    NiPoint3 angle;                         // c0
    float unkcc;                            // cc
    NiPoint3 location;                      // d0
    float unkdc;                            // dc
    TESForm* pObjectReference;              // e0
    uint64_t unke8;                         // e8  the last 8 bytes of the block
    // src: PC_PDB_2019 (TESObjectREFR: the members from f0 on; the three pointers stand for LOADED_REF_DATA*,
    // BGSInventoryList* and BSTSmartPointer<ExtraDataList>)
    LOADED_REF_DATA* pLoadedData;                      // f0
    BGSInventoryList* pInventoryList;                   // f8
    ExtraDataList* spExtraList;                      // 100
    uint16_t usRefScale;                    // 108
    uint8_t eModelState;                    // 10a
    bool bPredestroyed;                     // 10b
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0, the members start at 2d0)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 (base sub-objects: MagicTarget at 110, ActorState at 128, six event sinks from 138,
    // IPostAnimationChannelUpdateFunctor at 168 and four event sources of 0x58 bytes each from 170)
    void* magicTarget;                      // 110  MagicTarget (its virtual table pointer)
    uint64_t pPostUpdateDispelList;                        // 118
    uint64_t unk120;                        // 120
    void* actorState;                       // 128  ActorState (its virtual table pointer)
    uint64_t unk130;                        // 130
    void* movementDataChangedEventSink;     // 138  BSTEventSink<BSMovementDataChangedEvent>
    void* transformDeltaEventSink;          // 140  BSTEventSink<BSTransformDeltaEvent>
    void* subGraphActivationUpdateSink;     // 148  BSTEventSink<BSSubGraphActivationUpdate>
    void* characterMoveFinishEventSink;     // 150  BSTEventSink<bhkCharacterMoveFinishEvent>
    void* nonSupportContactEventSink;       // 158  BSTEventSink<bhkNonSupportContactEvent>
    void* characterStateChangeEventSink;    // 160  BSTEventSink<bhkCharacterStateChangeEvent>
    void* postAnimationChannelUpdateFunctor;   // 168  IPostAnimationChannelUpdateFunctor
    // BSTEventSource<MovementMessageUpdateRequestImmediate>, 170 to 1c8
    uint64_t unk170;                        // 170
    uint64_t unk178;                        // 178
    uint64_t unk180;                        // 180
    uint64_t unk188;                        // 188
    uint64_t unk190;                        // 190
    uint64_t unk198;                        // 198
    uint64_t unk1a0;                        // 1a0
    uint64_t pPendingUnregistersA_pBuffer;                        // 1a8
    uint64_t unk1b0;                        // 1b0
    uint64_t unk1b8;                        // 1b8
    uint64_t unk1c0;                        // 1c0
    // BSTEventSource<PerkValueEvents::PerkValueChangedEvent>, 1c8 to 220
    uint64_t unk1c8;                        // 1c8
    uint64_t unk1d0;                        // 1d0
    uint64_t unk1d8;                        // 1d8
    uint64_t unk1e0;                        // 1e0
    uint64_t unk1e8;                        // 1e8
    uint64_t unk1f0;                        // 1f0
    uint64_t unk1f8;                        // 1f8
    uint64_t unk200;                        // 200
    uint64_t unk208;                        // 208
    uint64_t unk210;                        // 210
    uint64_t unk218;                        // 218
    // BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>, 220 to 278
    uint64_t unk220;                        // 220
    uint64_t unk228;                        // 228
    uint64_t unk230;                        // 230
    uint64_t unk238;                        // 238
    uint64_t unk240;                        // 240
    uint64_t unk248;                        // 248
    uint64_t unk250;                        // 250
    uint64_t unk258;                        // 258
    uint64_t unk260;                        // 260
    uint64_t unk268;                        // 268
    uint64_t unk270;                        // 270
    // BSTEventSource<ActorCPMEvent>, 278 to 2d0
    uint64_t unk278;                        // 278
    uint64_t pSinksA_pBuffer;                        // 280
    uint64_t unk288;                        // 288
    uint64_t unk290;                        // 290
    uint64_t pPendingRegistersA_pBuffer;                        // 298
    uint64_t unk2a0;                        // 2a0
    uint64_t unk2a8;                        // 2a8
    uint64_t unk2b0;                        // 2b0
    uint64_t unk2b8;                        // 2b8
    uint64_t unk2c0;                        // 2c0
    uint64_t unk2c8;                        // 2c8
    // src: PC_PDB_2019 (the members)
    uint32_t m_uFlags;                      // 2d0  NiTFlags<unsigned int,Actor>

};

// src: PC_PDB_2019 (NiPointer<Actor>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class BSPointerHandleManagerEntry
{
public:
    uint32_t m_handle;
    BSHandleRefObject* m_pObject;
};

extern BSPointerHandleManagerEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023740
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
    {
        uint32_t uiHandle = arHandle.m_handle.m_handle;
        if (uiHandle) {
            uint32_t uiIndex = uiHandle & 0x1fffff;
            uint32_t uiAge = uiHandle & 0x3e00000;
            BSPointerHandleManagerEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arSmartPointer = static_cast<T*>(entry.m_pObject);
            if (!(entry.m_handle & 0x4000000) || (entry.m_handle & 0x3e00000) != uiAge ||
                arSmartPointer->QHandleIndex() != uiIndex) {
                arHandle.m_handle.m_handle = 0;
                arSmartPointer = 0;
            }
        } else {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }
};

// src: PC_PDB_2019 (BSContainer::ForEachResult, the answer of a for-each callback)
// src: modding-community layout (the two values)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (CombatMember, the element of CombatGroup::MemberArray)
// src: reasoned layout (0x18 bytes by the stride of the array, the member's actor handle first)
class CombatMember
{
public:
    BSPointerHandle<Actor> hMember;         // 00
    uint32_t fWeightedDPS;                         // 04
    uint64_t unk08;                         // 08
    uint64_t spCluster_m_pObject;                         // 10
};

// src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator>: the heap block at 00, then the count at 10)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t auiIndex) const { return static_cast<T*>(data)[auiIndex]; }
};

// src: PC_PDB_2019 (CombatGroup; the members after MemberArray are not used here)
class CombatGroup
{
public:
    template <class F>
    BSContainer::ForEachResult ForEachMemberT(const F& arFunctor, Actor* apIgnoreMember) const;

    uint32_t uiGroupID;                     // 00
    uint32_t uiGroupNum;                    // 04
    BSTArray<CombatTarget> TargetArray;     // 08
    BSTArray<CombatMember> MemberArray;     // 20
};

// src: PC_PDB_2019 0x1403f4d70 (TESObjectREFR::IsCellAttached)
bool TESObjectREFR_IsCellAttached(const TESObjectREFR* apRef);

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: the looked-up object at 00, a plain pointer to it at 08)
template <class T>
class CombatHandlePtrProxy
{
public:
    // src: reasoned name (looks the object up by a copy of its handle and keeps a plain pointer to it)
    explicit CombatHandlePtrProxy(BSPointerHandle<T> ahHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spObject);
        pObject = spObject.m_pObject;
    }

    NiPointer<T> spObject;              // 00
    T* pObject;                         // 08
};

// src: PC_PDB_2019 (the closure of a lambda in Game/AI/PlayerCharacter.cpp: nothing captured)
struct lambda_620b808ca8d3c5cc09086ec6c3d8b724
{
    // Stop at the first member whose cell is attached.
    BSContainer::ForEachResult operator()(Actor* apMember) const
    {
        return TESObjectREFR_IsCellAttached(apMember) ? BSContainer::kStop : BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x140ed0c90
template <>
BSContainer::ForEachResult CombatGroup::ForEachMemberT<const lambda_620b808ca8d3c5cc09086ec6c3d8b724>(
    const lambda_620b808ca8d3c5cc09086ec6c3d8b724& arFunctor, Actor* apIgnoreMember) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (uint32_t i = 0; i < MemberArray.GetSize() && eResult == BSContainer::kContinue; ++i) {
        CombatHandlePtrProxy<Actor> member(MemberArray[i].hMember);
        BSScopedHandleRef<Actor> spmember(member.spObject);
        if (spmember && spmember != apIgnoreMember)
            eResult = arFunctor(spmember);
    }
    return eResult;
}
}   // namespace ns_CombatGroup_ForEachMemberT_lambda_620b808c

// @f4 0x140ed0dd0  game/ai/AIProcess.h:1458
namespace ns_AIProcess_ForEachMuzzleFlash_lambda_e76a39da {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

inline void UnlockSpinLock(BSSpinLock* lock) {
    uint32_t count = lock->lockCount;
    uint32_t newCount = count - 1;
    if (newCount == 0) {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, newCount, count);
    } else {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}

// Holds a spin lock for a scope.  src: modding community (BSAutoLock)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock* lock) : lock(lock) {
        if (lock) {
            BSSpinLock_Lock(lock, 0);
        }
    }
    ~BSAutoLock() {
        if (lock) {
            UnlockSpinLock(lock);
        }
    }

    BSSpinLock* lock;
};

struct EntryList;
struct EntryMatch {
    uint8_t* type;
    void*** key;
};

struct EntryOwner;
BSSpinLock* AIProcess_GetEquippedItemArrayLock(EntryOwner* owner);
EntryList* AIProcess_GetEquippedItemArray(EntryOwner* owner);
uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_ffecb75a(EntryList* list, EntryMatch* match);

// Visits the owner's entries of type 0x2b for the key, under the owner's lock.
uint32_t AIProcess_ForEachMuzzleFlash_lambda_e76a39da(EntryOwner* owner, void* key) {
    void* keyCopy = key;
    void** keyRef = &keyCopy;
    uint8_t type = 0x2b;
    BSAutoLock guard(AIProcess_GetEquippedItemArrayLock(owner));
    uint32_t result;
    EntryList* list = AIProcess_GetEquippedItemArray(owner);
    if (list) {
        EntryMatch match = { &type, &keyRef };
        result = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_ffecb75a(list, &match);
    } else {
        result = 1;
    }
    return result;
}
}   // namespace ns_AIProcess_ForEachMuzzleFlash_lambda_e76a39da

// @f4 0x140ed1310  shared/animation/animationsystemmanagerutils.h:81
namespace ns_AnimationSystemUtils_GetEventSourcePointerFromGraph_BSAnimationGraphEvent_TESObjectREFR {

class IndexedObject : public RefObject
{
public:
    uint64_t unk10;     // 10
    uint64_t unk18;     // 18
    uint64_t unk20;     // 20
    uint64_t unk28;     // 28
    uint64_t unk30;     // 30
    uint64_t unk38;     // 38
    uint64_t unk40;     // 40
    uint64_t unk48;     // 48
    uint64_t unk50;     // 50
    uint64_t unk58;     // 58
    uint64_t unk60;     // 60
    uint64_t unk68;     // 68
    uint64_t unk70;     // 70
    uint64_t unk78;     // 78
    uint64_t unk80;     // 80
    uint64_t unk88;     // 88
    uint64_t unk90;     // 90
    uint64_t unk98;     // 98
    uint64_t unkA0;     // A0
    uint64_t unkA8;     // A8
    uint64_t unkB0;     // B0
    uint64_t unkB8;     // B8
    uint64_t unkC0;     // C0
    uint64_t unkC8;     // C8
    uint64_t unkD0;     // D0
    uint32_t index;     // D8
};

class IndexedHandle
{
public:
    IndexedHandle() : ptr(nullptr) {}
    ~IndexedHandle()
    {
        RefObject* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }

    IndexedObject* ptr;
};

class IAnimationGraphManagerHolder
{
public:
    virtual void Unk00();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual void Lookup(IndexedHandle& out);
};

class TESObjectREFR
{
public:
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    IAnimationGraphManagerHolder source;   // 48
};

bool AnimationSystemUtils_GetEventSourcePointerFromGraph_BSAnimationGraphEvent_BSTSmartPointer(IndexedHandle* handle, uint32_t index, void* arg);

inline uint32_t GetIndex(const IndexedHandle& handle)
{
    uint32_t id = 0;
    if (handle.ptr)
        id = handle.ptr->index;
    return id;
}

bool AnimationSystemUtils_GetEventSourcePointerFromGraph_BSAnimationGraphEvent_TESObjectREFR(TESObjectREFR* owner, void* arpEventSource, uint32_t auiGraph)
{
    IndexedHandle handle;
    owner->source.Lookup(handle);
    return AnimationSystemUtils_GetEventSourcePointerFromGraph_BSAnimationGraphEvent_BSTSmartPointer(&handle, auiGraph != 0xFFFFFFFF ? auiGraph : GetIndex(handle), arpEventSource);
}
}   // namespace ns_AnimationSystemUtils_GetEventSourcePointerFromGraph_BSAnimationGraphEvent_TESObjectREFR

// @f4 0x140ed1480  shared/animation/animationsystemmanagerutils.h:81
namespace ns_AnimationSystemUtils_GetEventSourcePointerFromGraph_BSMovementDataChangedEvent_TESObjectREFR {


class IndexedObject : public RefObject
{
public:
    uint64_t unk10;     // 10
    uint64_t unk18;     // 18
    uint64_t unk20;     // 20
    uint64_t unk28;     // 28
    uint64_t unk30;     // 30
    uint64_t unk38;     // 38
    uint64_t unk40;     // 40
    uint64_t unk48;     // 48
    uint64_t unk50;     // 50
    uint64_t unk58;     // 58
    uint64_t unk60;     // 60
    uint64_t unk68;     // 68
    uint64_t unk70;     // 70
    uint64_t unk78;     // 78
    uint64_t unk80;     // 80
    uint64_t unk88;     // 88
    uint64_t unk90;     // 90
    uint64_t unk98;     // 98
    uint64_t unkA0;     // A0
    uint64_t unkA8;     // A8
    uint64_t unkB0;     // B0
    uint64_t unkB8;     // B8
    uint64_t unkC0;     // C0
    uint64_t unkC8;     // C8
    uint64_t unkD0;     // D0
    uint32_t index;     // D8
};

class IndexedHandle
{
public:
    IndexedHandle() : ptr(nullptr) {}
    ~IndexedHandle()
    {
        RefObject* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }

    IndexedObject* ptr;
};

class IAnimationGraphManagerHolder
{
public:
    virtual void Unk00();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual void Lookup(IndexedHandle& out);
};

class TESObjectREFR
{
public:
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    IAnimationGraphManagerHolder source;   // 48
};

bool AnimationSystemUtils_GetEventSourcePointerFromGraph_BSMovementDataChangedEvent_BSTSmartPointer(IndexedHandle* handle, uint32_t index, void* arg);

inline uint32_t GetIndex(const IndexedHandle& handle)
{
    uint32_t id = 0;
    if (handle.ptr)
        id = handle.ptr->index;
    return id;
}

bool AnimationSystemUtils_GetEventSourcePointerFromGraph_BSMovementDataChangedEvent_TESObjectREFR(TESObjectREFR* owner, void* arpEventSource, uint32_t auiGraph)
{
    IndexedHandle handle;
    owner->source.Lookup(handle);
    return AnimationSystemUtils_GetEventSourcePointerFromGraph_BSMovementDataChangedEvent_BSTSmartPointer(&handle, auiGraph != 0xFFFFFFFF ? auiGraph : GetIndex(handle), arpEventSource);
}
}   // namespace ns_AnimationSystemUtils_GetEventSourcePointerFromGraph_BSMovementDataChangedEvent_TESObjectREFR

// @f4 0x140ed42a0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_TESFaction_CrimeGoldStruct_NoOpPreviousValueFunctor {
struct CrimeGoldStruct { uint32_t a, b, c, d; CrimeGoldStruct(const CrimeGoldStruct& o) : a(o.a), b(o.b), c(o.c), d(o.d) {} CrimeGoldStruct& operator=(const CrimeGoldStruct& o) { a=o.a; b=o.b; c=o.c; d=o.d; return *this; } };

struct ScatterEntry {
    uint64_t key;
    CrimeGoldStruct value;
    ScatterEntry* next;
    ScatterEntry(const uint64_t& newKey, const CrimeGoldStruct& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_CrimeGoldStruct(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint64_t* key, const CrimeGoldStruct* value);
};

// src: PC_PDB_2019 0x140ed42a0
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const uint64_t* aKey, const CrimeGoldStruct* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_CrimeGoldStruct(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESFaction_CrimeGoldStruct_NoOpPreviousValueFunctor

// @f4 0x140ed4470  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_TESFaction_FriendshipFactionsStruct_NoOpPreviousValueFunctor {
struct FriendshipFactionsStruct
{
    uint16_t first;
    uint16_t second;
    uint16_t third;
    uint16_t fourth;

    FriendshipFactionsStruct(const FriendshipFactionsStruct& other)
        : first(other.first), second(other.second), third(other.third), fourth(other.fourth)
    {
    }
};

struct ScatterEntry
{
    uint64_t key;
    FriendshipFactionsStruct value;
    ScatterEntry* next;

    ScatterEntry(uint64_t entryKey, const FriendshipFactionsStruct& entryValue, ScatterEntry* entryNext)
        : key(entryKey), value(entryValue), next(entryNext)
    {
    }
};

struct ScatterTable
{
    uint32_t field_0;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* sentinel;
};

ScatterEntry* BSTScatterTableKernel_GetNewEntry_FriendshipFactionsStruct(ScatterTable* table, ScatterEntry* entries);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_TESFaction_FriendshipFactionsStruct_NoOpPreviousValueFunctor(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const uint64_t* aKey,
                   const FriendshipFactionsStruct* aValue)
{
    bool inserted = false;
    if (entries)
    {
        ScatterEntry* bucket = &entries[auiHashValue & (table->capacity - 1)];
        if (!bucket->next)
        {
            new (bucket) ScatterEntry(*aKey, *aValue, table->sentinel);
            --table->freeCount;
            inserted = true;
        }
        else
        {
            ScatterEntry* entry = bucket;
            do
            {
                if (entry->key == *aKey)
                {
                    entry->value = *aValue;
                    inserted = true;
                    break;
                }
                entry = entry->next;
            } while (entry != table->sentinel);

            if (!inserted)
            {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_FriendshipFactionsStruct(table, entries);
                if (freeEntry)
                {
                    uint32_t occupantHash;
                    BSCRC32_GenerateCRC_uint64(&occupantHash, bucket->key, 0);
                    ScatterEntry* home = &entries[occupantHash & (table->capacity - 1)];
                    if (bucket == home)
                    {
                        new (freeEntry) ScatterEntry(*aKey, *aValue, bucket->next);
                        bucket->next = freeEntry;
                    }
                    else
                    {
                        while (home->next != bucket)
                            home = home->next;
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        new (bucket) ScatterEntry(*aKey, *aValue, table->sentinel);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESFaction_FriendshipFactionsStruct_NoOpPreviousValueFunctor

// @f4 0x140ed4630  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_TESFaction_StolenItemValueStruct_NoOpPreviousValueFunctor {
struct StolenItemValueStruct { uint32_t a; uint32_t b; StolenItemValueStruct(const StolenItemValueStruct& o) : a(o.a), b(o.b) {} };

struct ScatterEntry {
    uint64_t key;
    StolenItemValueStruct value;
    ScatterEntry* next;
    ScatterEntry(const uint64_t& newKey, const StolenItemValueStruct& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_StolenItemValueStruct(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint64_t* key, const StolenItemValueStruct* value);
};

// src: PC_PDB_2019 0x140ed4630
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const uint64_t* aKey, const StolenItemValueStruct* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_StolenItemValueStruct(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESFaction_StolenItemValueStruct_NoOpPreviousValueFunctor

// @f4 0x140ed5240  bsanimation/BSAnimationGraphManager.h:183
namespace ns_BSAnimationGraphManager_VisitActiveGraph_ResetGraphJigglerModifiersFunctor {
extern __declspec(thread) uint32_t etMemContextS;

struct MemTagGuard {
    uint32_t oldTag;
    explicit MemTagGuard(uint32_t tag) : oldTag(etMemContextS) { etMemContextS = tag; }
    ~MemTagGuard() { etMemContextS = oldTag; }
};

struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct SmallArr_ed5240 {
    uint32_t capacity;
    uint32_t unk04;
    union {
        uint8_t** ptr;
        uint8_t* inlineBuf[1];
    };
    uint32_t size;

    uint8_t** Data() { return (capacity & 0x80000000) ? inlineBuf : ptr; }
};

struct Obj {
    uint8_t unk00[0x40];
    SmallArr_ed5240 arr40;
    uint8_t unk54[0x70];
    BSSpinLock lock_c8;
    uint8_t unk_d0[8];
    uint32_t activeIdx;

    void TargetFunc(void** cfgPtr);
};

extern "C" void* BShkbAnimationGraph_GraphTypeName;
extern "C" void* ResetJigglerWSModifiersFunctor_vftable;
extern "C" void** BShkbAnimationGraph_GetGraphTypeImpl(uint8_t* graph);
extern "C" bool BShkbUtils_GraphInspection(void* cfg, void* hkbChar, void** functor);

void Obj::TargetFunc(void** arFunctorC) {
    MemTagGuard tag(0x73);
    LockGuard guard(&lock_c8);
    if (activeIdx < arr40.size) {
        uint8_t** slot = &arr40.Data()[activeIdx];
        if (*slot && *BShkbAnimationGraph_GetGraphTypeImpl(*slot) == BShkbAnimationGraph_GraphTypeName) {
            void* functor = &ResetJigglerWSModifiersFunctor_vftable;
            BShkbUtils_GraphInspection(*arFunctorC, *slot + 0x1c8, &functor);
        }
    }
}
}   // namespace ns_BSAnimationGraphManager_VisitActiveGraph_ResetGraphJigglerModifiersFunctor

// @f4 0x140ed5610  bsanimation/BSAnimationGraphChannel.h:109
namespace ns_BSTAnimationGraphDataChannel_ctor_PlayerControllerXSumChannel {
// BSFixedString: one pooled string pointer.  src: symbol map (copy constructor name)
class BSFixedString {
public:
    // members
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    const char* data;
};

class Actor;
class PlayerControllerXSumChannel;
void PlayerControllerXSumChannel_Actor_float_ctor(void* p);
// Extra member of this channel (constructed out of line).  src: reasoned
struct ChannelExtra { ChannelExtra() { PlayerControllerXSumChannel_Actor_float_ctor(this); } void* p; };

// Intrusive reference count base.  src: reasoned (zeroed before the vtable store, i.e. by a base constructor)
struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}
    uint32_t refCount;
};

// src: RTTI (BSAnimationGraphChannel): a named, reference-counted channel feeding a value into an animation graph
class BSAnimationGraphChannel : public BSIntrusiveRefCounted {
public:
    // members
    BSAnimationGraphChannel(const BSFixedString& name) : name(name) {}
    virtual ~BSAnimationGraphChannel();

    BSFixedString name;
};

// src: RTTI (BSTAnimationGraphDataChannel<Ref, T, Channel>): the channel's value and the object it reads it from
// The channel value and its extra member: constructed before the derived vtable store, i.e. a base.  src: reasoned
template <class T>
struct ChannelValue {
    ChannelValue() : value(0) {}
    T value;
    ChannelExtra extra;
};

template <class Ref, class T, class Channel>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel, public ChannelValue<T> {
public:
    // members
    BSTAnimationGraphDataChannel(const BSFixedString& name, Ref* ref, const T& initial)
        : BSAnimationGraphChannel(name), ref(ref)
    {
        this->value = initial;
    }
    virtual ~BSTAnimationGraphDataChannel();

    Ref* ref;
};

// src: RTTI (constructor of the BSTAnimationGraphDataChannel whose vtable it stores)
template BSTAnimationGraphDataChannel<Actor, float, PlayerControllerXSumChannel>::BSTAnimationGraphDataChannel(
    const BSFixedString& name, Actor* ref, const float& initial);
}   // namespace ns_BSTAnimationGraphDataChannel_ctor_PlayerControllerXSumChannel

// @f4 0x140ed5760  bsanimation/BSAnimationGraphChannel.h:109
namespace ns_BSTAnimationGraphDataChannel_ctor_PlayerControllerYSumChannel {
// BSFixedString: one pooled string pointer.  src: symbol map (copy constructor name)
class BSFixedString {
public:
    // members
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    const char* data;
};

class Actor;
class PlayerControllerYSumChannel;
void PlayerControllerYSumChannel_Actor_float_ctor(void* p);
// Extra member of this channel (constructed out of line).  src: reasoned
struct ChannelExtra { ChannelExtra() { PlayerControllerYSumChannel_Actor_float_ctor(this); } void* p; };

// Intrusive reference count base.  src: reasoned (zeroed before the vtable store, i.e. by a base constructor)
struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}
    uint32_t refCount;
};

// src: RTTI (BSAnimationGraphChannel): a named, reference-counted channel feeding a value into an animation graph
class BSAnimationGraphChannel : public BSIntrusiveRefCounted {
public:
    // members
    BSAnimationGraphChannel(const BSFixedString& name) : name(name) {}
    virtual ~BSAnimationGraphChannel();

    BSFixedString name;
};

// src: RTTI (BSTAnimationGraphDataChannel<Ref, T, Channel>): the channel's value and the object it reads it from
// The channel value and its extra member: constructed before the derived vtable store, i.e. a base.  src: reasoned
template <class T>
struct ChannelValue {
    ChannelValue() : value(0) {}
    T value;
    ChannelExtra extra;
};

template <class Ref, class T, class Channel>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel, public ChannelValue<T> {
public:
    // members
    BSTAnimationGraphDataChannel(const BSFixedString& name, Ref* ref, const T& initial)
        : BSAnimationGraphChannel(name), ref(ref)
    {
        this->value = initial;
    }
    virtual ~BSTAnimationGraphDataChannel();

    Ref* ref;
};

// src: RTTI (constructor of the BSTAnimationGraphDataChannel whose vtable it stores)
template BSTAnimationGraphDataChannel<Actor, float, PlayerControllerYSumChannel>::BSTAnimationGraphDataChannel(
    const BSFixedString& name, Actor* ref, const float& initial);
}   // namespace ns_BSTAnimationGraphDataChannel_ctor_PlayerControllerYSumChannel

// @f4 0x140ed57d0  bsanimation/BSAnimationGraphChannel.h:109
namespace ns_BSTAnimationGraphDataChannel_ctor_PlayerDirectionSmoothedChannel {
// BSFixedString: one pooled string pointer.  src: symbol map (copy constructor name)
class BSFixedString {
public:
    // members
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    const char* data;
};

class Actor;
class PlayerDirectionSmoothedChannel;
void PlayerDirectionSmoothedChannel_Actor_float_ctor(void* p);
// Extra member of this channel (constructed out of line).  src: reasoned
struct ChannelExtra { ChannelExtra() { PlayerDirectionSmoothedChannel_Actor_float_ctor(this); } void* p; };

// Intrusive reference count base.  src: reasoned (zeroed before the vtable store, i.e. by a base constructor)
struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}
    uint32_t refCount;
};

// src: RTTI (BSAnimationGraphChannel): a named, reference-counted channel feeding a value into an animation graph
class BSAnimationGraphChannel : public BSIntrusiveRefCounted {
public:
    // members
    BSAnimationGraphChannel(const BSFixedString& name) : name(name) {}
    virtual ~BSAnimationGraphChannel();

    BSFixedString name;
};

// src: RTTI (BSTAnimationGraphDataChannel<Ref, T, Channel>): the channel's value and the object it reads it from
// The channel value and its extra member: constructed before the derived vtable store, i.e. a base.  src: reasoned
template <class T>
struct ChannelValue {
    ChannelValue() : value(0) {}
    T value;
    ChannelExtra extra;
};

template <class Ref, class T, class Channel>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel, public ChannelValue<T> {
public:
    // members
    BSTAnimationGraphDataChannel(const BSFixedString& name, Ref* ref, const T& initial)
        : BSAnimationGraphChannel(name), ref(ref)
    {
        this->value = initial;
    }
    virtual ~BSTAnimationGraphDataChannel();

    Ref* ref;
};

// src: RTTI (constructor of the BSTAnimationGraphDataChannel whose vtable it stores)
template BSTAnimationGraphDataChannel<Actor, float, PlayerDirectionSmoothedChannel>::BSTAnimationGraphDataChannel(
    const BSFixedString& name, Actor* ref, const float& initial);
}   // namespace ns_BSTAnimationGraphDataChannel_ctor_PlayerDirectionSmoothedChannel

// @f4 0x140ede140  game/ai/PlayerCharacter.cpp:14307
namespace ns_FindReplacementSlotFunctor_operator_call {
namespace BSContainer
{
    enum ForEachResult
    {
        FOR_EACH_RESULT_STOP = 0,
        FOR_EACH_RESULT_CONTINUE = 1
    };
}

inline long AtomicDecrement(volatile long* v)
{
    long count = _InterlockedDecrement(v);
    return count;
}




template <int A, int B> class BSUntypedPointerHandle
{
public:
    unsigned int iBits;
};



template <class T, class M> class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer);
};

class FindReplacementSlotFunctor
{
public:
    BSContainer::ForEachResult operator()(const BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5> >& arhRune, unsigned int auiArrayIndex);

    unsigned int uiReplacementIndex;    // 0
    float fMaxAge;                      // 4
};

// src: PC_PDB_2019 0x140ede140
BSContainer::ForEachResult FindReplacementSlotFunctor::operator()(const BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5> >& arhRune, unsigned int auiArrayIndex)
{
    BSContainer::ForEachResult eResult = BSContainer::FOR_EACH_RESULT_CONTINUE;
    NiPointer<Projectile> sprune;
    BSPointerHandleManagerInterface<Projectile, HandleManager>::GetSmartPointer(arhRune, sprune);
    if (!sprune)
    {
        uiReplacementIndex = auiArrayIndex;
        eResult = BSContainer::FOR_EACH_RESULT_STOP;
    }
    else if (!(fMaxAge >= sprune->fAge))
    {
        uiReplacementIndex = auiArrayIndex;
        fMaxAge = sprune->fAge;
    }
    return eResult;
}
}   // namespace ns_FindReplacementSlotFunctor_operator_call

// @f4 0x140ee1170  bscore/BSTValueEvent.h:412
namespace ns_BSTValueEventSource_PlayerAutoAimActorEvent_BroadcastEvent {
// BSTValueEventSource_PlayerAutoAimActorEvent_BroadcastEvent: under the object's spin lock, sends an event to the event source (created on first use): the value
// and true when the object's flag is set, otherwise just false. The object, the event and the event source are
// private stand-ins in own words; the lock is the shared BSSpinLock (unlock after CommonLibF4).

void BSSpinLock_Lock(BSSpinLock* lock, const char* id);   // BSSpinLock::Lock

class AutoLock
{
public:
    AutoLock(BSSpinLock& lock) : lock(&lock) { BSSpinLock_Lock(this->lock, 0); }

    ~AutoLock()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

private:
    BSSpinLock* lock;
};

struct Event
{
    Event() : active(false) {}
    Event(uint32_t value, bool active) : value(value), active(active) {}

    uint32_t value;
    bool active;
};

struct EventDispatcher
{
    void BSTEventSource_PlayerAutoAimActorEvent_Notify(const Event* event);   // sends the event
};

struct EventSource
{
    uint8_t unknown000[0x10];
    EventDispatcher dispatcher;
};

struct Owner;

struct OwnerHolder
{
    uint8_t unknown000[0x10];
    Owner* owner;
};

extern OwnerHolder* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerAutoAimActorEvent[];          // the event source's storage
extern EventSource* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerAutoAimActorEvent;       // the event source, once created
EventSource* BSTGlobalEvent_EventSource_PlayerAutoAimActorEvent_ctor(void* storage, Owner** owner);

static inline EventSource* GetEventSource()
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_PlayerAutoAimActorEvent)
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerAutoAimActorEvent = BSTGlobalEvent_EventSource_PlayerAutoAimActorEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerAutoAimActorEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->owner);
    return BSTSingletonSDMBase_pinstanceS_EventSource_PlayerAutoAimActorEvent;
}

struct Notifier
{
    void BSTValueEventSource_PlayerAutoAimActorEvent_BroadcastEvent();

    uint8_t unknown000[0x8];
    uint32_t value;
    bool enabled;
    BSSpinLock lock;
};

void Notifier::BSTValueEventSource_PlayerAutoAimActorEvent_BroadcastEvent()
{
    AutoLock guard(lock);
    if (enabled)
    {
        Event event(value, true);
        GetEventSource()->dispatcher.BSTEventSource_PlayerAutoAimActorEvent_Notify(&event);
    }
    else
    {
        Event event;
        GetEventSource()->dispatcher.BSTEventSource_PlayerAutoAimActorEvent_Notify(&event);
    }
}
}   // namespace ns_BSTValueEventSource_PlayerAutoAimActorEvent_BroadcastEvent

// @f4 0x140eed3d0  bscore/BSTValueEvent.h:437
namespace ns_BSTValueEventSource_PlayerAutoAimActorEvent_ProcessEvent {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// Holds a spin lock for its lifetime.  src: modding community (CommonLibF4)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock& spinLock) : lock(&spinLock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

// A value that may be absent.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTOptional {
    bool operator==(const T& other) const { return HasValue() && value == other; }
    bool HasValue() const { return hasValue; }

    BSTOptional& operator=(const T& other)
    {
        if (HasValue()) {
            value = other;
        } else {
            new (&value) T(other);
            hasValue = true;
        }
        return *this;
    }

    T value;
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)
class PlayerAutoAimActorEvent;
template <class Event>
struct BSTValueRequestEvent;

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
template <>
struct BSTValueEventValue<PlayerAutoAimActorEvent> {
    typedef uint32_t Type;  // BSPointerHandle<Actor>: its 32-bit handle value  // src: reasoned
};

// The event a value source sends: the value, or none.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEvent {
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSTValueEvent() { optionalValue.hasValue = false; }
    explicit BSTValueEvent(const ValueType& value)
    {
        optionalValue.value = value;
        optionalValue.hasValue = true;
    }

    BSTOptional<ValueType> optionalValue;
};

// What a sink tells the source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    kContinue = 0,
    kStop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// Asks a value source for its value: the sink to send it to.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueRequestEvent {
    BSTEventSink<BSTValueEvent<Event> >* requester;
};

// Keeps the latest value of an event and sends it to whoever asks.  src: RTTI
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> > {
public:
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSEventNotifyControl ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event> >* source);

    BSTOptional<ValueType> optionalValue;
    BSSpinLock dataLock;
};

// Sends the held value (or none) to the sink that asked.  src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTValueEventSource<PlayerAutoAimActorEvent>::ProcessEvent(const BSTValueRequestEvent<PlayerAutoAimActorEvent>& arEvent, BSTEventSource<BSTValueRequestEvent<PlayerAutoAimActorEvent> >* source)
{
    BSAutoLock locker(dataLock);
    BSTEventSink<BSTValueEvent<PlayerAutoAimActorEvent> >* requester = arEvent.requester;
    if (optionalValue.HasValue()) {
        requester->ProcessEvent(BSTValueEvent<PlayerAutoAimActorEvent>(optionalValue.value), 0);
    } else {
        requester->ProcessEvent(BSTValueEvent<PlayerAutoAimActorEvent>(), 0);
    }
    return kContinue;
}
}   // namespace ns_BSTValueEventSource_PlayerAutoAimActorEvent_ProcessEvent

// @f4 0x140eed470  bscore/BSTValueEvent.h:437
namespace ns_BSTValueEventSource_PlayerCommandTypeEvent_ProcessEvent {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// Holds a spin lock for its lifetime.  src: modding community (CommonLibF4)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock& spinLock) : lock(&spinLock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

// A value that may be absent.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTOptional {
    bool operator==(const T& other) const { return HasValue() && value == other; }
    bool HasValue() const { return hasValue; }

    BSTOptional& operator=(const T& other)
    {
        if (HasValue()) {
            value = other;
        } else {
            new (&value) T(other);
            hasValue = true;
        }
        return *this;
    }

    T value;
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)
class PlayerCommandTypeEvent;
// src: modding community (Buffout 4 PDB)
enum COMMAND_TYPE {
};
template <class Event>
struct BSTValueRequestEvent;

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
template <>
struct BSTValueEventValue<PlayerCommandTypeEvent> {
    typedef COMMAND_TYPE Type;
};

// The event a value source sends: the value, or none.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEvent {
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSTValueEvent() { optionalValue.hasValue = false; }
    explicit BSTValueEvent(const ValueType& value)
    {
        optionalValue.value = value;
        optionalValue.hasValue = true;
    }

    BSTOptional<ValueType> optionalValue;
};

// What a sink tells the source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    kContinue = 0,
    kStop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// Asks a value source for its value: the sink to send it to.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueRequestEvent {
    BSTEventSink<BSTValueEvent<Event> >* requester;
};

// Keeps the latest value of an event and sends it to whoever asks.  src: RTTI
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> > {
public:
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSEventNotifyControl ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event> >* source);

    BSTOptional<ValueType> optionalValue;
    BSSpinLock dataLock;
};

// Sends the held value (or none) to the sink that asked.  src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTValueEventSource<PlayerCommandTypeEvent>::ProcessEvent(const BSTValueRequestEvent<PlayerCommandTypeEvent>& arEvent, BSTEventSource<BSTValueRequestEvent<PlayerCommandTypeEvent> >* source)
{
    BSAutoLock locker(dataLock);
    BSTEventSink<BSTValueEvent<PlayerCommandTypeEvent> >* requester = arEvent.requester;
    if (optionalValue.HasValue()) {
        requester->ProcessEvent(BSTValueEvent<PlayerCommandTypeEvent>(optionalValue.value), 0);
    } else {
        requester->ProcessEvent(BSTValueEvent<PlayerCommandTypeEvent>(), 0);
    }
    return kContinue;
}
}   // namespace ns_BSTValueEventSource_PlayerCommandTypeEvent_ProcessEvent

// @f4 0x140ef5ba0  bscore/BSTValueEvent.h:353
namespace ns_BSTValueEventSource_PlayerAutoAimActorEvent_SetValueIfDifferent {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// Holds a spin lock for its lifetime.  src: modding community (CommonLibF4)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock& spinLock) : lock(&spinLock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

// A value that may be absent.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTOptional {
    bool operator==(const T& other) const { return HasValue() && value == other; }
    bool HasValue() const { return hasValue; }

    BSTOptional& operator=(const T& other)
    {
        if (HasValue()) {
            value = other;
        } else {
            new (&value) T(other);
            hasValue = true;
        }
        return *this;
    }

    T value;
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)
class PlayerAutoAimActorEvent;

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
template <>
struct BSTValueEventValue<PlayerAutoAimActorEvent> {
    typedef uint32_t Type;  // BSPointerHandle<Actor>: its 32-bit handle value  // src: reasoned
};


// Keeps the latest value of an event and sends it to whoever asks.  src: RTTI
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> > {
public:
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    bool SetValueIfDifferent(const ValueType& value);
    // BSTValueEventSource<PlayerAutoAimActorEvent>::BroadcastEvent  // src: modding community (Buffout 4 PDB)
    void BroadcastEvent();

    BSTOptional<ValueType> optionalValue;
    BSSpinLock dataLock;
};

// Stores the value and sends it when it differs from the one held; true when it did.  src: modding community (Buffout 4 PDB)
template <>
bool BSTValueEventSource<PlayerAutoAimActorEvent>::SetValueIfDifferent(const ValueType& arValue)
{
    BSAutoLock locker(dataLock);
    bool changed = !(optionalValue == arValue);
    if (changed) {
        optionalValue = arValue;
        BroadcastEvent();
    }
    return changed;
}
}   // namespace ns_BSTValueEventSource_PlayerAutoAimActorEvent_SetValueIfDifferent

// @f4 0x142aa9e20  game/ai/PlayerCharacter.cpp:381
namespace ns_init_bAllowFlyMountedLiveFastTravel {
// src: PC_PDB_2019 0x142aa9e20: bAllowFlyMountedLiveFastTravel. One definition, two functions: its dynamic initializer 0x142aa9e20 and its atexit
// destructor 0x142be03c0.
SettingT<INISettingCollection> bAllowFlyMountedLiveFastTravel("bAllowFlyMountedLiveFastTravel:GamePlay", true);
}   // namespace ns_init_bAllowFlyMountedLiveFastTravel

// @f4 0x142aa9e80  game/ai/PlayerCharacter.cpp:345
namespace ns_init_bAllowHavokGrabTheLiving {
// src: PC_PDB_2019 0x142aa9e80: bAllowHavokGrabTheLiving. One definition, two functions: its dynamic initializer 0x142aa9e80 and its atexit
// destructor 0x142be0400.
SettingT<INISettingCollection> bAllowHavokGrabTheLiving("bAllowHavokGrabTheLiving:GamePlay", false);
}   // namespace ns_init_bAllowHavokGrabTheLiving

// @f4 0x142aa9ee0  game/ai/PlayerCharacter.cpp:611
namespace ns_init_bDampenFirstPlayerControlsSC {
// src: PC_PDB_2019 0x142aa9ee0: bDampenFirstPlayerControlsSC. One definition, two functions: its dynamic initializer 0x142aa9ee0 and its atexit
// destructor 0x142be0440.
SettingT<INISettingCollection> bDampenFirstPlayerControlsSC("bDampenFirstPlayerControls:Controls", true);
}   // namespace ns_init_bDampenFirstPlayerControlsSC

// @f4 0x142aa9f40  game/ai/PlayerCharacter.cpp:610
namespace ns_init_bDampenThirdPlayerControlsSC {
// src: PC_PDB_2019 0x142aa9f40: bDampenThirdPlayerControlsSC. One definition, two functions: its dynamic initializer 0x142aa9f40 and its atexit
// destructor 0x142be0480.
SettingT<INISettingCollection> bDampenThirdPlayerControlsSC("bDampenThirdPlayerControls:Controls", true);
}   // namespace ns_init_bDampenThirdPlayerControlsSC

// @f4 0x142aaa000  game/ai/PlayerCharacter.cpp:11696
namespace ns_init_bDialogueCameraEnable {
// src: PC_PDB_2019 0x142aaa000: bDialogueCameraEnable. One definition, two functions: its dynamic initializer 0x142aaa000 and its atexit
// destructor 0x142be0500.
SettingT<INIPrefSettingCollection> bDialogueCameraEnable("bDialogueCameraEnable:Interface", true);
}   // namespace ns_init_bDialogueCameraEnable

// @f4 0x142aaa060  game/ai/PlayerCharacter.cpp:486
namespace ns_init_bDisablePlayerCollision {
// src: PC_PDB_2019 0x142aaa060: bDisablePlayerCollision. One definition, two functions: its dynamic initializer 0x142aaa060 and its atexit
// destructor 0x142be0540.
SettingT<INISettingCollection> bDisablePlayerCollision("bDisablePlayerCollision:HAVOK", false);
}   // namespace ns_init_bDisablePlayerCollision

// @f4 0x142aaa0c0  game/ai/PlayerCharacter.cpp:379
namespace ns_init_bDisplayAutoLockpickHackingOdds {
// src: PC_PDB_2019 0x142aaa0c0: bDisplayAutoLockpickHackingOdds. One definition, two functions: its dynamic initializer 0x142aaa0c0 and its atexit
// destructor 0x142be0580.
SettingT<INISettingCollection> bDisplayAutoLockpickHackingOdds("bDisplayAutoLockpickHackingOdds:Debug", true);
}   // namespace ns_init_bDisplayAutoLockpickHackingOdds

// @f4 0x142aaa120  game/ai/PlayerCharacter.cpp:487
namespace ns_init_bEnableBorderRegion {
// src: PC_PDB_2019 0x142aaa120: bEnableBorderRegion. One definition, two functions: its dynamic initializer 0x142aaa120 and its atexit
// destructor 0x142be05c0.
SettingT<INISettingCollection> bEnableBorderRegion("bBorderRegionsEnabled:General", true);
}   // namespace ns_init_bEnableBorderRegion

// @f4 0x142aaa180  game/ai/PlayerCharacter.cpp:344
namespace ns_init_bEssentialTakeNoDamage {
// src: PC_PDB_2019 0x142aaa180: bEssentialTakeNoDamage. One definition, two functions: its dynamic initializer 0x142aaa180 and its atexit
// destructor 0x142be0600.
SettingT<INISettingCollection> bEssentialTakeNoDamage("bEssentialTakeNoDamage:GamePlay", true);
}   // namespace ns_init_bEssentialTakeNoDamage

// @f4 0x142aaa1e0  game/ai/PlayerCharacter.cpp:343
namespace ns_init_bHealthBarShowing {
// src: PC_PDB_2019 0x142aaa1e0: bHealthBarShowing. One definition, two functions: its dynamic initializer 0x142aaa1e0 and its atexit
// destructor 0x142be0640.
SettingT<INISettingCollection> bHealthBarShowing("bHealthBarShowing:GamePlay", false);
}   // namespace ns_init_bHealthBarShowing

// @f4 0x142aaa240  game/ai/PlayerCharacter.cpp:342
namespace ns_init_bInstantLevelUp {
// src: PC_PDB_2019 0x142aaa240: bInstantLevelUp. One definition, two functions: its dynamic initializer 0x142aaa240 and its atexit
// destructor 0x142be0680.
SettingT<INISettingCollection> bInstantLevelUp("bInstantLevelUp:GamePlay", false);
}   // namespace ns_init_bInstantLevelUp

// @f4 0x142aaa300  game/ai/PlayerCharacter.cpp:15930
namespace ns_init_bPipboyEffectColorOnLight {
// src: PC_PDB_2019 0x142aaa300: bPipboyEffectColorOnLight. One definition, two functions: its dynamic initializer 0x142aaa300 and its atexit
// destructor 0x142be0700.
SettingT<INISettingCollection> bPipboyEffectColorOnLight("bPipboyEffectColorOnLight:Pipboy", true);
}   // namespace ns_init_bPipboyEffectColorOnLight

// @f4 0x142aaa420  game/ai/PlayerCharacter.cpp:488
namespace ns_init_bPlayerGraphFeedback {
// src: PC_PDB_2019 0x142aaa420: bPlayerGraphFeedback. One definition, two functions: its dynamic initializer 0x142aaa420 and its atexit
// destructor 0x142be07c0.
SettingT<INISettingCollection> bPlayerGraphFeedback("bPlayerGraphFeedback:Controls", false);
}   // namespace ns_init_bPlayerGraphFeedback

// @f4 0x142aaa480  game/ai/PlayerCharacter.cpp:352
namespace ns_init_bPreloadLinkedAreas {
// src: PC_PDB_2019 0x142aaa480: bPreloadLinkedAreas. One definition, two functions: its dynamic initializer 0x142aaa480 and its atexit
// destructor 0x142be0800.
SettingT<INISettingCollection> bPreloadLinkedAreas("bPreloadLinkedAreas:General", false);
}   // namespace ns_init_bPreloadLinkedAreas

// @f4 0x142aaa4e0  game/ai/PlayerCharacter.cpp:385
namespace ns_init_bStroud {
// src: PC_PDB_2019 0x142aaa4e0: bStroud. One definition, two functions: its dynamic initializer 0x142aaa4e0 and its atexit
// destructor 0x142be0840.
SettingT<INISettingCollection> bStroud("bStroud:Gameplay", true);
}   // namespace ns_init_bStroud

// @f4 0x142aaa540  game/ai/PlayerCharacter.cpp:358
// src: PC_PDB_2019 0x142aaa540: bTrackProgress. One definition, two functions: its dynamic initializer 0x142aaa540 and its atexit
// destructor 0x142be0880.
SettingT<INISettingCollection> bTrackProgress("bTrackProgress:GamePlay", false);

// @f4 0x142aaa5a0  game/ai/PlayerCharacter.cpp:619
namespace ns_init_bUseCyclicControlInFirstPersonSC {
// src: PC_PDB_2019 0x142aaa5a0: bUseCyclicControlInFirstPersonSC. One definition, two functions: its dynamic initializer 0x142aaa5a0 and its atexit
// destructor 0x142be08c0.
SettingT<INISettingCollection> bUseCyclicControlInFirstPersonSC("bUseCyclicControlInFirstPerson:Controls", false);
}   // namespace ns_init_bUseCyclicControlInFirstPersonSC

// @f4 0x142aaa600  game/ai/PlayerCharacter.cpp:14890
namespace ns_init_bValidateTravelCommand {
// src: PC_PDB_2019 0x142aaa600: bValidateTravelCommand. One definition, two functions: its dynamic initializer 0x142aaa600 and its atexit
// destructor 0x142be0900.
SettingT<INISettingCollection> bValidateTravelCommand("bValidateTravelCommand:Pathing", true);
}   // namespace ns_init_bValidateTravelCommand

// @f4 0x142aaae30  game/ai/PlayerCharacter.cpp:15931
namespace ns_init_fPipboyEffectColorSaturationOnLight {
// src: PC_PDB_2019 0x142aaae30: fPipboyEffectColorSaturationOnLight. One definition, two functions: its dynamic initializer 0x142aaae30 and its atexit
// destructor 0x142be3120.
SettingT<INISettingCollection> fPipboyEffectColorSaturationOnLight("fPipboyEffectColorSaturationOnLight:Pipboy", 0.39f);
}   // namespace ns_init_fPipboyEffectColorSaturationOnLight

// @f4 0x142aab6f0  game/ai/PlayerCharacter.cpp:365
namespace ns_init_fPlayerVelocitySampleTime {
// src: PC_PDB_2019 0x142aab6f0: fPlayerVelocitySampleTime. One definition, two functions: its dynamic initializer 0x142aab6f0 and its atexit
// destructor 0x142be3620.
SettingT<GameSettingCollection> fPlayerVelocitySampleTime("fPlayerVelocitySampleTime", 1.0f);
}   // namespace ns_init_fPlayerVelocitySampleTime

// @f4 0x142aaba50  game/ai/PlayerCharacter.cpp:360
namespace ns_init_iDifficultySetting_G {
// src: PC_PDB_2019 0x142aaba50: iDifficultySetting_G. One definition, two functions: its dynamic initializer 0x142aaba50 and its atexit
// destructor 0x142be3840.
SettingT<INIPrefSettingCollection> iDifficultySetting_G("iDifficulty:GamePlay", 2);
}   // namespace ns_init_iDifficultySetting_G

// @f4 0x142aabab0  game/ai/PlayerCharacter.cpp:506
namespace ns_init_iMaxQuestObjectives {
// src: PC_PDB_2019 0x142aabab0: iMaxQuestObjectives. One definition, two functions: its dynamic initializer 0x142aabab0 and its atexit
// destructor 0x142be3880.
SettingT<INISettingCollection> iMaxQuestObjectives("iMaxQuestObjectives", 3000);
}   // namespace ns_init_iMaxQuestObjectives

// @f4 0x142aabb10  game/ai/PlayerCharacter.cpp:363
namespace ns_init_iPlayerCharacterImagespaceModifierAnimCount {
// src: PC_PDB_2019 0x142aabb10: iPlayerCharacterImagespaceModifierAnimCount. One definition, two functions: its dynamic initializer 0x142aabb10 and its atexit
// destructor 0x142be38c0.
SettingT<INISettingCollection> iPlayerCharacterImagespaceModifierAnimCount("iPlayerCharacterImagespaceModifierAnimCount:Animation", 2);
}   // namespace ns_init_iPlayerCharacterImagespaceModifierAnimCount

// @f4 0x142aabb70  game/ai/PlayerCharacter.cpp:16617
namespace ns_init_iTerminalLockoutTime {
// src: PC_PDB_2019 0x142aabb70: iTerminalLockoutTime. One definition, two functions: its dynamic initializer 0x142aabb70 and its atexit
// destructor 0x142be3900.
SettingT<INISettingCollection> iTerminalLockoutTime("iTerminalLockoutTime:Gameplay", 10);
}   // namespace ns_init_iTerminalLockoutTime

// @f4 0x142aabbd0  game/ai/PlayerCharacter.cpp:361
namespace ns_init_sTrackProgressPath {
// src: PC_PDB_2019 0x142aabbd0: sTrackProgressPath. One definition, two functions: its dynamic initializer 0x142aabbd0 and its atexit
// destructor 0x142be3940.
SettingT<INISettingCollection> sTrackProgressPath("sTrackProgressPath:GamePlay", "\\\\bgs\\Fallout\\LevelData\\");
}   // namespace ns_init_sTrackProgressPath

// @f4 0x142aabc80  game/ai/PlayerCharacter.cpp:369
namespace ns_init_strPipboyScreenGlowEffect {
// src: PC_PDB_2019 0x142aabc80: strPipboyScreenGlowEffect. One definition, two functions: its dynamic initializer 0x142aabc80 and its atexit
// destructor 0x142be39f0.
SettingT<INISettingCollection> strPipboyScreenGlowEffect("strPipboyScreenGlowEffect:GamePlay", "ScreenGlowEffect01");
}   // namespace ns_init_strPipboyScreenGlowEffect

// @f4 0x142be03c0
namespace ns_atexit_bAllowFlyMountedLiveFastTravel {
// src: PC_PDB_2019 0x142aa9e20: bAllowFlyMountedLiveFastTravel. One definition, two functions: its dynamic initializer 0x142aa9e20 and its atexit
// destructor 0x142be03c0.
SettingT<INISettingCollection> bAllowFlyMountedLiveFastTravel("bAllowFlyMountedLiveFastTravel:GamePlay", true);
}   // namespace ns_atexit_bAllowFlyMountedLiveFastTravel

// @f4 0x142be0400
namespace ns_atexit_bAllowHavokGrabTheLiving {
// src: PC_PDB_2019 0x142aa9e80: bAllowHavokGrabTheLiving. One definition, two functions: its dynamic initializer 0x142aa9e80 and its atexit
// destructor 0x142be0400.
SettingT<INISettingCollection> bAllowHavokGrabTheLiving("bAllowHavokGrabTheLiving:GamePlay", false);
}   // namespace ns_atexit_bAllowHavokGrabTheLiving

// @f4 0x142be0440
namespace ns_atexit_bDampenFirstPlayerControlsSC {
// src: PC_PDB_2019 0x142aa9ee0: bDampenFirstPlayerControlsSC. One definition, two functions: its dynamic initializer 0x142aa9ee0 and its atexit
// destructor 0x142be0440.
SettingT<INISettingCollection> bDampenFirstPlayerControlsSC("bDampenFirstPlayerControls:Controls", true);
}   // namespace ns_atexit_bDampenFirstPlayerControlsSC

// @f4 0x142be0480
namespace ns_atexit_bDampenThirdPlayerControlsSC {
// src: PC_PDB_2019 0x142aa9f40: bDampenThirdPlayerControlsSC. One definition, two functions: its dynamic initializer 0x142aa9f40 and its atexit
// destructor 0x142be0480.
SettingT<INISettingCollection> bDampenThirdPlayerControlsSC("bDampenThirdPlayerControls:Controls", true);
}   // namespace ns_atexit_bDampenThirdPlayerControlsSC

// @f4 0x142be0500
namespace ns_atexit_bDialogueCameraEnable {
// src: PC_PDB_2019 0x142aaa000: bDialogueCameraEnable. One definition, two functions: its dynamic initializer 0x142aaa000 and its atexit
// destructor 0x142be0500.
SettingT<INIPrefSettingCollection> bDialogueCameraEnable("bDialogueCameraEnable:Interface", true);
}   // namespace ns_atexit_bDialogueCameraEnable

// @f4 0x142be0540
// src: PC_PDB_2019 0x142aaa060: bDisablePlayerCollision. One definition, two functions: its dynamic initializer 0x142aaa060 and its atexit
// destructor 0x142be0540.
SettingT<INISettingCollection> bDisablePlayerCollision("bDisablePlayerCollision:HAVOK", false);

// @f4 0x142be0580
namespace ns_atexit_bDisplayAutoLockpickHackingOdds {
// src: PC_PDB_2019 0x142aaa0c0: bDisplayAutoLockpickHackingOdds. One definition, two functions: its dynamic initializer 0x142aaa0c0 and its atexit
// destructor 0x142be0580.
SettingT<INISettingCollection> bDisplayAutoLockpickHackingOdds("bDisplayAutoLockpickHackingOdds:Debug", true);
}   // namespace ns_atexit_bDisplayAutoLockpickHackingOdds

// @f4 0x142be05c0
namespace ns_atexit_bEnableBorderRegion {
// src: PC_PDB_2019 0x142aaa120: bEnableBorderRegion. One definition, two functions: its dynamic initializer 0x142aaa120 and its atexit
// destructor 0x142be05c0.
SettingT<INISettingCollection> bEnableBorderRegion("bBorderRegionsEnabled:General", true);
}   // namespace ns_atexit_bEnableBorderRegion

// @f4 0x142be0600
namespace ns_atexit_bEssentialTakeNoDamage {
// src: PC_PDB_2019 0x142aaa180: bEssentialTakeNoDamage. One definition, two functions: its dynamic initializer 0x142aaa180 and its atexit
// destructor 0x142be0600.
SettingT<INISettingCollection> bEssentialTakeNoDamage("bEssentialTakeNoDamage:GamePlay", true);
}   // namespace ns_atexit_bEssentialTakeNoDamage

// @f4 0x142be0640
namespace ns_atexit_bHealthBarShowing {
// src: PC_PDB_2019 0x142aaa1e0: bHealthBarShowing. One definition, two functions: its dynamic initializer 0x142aaa1e0 and its atexit
// destructor 0x142be0640.
SettingT<INISettingCollection> bHealthBarShowing("bHealthBarShowing:GamePlay", false);
}   // namespace ns_atexit_bHealthBarShowing

// @f4 0x142be0680
namespace ns_atexit_bInstantLevelUp {
// src: PC_PDB_2019 0x142aaa240: bInstantLevelUp. One definition, two functions: its dynamic initializer 0x142aaa240 and its atexit
// destructor 0x142be0680.
SettingT<INISettingCollection> bInstantLevelUp("bInstantLevelUp:GamePlay", false);
}   // namespace ns_atexit_bInstantLevelUp

// @f4 0x142be0700
namespace ns_atexit_bPipboyEffectColorOnLight {
// src: PC_PDB_2019 0x142aaa300: bPipboyEffectColorOnLight. One definition, two functions: its dynamic initializer 0x142aaa300 and its atexit
// destructor 0x142be0700.
SettingT<INISettingCollection> bPipboyEffectColorOnLight("bPipboyEffectColorOnLight:Pipboy", true);
}   // namespace ns_atexit_bPipboyEffectColorOnLight

// @f4 0x142be07c0
namespace ns_atexit_bPlayerGraphFeedback {
// src: PC_PDB_2019 0x142aaa420: bPlayerGraphFeedback. One definition, two functions: its dynamic initializer 0x142aaa420 and its atexit
// destructor 0x142be07c0.
SettingT<INISettingCollection> bPlayerGraphFeedback("bPlayerGraphFeedback:Controls", false);
}   // namespace ns_atexit_bPlayerGraphFeedback

// @f4 0x142be0800
namespace ns_atexit_bPreloadLinkedAreas {
// src: PC_PDB_2019 0x142aaa480: bPreloadLinkedAreas. One definition, two functions: its dynamic initializer 0x142aaa480 and its atexit
// destructor 0x142be0800.
SettingT<INISettingCollection> bPreloadLinkedAreas("bPreloadLinkedAreas:General", false);
}   // namespace ns_atexit_bPreloadLinkedAreas

// @f4 0x142be0840
namespace ns_atexit_bStroud {
// src: PC_PDB_2019 0x142aaa4e0: bStroud. One definition, two functions: its dynamic initializer 0x142aaa4e0 and its atexit
// destructor 0x142be0840.
SettingT<INISettingCollection> bStroud("bStroud:Gameplay", true);
}   // namespace ns_atexit_bStroud

// @f4 0x142be0880
namespace ns_atexit_bTrackProgress {
// src: PC_PDB_2019 0x142aaa540: bTrackProgress. One definition, two functions: its dynamic initializer 0x142aaa540 and its atexit
// destructor 0x142be0880.
SettingT<INISettingCollection> bTrackProgress("bTrackProgress:GamePlay", false);
}   // namespace ns_atexit_bTrackProgress

// @f4 0x142be08c0
namespace ns_atexit_bUseCyclicControlInFirstPersonSC {
// src: PC_PDB_2019 0x142aaa5a0: bUseCyclicControlInFirstPersonSC. One definition, two functions: its dynamic initializer 0x142aaa5a0 and its atexit
// destructor 0x142be08c0.
SettingT<INISettingCollection> bUseCyclicControlInFirstPersonSC("bUseCyclicControlInFirstPerson:Controls", false);
}   // namespace ns_atexit_bUseCyclicControlInFirstPersonSC

// @f4 0x142be0900
namespace ns_atexit_bValidateTravelCommand {
// src: PC_PDB_2019 0x142aaa600: bValidateTravelCommand. One definition, two functions: its dynamic initializer 0x142aaa600 and its atexit
// destructor 0x142be0900.
SettingT<INISettingCollection> bValidateTravelCommand("bValidateTravelCommand:Pathing", true);
}   // namespace ns_atexit_bValidateTravelCommand

// @f4 0x142be2ce0
// src: PC_PDB_2019 0x142aaa680: fDialogueCameraCollisionCheckDist. One definition, two functions: its dynamic initializer 0x142aaa680 and its atexit
// destructor 0x142be2ce0.
SettingT<INISettingCollection> fDialogueCameraCollisionCheckDist("fDialogueCameraCollisionCheckDist:Interface", 128.0f);

// @f4 0x142be2d20
// src: PC_PDB_2019 0x142aaa6f0: fDialogueCameraResumeTime. One definition, two functions: its dynamic initializer 0x142aaa6f0 and its atexit
// destructor 0x142be2d20.
SettingT<INISettingCollection> fDialogueCameraResumeTime("fDialogueCameraResumeTime:Dialogue", 1.0f);

// @f4 0x142be2d60
// src: PC_PDB_2019 0x142aaa760: fDialogueRotationPitchOffset. One definition, two functions: its dynamic initializer 0x142aaa760 and its atexit
// destructor 0x142be2d60.
SettingT<INISettingCollection> fDialogueRotationPitchOffset("fDialogueRotationPitchOffset:Dialogue", 0.2f);

// @f4 0x142be2da0
// src: PC_PDB_2019 0x142aaa7d0: fDialogueRotationPitchOffsetFurniture. One definition, two functions: its dynamic initializer 0x142aaa7d0 and its atexit
// destructor 0x142be2da0.
SettingT<INISettingCollection> fDialogueRotationPitchOffsetFurniture("fDialogueRotationPitchOffsetFurniture:Dialogue", 0.2f);

// @f4 0x142be2de0
// src: PC_PDB_2019 0x142aaa840: fDialogueRotationSecs. One definition, two functions: its dynamic initializer 0x142aaa840 and its atexit
// destructor 0x142be2de0.
SettingT<INISettingCollection> fDialogueRotationSecs("fDialogueRotationSecs:Dialogue", 1.85f);

// @f4 0x142be2e20
// src: PC_PDB_2019 0x142aaa8b0: fEncumberedReminderTimer. One definition, two functions: its dynamic initializer 0x142aaa8b0 and its atexit
// destructor 0x142be2e20.
SettingT<INISettingCollection> fEncumberedReminderTimer("fEncumberedReminderTimer:General", 30.0f);

// @f4 0x142be2ea0
// src: PC_PDB_2019 0x142aaa990: fHorseClampAngle. One definition, two functions: its dynamic initializer 0x142aaa990 and its atexit
// destructor 0x142be2ea0.
SettingT<INISettingCollection> fHorseClampAngle("fHorseClampAngle:Controls", 10.0f);

// @f4 0x142be2ee0
// src: PC_PDB_2019 0x142aaaa00: fIronSightsFOVRotateMult. One definition, two functions: its dynamic initializer 0x142aaaa00 and its atexit
// destructor 0x142be2ee0.
SettingT<INISettingCollection> fIronSightsFOVRotateMult("fIronSightsFOVRotateMult", 1.0f);

// @f4 0x142be2f20
// src: PC_PDB_2019 0x142aaaa70: fIronSightsPitchSpeedRatio. One definition, two functions: its dynamic initializer 0x142aaaa70 and its atexit
// destructor 0x142be2f20.
SettingT<INISettingCollection> fIronSightsPitchSpeedRatio("fIronSightsPitchSpeedRatio:Controls", 0.8f);

// @f4 0x142be3020
// src: PC_PDB_2019 0x142aaac30: fMapMarkerUpdateTime. One definition, two functions: its dynamic initializer 0x142aaac30 and its atexit
// destructor 0x142be3020.
SettingT<INISettingCollection> fMapMarkerUpdateTime("fMapMarkerUpdateTime:GamePlay", 0.05f);

// @f4 0x142be30e0
// src: PC_PDB_2019 0x142aaadc0: fPipboyEffectColorSaturationMesh. One definition, two functions: its dynamic initializer 0x142aaadc0 and its atexit
// destructor 0x142be30e0.
SettingT<INISettingCollection> fPipboyEffectColorSaturationMesh("fPipboyEffectColorSaturationMesh:Pipboy", 0.65f);

// @f4 0x142be3120
namespace ns_atexit_fPipboyEffectColorSaturationOnLight {
// src: PC_PDB_2019 0x142aaae30: fPipboyEffectColorSaturationOnLight. One definition, two functions: its dynamic initializer 0x142aaae30 and its atexit
// destructor 0x142be3120.
SettingT<INISettingCollection> fPipboyEffectColorSaturationOnLight("fPipboyEffectColorSaturationOnLight:Pipboy", 0.39f);
}   // namespace ns_atexit_fPipboyEffectColorSaturationOnLight

// @f4 0x142be3160
// src: PC_PDB_2019 0x142aaaea0: fPipboyLightShadowDepthBias. One definition, two functions: its dynamic initializer 0x142aaaea0 and its atexit
// destructor 0x142be3160.
SettingT<INISettingCollection> fPipboyLightShadowDepthBias("fPipboyLightShadowDepthBias", 8.0f);

// @f4 0x142be31a0
// src: PC_PDB_2019 0x142aaaf10: fPitchSpeedRatioSC. One definition, two functions: its dynamic initializer 0x142aaaf10 and its atexit
// destructor 0x142be31a0.
SettingT<INISettingCollection> fPitchSpeedRatioSC("fPitchSpeedRatio:Controls", 0.5625f);

// @f4 0x142be31e0
// src: PC_PDB_2019 0x142aaaf80: fPlayerAutoReloadDelaySec. One definition, two functions: its dynamic initializer 0x142aaaf80 and its atexit
// destructor 0x142be31e0.
SettingT<INISettingCollection> fPlayerAutoReloadDelaySec("fPlayerAutoReloadDelaySec:Controls", 0.66f);

// @f4 0x142be3220
// src: PC_PDB_2019 0x142aaaff0: fPlayerCharacterDrawSheatheTimeoutG. One definition, two functions: its dynamic initializer 0x142aaaff0 and its atexit
// destructor 0x142be3220.
SettingT<INISettingCollection> fPlayerCharacterDrawSheatheTimeoutG("fPlayerCharacterDrawSheatheTimeout:Animation", 3.0f);

// @f4 0x142be35a0
// src: PC_PDB_2019 0x142aab610: fPlayerVelocityCacheTime. One definition, two functions: its dynamic initializer 0x142aab610 and its atexit
// destructor 0x142be35a0.
SettingT<GameSettingCollection> fPlayerVelocityCacheTime("fPlayerVelocityCacheTime", 0.05f);

// @f4 0x142be35e0
// src: PC_PDB_2019 0x142aab680: fPlayerVelocitySampleInterval. One definition, two functions: its dynamic initializer 0x142aab680 and its atexit
// destructor 0x142be35e0.
SettingT<GameSettingCollection> fPlayerVelocitySampleInterval("fPlayerVelocitySampleInterval", 0.05f);

// @f4 0x142be3620
namespace ns_atexit_fPlayerVelocitySampleTime {
// src: PC_PDB_2019 0x142aab6f0: fPlayerVelocitySampleTime. One definition, two functions: its dynamic initializer 0x142aab6f0 and its atexit
// destructor 0x142be3620.
SettingT<GameSettingCollection> fPlayerVelocitySampleTime("fPlayerVelocitySampleTime", 1.0f);
}   // namespace ns_atexit_fPlayerVelocitySampleTime

// @f4 0x142be3660
// src: PC_PDB_2019 0x142aab760: fSecondsToBlendOut1stPersonRotationOffset. One definition, two functions: its dynamic initializer 0x142aab760 and its atexit
// destructor 0x142be3660.
SettingT<INISettingCollection> fSecondsToBlendOut1stPersonRotationOffset("fSecondsToBlendOut1stPersonRotationOffset", 0.6f);

// @f4 0x142be36a0
// src: PC_PDB_2019 0x142aab810: fSprintStopDirectionThresholdDegrees_G. One definition, two functions: its dynamic initializer 0x142aab810 and its atexit
// destructor 0x142be36a0.
SettingT<INISettingCollection> fSprintStopDirectionThresholdDegrees_G("fSprintStopDirectionThresholdDegrees:Controls", 33.0f);

// @f4 0x142be36e0
// src: PC_PDB_2019 0x142aab880: fSprintStopSpeedPercentageThreshold_G. One definition, two functions: its dynamic initializer 0x142aab880 and its atexit
// destructor 0x142be36e0.
SettingT<INISettingCollection> fSprintStopSpeedPercentageThreshold_G("fSprintStopSpeedPercentageThreshold:Controls", 0.5f);

// @f4 0x142be3720
// src: PC_PDB_2019 0x142aab8f0: fTeleportPreloadDistance. One definition, two functions: its dynamic initializer 0x142aab8f0 and its atexit
// destructor 0x142be3720.
SettingT<INISettingCollection> fTeleportPreloadDistance("fTeleportPreloadDistance:General", 4096.0f);

// @f4 0x142be3760
// src: PC_PDB_2019 0x142aab960: fTooCloseToBorderDistance. One definition, two functions: its dynamic initializer 0x142aab960 and its atexit
// destructor 0x142be3760.
SettingT<INISettingCollection> fTooCloseToBorderDistance("fTooCloseToBorderDistance:General", 1024.0f);

// @f4 0x142be3840
namespace ns_atexit_iDifficultySetting_G {
// src: PC_PDB_2019 0x142aaba50: iDifficultySetting_G. One definition, two functions: its dynamic initializer 0x142aaba50 and its atexit
// destructor 0x142be3840.
SettingT<INIPrefSettingCollection> iDifficultySetting_G("iDifficulty:GamePlay", 2);
}   // namespace ns_atexit_iDifficultySetting_G

// @f4 0x142be3880
namespace ns_atexit_iMaxQuestObjectives {
// src: PC_PDB_2019 0x142aabab0: iMaxQuestObjectives. One definition, two functions: its dynamic initializer 0x142aabab0 and its atexit
// destructor 0x142be3880.
SettingT<INISettingCollection> iMaxQuestObjectives("iMaxQuestObjectives", 3000);
}   // namespace ns_atexit_iMaxQuestObjectives

// @f4 0x142be38c0
namespace ns_atexit_iPlayerCharacterImagespaceModifierAnimCount {
// src: PC_PDB_2019 0x142aabb10: iPlayerCharacterImagespaceModifierAnimCount. One definition, two functions: its dynamic initializer 0x142aabb10 and its atexit
// destructor 0x142be38c0.
SettingT<INISettingCollection> iPlayerCharacterImagespaceModifierAnimCount("iPlayerCharacterImagespaceModifierAnimCount:Animation", 2);
}   // namespace ns_atexit_iPlayerCharacterImagespaceModifierAnimCount

// @f4 0x142be3900
namespace ns_atexit_iTerminalLockoutTime {
// src: PC_PDB_2019 0x142aabb70: iTerminalLockoutTime. One definition, two functions: its dynamic initializer 0x142aabb70 and its atexit
// destructor 0x142be3900.
SettingT<INISettingCollection> iTerminalLockoutTime("iTerminalLockoutTime:Gameplay", 10);
}   // namespace ns_atexit_iTerminalLockoutTime

// @f4 0x142be3940
namespace ns_atexit_sTrackProgressPath {
// src: PC_PDB_2019 0x142aabbd0: sTrackProgressPath. One definition, two functions: its dynamic initializer 0x142aabbd0 and its atexit
// destructor 0x142be3940.
SettingT<INISettingCollection> sTrackProgressPath("sTrackProgressPath:GamePlay", "\\\\bgs\\Fallout\\LevelData\\");
}   // namespace ns_atexit_sTrackProgressPath

// @f4 0x142be39f0
namespace ns_atexit_strPipboyScreenGlowEffect {
// src: PC_PDB_2019 0x142aabc80: strPipboyScreenGlowEffect. One definition, two functions: its dynamic initializer 0x142aabc80 and its atexit
// destructor 0x142be39f0.
SettingT<INISettingCollection> strPipboyScreenGlowEffect("strPipboyScreenGlowEffect:GamePlay", "ScreenGlowEffect01");
}   // namespace ns_atexit_strPipboyScreenGlowEffect
