// Functions of shared/havok/BGSMotorAction in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSFixedString.h"
#include "NiAVObject.h"
#include "NiRefObject.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include "TESObjectREFR.h"
#include "NiPointer.h"
#include "BSTArray_inst.h"
#include "hknpCollisionTypes.h"
#include "types/bhkNPCollisionObject.h"
#include "types/InitActionI.h"

// @f4 0x140059c20  shared/havok/BGSMotorAction.cpp:495
namespace ns_BGSMotorAction_GetVelForce {

extern void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);

struct ScopedReadLock {
    BSReadWriteLock* m_lock;
    explicit ScopedReadLock(BSReadWriteLock* lock) : m_lock(lock) {
        BSReadWriteLock_LockForRead(m_lock);
    }
    ~ScopedReadLock() {
        if (m_lock) {
            BSReadWriteLock_UnlockRead(m_lock);
        }
    }
};

struct Sub20 {
    uint8_t unk00[0x20];
    __m128 vec20;
};

struct Inner100 {
    uint8_t unk00[8];
    uint8_t sub8[0x18];
    BSReadWriteLock lock20;
};

struct Obj0059c20 {
    uint8_t unk00[0x100];
    Inner100* inner100;
};

extern void* BaseExtraList_GetExtraData(void* sub, uint8_t key);
extern Sub20* ExtraInitActions_Find(void* entry, uint32_t idx);

// src: PC_PDB_2019 0x140059c20
bool LocalFn(Obj0059c20* arReference, __m128* arVelForce) {
    Inner100* inner = arReference->inner100;
    void* e;
    {
        ScopedReadLock guard(&inner->lock20);
        e = BaseExtraList_GetExtraData(inner->sub8, 0x16);
    }
    if (e) {
        Sub20* s = ExtraInitActions_Find(e, 1);
        if (s) {
            *arVelForce = s->vec20;
            return true;
        }
    }
    return false;
}
}   // namespace ns_BGSMotorAction_GetVelForce

// @f4 0x140059df0  shared/havok/BGSMotorAction.cpp:561
namespace ns_BGSMotorAction_IsOn {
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

struct Result
{
    char pad00[0x30];
    uint8_t flag;               // 0x30
};

struct ExtraDataList
{
    char pad00[8];
    char entries[0x18];         // 0x08
    BSReadWriteLock ExtraRWLock;     // 0x20
};

struct Found;
Found* BaseExtraList_GetExtraData(void* entries, uint8_t kind);
Result* ExtraInitActions_Find(Found* found, int arg);

struct TESObjectREFR
{
    char pad00[0x100];
    ExtraDataList* spExtraList;     // 0x100

    bool BGSMotorAction_IsOn();
};

bool TESObjectREFR::BGSMotorAction_IsOn()
{
    ExtraDataList* t = spExtraList;
    Found* found;
    {
        BSAutoWriteLock guard(&t->ExtraRWLock);
        found = BaseExtraList_GetExtraData(t->entries, 0x16);
    }
    if (found)
    {
        Result* r = ExtraInitActions_Find(found, 1);
        if (r && r->flag)
            return true;
    }
    return false;
}
}   // namespace ns_BGSMotorAction_IsOn

// @f4 0x14005a250  shared/havok/BGSMotorAction.cpp:179
namespace ns_BGSMotorAction_FanMotor_ctor_BSFixedString {
// src: PC_PDB_2019 0x14005a250 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class InitActionI
{
public:
    InitActionI() : unk08(0) {}
    virtual ~InitActionI();

    uint64_t unk08;   // 08
};

struct hkRefPtr_BGSMotorAction_Action
{
    hkRefPtr_BGSMotorAction_Action() : unk00(0) {}

    uint64_t unk00;   // 00
};

class BSFixedString
{
public:
    BSFixedString(BSFixedString const&);
    ~BSFixedString();

    uint8_t data[0x8];
};


namespace BGSMotorAction {
class FanMotor : public InitActionI
{
public:
    FanMotor(BSFixedString const&, hkVector4f const&, bool);

    hkRefPtr_BGSMotorAction_Action spAction;   // 10 hkRefPtr<BGSMotorAction::Action>
    BSFixedString Target;   // 18
    hkVector4f VelForce;   // 20 hkVector4f
    bool bOn;   // 30
};
}


BGSMotorAction::FanMotor::FanMotor(BSFixedString const& arTarget, hkVector4f const& arVelForce, bool abOn)
    : spAction(), Target(arTarget), VelForce(*(const __m128*)((const uint8_t*)&arVelForce + 0x0)), bOn(abOn)
{
}
}   // namespace ns_BGSMotorAction_FanMotor_ctor_BSFixedString

// @f4 0x14005aaa0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_BGSMotorAction_FanMotor_InitActionI_Create {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);


// Makes objects of a class derived from Base.  src: modding community (Buffout 4 PDB)
template <class T, class Base>
struct BSTDerivedCreator {
    Base* Create();
};

// BSFixedString::BSFixedString  // src: modding community (Buffout 4 PDB)
void BSFixedString_ctor(void* string);

// A string kept once in the engine's string table.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSFixedString {
    BSFixedString() { BSFixedString_ctor(this); }

    const char* data;
};

// An action run when an object is set up.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class InitActionI {
public:
    InitActionI() : owner(0) {}
    virtual ~InitActionI();

    void* owner;
};

// The default spin axis and speed.  src: reasoned (.rdata)
extern const __m128 xmm_3f8000003f8000000000000000000000;

namespace BGSMotorAction {
// Spins a fan part of an object.  src: RTTI (vtable name); layout src: reasoned
class FanMotor : public InitActionI {
public:
    FanMotor() : node(0), axis(xmm_3f8000003f8000000000000000000000), running(false)
    {
    }
    ~FanMotor();

    void* node;
    BSFixedString nodeName;
    __m128 axis;
    bool running;
};
}

// Allocates and constructs a new BGSMotorAction::FanMotor.  src: modding community (Buffout 4 PDB)
template <>
InitActionI* BSTDerivedCreator<BGSMotorAction::FanMotor, InitActionI>::Create()
{
    void* memory = GetMemoryManager().Allocate(0x40, 0, false);  // sizeof(BGSMotorAction::FanMotor)
    return memory ? new (memory) BGSMotorAction::FanMotor : 0;
}
}   // namespace ns_BSTDerivedCreator_BGSMotorAction_FanMotor_InitActionI_Create

// @f4 0x14005acd0  shared/havok/BGSMotorAction.cpp:237
namespace ns_BGSMotorAction_FanMotor_OnDetach {
inline long AtomicDecrement(volatile long* v)
{
    long count = _InterlockedDecrement(v);
    return count;
}




class BSFlattenedBoneRef {
public:
    BSFlattenedBoneRef() : iIndex(-1) {}
    NiPointer<NiAVObject> spBone;
    int iIndex;
};

class BSFlattenedBoneTree {
public:
    static bool GetBoneByName(NiAVObject* apRoot, const BSFixedString& arName, BSFlattenedBoneRef& arRef);
};

class hknpBSWorld;

class bhkNPCollisionObject {
public:
    static bhkNPCollisionObject* GetbhkNPCollisionObject(NiAVObject* apObject);
};

hknpBSWorld* bhkNPCollisionObject_AccessWorld(bhkNPCollisionObject* apCollisionObject);   // bhkNPCollisionObject::AccessWorld

class TESObjectREFR {
public:
    virtual void v000(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent();
    virtual void v005(); virtual void v006(); virtual void InitializeData(); virtual void ClearData(); virtual void Load();
    virtual void LoadPartial(); virtual void LoadEdit(); virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange();
    virtual void FindInFileFast(); virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile(); virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim(); virtual void GetPlayable();
    virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker(); virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle();
    virtual void QIsLODLandObject(); virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound(); virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject(); virtual void IsMagicItem(); virtual void IsWater();
    virtual void v050(); virtual void v051(); virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy();
    virtual void BelongsInGroup(); virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID();
    virtual void IsParentForm(); virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate(); virtual void Activate();
    virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame(); virtual void GetObjectTemplate(); virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent(); virtual void GetFilledSlots(); virtual void GetFilledSlotsImpl(); virtual void GetDesirability(); virtual void Predestroy();
    virtual void PreModelLoaderQueueing(); virtual void v076(); virtual void v077(); virtual void IsTalking(); virtual void ForceEditorLocation();
    virtual void Update3DPosition(); virtual void UpdateSoundCallBack(); virtual void SetDialoguewithPlayer(); virtual void AddDynamicIdleCRC(); virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef(); virtual void SetFullLODRef(); virtual void GetSequencer(); virtual void QCanUpdateSync(); virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat(); virtual void CheckForCurrentAliasPackage(); virtual void GetCurrentScene(); virtual void SetCurrentScene(); virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch(); virtual void SetExclusiveBranch(); virtual void StopCurrentDialogue(); virtual void FadeCurrentDialogue(); virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue(); virtual void SetActorCause(); virtual void GetActorCause(); virtual void GetActorWidthOrRefDiameter(); virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle(); virtual void GetStartingLocation(); virtual void SetStartingPosition(); virtual void UpdateRefLight(); virtual void RemoveItem();
    virtual void AddWornOutfitImpl(); virtual void AddWornItem(); virtual void v112(); virtual void v113(); virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent(); virtual void UnequipArmorFromSlot(); virtual void RemoveAllObjectsWorn(); virtual void PostRemoveWornObject(); virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags(); virtual void AdjustItemWeight(); virtual void AddObjecttoContainer(); virtual void GetLookingAtLocation(); virtual void GetMagicCaster();
    virtual void GetMagicTarget(); virtual void IsChild(); virtual void GetTemplateActorBase(); virtual void SetTemplateActorBase(); virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode(); virtual void ClampToGround(); virtual void DetachHavok(); virtual void InitHavok(); virtual void Load3D();
    virtual void Release3DRelatedData(); virtual void Set3D(); virtual void ShouldBackgroundClone(); virtual void IsReadyForAttach(); virtual void v139();
    virtual NiAVObject* Get3D() const;   // slot 0x460/8
};

namespace BGSMotorAction {

class Action : public hkReferencedObject {
public:
    bool Detach(hknpBSWorld* apWorld);
};

class InitActionI {
public:
    virtual ~InitActionI();
    virtual unsigned int OnAttach(TESObjectREFR& arReference);
    virtual unsigned int OnDetach(TESObjectREFR& arReference);
    char pad08[0x8];
};

class FanMotor : public InitActionI {
public:
    virtual unsigned int OnDetach(TESObjectREFR& arReference);

    hkRefPtr<Action> spAction;   // 0x10
    BSFixedString Target;        // 0x18
};

// src: PC_PDB_2019 0x14005acd0
unsigned int FanMotor::OnDetach(TESObjectREFR& arReference)
{
    unsigned int uiresult = 5;
    if (spAction) {
        NiAVObject* p3D = arReference.Get3D();
        if (p3D) {
            BSFlattenedBoneRef refData;
            if (BSFlattenedBoneTree::GetBoneByName(p3D, Target, refData)) {
                bhkNPCollisionObject* pcollisionObject =
                    refData.spBone ? bhkNPCollisionObject::GetbhkNPCollisionObject(refData.spBone) : 0;
                if (pcollisionObject) {
                    hknpBSWorld* pworld = bhkNPCollisionObject_AccessWorld(pcollisionObject);
                    if (pworld) {
                        spAction->Detach(pworld);
                        spAction = 0;
                        uiresult = 0;
                    }
                } else {
                    uiresult = 3;
                }
            } else {
                uiresult = 2;
            }
        } else {
            uiresult = 1;
        }
    }
    return uiresult;
}

}
}   // namespace ns_BGSMotorAction_FanMotor_OnDetach

// @f4 0x14005ae00  shared/havok/BGSMotorAction.cpp:186
namespace ns_BGSMotorAction_FanMotor_OnInit {
class hknpBSWorld;
class BSFlattenedBoneRef {
public:
    NiPointer<NiAVObject> spBone;
    int index;
    BSFlattenedBoneRef() : index(-1) {}
};
class BSFlattenedBoneTree {
public:
    static bool GetBoneByName(NiAVObject* apRoot, const BSFixedString& arName, BSFlattenedBoneRef& arRef);
};
hknpBSWorld* bhkNPCollisionObject_AccessWorld(bhkNPCollisionObject* apCollision);

class hknpAction : public hkReferencedObject {
public:
    void* m_world;
    hknpAction() : m_world(0) {}
};

class hknpUnaryAction : public hknpAction {
public:
    hknpBodyId m_bodyId;
    hknpUnaryAction(hknpBodyId aId) : m_bodyId(aId) {}
};

namespace BGSMotorAction {
class Action : public hknpUnaryAction {
public:
    Action(hknpBodyId aId, const hkVector4f& arVel)
        : hknpUnaryAction(aId), VelForce(arVel), bOn(false), bAttached(false) {}
    bool Attach(hknpBSWorld* apWorld);
    hkVector4f VelForce;
    bool bOn;
    bool bAttached;
};
class InitActionI {
public:
    virtual ~InitActionI();
    virtual unsigned int OnInit(TESObjectREFR& arReference) = 0;
    void* pOwner;
};
class FanMotor : public InitActionI {
public:
    virtual unsigned int OnInit(TESObjectREFR& arReference);
    hkRefPtr<Action> spAction;
    BSFixedString Target;
    hkVector4f VelForce;
    bool bOn;
};

// src: PC_PDB_2019 0x14005ae00
unsigned int FanMotor::OnInit(TESObjectREFR& arReference)
{
    // Q4: the shared TESObjectREFR layout omits the Get3D virtual slot.
    typedef NiAVObject* (*Get3DFn)(TESObjectREFR*);
    unsigned int result = 1;
    NiAVObject* root = (*reinterpret_cast<Get3DFn**>(&arReference))[140](&arReference);
    if (root) {
        BSFlattenedBoneRef refData;
        if (BSFlattenedBoneTree::GetBoneByName(root, Target, refData) && refData.spBone) {
            bhkNPCollisionObject* col = bhkNPCollisionObject::GetbhkNPCollisionObject(refData.spBone);
            if (col) {
                hknpBSWorld* world = bhkNPCollisionObject_AccessWorld(col);
                if (world) {
                    if (!spAction) {
                        hknpBodyId id = col->GetBodyId();
                        spAction = new Action(id, VelForce);
                        spAction->bOn = bOn;
                    } else {
                        spAction->VelForce = VelForce;
                        spAction->bOn = bOn;
                    }
                    result = spAction->Attach(world) ? 0 : 4;
                } else {
                    result = 3;
                }
            } else {
                result = 2;
            }
        } else {
            result = 2;
        }
    }
    return result;
}
}
}   // namespace ns_BGSMotorAction_FanMotor_OnInit

// @f4 0x14005b030  shared/havok/BGSMotorAction.cpp:292
namespace ns_BGSMotorAction_FanMotor_Remove {

template <typename T>
struct NiPointer
{
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
        {
            m_pObject->DecRefCount();
        }
    }
};

struct BSFlattenedBoneRef
{
    NiPointer<NiAVObject> spBone;
    int iIndex;

    BSFlattenedBoneRef() : iIndex(-1) {}
};

struct TESObjectREFR_VTable
{
    void* slots[0x460 / 8];
    NiAVObject* (__fastcall* Get3D)(const TESObjectREFR*);
};

struct hknpBSWorld;


namespace BGSMotorAction
{
    enum Errors
    {
        ERR_OK = 0,
        ERR_NO_3D = 1,
        ERR_BAD_TARGET = 2,
        ERR_NO_WORLD = 3,
        ERR_ALREADY_ADDED = 4,
        ERR_NOT_FOUND = 5
    };

    struct Action : public hkReferencedObject
    {
    };

    struct FanMotor : public InitActionI
    {
        mutable hkRefPtr<Action> spAction;
        BSFixedString Target;
        hkVector4f VelForce;
        bool bOn;

        Errors Remove(TESObjectREFR& arReference) const;
    };
}

extern "C" bool BSFlattenedBoneTree_GetBoneByName(NiAVObject*, const BSFixedString&, BSFlattenedBoneRef&) throw();
bhkNPCollisionObject* bhkNPCollisionObject_GetbhkNPCollisionObject(NiAVObject*);
hknpBSWorld* bhkNPCollisionObject_AccessWorld(bhkNPCollisionObject*);
bool BGSMotorAction_Action_Detach(BGSMotorAction::Action*, hknpBSWorld*);

BGSMotorAction::Errors BGSMotorAction::FanMotor::Remove(TESObjectREFR& arReference) const
{
    Errors result = ERR_NOT_FOUND;
    if (spAction)
    {
        result = ERR_NO_3D;
        NiAVObject* p3D = (*(TESObjectREFR_VTable**)&arReference)->Get3D(&arReference);
        if (p3D)
        {
            BSFlattenedBoneRef refData;
            if (BSFlattenedBoneTree_GetBoneByName(p3D, Target, refData))
            {
                if (refData.spBone.m_pObject)
                {
                    bhkNPCollisionObject* pCol = bhkNPCollisionObject_GetbhkNPCollisionObject(refData.spBone.m_pObject);
                    if (pCol)
                    {
                        hknpBSWorld* pWorld = bhkNPCollisionObject_AccessWorld(pCol);
                        if (pWorld)
                        {
                            BGSMotorAction_Action_Detach(spAction, pWorld);
                            result = ERR_OK;
                        }
                        else
                        {
                            result = ERR_NO_WORLD;
                        }
                    }
                }
            }
        }

        spAction = 0;
    }

    return result;
}
}   // namespace ns_BGSMotorAction_FanMotor_Remove
