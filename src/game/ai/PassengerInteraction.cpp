// Functions of game/ai/PassengerInteraction in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MagicTarget.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include <new>
#include <stdlib.h>
#include "shared/BSFixedStringIBSTCreatorIProcedureEntry.h"
#include "shared/DeletableObject.h"
#include "shared/FactoryMapEntry.h"
#include "shared/FixedString.h"
#include "shared/Form.h"
#include "shared/IBSTCreator.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "shared/OwnedObject.h"
#include "shared/RefCounted.h"
#include "shared/RegistryHost.h"
#include "shared/RegistryKey.h"
#include "NiObjectNET.h"
#include "BSPointerHandle.h"
#include "BSHandleRefObject.h"
#include "shared/HandleManager.h"
#include "TESObjectREFR.h"
#include "shared/BSTArrayIterator.h"
#include "shared/Visitor.h"
#include "types/TESObjectCELL.h"
#include "types/TBO_InstanceData.h"
#include "types/BGSKeyword.h"
#include "BSExtraData.h"
#include "shared/ScatterEntry.h"
#include "enums/BSContainer.h"
#include "enums/SIT_SLEEP_STATE.h"

// @f4 0x1409c54e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PassengerInteraction_lambda_3917b636_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSModelDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool PassengerInteraction_lambda_3917b636_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_PassengerInteraction_lambda_3917b636_operator_call

// @f4 0x1409c5530  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PassengerInteraction_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PassengerInteraction_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_PassengerInteraction_lambda_4b841932_operator_call

// @f4 0x1409c5580  game/ai/PassengerInteraction.cpp:39
namespace ns_PassengerInteraction_ctor {
extern const void* const PassengerInteraction_vftable[];
extern uint8_t* RefrInteraction_ctor(uint8_t*);

// src: REASONED invokes the base constructor, installs the class dispatch identified by RTTI, and clears the state.
uint8_t* InitializePassengerInteraction(uint8_t* fields) {
    RefrInteraction_ctor(fields);
    *reinterpret_cast<const void* const**>(fields) = PassengerInteraction_vftable;
    *reinterpret_cast<uint64_t*>(fields + 0x20) = 0;
    return fields;
}
}   // namespace ns_PassengerInteraction_ctor

// @f4 0x1409c55b0  game/ai/PassengerInteraction.cpp:47
namespace ns_PassengerInteraction_ctor_Actor {
extern const void* const PassengerInteraction_vftable[];
extern uint8_t* RefrInteraction_ctor_Actor(uint8_t*, void* input, void* context);

// src: REASONED invokes the base constructor, installs the class dispatch identified by RTTI, and clears the state.
uint8_t* InitializePassengerInteraction(uint8_t* fields, void* arRider, void* arTargetMount) {
    RefrInteraction_ctor_Actor(fields, arRider, arTargetMount);
    *reinterpret_cast<const void* const**>(fields) = PassengerInteraction_vftable;
    *reinterpret_cast<uint64_t*>(fields + 0x20) = 0;
    return fields;
}
}   // namespace ns_PassengerInteraction_ctor_Actor

// @f4 0x1409c55e0  game/ai/PassengerInteraction.cpp:62
namespace ns_PassengerInteraction_QInteractMethod {
class PassengerInteraction;

unsigned int PassengerInteraction_QInteractMethod(const PassengerInteraction*)
{
    return 0x1u;
}
}   // namespace ns_PassengerInteraction_QInteractMethod

// @f4 0x1409c55f0  game/ai/PassengerInteraction.cpp:621
namespace ns_PassengerInteraction_CanInteractionTeleport {
class PassengerInteraction;

bool PassengerInteraction_CanInteractionTeleport(const PassengerInteraction*)
{
    return false;
}
}   // namespace ns_PassengerInteraction_CanInteractionTeleport

// @f4 0x1409c56f0  game/ai/PassengerInteraction.cpp:73
namespace ns_PassengerInteraction_ActorsGettingOnOrOff {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct BSReadWriteLock
{
    void BSReadWriteLock_LockForRead() throw();     // LockForWrite
    void BSReadWriteLock_UnlockRead() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock
{
    explicit BSAutoWriteLock(BSReadWriteLock* lock) throw() : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoWriteLock() throw()
    {
        if (lock)
            lock->BSReadWriteLock_UnlockRead();
    }

    BSReadWriteLock* lock;
};

extern BSSpinLock ExtraInteraction_Lock;

struct ExtraDataList
{
    char pad00[8];
    char entries[0x18];                 // 0x08
    BSReadWriteLock ExtraRWLock;     // 0x20
};

struct Found
{
    char pad00[0x18];
    char data[1];                       // 0x18
};

struct Visitor
{
    bool* result;
};

Found* BaseExtraList_GetExtraData(void* entries, uint8_t kind) throw();
void BSTArray_ForEach_lambda_dbc67aaa(void* data, Visitor* visitor) throw();

struct TESObjectREFR
{
    char pad00[0x100];
    ExtraDataList* spExtraList;             // 0x100

    bool PassengerInteraction_ActorsGettingOnOrOff();
};

bool TESObjectREFR::PassengerInteraction_ActorsGettingOnOrOff()
{
    ExtraDataList* t = spExtraList;
    Found* found;
    {
        BSAutoWriteLock guard(&t->ExtraRWLock);
        found = BaseExtraList_GetExtraData(t->entries, 0xa9);
    }
    bool result = false;
    if (found)
    {
        Visitor visitor;
        visitor.result = &result;
        BSAutoLock guard(&ExtraInteraction_Lock);
        BSTArray_ForEach_lambda_dbc67aaa(found->data, &visitor);
    }
    return result;
}
}   // namespace ns_PassengerInteraction_ActorsGettingOnOrOff

// @f4 0x1409c57b0  game/ai/PassengerInteraction.cpp:98
namespace ns_PassengerInteraction_GetAttachNode {
struct NiNode;
struct BGSKeyword;

// Scene-graph object with the vtable slot used to test for a node. // src: PDB 1.10.155
struct NiAVObject // src: PDB 1.10.155
{
    virtual void unk0() = 0;
    virtual void DeleteThis() = 0;
    virtual void GetRTTI() = 0;
    virtual void unk3() = 0;
    virtual NiNode* IsNode_2() = 0;
};

extern "C" void BSVisit_TraverseScenegraphNodes_lambda_1f95e83f(NiAVObject* apModel, void* apVisitor);

// PassengerInteraction::GetAttachNode // src: PDB 1.10.155
NiNode* PassengerInteraction_GetAttachNode(NiAVObject* apModel, const BGSKeyword* apSeatKeyword)
{
    NiNode* pattachNode = nullptr;
    if (apModel != nullptr)
    {
        if (apSeatKeyword != nullptr)
        {
            auto visitor = [&pattachNode, &apSeatKeyword, &apModel](NiAVObject* apNode) {
                (void)apNode;
                (void)apModel;
                (void)apSeatKeyword;
                (void)pattachNode;
            };
            BSVisit_TraverseScenegraphNodes_lambda_1f95e83f(apModel, &visitor);
            if (pattachNode != nullptr)
                return pattachNode;
        }
        return apModel->IsNode_2();
    }
    return nullptr;
}
}   // namespace ns_PassengerInteraction_GetAttachNode

// @f4 0x1409c5820  game/ai/PassengerInteraction.cpp:135
namespace ns_PassengerInteraction_GetInteractionExtra {
struct ExtraData;
struct Lock
{
    uint32_t ownerThread;
    uint32_t depth;
};
struct ExtraDataList
{
    ExtraData* head;
    uint8_t* presence;
    uint64_t state;
    Lock lock;
};
struct ObjectData
{
    void* owner;
    ExtraDataList extras;
};
struct TESObjectREFR
{
    uint8_t referenceState[0x100];
    ObjectData* spExtraList;
};
void BSReadWriteLock_LockForRead(Lock* lock);
void BSReadWriteLock_UnlockRead(Lock* lock);
ExtraData* BaseExtraList_GetExtraData(ExtraDataList* list, uint8_t type);

struct ReadScope
{
    Lock* lock;
    void Enter(Lock* target)
    {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    void Leave()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

ExtraData* PassengerInteraction_GetInteractionExtra(const TESObjectREFR& arMount)
{
    ObjectData* data = arMount.spExtraList;
    ReadScope scope;
    scope.Enter(&data->extras.lock);
    ExtraData* record = BaseExtraList_GetExtraData(&data->extras, 0xa9);
    scope.Leave();
    return record;
}
}   // namespace ns_PassengerInteraction_GetInteractionExtra

// @f4 0x1409c5870  game/ai/PassengerInteraction.cpp:143
namespace ns_PassengerInteraction_GetFirstUnoccupiedSeatKeyword {
// Forward declarations for types used
struct BGSKeyword;
struct TESObjectREFR;

// Functor for BSTArray::ForEach
struct GetFirstUnoccupiedSeatFunctor {
    BGSKeyword** preturnKeyword;
    const TESObjectREFR* arMount;
};

extern "C" void __fastcall BSTArray_ForEach_lambda_e3bec4de(void* elements, GetFirstUnoccupiedSeatFunctor* functor);
extern "C" void* __fastcall NiObjectNET_GetExtraData(NiObjectNET* self, const void* tag);
extern "C" unsigned char BSConnectPoint_Parents_TagS[];

struct TESObjectREFR {
    virtual void pad_0() {}   virtual void pad_1() {}   virtual void pad_2() {}   virtual void pad_3() {}
    virtual void pad_4() {}   virtual void pad_5() {}   virtual void pad_6() {}   virtual void pad_7() {}
    virtual void pad_8() {}   virtual void pad_9() {}   virtual void pad_10() {}  virtual void pad_11() {}
    virtual void pad_12() {}  virtual void pad_13() {}  virtual void pad_14() {}  virtual void pad_15() {}
    virtual void pad_16() {}  virtual void pad_17() {}  virtual void pad_18() {}  virtual void pad_19() {}
    virtual void pad_20() {}  virtual void pad_21() {}  virtual void pad_22() {}  virtual void pad_23() {}
    virtual void pad_24() {}  virtual void pad_25() {}  virtual void pad_26() {}  virtual void pad_27() {}
    virtual void pad_28() {}  virtual void pad_29() {}  virtual void pad_30() {}  virtual void pad_31() {}
    virtual void pad_32() {}  virtual void pad_33() {}  virtual void pad_34() {}  virtual void pad_35() {}
    virtual void pad_36() {}  virtual void pad_37() {}  virtual void pad_38() {}  virtual void pad_39() {}
    virtual void pad_40() {}  virtual void pad_41() {}  virtual void pad_42() {}  virtual void pad_43() {}
    virtual void pad_44() {}  virtual void pad_45() {}  virtual void pad_46() {}  virtual void pad_47() {}
    virtual void pad_48() {}  virtual void pad_49() {}  virtual void pad_50() {}  virtual void pad_51() {}
    virtual void pad_52() {}  virtual void pad_53() {}  virtual void pad_54() {}  virtual void pad_55() {}
    virtual void pad_56() {}  virtual void pad_57() {}  virtual void pad_58() {}  virtual void pad_59() {}
    virtual void pad_60() {}  virtual void pad_61() {}  virtual void pad_62() {}  virtual void pad_63() {}
    virtual void pad_64() {}  virtual void pad_65() {}  virtual void pad_66() {}  virtual void pad_67() {}
    virtual void pad_68() {}  virtual void pad_69() {}  virtual void pad_70() {}  virtual void pad_71() {}
    virtual void pad_72() {}  virtual void pad_73() {}  virtual void pad_74() {}  virtual void pad_75() {}
    virtual void pad_76() {}  virtual void pad_77() {}  virtual void pad_78() {}  virtual void pad_79() {}
    virtual void pad_80() {}  virtual void pad_81() {}  virtual void pad_82() {}  virtual void pad_83() {}
    virtual void pad_84() {}  virtual void pad_85() {}  virtual void pad_86() {}  virtual void pad_87() {}
    virtual void pad_88() {}  virtual void pad_89() {}  virtual void pad_90() {}  virtual void pad_91() {}
    virtual void pad_92() {}  virtual void pad_93() {}  virtual void pad_94() {}  virtual void pad_95() {}
    virtual void pad_96() {}  virtual void pad_97() {}  virtual void pad_98() {}  virtual void pad_99() {}
    virtual void pad_100() {} virtual void pad_101() {} virtual void pad_102() {} virtual void pad_103() {}
    virtual void pad_104() {} virtual void pad_105() {} virtual void pad_106() {} virtual void pad_107() {}
    virtual void pad_108() {} virtual void pad_109() {} virtual void pad_110() {} virtual void pad_111() {}
    virtual void pad_112() {} virtual void pad_113() {} virtual void pad_114() {} virtual void pad_115() {}
    virtual void pad_116() {} virtual void pad_117() {} virtual void pad_118() {} virtual void pad_119() {}
    virtual void pad_120() {} virtual void pad_121() {} virtual void pad_122() {} virtual void pad_123() {}
    virtual void pad_124() {} virtual void pad_125() {} virtual void pad_126() {} virtual void pad_127() {}
    virtual void pad_128() {} virtual void pad_129() {} virtual void pad_130() {} virtual void pad_131() {}
    virtual void pad_132() {} virtual void pad_133() {} virtual void pad_134() {} virtual void pad_135() {}
    virtual void pad_136() {} virtual void pad_137() {} virtual void pad_138() {} virtual void pad_139() {}
    virtual NiObjectNET* Get3D() { return nullptr; }
};

__int64 __fastcall PassengerInteraction_GetFirstUnoccupiedSeatKeyword(TESObjectREFR* arMount) {
    BGSKeyword* preturnKeyword = nullptr;

    NiObjectNET* v3 = arMount->Get3D();

    if (v3 != nullptr) {
        void* extraData = NiObjectNET_GetExtraData(v3, &BSConnectPoint_Parents_TagS);

        if (extraData != nullptr) {
            GetFirstUnoccupiedSeatFunctor functor;
            functor.preturnKeyword = &preturnKeyword;
            functor.arMount = arMount;

            BSTArray_ForEach_lambda_e3bec4de(reinterpret_cast<char*>(extraData) + 0x18, &functor);
        }
    }

    return reinterpret_cast<__int64>(preturnKeyword);
}
}   // namespace ns_PassengerInteraction_GetFirstUnoccupiedSeatKeyword

// @f4 0x1409c58e0  game/ai/PassengerInteraction.cpp:190
namespace ns_PassengerInteraction_DetermineSeatKeyword {
typedef uint64_t (*MemberCallback_18)(uint64_t);
uint64_t NiObjectNET_GetExtraData(uint64_t, uint64_t);
uint64_t BSTArray_ForEach_lambda_6e953b57(uint64_t, uint64_t);

extern unsigned char BSConnectPoint_Parents_TagS[];

uint64_t PassengerInteraction_DetermineSeatKeyword(uint64_t arRider, uint64_t arMount)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    uint64_t pseatKeyword;
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arMount);
    pseatKeyword = 0;
    const uint64_t callResult241 = (*reinterpret_cast<const MemberCallback_18*>(value61 + 0x460))(arMount);
    if (!(callResult241 == 0)) {
        const uint64_t callResult451 = NiObjectNET_GetExtraData(callResult241, reinterpret_cast<uintptr_t>(BSConnectPoint_Parents_TagS));
        if (!(callResult451 == 0)) {
            localState1.value1 = arRider;
            localState1.value2 = reinterpret_cast<uintptr_t>(&pseatKeyword);
            BSTArray_ForEach_lambda_6e953b57(callResult451 + 0x18, reinterpret_cast<uintptr_t>(&localState1));
        }
    }
    const uint64_t value841 = pseatKeyword;
    return value841;
}
}   // namespace ns_PassengerInteraction_DetermineSeatKeyword

// @f4 0x1409c5950  game/ai/PassengerInteraction.cpp:235
namespace ns_PassengerInteraction_SeatIsAvailable {
class BGSKeyword;
extern char BSConnectPoint_Parents_TagS;

class TESObjectREFR {
public:
    virtual void unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void unk28();
    virtual void unk30();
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
    virtual void unk190();
    virtual void unk198();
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
    virtual void unk260();
    virtual void unk268();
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
    virtual void unk380();
    virtual void unk388();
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
    virtual void unk458();
    virtual void* unk460();
};

struct SubObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

struct LookupArgs {
    void* owner;
    void** result;
};

struct UseArgs {
    void** value;
    bool* success;
};

void* NiObjectNET_GetExtraData(void* object, const char* name);
void BSTArray_ForEach_lambda_6e953b57(void* self, LookupArgs* args);
void* PassengerInteraction_GetFirstUnoccupiedSeatKeyword(TESObjectREFR* provider);
void PassengerInteraction_ForEachPassengerInteraction_lambda_1b8b37b0(TESObjectREFR* provider, UseArgs* args);

bool PassengerInteraction_SeatIsAvailable(void* arPotentialRider, TESObjectREFR* arMount, void* apSeatKeyword)
{
    bool bseatAvailable = false;
    if (!apSeatKeyword) {
        void* resolved = apSeatKeyword;
        void* found = arMount->unk460();
        if (found) {
            void* sub = NiObjectNET_GetExtraData(found, &BSConnectPoint_Parents_TagS);
            if (sub) {
                LookupArgs args;
                args.owner = arPotentialRider;
                args.result = &resolved;
                BSTArray_ForEach_lambda_6e953b57(&((SubObject*)sub)->unk18, &args);
            }
        }
        apSeatKeyword = resolved;
        if (!apSeatKeyword)
            apSeatKeyword = PassengerInteraction_GetFirstUnoccupiedSeatKeyword(arMount);
    }
    if (apSeatKeyword) {
        UseArgs args;
        args.value = &apSeatKeyword;
        bseatAvailable = true;
        args.success = &bseatAvailable;
        PassengerInteraction_ForEachPassengerInteraction_lambda_1b8b37b0(arMount, &args);
    }
    return bseatAvailable;
}
}   // namespace ns_PassengerInteraction_SeatIsAvailable

// @f4 0x1409c5a20  game/ai/PassengerInteraction.cpp:66
namespace ns_PassengerInteraction_QExpectedSitSleepState {
class PassengerInteraction;

unsigned int PassengerInteraction_QExpectedSitSleepState(const PassengerInteraction*)
{
    return SIT_SLEEP_WAITING_FOR_SIT_ANIM;
}
}   // namespace ns_PassengerInteraction_QExpectedSitSleepState

// @f4 0x1409c5a30  game/ai/PassengerInteraction.cpp:267
namespace ns_PassengerInteraction_GetTargetActorHandle {
extern unsigned int BSUntypedPointerHandle_21_5_hNull;

template <int A, int B>
class BSUntypedPointerHandle
{
public:
    uint32_t bits;
};

class Actor;


typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;


class Actor
{
public:
    ActorHandle GetActorHandle() throw();

    char pad00[0x20];
    BSHandleRefObject handleRef;    // 0x20
};

template <class T>
class NiPointer
{
public:
    NiPointer() throw() : m_pObject(0) {}
    ~NiPointer() throw() { if (m_pObject) m_pObject->handleRef.DecRefCount(); }
    T* m_pObject;
};

class RefrInteraction
{
public:
    virtual void v0();
    virtual void QueuedSync();
    virtual ActorHandle GetTargetActorHandle() const;
    bool GetTargetAsActor(NiPointer<Actor>& aspActor) const throw();
};

class PassengerInteraction : public RefrInteraction
{
public:
    virtual ActorHandle GetTargetActorHandle() const;
};

// src: PC_PDB_2019 0x1409c5a30
ActorHandle PassengerInteraction::GetTargetActorHandle() const
{
    ActorHandle result;
    result.bits = BSUntypedPointerHandle_21_5_hNull;
    NiPointer<Actor> spmount;
    GetTargetAsActor(spmount);
    if (spmount.m_pObject)
        result = spmount.m_pObject->GetActorHandle();
    return result;
}
}   // namespace ns_PassengerInteraction_GetTargetActorHandle

// @f4 0x1409c5aa0  game/ai/PassengerInteraction.cpp:55
namespace ns_PassengerInteraction_CanBeginInteractionImpl {
class Actor;
// src: modding community (BSHandleRefObject: reference count in the low 10 bits at +8, DeleteThis is vtable slot 1)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 08
};

// src: modding community (Actor, a TESObjectREFR: its BSHandleRefObject base at +0x20, flags at +0x43C; slot 192 used here)
class Actor {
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
    virtual void Slot161();
    virtual void Slot162();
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
    virtual void Slot179();
    virtual void Slot180();
    virtual void Slot181();
    virtual void Slot182();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual bool IsDead(int unk);  // slot 192

    uint8_t unk008[0x18];
    NiRefObject handleRef;  // 20
    uint8_t unk030[0x43c - 0x30];
    uint32_t uiFlags;               // 43C

    bool IsFlag2() const
    {
        return ((uiFlags >> 1) & 1) != 0;
    }
};

// src: modding community (an NiPointer to the actor: releasing it drops the handle reference count)
struct MountActorPointer {
    Actor* object;

    void Release()
    {
        if (object) {
            NiRefObject* ref = &object->handleRef;
            if ((_InterlockedDecrement(&ref->handleRefCount) & 0x3FF) == 0) {
                ref->DeleteThis();
            }
        }
    }
};

class MountInteraction;
bool RefrInteraction_GetTargetAsActor(MountInteraction* interaction, MountActorPointer& actor) throw();  // the interaction's actor

// src: RTTI (slot 8 of MountInteraction's vtable); the function's name is not known. True when the interaction has an
// actor whose flag bit 1 (+0x43C) is set and whose slot 192 (with 0) answers false.
bool PassengerInteraction_CanBeginInteractionImpl(MountInteraction* interaction, Actor* unused)
{
    MountActorPointer sptarget;
    sptarget.object = 0;
    bool result = RefrInteraction_GetTargetAsActor(interaction, sptarget) && sptarget.object->IsFlag2() && !sptarget.object->IsDead(0);
    sptarget.Release();
    return result;
}
}   // namespace ns_PassengerInteraction_CanBeginInteractionImpl

// @f4 0x1409c5e50  game/ai/PassengerInteraction.cpp:370
namespace ns_PassengerInteraction_EndInteractionFinalizeImpl {
extern "C" void PassengerInteraction_EndMountState(void* self);

struct PassengerInteraction {
    void** vtbl;
};

extern "C" void PassengerInteraction_EndInteractionFinalizeImpl(PassengerInteraction* self)
{
    PassengerInteraction_EndMountState(self);
    void** vtbl = self->vtbl;
    reinterpret_cast<void(*)(void*, uint8_t, uint8_t)>(vtbl[0x0a])(self, 1, 1);
}
}   // namespace ns_PassengerInteraction_EndInteractionFinalizeImpl

// @f4 0x1409c5e80  game/ai/PassengerInteraction.cpp:379
namespace ns_PassengerInteraction_SyncImpl {
struct NiRefObject
{
    virtual void Destroy(unsigned flags);
    virtual void DeleteThis();
    long m_uiRefCount;

    void Release()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESFileArray;
struct Actor
{
    void* vtable;
    TESFileArray* SourceFiles;
    void* baseObject;
    void* state;
    NiRefObject reference;
};

struct ScenePointer
{
    Actor* object;

    ScenePointer() : object(0) {}
    bool IsPresent() const { return object ? true : false; }

    void Release()
    {
        if (object)
            object->reference.Release();
    }
};

struct PassengerInteraction;
struct RequestPointer
{
    PassengerInteraction* request;
    explicit RequestPointer(PassengerInteraction* value);
    void Release(unsigned flags);
};

struct PassengerInteraction
{
    virtual void Destroy(unsigned flags);
    long uiRefCount;
    uint32_t state;
    void* subject;

    unsigned PassengerInteraction_SyncImpl();
};

RequestPointer::RequestPointer(PassengerInteraction* value) : request(value)
{
    if (request)
        _InterlockedIncrement(&request->uiRefCount);
}

void RequestPointer::Release(unsigned flags)
{
    PassengerInteraction* value = request;
    if (value && _InterlockedDecrement(&value->uiRefCount) == 0)
        value->Destroy(flags);
}

struct RequestQueue;
extern RequestQueue* BSTSingletonSDMBase_pinstanceS_ProcessLists;

void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(void** subject, ScenePointer* output);
bool RefrInteraction_GetTargetAsActor(PassengerInteraction* request, ScenePointer* output);
bool RefrInteraction_GetTargetHas3D(PassengerInteraction* request);
void ProcessLists_AddToSyncQueue(RequestQueue* queue, RequestPointer* request);
unsigned PassengerInteraction_SyncWithMount(PassengerInteraction* request, const ScenePointer* subject, const ScenePointer* target);

unsigned PassengerInteraction::PassengerInteraction_SyncImpl()
{
    unsigned result = 2;
    ScenePointer spactor;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&subject, &spactor);
    ScenePointer spmount;
    if (spactor.IsPresent())
    {
        if (RefrInteraction_GetTargetAsActor(this, &spmount))
        {
            if (!RefrInteraction_GetTargetHas3D(this))
            {
                RequestPointer queued(this);
                ProcessLists_AddToSyncQueue(BSTSingletonSDMBase_pinstanceS_ProcessLists, &queued);
                result = 1;
                queued.Release(result);
            }
            else
            {
                result = PassengerInteraction_SyncWithMount(this, &spactor, &spmount);
            }
        }
        spmount.Release();
        spactor.object->reference.Release();
    }
    return result;
}
}   // namespace ns_PassengerInteraction_SyncImpl

// @f4 0x1409c5f80  game/ai/PassengerInteraction.cpp:406
namespace ns_PassengerInteraction_DesyncImpl {
extern "C" void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(void* self, void** out);
extern "C" void TESObjectREFRSync_Remove(void* self);

struct PassengerInteraction {
    uint8_t unk00[0x10];
    uint8_t unk10[8];
    uint8_t bSynced;
};

extern "C" bool PassengerInteraction_DesyncImpl(PassengerInteraction* self, void** arg, bool abDeleting)
{
    void* result = nullptr;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(self->unk10, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        TESObjectREFRSync_Remove(ptr);
        if (abDeleting != 0) {
            self->bSynced = 0;
        }
        RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
        return true;
    }
    return false;
}
}   // namespace ns_PassengerInteraction_DesyncImpl

// @f4 0x1409c6010  game/ai/PassengerInteraction.cpp:425
namespace ns_PassengerInteraction_AssignInteractionImpl {
struct PassengerInteraction;
struct Object2;
struct Object3;
struct Object4;
struct NiRefObject;

struct PassengerInteraction
{
    uint8_t pad0[0x10];
    int hActor; // +0x10
    unsigned char m14; // +0x14
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x100];
    void* m100; // +0x100
};

struct Object4
{
    virtual void vf0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf5();
    virtual void vf6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void* AddChange(unsigned int);
    uint8_t pad8[0x18];
    unsigned char m20; // +0x20
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};


void* BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(void*, void*);
void* ExtraDataList_AddInteraction(void*, void*);
void* ExtraDataList_RemoveInteractionByRider(void*, void*);

void PassengerInteraction_AssignInteractionImpl(PassengerInteraction* apArg1, Object2* arspInteraction)
{
    Object3* sptarget;
    int tmp2;
    sptarget = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&apArg1->m14, &sptarget);
    void* value12 = sptarget;
    if (sptarget != 0)
    {
        Object4* value7;
        if (arspInteraction->m0 != 0)
        {
            void* value2 = sptarget;
            ExtraDataList_AddInteraction(sptarget->m100, arspInteraction);
            value7 = (Object4*)value2;
        }
        else
        {
            tmp2 = apArg1->hActor;
            void* value4 = sptarget;
            ExtraDataList_RemoveInteractionByRider(sptarget->m100, &tmp2);
            value7 = (Object4*)value4;
        }
        value7->AddChange(0x80000000);
        NiRefObject* sub = (NiRefObject*)&value7->m20;
        long result5 = _InterlockedExchangeAdd((long*)&sub->m_uiRefCount, -1);
        if (((result5 - 1) & 0x3ff) == 0)
        {
            sub->DeleteThis();
        }
        value12 = value7;
    }
}
}   // namespace ns_PassengerInteraction_AssignInteractionImpl

// @f4 0x1409c6510  game/ai/PassengerInteraction.cpp:517
namespace ns_PassengerInteraction_BeginMountState {
struct PassengerInteraction;
struct Object2;
struct Object3;
struct NiRefObject;
struct Object5;
struct Object6;

struct PassengerInteraction
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    void BeginMountState();
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x20];
    volatile uint8_t m20; // +0x20
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};

struct Object5
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object6
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
    ~Object6() {}
};


extern void* TESObjectREFR_pPlayerRefr;
void* BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(void*, void*);
void* Actor_GetCharController(void*);
Object2* Actor_QMovementControllerNPC(void*);
unsigned char RefrInteraction_GetTargetAsActor(void*, void*);
void* MovementControllerNPC_SetAIDriven(void*);
void* bhkCharacterController_SetNoSim(void*, unsigned char);

__forceinline void Help_1(Object6*& sub2)
{
    sub2->DeleteThis();
}

static __forceinline void Help_2(Object6*& sub2, unsigned __int64 value16)
{
    long result10 = _InterlockedDecrement((long*)&sub2->m_uiRefCount);
    if (((result10) & 0x3ff) == 0)
    {
        Help_1(sub2);
    }
    value16 = result10;
}

void PassengerInteraction::BeginMountState()
{
    union { Object3* tmp2; unsigned char pad_1[4]; };

    void* spactor;

    spactor = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&m10, &spactor);
    tmp2 = 0;

    void* value17 = spactor;
    unsigned __int64 value16 = (unsigned __int64)this;
    if (spactor != 0)
    {
        void* value2 = spactor;
        unsigned char result2 = RefrInteraction_GetTargetAsActor(this, &tmp2);
        if (0 != result2)
        {
            void* result3 = Actor_GetCharController(value2);
            if (result3 != 0)
            {
                bhkCharacterController_SetNoSim(result3, 1);
            }
            if (value2 != TESObjectREFR_pPlayerRefr)
            {
                if ((Actor_QMovementControllerNPC(value2))->m0 != 0)
                {
                    Object2* result6 = Actor_QMovementControllerNPC(value2);
                    MovementControllerNPC_SetAIDriven((&result6->m0)[0]);
                }
            }
        }
        Object5* __restrict value12 = (Object5*)value2;
        if (tmp2 != 0)
        {
            NiRefObject* sub = (NiRefObject*)&tmp2->m20;
            long result8 = _InterlockedDecrement((long*)&sub->m_uiRefCount);
            if (0 == ((result8) & 0x3ff))
            {
                sub->DeleteThis();
            }
            value12 = (Object5*)spactor;
        }
        Object6* sub2 = (Object6*)&value12->m20;
        Help_2(sub2, value16);
        value17 = value12;
    }
}
}   // namespace ns_PassengerInteraction_BeginMountState

// @f4 0x1409c6760  game/ai/AIProcess.h:1380
namespace ns_PassengerInteraction_lambda_bb07f7c4_operator_call {
class VisitedItem;

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t PassengerInteraction_lambda_bb07f7c4_operator_call(VisitedItem* const& item)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(item);
    return BSContainer::Continue;
}
}   // namespace ns_PassengerInteraction_lambda_bb07f7c4_operator_call

// @f4 0x1409c6790  game/ai/AIProcess.h:1395
namespace ns_PassengerInteraction_lambda_e3d09ba7_operator_call {
class VisitedItem;

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t PassengerInteraction_lambda_e3d09ba7_operator_call(VisitedItem* const& item)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(item);
    return BSContainer::Continue;
}
}   // namespace ns_PassengerInteraction_lambda_e3d09ba7_operator_call

// @f4 0x1409c67c0  game/ai/PassengerInteraction.cpp:80
namespace ns_PassengerInteraction_lambda_dbc67aaa_operator_call {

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




// src: RTTI (ActorState, the base sub-object of Actor at 128; its IMovementState base is folded in)
class ActorState
{
public:
    virtual ~ActorState();      // 00

    uint32_t uiFlags08;         // 08
    uint32_t uiFlags0C;         // 0c
};

// src: PC_PDB_2019 (Actor: its base sub-objects; none of its own members is used here)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
};

// src: PC_PDB_2019 (NiPointer<Actor>)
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

// src: PC_PDB_2019 (RefrInteraction, held by BSTSmartPointer<RefrInteraction,BSTSmartPointerIntrusiveRefCount>)
// src: reasoned name (the members: the reference count, then the actor handle at 10 that this callback looks up)
class RefrInteraction
{
public:
    virtual ~RefrInteraction();             // 00

    // src: reasoned name (the handle of the actor taking part in the interaction)
    BSPointerHandle<Actor> GetActorHandle() const { return hActor; }

    uint32_t uiRefCount;                    // 08
    uint32_t unk0C;                         // 0c
    BSPointerHandle<Actor> hActor;          // 10
};

// src: PC_PDB_2019 (BSTSmartPointer<RefrInteraction,BSTSmartPointerIntrusiveRefCount>: the pointer only)
template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return m_pObject; }

    T* m_pObject;               // 00
};

// src: PC_PDB_2019 (the closure of a lambda in Game/AI/PassengerInteraction.cpp: one flag captured by reference)
struct lambda_dbc67aaad4fa36487a8649231cc60bc6
{
    bool& bFound;

    BSContainer::ForEachResult operator()(const BSTSmartPointer<RefrInteraction>& arspInteraction) const;
};

// src: PC_PDB_2019 0x1409c67c0
BSContainer::ForEachResult lambda_dbc67aaad4fa36487a8649231cc60bc6::operator()(
    const BSTSmartPointer<RefrInteraction>& arspInteraction) const
{
    // Look up the actor of this interaction; the reference is dropped at the end.
    // Q14: the lookup goes through an inline helper that returns the pointer; filling a plain pointer here and
    // handing it to the holder zeroes the pointer before the handle is read instead of after.
    BSScopedHandleRef<Actor> spactor(LookupActorByHandle(arspInteraction->GetActorHandle()));
    // Once one actor has flag 0x40000 of its actor state set, the flag stays set.
    if (spactor)
        bFound = bFound || (spactor->uiFlags0C & 0x40000) != 0;
    // Go on with the next interaction.
    return BSContainer::kContinue;
}
}   // namespace ns_PassengerInteraction_lambda_dbc67aaa_operator_call

// @f4 0x1409c6930  game/ai/PassengerInteraction.cpp:114
namespace ns_PassengerInteraction_lambda_0511b069_operator_call {
extern void* TaskQueueInterface_pInstance;  // the target

void TaskQueueInterface_QueueNodeAttach(void* target, void* first, void* second, bool flag1, bool flag2);  // the call

// src: reasoned name (the first parameter is the unused owner). Forwards both arguments to 0x140d589f0 on the
// global target with true and false.
void PassengerInteraction_lambda_0511b069_operator_call(void* owner, void* apChild, void* apParent)
{
    TaskQueueInterface_QueueNodeAttach(TaskQueueInterface_pInstance, apChild, apParent, true, false);
}
}   // namespace ns_PassengerInteraction_lambda_0511b069_operator_call

// @f4 0x1409c6960  game/ai/PassengerInteraction.cpp:114
namespace ns_PassengerInteraction_lambda_0511b069_helper_func_cdecl {
class EventSource;
class EventSink;
class EventManager;

extern EventManager* TaskQueueInterface_pInstance;  // the manager singleton

void TaskQueueInterface_QueueNodeAttach(EventManager* manager, EventSource* source, EventSink* sink, bool add, bool flag);

// src: reasoned name. Registers the sink for the source with the manager (add = true, flag = false).
void PassengerInteraction_lambda_0511b069_helper_func_cdecl(EventSource* apChild, EventSink* apParent)
{
    TaskQueueInterface_QueueNodeAttach(TaskQueueInterface_pInstance, apChild, apParent, true, false);
}
}   // namespace ns_PassengerInteraction_lambda_0511b069_helper_func_cdecl

// @f4 0x1409c69c0  game/ai/PassengerInteraction.cpp:155
namespace ns_PassengerInteraction_lambda_e3bec4de_operator_call {
// addr: 0x1409c69c0
// src: reasoned from PC_PDB_2019 0x1409c69c0
// PassengerInteraction lambda operator()


extern "C" TESForm* TESForm_GetFormByEditorID_BSFixedString(const void* editorID);

struct NamedObject
{
    char pad00[0x10];
    void* editorID;
};

struct SmartPtr
{
    NamedObject* ptr;

    operator bool() const { return ptr != 0; }
    NamedObject* operator->() const { return ptr; }
};

struct Finder
{
    TESForm** form;
};

extern "C" void PassengerInteraction_ForEachPassengerInteraction_lambda_e11a9f20(void* list, Finder* finder);

struct Lambda
{
    TESForm** form;
    void* list;

    unsigned int PassengerInteraction_lambda_e3bec4de_operator_call(const SmartPtr& arspParent) const;
};

static inline TESForm* CastKeyword(TESForm* form)
{
    if (!form)
        return 0;
    return form->cFormType == 4 ? form : 0;
}

unsigned int Lambda::PassengerInteraction_lambda_e3bec4de_operator_call(const SmartPtr& arspParent) const
{
    unsigned int result = 1;
    TESForm* found = 0;
    if (arspParent)
        found = TESForm_GetFormByEditorID_BSFixedString(&arspParent->editorID);
    *form = CastKeyword(found);
    if (*form)
    {
        Finder finder;
        finder.form = form;
        PassengerInteraction_ForEachPassengerInteraction_lambda_e11a9f20(list, &finder);
        if (*form)
            result = 0;
    }
    return result;
}
}   // namespace ns_PassengerInteraction_lambda_e3bec4de_operator_call

// @f4 0x1409c6ab0  game/ai/PassengerInteraction.cpp:203
namespace ns_PassengerInteraction_lambda_6e953b57_operator_call {
// addr: 0x1409c6ab0
// src: reasoned from PC_PDB_2019 0x1409c6ab0
// PassengerInteraction lambda operator()


extern "C" TESForm* TESForm_GetFormByEditorID_BSFixedString(const void* editorID);

struct TESObjectREFR
{
    virtual ~TESObjectREFR();
    virtual bool HasKeyword(const TESForm* keyword, const void* instanceData) const;
};

struct Owner
{
    char pad00[0x50];
    TESObjectREFR keywords;
};

struct NamedObject
{
    char pad00[0x10];
    void* editorID;
};

struct SmartPtr
{
    NamedObject* ptr;

    NamedObject* operator->() const { return ptr; }
};

struct Lambda
{
    Owner* owner;
    TESForm** form;

    unsigned int PassengerInteraction_lambda_6e953b57_operator_call(const SmartPtr& arspParent) const;
};

unsigned int Lambda::PassengerInteraction_lambda_6e953b57_operator_call(const SmartPtr& arspParent) const
{
    unsigned int result = 1;
    TESForm* found = TESForm_GetFormByEditorID_BSFixedString(&arspParent->editorID);
    if (found && found->cFormType == 4 && owner->keywords.HasKeyword(found, 0))
    {
        *form = found;
        result = 0;
    }
    return result;
}
}   // namespace ns_PassengerInteraction_lambda_6e953b57_operator_call

// @f4 0x1409c6b80  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PassengerInteraction_lambda_a6634f76_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool PassengerInteraction_lambda_a6634f76_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_PassengerInteraction_lambda_a6634f76_operator_call

// @f4 0x1409c6c00  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PassengerInteraction_lambda_22b12115_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool PassengerInteraction_lambda_22b12115_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_PassengerInteraction_lambda_22b12115_operator_call

// @f4 0x1409c6c90  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PassengerInteraction_lambda_15bce9c7_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool PassengerInteraction_lambda_15bce9c7_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PassengerInteraction_lambda_15bce9c7_operator_call

// @f4 0x1409c6cb0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PassengerInteraction_lambda_15bce9c7_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool PassengerInteraction_lambda_15bce9c7_helper_func_cdecl(void* aHandle) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PassengerInteraction_lambda_15bce9c7_helper_func_cdecl

// @f4 0x1409c6d00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PassengerInteraction_lambda_d00479a0_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PassengerInteraction_lambda_d00479a0_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_PassengerInteraction_lambda_d00479a0_operator_call

// @f4 0x1409c6d50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PassengerInteraction_lambda_d00479a0_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PassengerInteraction_lambda_d00479a0_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_PassengerInteraction_lambda_d00479a0_helper_func_cdecl

// @f4 0x1409c6df0  game/ai/AIProcess.h:1441
namespace ns_PassengerInteraction_lambda_8a8c63dd_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int PassengerInteraction_lambda_8a8c63dd_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_PassengerInteraction_lambda_8a8c63dd_operator_call

// @f4 0x1409c6e30  game/ai/AIProcess.h:1453
namespace ns_PassengerInteraction_lambda_2e6bb836_operator_call {
class VisitedItem;

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item its holder points at to the handler and
// asks for the next.
uint32_t PassengerInteraction_lambda_2e6bb836_operator_call(VisitedItem* const* const& holder)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*holder);
    return BSContainer::Continue;
}
}   // namespace ns_PassengerInteraction_lambda_2e6bb836_operator_call

// @f4 0x1409c6e60  game/ai/PassengerInteraction.h:53
namespace ns_PassengerInteraction_lambda_6b1d99af_operator_call {
// src: reasoned (a reference-counted object: deleting destructor in slot 0, kind in slot 3, owner at 0x20)
struct Object
{
    virtual void    DeleteThis(uint32_t free); // slot 0
    virtual void    QueuedSync();
    virtual void    GetTargetActorHandle();
    virtual int32_t GetKind();                  // slot 3

    volatile long refCount; // 0x08
    uint8_t       unk0C[0x14];
    void*         owner;    // 0x20
};

// src: reasoned (a visitor clearing a watched owner)
struct Visitor
{
    int32_t PassengerInteraction_lambda_6b1d99af_operator_call(Object** object);

    void*** watched; // 0x00
};

// Clears the watched owner when a kind-1 object belongs to it; continues while the owner is still set. Releases
// the object reference it was given.
int32_t Visitor::PassengerInteraction_lambda_6b1d99af_operator_call(Object** aspInteraction)
{
    int32_t result = 1;
    if (*aspInteraction && (*aspInteraction)->GetKind() == 1 && *aspInteraction)
    {
        void*** w = watched;
        void** slot = *w;
        if ((*aspInteraction)->owner == *slot)
            *slot = NULL;
        result = **w != NULL;
    }
    Object* held = *aspInteraction;
    if (held && _InterlockedDecrement(&held->refCount) == 0)
        held->DeleteThis(1);
    return result;
}
}   // namespace ns_PassengerInteraction_lambda_6b1d99af_operator_call

// @f4 0x1409c6f00  game/ai/PassengerInteraction.h:53
struct Obj {
    long refCount;
    virtual void Destroy(int flag);
    virtual void v1();
    virtual void v2();
    virtual int GetState();
};

struct Inner {
    void** key;
    uint8_t* flag;
};

struct Context {
    Inner* inner;
};

struct Param {
    Obj* ptr;
};

int PassengerInteraction_lambda_e152ac11_operator_call(Context* ctx, Param* p)
{
    int result = 1;
    if (p->ptr) {
        if (p->ptr->GetState() == result) {
            Obj* o = p->ptr;
            if (o) {
                Inner* in = ctx->inner;
                if (*(void**)((uint8_t*)o + 0x20) == *in->key) {
                    *in->flag = 0;
                }
                result = (*in->flag != 0) ? 1 : 0;
            }
        }
    }
    Obj* r = p->ptr;
    if (r) {
        if (_InterlockedDecrement(&r->refCount) == 0) {
            r->Destroy(1);
        }
    }
    return result;
}

// @f4 0x1409c6fb0  game/ai/AIProcess.h:1441
namespace ns_PassengerInteraction_lambda_ed3fae27_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int PassengerInteraction_lambda_ed3fae27_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_PassengerInteraction_lambda_ed3fae27_operator_call

// @f4 0x1409c7020  bscore/BSCRC32.h:107
namespace ns_BSCRC32_CRC_RefrInteraction_INTERACT_METHOD_PassengerInteraction {
// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_2(Handle* handle, uint32_t id, int flags);

// The handle for the id.
uint32_t BSCRC32_CRC_RefrInteraction_INTERACT_METHOD_PassengerInteraction(const uint32_t* aData, int aInitialValue)
{
    Handle handle;
    BSCRC32_GenerateCRC_2(&handle, *aData, aInitialValue);
    return handle.value;
}
}   // namespace ns_BSCRC32_CRC_RefrInteraction_INTERACT_METHOD_PassengerInteraction

// @f4 0x1409c7040  bscore/BSCRC32.h:88
namespace ns_BSCRC32_CRC_RefrInteraction_INTERACT_METHOD_BSIntToType {
void BSCRC32_GenerateCRC_2(int* apOut, int aiA, int aiB);

int BSCRC32_CRC_RefrInteraction_INTERACT_METHOD_BSIntToType(int* aData, int aInitialValue, void* apUnused)
{
	int uiCRC;
	BSCRC32_GenerateCRC_2(&uiCRC, *aData, aInitialValue);
	return uiCRC;
}
}   // namespace ns_BSCRC32_CRC_RefrInteraction_INTERACT_METHOD_BSIntToType

// @f4 0x1409c7060  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_6b1d99af {
class BGSKeyword;

// src: PC_PDB_2019
namespace BSContainer {
enum ForEachResult {
    kStop,
    kContinue
};
}

// src: RTTI. The method distinguishes passenger interactions.
class RefrInteraction {
public:
    enum INTERACT_METHOD {
        kPassenger = 1
    };

    virtual ~RefrInteraction();
    virtual void BeginInteractionFinalizeImpl();
    virtual void EndInteractionFinalizeImpl();
    virtual INTERACT_METHOD GetInteractionMethod() const throw(); // Q14: The method query has no exception cleanup.

    long refCount;
    uint32_t actorHandle;
    uint32_t targetHandle;
    uint64_t interactionState;
    const BGSKeyword* seatKeyword;
};

// src: PC_PDB_2019. The intrusive policy owns a reference to each non-null object.
struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCountPolicy>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other) throw() : object(other.object)
    {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }

    ~BSTSmartPointer() throw()
    {
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            delete object;
        }
    }

    T* get() const { return object; }

private:
    T* object;
};

// src: Reasoned name for the captured seat search state.
struct SeatSearch {
    const BGSKeyword*& availableSeat;
};

// src: Reasoned name for the seat-availability predicate.
struct FindOccupiedSeat {
    SeatSearch& search;

    BSContainer::ForEachResult operator()(
        BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount> interaction) const throw()
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        if (interaction.get() &&
            interaction.get()->GetInteractionMethod() == RefrInteraction::kPassenger) {
            SeatSearch& seatSearch = search;
            if (interaction.get()->seatKeyword == seatSearch.availableSeat) {
                seatSearch.availableSeat = nullptr;
            }
            result = seatSearch.availableSeat ? BSContainer::kContinue : BSContainer::kStop;
        }
        return result;
    }
};

// src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class Iterator {
    public:
        explicit Iterator(T* item) : item(item) {}
        T& operator*() const { return *item; }
        void operator++() { ++item; }
        bool operator!=(const Iterator& other) const { return item != other.item; }

    private:
        T* item;
    };

    Iterator begin()
    {
        T* first = nullptr;
        if (this->size) {
            first = static_cast<T*>(this->data);
        }
        return Iterator(first);
    }

    Iterator end()
    {
        T* last;
        if (!this->size) {
            last = nullptr;
        } else {
            last = static_cast<T*>(this->data) + this->size;
        }
        return Iterator(last);
    }

    template <class Functor>
    BSContainer::ForEachResult ForEach(const Functor& functor);
};

typedef BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount> InteractionPointer;
typedef BSTArray<InteractionPointer, BSTArrayHeapAllocator> InteractionArray;

// src: PC_PDB_2019 0x1409c7060
template <>
template <>
BSContainer::ForEachResult InteractionArray::ForEach(const FindOccupiedSeat& functor)
{
    auto&& current = begin(); // Q14: Traverse with the iterator returned by begin().
    const Iterator finish = end();

    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (; current != finish; ++current) {
        result = functor(*current);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_6b1d99af

// @f4 0x1409c7150  shared/extradata/ExtraDataObjects.h:3379
namespace ns_ExtraInteraction_ForEach_lambda_6b1d99af {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

extern BSSpinLock ExtraInteraction_Lock;  // the lock these calls share

// src: reasoned name. The object whose part at +0x18 is worked on under the lock.
struct ExtraInteraction {
    char unk00[0x18];
    char part[8];  // 18
    void ForEach(void* argument);
};

void BSTArray_ForEach_lambda_6b1d99af(void* part, void* argument) throw();  // the work done under the lock

// src: reasoned name (one instance of a template). Runs 0x1409c7060 on the part at +0x18 with the argument while
// holding the shared lock.
void ExtraInteraction::ForEach(void* arFunctor)
{
    BSAutoSpinLock locker(&ExtraInteraction_Lock);
    BSTArray_ForEach_lambda_6b1d99af(part, arFunctor);
}
}   // namespace ns_ExtraInteraction_ForEach_lambda_6b1d99af

// @f4 0x1409c71c0  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_6e953b57 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const;
};



enum
{
    FORM_TYPE_KEYWORD = 4,   // 'KYWD'
};


// src: PC_PDB_2019 (IKeywordFormBase)
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData = 0) const;   // slot 1 (+0x8)
};

// The object whose keywords the lambda checks (its keyword form base at 0x50).  src: offsets this function reads
struct KeywordObject
{
    char cData[0x50];
    IKeywordFormBase kKeywords;
};

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>, 8 bytes)
template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

// src: PC_PDB_2019 (BSConnectPoint::Parent: its parent name at 0x10)
namespace BSConnectPoint
{
    class Parent
    {
    public:
        char cData[0x10];
        BSFixedString strParentName;
    };
}

// The lambda in PassengerInteraction.cpp that finds the first connect point named after a keyword the object has.
class lambda_6e953b5790a9acb8a8e0d6d11270f64e
{
public:
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BSConnectPoint::Parent>& aspParent) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        TESForm* pForm = TESForm::GetFormByEditorID(aspParent->strParentName);
        if (pForm && pForm->cFormType == FORM_TYPE_KEYWORD)
        {
            BGSKeyword* pKeyword = static_cast<BGSKeyword*>(pForm);
            if (pObject->kKeywords.HasKeyword(pKeyword))
            {
                rpKeyword = pKeyword;
                eResult = BSContainer::Stop;
            }
        }
        return eResult;
    }

    KeywordObject* pObject;
    BGSKeyword*& rpKeyword;
};

// Visits the elements until the functor stops.
// src: PC_PDB_2019 0x1409c71c0
template <class T>
template <class F>
BSContainer::ForEachResult BSTArray<T>::ForEach(const F& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::Continue)
            break;
    }
    return eResult;
}

template BSContainer::ForEachResult BSTArray<BSTSmartPointer<BSConnectPoint::Parent> >::ForEach<lambda_6e953b5790a9acb8a8e0d6d11270f64e>(
    const lambda_6e953b5790a9acb8a8e0d6d11270f64e& functor) const;
}   // namespace ns_BSTArray_ForEach_lambda_6e953b57

// @f4 0x1409c72a0  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_dbc67aaa {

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




// src: RTTI (ActorState, the base sub-object of Actor at 128; its IMovementState base is folded in)
class ActorState
{
public:
    virtual ~ActorState();      // 00

    uint32_t uiFlags08;         // 08
    uint32_t uiFlags0C;         // 0c
};

// src: PC_PDB_2019 (Actor: its base sub-objects; none of its own members is used here)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
};

// src: PC_PDB_2019 (NiPointer<Actor>)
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

// src: PC_PDB_2019 (RefrInteraction, held by BSTSmartPointer<RefrInteraction,BSTSmartPointerIntrusiveRefCount>)
// src: reasoned name (the members: the reference count, then the actor handle at 10 that this callback looks up)
class RefrInteraction
{
public:
    virtual ~RefrInteraction();             // 00

    // src: reasoned name (the handle of the actor taking part in the interaction)
    BSPointerHandle<Actor> GetActorHandle() const { return hActor; }

    uint32_t uiRefCount;                    // 08
    uint32_t unk0C;                         // 0c
    BSPointerHandle<Actor> hActor;          // 10
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount, the reference policy of BSTSmartPointer)
class BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<RefrInteraction,BSTSmartPointerIntrusiveRefCount>: the pointer only)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return m_pObject; }

    T* m_pObject;               // 00
};

// src: PC_PDB_2019 (the closure of a lambda in Game/AI/PassengerInteraction.cpp: one flag captured by reference)
struct lambda_dbc67aaad4fa36487a8649231cc60bc6
{
    bool& bFound;

    // Notes whether the actor of an interaction has flag 0x40000 of its actor state set.
    BSContainer::ForEachResult operator()(const BSTSmartPointer<RefrInteraction>& arspInteraction) const
    {
        // Look up the actor of this interaction; the reference is dropped at the end.
        // Q14: the interaction pointer is fetched into a local first; reading the handle straight through the
        // smart pointer reads it before the pointer is zeroed instead of after.
        RefrInteraction* pInteraction = arspInteraction.operator->();
        BSScopedHandleRef<Actor> spactor(LookupActorByHandle(pInteraction->GetActorHandle()));
        // Once one actor has the flag, it stays set.
        if (spactor)
            bFound = bFound || (spactor->uiFlags0C & 0x40000) != 0;
        // Go on with the next interaction.
        return BSContainer::kContinue;
    }
};


// src: PC_PDB_2019 (BSTArray<T,Allocator>: the allocator at 0, BSTArrayBase with the count at 10)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    // src: reasoned name (the first element, or no element when the array is empty)
    iterator begin()
    {
        return iterator(size == 0 ? 0 : static_cast<T*>(this->data));
    }

    // src: reasoned name (one past the last element, or no element when the array is empty)
    iterator end()
    {
        return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size);
    }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor);
};

// Hands every element to the functor in order and stops early when the functor asks to.
// src: PC_PDB_2019 0x1409c72a0
template <>
template <>
BSContainer::ForEachResult
BSTArray<BSTSmartPointer<RefrInteraction>, BSTArrayHeapAllocator>::ForEach<lambda_dbc67aaad4fa36487a8649231cc60bc6>(
    const lambda_dbc67aaad4fa36487a8649231cc60bc6& functor)
{
    iterator it = begin();
    iterator itEnd = end();
    for (; it != itEnd; ++it)
    {
        // Q14: the element is reached through a const reference to the iterator; dereferencing the iterator
        // directly keeps it in a register, where the game keeps it on the stack and reloads it after the release.
        const iterator& itCurrent = it;
        if (functor(*itCurrent) == BSContainer::kStop)
            return BSContainer::kStop;
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BSTArray_ForEach_lambda_dbc67aaa

// @f4 0x1409c7370  shared/extradata/ExtraDataObjects.h:3379
namespace ns_ExtraInteraction_ForEach_lambda_dbc67aaa {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

extern BSSpinLock ExtraInteraction_Lock;  // the lock these calls share

// src: reasoned name. The object whose part at +0x18 is worked on under the lock.
struct ExtraInteraction {
    char unk00[0x18];
    char part[8];  // 18
    void ForEach(void* argument);
};

void BSTArray_ForEach_lambda_dbc67aaa(void* part, void* argument) throw();  // the work done under the lock

// src: reasoned name (one instance of a template). Runs 0x1409c72a0 on the part at +0x18 with the argument while
// holding the shared lock.
void ExtraInteraction::ForEach(void* arFunctor)
{
    BSAutoSpinLock locker(&ExtraInteraction_Lock);
    BSTArray_ForEach_lambda_dbc67aaa(part, arFunctor);
}
}   // namespace ns_ExtraInteraction_ForEach_lambda_dbc67aaa

// @f4 0x1409c73e0  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_e152ac11 {
// src: PC_PDB_2019 0x1409c73e0
// BSTArray<BSTSmartPointer<RefrInteraction>, BSTArrayHeapAllocator>::ForEach<lambda> (Game/AI/PassengerInteraction.cpp):
// walks the reference interactions; a passenger interaction whose target is the searched reference clears the caller's
// "keep looking" flag, which stops the walk. The lambda's own name cannot be spelled in source, so the instance is
// written as a plain member under its placeholder name.


// src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (RefrInteraction, reduced: intrusive count at +0x08, target at +0x20)
class RefrInteraction
{
public:
    enum Type
    {
        kPassenger = 1
    };

    virtual ~RefrInteraction();
    virtual void QueuedSync();
    virtual void GetTargetActorHandle();
    virtual Type GetType() const;      // 18

    volatile long uiRefCount;          // 08
    char unk0C[0x20 - 0x0C];
    TESObjectREFR* pTarget;            // 20
};

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& arOther) : pObject(arOther.pObject)
    {
        if (pObject)
            _InterlockedIncrement(&pObject->uiRefCount);
    }
    ~BSTSmartPointer()
    {
        if (pObject) {
            if (_InterlockedDecrement(&pObject->uiRefCount) == 0)
                delete pObject;
        }
    }

    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

// The search state the lambda works on (captured through the enclosing functor).
struct PassengerSearch
{
    TESObjectREFR* const& rpTarget;
    bool& rbKeepLooking;
};

// The lambda: captures the search by pointer.
struct PassengerInteractionFunctor
{
    __forceinline BSContainer::ForEachResult operator()(BSTSmartPointer<RefrInteraction> spInteraction) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        if (spInteraction) {
            if (spInteraction->GetType() == RefrInteraction::kPassenger) {
                PassengerSearch& rSearch = *pSearch;
                if (spInteraction->pTarget == rSearch.rpTarget)
                    rSearch.rbKeepLooking = false;
                result = rSearch.rbKeepLooking ? BSContainer::kContinue : BSContainer::kStop;
            }
        }
        return result;
    }

    PassengerSearch* pSearch;
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apItem) : pItem(apItem) {}
        iterator(const iterator& arOther) : pItem(arOther.pItem) {}
        T& operator*() const { return *pItem; }
        iterator& operator++() { ++pItem; return *this; }

        T* pItem;
    };

    iterator begin() const { return iterator(!this->size ? 0 : (T*)this->data); }
    iterator end() const { return iterator(!this->size ? 0 : (T*)this->data + this->size); }

    template <class F>
    __forceinline BSContainer::ForEachResult ForEachIn(iterator aIt, const F& functor) const
    {
        T* aEnd = end().pItem;
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (; aIt.pItem != aEnd; ++aIt) {
            result = functor(*aIt);
            if (result != BSContainer::kContinue)
                break;
        }
        return result;
    }

    BSContainer::ForEachResult BSTArray_ForEach_lambda_e152ac11(const PassengerInteractionFunctor& functor) const throw()
    {
        return ForEachIn(begin(), functor);
    }
};

template BSContainer::ForEachResult BSTArray<BSTSmartPointer<RefrInteraction>, BSTArrayHeapAllocator>::BSTArray_ForEach_lambda_e152ac11(const PassengerInteractionFunctor&) const throw();
}   // namespace ns_BSTArray_ForEach_lambda_e152ac11

// @f4 0x1409c74d0  shared/extradata/ExtraDataObjects.h:3379
namespace ns_ExtraInteraction_ForEach_lambda_e152ac11 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

extern BSSpinLock ExtraInteraction_Lock;  // the lock these calls share

// src: reasoned name. The object whose part at +0x18 is worked on under the lock.
struct ExtraInteraction {
    char unk00[0x18];
    char part[8];  // 18
    void ForEach(void* argument);
};

void BSTArray_ForEach_lambda_e152ac11(void* part, void* argument) throw();  // the work done under the lock

// src: reasoned name (one instance of a template). Runs 0x1409c73e0 on the part at +0x18 with the argument while
// holding the shared lock.
void ExtraInteraction::ForEach(void* arFunctor)
{
    BSAutoSpinLock locker(&ExtraInteraction_Lock);
    BSTArray_ForEach_lambda_e152ac11(part, arFunctor);
}
}   // namespace ns_ExtraInteraction_ForEach_lambda_e152ac11

// @f4 0x1409c76b0  game/ai/PassengerInteraction.h:46
namespace ns_PassengerInteraction_ForEachPassengerInteraction_lambda_1b8b37b0 {
struct VisitContext;
struct ExtraEntry;

struct ReadLock
{
    uint32_t ownerThread;
    uint32_t state;
};

struct ExtraEntryArray
{
    ExtraEntry** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

struct ExtraDataList
{
    void* firstEntry;
    BSExtraData* lastEntry;
    const uint8_t* presenceBits;
};

struct ExtraData
{
    void* vtable;
    ExtraDataList records;

    ReadLock lock;
};

struct ExtraArrayRecord
{
    void* vtable;
    void* next;
    uint8_t type;
    uint32_t flags;

    ExtraEntryArray entries;
};

struct TESObjectREFR
{
    ExtraData* GetExtraData()
    {
        const size_t extraDataOffset = 0x100;
        return *reinterpret_cast<ExtraData**>(reinterpret_cast<char*>(this) + extraDataOffset);
    }
};

struct SpinLock
{
    long ownerThread;
    long lockCount;

    void Unlock()
    {
        long count = lockCount;
        long remaining = count - 1;
        if (remaining == 0)
        {
            ownerThread = remaining;
            _mm_mfence();
            _InterlockedCompareExchange(&lockCount, remaining, count);
        }
        else
        {
            _InterlockedDecrement(&lockCount);
        }
    }
};

struct ExtraArrayVisitor
{
    VisitContext* context;
};

extern SpinLock ExtraInteraction_Lock;

void BSReadWriteLock_LockForRead(ReadLock* lock);
void BSReadWriteLock_UnlockRead(ReadLock* lock);
struct ReadAccess
{
    ReadLock* lock;

    void Enter(ReadLock* source)
    {
        lock = source;
        BSReadWriteLock_LockForRead(lock);
    }

    void Leave()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

ExtraArrayRecord* BaseExtraList_GetExtraData(ExtraDataList* records, uint8_t type);
void BSSpinLock_Lock(SpinLock* lock, uint32_t delay);
void BSTArray_ForEach_lambda_e152ac11(ExtraEntryArray* entries, const ExtraArrayVisitor& visitor);

void PassengerInteraction_ForEachPassengerInteraction_lambda_1b8b37b0(TESObjectREFR* reference, VisitContext* arFunctor)
{
    ExtraData* extra = reference->GetExtraData();
    ReadAccess access;
    access.Enter(&extra->lock);
    ExtraArrayRecord* record = BaseExtraList_GetExtraData(&extra->records, 0xa9);
    access.Leave();

    if (record)
    {
        ExtraArrayVisitor visitor = {arFunctor};
        BSSpinLock_Lock(&ExtraInteraction_Lock, 0);
        BSTArray_ForEach_lambda_e152ac11(&record->entries, visitor);
        ExtraInteraction_Lock.Unlock();
    }
}
}   // namespace ns_PassengerInteraction_ForEachPassengerInteraction_lambda_1b8b37b0

// @f4 0x1409c7810  bscore/BSTScatterTable.h:962
typedef void (*VisitFn)(void* key, void* val);

void BSTScatterTableBase_KillTable_RefrInteraction(void* self, VisitFn fn, bool resetCount)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* entries = *reinterpret_cast<uint8_t**>(base + 0xd8);
    if (entries != nullptr) {
        uint32_t cap = *reinterpret_cast<uint32_t*>(base + 0x4);
        while (cap != 0) {
            --cap;
            if (*reinterpret_cast<void**>(entries + 0x10) != nullptr) {
                fn(entries, entries + 0x8);
                *reinterpret_cast<void**>(entries + 0x10) = nullptr;
            }
            entries += 0x18;
        }
        if (resetCount) {
            *reinterpret_cast<uint32_t*>(base + 0x4) = 0;
            *reinterpret_cast<void**>(base + 0xd8) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(base + 0x4) = 0;
    }
    uint32_t cap = *reinterpret_cast<uint32_t*>(base + 0x4);
    *reinterpret_cast<uint32_t*>(base + 0x8) = cap;
    *reinterpret_cast<uint32_t*>(base + 0xc) = cap;
}

// @f4 0x1409c78a0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_PassengerInteraction {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_RefrInteraction(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_PassengerInteraction(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const uintptr_t* aValue)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, aKey, aValue);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, aKey);
            if (found) {
                found->value = *aValue;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_RefrInteraction(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, aKey, aValue);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_PassengerInteraction

// @f4 0x1409c7a10  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_PassengerInteraction {
extern "C" void BSCRC32_GenerateCRC_2(void* out, uint32_t value, uint32_t zero);
extern "C" bool BSTScatterTableKernel_SetAt_PassengerInteraction(void* self, void* a, uint32_t b, void* c, void* d, void* e);
extern "C" void BSTScatterTableBase_Rehash_RefrInteraction(void* self);

extern "C" void BSTScatterTableBase_SetAtImpl_PassengerInteraction(void* self, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    uint32_t local;
    BSCRC32_GenerateCRC_2(&local, *aKey, 0);
    uint32_t r14d = local;
    void* rdx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0xd8);
    if (!BSTScatterTableKernel_SetAt_PassengerInteraction(self, rdx, r14d, aKey, aValue, arPreviousValue)) {
        do {
            BSTScatterTableBase_Rehash_RefrInteraction(self);
            rdx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0xd8);
        } while (!BSTScatterTableKernel_SetAt_PassengerInteraction(self, rdx, r14d, aKey, aValue, arPreviousValue));
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_PassengerInteraction

// @f4 0x1409c7ab0  bsmain/bsnodevisitation.h:92
namespace ns_BSVisit_TraverseScenegraphNodes_lambda_1f95e83f {
// BSVisit_TraverseScenegraphNodes_lambda_1f95e83f: walks a scene graph depth first. Each node is handed to PassengerInteraction_lambda_1f95e83f_operator_call with the visitor; its result 0
// goes on, 1 stops the whole walk and 2 skips the node's children. Objects that are not nodes are passed over.
// NiObject's slots follow CommonLibF4 NiObject.h (overloads declared in reverse); NiNode and its child array are
// private stand-ins with CommonLibF4's field names (NiNode.h, NiTArray.h); the visitor is opaque.

class NiRTTI;
class NiNode;

class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

class NiAVObject : public NiObject
{
};

struct NiTObjectArray
{
    uint8_t unknown000[0x8];
    NiAVObject** _data;
    uint8_t unknown010[0x2];
    uint16_t _freeIdx;
};

class NiNode : public NiAVObject
{
public:
    uint8_t unknown008[0x118];
    NiTObjectArray children;
};


uint32_t PassengerInteraction_lambda_1f95e83f_operator_call(Visitor* visitor, NiNode* node);

uint32_t BSVisit_TraverseScenegraphNodes_lambda_1f95e83f(NiAVObject* ap3D, Visitor* visitor)
{
    uint32_t result = 0;
    if (ap3D)
    {
        NiNode* node = ap3D->IsNode();
        if (node)
        {
            result = PassengerInteraction_lambda_1f95e83f_operator_call(visitor, node);
            if (result == 2)
            {
                result = 0;
            }
            else
            {
                uint32_t count = node->children._freeIdx;
                for (uint32_t i = 0; i < count && result != 1; ++i)
                {
                    NiAVObject* child = node->children._data[i];
                    if (child)
                        result = BSVisit_TraverseScenegraphNodes_lambda_1f95e83f(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNodes_lambda_1f95e83f

// @f4 0x1409c7b70  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_PassengerInteraction {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const AutoRegisterFactory_vftable_PassengerInteraction[];
extern const void* const AutoRegisterCreator_vftable_PassengerInteraction[];

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_RefrInteraction();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl_PassengerInteraction_2(void* factories, const FixedString& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct LocalAutoRegisterCreator {
    const void* const* vftable;

    LocalAutoRegisterCreator* AutoRegisterCreator_ctor_PassengerInteraction(const FixedString& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
LocalAutoRegisterCreator* LocalAutoRegisterCreator::AutoRegisterCreator_ctor_PassengerInteraction(const FixedString& arIdentifier)
{
    vftable = AutoRegisterFactory_vftable_PassengerInteraction;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_PassengerInteraction_2(BSTSingletonImplicit_QInstance_RefrInteraction()->factories, arIdentifier, self);
    vftable = AutoRegisterCreator_vftable_PassengerInteraction;
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_PassengerInteraction

// @f4 0x1409c7bc0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_PassengerInteraction {
// vftable (src: RTTI): the AutoRegisterFactory.
extern const void* const AutoRegisterFactory_vftable_PassengerInteraction[];

struct Key {
    const void* data;
};

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map key -> creator)
};
// The factory manager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_RefrInteraction();
// Register a creator under a key.
void BSTScatterTableBase_SetAtImpl_PassengerInteraction_2(void* factories, const Key& key, void* const& creator);

// Stand-in for the AutoRegisterFactory.
struct LocalAutoRegisterFactory {
    const void* const* vftable;

    LocalAutoRegisterFactory* AutoRegisterFactory_ctor_PassengerInteraction(const Key& key);
};

// src: RTTI - AutoRegisterFactory constructor: register this factory under `key`.
LocalAutoRegisterFactory* LocalAutoRegisterFactory::AutoRegisterFactory_ctor_PassengerInteraction(const Key& aIdentifier)
{
    vftable = AutoRegisterFactory_vftable_PassengerInteraction;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_PassengerInteraction_2(BSTSingletonImplicit_QInstance_RefrInteraction()->factories, aIdentifier, self);
    return this;
}
}   // namespace ns_AutoRegisterFactory_ctor_PassengerInteraction

// @f4 0x1409c7df0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_RefrInteraction {
// One 0x18-byte record of the owner's table.
struct Record {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

// Owner layout as used here.
struct Owner {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint8_t unk_10[0xc8];
    Record* records;
};

extern void BSTScatterTableKernel_NoOpFunctor_RefrInteraction(Record* record, uint64_t* payload);

// Releases each record that holds a pointer, then empties the table.
void BSTScatterTableBase_dtor_RefrInteraction(Owner* owner) {
    Record* records = owner->records;
    if (records != 0) {
        uint32_t remaining = owner->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (records->field_10 != 0) {
                    BSTScatterTableKernel_NoOpFunctor_RefrInteraction(records, &records->field_08);
                    records->field_10 = 0;
                }
                ++records;
            } while (remaining != 0);
        }
        owner->count = 0;
        owner->field_08 = 0;
        owner->records = 0;
    } else {
        owner->count = 0;
        owner->field_08 = 0;
    }
    owner->field_0c = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_RefrInteraction

// @f4 0x1409c7f30
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_PassengerInteraction {
class RefrInteraction;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t options);

inline void ReleaseMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

// Destroys the creator and releases its storage when requested.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}

    IBSTCreator* AutoRegisterCreator_scalar_deleting_dtor_PassengerInteraction(uint8_t deleteFlags)
    {
        this->IBSTCreator::~IBSTCreator();
        if (deleteFlags & 1)
        {
            ReleaseMemory(this);
        }
        return this;
    }
};

template class IBSTCreator<RefrInteraction>;
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_PassengerInteraction

// @f4 0x1409c7f80
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_PassengerInteraction {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class RefrInteraction;

// src: RTTI (IBSTCreator<RefrInteraction>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_PassengerInteraction(unsigned int flags);
};

template <>
void* IBSTCreator<RefrInteraction>::AutoRegisterFactory_scalar_deleting_dtor_PassengerInteraction(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_PassengerInteraction

// @f4 0x1409c7fd0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_PassengerInteraction {
class RefrInteraction;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<PassengerInteraction, RefrInteraction>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<RefrInteraction>* BSTDerivedCreator_PassengerInteraction_ScalarDeletingDestructor(IBSTCreator<RefrInteraction>* creator, uint32_t flags)
{
    creator->IBSTCreator<RefrInteraction>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_PassengerInteraction

// @f4 0x1409c8020
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_RefrInteraction {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_dtor_RefrInteraction(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_RefrInteraction

// @f4 0x1409c8070
namespace ns_IBSTCreator_RefrInteraction_scalar_deleting_dtor {
class RefrInteraction;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI (IBSTCreator<RefrInteraction> vtable slot 0, the scalar deleting destructor)
IBSTCreator<RefrInteraction>* IBSTCreator_RefrInteraction_ScalarDeletingDestructor(IBSTCreator<RefrInteraction>* creator, uint32_t flags)
{
    creator->IBSTCreator<RefrInteraction>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_IBSTCreator_RefrInteraction_scalar_deleting_dtor

// @f4 0x1409c80c0
namespace ns_PassengerInteraction_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void RefrInteraction_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* PassengerInteraction_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    RefrInteraction_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_PassengerInteraction_scalar_deleting_dtor

// @f4 0x1409c8160  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_PassengerInteraction_RefrInteraction_Create {
struct Result1;

struct Result1
{
	void** pVtable;
	char pad08[0x18];
	unsigned __int64 u20;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* PassengerInteraction_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void RefrInteraction_ctor(Result1*);

Result1* BSTDerivedCreator_PassengerInteraction_RefrInteraction_Create()
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	Result1* r1 = static_cast<Result1*>(MemoryManager_Instance_cbuffer.Allocate(0x28, 0, false));
	if (r1)
	{
	RefrInteraction_ctor(r1);
	r1->u20 = 0;
	r1->pVtable = PassengerInteraction_vftable;
	return r1;
	}
	return r1;
}
}   // namespace ns_BSTDerivedCreator_PassengerInteraction_RefrInteraction_Create

// @f4 0x1409c81e0  bssystem/bstcreatefactory.h:111
// src: reasoned name (one instance of a deleter functor template). Deletes the object, if any.
struct ObjectDeleter {
    void BSTDerivedCreator_PassengerInteraction_RefrInteraction_Destroy(DeletableObject* object) const;
};

void ObjectDeleter::BSTDerivedCreator_PassengerInteraction_RefrInteraction_Destroy(DeletableObject* object) const
{
    delete object;
}

// @f4 0x1409c8200  bscore/BSTScatterTable.h:211
void BSTScatterTableKernel_DestructEntry_RefrInteraction(void* rcx)
{
    *(void**)((char*)rcx + 0x10) = nullptr;
}

// @f4 0x1409c8210  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_RefrInteraction {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* BSTScatterTableKernel_GetNewEntry_RefrInteraction(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::BSTScatterTableKernel_GetNewEntry_RefrInteraction(BSFixedStringIBSTCreatorIProcedureEntry* apTable)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_RefrInteraction

// @f4 0x1409c8280  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_RefrInteraction_INTERACT_METHOD_Hash {
void BSCRC32_GenerateCRC_2(int* apOut, int aiA, int aiB);

int BSTScatterTableDefaultHashPolicy_RefrInteraction_INTERACT_METHOD_Hash(void* apThis, int* aKey)
{
	int iResult;
	BSCRC32_GenerateCRC_2(&iResult, *aKey, 0);
	return iResult;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_RefrInteraction_INTERACT_METHOD_Hash

// @f4 0x1409c82f0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_RefrInteraction {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_RefrInteraction()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_RefrInteraction

// @f4 0x1409c8300  bscore/bstsingleton.h:412
namespace ns_BSTSingletonImplicit_QInstance_RefrInteraction {
// src: PC_PDB_2019 0x1409c8300
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<RefrInteraction>,64,BSTSingletonImplicit> >::QInstance

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class RefrInteraction { public: enum INTERACT_METHOD : int; };

// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char BSTScatterTableKernel_deadbeef_RefrInteraction;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&BSTScatterTableKernel_deadbeef_RefrInteraction), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[(N<=8?8:N<=16?16:N<=32?32:N<=64?64:N<=128?128:N<=256?256:N<=512?512:1024)];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<RefrInteraction::INTERACT_METHOD, IBSTCreator<RefrInteraction>, 2, BSTSingletonImplicit> FactoryInstance;

extern unsigned int BSTSingletonImplicit_initBarrier_RefrInteraction;
extern uint32_t BSTSingletonImplicit_local_static_guard_RefrInteraction;
extern FactoryInstance BSTSingletonImplicit_instance_RefrInteraction;
void atexit_BSTSingletonImplicit_instance_RefrInteraction();

template <>
FactoryInstance& BSTSingletonImplicit<FactoryInstance>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = BSTSingletonImplicit_initBarrier_RefrInteraction;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&BSTSingletonImplicit_initBarrier_RefrInteraction, 1, 0);
        if (uiBarrier == 1)
        {
            SpinCounter spin = { 0 };
            do
            {
                if (spin.uiCount < 10000)
                {
                    ++spin.uiCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uiBarrier = BSTSingletonImplicit_initBarrier_RefrInteraction;
            } while (uiBarrier == 1);
        }
    }

    if (!(BSTSingletonImplicit_local_static_guard_RefrInteraction & 1))
    {
        BSTSingletonImplicit_local_static_guard_RefrInteraction |= 1;
        new (&BSTSingletonImplicit_instance_RefrInteraction) FactoryInstance;
        atexit(atexit_BSTSingletonImplicit_instance_RefrInteraction);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_RefrInteraction = 2;
    }
    return BSTSingletonImplicit_instance_RefrInteraction;
}
}   // namespace ns_BSTSingletonImplicit_QInstance_RefrInteraction

// @f4 0x1409c8440  bssystem/bstfactory.h:100
class EntryKey;
class EntryValue;

// src: reasoned name. A table at +8 that stores values under keys.
class EntryTable {
public:
    void BSTScatterTableBase_SetAtImpl_PassengerInteraction_2(EntryKey* key, EntryValue** value);  // stores the value (taken by address)
};

// src: reasoned name. An owner with its table at +8.
class EntryTableOwner {
public:
    bool BSTFactoryManager_RegisterFactory_RefrInteraction(EntryKey* key, EntryValue* value);

    void* unk00;       // 00
    EntryTable table;  // 08
};

// Stores the value under the key; always succeeds.
bool EntryTableOwner::BSTFactoryManager_RegisterFactory_RefrInteraction(EntryKey* key, EntryValue* value)
{
    table.BSTScatterTableBase_SetAtImpl_PassengerInteraction_2(key, &value);
    return true;
}

// @f4 0x1409c8460  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_RefrInteraction {
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
extern void BSTScatterTableKernel_SetAt_PassengerInteraction_2(void* table, void* entries, uint32_t hash, void* entry);

void BSTScatterTableBase_Rehash_RefrInteraction(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t oldCap = *reinterpret_cast<uint32_t*>(base + 0x4);
    uint8_t* oldEntries = *reinterpret_cast<uint8_t**>(base + 0xd8);
    uint32_t newCap = (oldCap != 0) ? (oldCap * 2) : 0x8;
    uint8_t* newEntries = base + 0x18;
    *reinterpret_cast<uint32_t*>(base + 0x4) = newCap;
    *reinterpret_cast<uint32_t*>(base + 0x8) = newCap;
    *reinterpret_cast<uint8_t**>(base + 0xd8) = newEntries;
    *reinterpret_cast<uint32_t*>(base + 0xc) = newCap;
    if (newEntries != nullptr && newCap != 0) {
        uint8_t* p = newEntries + 0x10;
        uint32_t n = newCap;
        do {
            *reinterpret_cast<void**>(p) = nullptr;
            p += 0x18;
            --n;
        } while (n != 0);
    }
    if (oldEntries != nullptr && oldCap != 0) {
        uint32_t n = oldCap;
        do {
            --n;
            if (*reinterpret_cast<void**>(oldEntries + 0x10) != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, *reinterpret_cast<uint32_t*>(oldEntries), 0);
                BSTScatterTableKernel_SetAt_PassengerInteraction_2(self, *reinterpret_cast<void**>(base + 0xd8), hash, oldEntries);
            }
            oldEntries += 0x18;
        } while (n != 0);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_RefrInteraction

// @f4 0x1409c8540  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_PassengerInteraction_2 {

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_RefrInteraction(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_PassengerInteraction_2(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_RefrInteraction(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_PassengerInteraction_2

// @f4 0x1409c8690  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_PassengerInteraction_2 {
// Retry helper: builds a key from a value, then asks the owner object to
// accept the key, advancing it once per attempt until it is accepted.

struct Unk {
    uint8_t pad[0xd8];
    void* field_d8;
};

extern void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t value, uint32_t arg);
extern bool BSTScatterTableKernel_SetAt_PassengerInteraction(Unk* self, void* field, uint32_t key, uint32_t* value, void* extra,
                          void* result);
extern void BSTScatterTableBase_Rehash_RefrInteraction(Unk* self);

void BSTScatterTableBase_SetAtImpl_PassengerInteraction_2(Unk* self, uint32_t* aKey, void* aValue)
{
    uint32_t key;
    uint8_t result;

    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t id = key;
    if (!BSTScatterTableKernel_SetAt_PassengerInteraction(self, self->field_d8, id, aKey, aValue, &result)) {
        do {
            BSTScatterTableBase_Rehash_RefrInteraction(self);
        } while (!BSTScatterTableKernel_SetAt_PassengerInteraction(self, self->field_d8, id, aKey, aValue, &result));
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_PassengerInteraction_2

// @f4 0x142a73dc0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PassengerInteraction {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PassengerInteraction();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PassengerInteraction() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PassengerInteraction);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PassengerInteraction

// @f4 0x142a73df0  bsmain/bspointerhandlemanager.h:614
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PassengerInteraction()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a73e00  bscore/BSTScatterTable.h:163
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}

// @f4 0x142a73e50  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PassengerInteraction {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PassengerInteraction;

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PassengerInteraction()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PassengerInteraction);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PassengerInteraction

// @f4 0x142a73e60  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PassengerInteraction {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PassengerInteraction;

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PassengerInteraction()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PassengerInteraction);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PassengerInteraction

// @f4 0x142a73e70  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PassengerInteraction {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PassengerInteraction;

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PassengerInteraction()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PassengerInteraction);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PassengerInteraction

// @f4 0x142a73e80  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PassengerInteraction;

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PassengerInteraction()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PassengerInteraction);
}

// @f4 0x142a73e90  bscore/bscoremath.h:47
namespace ns_init_DEG_15_PassengerInteraction {
extern float DEG_1_PassengerInteraction;
extern float real_41700000;
extern float DEG_15_PassengerInteraction;

void init_DEG_15_PassengerInteraction()
{
	DEG_15_PassengerInteraction = real_41700000 * DEG_1_PassengerInteraction;
}
}   // namespace ns_init_DEG_15_PassengerInteraction

// @f4 0x142a73eb0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_PassengerInteraction {
extern float DEG_TO_RAD_PassengerInteraction;
extern float DEG_1_PassengerInteraction;

void init_DEG_1_PassengerInteraction()
{
    DEG_1_PassengerInteraction = DEG_TO_RAD_PassengerInteraction;
}
}   // namespace ns_init_DEG_1_PassengerInteraction

// @f4 0x142a73ed0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_PassengerInteraction[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_PassengerInteraction()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_PassengerInteraction, 0);
}

// @f4 0x142a73ee0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_PassengerInteraction {
extern float fHk2BSScaleSC_PassengerInteraction;
extern float fBS2HkScaleSC_PassengerInteraction;

float init_bhkConvert_fBS2HkScaleSC_PassengerInteraction()
{
    fBS2HkScaleSC_PassengerInteraction = 1.0f / fHk2BSScaleSC_PassengerInteraction;
    return 1.0f / fHk2BSScaleSC_PassengerInteraction;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_PassengerInteraction

// @f4 0x142a73f00  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PassengerInteraction {
extern float DEG_15_PassengerInteraction;
extern float fMaxAngleToConsiderForwardC_PassengerInteraction;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PassengerInteraction()
{
    fMaxAngleToConsiderForwardC_PassengerInteraction = DEG_15_PassengerInteraction;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PassengerInteraction

// @f4 0x142a73f20  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_PassengerInteraction {
extern float DEG_15_PassengerInteraction;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_PassengerInteraction;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_PassengerInteraction()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_PassengerInteraction = DEG_15_PassengerInteraction;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_PassengerInteraction

// @f4 0x142a73f40  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_PassengerInteraction {
extern float DEG_1_PassengerInteraction;
extern float fSmallAngleS_PassengerInteraction;

void init_Movement_Constants_fSmallAngleS_PassengerInteraction()
{
    fSmallAngleS_PassengerInteraction = DEG_1_PassengerInteraction;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_PassengerInteraction

// @f4 0x142a73f60  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PassengerInteraction {
extern float DEG_1_PassengerInteraction;
extern float fSmallAngleSpeedS_PassengerInteraction;

void init_Movement_Constants_fSmallAngleSpeedS_PassengerInteraction()
{
    fSmallAngleSpeedS_PassengerInteraction = DEG_1_PassengerInteraction;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PassengerInteraction

// @f4 0x142a73f80  game/ai/PassengerInteraction.cpp:35
struct BSTScatterTable {
    uint8_t pad[0xd8];
    void* entries;
};

struct LocalBSTFactoryManager {
    uint64_t pad;
    BSTScatterTable table;
};

extern "C" {
    extern void* registerPassengerInteraction;

    extern const void* AutoRegisterCreator_vftable_PassengerInteraction[];
    void atexit_registerPassengerInteraction();
    int atexit(void (*func)(void));
    LocalBSTFactoryManager& BSTSingletonImplicit_QInstance_RefrInteraction();
    void BSCRC32_GenerateCRC_2(uint32_t& outHash, uint32_t key, uint32_t seed);
    bool BSTScatterTableKernel_SetAt_PassengerInteraction(BSTScatterTable* tbl, void* entries, uint32_t hash, const uint32_t& key, void* const& val, NoOpPreviousValueFunctor& functor);
    void BSTScatterTableBase_Rehash_RefrInteraction(BSTScatterTable* tbl);
}

static inline void InsertEntry(BSTScatterTable* table, const uint32_t& key, void* const& value) {
    uint32_t hash;
    BSCRC32_GenerateCRC_2(hash, key, 0);
    uint32_t hh = hash;
    NoOpPreviousValueFunctor functor;
    if (!BSTScatterTableKernel_SetAt_PassengerInteraction(table, table->entries, hh, key, value, functor)) {
        do {
            BSTScatterTableBase_Rehash_RefrInteraction(table);
        } while (!BSTScatterTableKernel_SetAt_PassengerInteraction(table, table->entries, hh, key, value, functor));
    }
}

// Dynamic initializer registering an AutoRegisterCreator into BSTFactoryManager.
// src: PC_PDB_2019 0x142a73f80
int InitCreator() {
    {
        uint32_t key = 1;
        void* creator = &registerPassengerInteraction;
        LocalBSTFactoryManager& mgr = BSTSingletonImplicit_QInstance_RefrInteraction();
        InsertEntry(&mgr.table, key, creator);
        registerPassengerInteraction = const_cast<void*>(static_cast<const void*>(AutoRegisterCreator_vftable_PassengerInteraction));
    }
    return atexit(atexit_registerPassengerInteraction);
}

// @f4 0x142a74040  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_PassengerInteraction {
extern float fBS2HkScaleSC_PassengerInteraction;
extern float vBS2HkScaleSC_PassengerInteraction;
extern float vBS2HkScaleSC_m128_f32_1_PassengerInteraction;
extern float vBS2HkScaleSC_m128_f32_2_PassengerInteraction;

void init_bhkConvert_vBS2HkScaleSC_PassengerInteraction()
{
	vBS2HkScaleSC_PassengerInteraction = fBS2HkScaleSC_PassengerInteraction;
	vBS2HkScaleSC_m128_f32_1_PassengerInteraction = fBS2HkScaleSC_PassengerInteraction;
	vBS2HkScaleSC_m128_f32_2_PassengerInteraction = fBS2HkScaleSC_PassengerInteraction;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_PassengerInteraction

// @f4 0x142a74070  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_PassengerInteraction {
extern float fHk2BSScaleSC_PassengerInteraction;
extern float vHk2BSScaleSC_PassengerInteraction;
extern float vHk2BSScaleSC_m128_f32_1_PassengerInteraction;
extern float vHk2BSScaleSC_m128_f32_2_PassengerInteraction;

void init_bhkConvert_vHk2BSScaleSC_PassengerInteraction()
{
	vHk2BSScaleSC_PassengerInteraction = fHk2BSScaleSC_PassengerInteraction;
	vHk2BSScaleSC_m128_f32_1_PassengerInteraction = fHk2BSScaleSC_PassengerInteraction;
	vHk2BSScaleSC_m128_f32_2_PassengerInteraction = fHk2BSScaleSC_PassengerInteraction;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_PassengerInteraction

// @f4 0x142bc6270
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142bc62d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PassengerInteraction {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PassengerInteraction()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PassengerInteraction

// @f4 0x142bc62e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PassengerInteraction {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PassengerInteraction()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PassengerInteraction

// @f4 0x142bc62f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PassengerInteraction {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PassengerInteraction()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PassengerInteraction

// @f4 0x142bc6300
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PassengerInteraction {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PassengerInteraction()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PassengerInteraction

// @f4 0x142bc6310
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char instance_at_8_PassengerInteraction;
void BSTScatterTableBase_dtor_RefrInteraction(void *object);

void atexit_BSTSingletonImplicit_instance_RefrInteraction() { BSTScatterTableBase_dtor_RefrInteraction(&instance_at_8_PassengerInteraction); }

// @f4 0x142bc6320
namespace ns_atexit_registerPassengerInteraction {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_RefrInteraction_vftable;
extern void* registerPassengerInteraction;

void atexit_registerPassengerInteraction()
{
    registerPassengerInteraction = &IBSTCreator_RefrInteraction_vftable;
}
}   // namespace ns_atexit_registerPassengerInteraction
