// Functions of game/ai/Actor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "MagicTarget.h"
#include "ActorValueOwner.h"
#include "BSReadWriteLock.h"
#include "hkPlanarPrelude.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSSimpleList.h"
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiPointer.h"
#include "IMovementState.h"
#include "ActorState.h"
#include "IPostAnimationChannelUpdateFunctor.h"
#include "BSTEventSource.h"
#include "NiAVObject.h"
#include "IAnimationGraphManagerHolder.h"
#include "ActorPackage.h"
#include "shared/HandleManager.h"
#include "hknpCollisionTypes.h"
#include "hkAabb16.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "types/BGSEquipSlot.h"
#include "types/BSMovementDataChangedEvent.h"
#include "types/BSSubGraphActivationUpdate.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/BSAnimationGraphManager.h"
#include "types/BSAnimationGraphChannel.h"
#include "types/ActiveEffect.h"
#include "types/EquippedItemData.h"
#include "types/MovementMessageUpdateRequestImmediate.h"
#include "types/ActorMover.h"

// @f4 0x140d77690  game/ai/Actor.cpp:27814
namespace ns_Actor_SetPosition {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

class NiAVObject {
public:
    char beforeLocalTranslation[0x60];
    NiPoint3 localTranslation;
};

enum MEM_CONTEXT { kCharacterPositionContext = 0x38 };
extern __declspec(thread) MEM_CONTEXT etMemContextS;
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;
extern const hkVector4f g_vectorfConstants_2_m128_f32_0;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previous; }

private:
    MEM_CONTEXT previous;
};

class hknpBSWorld;
extern "C" void hknpBSWorld_markForWrite(hknpBSWorld*);
extern "C" void hknpBSWorld_unmarkForWrite(hknpBSWorld*);
extern "C" void hknpBSWorld_unmarkForRead(hknpBSWorld*);

class bhkWorldLock {
public:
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

class bhkNPCollisionObject {
public:
    bool SetAngularVelocity(const hkVector4f&);
    void SetLinearVelocity(const hkVector4f& velocity)
    {
        (*reinterpret_cast<const VTable* const*>(this))->setLinearVelocity(this, velocity);
    }

private:
    struct VTable {
        void* precedingSlots[0x1d0 / sizeof(void*)];
        void (*setLinearVelocity)(bhkNPCollisionObject*, const hkVector4f&);
    };
};
extern "C" hknpBSWorld* bhkNPCollisionObject_GetWorld(bhkNPCollisionObject*);

class bhkCharacterController : public bhkNPCollisionObject {
public:
    void SetPosition(const NiPoint3&);
    void ResetFallState() { flags &= ~kFalling; fallStartHeight = 0.0f; }

private:
    enum { kFalling = 0x80 };
    char beforeFlags[0x300];
    uint32_t flags;
    char beforeFallStartHeight[0x328 - 0x304];
    float fallStartHeight;
};

class AIProcess {
public:
    bhkCharacterController* GetCharController();
};

class TESObjectREFR {
public:
    virtual void SetPosition(const NiPoint3&, bool);
    void SetLocationOnReference(const NiPoint3&);
    NiAVObject* Get3D(bool firstPerson) const { return Methods()->get3DForView(this, firstPerson); }
    NiAVObject* Get3D() const { return Methods()->get3D(this); }

private:
    struct VTable {
        void* precedingSlots[0x458 / sizeof(void*)];
        NiAVObject* (*get3DForView)(const TESObjectREFR*, bool);
        NiAVObject* (*get3D)(const TESObjectREFR*);
    };
    const VTable* Methods() const { return *reinterpret_cast<const VTable* const*>(this); }
};

class Actor : public TESObjectREFR {
public:
    void SetPosition(const NiPoint3&, bool) override;

private:
    char beforeCurrentProcess[0x300 - sizeof(TESObjectREFR)];
    AIProcess* currentProcess;
};

class PlayerCharacter : public Actor {};
extern PlayerCharacter* pPlayer_2;

// src: PC_PDB_2019 0x140d77690
void Actor::SetPosition(const NiPoint3& arPos, bool abUpdateCharController)
{
    SetLocationOnReference(arPos);
    if (abUpdateCharController) {
        const AutoMemContext context(kCharacterPositionContext);
        if (currentProcess) {
            if (bhkCharacterController* controller = currentProcess->GetCharController()) {
                const bhkWorldLock lock(bhkNPCollisionObject_GetWorld(controller));
                controller->SetPosition(arPos);
                controller->SetLinearVelocity(g_vectorfConstants_2_m128_f32_0);
                controller->SetAngularVelocity(g_vectorfConstants_2_m128_f32_0);
                controller->ResetFallState();
            }
        }
    }
    if (NiAVObject* object = Get3D()) {
        if (object != pPlayer_2->Get3D(true))
            object->localTranslation = arPos;
    }
}
}   // namespace ns_Actor_SetPosition

// @f4 0x140d778b0  game/ai/Actor.cpp:27921
namespace ns_Actor_AttachWeapon {
// src: PC_PDB_2019 0x140d778b0 (function name, parameters and local)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and layout names of the stand-in
// types; untouched ranges are gaps named by their offset)

class Actor;
class EquippedWeaponData;
class TESObjectWEAP;
struct BSTransformDeltaEvent;
struct bhkCharacterMoveFinishEvent;
struct bhkNonSupportContactEvent;
struct bhkCharacterStateChangeEvent;
struct ActorCPMEvent;
struct BSActiveGraphIfInactiveEvent;

namespace BGSInventoryListEvent
{
    struct Event;
}

namespace ActorValueEvents
{
    struct ActorValueChangedEvent;
}

namespace PerkValueEvents
{
    struct PerkValueChangedEvent;
    struct PerkEntryUpdatedEvent;
}

// src: PDB 1.10.155 (enumeration WEAPON_TYPE)
enum WEAPON_TYPE
{
    WEAPON_NONE = -1,
    WEAPON_HAND_TO_HAND = 0,
    WEAPON_ONE_HAND_SWORD = 1,
    WEAPON_ONE_HAND_DAGGER = 2,
    WEAPON_ONE_HAND_AXE = 3,
    WEAPON_ONE_HAND_MACE = 4,
    WEAPON_TWO_HAND_SWORD = 5,
    WEAPON_TWO_HAND_AXE = 6,
    WEAPON_BOW = 7,
    WEAPON_STAFF = 8,
    WEAPON_GUN = 9,
    WEAPON_GRENADE = 10,
    WEAPON_MINE = 11,
    WEAPON_TYPE_COUNT = 12
};

// src: PDB 1.10.155 (class BGSEquipIndex: member, the constructor with its parameter)
class BGSEquipIndex
{
public:
    BGSEquipIndex(unsigned int auiIndex) : uiIndex(auiIndex) {}

    unsigned int uiIndex;
};

// src: PDB 1.10.155 (struct BSIntrusiveRefCounted: IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (class TBO_InstanceData: the intrusive-counted base at offset 8; the size, 0x10)
class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

// src: PDB 1.10.155 (Acquire and Release with their parameters): the count is the object's reference-counted base
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) const_cast<BSIntrusiveRefCounted*>(apPtr)->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (member, the constructors and the destructor)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefCountPolicy<T>::Acquire(arspOther.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    T* pPtr;
};


// src: PDB 1.10.155 (class BGSObjectInstance: members, the constructor with its parameters and operator==)
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    bool operator==(const BGSObjectInstance& arObjectInstance) const
    {
        return pObject == arObjectInstance.pObject && spInstanceData.pPtr == arObjectInstance.spInstanceData.pPtr;
    }

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
};

// src: PDB 1.10.155 (class template BGSObjectInstanceT: the constructor and QObject)
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData) : BGSObjectInstance(apObject, apInstanceData) {}

    T* QObject() const { return static_cast<T*>(pObject); }
    T* operator->() const { return QObject(); }
};

// src: PDB 1.10.155 (class TESObjectWEAP: the nested InstanceData with eType, the WeaponData member and QWeaponType; the size, 0x300)
class TESObjectWEAP : public TESForm
{
public:
    struct InstanceData
    {
        uint8_t unknown000[0x137];
        char eType;
    };

    struct Data : InstanceData
    {
    };

    WEAPON_TYPE QWeaponType() const { return static_cast<WEAPON_TYPE>(WeaponData.eType); }

    uint8_t unknown020[0x178];
    Data WeaponData;
    uint8_t unknown2d0[0x30];
};


// src: PDB 1.10.155 (class EquippedWeaponData: base and GenerateFireLocationData with its parameters; the size, 0xa8)
class EquippedWeaponData : public EquippedItemData
{
public:
    void GenerateFireLocationData(const Actor& arActor, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex);

    uint8_t unknown010[0x98];
};

// src: PDB 1.10.155 (class EquippedItem: members, the default constructor and QData)
class EquippedItem
{
public:
    EquippedItem() : Item(0, 0), pEquipSlot(0), EquipIndex(0xffffffff), spData(0) {}

    EquippedItemData* QData() const { return spData; }

    BGSObjectInstance Item;
    const BGSEquipSlot* pEquipSlot;
    BGSEquipIndex EquipIndex;
    NiPointer<EquippedItemData> spData;
};

// src: PDB 1.10.155 (class EquippedWeapon: QWeapon and QData)
class EquippedWeapon : public EquippedItem
{
public:
    const BGSObjectInstanceT<TESObjectWEAP>& QWeapon() const
    {
        return static_cast<const BGSObjectInstanceT<TESObjectWEAP>&>(Item);
    }

    EquippedWeaponData* QData() const { return static_cast<EquippedWeaponData*>(EquippedItem::QData()); }
};








class BShkbAnimationGraph;
template <class TElement> class BSScrapArray;
template <class T, template <class> class TRef> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;


class AIProcess
{
public:
    bool UpdateWeaponCullState(const Actor& arActor);
    bool GetEquippedWeapon(BGSEquipIndex aEquipIndex, EquippedWeapon& arEquippedWeapon) const;
};

// src: PDB 1.10.155 (class TESObjectREFR: the first bases; the new virtual slots are named by their offset; the size, 0x110)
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
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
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
    virtual void unknown3a0();
    virtual void unknown3a8();
    virtual void unknown3b0();
    virtual void unknown3b8();
    virtual void unknown3c0();
    virtual void unknown3c8();
    virtual void unknown3d0();
    virtual void unknown3d8();
    virtual void unknown3e0();
    virtual void unknown3e8();
    virtual void unknown3f0();
    virtual void unknown3f8();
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
    virtual void unknown478();
    virtual void unknown480();
    virtual void unknown488();
    virtual void unknown490();
    virtual void unknown498();
    virtual void unknown4a0();
    virtual void unknown4a8();
    virtual void unknown4b0();
    virtual void unknown4b8();
    virtual void unknown4c0();
    virtual void unknown4c8();
    virtual void unknown4d0();
    virtual void unknown4d8();
    virtual void unknown4e0();
    virtual void unknown4e8();
    virtual void unknown4f0();
    virtual void unknown4f8();
    virtual void unknown500();
    virtual void unknown508();
    virtual void unknown510();
    virtual void unknown518();
    virtual void unknown520();
    virtual void AttachWeapon(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex);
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
    virtual void unknown5a0();
    virtual void unknown5a8();
    virtual void unknown5b0();
    virtual void unknown5b8();
    virtual void unknown5c0();
    virtual void unknown5c8();
    virtual void unknown5d0();
    virtual void unknown5d8();
    virtual void unknown5e0();
    virtual void unknown5e8();
    virtual void unknown5f0();
    virtual void unknown5f8();
    virtual void unknown600();
    virtual void unknown608();
    virtual void unknown610();
    virtual void unknown618();
    virtual void unknown620();
    virtual void unknown628();
    uint8_t unknown0b8[0x58];
};

// src: PDB 1.10.155 (class Actor: the bases; the new virtual slots are named by their offset; the size, 0x490)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState,
    public BSTEventSink<BSMovementDataChangedEvent>, public BSTEventSink<BSTransformDeltaEvent>,
    public BSTEventSink<BSSubGraphActivationUpdate>, public BSTEventSink<bhkCharacterMoveFinishEvent>,
    public BSTEventSink<bhkNonSupportContactEvent>, public BSTEventSink<bhkCharacterStateChangeEvent>,
    public IPostAnimationChannelUpdateFunctor, public BSTEventSource<MovementMessageUpdateRequestImmediate>,
    public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>, public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>,
    public BSTEventSource<ActorCPMEvent>
{
public:
    virtual void AttachWeapon(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex);
    virtual void unknown630();
    virtual float GetHeading() const;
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
    virtual void unknown6a0();
    virtual void unknown6a8();
    virtual void unknown6b0();
    virtual void unknown6b8();
    virtual void unknown6c0();
    virtual void unknown6c8();
    virtual void unknown6d0();
    virtual void unknown6d8();
    virtual void unknown6e0();
    virtual float GetCurrentEyeLevel() const;
    virtual void unknown6f0();
    virtual void unknown6f8();
    virtual void unknown700();
    virtual void unknown708();
    virtual void unknown710();
    virtual void unknown718();
    virtual void unknown720();
    virtual void unknown728();
    virtual void unknown730();
    virtual void GetEyeVector(NiPoint3&, NiPoint3&, bool) const;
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
    virtual void unknown7a0();
    virtual void unknown7a8();
    virtual void unknown7b0();
    virtual void unknown7b8();
    virtual void unknown7c0();
    virtual void unknown7c8();
    virtual void unknown7d0();
    virtual void UpdateAlpha();
    uint8_t unknown2d0[0x30];
    AIProcess* pCurrentProcess;
    uint8_t unknown308[0x188];
};

// src: PC_PDB_2019 0x140d778b0
void Actor::AttachWeapon(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex)
{
    TESObjectREFR::AttachWeapon(arWeapon, aEquipIndex);
    UpdateAlpha();
    if (pCurrentProcess)
        pCurrentProcess->UpdateWeaponCullState(*this);

    EquippedWeapon equippedWeapon;
    if (pCurrentProcess && pCurrentProcess->GetEquippedWeapon(aEquipIndex, equippedWeapon))
    {
        if (arWeapon == equippedWeapon.QWeapon() && equippedWeapon.QWeapon()->WeaponData.eType != WEAPON_GRENADE && equippedWeapon.QWeapon()->WeaponData.eType != WEAPON_MINE)
            equippedWeapon.QData()->GenerateFireLocationData(*this, equippedWeapon.QWeapon(), aEquipIndex);
    }
}
}   // namespace ns_Actor_AttachWeapon

// @f4 0x140d8c020  game/ai/Actor.cpp:5683
namespace ns_Actor_ChangeProcessLevel_bool {
// src: PC_PDB_2019 0x140d8c020

// src: PDB 1.10.155 (field layouts, virtual slots and enumerators)
class Actor;
class TESObjectREFR;
class TESObjectCELL;
class TESPackage;
class NiAVObject;
class HandleManager;

enum PROCESS_TYPE {
    PROCESS_TYPE_HIGH, PROCESS_TYPE_MIDDLE_HIGH, PROCESS_TYPE_MIDDLE_LOW,
    PROCESS_TYPE_LOW, PROCESS_TYPE_COUNT
};
enum EXTRA_FLAGS_ENUM { EXTRA_FLAG_BLOCK_PLAYER_ACTIVATE = 2 };
enum PACKAGE_PROCEDURE_TYPE { PACKAGE_PROCEDURE_ESCORT_ACTOR = 8 };

class ExtraDataList {
public:
    void SetExtraFlag(EXTRA_FLAGS_ENUM flag, bool set);
};

struct SpinLockGuard {
    BSSpinLock& lock;
    explicit SpinLockGuard(BSSpinLock& lock) : lock(lock) { lock.Lock(); }
    ~SpinLockGuard() { lock.Unlock(); }
};


template <class T> class NiPointer {
public:
    T* m_pObject;
    bool operator==(T* pObject) const { return m_pObject == pObject; }
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject) {
        if (m_pObject)
            _InterlockedIncrement(reinterpret_cast<long*>(&m_pObject->m_uiRefCount));
    }
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    unsigned int iBits;
    explicit BSUntypedPointerHandle(unsigned int bits) : iBits(bits) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : iBits(other.iBits) {}
};
template <class T, class Handle = BSUntypedPointerHandle<21,5> > class BSPointerHandle : public Handle {
public:
    explicit BSPointerHandle(unsigned int bits) : Handle(bits) {}
    NiPointer<T> get() const;
};
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T* object);
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& result);
};
template <class T, class Handle> inline NiPointer<T> BSPointerHandle<T, Handle>::get() const {
    NiPointer<T> result;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(*this, result);
    return result;
}


class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};
class TESForm : public BaseFormComponent {
public:
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Slot5();
    virtual void Slot6();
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
    virtual void SetDelete(bool deleted);
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Slot50();
    virtual TESObjectREFR* IsReference();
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
    const class TESFileArray* SourceFiles;
    unsigned int iFormFlags, iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class TESFullName : public BaseFormComponent {
    const char* strFullName;
};
class TESObjectCELL : public TESForm, public TESFullName {
public:
    BSSpinLock GrassCreateLock, GrassTaskLock;
    unsigned short sCellFlags, sCellGameFlags;
    unsigned char cCellState;
    enum CELL_STATE { CS_LOADINGDATA = 2 };
};

struct PACKAGE_DATA {
    unsigned int iPackFlags;
    char cPackType, cInterruptOverrideType;
    unsigned char ucMaxSpeed;
    unsigned short iFOBehaviorFlags, iPackageSpecificFlags;
};
struct PACK_SCHED_DATA {
    char eMonth, eDayOfWeek, cDate, cHour, cMin;
    int iDuration;
};
struct PackageEventAction {
    class TESIdleForm* pIdle;
    int eType;
    struct TopicSubtype { int eMode; unsigned int uiSpecificTopicID; } TopicSubtypeUnion;
};
class TESPackage : public TESForm {
public:
    PACKAGE_DATA PackData;
    class TESPackageData* pPackData;
    class PackageLocation* pPackLoc;
    class PackageTarget* pPackTarg;
    class BGSIdleCollection* pIdleCollection;
    PACK_SCHED_DATA packSched;
    class TESConditionItem* packConditions;
    class TESCombatStyle* pCombatStyle;
    class TESQuest* pOwnerQuest;
    PackageEventAction OnBegin, OnEnd, OnChange;
    PACKAGE_PROCEDURE_TYPE ePROCEDURE_TYPE;
};

typedef BSPointerHandle<TESObjectREFR> RefHandle;
typedef BSPointerHandle<Actor> ActorHandle;
class AIProcess {
public:
    class MiddleLowProcessData* pMiddleLow;
    class MiddleHighProcessData* pMiddleHigh;
    class HighProcessData* pHigh;
    ActorPackage CurrentPackage;
    float fHourLastProcessed, fTimeAdjustmentsMade;
    unsigned int iDateLastProcessed;
    class CachedValues* pCachedValues;
    int iNumberItemsActivate;
    BSSimpleList<class ObjectstoAcquire*> ObjectList;
    BSSimpleList<TESObjectREFR*> GenericLocationsList;
    ObjectstoAcquire* pAcquireObject;
    ObjectstoAcquire* pSavedAcquireObject;
    float fEssentialDownTimer, fDeathTime, fTrackedDamage;
    class TESBoundObject* pItemBeingUsed;
    struct AITimer { float fStartTime, fTargetTime; } fCombatDelayTimer;
    RefHandle hFollowTarget, hTarget, hGenericLocation, hGenericSecondLocation;
    class BGSListForm* pTargetFormList;
    unsigned int CurrentSpeakingTopicID;
    RefHandle hPatrolLocation, hIdleTarget;
    short sFormListNumb;
    unsigned char ucLowProcessFlags, ucProcessLevel;

    enum FADE_STATE { FADE_NORMAL = 0, FADE_OUT_DISABLE = 5, FADE_OUT_DELETE = 6 };
    TESForm* GetCurrentRetrieveTarget() const;
    FADE_STATE GetFadeState() const;
    TESPackage* GetPackageThatIsRunning(); // GetPackageThatIsRunning
    RefHandle GetTarget() const;   // GetIdleTarget
};

class IAnimationGraphManagerHolder { public: virtual ~IAnimationGraphManagerHolder(); };
struct __declspec(align(16)) NiPoint3A : NiPoint3 {};
struct OBJ_REFR {
    NiPoint3A Angle, Location;
    class TESBoundObject* pObjectReference;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject,
    public BSTEventSink<class BSActiveGraphIfInactiveEvent>, public BSTEventSink<class BSAnimationGraphEvent>,
    public BSTEventSink<class InventoryListEvent>, public IAnimationGraphManagerHolder, public IKeywordFormBase,
    public ActorValueOwner, public BSTEventSource<class ActorValueChangedEvent> {
public:
    virtual void Slot74();
    virtual void Slot75();
    virtual void Slot76();
    virtual void Slot77();
    virtual void Slot78();
    virtual void Slot79();
    virtual void Slot80();
    virtual void Slot81();
    virtual void Slot82();
    virtual void Slot83();
    virtual void Slot84();
    virtual void Slot85();
    virtual void Slot86();
    virtual void Slot87();
    virtual void Slot88();
    virtual void Slot89();
    virtual void Slot90();
    virtual void Slot91();
    virtual void Slot92();
    virtual void Slot93();
    virtual void Slot94();
    virtual void Slot95();
    virtual void Slot96();
    virtual void Slot97();
    virtual void Slot98();
    virtual void Slot99();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    virtual void Slot109();
    virtual void Slot110();
    virtual void Slot111();
    virtual void Slot112();
    virtual void Slot113();
    virtual void Slot114();
    virtual void Slot115();
    virtual void Slot116();
    virtual void Slot117();
    virtual void Slot118();
    virtual void Slot119();
    virtual void Slot120();
    virtual void Slot121();
    virtual void Slot122();
    virtual void Slot123();
    virtual void Slot124();
    virtual void Slot125();
    virtual void Slot126();
    virtual void Slot127();
    virtual void Slot128();
    virtual void Slot129();
    virtual void Slot130();
    virtual void Slot131();
    virtual void Slot132();
    virtual void Slot133();
    virtual void Slot134();
    virtual void Slot135();
    virtual void Set3D(NiAVObject* root, bool);
    virtual void Slot137();
    virtual void Slot138();
    virtual void Slot139();
    virtual void Slot140();
    virtual void Slot141();
    virtual void Slot142();
    virtual void Slot143();
    virtual void Slot144();
    virtual void Slot145();
    virtual void Slot146();
    virtual void Slot147();
    virtual void Slot148();
    virtual void Slot149();
    virtual void Slot150();
    virtual void Slot151();
    virtual void Slot152();
    virtual void Slot153();
    virtual void Slot154();
    virtual void Slot155();
    virtual void Slot156();
    virtual void Slot157();
    virtual void Slot158();
    virtual void Slot159();
    virtual void Slot160();
    virtual void Slot161();
    virtual void Slot162();
    virtual void Slot163();
    virtual void Slot164();
    virtual void Slot165();
    virtual void Slot166();
    virtual void Slot167();
    virtual void Slot168();
    virtual void Slot169();
    virtual void Slot170();
    virtual void Slot171();
    virtual void Slot172();
    virtual void Slot173();
    virtual void Slot174();
    virtual void Slot175();
    virtual void Disable();
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    class LOADED_REF_DATA* pLoadedData;
    class BGSInventoryList* pInventoryList;
    ExtraDataList* spExtraList;
    unsigned short usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;

    bool GetEditorDead() const;
    bool GetRefPersists() const; // GetPersistFlagValue
    void SetWantsDelete(bool value);
};

class MagicTarget {
public:
    virtual ~MagicTarget();
    class SpellDispelData* pPostUpdateDispelList;
    unsigned char ucFlags;
    void Dispel(bool force);
};
class ActorState {
public:
    virtual ~ActorState();
    unsigned int nMoveMode : 14, nFlyState : 3, nLifeState : 4, nKnockState : 4,
        nMeleeAttackState : 3, bTalkingToPlayer : 1, bForceRun : 1, bForceSneak : 1, bHeadTracking : 1;
    unsigned int bReanimating : 1, nWeaponState : 3, bWantBlocking : 1, bFlightBlocked : 1,
        nRecoil : 2, bAllowFlying : 1, bStaggered : 1, bInWrongProcessLevel : 1;
    void SetInWrongProcessLevel(bool value) { bInWrongProcessLevel = value; }
    bool GetInWrongProcessLevel() const { return bInWrongProcessLevel != 0; }
};
class IPostAnimationChannelUpdateFunctor { public: virtual ~IPostAnimationChannelUpdateFunctor(); };

class Actor : public TESObjectREFR, public MagicTarget, public ActorState,
    public BSTEventSink<class BSMovementDataChangedEvent>, public BSTEventSink<class BSTransformDeltaEvent>,
    public BSTEventSink<class BSSubGraphActivationUpdate>, public BSTEventSink<class bhkCharacterMoveFinishEvent>,
    public BSTEventSink<class bhkNonSupportContactEvent>, public BSTEventSink<class bhkCharacterStateChangeEvent>,
    public IPostAnimationChannelUpdateFunctor, public BSTEventSource<class MovementMessageUpdateRequestImmediate>,
    public BSTEventSource<class PerkValueChangedEvent>, public BSTEventSource<class PerkEntryUpdatedEvent>,
    public BSTEventSource<class ActorCPMEvent> {
public:
    unsigned int m_uFlags;
    float fUpdateTargetTimer;
    NiPoint3 EditorLocCoord, EditorLocRot;
    TESForm* pEditorLocForm;
    class BGSLocation* pEditorLocation;
    AIProcess* pCurrentProcess;

    ActorHandle GetHandle();
    bool ChangeProcessLevel(bool& abDeleteMeOut, bool abImmediate, bool abNeedToAdd);
    PROCESS_TYPE GetDesiredProcessLevel() const;
    void SetCommandState(bool command, bool immediate);
    bool MovetoHigh();
    bool MovetoMiddleHigh();
    bool MovetoMiddleLow();
    bool MovetoLow(bool immediate);
    ActorMover* GetCurrentActorMover() const;
    void StopMoving(float time);
    void DispelPermanentMagic(bool, bool, bool, bool, bool);
    ActiveEffect* CheckSummonedActor(bool);
};

class ProcessLists {
public:
    void AddReferenceUnique(ActorHandle handle, PROCESS_TYPE level);
    void RemoveReference(ActorHandle handle, PROCESS_TYPE level);
};
class TES { public: bool IsCellLoaded(TESObjectCELL* cell, bool); };
class BGSSaveLoadGame { public: void UnloadForm(TESForm* form, bool); };

extern BSSpinLock ChangeProcessLock;         // ChangeProcessLock
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;      // ProcessLists::pinstanceS
extern Actor* TESObjectREFR_pPlayerRefr;
class PlayerCharacter : public Actor {
public:
    static PlayerCharacter* GetSingleton();
};
extern PlayerCharacter* pPlayer_2;
inline PlayerCharacter* PlayerCharacter::GetSingleton() { return pPlayer_2; }
extern TES* tes_2;
extern BGSSaveLoadGame* pSaveLoadGame;
extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern const float real_3f800000;

inline ActorHandle Actor::GetHandle() {
    if ((m_uiRefCount & 0x3ff) == 0)
        return ActorHandle(BSUntypedPointerHandle_21_5_hNull);
    return BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(this);
}

bool Actor::ChangeProcessLevel(bool& abDeleteMeOut, bool abImmediate, bool abNeedToAdd)
{
    SpinLockGuard guard(ChangeProcessLock);
    abDeleteMeOut = false;
    if (!pCurrentProcess)
        return false;

    PROCESS_TYPE current = static_cast<PROCESS_TYPE>(pCurrentProcess->ucProcessLevel);
    PROCESS_TYPE desired = GetEditorDead() ? PROCESS_TYPE_LOW : GetDesiredProcessLevel();
    if (current == desired) {
        if (abNeedToAdd) {
            if (GetInWrongProcessLevel()) {
                for (unsigned int i = 0; i < PROCESS_TYPE_COUNT; ++i) {
                    if (i != static_cast<unsigned int>(desired))
                        BSTSingletonSDMBase_pinstanceS_ProcessLists->RemoveReference(GetHandle(), static_cast<PROCESS_TYPE>(i));
                }
                SetInWrongProcessLevel(false);
            }
            if (this != TESObjectREFR_pPlayerRefr)
                BSTSingletonSDMBase_pinstanceS_ProcessLists->AddReferenceUnique(GetHandle(), desired);
        }
        return true;
    }

    if (current == PROCESS_TYPE_HIGH) {
        if (pCurrentProcess->GetCurrentRetrieveTarget()) {
            TESObjectREFR* target = pCurrentProcess->GetCurrentRetrieveTarget()->IsReference();
            if (target)
                target->spExtraList->SetExtraFlag(EXTRA_FLAG_BLOCK_PLAYER_ACTIVATE, false);
        }
        if (pCurrentProcess->GetFadeState() != AIProcess::FADE_NORMAL) {
            if (pCurrentProcess->GetFadeState() == AIProcess::FADE_OUT_DELETE) {
                if (!GetRefPersists())
                    abDeleteMeOut = true;
                else
                    SetWantsDelete(true);
                Set3D(0, true);
                SetDelete(true);
                return false;
            }
            if (pCurrentProcess->GetFadeState() == AIProcess::FADE_OUT_DISABLE) {
                if (abImmediate) {
                    Set3D(0, true);
                    TESObjectREFR::Disable();
                } else {
                    Disable();
                }
                return false;
            }
        }
    }

    if (desired != PROCESS_TYPE_HIGH) {
        SetCommandState(false, false);
        TESPackage* package = pCurrentProcess->GetPackageThatIsRunning();
        if (package && package->ePROCEDURE_TYPE == PACKAGE_PROCEDURE_ESCORT_ACTOR &&
            pCurrentProcess->GetTarget().get() == PlayerCharacter::GetSingleton()) {
            GetCurrentActorMover();
            StopMoving(real_3f800000);
        }
    }

    bool checkCell = false;
    switch (desired) {
    case PROCESS_TYPE_HIGH:
        MovetoHigh();
        break;
    case PROCESS_TYPE_MIDDLE_HIGH:
        MovetoMiddleHigh();
        break;
    case PROCESS_TYPE_MIDDLE_LOW:
        MovetoMiddleLow();
        checkCell = true;
        break;
    case PROCESS_TYPE_LOW:
        MovetoLow(false);
        checkCell = true;
        break;
    }

    if (checkCell && !GetRefPersists()) {
        TESObjectCELL* cell = pParentCell;
        if (!(cell && (cell->cCellState == TESObjectCELL::CS_LOADINGDATA || tes_2->IsCellLoaded(cell, false)))) {
            if (!CheckSummonedActor(true) && pParentCell) {
                DispelPermanentMagic(true, true, true, true, false);
                Dispel(false);
                pSaveLoadGame->UnloadForm(this, false);
            }
            abDeleteMeOut = true;
            return false;
        }
    }
    return true;
}
}   // namespace ns_Actor_ChangeProcessLevel_bool

// @f4 0x140d8c470  game/ai/Actor.cpp:26553
namespace ns_Actor_ChangeProcessLevel_PROCESS_TYPE {
// MemoryManager::GetSingleton's storage and its initialization fence.
extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(uint64_t size, uint32_t alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);

protected:
    static void UpdateInitState(char* buffer, uint32_t* fence);
};

enum PROCESS_TYPE {
    PROCESS_TYPE_NONE = -1,
    PROCESS_TYPE_HIGH = 0,
    PROCESS_TYPE_MIDDLE_HIGH = 1,
    PROCESS_TYPE_MIDDLE_LOW = 2,
    PROCESS_TYPE_LOW = 3
};

enum EXTRA_FLAGS_ENUM {
    EXTRA_FLAG_0 = 0,
    EXTRA_FLAG_1 = 1,
    EXTRA_FLAG_2 = 2
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : handle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : handle(other.handle) {}

    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
};

class Actor;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T* object);
};

// The handle every reference without a handle uses.
extern BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;

class ProcessLists {
public:
    void AddReference(BSPointerHandle<Actor> handle, PROCESS_TYPE level);
    void RemoveReference(BSPointerHandle<Actor> handle, PROCESS_TYPE level);
};

extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern BSSpinLock ChangeProcessLock;

class ExtraDataList {
public:
    void SetExtraFlag(EXTRA_FLAGS_ENUM flag, bool value);
};

class TESObjectREFR;

class TESForm {
public:
    virtual void VirtualFunction000();
    virtual void VirtualFunction001();
    virtual void VirtualFunction002();
    virtual void VirtualFunction003();
    virtual void VirtualFunction004();
    virtual void VirtualFunction005();
    virtual void VirtualFunction006();
    virtual void VirtualFunction007();
    virtual void VirtualFunction008();
    virtual void VirtualFunction009();
    virtual void VirtualFunction010();
    virtual void VirtualFunction011();
    virtual void VirtualFunction012();
    virtual void VirtualFunction013();
    virtual void VirtualFunction014();
    virtual void VirtualFunction015();
    virtual void VirtualFunction016();
    virtual void VirtualFunction017();
    virtual void VirtualFunction018();
    virtual void VirtualFunction019();
    virtual void VirtualFunction020();
    virtual void VirtualFunction021();
    virtual void VirtualFunction022();
    virtual void VirtualFunction023();
    virtual void VirtualFunction024();
    virtual void VirtualFunction025();
    virtual void VirtualFunction026();
    virtual void VirtualFunction027();
    virtual void VirtualFunction028();
    virtual void VirtualFunction029();
    virtual void VirtualFunction030();
    virtual void VirtualFunction031();
    virtual void VirtualFunction032();
    virtual void VirtualFunction033();
    virtual void VirtualFunction034();
    virtual void VirtualFunction035();
    virtual void VirtualFunction036();
    virtual void VirtualFunction037();
    virtual void VirtualFunction038();
    virtual void VirtualFunction039();
    virtual void VirtualFunction040();
    virtual void VirtualFunction041();
    virtual void VirtualFunction042();
    virtual void VirtualFunction043();
    virtual void VirtualFunction044();
    virtual void VirtualFunction045();
    virtual void VirtualFunction046();
    virtual void VirtualFunction047();
    virtual void VirtualFunction048();
    virtual void VirtualFunction049();
    virtual void VirtualFunction050();
    virtual TESObjectREFR* AsReference();
};

class AIProcess {
public:
    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::GetSingleton().Deallocate(memory, false); }

    AIProcess();
    ~AIProcess();
    TESForm* GetCurrentRetrieveTarget() const;
    PROCESS_TYPE GetProcessLevel() const { return static_cast<PROCESS_TYPE>(processLevel); }

    char unknown00[0xdf];
    uint8_t processLevel;
    char unknownE0[0x8];
};

class TESObjectREFR : public TESForm {
public:
    virtual void VirtualFunction052();
    virtual void VirtualFunction053();
    virtual void VirtualFunction054();
    virtual void VirtualFunction055();
    virtual void VirtualFunction056();
    virtual void VirtualFunction057();
    virtual void VirtualFunction058();
    virtual void VirtualFunction059();
    virtual void VirtualFunction060();
    virtual void VirtualFunction061();
    virtual void VirtualFunction062();
    virtual void VirtualFunction063();
    virtual void VirtualFunction064();
    virtual void VirtualFunction065();
    virtual void VirtualFunction066();
    virtual void VirtualFunction067();
    virtual void VirtualFunction068();
    virtual void VirtualFunction069();
    virtual void VirtualFunction070();
    virtual void VirtualFunction071();
    virtual void VirtualFunction072();
    virtual void VirtualFunction073();
    virtual void VirtualFunction074();
    virtual void VirtualFunction075();
    virtual void VirtualFunction076();
    virtual void VirtualFunction077();
    virtual void VirtualFunction078();
    virtual void VirtualFunction079();
    virtual void VirtualFunction080();
    virtual void VirtualFunction081();
    virtual void VirtualFunction082();
    virtual void VirtualFunction083();
    virtual void VirtualFunction084();
    virtual void VirtualFunction085();
    virtual void VirtualFunction086();
    virtual void VirtualFunction087();
    virtual void VirtualFunction088();
    virtual void VirtualFunction089();
    virtual void VirtualFunction090();
    virtual void VirtualFunction091();
    virtual void VirtualFunction092();
    virtual void VirtualFunction093();
    virtual void VirtualFunction094();
    virtual void VirtualFunction095();
    virtual void VirtualFunction096();
    virtual void VirtualFunction097();
    virtual void VirtualFunction098();
    virtual void VirtualFunction099();
    virtual void VirtualFunction100();
    virtual void VirtualFunction101();
    virtual void VirtualFunction102();
    virtual void VirtualFunction103();
    virtual void VirtualFunction104();
    virtual void VirtualFunction105();
    virtual void VirtualFunction106();
    virtual void VirtualFunction107();
    virtual void VirtualFunction108();
    virtual void VirtualFunction109();
    virtual void VirtualFunction110();
    virtual void VirtualFunction111();
    virtual void VirtualFunction112();
    virtual void VirtualFunction113();
    virtual void VirtualFunction114();
    virtual void VirtualFunction115();
    virtual void VirtualFunction116();
    virtual void VirtualFunction117();
    virtual void VirtualFunction118();
    virtual void VirtualFunction119();
    virtual void VirtualFunction120();
    virtual void VirtualFunction121();
    virtual void VirtualFunction122();
    virtual void VirtualFunction123();
    virtual void VirtualFunction124();
    virtual void VirtualFunction125();
    virtual void VirtualFunction126();
    virtual void VirtualFunction127();
    virtual void VirtualFunction128();
    virtual void VirtualFunction129();
    virtual void VirtualFunction130();
    virtual void VirtualFunction131();
    virtual void VirtualFunction132();
    virtual void VirtualFunction133();
    virtual void VirtualFunction134();
    virtual void VirtualFunction135();
    virtual void Set3D(NiAVObject* object, bool queueAttach);
    virtual void VirtualFunction137();
    virtual void VirtualFunction138();
    virtual void VirtualFunction139();
    virtual NiAVObject* Get3D() const;

    bool GetEditorDead() const;

    char unknown08[0x20];
    uint32_t refCount;
    char unknown2C[0xd4];
    ExtraDataList* extraList;
};

class Actor : public TESObjectREFR {
public:
    bool ChangeProcessLevel(PROCESS_TYPE newLevel);
    bool MovetoHigh();
    bool MovetoMiddleHigh();
    bool MovetoMiddleLow();
    bool MovetoLow(bool force);

    BSPointerHandle<Actor> GetHandle() {
        if ((refCount & 0x3ff) == 0) {
            return BSUntypedPointerHandle_21_5_hNull;
        }
        return BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(this);
    }
    PROCESS_TYPE GetCurrentProcessLevel() const {
        return currentProcess ? currentProcess->GetProcessLevel() : PROCESS_TYPE_NONE;
    }

    char unknown108[0x1f8];
    AIProcess* currentProcess;
};

// src: PC_PDB_2019 0x140d8c470
bool Actor::ChangeProcessLevel(PROCESS_TYPE aeProcessLevel)
{
    ChangeProcessLock.Lock();
    bool changed = false;
    if (aeProcessLevel == PROCESS_TYPE_NONE) {
        if (currentProcess) {
            PROCESS_TYPE oldLevel = currentProcess->GetProcessLevel();
            changed = true;
            BSTSingletonSDMBase_pinstanceS_ProcessLists->RemoveReference(GetHandle(), oldLevel);
            Set3D(0, true);
            delete currentProcess;
            currentProcess = 0;
        }
    } else {
        if (!currentProcess) {
            currentProcess = new AIProcess();
            BSTSingletonSDMBase_pinstanceS_ProcessLists->AddReference(GetHandle(), PROCESS_TYPE_LOW);
        }
        PROCESS_TYPE oldLevel = GetCurrentProcessLevel();
        if (oldLevel != aeProcessLevel) {
            if (oldLevel == PROCESS_TYPE_HIGH) {
                if (currentProcess->GetCurrentRetrieveTarget()) {
                    TESObjectREFR* target = currentProcess->GetCurrentRetrieveTarget()->AsReference();
                    if (target) {
                        target->extraList->SetExtraFlag(EXTRA_FLAG_2, false);
                    }
                }
            }
            if ((oldLevel == PROCESS_TYPE_HIGH || oldLevel == PROCESS_TYPE_MIDDLE_HIGH) &&
                (aeProcessLevel == PROCESS_TYPE_MIDDLE_LOW || aeProcessLevel == PROCESS_TYPE_LOW)) {
                if (!GetEditorDead() && Get3D()) {
                    Set3D(0, true);
                }
            }
            switch (aeProcessLevel) {
            case PROCESS_TYPE_HIGH:
                changed = MovetoHigh();
                break;
            case PROCESS_TYPE_MIDDLE_HIGH:
                changed = MovetoMiddleHigh();
                break;
            case PROCESS_TYPE_MIDDLE_LOW:
                changed = MovetoMiddleLow();
                break;
            case PROCESS_TYPE_LOW:
                changed = MovetoLow(false);
                break;
            }
        }
    }
    ChangeProcessLock.Unlock();
    return changed;
}
}   // namespace ns_Actor_ChangeProcessLevel_PROCESS_TYPE

// @f4 0x140d8c870  game/ai/Actor.cpp:35479
#pragma push_macro("VSLOT")
namespace ns_Actor_SetProcessMe {
namespace InterfaceStrings
{
    const BSFixedString& QPauseMenu();
    const BSFixedString& QContainerMenu();
}

class UI;
extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;            // UI::pinstance

class UI
{
public:
    static UI* GetSingleton() { return BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer; }
    bool GetMenuOpen(const BSFixedString& arMenu);
};

extern const float fBS2HkScaleSC_Actor;    // fBS2HkScale
extern const NiPoint3 NiPoint3_ZERO;

// stand-in for the Bethesda hknpWorld subclass (only the members used here)
class hknpBSWorld
{
public:
    void markForWrite();   // markForWrite
    void hknpBSWorld_markForRead();   // markForRead
    void unmarkForWrite();   // unmarkForWrite
    void unmarkForRead();   // unmarkForRead
};

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

// stand-in for the scoped hknpBSWorld access lock (same form as verified 0x141d993f0 / 0x141db6400)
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

#define VSLOT(n) virtual void VirtualSlot##n();

class Actor;

class bhkCharacterController
{
public:
    VSLOT(00) VSLOT(01) VSLOT(02) VSLOT(03) VSLOT(04) VSLOT(05) VSLOT(06) VSLOT(07) VSLOT(08) VSLOT(09)
    VSLOT(10) VSLOT(11) VSLOT(12) VSLOT(13) VSLOT(14) VSLOT(15) VSLOT(16) VSLOT(17) VSLOT(18) VSLOT(19)
    VSLOT(20) VSLOT(21) VSLOT(22) VSLOT(23) VSLOT(24) VSLOT(25) VSLOT(26) VSLOT(27) VSLOT(28) VSLOT(29)
    VSLOT(30) VSLOT(31) VSLOT(32) VSLOT(33) VSLOT(34) VSLOT(35) VSLOT(36) VSLOT(37) VSLOT(38) VSLOT(39)
    VSLOT(40) VSLOT(41) VSLOT(42) VSLOT(43) VSLOT(44) VSLOT(45) VSLOT(46) VSLOT(47) VSLOT(48) VSLOT(49)
    VSLOT(50) VSLOT(51) VSLOT(52) VSLOT(53) VSLOT(54) VSLOT(55) VSLOT(56) VSLOT(57)
    virtual void SetLinearVelocity(const hkVector4f& arVelocity);   // slot 58 (+0x1d0)

    hknpBSWorld* bhkNPCollisionObject_GetWorld();
    bool bhkNPCollisionObject_SetAngularVelocity(const hkVector4f& arVelocity);   // SetAngularVelocity
    void SetImmobile(bool abImmobile);
};

class AIProcess
{
public:
    bhkCharacterController* GetCharController();
    void SetEyeTrackingState(bool abEnable, Actor* apActor);
};

class TESRace
{
public:
    hkUint8 pad000[0x1a0];
    hkUint32 uiFlags;   // 1A0
    bool GetImmobile() const { return (uiFlags >> 9) & 1; }
};

struct pSaveLoadGame_t
{
    hkUint8 pad000[0x360];
    hkUint32 uiFlags;   // 360
};
extern pSaveLoadGame_t* pSaveLoadGame;

// stand-in for NiTFlags<unsigned int, Actor>
template <class T, class OWNER>
class NiTFlags
{
public:
    void SetBit(T uiMask) { m_uFlags |= uiMask; }
    void SetFlag(T uiMask, bool abSet) { if (abSet) m_uFlags |= uiMask; else m_uFlags &= ~uiMask; }
    void ClearBit(T uiMask) { m_uFlags &= ~uiMask; }
    bool GetBit20() const { return (m_uFlags >> 20) & 1; }

    T m_uFlags;
};

class Actor;

class Actor
{
public:
    VSLOT(00) VSLOT(01) VSLOT(02) VSLOT(03) VSLOT(04) VSLOT(05) VSLOT(06) VSLOT(07) VSLOT(08) VSLOT(09)
    VSLOT(10) VSLOT(11) VSLOT(12) VSLOT(13) VSLOT(14) VSLOT(15) VSLOT(16) VSLOT(17) VSLOT(18) VSLOT(19)
    VSLOT(20) VSLOT(21) VSLOT(22) VSLOT(23) VSLOT(24) VSLOT(25) VSLOT(26) VSLOT(27) VSLOT(28) VSLOT(29)
    VSLOT(30) VSLOT(31) VSLOT(32) VSLOT(33) VSLOT(34) VSLOT(35) VSLOT(36) VSLOT(37) VSLOT(38) VSLOT(39)
    VSLOT(40) VSLOT(41) VSLOT(42) VSLOT(43) VSLOT(44) VSLOT(45) VSLOT(46) VSLOT(47) VSLOT(48) VSLOT(49)
    VSLOT(50) VSLOT(51) VSLOT(52) VSLOT(53) VSLOT(54) VSLOT(55) VSLOT(56) VSLOT(57) VSLOT(58) VSLOT(59)
    VSLOT(60) VSLOT(61) VSLOT(62) VSLOT(63) VSLOT(64) VSLOT(65) VSLOT(66) VSLOT(67) VSLOT(68) VSLOT(69)
    VSLOT(70) VSLOT(71) VSLOT(72) VSLOT(73) VSLOT(74) VSLOT(75) VSLOT(76) VSLOT(77) VSLOT(78) VSLOT(79)
    VSLOT(80) VSLOT(81) VSLOT(82) VSLOT(83) VSLOT(84) VSLOT(85) VSLOT(86) VSLOT(87) VSLOT(88) VSLOT(89)
    VSLOT(90) VSLOT(91) VSLOT(92) VSLOT(93) VSLOT(94) VSLOT(95) VSLOT(96) VSLOT(97) VSLOT(98) VSLOT(99)
    virtual void VirtualSlot100();   // +0x320
    VSLOT(101) VSLOT(102) VSLOT(103) VSLOT(104) VSLOT(105) VSLOT(106) VSLOT(107) VSLOT(108) VSLOT(109)
    VSLOT(110) VSLOT(111) VSLOT(112) VSLOT(113) VSLOT(114) VSLOT(115) VSLOT(116) VSLOT(117) VSLOT(118) VSLOT(119)
    VSLOT(120) VSLOT(121) VSLOT(122) VSLOT(123) VSLOT(124) VSLOT(125) VSLOT(126) VSLOT(127) VSLOT(128) VSLOT(129)
    VSLOT(130) VSLOT(131) VSLOT(132) VSLOT(133) VSLOT(134) VSLOT(135) VSLOT(136) VSLOT(137) VSLOT(138) VSLOT(139)
    virtual void* VirtualSlot140();   // +0x460

    void SetProcessMe(bool abFlags, bool abStopVoice);

    hkUint8 pad008[0x2d0 - 0x8];
    NiTFlags<unsigned int, Actor> m_uFlags;   // 2D0
    hkUint8 pad2d4[0x300 - 0x2d4];
    AIProcess* pCurrentProcess;      // 300
    hkUint8 pad308[0x418 - 0x308];
    TESRace* pRace;                  // 418
    bool IsImmobileRace() const { if (pRace) return pRace->GetImmobile(); return false; }
};

// src: PC_PDB_2019 0x140d8c870
void Actor::SetProcessMe(bool abFlags, bool abStopVoice)
{
    m_uFlags.SetFlag(2, abFlags);
    if (abFlags)
    {
        if (m_uFlags.GetBit20())
        {
            m_uFlags.ClearBit(0x100000);
            if (!UI::GetSingleton()->GetMenuOpen(InterfaceStrings::QPauseMenu()) && !UI::GetSingleton()->GetMenuOpen(InterfaceStrings::QContainerMenu()))
                VirtualSlot100();
        }
    }
    else if (abStopVoice)
    {
        m_uFlags.SetBit(0x100000);
        VirtualSlot99();
    }
    if (pCurrentProcess)
    {
        bhkCharacterController* pController = pCurrentProcess->GetCharController();
        if (pController)
        {
            bhkWorldLock lock(pController->bhkNPCollisionObject_GetWorld(), bhkWorldLock::kWrite);
            pController->SetImmobile(!abFlags || IsImmobileRace());
            hkVector4f velocity;
            velocity(0) = fBS2HkScaleSC_Actor * NiPoint3_ZERO.x;
            velocity(1) = fBS2HkScaleSC_Actor * NiPoint3_ZERO.y;
            velocity(2) = fBS2HkScaleSC_Actor * NiPoint3_ZERO.z;
            velocity(3) = 0.0f;
            pController->SetLinearVelocity(velocity);
            pController->bhkNPCollisionObject_SetAngularVelocity(hkVector4f::getZero());
        }
    }
    if (VirtualSlot140())
        pCurrentProcess->SetEyeTrackingState(!((pSaveLoadGame->uiFlags >> 1) & 1), this);
}
}   // namespace ns_Actor_SetProcessMe
#pragma pop_macro("VSLOT")

// @f4 0x140debcb0  bshavok/bhkWorld.h:378
namespace ns_bhkWorld_IsBodyAdded {
struct hknpBodyIdBaseDiscriminant;
struct hknpMotionIdDiscriminant;


class hknpBody {
public:
    enum CollisionFlags {
        BODY_TYPE_MASK = 3,
        ADDITION_PENDING = 0x40000
    };

    bool isAllocated() const { return (m_flags & BODY_TYPE_MASK) != 0; }
    hkUint32 isAdded() const { return m_broadPhaseId + 1; }
    hkUint32 isPendingAddition() const { return m_flags & ADDITION_PENDING; }
    hkTransformf m_transform;
    hkUint32 m_flags;
    hkUint32 m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
    hknpBodyId m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    hkUint32 m_broadPhaseId;
    hkUint16 m_materialId;
    hkUint8 m_qualityId;
    hkUint8 m_timAngle;
    hkUint16 m_maxTimDistance;
    hkUint16 m_maxContactDistance;
    hkUint32 m_indexIntoActiveListOrDeactivatedIslandId;
    hkHalf m_radiusOfComCenteredBoundingSphere;
    hkUint8 m_spuFlags;
    hkUint8 m_shapeSizeDiv16;
    hkPackedUnitVector<4> m_motionToBodyRotation;
    hkUint64 m_userData;
};

class hknpWorld;
class hknpMotionManager;
class hknpBodyManager {
public:
    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody> m_bodies;
};


class hknpWorld : public hkReferencedObject {
public:
    __forceinline hkBool32 isBodyValid(hknpBodyId id) const
    {
        const ReadAccess readAccess(m_threadSafetyCheck);
        return id.isValid() && id.value() < static_cast<hkUint32>(m_bodyManager.m_bodies.getCapacity()) &&
               m_bodyManager.m_bodies[id.value()].isAllocated();
    }

    __forceinline hkBool32 isBodyAdded(hknpBodyId id) const
    {
        const ReadAccess readAccess(m_threadSafetyCheck);
        return isBodyValid(id) && m_bodyManager.m_bodies[id.value()].isAdded();
    }

    const hknpBody& getBody(const hknpBodyId& id) const
    {
        const ReadAccess readAccess(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[id.value()];
    }

private:
    class ReadAccess {
    public:
        explicit ReadAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
        ~ReadAccess() { m_check.releaseReadAccess(); }

    private:
        hknpThreadSafetyCheck& m_check;
    };

    hknpBodyManager m_bodyManager;
    // Body-manager state after the buffer through the world's broad-phase behavior settings.
    hkUint8 m_simulationState[0x660];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

class hknpBSWorld : public hknpWorld {};
class hkTaskQueue;
class bhkIWorldStepListener;
class hkbnpPhysicsInterface;


class bhkWorld : public NiObject {
public:
    bool IsBodyAdded(hknpBodyId bodyId) const;

private:
    struct StepListeners : BSTArrayHeapAllocator, BSTArrayBase {};
    hkRefPtr<hkTaskQueue> spTaskQueue;
    StepListeners StepListenerA;
    hkRefPtr<hkbnpPhysicsInterface> spBehaviorInterface;
    BSReadWriteLock CharProxyManagerLock;
    BSReadWriteLock CharRigidBodyManagerLock;
    BSReadWriteLock StepListenerALock;
    hkVector4f Origin;
    hkRefPtr<hknpBSWorld> spWorldNP;
};

// src: PC_PDB_2019 0x140debcb0
bool bhkWorld::IsBodyAdded(hknpBodyId bodyId) const
{
    return spWorldNP->isBodyAdded(bodyId) || spWorldNP->getBody(bodyId).isPendingAddition();
}
}   // namespace ns_bhkWorld_IsBodyAdded
