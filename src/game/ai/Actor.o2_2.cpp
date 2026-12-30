// Functions of game/ai/Actor in the original source (src: PDB 1.10.155).
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiMatrix3.h"
#include "NiBound.h"
#include "BSReadWriteLock.h"
#include <intrin.h>
#include "NiObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "hkPlanarPrelude.h"
#include "TESObjectREFR.h"
#include <string.h>
#include "NiTransform.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include <xmmintrin.h>
#include <stdint.h>
#include <new>
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include <atomic>
#include "Actor.h"
#include <emmintrin.h>
#include <type_traits>
#include "TESForm.h"
#include "shared/Collector.h"
#include "shared/CombatEventT.h"
#include "shared/Descriptor.h"
#include "shared/FlagValue.h"
#include "shared/Form.h"
#include "shared/HandleOwner.h"
#include "shared/LookupKey.h"
#include "shared/ManagedObject.h"
#include "shared/MatchContext.h"
#include "shared/NoOpFunctor.h"
#include "shared/PointerList.h"
#include "shared/PointerPair.h"
#include "shared/ReadWriteLock.h"
#include "shared/ScatterTable.h"
#include "shared/TraversalChildren.h"
#include "shared/TraversalNode.h"
#include "shared/RefCountedObject.h"
#include "NiExtraData.h"
#include "NiObjectNET.h"
#include "NiPointer.h"
#include "NiAVObject.h"
#include "shared/BGSEquipIndex.h"
#include "shared/TESObjectWEAP.h"
#include "BaseFormComponent.h"
#include "BSIntrusiveRefCounted.h"
#include "TESFileContainer.h"
#include "shared/CombatState.h"
#include "shared/CombatInventory.h"
#include "shared/FixedStr.h"
#include "shared/RefCounted.h"
#include "BSPointerHandle.h"
#include "ENUM_FORM_ID.h"
#include "shared/BGSObjectInstance.h"
#include "shared/HandleManager.h"
#include "shared/BSPointerHandleManagerInterface.h"
#include "shared/BSTArrayIterator.h"
#include "BSTArray_inst.h"
#include "BSHandleRefObject.h"
#include "shared/Visitor.h"
#include "shared/Part.h"
#include "fields/Actor.h"
#include "stddef.h"
#include "types/TBO_InstanceData.h"
#include "types/ExtraDataList.h"
#include "types/TESObjectCELL.h"
#include "types/CombatGroup.h"
#include "types/CombatBlackboard.h"
#include "types/CombatBehaviorController.h"
#include "types/CombatAnimationEvent.h"
#include "types/BGSListForm.h"
#include "types/NiRTTI.h"
#include "types/NiNode.h"
#include "types/NiTimeController.h"
#include "types/NiExtraDataContainer.h"
#include "types/EquippedItemData.h"
#include "types/TaskQueueInterface.h"
#include "types/MuzzleFlash.h"
#include "types/ScrapHeap.h"
#include "types/TESObject.h"
#include "types/BGSEquipSlot.h"
#include "types/BipedAnim.h"
#include "types/AimModel.h"
#include "types/EquippedWeaponData.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/FindObjRefIDFunctor.h"
#include "types/BGSKeyword.h"
#include "types/ActorMagicCaster.h"
#include "types/NiCollisionObject.h"
#include "types/ContainerObject.h"
#include "types/TESContainer.h"
#include "types/BGSInventoryEquipSlots.h"
#include "types/ExtraInteraction.h"
#include "AIProcess.h"
#include "enums/BSContainer.h"
#include "enums/BSVisit.h"
#include "types/VATS.h"

// @f4 0x140dc9270  game/ai/Actor.cpp:19032
namespace ns_Actor_lambda_0b9c2137_operator_call {
extern void* hkContainerHeapAllocator_s_alloc;

struct ValueArray {
    uint32_t* items;
    int32_t size;
    uint32_t sizeAndFlags;
};

struct SourceInfo {
    uint32_t flags;
};

struct ResultObject {
    void* unk00;
    uint8_t flag08;
    uint8_t flag09;
    uint16_t unk0a;
    uint32_t unk0c;
    ValueArray* values;
};

void bhkNPCollisionObject_GetBodyId(void* context, uint32_t* value);
bool bhkWorld_IsBodyAdded(void* handle, uint32_t value);
SourceInfo* bhkNPCollisionObject_GetCollisionFilterInfo(void* context, uint32_t* out);
void hkArrayUtil_reserveMore(void* lock, ValueArray* array, uint32_t itemSize);

int Actor_lambda_0b9c2137_operator_call(ResultObject* result, void* apColObj)
{
    uint32_t value;
    uint32_t infoStorage;

    bhkNPCollisionObject_GetBodyId(apColObj, &value);
    if (bhkWorld_IsBodyAdded(result->unk00, value))
        return BSVisit::Continue;

    SourceInfo* info = bhkNPCollisionObject_GetCollisionFilterInfo(apColObj, &infoStorage);
    if (((uint8_t)(info->flags >> 14) & 1) != 0)
        return BSVisit::Continue;

    if (result->flag08 || result->flag09) {
        SourceInfo* other = bhkNPCollisionObject_GetCollisionFilterInfo(apColObj, &infoStorage);
        if ((other->flags & 0x1f00) == 0x1400)
            return BSVisit::Continue;
    }

    ValueArray* array = result->values;
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 4);

    uint32_t* slot = &array->items[array->size];
    if (slot != 0)
        *slot = value;
    ++array->size;

    return BSVisit::Continue;
}
}   // namespace ns_Actor_lambda_0b9c2137_operator_call

// @f4 0x140dc9340  game/ai/Actor.cpp:19278
namespace ns_Actor_lambda_18c83139_operator_call {
void TaskQueueInterface_QueueReparentWeapon(char*, char*, char*, uint32_t, uint8_t);
extern char* TaskQueueInterface_pInstance;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t Actor_lambda_18c83139_operator_call(char* self, char* arEquippedWeapon)
{
    char* value1 = *reinterpret_cast<char**>(arEquippedWeapon);
    if (value1 != 0) {
        uint32_t value2 = *reinterpret_cast<uint32_t*>((arEquippedWeapon + 0x18));
        char* value3 = *reinterpret_cast<char**>(self);
        char* value4 = TaskQueueInterface_pInstance;
        TaskQueueInterface_QueueReparentWeapon(value4, value3, value1, value2, 0x0);
    }
    return BSContainer::Continue;
}
}   // namespace ns_Actor_lambda_18c83139_operator_call

// @f4 0x140dc9390  game/ai/Actor.cpp:19288
namespace ns_Actor_lambda_41326815_operator_call {
// Handles the simple node kinds of an event.  src: reasoned name
extern "C" void Actor_RemoveTorch(void* object, uint32_t value);

// Initialises the node payload from the event.  src: reasoned name
extern "C" void BGSObjectInstance_ctor_TESForm(void* payload, void* node, void* owner);

// Runs the secondary event step.  src: reasoned name
extern "C" void TESObjectREFR_RemoveAmmo(void* object, uint32_t value);

// A reference-counted object with a deleting slot.  src: reasoned name
struct TBO_InstanceData {
    virtual void Delete(uint32_t flags);  // 0x00
    volatile long refCount;               // 0x08
};

// The node payload built for the complex case.  src: reasoned name
struct NodePayload {
    void* node;        // 0x00
    TBO_InstanceData* ref;    // 0x08
};

// The virtual table entry used for the complex case.  src: reasoned name
struct ObjectVTable {
    void* unknown[0xa6];
    void (*Dispatch)(void* object, NodePayload* payload, uint32_t value, bool flag);  // 0x530
};

// The event target object.  src: reasoned name
struct Object {
    ObjectVTable* vtable;  // 0x00
};

// The event node: its kind byte sits at 0x1a.  src: reasoned name
struct EventNode {
    uint8_t pad00[0x1a];
    uint8_t kind;  // 0x1a
};

// The event being handled.  src: reasoned name
struct Event {
    EventNode* node;     // 0x00
    void* owner;         // 0x08
    uint8_t pad10[0x08];
    uint32_t value;      // 0x18
};

// Runs the event against the target object.  src: reasoned name
int32_t Event_Apply(Object** target, Event* arEquippedItem)
{
    EventNode* node = arEquippedItem->node;
    int32_t kind = node->kind;

    switch (kind) {
    case 0x22:
        Actor_RemoveTorch(*target, arEquippedItem->value);
        break;

    case 0x2b: {
        NodePayload payload;
        BGSObjectInstance_ctor_TESForm(&payload, node, arEquippedItem->owner);
        (*target)->vtable->Dispatch(*target, &payload, arEquippedItem->value, true);

        TBO_InstanceData* ref = payload.ref;
        if (ref != NULL) {
            if (_InterlockedDecrement(&ref->refCount) == 0)
                ref->Delete(1);
        }

        TESObjectREFR_RemoveAmmo(*target, arEquippedItem->value);
        break;
    }
    }

    return BSContainer::Continue;
}
}   // namespace ns_Actor_lambda_41326815_operator_call

// @f4 0x140dc95b0  game/ai/Actor.cpp:22032
namespace ns_RemoveCollisionFromChildren_Actor {
class NiNode;
class NiCollisionObject;
class NiTimeController;
class hkTaskQueue;
class hkbnpPhysicsInterface;
class bhkIWorldStepListener;

// src: RTTI
class hknpBSWorld
{
public:
    void markForWrite();
    void unmarkForWrite();
    void hknpBSWorld_markForRead();
    void unmarkForRead();
};







// src: RTTI and modding community
template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    // src: reasoned name for checked slot access
    bool TryGetAt(unsigned int index, const T*& slot) const
    {
        if (index < m_usSize)
        {
            slot = &m_pBase[index];
            return true;
        }
        return false;
    }

private:
    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// src: PC_PDB_2019 0x140dc95b0
class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject>> m_kChildren;
    uint32_t DirtyState;
    float fMeshLODFadeAmount;
};


// src: PC_PDB_2019 0x140dc95b0
class bhkWorld : public NiObject
{
public:
    hkRefPtr<hkTaskQueue> spTaskQueue;
    struct
    {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase array;
    } StepListenerA;
    hkRefPtr<hkbnpPhysicsInterface> spBehaviorInterface;
    BSReadWriteLock CharProxyManagerLock;
    BSReadWriteLock CharRigidBodyManagerLock;
    BSReadWriteLock StepListenerALock;
    hkVector4f Origin;
    hkRefPtr<hknpBSWorld> spWorldNP;
};

// src: reasoned from the collision traversal and its enable flag
struct CollisionEnabledVisitor
{
    bool enabled;
};

void BSVisit_TraverseScenegraphNPCollision_lambda_670f62c2(NiAVObject* root, const CollisionEnabledVisitor& visitor) throw();

// src: PC_PDB_2019 0x141d8bcd0
namespace bhkUtilFunctions
{
bool RemovePhysicsSubSystemFromWorld(NiAVObject& object);
}

// src: modding community
namespace BGSBodyPartDefs
{
enum LIMB_ENUM
{
    LIMB_TORSO = 0,
};
}

// Set when the current thread can skip marking the physics world.
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

// src: PC_PDB_2019 0x140064d40
class bhkAutoWorldMark
{
public:
    enum MarkType
    {
        READ,
        WRITE,
        ALREADY_MARKED,
    };

    bhkAutoWorldMark(const bhkWorld* world, MarkType markType) : m_world(nullptr), m_markType(markType)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            m_world = world ? world->spWorldNP.val() : nullptr;
            if (world && m_world)
            {
                if (m_markType == READ)
                    m_world->hknpBSWorld_markForRead();
                else
                    m_world->markForWrite();
            }
        }
        else
        {
            m_markType = ALREADY_MARKED;
        }
    }

    ~bhkAutoWorldMark()
    {
        if (hknpBSWorld* world = m_world)
        {
            if (m_markType == READ)
                world->unmarkForRead();
            else
                world->unmarkForWrite();
        }
    }

private:
    hknpBSWorld* m_world;
    MarkType m_markType;
};

namespace
{
// src: PC_PDB_2019 0x140dc95b0
bool RemoveCollisionFromChildren(const bhkWorld* apWorld, NiNode& arParent, BGSBodyPartDefs::LIMB_ENUM aeLimb)
{
    bool removed = false;
    if (aeLimb != BGSBodyPartDefs::LIMB_TORSO)
    {
        const auto& children = arParent.m_kChildren;
        const NiPointer<NiAVObject>* slot;
        for (unsigned int index = 0; children.TryGetAt(index, slot); ++index)
        {
            const NiPointer<NiAVObject>& child = *slot;
            if (child && child->m_spCollisionObject)
            {
                bhkUtilFunctions::RemovePhysicsSubSystemFromWorld(*child);
                removed = true;
            }
        }

        bhkAutoWorldMark mark(apWorld, bhkAutoWorldMark::WRITE);
        BSVisit_TraverseScenegraphNPCollision_lambda_670f62c2(&arParent, CollisionEnabledVisitor());
    }
    return removed;
}
}
}   // namespace ns_RemoveCollisionFromChildren_Actor

// @f4 0x140dc96b0  game/ai/Actor.cpp:22040
namespace ns_Actor_lambda_6bdf3dfc_operator_call {
extern "C" {
    void bhkUtilFunctions_RemovePhysicsSubSystemFromWorld(void* param);
}

struct TargetObject {
    void* vtable;
    uint8_t unk_field_08[248];
    uint64_t unk_field_100;
};

struct FlaggedObject {
    void* vtable;
    uint8_t unk_field_08[8];
    uint8_t flag_10;
};

int32_t Actor_lambda_6bdf3dfc_operator_call(FlaggedObject* self, TargetObject* apChild) {
    if (apChild->unk_field_100 != 0) {
        bhkUtilFunctions_RemovePhysicsSubSystemFromWorld(apChild);
        uint8_t* vtable_ptr = (uint8_t*)self->vtable;
        vtable_ptr[0] = 1;
    }
    return BSContainer::Continue;
}
}   // namespace ns_Actor_lambda_6bdf3dfc_operator_call

// @f4 0x140dc96f0  game/ai/Actor.cpp:22054
namespace ns_Actor_lambda_670f62c2_operator_call {
extern "C" void bhkNPCollisionObject_GetCollisionFilterInfo(void* self, void* out);

extern "C" int Actor_lambda_670f62c2_operator_call(void* self, void* obj)
{
    if (obj != nullptr) {
        uint32_t flags;
        bhkNPCollisionObject_GetCollisionFilterInfo(obj, &flags);
        void** vtable = *reinterpret_cast<void***>(obj);
        flags |= 0x4000U;
        typedef void (*Fn)(void*, uint32_t);
        Fn fn = reinterpret_cast<Fn>(vtable[0x30]);
        fn(obj, flags);
    }
    return BSVisit::Continue;
}
}   // namespace ns_Actor_lambda_670f62c2_operator_call

// @f4 0x140dc9740  game/ai/Actor.cpp:22062
namespace ns_Actor_lambda_670f62c2_helper_func_cdecl {
extern "C" void bhkNPCollisionObject_GetCollisionFilterInfo(void* self, uint32_t* out);

extern "C" uint32_t Actor_lambda_670f62c2_helper_func_cdecl(void* self)
{
    if (self != nullptr) {
        uint32_t flags;
        bhkNPCollisionObject_GetCollisionFilterInfo(self, &flags);
        flags |= 0x4000U;
        void** vtable = *reinterpret_cast<void***>(self);
        typedef void (*Fn)(void*, uint32_t);
        Fn fn = reinterpret_cast<Fn>(vtable[0x30]);
        fn(self, flags);
    }
    return BSVisit::Continue;
}
}   // namespace ns_Actor_lambda_670f62c2_helper_func_cdecl

// @f4 0x140dca3e0  game/ai/Actor.cpp:22411
namespace ns_Actor_lambda_bc9255b1_operator_call {
class ActorValueInfo;
class HitData;

// src: PC_PDB_2019 0x140dc9790
class BGSBodyPart {
public:
    // Only the fields used by the limb predicate are mapped here.
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    const ActorValueInfo* actorValue;
    uint64_t : 64;
    uint32_t : 32;
    uint8_t flags;
    uint8_t limb;
};

// src: PC_PDB_2019 0x1402adb60
namespace BGSBodyPartDefs {
enum LIMB_ENUM {
    kTorso = 0
};
}

// src: Paged arena for the limbs already queued for dismemberment.
class LimbArena {
    typedef BGSBodyPartDefs::LIMB_ENUM Limb;

    struct Page {
        Limb limbs[32];
        Page* next;
    };

public:
    struct Iterator {
        Limb* limb;
        Page* page;

        explicit Iterator(Limb* end) : limb(end), page(nullptr) {}
        Iterator(Page* owner, Limb* first) : limb(owner ? first : nullptr), page(owner) {}

    };

    Iterator Begin() const
    {
        return first == last ? End() : Iterator(head, first);
    }

    Iterator End() const
    {
        return Iterator(EndPosition());
    }

    Limb* EndPosition() const
    {
        return EndLimb(tail, last);
    }

private:
    static Limb* EndLimb(Page* page, Limb* limb)
    {
        if (page && limb >= page->limbs + 32) {
            Page* next = page->next;
            if (next)
                limb = next->limbs;
        }
        return limb;
    }

    uint64_t : 64;
    Page* head;
    uint64_t : 64;
    Page* tail;
    uint64_t : 64;
    Limb* last;
    Limb* first;
};

class LimbResultHandler;

// src: PC_PDB_2019 0x140dca3e0
struct lambda_bc9255b12e996b8e22f39a5cd82a7c46 {
    const LimbArena& queuedLimbs;
    const bool& headOnly;
    bool& dismember;
    bool& explode;
    const bool& allowExplosion;
    Actor* actor;
    const HitData& hitData;
    const BGSObjectInstance& weapon;
    const bool& forceDismember;
    const LimbResultHandler& handleResult;

    bool operator()(const BGSBodyPart& arBodyPart) const;
};

void CheckLimbExplodeOrDismember(Actor* actor, const BGSBodyPart* bodyPart, const HitData& hitData,
                                const BGSObjectInstance& weapon, bool forceDismember, bool& explode,
                                bool& dismember); // src: PC_PDB_2019 0x140dc9790
void Actor_lambda_7773402c_operator_call(const LimbResultHandler& handler, const BGSBodyPart& bodyPart, bool explode,
                   bool dismember, bool allowExplosion, bool forceDismember);

// src: PC_PDB_2019 0x140dca3e0
bool lambda_bc9255b12e996b8e22f39a5cd82a7c46::operator()(const BGSBodyPart& arBodyPart) const
{
    if (!arBodyPart.limb || !arBodyPart.actorValue)
        return true;

    const BGSBodyPartDefs::LIMB_ENUM limb = static_cast<BGSBodyPartDefs::LIMB_ENUM>(arBodyPart.limb);
    const LimbArena& arena = queuedLimbs;
    const auto& begin = arena.Begin();
    auto* part = begin.limb;
    auto* page = begin.page;
    const auto* end = arena.EndPosition();
    bool alreadyQueued;
    for (;;) {
        if (part == end) {
            alreadyQueued = false;
            break;
        }
        if (*part == limb) {
            alreadyQueued = true;
            break;
        }
        ++part;
        if (part >= page->limbs + 32) {
            page = page->next;
            if (page)
                part = page->limbs;
        }
    }

    const uint8_t kIsHead = 0x10; // src: Head restriction on additional limb processing.
    const bool canProcess = !headOnly || (arBodyPart.flags & kIsHead) != 0;
    if (!alreadyQueued && canProcess) {
        dismember = alreadyQueued;
        explode = allowExplosion;
        CheckLimbExplodeOrDismember(actor, &arBodyPart, hitData, weapon,
                                    forceDismember, explode, dismember);
        Actor_lambda_7773402c_operator_call(handleResult, arBodyPart, explode, dismember,
                      allowExplosion, forceDismember);
    }
    return true;
}
}   // namespace ns_Actor_lambda_bc9255b1_operator_call

// @f4 0x140dca8b0  game/ai/Actor.cpp:22624
namespace ns_Actor_lambda_dd887424_operator_call {
char* BSClothUtils_CreateClothFor3d(char*, uint32_t, char*, char*);
void BSClothExtraData_SetWorld(char*, char*);
char* BSSkin_Instance_MakeClone(char*, char*);
void BSGeometry_SetSkinInstance(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t Actor_lambda_dd887424_operator_call(char* self, char* apGeom)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x8));
    char* value2 = *reinterpret_cast<char**>((self + 0x10));
    char* result3 = BSClothUtils_CreateClothFor3d(apGeom, 0, (value1 + 0x70), value2);
    if (result3 != 0) {
        char* value4 = *reinterpret_cast<char**>(self);
        if (value4 != 0) {
            char* value5 = *reinterpret_cast<char**>((value4 + 0x148));
            BSClothExtraData_SetWorld(result3, value5);
            char* value7 = *reinterpret_cast<char**>((self + 0x20));
            *value7 = 1;
        }
    }
    char* value10 = *reinterpret_cast<char**>((apGeom + 0x140));
    if (value10 != 0) {
        char* value11 = *reinterpret_cast<char**>((self + 0x18));
        char* result12 = BSSkin_Instance_MakeClone(value10, value11);
        BSGeometry_SetSkinInstance(apGeom, result12);
    }
    return BSVisit::Continue;
}
}   // namespace ns_Actor_lambda_dd887424_operator_call

// @f4 0x140dca930  game/ai/Actor.cpp:22785
namespace ns_Actor_lambda_770c739d_operator_call {
extern unsigned char BSDismember_BSShaderDismembermentExtraData_sTag[];
void NiObjectNET_RemoveExtraData(void*, void*);

int Actor_lambda_770c739d_operator_call(void* apArg1, void* apGeometry)
{
    NiObjectNET_RemoveExtraData(apGeometry, BSDismember_BSShaderDismembermentExtraData_sTag);
    return BSVisit::Continue;
}
}   // namespace ns_Actor_lambda_770c739d_operator_call

// @f4 0x140dca950  game/ai/Actor.cpp:22788
namespace ns_Actor_lambda_770c739d_helper_func_cdecl {
extern unsigned char BSDismember_BSShaderDismembermentExtraData_sTag[];
void NiObjectNET_RemoveExtraData(void*, void*);

int Actor_lambda_770c739d_helper_func_cdecl(void* apGeometry)
{
    NiObjectNET_RemoveExtraData(apGeometry, BSDismember_BSShaderDismembermentExtraData_sTag);
    return BSVisit::Continue;
}
}   // namespace ns_Actor_lambda_770c739d_helper_func_cdecl

// @f4 0x140dca980  game/ai/Actor.cpp:23414
extern int TESReactionForm_GetFactionCombatRelation(void* object, void* data);

// src: reasoned name; resolves the lookup value for a selector, falling back to the selector itself.
// The lookup operates on the field at offset 0x30 of the object.
int ResolveSelectorValue(unsigned int selector, void* object, void* data)
{
    int value = TESReactionForm_GetFactionCombatRelation(&((unsigned char*)object)[0x30], data);
    switch (selector) {
    case 0: return value;
    case 1:
        if (value != 0) return value;
        break;
    case 3:
        if (value == 2) return value;
        break;
    }
    return selector;
}

// @f4 0x140dcac70  game/ai/Actor.cpp:24576
namespace ns_GetVATSPickFilter {
class BSFixedString {
public:
    BSFixedString(const char* text);
    ~BSFixedString();
    void* data;
};

extern uint32_t eFXColliderLayer;
extern void* BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter;
bool bhkCollisionFilter_FindLayerByName(void* table, const BSFixedString& name, uint32_t* out) throw();

uint64_t GetVATSPickFilter()
{
    if (eFXColliderLayer == 0x40) {
        void* table = BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter;
        bool missing = !bhkCollisionFilter_FindLayerByName(table, BSFixedString("L_FXCOLLIDER"), &eFXColliderLayer);
        uint32_t bit = eFXColliderLayer;
        if (missing)
            bit = 0;
        eFXColliderLayer = bit;
    }
    return (1ull << eFXColliderLayer) | 0x1027413631full;
}
}   // namespace ns_GetVATSPickFilter

// @f4 0x140dcad00  game/ai/Actor.cpp:24985
namespace ns_IsCriminalValid {
// The object's virtual table; slot 192 is at +0x600.  src: reasoned name
struct ObjectVtbl {
    void* m_pad000[192];
    bool (*Check)(void* pSelf, bool bFlag);   // +0x600
};

// The object reached through the owner.  src: reasoned name
struct CheckedObject {
    ObjectVtbl* m_pVTable;   // +0x00
    uint8_t m_pad008[8];
    uint32_t m_uField10;     // +0x10
};

// The owner holding the object pointer.  src: reasoned name
struct OwnerObject {
    CheckedObject* m_pField00;   // +0x00
};

// Tests whether the object may be used.  src: reasoned name
bool IsCriminalValid(OwnerObject* aspCriminal)
{
    CheckedObject* pObject = aspCriminal->m_pField00;
    if (!pObject)
        goto accepted;

    {
        uint32_t uFlags = pObject->m_uField10;
        uint8_t bit11 = (uint8_t)(uFlags >> 11) & 1;
        uint8_t bit5 = (uint8_t)(uFlags >> 5) & 1;

        if (bit11 || bit5 || pObject->m_pVTable->Check(pObject, true))
            return false;
    }

accepted:
    return true;
}
}   // namespace ns_IsCriminalValid

// @f4 0x140dcad60  game/ai/Actor.cpp:26205
namespace ns_Actor_lambda_95afeccb_operator_call {
extern "C" {
    void Actor_GetFireNode(void* param_rcx, uint32_t param_edx);
}

struct TargetStruct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
};

int32_t Actor_lambda_95afeccb_operator_call(TargetStruct* self, TargetStruct* arEquippedWeapon)
{
    uint32_t val = arEquippedWeapon->unk18;
    void* target = *(void**)(self);
    Actor_GetFireNode(target, val);
    return BSContainer::Continue;
}
}   // namespace ns_Actor_lambda_95afeccb_operator_call

// @f4 0x140dcad90  game/ai/Actor.cpp:26211
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t Actor_lambda_5e633b69_operator_call(char* self)
{
    char* value1 = *reinterpret_cast<char**>(self);
    char* value2 = *reinterpret_cast<char**>((value1 + 0x58));
    (*reinterpret_cast<void (***)(char*)>((value1 + 0x58)))[1]((value1 + 0x58));
    return 1;
}

// @f4 0x140dcadd0  game/ai/Actor.cpp:26357
namespace ns_Actor_lambda_d9bb3bad_operator_call {
extern "C" void AddUnique_BGSKeyword_BSScrapArrayAllocator_BGSMod_Container(void* object, void** source);

int Actor_lambda_d9bb3bad_operator_call(void** pointer, void* apKeyword)
{
    if (apKeyword != NULL)
    {
        AddUnique_BGSKeyword_BSScrapArrayAllocator_BGSMod_Container(*pointer, &apKeyword);
    }
    return BSContainer::Continue;
}
}   // namespace ns_Actor_lambda_d9bb3bad_operator_call

// @f4 0x140dcae00  game/ai/Actor.cpp:27075
namespace ns_Actor_lambda_df9493e8_operator_call {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t Actor_lambda_df9493e8_operator_call(char* self, char* aspGraph)
{
    char* value1 = *reinterpret_cast<char**>(aspGraph);
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(value1);
        (*reinterpret_cast<void (***)(char*)>(value1))[20](value1);
        char* value4 = *reinterpret_cast<char**>(aspGraph);
        char* value5 = *reinterpret_cast<char**>(value4);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value4))[5](value4, 0);
    }
    return BSContainer::Continue;
}
}   // namespace ns_Actor_lambda_df9493e8_operator_call

// @f4 0x140dcae40  game/ai/Actor.cpp:27082
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t Actor_lambda_df9493e8_helper_func_cdecl(char* aspGraph)
{
    char* value1 = *reinterpret_cast<char**>(aspGraph);
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(value1);
        (*reinterpret_cast<void (***)(char*)>(value1))[20](value1);
        char* value4 = *reinterpret_cast<char**>(aspGraph);
        char* value5 = *reinterpret_cast<char**>(value4);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value4))[5](value4, 0);
    }
    return 1;
}

// @f4 0x140dcaea0  game/ai/Actor.cpp:27096
namespace ns_Actor_lambda_b5b5fd7d_operator_call {
extern __declspec(thread) unsigned char bhkAutoWorldMark_UseEmptyMarks;
extern unsigned char BSClothExtraData_ExtraDataStr;
extern void* bhkNPCollisionObject_GetbhkNPCollisionObject(void* input);
extern void* bhkNPCollisionObject_GetWorld(void* node);
extern void hknpBSWorld_markForWrite(void* object);
extern void hknpBSWorld_unmarkForRead(void* object);
extern void hknpBSWorld_unmarkForWrite(void* object);
extern void bhkNPCollisionObject_ReleaseSystemInstance(void* node);
extern void* NiObjectNET_GetExtraData(void* input, void* type);
extern void BSClothExtraData_SetWorld(void* object, unsigned int flags);

struct OwnershipHandle
{
    void* object;
    unsigned int mode;

};

// src: reasoned name; replaces an ownership handle from an input node and marks the node processed.
int ReplaceOwnershipHandleFromInput(OwnershipHandle** destination, void* apObj)
{
    void* node = bhkNPCollisionObject_GetbhkNPCollisionObject(apObj);
    if (node) {
        void* replacement = bhkNPCollisionObject_GetWorld(node);
        unsigned int mode = 1;
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            if (replacement)
                hknpBSWorld_markForWrite(replacement);
        } else {
            replacement = 0;
            mode = 2;
        }
        OwnershipHandle* handle = *destination;
        if (handle->object != replacement) {
            if (handle->object) {
                if (!handle->mode)
                    hknpBSWorld_unmarkForRead(handle->object);
                else
                    hknpBSWorld_unmarkForWrite(handle->object);
                handle->object = 0;
                handle->mode = 2;
            }
            handle->object = replacement;
            handle->mode = mode;
        } else if (replacement) {
            if (!mode)
                hknpBSWorld_unmarkForRead(replacement);
            else
                hknpBSWorld_unmarkForWrite(replacement);
        }
        bhkNPCollisionObject_ReleaseSystemInstance(node);
        *reinterpret_cast<unsigned short*>(static_cast<char*>(node) + 0x18) |= 0x80;
    }
    void* specialized = NiObjectNET_GetExtraData(apObj, &BSClothExtraData_ExtraDataStr);
    if (specialized)
        BSClothExtraData_SetWorld(specialized, 0);
    return BSVisit::Continue;
}
}   // namespace ns_Actor_lambda_b5b5fd7d_operator_call

// @f4 0x140dcafc0  game/ai/Actor.cpp:27120
namespace ns_Actor_lambda_7144bcd0_operator_call {
extern unsigned char BSClothExtraData_ExtraDataStr[];

void* NiObjectNET_GetExtraData(void*, void*);
void BSClothExtraData_ReleaseInstances(void*);

int Actor_lambda_7144bcd0_operator_call(void*, void* apObj)
{
    void* result = NiObjectNET_GetExtraData(apObj, BSClothExtraData_ExtraDataStr);
    if (result != 0) {
        BSClothExtraData_ReleaseInstances(result);
    }
    return BSVisit::Continue;
}
}   // namespace ns_Actor_lambda_7144bcd0_operator_call

// @f4 0x140dcaff0  game/ai/Actor.cpp:27126
namespace ns_Actor_lambda_7144bcd0_helper_func_cdecl {
char* NiObjectNET_GetExtraData(char*, char*);
void BSClothExtraData_ReleaseInstances(char*);
extern char BSClothExtraData_ExtraDataStr[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t Actor_lambda_7144bcd0_helper_func_cdecl(char* apObj)
{
    char* result1 = NiObjectNET_GetExtraData(apObj, BSClothExtraData_ExtraDataStr);
    if (result1 != 0) {
        BSClothExtraData_ReleaseInstances(result1);
    }
    return BSVisit::Continue;
}
}   // namespace ns_Actor_lambda_7144bcd0_helper_func_cdecl

// @f4 0x140dcb040  game/ai/Actor.cpp:27175
namespace ns_Actor_lambda_ff58aef5_operator_call {
char* NiObjectNET_GetExtraData(char*, char*);
void BSClothExtraData_SetWorld(char*, char*);
extern char BSClothExtraData_ExtraDataStr[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t Actor_lambda_ff58aef5_operator_call(char* self, char* apObj)
{
    char* result1 = NiObjectNET_GetExtraData(apObj, BSClothExtraData_ExtraDataStr);
    if (result1 != 0) {
        char* value2 = *reinterpret_cast<char**>(self);
        BSClothExtraData_SetWorld(result1, value2);
    }
    return BSVisit::Continue;
}
}   // namespace ns_Actor_lambda_ff58aef5_operator_call

// @f4 0x140dcb0a0  game/ai/Actor.cpp:27254
namespace ns_Actor_lambda_c16cb036_operator_call {
// A 32-bit filter word: the low half is kept, the high half is the group.
struct FilterInfo {
    FilterInfo();

    uint32_t low : 16;
    uint32_t group : 16;
};

class bhkNPCollisionObject {
public:
    virtual void Unknown00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void SetSceneGraphObject();
    virtual void UpdateWorldData();
    virtual void Initialize();
    virtual void Convert();
    virtual void LockMotionImpl();
    virtual void SetOwner(void* owner);
    virtual void AddToWorld();
    virtual void RemoveFromWorld();
    virtual void SetFilterInfo(FilterInfo info);

    FilterInfo bhkNPCollisionObject_GetCollisionFilterInfo();
};

// Gives targets an owner and a filter group.
struct GroupAssigner {
    uint32_t Actor_lambda_c16cb036_operator_call(bhkNPCollisionObject* target);

    void* owner;
    uint32_t group;
};

// Sets the target's owner and replaces the group half of its filter word. Always returns 0.
uint32_t GroupAssigner::Actor_lambda_c16cb036_operator_call(bhkNPCollisionObject* apColObj)
{
    apColObj->SetOwner(owner);
    FilterInfo colFilter = apColObj->bhkNPCollisionObject_GetCollisionFilterInfo();
    colFilter.group = group;
    apColObj->SetFilterInfo(colFilter);
    return BSVisit::Continue;
}
}   // namespace ns_Actor_lambda_c16cb036_operator_call

// @f4 0x140dcb110  game/ai/Actor.cpp:27280
namespace ns_Actor_lambda_4f954974_operator_call {
char* bhkNPCollisionObject_GetCollisionFilterInfo(char*, uint64_t*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t Actor_lambda_4f954974_operator_call(char* self, char* apColObj)
{
    uint64_t out1;
    char* result1 = bhkNPCollisionObject_GetCollisionFilterInfo(apColObj, &out1);
    uint32_t value2 = *reinterpret_cast<uint32_t*>(result1);
    uint32_t value3 = value2 & 0x1f00;
    if (value3 != 0x1400) {
        char* value4 = *reinterpret_cast<char**>(apColObj);
        char* value5 = *reinterpret_cast<char**>(self);
        (*reinterpret_cast<void (***)(char*, char*, uint32_t)>(apColObj))[46](apColObj, value5, value3);
    }
    return BSVisit::Continue;
}
}   // namespace ns_Actor_lambda_4f954974_operator_call

// @f4 0x140dcb190  game/ai/Actor.cpp:27297
namespace ns_Actor_lambda_bfcd35c4_operator_call {
// Collision filter produced by GetCollisionFilterInfo.
struct CollisionFilter
{
    unsigned int uiFilter;
};

// bhkNPCollisionObject: the vtable pointer at offset 0, the ref count at
// offset 8, and AddToWorld in vtable slot 0x170. // src: PDB 1.10.155
struct bhkNPCollisionObject
{
    virtual void unused00() {}
    virtual void unused01() {}
    virtual void unused02() {}
    virtual void unused03() {}
    virtual void unused04() {}
    virtual void unused05() {}
    virtual void unused06() {}
    virtual void unused07() {}
    virtual void unused08() {}
    virtual void unused09() {}
    virtual void unused10() {}
    virtual void unused11() {}
    virtual void unused12() {}
    virtual void unused13() {}
    virtual void unused14() {}
    virtual void unused15() {}
    virtual void unused16() {}
    virtual void unused17() {}
    virtual void unused18() {}
    virtual void unused19() {}
    virtual void unused20() {}
    virtual void unused21() {}
    virtual void unused22() {}
    virtual void unused23() {}
    virtual void unused24() {}
    virtual void unused25() {}
    virtual void unused26() {}
    virtual void unused27() {}
    virtual void unused28() {}
    virtual void unused29() {}
    virtual void unused30() {}
    virtual void unused31() {}
    virtual void unused32() {}
    virtual void unused33() {}
    virtual void unused34() {}
    virtual void unused35() {}
    virtual void unused36() {}
    virtual void unused37() {}
    virtual void unused38() {}
    virtual void unused39() {}
    virtual void unused40() {}
    virtual void unused41() {}
    virtual void unused42() {}
    virtual void unused43() {}
    virtual void unused44() {}
    virtual void unused45() {}
    virtual void AddToWorld(bhkNPCollisionObject* world) {}

    unsigned int m_uiRefCount;
};

// bhkNPCollisionObject::GetCollisionFilterInfo // src: PDB 1.10.155
void bhkNPCollisionObject_GetCollisionFilterInfo(bhkNPCollisionObject* obj, CollisionFilter* filter);

// <lambda_bfcd35c467fbc8b3af041e9c5ec6b2e2>::operator() // src: PDB 1.10.155
__int64 Actor_lambda_bfcd35c4_operator_call(bhkNPCollisionObject* apOther, bhkNPCollisionObject* apColObj)
{
    CollisionFilter filter;
    bhkNPCollisionObject_GetCollisionFilterInfo(apColObj, &filter);

    unsigned int bits = filter.uiFilter;
    if ((((unsigned char)(bits >> 14)) & 1u) == 0 &&
        ((unsigned char)apOther->m_uiRefCount == 0 || (bits & 0x1F00u) != 0x1400u))
    {
        apColObj->AddToWorld(*(bhkNPCollisionObject**)apOther);
    }
    return BSVisit::Continue;
}
}   // namespace ns_Actor_lambda_bfcd35c4_operator_call

// @f4 0x140dcb530  game/ai/Actor.cpp:27460
namespace ns_Actor_lambda_4a732a31_operator_call {
struct SourceInfo;

struct NiAVObject {
    virtual void unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unk18();
    virtual void unk20();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(void* arg);
};

struct bhkNPCollisionObject {
    virtual void unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unk18();
    virtual void unk20();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void SetSceneGraphObject();
    virtual void UpdateWorldData();
    virtual void Initialize();
    virtual void Convert();
    virtual void LockMotionImpl();
    virtual void CreateInstance(void* arg);
    virtual void AddToWorld(void* arg);
    virtual void RemoveFromWorld();
    virtual void SetCollisionFilterInfo(uint32_t value);

    uint64_t padding08;
    NiAVObject* m_pkSceneObject;
    uint16_t m_uFlags;
};

struct Object {
    void* unk00;
    uint32_t unk08;
    uint8_t unk0c;
    void* unk10;
    void* unk18;
};
SourceInfo* bhkNPCollisionObject_GetCollisionFilterInfo(void*,uint32_t*);
void bhkNPCollisionObject_SetLinearVelocity(bhkNPCollisionObject* target, void* arg);

int Actor_lambda_4a732a31_operator_call(Object* config, bhkNPCollisionObject* apColObj)
{
    apColObj->CreateInstance(config->unk00);
    apColObj->m_uFlags |= 0x40;

    apColObj->m_pkSceneObject->UpdateWorldData(config->unk18);

    uint32_t value;
    bhkNPCollisionObject_GetCollisionFilterInfo(apColObj, &value);
    value = (value & 0xff80) | (config->unk08 << 16) | 0x20;
    apColObj->SetCollisionFilterInfo(value);

    apColObj->AddToWorld(config->unk00);

    if (config->unk0c != 0)
        bhkNPCollisionObject_SetLinearVelocity(apColObj, config->unk10);

    return BSVisit::Continue;
}
}   // namespace ns_Actor_lambda_4a732a31_operator_call

// @f4 0x140dcb5f0  game/ai/Actor.cpp:27578
namespace ns_Actor_lambda_c3bf1d01_operator_call {
void TESObjectREFR_InitModHavok(char*, char*, char*, uint32_t);
void BipedAnim_InitHavok(char*, uint32_t, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool Actor_lambda_c3bf1d01_operator_call(char* self, char* areBipedObject, char* arBipedObj)
{
    char* value1 = *reinterpret_cast<char**>((arBipedObj + 0x10));
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>((self + 0x8));
        char* value3 = *reinterpret_cast<char**>((arBipedObj + 0x30));
        char* value4 = *reinterpret_cast<char**>(value2);
        TESObjectREFR_InitModHavok(value4, value3, value1, 0);
    }
    char* value6 = *reinterpret_cast<char**>((arBipedObj + 0x30));
    uint32_t value7 = *reinterpret_cast<uint32_t*>(areBipedObject);
    char* value8 = *reinterpret_cast<char**>((self + 0x10));
    BipedAnim_InitHavok(value8, value7, value6);
    return true;
}
}   // namespace ns_Actor_lambda_c3bf1d01_operator_call

// @f4 0x140dcb650  game/ai/Actor.cpp:27673
namespace ns_Actor_lambda_9a100de1_operator_call {
struct RefrInteraction
{
    virtual void unknown000(int);
    virtual void QueuedSync();
    virtual void GetTargetActorHandle();
    virtual void QInteractMethod();
    virtual void CanInteractionTeleport();
    virtual void InitHavok();
    long uiRefCount;
};

struct Holder
{
    RefrInteraction* object;
};

int Actor_lambda_9a100de1_operator_call(void* source, Holder* aspInteraction)
{
    RefrInteraction* object = aspInteraction->object;
    object->InitHavok();
    object = aspInteraction->object;
    if (object != NULL && _InterlockedDecrement(&object->uiRefCount) == 0)
        object->unknown000(1);
    return BSContainer::Continue;
}
}   // namespace ns_Actor_lambda_9a100de1_operator_call

// @f4 0x140dcb690  game/ai/Actor.cpp:27676
namespace ns_Actor_lambda_9a100de1_helper_func_cdecl {
typedef uint64_t code_t(...);

static __forceinline void Help_1(int64_t *& saved)
{
    auto t1 = *(code_t **)(*saved + 0x28);
    (*(t1))(saved);
    long count0 = _InterlockedDecrement((long *)(saved + 1));
    if (!count0)
    {
      (**(code_t **)*saved)(saved, 1);
    }
}

uint64_t Actor_lambda_9a100de1_helper_func_cdecl(int64_t *aspInteraction)
{

  {

    {


      int64_t *saved;
      int64_t *first;
      uint64_t *second;
      first = (int64_t *)*aspInteraction;
      saved = (int64_t *)*aspInteraction;
      if (first != (int64_t *)0x0)
      {
        _InterlockedIncrement((long *)(first + 1));
      }
      {
          int64_t *& saved_in1 = saved;
          auto t1 = *(code_t **)(*saved_in1 + 0x28);
          (*(t1))(saved_in1);
          if (!(_InterlockedDecrement((long *)(saved_in1 + 1))))
          {
            (**(code_t **)*saved_in1)(saved_in1, 1);
          }
      }

      second = (uint64_t *)*aspInteraction;
      if (second != (uint64_t *)0x0)
      {
        int *secondCountAddr;
        secondCountAddr = (int *)(second + 1);
        if (_InterlockedDecrement((long *)secondCountAddr) == 0)
        {
          (**(code_t **)*second)(second, 1);
        }
      }
    }
  }
  return BSContainer::Continue;
}
}   // namespace ns_Actor_lambda_9a100de1_helper_func_cdecl

// @f4 0x140dcb760  game/ai/Actor.cpp:27700
namespace ns_Actor_lambda_547add61_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct bhkNPCollisionObject;
struct Object6;
struct NiAVObject;
struct Object8;

struct Object
{
    Object2* m0;
    Object3* m8;
    Object4* m10;
    Object6* m18;
    void* m20;
    void* m28;
    void* m30;
};

struct Object2
{
    int m0;
};

struct Object3
{
    int m0;
};

struct Object4
{
    int m0;
};

struct bhkNPCollisionObject
{
    virtual void vf0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void vf3();
    virtual void vf4();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void SetSceneGraphObject();
    virtual void UpdateWorldData();
    virtual void Initialize();
    virtual void Convert();
    virtual void LockMotionImpl();
    virtual void CreateInstance();
    virtual void AddToWorld();
    virtual void RemoveFromWorld();
    virtual void SetCollisionFilterInfo(int, int);
    uint8_t pad8[0x8];
    NiAVObject* m_pkSceneObject;
    unsigned short m_uFlags;
};

struct Object6
{
    unsigned char m0;
};

struct NiAVObject
{
    virtual void vf0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void vf3();
    virtual void vf4();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(void*);
    uint8_t pad8[0x8];
    unsigned char m10;
};

struct Object8
{
    int m0;
};

void* hknpBodyManager_setBodyName(void*, int, void*);
void* BSFixedString_QString(void*);
void bhkNPCollisionObject_SetMotionType(void*, int);
Object8* bhkNPCollisionObject_GetBodyId(void*, void*);
void bhkNPCollisionObject_SetLinearVelocity(void*, void*);
void bhkNPCollisionObject_GetCollisionFilterInfo(void*, void*);
bool bhkNPCollisionObject_IsBodyStaticOrKeyframed(void*);

int Actor_lambda_547add61_operator_call(Object* apArg1, bhkNPCollisionObject* apArg2)
{
    int filter;
    int bodyId;
    bhkNPCollisionObject_SetMotionType(apArg2, apArg1->m0->m0);
    bhkNPCollisionObject_GetCollisionFilterInfo(apArg2, &filter);
    Object3* value3 = apArg1->m8;
    int value4 = value3->m0;
    value4 ^= filter;
    value4 &= 0x7f;
    filter ^= value4;
    (&filter)[0] = filter;
    Object4* value7 = apArg1->m10;
    int value8 = value7->m0;
    if (value8 != 0)
    {
        value8 <<= 0x10;
        filter = (uint16_t)filter | value8;
        (&filter)[0] = filter;
    }
    apArg2->SetCollisionFilterInfo(filter, value4);
    if (apArg1->m18->m0 != 0)
    {
        if (!bhkNPCollisionObject_IsBodyStaticOrKeyframed(apArg2))
        {
            apArg2->m_uFlags |= 0x40;
            apArg2->m_pkSceneObject->UpdateWorldData(apArg1->m20);
            bhkNPCollisionObject_SetLinearVelocity(apArg2, apArg1->m28);
        }
    }
    void* result7 = BSFixedString_QString(&apArg2->m_pkSceneObject->m10);
    Object8* result8 = (Object8*)(bhkNPCollisionObject_GetBodyId(apArg2, &bodyId));
    hknpBodyManager_setBodyName(apArg1->m30, result8->m0, result7);
    return BSVisit::Continue;
}
}   // namespace ns_Actor_lambda_547add61_operator_call

// @f4 0x140dcb850  game/ai/Actor.cpp:27893
namespace ns_IsBow {
extern "C" {
extern const char* bowName;
extern uint32_t S87_Actor;
extern char str_Bow;
extern char atexit_anonymous_namespace_IsBow_bowName;
}

struct Object2 {
    uint64_t unk00;
    uint64_t unk08;
    const char* name;
};

struct Object {
    uint8_t unk000[0x128];
    Object2** entries;
    uint16_t unk130;
    uint16_t count;
};

extern "C" void BSFixedString_ctor_char(void* object, const char* text);
extern "C" void atexit_atonexit(void* registry);

extern "C" bool IsBow(Object* pbone)
{
    bool found = false;
    if (pbone) {
        uint32_t flags = S87_Actor;
        uint32_t index = 0;
        uint32_t mask = index + 1;
        while (!found) {
            if (index >= pbone->count)
                break;
            Object2* entry = pbone->entries[index];
            if (entry) {
                if ((flags & mask) == 0) {
                    flags |= mask;
                    S87_Actor = flags;
                    BSFixedString_ctor_char(&bowName, (const char*)&str_Bow);
                    atexit_atonexit(&atexit_anonymous_namespace_IsBow_bowName);
                    flags = S87_Actor;
                }
                if (entry->name == bowName)
                    found = true;
            }
            ++index;
        }
    }
    return found;
}
}   // namespace ns_IsBow

// @f4 0x140dccb90  game/ai/Actor.cpp:30175
namespace ns_Actor_lambda_b23d0e6b_operator_call {
extern "C" void RefrInteraction_GetActor(void* self, void** out);
extern "C" void TESWorldSpace_RemoveFromSky(void* self, void* ptr);
extern "C" void* pPlayer_2;

struct Cls {
    void* unk00;
};

struct Ref {
    void* vtable;
    volatile long refCount;
};

extern "C" int Actor_lambda_b23d0e6b_operator_call(Cls* self, Ref** handle)
{
    void* local = nullptr;
    void* obj = *handle;
    if (obj != nullptr) {
        RefrInteraction_GetActor(obj, &local);
        void* p = local;
        if (p != nullptr) {
            if (p != pPlayer_2) {
                void* v = *reinterpret_cast<void**>(self->unk00);
                TESWorldSpace_RemoveFromSky(v, p);
                p = local;
            }
            if (p != nullptr) {
                Ref* r = reinterpret_cast<Ref*>(reinterpret_cast<uint8_t*>(p) + 0x20);
                long prev = _InterlockedExchangeAdd(&r->refCount, -1);
                if ((prev - 1) & 0x3FF) {
                } else {
                    void** vt = *reinterpret_cast<void***>(r);
                    reinterpret_cast<void(*)(void*)>(vt[1])(r);
                }
            }
        }
    }
    Ref* h = *handle;
    if (h != nullptr) {
        if (_InterlockedDecrement(&h->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(h);
            delete reinterpret_cast<NiRefObject*>(h);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_Actor_lambda_b23d0e6b_operator_call

// @f4 0x140dccc50  game/ai/Actor.cpp:30193
namespace ns_Actor_lambda_f2f103e8_operator_call {
extern "C" void RefrInteraction_GetActor(void* self, void** out);
extern "C" void TESWorldSpace_AddToSky(void* self, void* ptr);
extern "C" void* pPlayer_2;

struct Cls {
    void* unk00;
};

struct Ref {
    void* vtable;
    volatile long refCount;
};

extern "C" int Actor_lambda_f2f103e8_operator_call(Cls* self, Ref** handle)
{
    void* local = nullptr;
    void* obj = *handle;
    if (obj != nullptr) {
        RefrInteraction_GetActor(obj, &local);
        void* p = local;
        if (p != nullptr) {
            if (p != pPlayer_2) {
                void* v = *reinterpret_cast<void**>(self->unk00);
                TESWorldSpace_AddToSky(v, p);
                p = local;
            }
            if (p != nullptr) {
                Ref* r = reinterpret_cast<Ref*>(reinterpret_cast<uint8_t*>(p) + 0x20);
                long prev = _InterlockedExchangeAdd(&r->refCount, -1);
                if ((prev - 1) & 0x3FF) {
                } else {
                    void** vt = *reinterpret_cast<void***>(r);
                    reinterpret_cast<void(*)(void*)>(vt[1])(r);
                }
            }
        }
    }
    Ref* h = *handle;
    if (h != nullptr) {
        if (_InterlockedDecrement(&h->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(h);
            delete reinterpret_cast<NiRefObject*>(h);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_Actor_lambda_f2f103e8_operator_call

// @f4 0x140dccd10  game/ai/Actor.cpp:30663
namespace ns_Actor_lambda_866ea7a0_operator_call {
// The global state the scale is checked against.  src: reasoned name
struct DccState
{
    char pad0[0x40];
    int m_iField40;        // +0x40
    char pad44[0x90 - 0x44];
    void* m_pField90;      // +0x90
};

// The object the update is applied to.  src: reasoned name
struct DccTarget
{
    void* m_pField0;  // +0x00
};

// The global state pointer.  src: reasoned name
extern "C" DccState* BSTSingletonSDMBase_pinstanceS_VATS;

// The default scale.  src: data in the executable
extern "C" float appTimer_fDelta;

// Returns the state's scale factor for the object.  src: reasoned name
extern "C" float VATS_GetUpdateMult(DccState* aState, void* aObject);

// Applies the scale to the destination.  src: reasoned name
extern "C" void MuzzleFlash_Update(void* aDestination, float aScale, void* aObject);

// Applies the object's scale to the destination and reports success.
// src: reasoned name
int Actor_lambda_866ea7a0_operator_call(DccTarget* self, void* apMuzzleFlash)
{
    DccState* state = BSTSingletonSDMBase_pinstanceS_VATS;
    float scale = appTimer_fDelta;

    if (state->m_iField40 == 1 && self->m_pField0 == state->m_pField90)
        scale *= VATS_GetUpdateMult(state, self->m_pField0);

    MuzzleFlash_Update(apMuzzleFlash, scale, self->m_pField0);
    return BSContainer::Continue;
}
}   // namespace ns_Actor_lambda_866ea7a0_operator_call

// @f4 0x140dccda0  game/ai/Actor.cpp:30706
namespace ns_Actor_lambda_23c36457_operator_call {
void AIProcess_RemoveQueuedItem(char*, char*, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t Actor_lambda_23c36457_operator_call(char* self, uint32_t auiStackID)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x8));
    char* value2 = *reinterpret_cast<char**>(self);
    char* value3 = *reinterpret_cast<char**>((value2 + 0x300));
    char* value4 = *reinterpret_cast<char**>((value1 + 0x20));
    AIProcess_RemoveQueuedItem(value3, value4, auiStackID);
    return BSContainer::Continue;
}
}   // namespace ns_Actor_lambda_23c36457_operator_call

// @f4 0x140dccf70  game/ai/Actor.cpp:32711
extern float TWOPI_Actor;
extern float DEG_90_Actor;
extern float DEG_45_Actor;
float fmodf_2(float, float);

unsigned int CalculateIntegerDirection(float afDirection) // src: PDB 1.10.155
{
    float fTwoPi = TWOPI_Actor;
    float fAngle = DEG_45_Actor + afDirection;

    if (fTwoPi >= 0.0f) {
        if (fAngle > fTwoPi) {
            fAngle = fmodf_2(fAngle, fTwoPi);
        }
        else if (!(fAngle >= 0.0f)) {
            fAngle = fmodf_2(fAngle, fTwoPi) + fTwoPi;
        }
    }

    return (unsigned int)(int)(fAngle / DEG_90_Actor);
}

// @f4 0x140dcd0d0  game/ai/Actor.cpp:34032
namespace ns_Actor_lambda_1f3cc53e_operator_call {
struct EffectItem
{
    uint8_t pad00[0x70];
    int32_t flags;
    uint8_t pad74[0x54];
    float magnitudeOffset;
};

struct EffectController
{
    uint8_t pad00[0x10];
    EffectItem* item;
};

struct MagicTarget
{
    virtual void unk00() throw();
    virtual void AddTarget();
    virtual void GetTargetStatsObject();
    virtual void MagicTargetIsActor();
    virtual void IsInvulnerable();
    virtual void InvalidateCommandedActorEffect();
    virtual void CanAddActiveEffect() throw();
    virtual void GetActiveEffectList();
    virtual float notify(void* first, void* second, void* third);
};

class MagicItem;
class TESBoundObject;
struct ActiveEffect
{
    uint8_t pad00[0x48];
    MagicItem* arg48;
    EffectController* controller;
    MagicTarget* callback;
    TESBoundObject* arg60;
    char pad68[0x14];
    float magnitude;
};

struct EffectHolder
{
    ActiveEffect* effect;
};

uint32_t EffectItem_GetDuration(EffectController* controller) throw();
void ActiveEffect_ResetMagnitude_MagicTarget_IPostCreationModification(ActiveEffect* effect, float value, void* actor, void* __restrict modification) throw();
// src: PC_PDB_2019 0x140dcd0d0
int Actor_lambda_1f3cc53e_operator_call(void*, EffectHolder* arspEffect)
{
    ActiveEffect* __restrict effect = (&arspEffect->effect)[0];
    EffectController* controller = (&effect->controller)[0];
    EffectItem* item = (&controller->item)[0];
    float offset = (0x600 & (&item->flags)[0]) == 0 ? (&item->magnitudeOffset)[0] : 0.0f;
    int duration = EffectItem_GetDuration(controller);
    effect = (&arspEffect->effect)[0];
    MagicTarget* callback = (&effect->callback)[0];
    void* arg60 = effect->arg60;
    void* arg50 = effect->controller;
    float value = (float)duration + offset;
    void* arg48 = effect->arg48;
    (&effect->magnitude)[0] = value;
    float notified = callback->notify(arg48, arg50, arg60);
    ActiveEffect_ResetMagnitude_MagicTarget_IPostCreationModification(effect, notified, nullptr, nullptr);
    return BSContainer::Continue;
}
}   // namespace ns_Actor_lambda_1f3cc53e_operator_call

// @f4 0x140dcd1a0  game/ai/Actor.cpp:34203


struct SubData {
    uint8_t pad00[0xc8];
    BGSListForm* listForm;
};

struct OwnerData {
    uint8_t pad00[0x330];
    SubData* sub;
    __forceinline BGSListForm* GetList() const { return sub->listForm; }
};

struct FindFunctor {
    bool* found;
    OwnerData* owner;
};

extern "C" uint32_t Actor_lambda_3c5f421d_operator_call(FindFunctor* self, const TESForm* form) {
    *self->found = form && self->owner->GetList()->GetItemIndex(form) >= 0;
    return *self->found ? 0 : 1;
}

// @f4 0x140dcd220  game/ai/Actor.cpp:34226
namespace ns_Actor_lambda_3c472706_operator_call {
struct Object
{
    char pad00[0x1a];
    uint8_t type;               // 0x1a
};

struct Inner;

struct Data
{
    char pad00[0xb1];
    uint8_t flag;               // 0xb1
    char padb2[0xc8 - 0xb2];
    Inner* inner;     // 0xc8
};

struct Owner
{
    char pad00[0x330];
    Data* data;       // 0x330
};

int BGSListForm_GetItemIndex(Inner* inner, Object* object, Data* data);

class Functor
{
public:
    int Actor_lambda_3c472706_operator_call(Object* object);

    Owner* owner;     // 0x00
    bool* result;               // 0x08
};

int Functor::Actor_lambda_3c472706_operator_call(Object* apForm)
{
    if (apForm && apForm->type == 8)
    {
        Inner* inner = owner->data->inner;
        if (BGSListForm_GetItemIndex(inner, apForm, owner->data) >= 0)
        {
            *result = owner->data->flag == 0;
            return BSContainer::Stop;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_Actor_lambda_3c472706_operator_call

// @f4 0x140dcd370  game/ai/Actor.cpp:35285
namespace ns_GetVelocitySqr {
bool bhkNPCollisionObject_GetLinearVelocity(void* object, float* out);

float GetVelocitySqr(void* apColObj)
{
    __declspec(align(16)) float linVel[4];
    float result = 0.0f;

    if (apColObj != 0)
    {
        if (bhkNPCollisionObject_GetLinearVelocity(apColObj, linVel))
        {
            __m128 values = _mm_load_ps(linVel);
            __m128 squared = _mm_mul_ps(values, values);
            __m128 a = _mm_shuffle_ps(squared, squared, 0);
            __m128 b = _mm_shuffle_ps(squared, squared, 0x55);
            __m128 c = _mm_shuffle_ps(squared, squared, 0xaa);
            __m128 sum = _mm_add_ps(a, b);
            sum = _mm_add_ps(sum, c);
            result = _mm_cvtss_f32(sum);
        }
    }

    return result;
}
}   // namespace ns_GetVelocitySqr

// @f4 0x140dcd490  game/ai/Actor.cpp:35733
namespace ns_GetLifeStateStopsAwakeSound {
class Actor;
struct Arg1;

class Actor
{

public:
	virtual void V0();
	virtual void GetFormComponentType();
	virtual void InitializeDataComponent();
	virtual void ClearDataComponent();
	virtual void InitComponent();
	virtual void V5();
	virtual void V6();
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
	virtual void V50();
	virtual void V51();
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
	virtual void V76();
	virtual void V77();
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
	virtual void V112();
	virtual void V113();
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
	virtual void V139();
	virtual void V140();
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
	virtual void V161();
	virtual void V162();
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
	virtual void V179();
	virtual void V180();
	virtual void V181();
	virtual void V182();
	virtual void OnAddCellPerformQueueReference();
	virtual void DoMoveToHigh();
	virtual void TryMoveToMiddleLow();
	virtual void TryChangeSkyCellActorsProcessLevel();
	virtual void SetDisplayGeometry();
	virtual void TryUpdateActorLastSeenTime();
	virtual void SaveGameTest();
	virtual void GetSaveParentCell();
	virtual void SetParentCell();
	virtual unsigned char IsDead(unsigned int);
	char pad08[0x128];
	unsigned int u130;
};

struct Arg1
{
	char pad00[0x18];
	unsigned char u18;
};

unsigned char GetLifeStateStopsAwakeSound(Actor* arActor, Arg1* arCreatureSounds)
{
	unsigned char r0 = arActor->IsDead(0);
	if (!(unsigned char)r0)
	{
	unsigned int v0 = arActor->u130 & 0x1e0000;
	if ((v0) != 0x60000 || !arCreatureSounds->u18)
	{
	return 0;
	}
	}
	return 1;
}
}   // namespace ns_GetLifeStateStopsAwakeSound

// @f4 0x140dcd500  game/ai/Actor.cpp:36803
namespace ns_Actor_lambda_168a5c8f_operator_call {
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_ActorEquipManager;

// src: PDB 1.10.155
struct TBO_InstanceDataVtbl
{
	void (__fastcall *dtr_TBO_InstanceData)(void *pInstance, int flags);
};

// src: PDB 1.10.155
struct TBO_InstanceData
{
	TBO_InstanceDataVtbl *vtable; // +0
	volatile long refCount;       // +8  BSIntrusiveRefCounted
};

// src: PDB 1.10.155  BSTSmartPointer<TBO_InstanceData,BSTSmartPointerIntrusiveRefCount>
struct TBO_InstanceDataPtr
{
	TBO_InstanceData *pPtr; // +0
};

// src: PDB 1.10.155
class TESForm;
struct BGSObjectInstance
{
	TESForm* pObject;                   // +0
	TBO_InstanceDataPtr spInstanceData; // +8
};

// src: PDB 1.10.155  (TESBoundObject view: only the field used here)
struct TESBoundObjectView
{
	char pad0[0x1a];
	unsigned char cFormType; // +0x1a
};

extern "C" bool TESContainer_ContainerCanHoldForm(TESBoundObjectView *pObj); // TESContainer::ContainerCanHoldForm
extern "C" void BGSObjectInstance_ctor_TESForm(BGSObjectInstance *pInstance, TESBoundObjectView *pObj, void *pData); // BGSObjectInstance::BGSObjectInstance
extern "C" void ActorEquipManager_EquipObject(void *pManager, void *pActor, BGSObjectInstance *pInstance, int a4,
	unsigned int a5, void *a6, bool a7, bool a8, bool a9, bool a10, bool a11); // ActorEquipManager::EquipObject
extern "C" long _InterlockedDecrement(volatile long *pValue);

// <lambda_168a5c8fba40805c2e3f00e60e57a9cb>::operator()  // src: PDB 1.10.155
__int64 Actor_lambda_168a5c8f_operator_call(void **apObj, TESBoundObjectView *a2)
{
	if (a2 != nullptr && TESContainer_ContainerCanHoldForm(a2) && a2->cFormType != 0x2b)
	{
		BGSObjectInstance arObject;
		BGSObjectInstance_ctor_TESForm(&arObject, a2, nullptr);
		ActorEquipManager_EquipObject((void *)BSTSingletonSDMBase_pinstanceS_ActorEquipManager, *apObj, &arObject, 0,
			1u, nullptr, true, false, false, true, false);
		TBO_InstanceData *pPtr = arObject.spInstanceData.pPtr;
		if (pPtr != nullptr)
		{
			long remaining = _InterlockedDecrement(&pPtr->refCount);
			if (remaining == 0)
				pPtr->vtable->dtr_TBO_InstanceData(pPtr, 1);
		}
	}
	return BSContainer::Continue;
}
}   // namespace ns_Actor_lambda_168a5c8f_operator_call

// @f4 0x140dcd5c0  game/ai/Actor.cpp:36826
namespace ns_Actor_lambda_ce679d6a_operator_call {
struct TBO_InstanceData { virtual void Delete(unsigned int); long refs; };
struct Handle {
    void* key; TBO_InstanceData* ref;
    ~Handle() throw() { TBO_InstanceData* r = ref; if (r && _InterlockedDecrement(&r->refs) == 0) r->Delete(1); }
};
struct Entry { void* form; };
int BGSInventoryItem_GetEquippedStackID(Entry*) throw();
void* BGSInventoryItem_GetInstanceData(Entry*, int) throw();
Handle* BGSObjectInstance_ctor_TESForm(Handle*, void*, void*) throw();
void BSTArray_BGSObjectInstance_BSScrapArrayAllocator_Add(void*, Handle*) throw();
struct Caps {
    void* target;
    int Actor_lambda_ce679d6a_operator_call(Entry* e);
};
int Caps::Actor_lambda_ce679d6a_operator_call(Entry* arItem) {
    void* form = arItem->form;
    void* extra = BGSInventoryItem_GetInstanceData(arItem, BGSInventoryItem_GetEquippedStackID(arItem));
    Handle h;
    BSTArray_BGSObjectInstance_BSScrapArrayAllocator_Add(target, BGSObjectInstance_ctor_TESForm(&h, form, extra));
    return BSContainer::Continue;
}
}   // namespace ns_Actor_lambda_ce679d6a_operator_call

// @f4 0x140dcd690  game/ai/Actor.cpp:37500
namespace ns_Actor_lambda_e51f1bf8_operator_call {
// The object that holds the reference pointer.  src: reasoned name
struct ReferenceOwner {
    TESObjectREFR* reference;   // +0x00
};

// Resolves the reference's current target into the out slot and returns it.
// src: traced callee
extern "C" void* TESObjectREFR_GetHandle(TESObjectREFR* reference, void** out);

// Applies the record to the form.  src: traced callee
extern "C" void TESNPC_ScaleSkinBones_BSPointerHandle(void* form, void* target, void* source, void* data, uint8_t flag);

// Releases the queued reference handle.  src: traced callee
extern "C" void TaskQueueInterface_QueueClothScaleSkinBones(void* queue, void* source, TESObjectREFR* reference);
extern "C" void* TaskQueueInterface_pInstance;

// Hands the reference's target to its base form and releases the handle.
// src: reasoned name
void Actor_lambda_e51f1bf8_operator_call(ReferenceOwner* self, void* ap3D, bool aFirstPerson, void* apMap)
{
    TESObjectREFR* reference = self->reference;
    void* form = reference->data.pObjectReference;

    void* target;
    void* resolved = TESObjectREFR_GetHandle(reference, &target);

    TESNPC_ScaleSkinBones_BSPointerHandle(form, resolved, ap3D, apMap, aFirstPerson);

    if (ap3D != NULL)
        TaskQueueInterface_QueueClothScaleSkinBones(TaskQueueInterface_pInstance, ap3D, self->reference);
}
}   // namespace ns_Actor_lambda_e51f1bf8_operator_call

// @f4 0x140dcd720  game/ai/Actor.cpp:37564
namespace ns_Actor_lambda_64299df6_operator_call {
struct Actor_lambda_64299df6_operator_call_Item {
    char unknown0[0x10];
    char name[8];
};

struct Actor_lambda_64299df6_operator_call_Owner {
    void* context;

    int Actor_lambda_64299df6_operator_call(Actor_lambda_64299df6_operator_call_Item* item);
};

extern char FXPickBoneBaseName[];

const char* BSFixedString_QString(const void* string);
Actor_lambda_64299df6_operator_call_Item** BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_Reserve(void* context);

// Records the item in the context's slot when its name starts with the global prefix; always returns zero.
int Actor_lambda_64299df6_operator_call_Owner::Actor_lambda_64299df6_operator_call(Actor_lambda_64299df6_operator_call_Item* apObj)
{
    const char* prefix = BSFixedString_QString(FXPickBoneBaseName);
    const char* compare = BSFixedString_QString(FXPickBoneBaseName);
    const char* text = BSFixedString_QString(apObj->name);
    if (_strnicmp(text, compare, strlen(prefix)) == 0) {
        Actor_lambda_64299df6_operator_call_Item** slot = BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_Reserve(context);
        if (slot) {
            *slot = apObj;
        }
    }
    return BSVisit::Continue;
}
}   // namespace ns_Actor_lambda_64299df6_operator_call

// @f4 0x140dcd7d0  game/ai/Actor.cpp:37700
#pragma push_macro("NIPOINT4_SPECIAL_MEMBERS")
namespace ns_Actor_lambda_16f6f5d8_operator_call {
#define NIPOINT4_SPECIAL_MEMBERS

extern BSFixedString FXPickEndBaseName;  // FXPickEndNode prefix



namespace BSContainer
{
    enum ForEachResult : int { kStop, kContinue };
}

struct PickEndClosure
{
    const NiPoint3* pTranslate;
    const NiMatrix3* pRotate;

    BSContainer::ForEachResult operator()(NiAVObject* apChild) const;
};

static inline NiMatrix3 MakeRotation(__m128 x, __m128 y, __m128 z)
{
    NiMatrix3 result;
    _mm_store_ps(result.m_pEntry[2].m_pt, z);
    _mm_store_ps(result.m_pEntry[1].m_pt, y);
    _mm_store_ps(result.m_pEntry[0].m_pt, x);
    return result;
}

static inline NiMatrix3 InverseRotation(const NiMatrix3& rotation)
{
    NiMatrix3 inverse;
    if (!rotation.Inverse(inverse)) {
        NiMatrix3 zero;
        _mm_store_ps(zero.m_pEntry[0].m_pt, _mm_setzero_ps());
        _mm_store_ps(zero.m_pEntry[1].m_pt, _mm_setzero_ps());
        _mm_store_ps(zero.m_pEntry[2].m_pt, _mm_setzero_ps());
        return zero;
    }
    return MakeRotation(_mm_load_ps(inverse.m_pEntry[0].m_pt),
                        _mm_load_ps(inverse.m_pEntry[1].m_pt),
                        _mm_load_ps(inverse.m_pEntry[2].m_pt));
}

struct AxisValue
{
    __m128 data;
    AxisValue(__m128 v) : data(v) {}
    operator __m128() const { return data; }
    AxisValue operator+(AxisValue v) const { return _mm_add_ps(data, v.data); }
    AxisValue operator*(AxisValue v) const { return _mm_mul_ps(data, v.data); }
    template <int lane> AxisValue splat() const
    {
        return _mm_shuffle_ps(data, data, _MM_SHUFFLE(lane, lane, lane, lane));
    }
};

static inline NiMatrix3 MultiplyRotation(const NiMatrix3& left, const NiMatrix3& right)
{
    NiMatrix3 product;
    AxisValue xAxis(_mm_load_ps(left.m_pEntry[0].m_pt));
    AxisValue yAxis(_mm_load_ps(left.m_pEntry[1].m_pt));
    AxisValue zAxis(_mm_load_ps(left.m_pEntry[2].m_pt));

    AxisValue first(_mm_load_ps(right.m_pEntry[0].m_pt));
    AxisValue second(_mm_load_ps(right.m_pEntry[1].m_pt));
    AxisValue firstX = first.splat<0>() * xAxis;
    _mm_store_ps(product.m_pEntry[0].m_pt,
                 firstX + first.splat<1>() * yAxis + first.splat<2>() * zAxis);

    AxisValue secondX = second.splat<0>() * xAxis;
    _mm_store_ps(product.m_pEntry[1].m_pt,
                 secondX + second.splat<1>() * yAxis + second.splat<2>() * zAxis);

    AxisValue third(_mm_load_ps(right.m_pEntry[2].m_pt));
    AxisValue thirdX = third.splat<0>() * xAxis;
    _mm_store_ps(product.m_pEntry[2].m_pt,
                 third.splat<1>() * yAxis + thirdX + third.splat<2>() * zAxis);
    return product;
}

// The closure holds the translation and rotation by reference.
// src: PC_PDB_2019 0x140dcd7d0
BSContainer::ForEachResult PickEndClosure::operator()(NiAVObject* apChild) const
{
    if (apChild->IsNode() && apChild->m_kName.QString()) {
        const char* pPrefix = FXPickEndBaseName.QString();
        const char* pName = apChild->m_kName.QString();
        if (_strnicmp(pName, pPrefix, FXPickEndBaseName.QLength()) == 0) {
            apChild->m_kLocal.m_Translate = *pTranslate;
            apChild->m_kLocal.m_Rotate =
                MultiplyRotation(InverseRotation(apChild->m_pkParent->m_kWorld.m_Rotate), *pRotate);
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_Actor_lambda_16f6f5d8_operator_call
#pragma pop_macro("NIPOINT4_SPECIAL_MEMBERS")

// @f4 0x140dcda00  game/ai/Actor.cpp:37795
namespace ns_Actor_lambda_2a1e788c_operator_call {
// src: PC_PDB_2019 0x140dcda00

namespace BSContainer {
    enum ForEachResult {
        kContinue = 1,
        kBreak = 0
    };
}

struct TESBoundObject;

typedef struct {
    TESBoundObject* object;
    void* stackData;

    bool IsEquipped(unsigned int a_index = 0) const;
    unsigned int SumStackCounts() const;
} BGSInventoryItem;

typedef struct {
    TESBoundObject* const& target;
    bool& bFound;
    bool& bEquipped;
    uint16_t& count;

    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const;
} ActorInventoryFunctor;

BSContainer::ForEachResult ActorInventoryFunctor::operator()(const BGSInventoryItem& arItem) const
{
    BSContainer::ForEachResult res = BSContainer::kContinue;
    if (arItem.object == target) {
        bFound = true;
        bEquipped = arItem.IsEquipped(0);
        count = (uint16_t)arItem.SumStackCounts();
        res = BSContainer::kBreak;
    }
    return res;
}
}   // namespace ns_Actor_lambda_2a1e788c_operator_call

// @f4 0x140dcda80  bsmain/BSQueuedResourceCollection.h:216
namespace ns_Actor_lambda_8e1bfec2_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool Actor_lambda_8e1bfec2_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB((char*)BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_Actor_lambda_8e1bfec2_operator_call

// @f4 0x140dcdb00  bsmain/BSQueuedResourceCollection.h:216
namespace ns_Actor_lambda_59a4aa66_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool Actor_lambda_59a4aa66_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_Actor_lambda_59a4aa66_operator_call

// @f4 0x140dcdb80  bsmain/BSQueuedResourceCollection.h:216
namespace ns_Actor_lambda_3fef8504_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool Actor_lambda_3fef8504_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_Actor_lambda_3fef8504_operator_call

// @f4 0x140dcdc00  bsmain/BSQueuedResourceCollection.h:216
namespace ns_Actor_lambda_37523073_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool Actor_lambda_37523073_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_Actor_lambda_37523073_operator_call

// @f4 0x140dcdc80  bsmain/BSQueuedResourceCollection.h:216
namespace ns_Actor_lambda_e50f13a3_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_Streamer_RescheduleEntry_BSShaderData(void* apList, void* apObject, unsigned int auiValue);

bool Actor_lambda_e50f13a3_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSShaderData(BSTSingletonSDMBase_pinstanceS_BSMaterialDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_Actor_lambda_e50f13a3_operator_call

// @f4 0x140dcdd10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Actor_lambda_f5c3c0d7_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool Actor_lambda_f5c3c0d7_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_Actor_lambda_f5c3c0d7_operator_call

// @f4 0x140dcdd30  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Actor_lambda_f5c3c0d7_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool Actor_lambda_f5c3c0d7_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_Actor_lambda_f5c3c0d7_helper_func_cdecl

// @f4 0x140dcdd80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Actor_lambda_68cc3d28_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Actor_lambda_68cc3d28_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_Actor_lambda_68cc3d28_operator_call

// @f4 0x140dcddd0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Actor_lambda_68cc3d28_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Actor_lambda_68cc3d28_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_Actor_lambda_68cc3d28_helper_func_cdecl

// @f4 0x140dcde30  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Actor_lambda_911643c5_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Actor_lambda_911643c5_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_Actor_lambda_911643c5_operator_call

// @f4 0x140dcde80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Actor_lambda_911643c5_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Actor_lambda_911643c5_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_Actor_lambda_911643c5_helper_func_cdecl

// @f4 0x140dcdee0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Actor_lambda_2b39db3c_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool Actor_lambda_2b39db3c_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_Actor_lambda_2b39db3c_operator_call

// @f4 0x140dcdf00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Actor_lambda_2b39db3c_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool Actor_lambda_2b39db3c_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
	return true;
}
}   // namespace ns_Actor_lambda_2b39db3c_helper_func_cdecl

// @f4 0x140dcdf30  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Actor_lambda_cd53a065_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool Actor_lambda_cd53a065_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_Actor_lambda_cd53a065_operator_call

// @f4 0x140dcdf50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Actor_lambda_cd53a065_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* apManager, void* apArg);

bool Actor_lambda_cd53a065_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
	return true;
}
}   // namespace ns_Actor_lambda_cd53a065_helper_func_cdecl

// @f4 0x140dce000  game/ai/AIProcess.h:1441
namespace ns_Actor_lambda_16bf7479_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int Actor_lambda_16bf7479_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_Actor_lambda_16bf7479_operator_call

// @f4 0x140dce040  game/ai/AIProcess.h:1453
namespace ns_Actor_lambda_8c842921_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int Actor_lambda_8c842921_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_Actor_lambda_8c842921_operator_call

// @f4 0x140dce0e0  game/ai/AIProcess.h:1453
namespace ns_Actor_lambda_e166874b_operator_call {
struct StackObj40
{
    int m0; // +0x0
    int m4; // +0x4
};

struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    int m18; // +0x18
    int8_t pad1c[0x4];
    void* m20; // +0x20
};

struct Object2
{
    Object3* m0; // +0x0
    int Actor_lambda_e166874b_operator_call(Object* apArg2);
};

struct Object3
{
    void* m0; // +0x0
    Object4* m8; // +0x8
};

struct Object4
{
    void* m0; // +0x0
};

extern void* TaskQueueInterface_pInstance;
void TaskQueueInterface_QueueReparentWeapon(void*, void*, void*, int, unsigned char);
void EquippedWeaponData_ReleaseSounds(void*, int) throw();
void AIProcess_NotifyInventoryEvent(void*, void*);

int Object2::Actor_lambda_e166874b_operator_call(Object* arEquippedItem)
{
    StackObj40 tmp;
    Object3* __restrict value2 = this->m0;
    if (arEquippedItem->m0)
    {
        void* value = this->m0;
        TaskQueueInterface_QueueReparentWeapon(TaskQueueInterface_pInstance, this->m0->m0, arEquippedItem->m0, arEquippedItem->m18, 0);
        value2 = (Object3*)value;
    }
    int value3;
    value3 = arEquippedItem->m18;
    Object4* value4;
    value4 = value2->m8;
    tmp.m0 = 2;
    tmp.m4 = value3;
    AIProcess_NotifyInventoryEvent(value4->m0, &tmp);
    EquippedWeaponData_ReleaseSounds(arEquippedItem->m20, 0);
    return BSContainer::Continue;
}
}   // namespace ns_Actor_lambda_e166874b_operator_call

// @f4 0x140dce170  game/ai/AIProcess.h:1453
namespace ns_Actor_lambda_fd48fa0c_operator_call {
// Visitor step: passes the captured byte value to the visited object's +0x20 member; always continues.
// src: reasoned name unknown; kept as the placeholder.

struct VisitedObject {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
};

void EquippedWeaponData_ReleaseSounds(void* target, uint8_t value);

struct LocalVisitor {
    uint8_t** value;

    uint32_t Actor_lambda_fd48fa0c_operator_call(VisitedObject* object);
};

uint32_t LocalVisitor::Actor_lambda_fd48fa0c_operator_call(VisitedObject* arEquippedItem)
{
    EquippedWeaponData_ReleaseSounds(arEquippedItem->unk20, **value);
    return BSContainer::Continue;
}
}   // namespace ns_Actor_lambda_fd48fa0c_operator_call

// @f4 0x140dce1b0  game/ai/AIProcess.h:1453
namespace ns_Actor_lambda_bc7914cb_operator_call {
struct EventTarget;
void EquippedWeaponData_StopLoopingFireSounds(EventTarget* target);

struct EventData
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    EventTarget* target;
};

struct EventSink
{
    uint32_t Actor_lambda_bc7914cb_operator_call(const EventData* event);
};

// Forwards the event's target and always reports 1 back to the caller.
uint32_t EventSink::Actor_lambda_bc7914cb_operator_call(const EventData* arEquippedItem)
{
    EquippedWeaponData_StopLoopingFireSounds(arEquippedItem->target);
    return BSContainer::Continue;
}
}   // namespace ns_Actor_lambda_bc7914cb_operator_call

// @f4 0x140dce1e0  game/ai/AIProcess.h:1453
namespace ns_Actor_lambda_04f11981_operator_call {
struct Source
{
    uint8_t unknown000[0x20];
    void* unknown020;
};

void EquippedWeaponData_ReleaseSounds(void* object, uint8_t flag);

int Actor_lambda_04f11981_operator_call(void* object, Source* arEquippedItem)
{
    EquippedWeaponData_ReleaseSounds(arEquippedItem->unknown020, 1);
    return BSContainer::Continue;
}
}   // namespace ns_Actor_lambda_04f11981_operator_call

// @f4 0x140dce250  game/ai/AIProcess.h:1441
namespace ns_Actor_lambda_800ab743_operator_call {
void Actor_RemoveTorch(char*, uint32_t, uint8_t, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t Actor_lambda_800ab743_operator_call(char* self, char* arEquippedItem)
{
    char* value1 = *reinterpret_cast<char**>(self);
    char* value2 = *reinterpret_cast<char**>(arEquippedItem);
    uint8_t value3 = *value1;
    uint8_t value4 = *((value2 + 0x1A));
    if (value4 == value3) {
        char* value5 = *reinterpret_cast<char**>((self + 0x8));
        uint32_t value6 = *reinterpret_cast<uint32_t*>((arEquippedItem + 0x18));
        char* value7 = *reinterpret_cast<char**>(value5);
        Actor_RemoveTorch(value7, value6, value3, value2);
    }
    return BSContainer::Continue;
}
}   // namespace ns_Actor_lambda_800ab743_operator_call

// @f4 0x140dce2b0  game/ai/AIProcess.h:1441
namespace ns_Actor_lambda_ff10f3e6_operator_call {
void TaskQueueInterface_QueueAttachTorch(char*, char*, char*, uint32_t);
extern char* TaskQueueInterface_pInstance;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t Actor_lambda_ff10f3e6_operator_call(char* self, char* arEquippedItem)
{
    char* value1 = *reinterpret_cast<char**>(self);
    char* value2 = *reinterpret_cast<char**>(arEquippedItem);
    uint8_t value3 = *value1;
    uint8_t value4 = *((value2 + 0x1A));
    if (value4 == value3) {
        char* value5 = *reinterpret_cast<char**>((self + 0x8));
        uint32_t value6 = *reinterpret_cast<uint32_t*>((arEquippedItem + 0x18));
        char* value7 = TaskQueueInterface_pInstance;
        char* value8 = *reinterpret_cast<char**>(value5);
        TaskQueueInterface_QueueAttachTorch(value7, value8, value2, value6);
    }
    return BSContainer::Continue;
}
}   // namespace ns_Actor_lambda_ff10f3e6_operator_call

// @f4 0x140dce300  game/ai/AIProcess.h:1457
namespace ns_Actor_lambda_377511b3_operator_call {
void AimModel_Update(char*, float);
extern float appTimer_fDelta;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t Actor_lambda_377511b3_operator_call(char* self, char* arEquippedWeapon)
{
    char* value1 = *reinterpret_cast<char**>((arEquippedWeapon + 0x20));
    char* value2 = *reinterpret_cast<char**>((value1 + 0x20));
    if (value2 != 0) {
        float value3 = appTimer_fDelta;
        AimModel_Update(value2, value3);
    }
    return BSContainer::Continue;
}
}   // namespace ns_Actor_lambda_377511b3_operator_call

// @f4 0x140dce350  game/misc/ActorUtils.h:61
namespace ns_Actor_lambda_ca9b9bcf_operator_call {
class TESForm
{
public:
    char pad00[0x1A];
    uint8_t formType;           // 0x1A
};

// The actor's inventory-change listener interface (slot 6 takes the signed count).
class Actor
{
public:
    virtual void Unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk05();
    virtual void OnItemCount(uint32_t type, TESForm* item, float count);    // 0x30
};

class Owner
{
public:
    char pad00[0x58];
    Actor sink;       // 0x58
};

extern float real_3f800000;     // 1.0
extern float real_bf800000;     // -1.0

// Visitor over inventory items: reports each type-0x62 entry's count, negated when removing.
struct CountVisitor
{
    int Actor_lambda_ca9b9bcf_operator_call(TESForm* item, uint32_t count);

    Owner* owner;     // 0x00
    bool* adding;               // 0x08
};

int CountVisitor::Actor_lambda_ca9b9bcf_operator_call(TESForm* apForm, uint32_t auiValue)
{
    if (apForm && apForm->formType == 0x62 && auiValue)
    {
        float sign = *adding ? real_3f800000 : real_bf800000;
        owner->sink.OnItemCount(1, apForm, (float)auiValue * sign);
    }
    return BSContainer::Continue;
}
}   // namespace ns_Actor_lambda_ca9b9bcf_operator_call

// @f4 0x140dce3e0  game/misc/ActorUtils.h:61
extern "C" {
    extern float real_3f800000;
    extern float real_bf800000;
}

struct ActorUtils_lambda_a2a3701d_operator_call_Inner {
    uint8_t unk00[0x58];
};

struct ActorUtils_lambda_a2a3701d_operator_call_Outer {
    ActorUtils_lambda_a2a3701d_operator_call_Inner* inner;
    uint8_t* flag;
};

struct ActorUtils_lambda_a2a3701d_operator_call_Target {
    uint8_t unk00[0x1a];
    uint8_t type;
};

typedef void (*ActorUtils_lambda_a2a3701d_operator_call_VFunc)(void*, int, ActorUtils_lambda_a2a3701d_operator_call_Target*, float);

extern "C" int32_t Actor_lambda_f97533fe_operator_call(ActorUtils_lambda_a2a3701d_operator_call_Outer* self, ActorUtils_lambda_a2a3701d_operator_call_Target* target, uint32_t count)
{
    if (target != nullptr && target->type == 0x62 && count != 0) {
        float scale;
        if (*self->flag != 0) {
            scale = real_3f800000;
        } else {
            scale = real_bf800000;
        }
        ActorUtils_lambda_a2a3701d_operator_call_Inner* inner = self->inner;
        void** vtable = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(inner) + 0x58);
        ActorUtils_lambda_a2a3701d_operator_call_VFunc func = reinterpret_cast<ActorUtils_lambda_a2a3701d_operator_call_VFunc>(vtable[6]);
        float value = static_cast<float>(static_cast<int64_t>(count)) * scale;
        func(reinterpret_cast<uint8_t*>(inner) + 0x58, 1, target, value);
    }
    return 1;
}

// @f4 0x140dce500  shared/misc/BGSInventoryList.h:155
namespace ns_Actor_lambda_c535e4f1_operator_call {
void BGSInventoryItem_Unequip_UnequipObjectFunctor(void*, void*);

int Actor_lambda_c535e4f1_operator_call(void* apArg1, void* arItem)
{
    BGSInventoryItem_Unequip_UnequipObjectFunctor(arItem, *(void**)apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_Actor_lambda_c535e4f1_operator_call

// @f4 0x140dce550  shared/tesforms/world/TESObjectREFR.h:1015
namespace ns_Actor_lambda_36dd7852_operator_call {
struct TESForm {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual unsigned char s48(__int64, __int64, int);
};
struct MagicItem {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58();
    virtual void s59();
    virtual void s60();
    virtual void s61();
    virtual void s62();
    virtual void s63();
    virtual void s64();
    virtual void s65();
    virtual void s66();
    virtual void s67();
    virtual void s68();
    virtual void s69();
    virtual void s70();
    virtual void s71();
    virtual void s72();
    virtual void s73();
    virtual void s74();
    virtual void s75();
    virtual void s76();
    virtual void s77();
    virtual void s78();
    virtual void s79();
    virtual void s80();
    virtual void s81();
    virtual void s82();
    virtual void s83();
    virtual void s84();
    virtual void s85();
    virtual void s86();
    virtual void s87();
    virtual void s88();
    virtual void s89();
    virtual void s90();
    virtual void s91();
    virtual void s92();
    virtual void s93();
    virtual void s94();
    virtual void s95();
    virtual void s96();
    virtual void s97();
    virtual void s98();
    virtual void s99();
    virtual void s100();
    virtual void s101();
    virtual void s102();
    virtual void s103();
    virtual void s104();
    virtual void s105();
    virtual void s106();
    virtual void s107();
    virtual void s108();
    virtual void s109();
    virtual void s110();
    virtual void s111();
    virtual void s112();
    virtual unsigned char s113();
};
static inline void Help_1()
{
    ;
}

static __forceinline void Help_2(unsigned int& v1044, unsigned int& v1004)
{
    Help_1();
    v1044 = (int)(v1004);
}

__forceinline void Help_3(__int64& v1005, __int64& a0, __int64& v1006, __int64& a1)
{
    v1005 = (__int64)(*(__int64*)((char*)((__int64)(a0))));
    v1006 = (__int64)(*(__int64*)((char*)((__int64)(a1)) + 8));
}

static __forceinline bool Cond_1(__int64 v1008)
{
    return v1008 == (__int64)0;
}


int Actor_lambda_36dd7852_operator_call(__int64 self, __int64 apContObj)
{
    unsigned int v1004;
    __int64 v1005;
    __int64 v1006;

    __int64 v1008;
    __int64 v1009;
    __int64 v1010;
    __int64 v1011;
    unsigned char v1017;
    __int64 v1026;
    unsigned char v1032;
    __int64 v1041;
    unsigned int v1044;
    v1004 = (unsigned int)((int)1);
    if ((__int64)(apContObj) == (__int64)0) goto LType;
    Help_3(v1005, self, v1006, apContObj);
    unsigned int v1007;
    v1007 = (unsigned int)(*(int*)((char*)((__int64)(apContObj))));
    *(__int64*)((char*)(v1005)) = (__int64)(v1006);
    v1008 = (__int64)(*(__int64*)((char*)(v1005) + 8));
    if (v1008 == (__int64)0) goto LocalL;
    v1007 = (unsigned int)((v1007 < v1004) ? v1004 : v1007);
    *(int*)((char*)(v1008) + 32) = (int)(v1007);
    LocalL:;
    v1009 = (__int64)(*(__int64*)((char*)((__int64)(self))));
    v1010 = (__int64)((*(__int64*)((char*)((__int64)(self)) + 8)));
    v1011 = (__int64)(*(__int64*)((char*)(v1009)));
    if (v1011 == (__int64)0) goto LCopy;
    (*(__int64*)((char*)(v1011)));
    v1017 = (unsigned char)((TESForm*)(v1011))->s48((__int64)((__int64)(apContObj)), (__int64)(v1005), (int)((int)(v1007)));
    if (v1017 == (unsigned char)0) goto LCopy;
    v1026 = (__int64)(*(__int64*)((char*)(v1009)));
    (*(__int64*)((char*)(v1026)));
    v1032 = (unsigned char)((MagicItem*)(v1026))->s113();
    if (v1032 == (unsigned char)0) goto LCopy;
    v1041 = (__int64)(*(__int64*)((char*)(v1009)));
    *(__int64*)((char*)(v1010)) = (__int64)(v1041);
    v1004 = (unsigned int)((unsigned int)0);

    LCopy:;
    LType:;
    v1044 = (unsigned int)(v1004);
    return (int)((int)(v1044));
}
}   // namespace ns_Actor_lambda_36dd7852_operator_call

// @f4 0x140dce660  game/ai/AIProcess.h:1453
namespace ns_Actor_lambda_f6a63d52_operator_call {
void Actor_AdjustArrowsInQuiver(char*, char*, uint32_t, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t Actor_lambda_f6a63d52_operator_call(char* self, char* arEquippedItem)
{
    char* value1 = *reinterpret_cast<char**>(self);
    char* value2 = *reinterpret_cast<char**>((arEquippedItem + 0x20));
    char* value3 = *reinterpret_cast<char**>(value1);
    char* value4 = *reinterpret_cast<char**>(value3);
    char* value5 = *reinterpret_cast<char**>((value4 + 0xE0));
    char* value6 = *reinterpret_cast<char**>((value2 + 0x10));
    if (value6 == value5) {
        char* value7 = *reinterpret_cast<char**>((value1 + 0x8));
        uint32_t value8 = *reinterpret_cast<uint32_t*>((arEquippedItem + 0x18));
        char* value9 = *reinterpret_cast<char**>(value7);
        char* result10 = (*reinterpret_cast<char* (***)(char*)>(value7))[162](value7);
        char* value11 = *reinterpret_cast<char**>((value1 + 0x8));
        Actor_AdjustArrowsInQuiver(value11, result10, value8, 0);
    }
    return BSContainer::Continue;
}
}   // namespace ns_Actor_lambda_f6a63d52_operator_call

// @f4 0x140dce780  shared/tesforms/world/TESObjectREFR.h:1062
namespace ns_Actor_lambda_01f7d51f_operator_call {
extern "C" bool BGSInventoryItem_IsEquipped_uint(void*, int);
extern "C" int TESObjectREFR_IsObjectStackEquippedFunctor_operator_call(void*, void*);
int Actor_lambda_01f7d51f_operator_call(void** self, void* arItem) {
    if (BGSInventoryItem_IsEquipped_uint(arItem, 0)) {
        return TESObjectREFR_IsObjectStackEquippedFunctor_operator_call(*self, arItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_Actor_lambda_01f7d51f_operator_call

// @f4 0x140dce7e0  game/ai/AIProcess.h:1453
namespace ns_Actor_lambda_89d643fa_operator_call {
struct Object;
struct Type1_0;
struct Arg1;
struct Type3_20;
struct Type4_0;
struct Type5_8;
class Actor;

struct Object
{
	Type1_0* p0;
};

struct Type1_0
{
	Type4_0* p0;
	Type5_8* p8;
	Actor* p10;
};

struct Arg1
{
	char pad00[0x18];
	unsigned int u18;
	char pad1c[0x4];
	Type3_20* p20;
};

struct Type3_20
{
	char pad00[0x10];
	unsigned __int64 u10;
	unsigned int u18;
};

struct Type4_0
{
	unsigned __int64 u0;
};

struct Type5_8
{
	unsigned int u0;
};

class Actor
{

public:
	virtual void V0();
	virtual void GetFormComponentType();
	virtual void InitializeDataComponent();
	virtual void ClearDataComponent();
	virtual void InitComponent();
	virtual void V5();
	virtual void V6();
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
	virtual void V50();
	virtual void V51();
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
	virtual void V76();
	virtual void V77();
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
	virtual void V112();
	virtual void V113();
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
	virtual void V139();
	virtual void V140();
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
	virtual void V161();
	virtual unsigned __int64 V162(Arg1*, unsigned int, Type3_20*);
};

void Actor_AdjustArrowsInQuiver(Actor*, unsigned __int64, unsigned int, unsigned int);

unsigned int Actor_lambda_89d643fa_operator_call(Object* apThis, Arg1* arEquippedItem)
{
	Type3_20* p202 = arEquippedItem->p20;
	Type1_0* v1 = apThis->p0;
	if (p202->u10 == v1->p0->u0)
	{
	unsigned int v2 = p202->u18 < v1->p8->u0 ? p202->u18 : v1->p8->u0;
	p202->u18 = v2;
	v1->p8->u0 = v1->p8->u0 - v2;
	unsigned int u182 = arEquippedItem->u18;
	unsigned __int64 r0 = v1->p10->V162(arEquippedItem, v2, p202);
	Actor_AdjustArrowsInQuiver(v1->p10, r0, u182, 0);
	}
	return BSContainer::Continue;
}
}   // namespace ns_Actor_lambda_89d643fa_operator_call

// @f4 0x140dce8e0  game/ai/AIProcess.h:1453
namespace ns_Actor_lambda_db9b5a7e_operator_call {
extern "C" {
    void EquippedWeaponData_ReleaseSounds(void* param_rcx, uint32_t param_edx);
}

int32_t Actor_lambda_db9b5a7e_operator_call(void* self, void* arEquippedItem)
{
    void* param_rcx_ptr = *(void**)((uint8_t*)arEquippedItem + 0x20);
    EquippedWeaponData_ReleaseSounds(param_rcx_ptr, 0);
    return BSContainer::Continue;
}
}   // namespace ns_Actor_lambda_db9b5a7e_operator_call

// @f4 0x140dce970  shared/tesforms/world/TESObjectREFR.h:1062
namespace ns_Actor_lambda_346f0c03_operator_call {
extern "C" bool BGSInventoryItem_IsEquipped_uint(void*, int);
extern "C" int CalcEquippedWeightFunctor_operator_call(void*, void*);
int Actor_lambda_346f0c03_operator_call(void** self, void* arItem) {
    if (BGSInventoryItem_IsEquipped_uint(arItem, 0)) {
        return CalcEquippedWeightFunctor_operator_call(*self, arItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_Actor_lambda_346f0c03_operator_call

// @f4 0x140dcea50  shared/tesforms/world/TESObjectREFR.h:1015
namespace ns_Actor_lambda_dc0542dd_operator_call {
namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

class BGSInventoryItem;

class TESBoundObject;
class FindObjRefIDFunctor {
public:
    TESBoundObject* pTargetObject;
    uint32_t uiRefID;
    bool bFound;

    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem);
};

struct ContainerObject {
    int32_t iCount;
    TESBoundObject* pObj;
};

struct Stack {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t uiCount;
};

class BGSInventoryItem {
public:
    void* pObject;
    Stack* spStackData;

    void Set(uint32_t auiCount, void* apObj) {
        pObject = apObj;
        if (spStackData) {
            if (auiCount < 1) {
                auiCount = 1;
            }
            spStackData->uiCount = auiCount;
        }
    }

    template <class T>
    BSContainer::ForEachResult ForEachExtraList(T& arFunctor) const;
};

inline BSContainer::ForEachResult FindObjRefIDFunctor::operator()(const BGSInventoryItem& arItem)
{
    if (arItem.pObject == pTargetObject) {
        if (uiRefID != 0) {
            arItem.ForEachExtraList(*this);
        } else {
            bFound = true;
        }
    }
    return bFound ? BSContainer::kStop : BSContainer::kContinue;
}

struct FindObjRefIDLambda {
    BGSInventoryItem* pItem;
    FindObjRefIDFunctor* pFunctor;

    BSContainer::ForEachResult Actor_lambda_dc0542dd_operator_call(ContainerObject* apContObj) const;
};

BSContainer::ForEachResult FindObjRefIDLambda::Actor_lambda_dc0542dd_operator_call(ContainerObject* apContObj) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    if (apContObj) {
        pItem->Set(static_cast<uint32_t>(apContObj->iCount), apContObj->pObj);
        eResult = (*pFunctor)(*pItem);
    }

    return eResult;
}
}   // namespace ns_Actor_lambda_dc0542dd_operator_call

// @f4 0x140dceb10  game/ai/AIProcess.h:1453
namespace ns_Actor_lambda_3560a192_operator_call {
void TaskQueueInterface_QueueReparentWeapon(char*, char*, char*, uint32_t, uint8_t);
extern char* TaskQueueInterface_pInstance;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t Actor_lambda_3560a192_operator_call(char* self, char* arEquippedItem)
{
    char* value1 = *reinterpret_cast<char**>(arEquippedItem);
    char* value2 = *reinterpret_cast<char**>(self);
    if (value1 != 0) {
        char* value3 = *reinterpret_cast<char**>((value2 + 0x8));
        uint32_t value4 = *reinterpret_cast<uint32_t*>((arEquippedItem + 0x18));
        char* value5 = *reinterpret_cast<char**>(value2);
        uint8_t value6 = *value3;
        char* value7 = TaskQueueInterface_pInstance;
        TaskQueueInterface_QueueReparentWeapon(value7, value5, value1, value4, value6);
    }
    return BSContainer::Continue;
}
}   // namespace ns_Actor_lambda_3560a192_operator_call

// @f4 0x140dceb90  game/ai/Actor.h:3135
namespace ns_Actor_lambda_8d7d4a04_operator_call {
// src: reasoned names based on the equipped weapon and actor operations.
struct WeaponClassification
{
    uintptr_t unknown00;
    uintptr_t unknown08;
    uintptr_t unknown10;
    uintptr_t unknown18;
    uintptr_t unknown20;
    uintptr_t unknown28;
    uintptr_t unknown30;
    unsigned weaponType;
};


class TESForm;
class TBO_InstanceData;
class BGSEquipSlot;
struct EquippedWeapon
{
    const TESForm* object;
    const TBO_InstanceData* instanceData;
    const BGSEquipSlot* equippedData;
    BGSEquipIndex equipIndex;
    unsigned stackID;
    const WeaponClassification* classification;
};

class Actor;
class BipedAnimPointer;

struct ActorDispatch
{
    enum Slot
    {
        GetCurrentBiped = 162,
        DetachArrow = 237
    };

    typedef void (*Entry)();
    typedef const BipedAnimPointer& (*GetCurrentBipedFn)(const Actor*);
    typedef void (*DetachArrowFn)(Actor*, const BipedAnimPointer&, BGSEquipIndex);

    Entry entries[DetachArrow + 1];
};

class Actor
{
public:
    const ActorDispatch* dispatch;
};

struct VisitEquippedWeapon
{
    bool& hasMeleeWeapon;
    Actor*& actor;

    int operator()(const EquippedWeapon& arEquippedWeapon) const;
};

// src: PC_PDB_2019 0x140dceb90
int VisitEquippedWeapon::operator()(const EquippedWeapon& arEquippedWeapon) const
{
    bool& hasMeleeWeapon = this->hasMeleeWeapon;
    const unsigned weaponType = arEquippedWeapon.classification->weaponType;
    hasMeleeWeapon = hasMeleeWeapon || weaponType - 1 <= 5;

    if (weaponType != 0)
    {
        const BGSEquipIndex equipIndex = arEquippedWeapon.equipIndex;
        Actor*& equippedActor = actor;
        if (weaponType - 9 <= 2)
        {
            const ActorDispatch& dispatch = *equippedActor->dispatch;
            reinterpret_cast<ActorDispatch::DetachArrowFn>(
                dispatch.entries[ActorDispatch::DetachArrow])(
                    equippedActor,
                    reinterpret_cast<ActorDispatch::GetCurrentBipedFn>(
                        dispatch.entries[ActorDispatch::GetCurrentBiped])(equippedActor),
                    equipIndex);
        }
    }
    return 1;
}
}   // namespace ns_Actor_lambda_8d7d4a04_operator_call

// @f4 0x140dcec50  game/ai/AIProcess.h:1453
namespace ns_Actor_lambda_b991f485_operator_call {


// src: reasoned layout of an equipped weapon and its instance data
class EquippedItem
{
public:
    const TESObjectWEAP* weapon;
    TBO_InstanceData* instanceData;
    EquippedItemData* equippedData;
    BGSEquipIndex equipIndex;
};


extern TaskQueueInterface* TaskQueueInterface_pInstance;

// src: reasoned result of visiting one equipped item
namespace BSContainer
{
enum ForEachResult
{
    kStop,
    kContinue
};
}

class lambda_b991f485a86890ff344c9059e3e9c16e
{
public:
    BSContainer::ForEachResult operator()(const EquippedItem& arEquippedItem) const;

private:
    Actor* const* actor;
};

// src: PC_PDB_2019 0x140dcec50
BSContainer::ForEachResult
lambda_b991f485a86890ff344c9059e3e9c16e::operator()(const EquippedItem& arEquippedItem) const
{
    const TESObjectWEAP* weapon = arEquippedItem.weapon;
    if (weapon)
    {
        struct ReparentRequest
        {
            Actor* actor;
            const TESObjectWEAP* weapon;
            BGSEquipIndex index;
        };
        const ReparentRequest request = { *actor, weapon, arEquippedItem.equipIndex };
        TaskQueueInterface_pInstance->QueueReparentWeapon(request.actor, request.weapon, request.index, false);
    }
    return BSContainer::kContinue;
}
}   // namespace ns_Actor_lambda_b991f485_operator_call

// @f4 0x140dcecf0  game/ai/AIProcess.h:1453
namespace ns_Actor_lambda_0024e561_operator_call {
struct Owner;

// src: reasoned name
struct Item {
    char unknown000[0x18];
    uint32_t id;
};

void Actor_GetFireNode(Owner* owner, uint32_t id);

// Hands each item's id to the captured owner; always continues.
int Actor_lambda_0024e561_operator_call(Owner*** capture, const Item* arEquippedItem)
{
    Actor_GetFireNode(**capture, arEquippedItem->id);
    return BSContainer::Continue;
}
}   // namespace ns_Actor_lambda_0024e561_operator_call

// @f4 0x140dced40  shared/ai/ActorValue.h:345
namespace ns_Actor_lambda_90a2a01d_operator_call {
struct Actor
{
    virtual void Slot0();
    virtual void GetFormComponentType();
};

struct Inner
{
    char pad[0x58];
    Actor sub;
};

struct Kind
{
    int type;
};

struct Target
{
    char pad[0x16c];
    uint32_t flags;
    int type;
    inline bool IsBit1() const { return (flags >> 1) & 1; }
};

struct Owner
{
    Kind* kind;
    Inner** target;

    int Actor_lambda_90a2a01d_operator_call(Target* obj);
};

int Owner::Actor_lambda_90a2a01d_operator_call(Target* apForm)
{
    if (apForm)
    {
        int t = kind->type;
        if (t == 10 || apForm->type == t)
        {
            if (!apForm->IsBit1())
                (*target)->sub.GetFormComponentType();
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_Actor_lambda_90a2a01d_operator_call

// @f4 0x140dceda0  game/ai/AIProcess.h:1724
namespace ns_Actor_lambda_a0726c5a_operator_call {
struct Context;

// src: reasoned name
struct Object {
    char unknown000[0x18];
    uint32_t kind;
};

struct Pair {
    void* unknown000;
    Object* object;
};

void ActorKnowledge_CalculateFightReaction(Object* object);

// Handles objects of kind 4; always continues.
int Actor_lambda_a0726c5a_operator_call(Context* context, const Pair* arData)
{
    Object* object = arData->object;
    if (object->kind == 4)
        ActorKnowledge_CalculateFightReaction(object);
    return BSContainer::Continue;
}
}   // namespace ns_Actor_lambda_a0726c5a_operator_call

// @f4 0x140dcede0  game/ai/combat/Projectile.h:361
namespace ns_Actor_lambda_f0df1c2c_operator_call {
uint8_t Projectile_Manager_IsProjectileCellAttached(char*);
uint32_t Actor_lambda_efdc1428_operator_call(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t Actor_lambda_f0df1c2c_operator_call(char* self, char* aspProjectile)
{
    uint8_t result1 = Projectile_Manager_IsProjectileCellAttached(aspProjectile);
    if (result1 != 0) {
        char* value2 = *reinterpret_cast<char**>(self);
        return Actor_lambda_efdc1428_operator_call(value2, aspProjectile);
    }
    return BSContainer::Continue;
}
}   // namespace ns_Actor_lambda_f0df1c2c_operator_call

// @f4 0x140dcee40  game/ai/AIProcess.h:1458
namespace ns_Actor_lambda_299ca26b_operator_call {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct ReferenceHolder
{
    TESObjectREFR* reference;
};

struct Source
{
    ReferenceHolder* referenceHolder;
};


struct FlashHolder
{
    uint8_t unknown000[0x28];
    MuzzleFlash* flash;
};

struct Actor
{
    uint8_t unknown000[0x20];
    FlashHolder* holder;
};

class VATS
{
public:
    uint8_t unknown000[0x40];
    uint32_t eMode;
    uint8_t unknown044[0x4c];
    TESObjectREFR* target;

    float GetUpdateMult(const TESObjectREFR* reference) const;
};

extern VATS* BSTSingletonSDMBase_pinstanceS_VATS;
extern const float appTimer_fDelta;

int Actor_lambda_299ca26b_operator_call(Source* source, Actor* arEquippedWeapon)
{
    FlashHolder* holder = arEquippedWeapon->holder;
    MuzzleFlash* flash = holder->flash;
    if (flash != NULL)
    {
        ReferenceHolder* referenceHolder = source->referenceHolder;
        VATS* vats = BSTSingletonSDMBase_pinstanceS_VATS;
        float delta = appTimer_fDelta;
        if (vats->eMode == ::VATS::VATS_PLAYBACK && referenceHolder->reference == vats->target)
            delta = delta * vats->GetUpdateMult(referenceHolder->reference);
        flash->Update(delta, referenceHolder->reference);
    }
    return BSContainer::Continue;
}
}   // namespace ns_Actor_lambda_299ca26b_operator_call

// @f4 0x140dcef30  shared/tesforms/world/TESObjectREFR.h:1062
namespace ns_Actor_lambda_3d1c463c_operator_call {
uint8_t BGSInventoryItem_IsEquipped_uint(char*, uint32_t);
uint32_t ActorUtils_ArmorRatingVisitorBase_operator_call(char*, char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t Actor_lambda_3d1c463c_operator_call(char* self, char* arItem, uint32_t arg2)
{
    uint8_t result1 = BGSInventoryItem_IsEquipped_uint(arItem, 0);
    if (result1 != 0) {
        char* value2 = *reinterpret_cast<char**>(self);
        uint32_t value3 = arg2 | 0xffffffff;
        return ActorUtils_ArmorRatingVisitorBase_operator_call(value2, arItem, value3);
    }
    return BSContainer::Continue;
}
}   // namespace ns_Actor_lambda_3d1c463c_operator_call

// @f4 0x140dcef90  shared/tesforms/world/TESObjectREFR.h:1062
namespace ns_Actor_lambda_982407ef_operator_call {
extern "C" bool BGSInventoryItem_IsEquipped_uint(void*, int);
extern "C" int GetClothingValueVisitor_operator_call(void*, void*);
int Actor_lambda_982407ef_operator_call(void** self, void* arItem) {
    if (BGSInventoryItem_IsEquipped_uint(arItem, 0)) {
        return GetClothingValueVisitor_operator_call(*self, arItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_Actor_lambda_982407ef_operator_call

// @f4 0x140dceff0  shared/tesforms/world/TESObjectREFR.h:1072
namespace ns_Actor_lambda_47a53347_operator_call {
extern "C" bool BGSInventoryItem_IsEquipped_uint(void*, int);
extern "C" int Actor_lambda_ce679d6a_operator_call(void*, void*);
int Actor_lambda_47a53347_operator_call(void** self, void* arItem) {
    if (BGSInventoryItem_IsEquipped_uint(arItem, 0)) {
        return Actor_lambda_ce679d6a_operator_call(*self, arItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_Actor_lambda_47a53347_operator_call

// @f4 0x140dcf0d0  game/ai/AIProcess.h:1441
namespace ns_Actor_lambda_3b108852_operator_call {

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* collector, Form** form);

struct Functor
{
    const uint8_t* formType;
    Collector** collector;

    uint32_t operator()(Form** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add((*collector)->unk00, form);
        return 1;
    }
};

uint32_t Actor_lambda_3b108852_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_Actor_lambda_3b108852_operator_call

// @f4 0x140dcf210  game/ai/AIProcess.h:1441
namespace ns_Actor_lambda_a1711b5a_operator_call {
void EquippedWeaponData_ReleaseSounds(uint64_t, uint64_t);

uint64_t Actor_lambda_a1711b5a_operator_call(uint64_t *self,int64_t *arEquippedItem)

{

  if (*(char *)(*arEquippedItem + 0x1a) == *(char *)*self) {

    EquippedWeaponData_ReleaseSounds((uint64_t)(arEquippedItem[4]),(uint64_t)(*(uint8_t *)**(uint64_t **)self[1]));

  }

  return BSContainer::Continue;

}
}   // namespace ns_Actor_lambda_a1711b5a_operator_call

// @f4 0x140dcf270  game/ai/AIProcess.h:1441
namespace ns_Actor_lambda_a8ca9de1_operator_call {
uint64_t EquippedWeaponData_StopLoopingFireSounds(uint64_t, uint64_t, uint64_t);

uint32_t Actor_lambda_a8ca9de1_operator_call(uint64_t self, uint64_t arEquippedItem)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arEquippedItem);
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>(value1);
    const uint8_t value4 = *reinterpret_cast<const uint8_t*>(value2 + 0x1a);
    if (value4 != static_cast<uint8_t>(static_cast<uint32_t>(value3))) {
        return BSContainer::Continue;
    }
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arEquippedItem + 0x20);
    EquippedWeaponData_StopLoopingFireSounds(value5, arEquippedItem, value2);
    return BSContainer::Continue;
}
}   // namespace ns_Actor_lambda_a8ca9de1_operator_call

// @f4 0x140dcf2c0  game/ai/AIProcess.h:1441
namespace ns_Actor_lambda_518907a6_operator_call {
void EquippedWeaponData_ReleaseSounds(uint64_t, uint8_t);

uint64_t Actor_lambda_518907a6_operator_call(uint64_t *self,int64_t *arEquippedItem)

{
  if (*(char *)(*arEquippedItem + 0x1a) == *(char *)*self) {
    EquippedWeaponData_ReleaseSounds((uint64_t)(arEquippedItem[4]),(uint8_t)(1));
  }
  return BSContainer::Continue;
}
}   // namespace ns_Actor_lambda_518907a6_operator_call

// @f4 0x140dcf360  game/ai/AIProcess.h:1453
namespace ns_Actor_lambda_6c638dbb_operator_call {
void AimModel_Update(char*, float);
extern float appTimer_fDelta;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t Actor_lambda_6c638dbb_operator_call(char* self, char* arEquippedItem)
{
    char* value1 = *reinterpret_cast<char**>((arEquippedItem + 0x20));
    char* value2 = *reinterpret_cast<char**>((value1 + 0x20));
    if (value2 != 0) {
        float value3 = appTimer_fDelta;
        AimModel_Update(value2, value3);
    }
    return BSContainer::Continue;
}
}   // namespace ns_Actor_lambda_6c638dbb_operator_call

// @f4 0x140dcf410  shared/misc/BGSInventoryItem.h:585
namespace ns_Actor_lambda_80a476fc_operator_call {
struct Actor;
struct ItemInstance;
struct EquippedObject;
struct InventoryManager;

struct ActorReference
{
    Actor* actor;
};

extern InventoryManager* BSTSingletonSDMBase_pinstanceS_ActorEquipManager;

EquippedObject* BGSEquipType_GetEquipSlot_uint(ItemInstance* instance, uint32_t slot);
void ActorEquipManager_UnequipObject(InventoryManager* manager, Actor* actor, ItemInstance* instance, uint32_t count,
                  EquippedObject* equipped, int32_t slot, bool silent, bool force,
                  bool playSound, bool defer, void* request);

struct EquipVisitor
{
    ActorReference* target;
    ItemInstance* instance;

    uint32_t Actor_lambda_80a476fc_operator_call(uint32_t slot);
};

uint32_t EquipVisitor::Actor_lambda_80a476fc_operator_call(uint32_t aSlotIndex)
{
    EquippedObject* equipped = BGSEquipType_GetEquipSlot_uint(instance, aSlotIndex);
    ActorEquipManager_UnequipObject(BSTSingletonSDMBase_pinstanceS_ActorEquipManager, target->actor, instance, 1, equipped, -1,
                  false, false, true, false, nullptr);
    return BSContainer::Continue;
}
}   // namespace ns_Actor_lambda_80a476fc_operator_call

// @f4 0x140dcf4a0  game/ai/AIProcess.h:1441
namespace ns_Actor_lambda_1bb1f159_operator_call {
void Actor_AdjustArrowsInQuiver(char*, char*, uint32_t, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t Actor_lambda_1bb1f159_operator_call(char* self, char* arEquippedItem)
{
    char* value1 = *reinterpret_cast<char**>(self);
    char* value2 = *reinterpret_cast<char**>(arEquippedItem);
    uint8_t value3 = *value1;
    uint8_t value4 = *((value2 + 0x1A));
    if (value4 == value3) {
        char* value5 = *reinterpret_cast<char**>((self + 0x8));
        char* value6 = *reinterpret_cast<char**>((arEquippedItem + 0x20));
        char* value7 = *reinterpret_cast<char**>(value5);
        char* value8 = *reinterpret_cast<char**>(value7);
        char* value9 = *reinterpret_cast<char**>(value8);
        char* value10 = *reinterpret_cast<char**>((value9 + 0xE0));
        char* value11 = *reinterpret_cast<char**>((value6 + 0x10));
        if (value11 == value10) {
            char* value12 = *reinterpret_cast<char**>((value7 + 0x8));
            uint32_t value13 = *reinterpret_cast<uint32_t*>((arEquippedItem + 0x18));
            char* value14 = *reinterpret_cast<char**>(value12);
            char* result15 = (*reinterpret_cast<char* (***)(char*, char*, uint8_t, char*)>(value12))[162](value12, arEquippedItem, value3, value2);
            char* value16 = *reinterpret_cast<char**>((value7 + 0x8));
            Actor_AdjustArrowsInQuiver(value16, result15, value13, 0);
            return BSContainer::Continue;
        }
        return BSContainer::Continue;
    }
    return BSContainer::Continue;
}
}   // namespace ns_Actor_lambda_1bb1f159_operator_call

// @f4 0x140dcf650  game/ai/AIProcess.h:1441
namespace ns_Actor_lambda_ba68b3c5_operator_call {
// EquippedWeaponData::ReleaseSounds  // src: PDB 1.10.155
void __fastcall EquippedWeaponData_ReleaseSounds(void* pEquippedWeaponData, bool a2);

// Low byte of an object's vtable pointer.  // src: PDB 1.10.155
struct TESForm {
    unsigned char lowByte;
};

// An equipped item keeps its object pointer as its first field.  // src: PDB 1.10.155
struct EquippedItem {
    TESForm* pObject;
};

// Form type of an equipped weapon lives at offset 0x1a.  // src: PDB 1.10.155
struct EquippedWeaponData {
    char pad_00[0x1a];
    unsigned char formType;
};

// Actor.obj lambda operator()  // src: PDB 1.10.155
__int64 __fastcall Actor_lambda_ba68b3c5_operator_call(EquippedItem* arEquippedItem, EquippedWeaponData** a2)
{
    EquippedWeaponData* pWeapon = a2[0];
    unsigned char itemFormType = arEquippedItem->pObject->lowByte;

    if (pWeapon->formType == itemFormType) {
        EquippedWeaponData_ReleaseSounds(a2[4], false);
    }
    return BSContainer::Continue;
}
}   // namespace ns_Actor_lambda_ba68b3c5_operator_call

// @f4 0x140dcf700  game/ai/AIProcess.h:1441
namespace ns_Actor_lambda_1a763ddd_operator_call {
struct Form
{
    unsigned char stateBeforeType[0x1a];
    uint8_t type;
};

struct BoundForm : Form {};

struct ObjectReference;
struct ProcessManager;
extern ProcessManager* TaskQueueInterface_pInstance;

struct FormEntry
{
    Form* form;
    unsigned char entryState[0x10];
    uint32_t count;
};

struct QueueContext
{
    ObjectReference* reference;
    const bool* immediate;
};

struct FormVisitor
{
    const uint8_t* formType;
    const QueueContext* const* context;
};

void TaskQueueInterface_QueueReparentWeapon(ProcessManager* manager, ObjectReference* reference, BoundForm* form,
                   uint32_t count, bool immediate);

inline void QueueForm(const QueueContext& context, BoundForm* form, const FormEntry& entry)
{
    if (form)
        TaskQueueInterface_QueueReparentWeapon(TaskQueueInterface_pInstance, context.reference, form, entry.count, *context.immediate);
}

uint32_t Actor_lambda_1a763ddd_operator_call(const FormVisitor* visitor, const FormEntry& arEquippedItem)
{
    Form* form = arEquippedItem.form;
    if (form->type == *visitor->formType)
        QueueForm(**visitor->context, static_cast<BoundForm*>(arEquippedItem.form), arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_Actor_lambda_1a763ddd_operator_call

// @f4 0x140dcf7e0  game/ai/AIProcess.h:1441
namespace ns_Actor_lambda_db719a40_operator_call {
struct Object;
struct Arg1;
struct Type2_0;
struct Type3_0;
struct Type4_8;
struct Type5_0;

struct Object
{
	Type2_0* p0;
	Type4_8* p8;
};

struct Arg1
{
	Type3_0* p0;
	char pad08[0x10];
	unsigned int u18;
};

struct Type2_0
{
	unsigned char u0;
};

struct Type3_0
{
	char pad00[0x1a];
	unsigned char u1a;
};

struct Type4_8
{
	Type5_0* p0;
};

struct Type5_0
{
	unsigned __int64 u0;
};

extern unsigned __int64 TaskQueueInterface_pInstance;
void TaskQueueInterface_QueueReparentWeapon(unsigned __int64, unsigned __int64, Type3_0*, unsigned int, unsigned char);

unsigned int Actor_lambda_db719a40_operator_call(Object* apThis, Arg1* arEquippedItem)
{
	Type3_0* v0 = arEquippedItem->p0;
	if (arEquippedItem->p0->u1a == (unsigned char)apThis->p0->u0)
	{
	if (v0)
	{
	TaskQueueInterface_QueueReparentWeapon(TaskQueueInterface_pInstance, apThis->p8->p0->u0, v0, arEquippedItem->u18, 0);
	}
	}
	return BSContainer::Continue;
}
}   // namespace ns_Actor_lambda_db719a40_operator_call

// @f4 0x140dcf850  game/ai/AIProcess.h:1441
namespace ns_Actor_lambda_5231fff4_operator_call {
void Actor_GetFireNode(char*, uint32_t, uint8_t, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t Actor_lambda_5231fff4_operator_call(char* self, char* arEquippedItem)
{
    char* value1 = *reinterpret_cast<char**>(self);
    char* value2 = *reinterpret_cast<char**>(arEquippedItem);
    uint8_t value3 = *value1;
    uint8_t value4 = *((value2 + 0x1A));
    if (value4 == value3) {
        char* value5 = *reinterpret_cast<char**>((self + 0x8));
        uint32_t value6 = *reinterpret_cast<uint32_t*>((arEquippedItem + 0x18));
        char* value7 = *reinterpret_cast<char**>(value5);
        char* value8 = *reinterpret_cast<char**>(value7);
        Actor_GetFireNode(value8, value6, value3, value2);
    }
    return BSContainer::Continue;
}
}   // namespace ns_Actor_lambda_5231fff4_operator_call

// @f4 0x140dcf920  game/ai/AIProcess.h:1441
namespace ns_Actor_lambda_3b553644_operator_call {
uint64_t AimModel_Update(uint64_t, float, uint64_t);

extern float appTimer_fDelta;

uint32_t Actor_lambda_3b553644_operator_call(uint64_t self, uint64_t arEquippedItem)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arEquippedItem);
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>(value1);
    const uint8_t value4 = *reinterpret_cast<const uint8_t*>(value2 + 0x1a);
    if (value4 != static_cast<uint8_t>(static_cast<uint32_t>(value3))) {
        return BSContainer::Continue;
    }
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arEquippedItem + 0x20);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value5 + 0x20);
    if (value6 == 0) {
        return BSContainer::Continue;
    }
    const float value7 = appTimer_fDelta;
    AimModel_Update(value6, value7, value2);
    return BSContainer::Continue;
}
}   // namespace ns_Actor_lambda_3b553644_operator_call

// @f4 0x140dcfc80  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_ActorWantBlockChannel {
struct BSTArray_Add_ActorWantBlockChannel_Element {
    uint8_t base[8];
    volatile long refCount;
};

struct BSTArray_Add_ActorWantBlockChannel_Pointer {
    BSTArray_Add_ActorWantBlockChannel_Pointer(BSTArray_Add_ActorWantBlockChannel_Element* element) : object(element)
    {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }
    BSTArray_Add_ActorWantBlockChannel_Element* object;
};

class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* scrapHeap;
    BSTArray_Add_ActorWantBlockChannel_Pointer* data;
    uint32_t capacity;
};

struct BSTArray_Add_ActorWantBlockChannel_Array {
    BSTArray_Add_ActorWantBlockChannel_Pointer& operator[](uint32_t index) { return allocator.data[index]; }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a smart pointer to the scrap-allocated array, taking a reference on the element; returns the new index.
uint32_t BSTArray_Add_ActorWantBlockChannel(BSTArray_Add_ActorWantBlockChannel_Array* array, BSTArray_Add_ActorWantBlockChannel_Element* aP0)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        BSTArray_Add_ActorWantBlockChannel_Pointer* slot = &(*array)[index];
        if (slot) {
            slot->object = aP0;
            if (aP0) {
                _InterlockedIncrement(&aP0->refCount);
            }
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_ActorWantBlockChannel

// @f4 0x140dcfcf0  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_ActorCCNormDotUpChannel {
// A reference-counted object the array keeps pointers to.
struct ReferencedObject {
    void* dispatch;
    long referenceCount;
};

// The array's element: keeps its object alive for as long as it is stored.
struct ObjectPointer {
    ReferencedObject* object;

    explicit ObjectPointer(ReferencedObject* value) : object(value)
    {
        if (value)
            _InterlockedIncrement(&value->referenceCount);
    }
};

// Allocator that keeps its items in the scrap heap's block.
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* heap;
    ObjectPointer* entries;
    uint32_t capacity;
};

// A BSTArray of ObjectPointer on the scrap allocator.
struct ObjectPointerArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends an object pointer, growing the block when needed; returns its index, or -1.
uint32_t BSTArray_Add_ActorCCNormDotUpChannel(ObjectPointerArray* array, ReferencedObject* aP0)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&array->allocator);
    uint32_t index = array->base.AddUninitialized(allocator, array->allocator.capacity,
                                                  sizeof(ObjectPointer));
    if (index != uint32_t(-1))
        new (array->allocator.entries + index) ObjectPointer(aP0);
    return index;
}
}   // namespace ns_BSTArray_Add_ActorCCNormDotUpChannel

// @f4 0x140dcfd60  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_ActorDirectionChannel {
template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    template <class Arg>
    uint32_t push_back(Arg value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};


// Holds a reference on a reference-counted object.
struct RefPointer {
    RefPointer(RefCountedObject* object) : object(object)
    {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }

    RefCountedObject* object;
};

uint32_t BSTArray_Add_ActorDirectionChannel(ScrapArray<RefPointer>* array, RefCountedObject* aP0)
{
    return array->push_back(aP0);
}
}   // namespace ns_BSTArray_Add_ActorDirectionChannel

// @f4 0x140dcfdd0  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_ActorDirectionDegreesChannel {
template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    template <class Arg>
    uint32_t push_back(Arg value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};


// Holds a reference on a reference-counted object.
struct RefPointer {
    RefPointer(RefCountedObject* object) : object(object)
    {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }

    RefCountedObject* object;
};

uint32_t BSTArray_Add_ActorDirectionDegreesChannel(ScrapArray<RefPointer>* array, RefCountedObject* aP0)
{
    return array->push_back(aP0);
}
}   // namespace ns_BSTArray_Add_ActorDirectionDegreesChannel

// @f4 0x140dcfe40  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_ActorLeftWeaponSpeedChannel {
template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    template <class Arg>
    uint32_t push_back(Arg value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};


// Holds a reference on a reference-counted object.
struct RefPointer {
    RefPointer(RefCountedObject* object) : object(object)
    {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }

    RefCountedObject* object;
};

uint32_t BSTArray_Add_ActorLeftWeaponSpeedChannel(ScrapArray<RefPointer>* array, RefCountedObject* aP0)
{
    return array->push_back(aP0);
}
}   // namespace ns_BSTArray_Add_ActorLeftWeaponSpeedChannel

// @f4 0x140dcfeb0  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_ActorPitchChannel {
template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    template <class Arg>
    uint32_t push_back(Arg value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};


// Holds a reference on a reference-counted object.
struct RefPointer {
    RefPointer(RefCountedObject* object) : object(object)
    {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }

    RefCountedObject* object;
};

uint32_t BSTArray_Add_ActorPitchChannel(ScrapArray<RefPointer>* array, RefCountedObject* aP0)
{
    return array->push_back(aP0);
}
}   // namespace ns_BSTArray_Add_ActorPitchChannel

// @f4 0x140dcff20  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_ActorPitchDeltaChannel {
template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    template <class Arg>
    uint32_t push_back(Arg value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};


// Holds a reference on a reference-counted object.
struct RefPointer {
    RefPointer(RefCountedObject* object) : object(object)
    {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }

    RefCountedObject* object;
};

uint32_t BSTArray_Add_ActorPitchDeltaChannel(ScrapArray<RefPointer>* array, RefCountedObject* aP0)
{
    return array->push_back(aP0);
}
}   // namespace ns_BSTArray_Add_ActorPitchDeltaChannel

// @f4 0x140dcff90  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_ActorRollChannel {
template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    template <class Arg>
    uint32_t push_back(Arg value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};


// Holds a reference on a reference-counted object.
struct RefPointer {
    RefPointer(RefCountedObject* object) : object(object)
    {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }

    RefCountedObject* object;
};

uint32_t BSTArray_Add_ActorRollChannel(ScrapArray<RefPointer>* array, RefCountedObject* aP0)
{
    return array->push_back(aP0);
}
}   // namespace ns_BSTArray_Add_ActorRollChannel

// @f4 0x140dd0000  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_ActorSpeedChannel {
// The intrusive ref-counted base of an animation graph data channel.  // src: PDB 1.10.155
struct AnimationGraphDataChannel
{
    void* pad0;             // +0
    volatile long refCount; // +8  BSIntrusiveRefCounted::m_uiRefCount
};

// BSScrapArrayAllocator  // src: PDB 1.10.155
class ScrapHeap;
struct BSScrapArrayAllocator
{
    ScrapHeap* pScrapHeap;
    AnimationGraphDataChannel** pBuffer;
    uint32_t uiAllocSize;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>  // src: PDB 1.10.155
struct ScrapAllocatorFunctor
{
    const void* vftable;
    BSScrapArrayAllocator* pAllocator;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>::`vftable'  // src: PDB 1.10.155
extern const unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

// BSTArrayBase::AddUninitialized  // src: PDB 1.10.155
uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* base, ScrapAllocatorFunctor* functor, uint32_t allocSize, uint32_t itemSize);

// BSTArray<BSTSmartPointer<BSAnimationGraphChannel,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>  // src: PDB 1.10.155
struct AnimationGraphChannelScrapArray
{
    BSScrapArrayAllocator allocator; // +0
    BSTArrayBase base;               // +0x18
};

// BSTArray<...>::Add  // src: PDB 1.10.155
uint32_t BSTArray_Add_ActorSpeedChannel(AnimationGraphChannelScrapArray* array, AnimationGraphDataChannel* aP0)
{
    ScrapAllocatorFunctor functor;
    functor.vftable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    functor.pAllocator = &array->allocator;
    uint32_t index = BSTArrayBase_AddUninitialized(&array->base, &functor, array->allocator.uiAllocSize, 8u);
    if (index != 0xFFFFFFFFu)
    {
        AnimationGraphDataChannel** dest = &array->allocator.pBuffer[index];
        if (dest != nullptr)
        {
            *dest = aP0;
            if (aP0 != nullptr)
                _InterlockedIncrement(&aP0->refCount);
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_ActorSpeedChannel

// @f4 0x140dd0070  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_ActorSpeedSmoothedChannel {
struct RefCountedObject
{
    const void* dispatch;
    volatile long referenceCount;
};

struct ObjectReference
{
    RefCountedObject* object;

    explicit ObjectReference(RefCountedObject* value) : object(value)
    {
        if (value)
        {
            _InterlockedIncrement(&value->referenceCount);
        }
    }
};

struct AllocatorFunctorVTable;

struct ScrapStorage
{
    ScrapHeap* heap;
    ObjectReference* entries;
    uint32_t capacity;
};

struct ScrapArray : ScrapStorage
{
    uint32_t count;
};

struct AllocatorFunctor
{
    const AllocatorFunctorVTable* dispatch;
    ScrapStorage* storage;
};

extern const AllocatorFunctorVTable BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
uint32_t BSTArrayBase_AddUninitialized(uint32_t* count, AllocatorFunctor* allocator,
                       uint32_t capacity, uint32_t elementSize);

uint32_t BSTArray_Add_ActorSpeedSmoothedChannel(ScrapArray* array, RefCountedObject* aP0)
{
    AllocatorFunctor allocator = { &BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, array };
    const uint32_t index = BSTArrayBase_AddUninitialized(&array->count, &allocator, array->capacity, sizeof(*array->entries));
    if (index != UINT32_MAX)
    {
        new (array->entries + index) ObjectReference(aP0);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_ActorSpeedSmoothedChannel

// @f4 0x140dd00e0  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_ActorTimeDeltaChannel {
template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    template <class Arg>
    uint32_t push_back(Arg value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};


// Holds a reference on a reference-counted object.
struct RefPointer {
    RefPointer(RefCountedObject* object) : object(object)
    {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }

    RefCountedObject* object;
};

uint32_t BSTArray_Add_ActorTimeDeltaChannel(ScrapArray<RefPointer>* array, RefCountedObject* aP0)
{
    return array->push_back(aP0);
}
}   // namespace ns_BSTArray_Add_ActorTimeDeltaChannel

// @f4 0x140dd0150  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_ActorTurnDeltaChannel {
template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    template <class Arg>
    uint32_t push_back(Arg value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};


// Holds a reference on a reference-counted object.
struct RefPointer {
    RefPointer(RefCountedObject* object) : object(object)
    {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }

    RefCountedObject* object;
};

uint32_t BSTArray_Add_ActorTurnDeltaChannel(ScrapArray<RefPointer>* array, RefCountedObject* aP0)
{
    return array->push_back(aP0);
}
}   // namespace ns_BSTArray_Add_ActorTurnDeltaChannel

// @f4 0x140dd01c0  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_ActorTurnDeltaSmoothedChannel {
// The array allocator that hands out blocks from a scrap heap.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    ScrapHeap* scrapHeap;
};

// One reference-counted engine object.  src: reasoned name
struct ArrayItem {
    const void* dispatch;
    volatile long referenceCount;
};

// An array slot that owns one reference to an engine object.  src: reasoned name
struct ItemPointer {
    ArrayItem* pointer;

    explicit ItemPointer(ArrayItem* entry) : pointer(entry)
    {
        if (entry)
            _InterlockedIncrement(&entry->referenceCount);
    }
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapArrayAllocatorFunctor;

// An array of owning pointers whose storage comes from a scrap heap.  src: reasoned name
class PointerArray : public BSScrapArrayAllocator {
public:
    ItemPointer* items;      // 0x08
    uint32_t capacity;       // 0x10
    uint32_t unk14;          // 0x14
    BSTArrayBase base;       // 0x18
};

uint32_t BSTArray_Add_ActorTurnDeltaSmoothedChannel(PointerArray* array, ArrayItem* aP0)
{
    const uint32_t available = array->capacity;
    ScrapArrayAllocatorFunctor allocator(array);
    uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(ItemPointer));
    if (index != UINT32_MAX)
        new (array->items + index) ItemPointer(aP0);
    return index;
}
}   // namespace ns_BSTArray_Add_ActorTurnDeltaSmoothedChannel

// @f4 0x140dd0230  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_ActorWeaponSpeedChannel {
template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    template <class Arg>
    uint32_t push_back(Arg value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};


// Holds a reference on a reference-counted object.
struct RefPointer {
    RefPointer(RefCountedObject* object) : object(object)
    {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }

    RefCountedObject* object;
};

uint32_t BSTArray_Add_ActorWeaponSpeedChannel(ScrapArray<RefPointer>* array, RefCountedObject* aP0)
{
    return array->push_back(aP0);
}
}   // namespace ns_BSTArray_Add_ActorWeaponSpeedChannel

// @f4 0x140dd02a0  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_ActorCCOnStairsChannel {
template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    template <class Arg>
    uint32_t push_back(Arg value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};


// Holds a reference on a reference-counted object.
struct RefPointer {
    RefPointer(RefCountedObject* object) : object(object)
    {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }

    RefCountedObject* object;
};

uint32_t BSTArray_Add_ActorCCOnStairsChannel(ScrapArray<RefPointer>* array, RefCountedObject* aP0)
{
    return array->push_back(aP0);
}
}   // namespace ns_BSTArray_Add_ActorCCOnStairsChannel

// @f4 0x140dd0310  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_ActorCCSuportChannel {
template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    template <class Arg>
    uint32_t push_back(Arg value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};


// Holds a reference on a reference-counted object.
struct RefPointer {
    RefPointer(RefCountedObject* object) : object(object)
    {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }

    RefCountedObject* object;
};

uint32_t BSTArray_Add_ActorCCSuportChannel(ScrapArray<RefPointer>* array, RefCountedObject* aP0)
{
    return array->push_back(aP0);
}
}   // namespace ns_BSTArray_Add_ActorCCSuportChannel

// @f4 0x140dd0380  bscore/BSTArray.inl:629
namespace ns_BSTArray_IKeywordFormBase_BSScrapArrayAllocator_Add_BGSKeywordForm {
class Primary
{
public:
    virtual void Primary0();
};

class Secondary
{
public:
    virtual void Secondary0();
};

class BGSKeywordForm : public Primary, public Secondary
{
};

// src: RTTI, ??_7?$BSTArrayAllocatorFunctor@VBSScrapArrayAllocator@@@@6B@
class BSScrapArrayAllocator
{
public:
    ScrapHeap* heap;                 // 0x00
    Secondary** data; // 0x08
    uint32_t capacity;          // 0x10
};

class ScrapArray : public BSScrapArrayAllocator
{
public:
    uint32_t BSTArray_IKeywordFormBase_BSScrapArrayAllocator_Add_BGSKeywordForm(BGSKeywordForm* object);

    BSTArrayBase base;          // 0x18
};

uint32_t ScrapArray::BSTArray_IKeywordFormBase_BSScrapArrayAllocator_Add_BGSKeywordForm(BGSKeywordForm* aP0)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, capacity, sizeof(void*));
    if (index != 0xffffffff)
    {
        Secondary** slot = data + index;
        if (slot)
            *slot = aP0;
    }
    return index;
}
}   // namespace ns_BSTArray_IKeywordFormBase_BSScrapArrayAllocator_Add_BGSKeywordForm

// @f4 0x140dd0520  bscore/bstarrayalg.h:351
namespace ns_AddUnique_TESPackage_BSScrapArrayAllocator {
class ScrapHeap;

struct BSScrapArrayOfPointers {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void** Items() { return static_cast<void**>(allocator.data); }

    uint32_t Find(void* const& item)
    {
        uint32_t index = 0xFFFFFFFF;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && index == 0xFFFFFFFF; ++i) {
            if (Items()[i] == item) {
                index = i;
            }
        }
        return index;
    }

    uint32_t Push(void* const& item)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
        if (index != 0xFFFFFFFF) {
            new (&Items()[index]) void*(item);
        }
        return index;
    }

    uint32_t AddUnique(void* const& item);
};

// Returns the index of the item, appending it when the array does not hold it yet.
uint32_t BSScrapArrayOfPointers::AddUnique(void* const& arValue)
{
    uint32_t index = Find(arValue);
    if (index == 0xFFFFFFFF) {
        index = Push(arValue);
    }
    return index;
}
}   // namespace ns_AddUnique_TESPackage_BSScrapArrayAllocator

// @f4 0x140dd05d0  bscore/bstarrayalg.h:162
uint64_t BSTArrayBase_SetAllocSize(uint64_t, uint64_t, uint32_t, uint32_t, uint32_t);

extern unsigned char BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable[];

void AllocateSufficient_SpellItem_BSTSmallArrayHeapAllocator_8(uint64_t arArray, uint64_t auiNumToAdd)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arArray + 0x10);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arArray);
    if ((value1 + static_cast<uint32_t>(auiNumToAdd)) <= (value2 & ~(1u << 31))) {
        return;
    }
    localState1.value2 = arArray;
    localState1.value1 = reinterpret_cast<uintptr_t>(BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable);
    BSTArrayBase_SetAllocSize((arArray + 16), reinterpret_cast<uintptr_t>(&localState1), (value2 & ~(1u << 31)), (value1 + static_cast<uint32_t>(auiNumToAdd)), 8);
    return;
}

// @f4 0x140dd0810  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSTFreeListElem {
struct ScatterTableEntry
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry* next;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* apTable, uint32_t auiHashValue, const uint32_t* arKey, uint64_t** arFunctor)
{
    bool removed = false;
    if (apTable) {
        ScatterTableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *arKey) {
                    removed = true;
                    **arFunctor = entry->value;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSTFreeListElem

// @f4 0x140dd0f20  bscore/bstarrayalg.h:197
namespace ns_Find_BSMovementDataChangedEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BSMovementDataChangedEvent_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSMovementDataChangedEvent_ArrayEqualFunctor

// @f4 0x140dd0f70  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BSMovementDataChangedEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_BSMovementDataChangedEvent(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BSMovementDataChangedEvent

// @f4 0x140dd0fc0  bscore/bstarrayalg.h:197
namespace ns_Find_BSSubGraphActivationUpdate_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BSSubGraphActivationUpdate_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSSubGraphActivationUpdate_ArrayEqualFunctor

// @f4 0x140dd1010  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BSSubGraphActivationUpdate {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_BSSubGraphActivationUpdate(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BSSubGraphActivationUpdate

// @f4 0x140dd1060  bscore/bstarrayalg.h:197
namespace ns_Find_ActorItemEquipped_Event_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_ActorItemEquipped_Event_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_ActorItemEquipped_Event_ArrayEqualFunctor

// @f4 0x140dd10b0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_ActorItemEquipped_Event {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_ActorItemEquipped_Event(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_ActorItemEquipped_Event

// @f4 0x140dd1100  bscore/bstarrayalg.h:197
namespace ns_Find_ActorKill_Event_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_ActorKill_Event_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_ActorKill_Event_ArrayEqualFunctor

// @f4 0x140dd1150  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_ActorKill_Event {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_ActorKill_Event(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_ActorKill_Event

// @f4 0x140dd11a0  bscore/bstarrayalg.h:197
namespace ns_Find_AssaultCrime_Event_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_AssaultCrime_Event_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_AssaultCrime_Event_ArrayEqualFunctor

// @f4 0x140dd11f0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_AssaultCrime_Event {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_AssaultCrime_Event(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_AssaultCrime_Event

// @f4 0x140dd1240  bscore/bstarrayalg.h:197
namespace ns_Find_AttachReference_Event_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_AttachReference_Event_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_AttachReference_Event_ArrayEqualFunctor

// @f4 0x140dd1290  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_AttachReference_Event {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_AttachReference_Event(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_AttachReference_Event

// @f4 0x140dd12e0  bscore/bstarrayalg.h:197
namespace ns_Find_DisarmedEvent_Event_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_DisarmedEvent_Event_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_DisarmedEvent_Event_ArrayEqualFunctor

// @f4 0x140dd1330  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_DisarmedEvent_Event {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_DisarmedEvent_Event(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_DisarmedEvent_Event

// @f4 0x140dd1380  bscore/bstarrayalg.h:197
namespace ns_Find_FactionRankChange_Event_ArrayEqualFunctor {
struct PointerArray {
    void** entries;
    uint32_t allocationSize;
    uint32_t capacity;
    uint32_t size;

    uint32_t Find_FactionRankChange_Event_ArrayEqualFunctor(void* const& value, uint32_t first) const;
};

uint32_t PointerArray::Find_FactionRankChange_Event_ArrayEqualFunctor(void* const& arValue, uint32_t aiStartIndex) const {
    uint32_t foundIndex = uint32_t(-1);
    for (uint32_t index = aiStartIndex; index < size && foundIndex == uint32_t(-1); ++index) {
        if (entries[index] == arValue)
            foundIndex = index;
    }
    return foundIndex;
}
}   // namespace ns_Find_FactionRankChange_Event_ArrayEqualFunctor

// @f4 0x140dd13d0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_FactionRankChange_Event {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_FactionRankChange_Event(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_FactionRankChange_Event

// @f4 0x140dd1420  bscore/bstarrayalg.h:197
namespace ns_Find_GrandTheftHorse_Event_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_GrandTheftHorse(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_GrandTheftHorse_Event_ArrayEqualFunctor

// @f4 0x140dd1470  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_GrandTheftHorse_Event {
// A dynamic array of pointers: the heap allocator owns the block, the base holds the count.
// src: reasoned name (linear element lookup over a BSTArray's block)
class PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    int32_t FindIndex(const void* const& item) const;
};

int32_t PointerArray::FindIndex(const void* const& arValue) const
{
    int32_t index = -1;
    for (uint32_t i = 0; i < size; ++i)
    {
        if (index != -1)
            break;
        if (((const void**)data)[i] == arValue)
            index = (int32_t)i;
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_GrandTheftHorse_Event

// @f4 0x140dd14c0  bscore/bstarrayalg.h:197
namespace ns_Find_MurderCrime_Event_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_MurderCrime_Event_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_MurderCrime_Event_ArrayEqualFunctor

// @f4 0x140dd1510  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_MurderCrime_Event {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_MurderCrime_Event(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_MurderCrime_Event

// @f4 0x140dd1560  bscore/bstarrayalg.h:197
namespace ns_Find_bhkCharacterMoveFinishEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_bhkCharacterMoveFinishEvent_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_bhkCharacterMoveFinishEvent_ArrayEqualFunctor

// @f4 0x140dd15b0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_bhkCharacterMoveFinishEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_bhkCharacterMoveFinishEvent(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_bhkCharacterMoveFinishEvent

// @f4 0x140dd1600  bscore/bstarrayalg.h:197
namespace ns_Find_bhkCharacterStateChangeEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_bhkCharacterStateChangeEvent_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_bhkCharacterStateChangeEvent_ArrayEqualFunctor

// @f4 0x140dd1650  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_bhkCharacterStateChangeEvent {
struct ArrayObject;

struct ObjectArray {
    ArrayObject** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    uint32_t Find_BSTEventSink_bhkCharacterStateChangeEvent(ArrayObject* const& object);
};

uint32_t ObjectArray::Find_BSTEventSink_bhkCharacterStateChangeEvent(ArrayObject* const& arValue)
{
    uint32_t found = uint32_t(-1);
    const uint32_t end = count;
    for (uint32_t index = 0; index < end; ++index)
    {
        if (found != uint32_t(-1))
            break;
        if (entries[index] == arValue)
            found = index;
    }
    return found;
}
}   // namespace ns_Find_BSTEventSink_bhkCharacterStateChangeEvent

// @f4 0x140dd16a0  bscore/bstarrayalg.h:197
namespace ns_Find_Actor_ArrayEqualFunctor {
struct Reference;
struct ReferenceArray
{
    void* allocator;
    Reference** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;
};

uint32_t Find_Actor_ArrayEqualFunctor(const ReferenceArray* arArray, Reference* const& arValue, uint32_t aiStartIndex)
{
    const uint32_t count = arArray->count;
    const uint32_t notFound = UINT32_MAX;
    uint32_t found = notFound;
    for (; aiStartIndex < count && found == notFound; ++aiStartIndex)
    {
        if (arArray->entries[aiStartIndex] == arValue)
            found = aiStartIndex;
    }
    return found;
}
}   // namespace ns_Find_Actor_ArrayEqualFunctor

// @f4 0x140dd16f0  bscore/bstarrayalg.h:220
namespace ns_Find_Actor_BSScrapArrayAllocator {
// A BSTArray of 64-bit values: the allocator functor's vtable leads the object,
// followed by the heap allocator (data, capacity) and the element count.
struct SearchArrayHeader {
    void* vtable;
};

struct SearchArray : SearchArrayHeader, BSTArrayHeapAllocator, BSTArrayBase {};

// Finds the first index whose element equals the value, or -1 if absent.
// src: reasoned name (linear search over a BSTArray of qwords).
int Find_Actor_BSScrapArrayAllocator(SearchArray* arArray, const uint64_t* arValue) {
    int found = -1;
    const uint32_t count = arArray->size;
    for (uint32_t i = 0; i < count && found == -1; ++i) {
        if (static_cast<const uint64_t*>(arArray->data)[i] == *arValue) {
            found = static_cast<int>(i);
        }
    }
    return found;
}
}   // namespace ns_Find_Actor_BSScrapArrayAllocator

// @f4 0x140dd1740  bscore/bstarrayalg.h:197
namespace ns_Find_TESPackage_BSScrapArrayAllocator {
// src: reasoned (an array of pointers at 0x08, its size at 0x18)
struct PointerList
{
    uint32_t Find_TESPackage_BSScrapArrayAllocator(void* const* item, uint32_t start) const;

    uint64_t unk00;
    void**   items; // 0x08
    uint64_t unk10;
    uint32_t size;  // 0x18
};

// The index of the item at or after the start, or 0xFFFFFFFF.
uint32_t PointerList::Find_TESPackage_BSScrapArrayAllocator(void* const* arValue, uint32_t aiStartIndex) const
{
    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = aiStartIndex; i < size && index == 0xFFFFFFFF; ++i)
    {
        if (items[i] == *arValue)
            index = i;
    }
    return index;
}
}   // namespace ns_Find_TESPackage_BSScrapArrayAllocator

// @f4 0x140dd1790  bscore/bstarrayalg.h:197
namespace ns_Find_TESPackage_ArrayEqualFunctor {
struct PointerArray {
    void** entries;
    void* allocator;
    uint32_t count;
};

uint32_t Find_TESPackage_ArrayEqualFunctor(const PointerArray* arArray, void* const* arValue, uint32_t aiStartIndex)
{
    uint32_t index = UINT32_MAX;
    for (uint32_t current = aiStartIndex; current < arArray->count && index == UINT32_MAX; ++current) {
        if (arArray->entries[current] == *arValue)
            index = current;
    }
    return index;
}
}   // namespace ns_Find_TESPackage_ArrayEqualFunctor

// @f4 0x140dd17e0  bscore/bstarrayalg.h:220
namespace ns_Find_TESPackage_BSScrapArrayAllocator_TESPackage {
struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

int Find_TESPackage_BSScrapArrayAllocator_TESPackage(PointerArray* arArray, LookupKey* arValue)
{
    int found = -1;
    for (unsigned int index = 0; index < arArray->size; ++index)
    {
        if (found != -1)
            break;
        const void** slot = arArray->items + index;
        if (*slot == arValue->object)
            found = index;
    }
    return found;
}
}   // namespace ns_Find_TESPackage_BSScrapArrayAllocator_TESPackage

// @f4 0x140dd19e0  bscore/BSTArray.h:688
namespace ns_BSTArray_TESPackage_BSTArrayHeapAllocator_ForEach_AddPackagesToListFunc {
class BSScrapArrayOfPointers
{
public:
    unsigned int AddUnique(void* const& element);
};

class SourceArray
{
public:
    void** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

class AddPackagesToListFunc
{
public:
    uint8_t unknown000[0x8];
    BSScrapArrayOfPointers* rListA;
};

extern "C" uint32_t BSTArray_TESPackage_BSTArrayHeapAllocator_ForEach_AddPackagesToListFunc(SourceArray* source, AddPackagesToListFunc* functor)
{
    void** current = source->count == 0 ? 0 : source->items;
    void** end = source->count == 0 ? 0 : source->items + source->count;
    for (; current != end; ++current)
    {
        void* element = *current;
        if (element)
            functor->rListA->AddUnique(element);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_TESPackage_BSTArrayHeapAllocator_ForEach_AddPackagesToListFunc

// @f4 0x140dd1a50  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_01f7d51f {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
};

struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const { return base.size == 0 ? 0 : static_cast<Element*>(allocator.data); }
    Element* end() const { return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size; }
};

extern bool BGSInventoryItem_IsEquipped_uint(Element* element, int flags);
extern int TESObjectREFR_IsObjectStackEquippedFunctor_operator_call(void* context, Element* element);

inline int Visit(Element* element, void** context) {
    if (BGSInventoryItem_IsEquipped_uint(element, 0)) {
        return TESObjectREFR_IsObjectStackEquippedFunctor_operator_call(*context, element);
    }
    return 1;
}

// Visits each element; stops at the first result other than 1.
int BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_01f7d51f(ElementList* list, void** functor) {
    int result = 1;
    for (Element& element : *list) {
        result = Visit(&element, functor);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_01f7d51f

// @f4 0x140dd1ae0  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_01f7d51f {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_01f7d51f(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_01f7d51f(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_01f7d51f on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_lambda_01f7d51f(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_01f7d51f(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_01f7d51f

// @f4 0x140dd1b30  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_0a6c9c52 {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot_lambda_c3b4a79b_lambda_cb57c1df(void* element, void* first, void* second);

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_0a6c9c52(PointerList* list, MatchContext* functor) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot_lambda_c3b4a79b_lambda_cb57c1df(element, functor->first, functor->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_0a6c9c52

// @f4 0x140dd1bb0  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_0b4ea719 {
// BSTArray_ForEach_lambda_0b4ea719: visits every ref-counted entry of an array with a visitor,
// stopping at the first result other than 1 (continue).


template <class T>
class NiPointer
{
public:
	NiPointer(T* a_object) : object(a_object)
	{
		if (object)
			_InterlockedIncrement((long*)&object->refCount);
	}

	NiPointer(const NiPointer& a_rhs) : object(a_rhs.object)
	{
		if (object)
			_InterlockedIncrement((long*)&object->refCount);
	}

	~NiPointer()
	{
		if (object && _InterlockedDecrement((long*)&object->refCount) == 0)
			object = 0;
	}

	T* object;
};

struct EntryArray
{
	struct iterator
	{
		iterator(RefCounted** a_ptr) : ptr(a_ptr) {}
		bool operator!=(const iterator& a_rhs) const { return ptr != a_rhs.ptr; }
		iterator& operator++() { ++ptr; return *this; }
		RefCounted* operator*() const { return *ptr; }

		RefCounted** ptr;
	};

	iterator begin() { return iterator(size == 0 ? 0 : (RefCounted**)allocator.data); }
	iterator end() { return iterator(size == 0 ? 0 : (RefCounted**)allocator.data + size); }

	BSTArrayHeapAllocator allocator;
	uint32_t size;
};

uint32_t Actor_lambda_0b4ea719_operator_call(void* visitor, NiPointer<RefCounted> entry);

uint32_t BSTArray_ForEach_lambda_0b4ea719(EntryArray* entries, void* functor)
{
	uint32_t result = 1;
	for (EntryArray::iterator it = entries->begin(), last = entries->end(); it != last; ++it) {
		result = [&it, functor]() { return Actor_lambda_0b4ea719_operator_call(functor, NiPointer<RefCounted>(*it)); }();
		if (result != 1)
			break;
	}
	return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_0b4ea719

// @f4 0x140dd1c50  shared/extradata/ExtraDataObjects.h:3379
namespace ns_ExtraInteraction_ForEach_lambda_0b4ea719 {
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

void BSTArray_ForEach_lambda_0b4ea719(void* part, void* argument) throw();  // the work done under the lock

// src: reasoned name (one instance of a template). Runs 0x1409c7060 on the part at +0x18 with the argument while
// holding the shared lock.
void ExtraInteraction::ForEach(void* arFunctor)
{
    BSAutoSpinLock locker(&ExtraInteraction_Lock);
    BSTArray_ForEach_lambda_0b4ea719(part, arFunctor);
}
}   // namespace ns_ExtraInteraction_ForEach_lambda_0b4ea719

// @f4 0x140dd1cc0  bscore/BSTArray.h:712
namespace ns_BSTArray_TESBoundObject_BSTArrayHeapAllocator_ForEach_lambda_168a5c8f {
struct TESForm {
    uint8_t pad0[0x1a];
    uint8_t formType;
};

struct TBO_InstanceData {
    virtual ~TBO_InstanceData();
    volatile long refCount;
};

struct BGSObjectInstance {
    TESForm* object;
    TBO_InstanceData* instanceData;
};

struct FormArray {
    TESForm** data;
    uint8_t pad8[0x8];
    uint32_t size;

    bool empty() const { return size == 0; }
    TESForm** begin() const { return empty() ? 0 : data; }
    TESForm** end() const { return empty() ? 0 : data + size; }
};

struct ActorEquipManager;

extern ActorEquipManager* BSTSingletonSDMBase_pinstanceS_ActorEquipManager;

extern bool TESContainer_ContainerCanHoldForm(const TESForm* form);
extern BGSObjectInstance* BGSObjectInstance_ctor_TESForm(BGSObjectInstance* instance, TESForm* form, TBO_InstanceData* data);
extern bool ActorEquipManager_EquipObject(ActorEquipManager* manager, Actor* actor, const BGSObjectInstance& instance, uint32_t stackID, uint32_t number, const BGSEquipSlot* slot, bool queueEquip, bool forceEquip, bool playSounds, bool applyNow, bool locked);

int BSTArray_TESBoundObject_BSTArrayHeapAllocator_ForEach_lambda_168a5c8f(const FormArray* forms, Actor* const* functor) {
    for (TESForm* form : *forms) {
        if (form && TESContainer_ContainerCanHoldForm(form) && form->formType != 0x2b) {
            BGSObjectInstance instance;
            BGSObjectInstance_ctor_TESForm(&instance, form, 0);
            ActorEquipManager_EquipObject(BSTSingletonSDMBase_pinstanceS_ActorEquipManager, *functor, instance, 0, 1, 0, true, false, false, true, false);
            TBO_InstanceData* data = instance.instanceData;
            if (data && _InterlockedDecrement(&data->refCount) == 0) {
                delete data;
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_TESBoundObject_BSTArrayHeapAllocator_ForEach_lambda_168a5c8f

// @f4 0x140dd1dc0  bscore/BSTArray.h:712
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_16bf7479 {
struct Record
{
    uint8_t unknown000[0x1a];
    uint8_t unknown01a;
};

struct Element
{
    Record* record;
    uint8_t unknown008[0x20];
};

struct ElementArray
{
    Element* begin() const { return count == 0 ? 0 : data; }
    Element* end() const { return count == 0 ? 0 : data + count; }

    Element* data;
    uint8_t unknown008[8];
    uint32_t count;
};

struct Context
{
    const uint8_t* key;
    void** receiver;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* receiver, Element& element);

int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_16bf7479(ElementArray* array, Context* functor)
{
    for (Element& element : *array)
    {
        if (element.record->unknown01a == *functor->key)
            BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*functor->receiver, element);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_16bf7479

// @f4 0x140dd1ea0  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_178051ab {
struct Element
{
    uint32_t unknown000;
    uint8_t unknown004[0x4];
    uint8_t unknown008[0x8];
};

class Visitor
{
public:
    uint32_t LockUtils_FindActorToWarn_operator_call(uint32_t value, uint8_t* data);
};

struct Context
{
    Visitor* visitor;
};

class ElementArray
{
public:
    uint32_t BSTArray_ForEach_lambda_178051ab(Context* context);

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::BSTArray_ForEach_lambda_178051ab(Context* functor)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        uint32_t value = element->unknown000;
        result = functor->visitor->LockUtils_FindActorToWarn_operator_call(value, element->unknown008);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_178051ab

// @f4 0x140dd1f20  bscore/BSTArray.h:712
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_1a763ddd {
// addr: 0x140dd1f20
// src: PC_PDB_2019 0x140dd1f20
// src: public symbol name, PC_PDB_2019 0x140dd1f20

struct TESObjectWEAP
{
    uint8_t pad00[0x1a];
    uint8_t ucType;
};


struct TaskQueueInterface
{
    void TaskQueueInterface_QueueReparentWeapon(Actor* apActor, const TESObjectWEAP* apWeap, BGSEquipIndex aIndex, bool abFlag) throw();
};

extern TaskQueueInterface* TaskQueueInterface_pInstance;

struct EquippedItem
{
    TESObjectWEAP* pObject;
    uint8_t pad08[0x10];
    BGSEquipIndex equipIndex;
    uint8_t pad1c[0xc];
};

struct Context
{
    Actor* pActor;
    bool* pFlag;
};

struct Functor
{
    uint8_t* pType;
    Context** ppContext;
};

struct LocalBSTArray
{
    EquippedItem* pData;
    uint64_t uiCapacity;
    uint32_t uiSize;
};

uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_1a763ddd(LocalBSTArray* apArray, Functor* functor) throw()
{
    EquippedItem* pCur = apArray->uiSize == 0 ? 0 : apArray->pData;
    EquippedItem* pEnd = apArray->uiSize == 0 ? 0 : apArray->pData + apArray->uiSize;
    for (; pCur != pEnd; ++pCur)
    {
        if (pCur->pObject->ucType == *functor->pType)
        {
            Context* pCtx = *functor->ppContext;
            if (pCur->pObject)
                TaskQueueInterface_pInstance->TaskQueueInterface_QueueReparentWeapon(pCtx->pActor, pCur->pObject, pCur->equipIndex, *pCtx->pFlag);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_1a763ddd

// @f4 0x140dd1fc0  bscore/BSTArray.h:712
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_1bb1f159 {
// src: PC_PDB_2019 0x140dd1fc0

namespace BSContainer {
    enum ForEachResult {
        STOP = 0,
        CONTINUE = 1
    };
}

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class R> class BSTSmartPointer {};

struct TESObjectWEAP {
    char pad[0x1a];
    unsigned char type;
};

struct Component {
    char pad[0x10];
    void* match;
};

struct EquippedItem {
    TESObjectWEAP* object;
    char pad1[0x10];
    BGSEquipIndex equipIndex;
    char pad2[0x4];
    Component* component;
};

struct CheckObj {
    char pad[0xe0];
    void* match;
};
struct InnerObj {
    CheckObj* check;
};
struct Holder {
    InnerObj* inner;
    void* actor;
};

struct LambdaFunctor {
    unsigned char const* type;
    Holder** holder;
};

struct ActorVirtBase {
    virtual void vf000() = 0;
    virtual void vf001() = 0;
    virtual void vf002() = 0;
    virtual void vf003() = 0;
    virtual void vf004() = 0;
    virtual void vf005() = 0;
    virtual void vf006() = 0;
    virtual void vf007() = 0;
    virtual void vf008() = 0;
    virtual void vf009() = 0;
    virtual void vf010() = 0;
    virtual void vf011() = 0;
    virtual void vf012() = 0;
    virtual void vf013() = 0;
    virtual void vf014() = 0;
    virtual void vf015() = 0;
    virtual void vf016() = 0;
    virtual void vf017() = 0;
    virtual void vf018() = 0;
    virtual void vf019() = 0;
    virtual void vf020() = 0;
    virtual void vf021() = 0;
    virtual void vf022() = 0;
    virtual void vf023() = 0;
    virtual void vf024() = 0;
    virtual void vf025() = 0;
    virtual void vf026() = 0;
    virtual void vf027() = 0;
    virtual void vf028() = 0;
    virtual void vf029() = 0;
    virtual void vf030() = 0;
    virtual void vf031() = 0;
    virtual void vf032() = 0;
    virtual void vf033() = 0;
    virtual void vf034() = 0;
    virtual void vf035() = 0;
    virtual void vf036() = 0;
    virtual void vf037() = 0;
    virtual void vf038() = 0;
    virtual void vf039() = 0;
    virtual void vf040() = 0;
    virtual void vf041() = 0;
    virtual void vf042() = 0;
    virtual void vf043() = 0;
    virtual void vf044() = 0;
    virtual void vf045() = 0;
    virtual void vf046() = 0;
    virtual void vf047() = 0;
    virtual void vf048() = 0;
    virtual void vf049() = 0;
    virtual void vf050() = 0;
    virtual void vf051() = 0;
    virtual void vf052() = 0;
    virtual void vf053() = 0;
    virtual void vf054() = 0;
    virtual void vf055() = 0;
    virtual void vf056() = 0;
    virtual void vf057() = 0;
    virtual void vf058() = 0;
    virtual void vf059() = 0;
    virtual void vf060() = 0;
    virtual void vf061() = 0;
    virtual void vf062() = 0;
    virtual void vf063() = 0;
    virtual void vf064() = 0;
    virtual void vf065() = 0;
    virtual void vf066() = 0;
    virtual void vf067() = 0;
    virtual void vf068() = 0;
    virtual void vf069() = 0;
    virtual void vf070() = 0;
    virtual void vf071() = 0;
    virtual void vf072() = 0;
    virtual void vf073() = 0;
    virtual void vf074() = 0;
    virtual void vf075() = 0;
    virtual void vf076() = 0;
    virtual void vf077() = 0;
    virtual void vf078() = 0;
    virtual void vf079() = 0;
    virtual void vf080() = 0;
    virtual void vf081() = 0;
    virtual void vf082() = 0;
    virtual void vf083() = 0;
    virtual void vf084() = 0;
    virtual void vf085() = 0;
    virtual void vf086() = 0;
    virtual void vf087() = 0;
    virtual void vf088() = 0;
    virtual void vf089() = 0;
    virtual void vf090() = 0;
    virtual void vf091() = 0;
    virtual void vf092() = 0;
    virtual void vf093() = 0;
    virtual void vf094() = 0;
    virtual void vf095() = 0;
    virtual void vf096() = 0;
    virtual void vf097() = 0;
    virtual void vf098() = 0;
    virtual void vf099() = 0;
    virtual void vf100() = 0;
    virtual void vf101() = 0;
    virtual void vf102() = 0;
    virtual void vf103() = 0;
    virtual void vf104() = 0;
    virtual void vf105() = 0;
    virtual void vf106() = 0;
    virtual void vf107() = 0;
    virtual void vf108() = 0;
    virtual void vf109() = 0;
    virtual void vf110() = 0;
    virtual void vf111() = 0;
    virtual void vf112() = 0;
    virtual void vf113() = 0;
    virtual void vf114() = 0;
    virtual void vf115() = 0;
    virtual void vf116() = 0;
    virtual void vf117() = 0;
    virtual void vf118() = 0;
    virtual void vf119() = 0;
    virtual void vf120() = 0;
    virtual void vf121() = 0;
    virtual void vf122() = 0;
    virtual void vf123() = 0;
    virtual void vf124() = 0;
    virtual void vf125() = 0;
    virtual void vf126() = 0;
    virtual void vf127() = 0;
    virtual void vf128() = 0;
    virtual void vf129() = 0;
    virtual void vf130() = 0;
    virtual void vf131() = 0;
    virtual void vf132() = 0;
    virtual void vf133() = 0;
    virtual void vf134() = 0;
    virtual void vf135() = 0;
    virtual void vf136() = 0;
    virtual void vf137() = 0;
    virtual void vf138() = 0;
    virtual void vf139() = 0;
    virtual void vf140() = 0;
    virtual void vf141() = 0;
    virtual void vf142() = 0;
    virtual void vf143() = 0;
    virtual void vf144() = 0;
    virtual void vf145() = 0;
    virtual void vf146() = 0;
    virtual void vf147() = 0;
    virtual void vf148() = 0;
    virtual void vf149() = 0;
    virtual void vf150() = 0;
    virtual void vf151() = 0;
    virtual void vf152() = 0;
    virtual void vf153() = 0;
    virtual void vf154() = 0;
    virtual void vf155() = 0;
    virtual void vf156() = 0;
    virtual void vf157() = 0;
    virtual void vf158() = 0;
    virtual void vf159() = 0;
    virtual void vf160() = 0;
    virtual void vf161() = 0;
};

class Actor : public ActorVirtBase {
public:
    virtual BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> const* GetBiped() = 0;
    void AdjustArrowsInQuiver(BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> const&, BGSEquipIndex, NiNode*);
};

template <class T, class Allocator>
class BSTArrayT : public Allocator, public BSTArrayBase {
public:
    T* begin() const { return size == 0 ? nullptr : (T*)data; }
    T* end() const { return size == 0 ? nullptr : (T*)data + size; }
};

BSContainer::ForEachResult BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_1bb1f159(BSTArrayT<EquippedItem, BSTArrayHeapAllocator> const* self, LambdaFunctor const& functor)
{
    EquippedItem* it = self->begin();
    EquippedItem* last = self->end();
    for (; it != last; ++it) {
        if (it->object->type == *functor.type) {
            Holder* h = *functor.holder;
            if (it->component->match == h->inner->check->match) {
                BGSEquipIndex eqi = it->equipIndex;
                BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> const* sp = ((Actor*)h->actor)->GetBiped();
                ((Actor*)h->actor)->AdjustArrowsInQuiver(*sp, eqi, nullptr);
            }
        }
    }
    return BSContainer::CONTINUE;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_1bb1f159

// @f4 0x140dd2080  bscore/BSTArray.h:700
namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_1d36bcd4 {
// A 40-byte array entry; its fields are not known yet.
struct Entry {
    uint64_t data[5];
};

// The owner: an array of entries after an 8-byte header.
struct Owner {
    void* header;
    BSTArrayHeapAllocator entries;
    BSTArrayBase entryCount;
};

int Actor_lambda_1d36bcd4_operator_call(void* context, Entry* entry);

int BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_1d36bcd4(Owner* owner, void* functor) {
    Entry* last = 0;
    Entry* it = 0;
    if (owner->entryCount.size) {
        it = static_cast<Entry*>(owner->entries.data);
    }
    if (owner->entryCount.size) {
        last = static_cast<Entry*>(owner->entries.data) + owner->entryCount.size;
    }
    int result = 1;
    for (; it != last; ++it) {
        result = Actor_lambda_1d36bcd4_operator_call(functor, it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_1d36bcd4

// @f4 0x140dd2100  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_1f3cc53e {
class TESBoundObject;

// src: PC_PDB_2019 (EffectSetting: its flags at 0x70, its taper duration at 0xc8)
class EffectSetting
{
public:
    enum
    {
        FLAG_NO_DURATION = 0x200,
        FLAG_NO_MAGNITUDE_DURATION = 0x400,
    };

    char cData00[0x70];
    unsigned int uiFlags;       // 0x70
    char cData74[0xc8 - 0x74];
    float fTaperDuration;       // 0xc8
};

// src: PC_PDB_2019 (EffectItem: its effect setting at 0x10)
class EffectItem
{
public:
    int GetDuration() const;

    char cData00[0x10];
    EffectSetting* pEffectSetting;   // 0x10
};

// src: PC_PDB_2019 (MagicItem)
class MagicItem
{
public:
    virtual ~MagicItem();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void InvalidateCommandedActorEffect();
    virtual void CanAddActiveEffect();
    virtual void InitializeData();
    virtual float GetMagnitude(Actor* apCaster, EffectItem* apEffect, TESBoundObject* apSource);   // slot 8
};

namespace MagicTarget
{
    struct IPostCreationModification;
}

// src: PC_PDB_2019 (ActiveEffect: caster 0x48, effect 0x50, spell 0x58, source 0x60, duration 0x7c)
class ActiveEffect
{
public:
    template <class T>
    void ResetMagnitude(float afMagnitude, Actor* apTarget, T* apModification);

    char cData00[0x48];
    Actor* pCaster;              // 0x48
    EffectItem* pEffect;         // 0x50
    MagicItem* pSpell;           // 0x58
    TESBoundObject* pSource;     // 0x60
    char cData68[0x7c - 0x68];
    float fDuration;             // 0x7c
};

struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer: the object pointer)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pObject;
};

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArray<BSTSmartPointer<ActiveEffect>>: 24 bytes, the items at 0x0 and the count at 0x10),
// walked with an iterator that is null when the array is empty.
template <class T>
class EffectArray
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }

        T* pItem;
    };

    iterator begin() const { return iterator(uiSize == 0 ? 0 : pData); }
    iterator end() const { return iterator(uiSize == 0 ? 0 : pData + uiSize); }

    T* pData;                  // 0x00
    unsigned int uiCapacity;   // 0x08
    unsigned int uiPad0C;
    unsigned int uiSize;       // 0x10
};

// BSTArray<BSTSmartPointer<ActiveEffect>>::ForEach<lambda_1f3cc53ea4b38d29df39ed90543805d6> from Actor.cpp, with the
// lambda's body inlined: it restarts each active effect with its full duration (plus its taper) and a freshly computed
// magnitude, and always continues. The symbol map has no name for this instance, so it is defined under its address
// with the array as the explicit first argument (the lambda captures nothing).
// src: PC_PDB_2019 0x140dd2100
BSContainer::ForEachResult BSTArray_ForEach_lambda_1f3cc53e(EffectArray<BSTSmartPointer<ActiveEffect> >& arEffects)
{
    for (EffectArray<BSTSmartPointer<ActiveEffect> >::iterator it = arEffects.begin(), itEnd = arEffects.end(); it != itEnd; ++it)
    {
        const EffectSetting* pSetting = (*it).pObject->pEffect->pEffectSetting;
        const float fTaper = !(pSetting->uiFlags & (EffectSetting::FLAG_NO_DURATION | EffectSetting::FLAG_NO_MAGNITUDE_DURATION)) ? pSetting->fTaperDuration : 0.0f;
        const int iDuration = (*it).pObject->pEffect->GetDuration();
        ActiveEffect* __restrict pActiveEffect = (*it).pObject;   // Q14: __restrict lets the spell's vtable load move above the duration store, as in the game
        pActiveEffect->fDuration = static_cast<float>(iDuration) + fTaper;
        const float fMagnitude = pActiveEffect->pSpell->GetMagnitude(pActiveEffect->pCaster, pActiveEffect->pEffect, pActiveEffect->pSource);
        pActiveEffect->ResetMagnitude<MagicTarget::IPostCreationModification>(fMagnitude, 0, 0);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_lambda_1f3cc53e

// @f4 0x140dd21c0  game/magic/MagicTarget.h:69
namespace ns_ActiveEffectList_ForEach_lambda_1f3cc53e {
struct Listener;
struct ActiveEffectList
{
    Listener** DataA_pBuffer;
    uint32_t DataA_iAllocSize;
    uint32_t allocationFlags;
    uint32_t DataA_iSize;
    uint32_t dispatchFlags;
    uint8_t ucIterating;

    void ActiveEffectList_ForEach_lambda_1f3cc53e();
};

void BSTArray_ForEach_lambda_1f3cc53e(ActiveEffectList* listeners);

void ActiveEffectList::ActiveEffectList_ForEach_lambda_1f3cc53e()
{
    ++ucIterating;
    BSTArray_ForEach_lambda_1f3cc53e(this);
    --ucIterating;
}
}   // namespace ns_ActiveEffectList_ForEach_lambda_1f3cc53e

// @f4 0x140dd21e0  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_21e7ff94 {
// BSTArray_ForEach_lambda_21e7ff94: visits every ref-counted entry of an array with a visitor,
// stopping at the first result other than 1 (continue).


template <class T>
class NiPointer
{
public:
	NiPointer(T* a_object) : object(a_object)
	{
		if (object)
			_InterlockedIncrement((long*)&object->refCount);
	}

	NiPointer(const NiPointer& a_rhs) : object(a_rhs.object)
	{
		if (object)
			_InterlockedIncrement((long*)&object->refCount);
	}

	~NiPointer()
	{
		if (object && _InterlockedDecrement((long*)&object->refCount) == 0)
			object = 0;
	}

	T* object;
};

struct EntryArray
{
	struct iterator
	{
		iterator(RefCounted** a_ptr) : ptr(a_ptr) {}
		bool operator!=(const iterator& a_rhs) const { return ptr != a_rhs.ptr; }
		iterator& operator++() { ++ptr; return *this; }
		RefCounted* operator*() const { return *ptr; }

		RefCounted** ptr;
	};

	iterator begin() { return iterator(size == 0 ? 0 : (RefCounted**)allocator.data); }
	iterator end() { return iterator(size == 0 ? 0 : (RefCounted**)allocator.data + size); }

	BSTArrayHeapAllocator allocator;
	uint32_t size;
};

uint32_t Actor_lambda_21e7ff94_operator_call(void* visitor, NiPointer<RefCounted> entry);

uint32_t BSTArray_ForEach_lambda_21e7ff94(EntryArray* entries, void* functor)
{
	uint32_t result = 1;
	for (EntryArray::iterator it = entries->begin(), last = entries->end(); it != last; ++it) {
		result = [&it, functor]() { return Actor_lambda_21e7ff94_operator_call(functor, NiPointer<RefCounted>(*it)); }();
		if (result != 1)
			break;
	}
	return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_21e7ff94

// @f4 0x140dd2280  shared/extradata/ExtraDataObjects.h:3379
namespace ns_ExtraInteraction_ForEach_lambda_21e7ff94 {
// Acquires the lock.  src: reasoned name
extern "C" void BSSpinLock_Lock(BSSpinLock* aLock, uint32_t aUnused);

// The lock the release is done under.  src: reasoned name (layout from BSSpinLock.h)
extern "C" BSSpinLock ExtraInteraction_Lock;


// Applies the release to the list at +0x18.  src: reasoned name
void BSTArray_ForEach_lambda_21e7ff94(void* aList, void* aObject);

// Releases the lock, taking the owning-thread field with the last count.
// src: reasoned name
static __forceinline void Unlock(BSSpinLock* lock)
{
    uint32_t oldCount = lock->lockCount;
    uint32_t newCount = oldCount - 1;
    if (newCount == 0) {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, newCount, oldCount);
    } else {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}

// Removes one object from the list under the global lock.
// src: reasoned name
void ExtraInteraction_ForEach_lambda_21e7ff94(ExtraInteraction* self, void* arFunctor)
{
    BSSpinLock_Lock(&ExtraInteraction_Lock, 0);
    BSTArray_ForEach_lambda_21e7ff94((char*)self + 0x18, arFunctor);
    Unlock(&ExtraInteraction_Lock);
}
}   // namespace ns_ExtraInteraction_ForEach_lambda_21e7ff94

// @f4 0x140dd22f0  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_23c36457 {
struct RemoveItemData
{
    char pad[0x20];
    void* pObject;
};


struct Visitor
{
    Actor* context;     // 0x00
    RemoveItemData* target;       // 0x08
};

void AIProcess_RemoveQueuedItem(void* a, void* b, uint32_t id);

struct IdArray
{
    uint32_t capacityAndFlags;      // 0x00
    char pad04[4];
    union
    {
        uint32_t* heap;             // 0x08
        uint32_t local[1];
    };
    char pad10[8];
    uint32_t size;                  // 0x18

    uint32_t* data() { return (capacityAndFlags & 0x80000000) ? local : heap; }
    uint32_t* begin() { return size == 0 ? 0 : data(); }
    uint32_t* end() { return size == 0 ? 0 : data() + size; }

    int BSTArray_ForEach_lambda_23c36457(Visitor* visitor);
};

int IdArray::BSTArray_ForEach_lambda_23c36457(Visitor* functor)
{
    uint32_t* it = begin();
    uint32_t* last = end();
    for (; it != last; ++it)
        AIProcess_RemoveQueuedItem(functor->context->pCurrentProcess, functor->target->pObject, *it);
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_lambda_23c36457

// @f4 0x140dd2380  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_2a1e788c {
bool HasIndexedStackActivity(const void* stack, uint32_t index);
int BGSInventoryItem_SumStackCounts(void* p);

struct Elem {
    void* key;
    void* extra;
};

struct Ctx {
    void** match;
    bool* found;
    bool* active;
    uint16_t* value;

    int Visit(Elem* e)
    {
        if (e->key == *match) {
            *found = true;
            *active = HasIndexedStackActivity(e, 0);
            *value = (uint16_t)BGSInventoryItem_SumStackCounts(e);
            return 0;
        }
        return 1;
    }
};

struct Array {
    Elem* data;
    uint32_t pad;
    uint32_t pad2;
    uint32_t size;

    Elem* begin() { return size == 0 ? 0 : data; }
    Elem* end() { return size == 0 ? 0 : data + size; }

    int BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_2a1e788c(Ctx* ctx);
};

int Array::BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_2a1e788c(Ctx* functor)
{
    Elem* it = begin();
    Elem* last = end();
    int result = 1;
    for (; it != last; ++it) {
        int r = 1;
        if (it->key == *functor->match) {
            *functor->found = true;
            *functor->active = HasIndexedStackActivity(it, 0);
            *functor->value = (uint16_t)BGSInventoryItem_SumStackCounts(it);
            r = 0;
        }
        result = r;
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_2a1e788c

// @f4 0x140dd2440  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_2a1e788c {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_2a1e788c(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_2a1e788c(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_2a1e788c on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_lambda_2a1e788c(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_2a1e788c(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_2a1e788c

// @f4 0x140dd2490  bscore/BSTArray.h:700
namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_31ff2ca6 {
// A 40-byte array entry; its fields are not known yet.
struct Entry {
    uint64_t data[5];
};

// The owner: an array of entries after an 8-byte header.
struct Owner {
    void* header;
    BSTArrayHeapAllocator entries;
    BSTArrayBase entryCount;
};

int Actor_lambda_31ff2ca6_operator_call(void* context, Entry* entry);

int BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_31ff2ca6(Owner* owner, void* functor) {
    Entry* last = 0;
    Entry* it = 0;
    if (owner->entryCount.size) {
        it = static_cast<Entry*>(owner->entries.data);
    }
    if (owner->entryCount.size) {
        last = static_cast<Entry*>(owner->entries.data) + owner->entryCount.size;
    }
    int result = 1;
    for (; it != last; ++it) {
        result = Actor_lambda_31ff2ca6_operator_call(functor, it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_31ff2ca6

// @f4 0x140dd2510  bscore/BSTObjectArena.h:401
namespace ns_BSTObjectArena_ForEach_Actor {

struct Object
{
    virtual void v000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v028();
    virtual void v030();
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
    virtual void v190();
    virtual void v198();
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
    virtual void v260();
    virtual void v268();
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
    virtual void* GetCurrentScene();

    uint64_t SourceFiles_pArray;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t pParentCell;
    uint64_t unk0c0;
    uint64_t unk0c8;
    void* field0d0;
    uint64_t unk0d8;
    uint64_t data_pObjectReference;
    uint64_t unk0e8;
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
    uint64_t pSinksA_pBuffer;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t pPendingUnregistersA_pBuffer;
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
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t pEditorLocForm;
    uint64_t pEditorLocation;
    void* pCurrentProcess;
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
    uint32_t hCurrentCombatTarget_iBits;
    uint32_t hMyKiller_iBits;
};

struct Component;


struct MenuTopicManager
{
    uint32_t field00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t hSpeaker;
};

struct Block
{
    Object* entries[32];
    Block* next;
};

struct Container
{
    uint64_t unk00;
    Block* block;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Object** current;
    uint32_t remaining;
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern void* TaskQueueInterface_pInstance;
extern MenuTopicManager* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;

Component* TESObjectREFR_GetWorldSpace(Object* object);
TESObjectCELL* TESWorldSpace_GetCellFromWorldCoord(Component* component, void** field);
void AIProcess_KnockExplosion(void* target, Object* object, void* field, float value);
void Actor_StopInteractingQuick(Object* object, bool first, bool second, bool third);
bool AIProcess_GetKillQueued(void* target);
void TaskQueueInterface_QueueActorKill(void* context, Object* object, float value, int flags, uint8_t first, uint8_t second);
MenuTopicManager* TESObjectREFR_GetHandle(Object* object, uint64_t* local);
void MenuTopicManager_SpeakerShutMenu(MenuTopicManager* state, Object* object, void* value, uint8_t flag);

int BSTObjectArena_ForEach_Actor(Container* self)
{
    Block* block = self->block;
    uint32_t remaining = self->remaining;
    Object** current = self->current;
    Object** blockEnd = (Object **)(&block->next);

    while (remaining != 0)
    {
        Object* object = *current;
        Component* component;
        TESObjectCELL* scanned;
        Object* held;
        Object* retry;
        MenuTopicManager* state;
        MenuTopicManager* tracker;
        uint64_t local;
        uint32_t expected;
        void* value;
        bool force = true;

        --remaining;

        if ((*current)->pCurrentProcess == 0)
            goto nextEntry;

        component = object ? TESObjectREFR_GetWorldSpace(object) : 0;
        scanned = component ? TESWorldSpace_GetCellFromWorldCoord(component, &object->field0d0) : 0;
        if (scanned != 0 && scanned->cCellState == 8)
        {
            retry = *current;
            AIProcess_KnockExplosion(retry->pCurrentProcess, retry, &retry->field0d0, 0.0f);
            goto nextEntry;
        }

        Actor_StopInteractingQuick(*current, force, force, force);
        held = *current;

        if (held->pCurrentProcess != 0)
        {
            if (AIProcess_GetKillQueued(held->pCurrentProcess))
                goto nextEntry;
        }

        held->hMyKiller_iBits = BSUntypedPointerHandle_21_5_hNull;
        TaskQueueInterface_QueueActorKill(TaskQueueInterface_pInstance, held, 0.0f, 0, 1, 0);

        expected = BSTSingletonSDMBase_pinstanceS_MenuTopicManager->hSpeaker;
        state = TESObjectREFR_GetHandle(held, &local);
        if (expected != state->field00)
            goto nextEntry;

        tracker = BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
        value = held->GetCurrentScene();
        MenuTopicManager_SpeakerShutMenu(tracker, held, value, 1);

    nextEntry:
        ++current;
        if (current >= blockEnd)
        {
            block = block->next;
            if (block != 0)
            {
                current = block->entries;
                blockEnd = (Object **)(&block->next);
            }
        }
    }

    return BSContainer::Continue;
}
}   // namespace ns_BSTObjectArena_ForEach_Actor

// @f4 0x140dd2680  bscore/BSTArray.h:712
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_333b013a {
struct UpdateController;

struct ActorValueOwner
{
    unsigned char precedingState[0x40];
    uint32_t mode;
    unsigned char actorSelectionState[0x4c];
    Actor* activeActor;
};

struct UpdateKind
{
    uint8_t type;
};

struct UpdateForm
{
    const void* dispatch;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formID;
    uint16_t formDetails;
    uint8_t type;
};

struct UpdateTarget
{
    unsigned char targetState[0x28];
    UpdateController* controller;
};

struct UpdateEntry
{
    UpdateForm* form;
    unsigned char entryState[0x18];
    UpdateTarget* target;
};

struct ActorReference
{
    Actor* actor;
};

struct ActorContext
{
    ActorReference* reference;
};

struct UpdateRequest
{
    UpdateKind* kind;
    ActorContext** context;
};

extern float appTimer_fDelta;
extern ActorValueOwner* BSTSingletonSDMBase_pinstanceS_VATS;
float VATS_GetUpdateMult(ActorValueOwner* owner, Actor* actor);
void MuzzleFlash_Update(UpdateController* controller, float delta, Actor* actor);

struct UpdateEntryArray
{
    UpdateEntry* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

    UpdateEntry* Iterator(uint32_t index) const
    {
        UpdateEntry* iterator = 0;
        if (count)
        {
            iterator = entries + index;
        }
        return iterator;
    }

    uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_333b013a(const UpdateRequest& request);
};

uint32_t UpdateEntryArray::BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_333b013a(const UpdateRequest& functor)
{
    UpdateEntry* entry = Iterator(0);
    UpdateEntry* end = Iterator(count);
    for (; entry != end; ++entry)
    {
        if (entry->form->type == functor.kind->type)
        {
            UpdateController* controller = entry->target->controller;
            if (controller)
            {
                const ActorReference* reference = (*functor.context)->reference;
                float delta = appTimer_fDelta;
                ActorValueOwner* owner = BSTSingletonSDMBase_pinstanceS_VATS;
                if (owner->mode == 1 && reference->actor == owner->activeActor)
                {
                    delta *= VATS_GetUpdateMult(owner, reference->actor);
                }
                MuzzleFlash_Update(controller, delta, reference->actor);
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_333b013a

// @f4 0x140dd2760  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_346f0c03 {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
};

struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const { return base.size == 0 ? 0 : static_cast<Element*>(allocator.data); }
    Element* end() const { return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size; }
};

extern bool BGSInventoryItem_IsEquipped_uint(Element* element, int flags);
extern int CalcEquippedWeightFunctor_operator_call(void* context, Element* element);

inline int Visit(Element* element, void** context) {
    if (BGSInventoryItem_IsEquipped_uint(element, 0)) {
        return CalcEquippedWeightFunctor_operator_call(*context, element);
    }
    return 1;
}

// Visits each element; stops at the first result other than 1.
int BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_346f0c03(ElementList* list, void** functor) {
    int result = 1;
    for (Element& element : *list) {
        result = Visit(&element, functor);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_346f0c03

// @f4 0x140dd27f0  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_346f0c03 {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_346f0c03(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_346f0c03(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_346f0c03 on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_lambda_346f0c03(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_346f0c03(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_346f0c03

// @f4 0x140dd2840  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_a0726c5a {
struct ElementPair
{
    uint64_t key;
    void* object;
};

struct ObjectWithType
{
    uint8_t unk00[0x18];
    int32_t type;
};

struct PairArray
{
    ElementPair* data;
    uint8_t unk08[8];
    uint32_t count;
};

void ActorKnowledge_CalculateFightReaction(ObjectWithType* object);

int BSTArray_ForEach_lambda_a0726c5a(PairArray* array)
{
    ElementPair* end = 0;
    ElementPair* begin = 0;
    if (array->count != 0)
    {
        begin = array->data;
        end = begin + array->count;
    }
    for (ElementPair* pair = begin; pair != end; ++pair)
    {
        ObjectWithType* object = (ObjectWithType*)pair->object;
        if (object->type == 4)
            ActorKnowledge_CalculateFightReaction(object);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_lambda_a0726c5a

// @f4 0x140dd2890  bscore/BSTArray.h:712
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_3b108852 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Element;

struct Object3
{
    Object5* m0; // +0x0
};

struct Object4
{
    unsigned char m0; // +0x0
};

struct Object5
{
    uint8_t pad0[0x1a];
    unsigned char m1a; // +0x1a
};

struct Object6
{
    Object7* m0; // +0x0
};

struct Object7
{
    void* m0; // +0x0
};

struct Object2
{
    Object4* m0; // +0x0
    Object6* m8; // +0x8
};

struct Element
{
    Object5* m0; // +0x0
    uint8_t pad8[0x20];
};

struct Object
{
    void* m0; // +0x0
    unsigned char pad8[0x8];
    uint32_t m10; // +0x10
    bool empty() const { return m10 == 0; }
    Element* begin() const { return empty() ? 0 : (Element*)m0; }
    Element* end() const { return empty() ? 0 : (Element*)m0 + m10; }
    int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_3b108852(Object2* apArg2);
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void*, void*) throw();

int Object::BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_3b108852(Object2* __restrict functor)
{
    Element* first = begin();
    Element* last = end();
    for (Element* cur = first; cur != last; ++cur)
    {
        if (cur->m0->m1a == functor->m0->m0)
        {
            BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(functor->m8->m0->m0, cur);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_3b108852

// @f4 0x140dd2910  bscore/BSTArray.h:712
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_3b553644 {
// addr: 0x140dd2910
// src: RTTI, PC_PDB_2019 0x140dd2910


struct AimBase {
};


struct EquippedItemComponent {
    char pad[0x20];
    AimModel* aimModel;
};

struct EquippedItem {
    TESForm* object;
    char pad[0x18];
    EquippedItemComponent* component;
};

struct LambdaFunctor {
    unsigned char const* type;
};

struct Array : public BSTArrayHeapAllocator, public BSTArrayBase {
};

extern "C" float appTimer_fDelta;

int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_3b553644(Array const* self, LambdaFunctor const& functor)
{
    EquippedItem* it = self->size == 0 ? 0 : (EquippedItem*)self->data;
    EquippedItem* last = self->size == 0 ? 0 : (EquippedItem*)self->data + self->size;
    for (; it != last; ++it) {
        if (it->object->cFormType == *functor.type) {
            AimModel* aim = it->component->aimModel;
            if (aim) {
                aim->Update(appTimer_fDelta);
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_3b553644

// @f4 0x140dd29a0  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_3d1c463c {
// addr: 0x140dd29a0
// src: reasoned, PC_PDB_2019 0x140dd29a0
// BSTArray<BGSInventoryItem>::ForEach with the armor rating lambda: hands each inventory item that has an
// indexed stack activity to the armor rating visitor and stops as soon as the visitor does not ask to continue.


enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};

class LocalBGSInventoryItem
{
public:
    void* pObject;      // 0x00
    void* pStackData;   // 0x08
};

bool BGSInventoryItem_IsEquipped_uint(const void* apItem, uint32_t auiStackIndex);

class ArmorRatingVisitor
{
public:
    ForEachResult ActorUtils_ArmorRatingVisitorBase_operator_call(const LocalBGSInventoryItem& arItem, uint32_t auiStackIndex);
};

struct ArmorRatingFunctor
{
    ArmorRatingVisitor* pVisitor;   // 0x00

    ForEachResult operator()(const LocalBGSInventoryItem& arItem) const
    {
        if (BGSInventoryItem_IsEquipped_uint(&arItem, 0))
            return pVisitor->ActorUtils_ArmorRatingVisitorBase_operator_call(arItem, 0xFFFFFFFF);
        return kContinue;
    }
};

class InventoryItemArray
{
public:
    LocalBGSInventoryItem* pData;   // 0x00
    uint32_t uiCapacity;                 // 0x08
    uint32_t uiPad0C;                    // 0x0c
    uint32_t uiSize;                     // 0x10

    const LocalBGSInventoryItem* begin() const { return uiSize ? pData : 0; }
    const LocalBGSInventoryItem* end() const { return uiSize ? pData + uiSize : 0; }

    ForEachResult BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_3d1c463c(const ArmorRatingFunctor& arFunctor) const;
};

ForEachResult InventoryItemArray::BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_3d1c463c(const ArmorRatingFunctor& functor) const
{
    const LocalBGSInventoryItem* pEnd = 0;
    const LocalBGSInventoryItem* pIter = 0;
    if (uiSize)
    {
        pIter = pData;
        pEnd = pIter + uiSize;
    }
    ForEachResult eResult = kContinue;
    for (; pIter != pEnd; ++pIter)
    {
        eResult = functor(*pIter);
        if (eResult != kContinue)
            break;
    }
    return eResult;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_3d1c463c

// @f4 0x140dd2a30  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_3d1c463c {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_3d1c463c(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_3d1c463c(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_3d1c463c on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_lambda_3d1c463c(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_3d1c463c(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_3d1c463c

// @f4 0x140dd2a80  bscore/BSTArray.h:712
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_41326815 {
struct Element
{
    uint8_t unknown000[0x28];
};

class Visitor
{
public:
    uint32_t Actor_lambda_41326815_operator_call(Element* element);
};

class ElementArray
{
public:
    uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_41326815(Visitor* visitor);

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_41326815(Visitor* functor)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        result = functor->Actor_lambda_41326815_operator_call(element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_41326815

// @f4 0x140dd2b00  bscore/BSTArray.h:700
namespace ns_BSTArray_EquippedWeapon_BSScrapArrayAllocator_ForEach_lambda_419dc0a2 {
// A 40-byte array entry; its fields are not known yet.
struct Entry {
    uint64_t data[5];
};

// The owner: an array of entries after an 8-byte header.
struct Owner {
    void* header;
    BSTArrayHeapAllocator entries;
    BSTArrayBase entryCount;
};

int Actor_lambda_419dc0a2_operator_call(void* context, Entry* entry);

int BSTArray_EquippedWeapon_BSScrapArrayAllocator_ForEach_lambda_419dc0a2(Owner* owner, void* functor) {
    Entry* last = 0;
    Entry* it = 0;
    if (owner->entryCount.size) {
        it = static_cast<Entry*>(owner->entries.data);
    }
    if (owner->entryCount.size) {
        last = static_cast<Entry*>(owner->entries.data) + owner->entryCount.size;
    }
    int result = 1;
    for (; it != last; ++it) {
        result = Actor_lambda_419dc0a2_operator_call(functor, it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_EquippedWeapon_BSScrapArrayAllocator_ForEach_lambda_419dc0a2

// @f4 0x140dd2b80  bscore/BSTArray.h:712
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_4512e3f0 {
// BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_4512e3f0: hands each item of an array whose object has the filter's type to Actor_lambda_8d7d4a04_operator_call with the filter's
// target, stopping with that result when it is anything but 1 (continue); 1 otherwise. The array, its items and the
// filter are private stand-ins; BSTArray's begin/end are written as the shared header's fields allow.

struct TypedObject
{
    uint8_t unknown000[0x1a];
    uint8_t type;
};

struct Item
{
    TypedObject* object;
    uint8_t unknown008[0x20];
};

class Target;

uint32_t Actor_lambda_8d7d4a04_operator_call(Target* target, Item* item);

struct TypeFilter
{
    uint32_t operator()(Item& item) const
    {
        return item.object->type == *type ? Actor_lambda_8d7d4a04_operator_call(*target, &item) : 1;
    }

    const uint8_t* type;
    Target** target;
};

struct ItemArray
{
    bool empty() const { return base.size == 0; }
    Item* begin() { return empty() ? 0 : static_cast<Item*>(allocator.data); }
    Item* end() { return empty() ? 0 : static_cast<Item*>(allocator.data) + base.size; }

    uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_4512e3f0(TypeFilter& filter);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t ItemArray::BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_4512e3f0(TypeFilter& functor)
{
    uint32_t result = 1;
    for (Item& item : *this)
    {
        result = functor(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_4512e3f0

// @f4 0x140dd2d50  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_47a53347 {
// Only the addresses of these types matter here.  src: PDB 1.10.155
struct BGSInventoryItem;
struct InventoryForEachFunctor;


// BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> layout.  src: PDB 1.10.155
struct InventoryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// src: PDB 1.10.155  BGSInventoryList
struct BGSInventoryList {
    char pad0[0x58];
    InventoryArray DataA;
    float fCachedWeight;
    uint32_t hOwner;
    BSReadWriteLock RWLock;
    void ForEach(const InventoryForEachFunctor* arFunctor);
};

// Callees.  src: PDB 1.10.155
extern void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);                                         // BSReadWriteLock::LockForRead
extern void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_47a53347(InventoryArray* array, const InventoryForEachFunctor* functor); // BSTArray<...>::ForEach
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);                                         // BSReadWriteLock::UnlockRead

// Takes the lock for reading and keeps its address for the matching unlock.
struct ReadLockScope {
    BSReadWriteLock* lock;
    ReadLockScope(BSReadWriteLock* l) : lock(l) { BSReadWriteLock_LockForRead(l); }
};

// BGSInventoryList::ForEach<lambda_47a53347c5ef0374903a448eff2a5f04>  src: PDB 1.10.155
void BGSInventoryList::ForEach(const InventoryForEachFunctor* arFunctor)
{
    ReadLockScope guard(&RWLock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_47a53347(&DataA, arFunctor);
    if (guard.lock != nullptr)
        BSReadWriteLock_UnlockRead(guard.lock);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_47a53347

// @f4 0x140dd2e00  bscore/BSTArray.h:712
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_518907a6 {
struct TaggedObject;

// Descriptor of a tracked item; only its category is read here.
struct ItemDescriptor
{
    uint8_t pad00[0x1A];
    uint8_t category;  // 0x1A
};

// One tracked item: its descriptor and the object that handles it.
struct TrackedItem
{
    ItemDescriptor* descriptor;  // 0x00
    uint64_t pad08[3];
    TaggedObject* handler;       // 0x20
};

// Category to match, passed by address.
struct CategoryFilter
{
    const uint8_t* category;
};

void EquippedWeaponData_ReleaseSounds(TaggedObject* handler, bool flag);

// BSTArray<TrackedItem>.
struct TrackedItemArray : BSTArrayHeapAllocator, BSTArrayBase
{
    TrackedItem* begin() const { return size == 0 ? 0 : static_cast<TrackedItem*>(data); }
    TrackedItem* end() const { return size == 0 ? 0 : static_cast<TrackedItem*>(data) + size; }

    int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_518907a6(const CategoryFilter& filter);
};

// Flags the handler of every item in the filter's category.
int TrackedItemArray::BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_518907a6(const CategoryFilter& functor)
{
    TrackedItem* it = begin();
    TrackedItem* last = end();
    for (; it != last; ++it)
    {
        if (it->descriptor->category == *functor.category)
            EquippedWeaponData_ReleaseSounds(it->handler, true);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_518907a6

// @f4 0x140dd2e80  bscore/BSTArray.h:712
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_5231fff4 {

// A form's type byte.  src: F4SE (GameForms.h, formType at 0x1A)
struct TESForm {
    char pad00[0x1A];
    unsigned char formType;  // +0x1A
};


// A form together with its instance data.  src: PDB 1.10.155
struct BGSObjectInstance {
    TESForm* pObject;      // +0x00
    TBO_InstanceData* spInstanceData;  // +0x08
};

// One entry of an actor's equipped-item array.  src: PDB 1.10.155
struct EquippedItem {
    BGSObjectInstance Item;     // +0x00
    const BGSEquipSlot* pEquipSlot;     // +0x10
    BGSEquipIndex EquipIndex;   // +0x18
    EquippedItemData* spData;               // +0x20
};

// Actor::PrecacheData::<lambda_95afeccb95e6927aee22534f2e0c0409>: the actor
// the outer closure belongs to.  src: PDB 1.10.155
struct PrecacheDataLambda {
    Actor* __this;  // +0x00
};

// AIProcess::ForEachEquippedWeapon::<lambda_0024e56185ad56e07e4691319f626faa>.
// src: PDB 1.10.155
struct EquippedWeaponLambda {
    const PrecacheDataLambda* arFunctor;  // +0x00
};

// AIProcess::ForEachEquippedItem::<lambda_5231fff4b4213e04bc5842fbce3874bf>.
// src: PDB 1.10.155
struct EquippedItemLambda {
    unsigned char* aeFormType;                // +0x00
    const EquippedWeaponLambda* arFunctor;    // +0x08
};

// BSTArray<EquippedItem,BSTArrayHeapAllocator>.  src: PDB 1.10.155
struct EquippedItemArray {
    BSTArrayHeapAllocator allocator;  // +0x00
    BSTArrayBase base;                // +0x10

    EquippedItem* data() const { return static_cast<EquippedItem*>(allocator.data); }

    EquippedItem* begin() const
    {
        if (base.size == 0)
            return nullptr;
        return data();
    }

    EquippedItem* end() const
    {
        EquippedItem* pItem = nullptr;
        if (base.size != 0)
            pItem = data() + base.size;
        return pItem;
    }
};

extern NiAVObject* Actor_GetFireNode(Actor* pActor, BGSEquipIndex slot);  // Actor::GetFireNode

// BSTArray<EquippedItem,BSTArrayHeapAllocator>::ForEach<<lambda_5231fff4b4213e04bc5842fbce3874bf> >  src: PC_PDB_2019 0x140dd2e80
int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_5231fff4(const EquippedItemArray* pArray, const EquippedItemLambda* functor)
{
    for (EquippedItem* pItem = pArray->begin(), *pItemEnd = pArray->end(); pItem != pItemEnd; ++pItem)
    {
        if (pItem->Item.pObject->formType == *functor->aeFormType)
            Actor_GetFireNode(functor->arFunctor->arFunctor->__this, pItem->EquipIndex);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_5231fff4

// @f4 0x140dd2f00  bscore/BSTArray.h:712
namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_56ca07aa {
class Entry;

extern "C" void MagicItem_Preload(Entry* entry);

class EntryArray
{
public:
    uint32_t BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_56ca07aa();

    Entry** entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t EntryArray::BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_56ca07aa()
{
    Entry** current = count == 0 ? 0 : entries;
    Entry** end = count == 0 ? 0 : entries + count;
    for (; current != end; ++current)
    {
        Entry* entry = *current;
        if (entry != 0)
            MagicItem_Preload(entry);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_56ca07aa

// @f4 0x140dd2f50  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_982407ef {
struct Item
{
    void* a;
    void* b;
};

bool BGSInventoryItem_IsEquipped_uint(Item* item, void* arg);
int GetClothingValueVisitor_operator_call(void* visitor, Item* item);

struct ItemList
{
    Item* data;       // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    Item* begin() { return size == 0 ? 0 : data; }
    Item* end() { return size == 0 ? 0 : data + size; }
};

int BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_982407ef(ItemList* list, void** functor)
{
    Item* it = list->begin();
    Item* last = list->end();
    int result = 1;
    for (; it != last; ++it)
    {
        if (BGSInventoryItem_IsEquipped_uint(it, 0))
        {
            result = GetClothingValueVisitor_operator_call(*functor, it);
            if (result != 1)
                break;
        }
        else
        {
            result = 1;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_982407ef

// @f4 0x140dd2fe0  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_982407ef {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_982407ef(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_982407ef(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_982407ef on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_lambda_982407ef(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_982407ef(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_982407ef

// @f4 0x140dd3030  bscore/BSTArray.h:712
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_6952106a {
struct Actor {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58();
    virtual void s59();
    virtual void s60();
    virtual void s61();
    virtual void s62();
    virtual void s63();
    virtual void s64();
    virtual void s65();
    virtual void s66();
    virtual void s67();
    virtual void s68();
    virtual void s69();
    virtual void s70();
    virtual void s71();
    virtual void s72();
    virtual void s73();
    virtual void s74();
    virtual void s75();
    virtual void s76();
    virtual void s77();
    virtual void s78();
    virtual void s79();
    virtual void s80();
    virtual void s81();
    virtual void s82();
    virtual void s83();
    virtual void s84();
    virtual void s85();
    virtual void s86();
    virtual void s87();
    virtual void s88();
    virtual void s89();
    virtual void s90();
    virtual void s91();
    virtual void s92();
    virtual void s93();
    virtual void s94();
    virtual void s95();
    virtual void s96();
    virtual void s97();
    virtual void s98();
    virtual void s99();
    virtual void s100();
    virtual void s101();
    virtual void s102();
    virtual void s103();
    virtual void s104();
    virtual void s105();
    virtual void s106();
    virtual void s107();
    virtual void s108();
    virtual void s109();
    virtual void s110();
    virtual void s111();
    virtual void s112();
    virtual void s113();
    virtual void s114();
    virtual void s115();
    virtual void s116();
    virtual void s117();
    virtual void s118();
    virtual void s119();
    virtual void s120();
    virtual void s121();
    virtual void s122();
    virtual void s123();
    virtual void s124();
    virtual void s125();
    virtual void s126();
    virtual void s127();
    virtual void s128();
    virtual void s129();
    virtual void s130();
    virtual void s131();
    virtual void s132();
    virtual void s133();
    virtual void s134();
    virtual void s135();
    virtual void s136();
    virtual void s137();
    virtual void s138();
    virtual void s139();
    virtual void s140();
    virtual void s141();
    virtual void s142();
    virtual void s143();
    virtual void s144();
    virtual void s145();
    virtual void s146();
    virtual void s147();
    virtual void s148();
    virtual void s149();
    virtual void s150();
    virtual void s151();
    virtual void s152();
    virtual void s153();
    virtual void s154();
    virtual void s155();
    virtual void s156();
    virtual void s157();
    virtual void s158();
    virtual void s159();
    virtual void s160();
    virtual void s161();
    virtual __int64 s162(int, __int64);
};

__declspec(noalias) void Actor_AdjustArrowsInQuiver(__int64, __int64, int, int);

struct BA_167e { struct E { char b[40]; }; E* data; __int64 pad; unsigned int size; E* begin() { return size == 0 ? 0 : data; } E* end() { return size == 0 ? 0 : data + size; } }; int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_6952106a(__int64 self, __int64 functor)
{
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    struct { __int64 rz_v; } v1010;


    __int64 v1013;
    __int64 rz_v2;
    unsigned int v1015;
    __int64 v1016;
    __int64 v1017;
    __int64 v1018;
    __int64 v1019;
    __int64 v1020;
    __int64 v1021;
    unsigned int v1022;
    unsigned int v1023;
    __int64 v1024;
    __int64 v1025;
    struct { unsigned int rz_v; } v1026;
    __int64 v1027;
    __int64 v1032;
    __int64 v1041;

    __int64 v1043;
    unsigned int rz_v3;
    unsigned int v1062;


    v1006 = (unsigned int)(*(int*)((char*)((__int64)(self)) + 16));
    ;
    v1008 = (__int64)((__int64)(functor));
    v1009 = (__int64)((__int64)(self));
    ;
    v1010.rz_v = (__int64)(((BA_167e*)((__int64)(self)))->begin()); v1007 = (__int64)(((BA_167e*)((__int64)(self)))->end());
    ;
    ;
    ;
    ;
    ;
    ;
    ;
    if (v1010.rz_v != v1007) {
        do {
            v1013 = (__int64)(*(__int64*)((char*)(v1008)));
            rz_v2 = (__int64)(*(__int64*)((char*)(v1010.rz_v)));
            v1015 = (unsigned int)(*(unsigned char*)((char*)(v1013)));
            if ((unsigned char)*(unsigned char*)((char*)(rz_v2) + 26) == (unsigned char)(v1015)) {
                v1016 = (__int64)(*(__int64*)((char*)(v1008) + 8));
                v1017 = (__int64)(*(__int64*)((char*)(v1010.rz_v) + 32));
                v1018 = (__int64)(*(__int64*)((char*)(v1016)));
                v1019 = (__int64)(*(__int64*)((char*)(v1018)));
                v1020 = (__int64)(*(__int64*)((char*)(v1019)));
                if ((__int64)*(__int64*)((char*)(v1017) + 16) == v1020) {
                    v1021 = (__int64)(*(__int64*)((char*)(v1018) + 8));
                    v1022 = (unsigned int)(*(int*)((char*)(v1021)));
                    v1023 = (unsigned int)(((unsigned int)*(int*)((char*)(v1017) + 24) < v1022) ? (unsigned int)*(int*)((char*)(v1017) + 24) : v1022);
                    *(int*)((char*)(v1017) + 24) = (int)(v1023);
                    v1024 = (__int64)(*(__int64*)((char*)(v1018) + 8));
                    *(int*)((char*)(v1024)) -= (int)(v1023);
                    v1025 = (__int64)(*(__int64*)((char*)(v1018) + 16));
                    v1026.rz_v = (unsigned int)(*(int*)((char*)(v1010.rz_v) + 24));
                    v1027 = (__int64)(*(__int64*)((char*)(v1025)));
                    v1032 = (__int64)((Actor*)(v1025))->s162((int)((int)(v1023)), (__int64)(v1017));
                    v1041 = (__int64)(*(__int64*)((char*)(v1018) + 16));

                    v1043 = (__int64)(v1032);
                    rz_v3 = (unsigned int)(v1026.rz_v);
                    Actor_AdjustArrowsInQuiver((__int64)(v1041), (__int64)(v1043), (int)((int)(rz_v3)), (int)((int)(((unsigned int)((unsigned int)0)))));
                }
            }
            v1010.rz_v = (__int64)(v1010.rz_v + (__int64)40);
        } while (v1010.rz_v != v1007);
    }
    v1062 = (unsigned int)((int)1);
    return (int)((int)(v1062));
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_6952106a

// @f4 0x140dd3100  bscore/BSTArray.h:712
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_7207c04f {
// src: PC_PDB_2019 0x140dd3100

namespace BSContainer {
    enum ForEachResult { STOP = 0, CONTINUE = 1 };
}

class TESObjectWEAP {
public:
    char pad[0x1a];
    unsigned char type;
};



class EquippedItem {
public:
    TESObjectWEAP* object;
    char pad[0x10];
    BGSEquipIndex equipIndex;
    char pad2[4];
    EquippedWeaponData* weaponData;
};

struct Holder {
    Actor* actor;
    void** process;
};

struct MatchHolder {
    unsigned char const* type;
    Holder** holder;
};

struct NotifyArgs {
    unsigned int code;
    BGSEquipIndex index;
};

extern void* TaskQueueInterface_pInstance;
extern "C" void TaskQueueInterface_QueueReparentWeapon(void*, void*, void*, BGSEquipIndex, bool);
extern "C" void AIProcess_NotifyInventoryEvent(void*, void*);
extern "C" void EquippedWeaponData_ReleaseSounds(void*, uint8_t);

template <class T, class Allocator>
class BSTArrayT : public Allocator, public BSTArrayBase {
public:
    T* begin() const { return 0 == size ? nullptr : (T*)data; }
    T* end() const { return size == 0 ? nullptr : (T*)data + size; }
};

BSContainer::ForEachResult BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_7207c04f(BSTArrayT<EquippedItem, BSTArrayHeapAllocator> const* self, MatchHolder const& functor)
{
    EquippedItem* it = self->begin();
    EquippedItem* last = self->end();
    for (; it != last; ++it) {
        if (it->object->type == *functor.type) {
            Holder* __restrict h = *functor.holder;
            TESObjectWEAP* __restrict weapon = it->object;
            if (weapon) {
                BGSEquipIndex eqi = it->equipIndex;
                TaskQueueInterface_QueueReparentWeapon(TaskQueueInterface_pInstance, h->actor, weapon, eqi, false);
            }

            void** pp = h->process;
            NotifyArgs args;
            args.code = 0x2;
            args.index = ((&it->equipIndex)[0]);
            AIProcess_NotifyInventoryEvent(*pp, &args);
            EquippedWeaponData_ReleaseSounds(it->weaponData, false);
        }
    }
    return BSContainer::CONTINUE;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_7207c04f

// @f4 0x140dd31d0  bscore/BSTArray.h:712
namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_7ec0060f {
class Entry;

extern "C" void MagicItem_Preload(Entry* entry);

class EntryArray
{
public:
    uint32_t BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_7ec0060f();

    Entry** entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t EntryArray::BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_7ec0060f()
{
    Entry** current = count == 0 ? 0 : entries;
    Entry** end = count == 0 ? 0 : entries + count;
    for (; current != end; ++current)
    {
        Entry* entry = *current;
        if (entry != 0)
            MagicItem_Preload(entry);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_7ec0060f

// @f4 0x140dd3220  bscore/BSTArray.h:712
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_800ab743 {
struct Info
{
    char pad00[0x1a];
    uint8_t kind;               // 0x1a
};

struct Entry
{
    Info* info;       // 0x00
    char pad08[0x18 - 8];
    uint32_t id;                // 0x18
    char pad1c[0x28 - 0x1c];
};

struct Target;
void Actor_RemoveTorch(Target* target, uint32_t id);

struct Context
{
    uint8_t* kind;              // 0x00
    Target** target;  // 0x08
};

struct List
{
    Entry* data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    Entry* begin() { return size == 0 ? 0 : data; }
    Entry* end() { return size == 0 ? 0 : data + size; }
};

int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_800ab743(List* list, Context* functor)
{
    Entry* it = list->begin();
    Entry* last = list->end();
    for (; it != last; ++it)
    {
        if (it->info->kind == *functor->kind)
            Actor_RemoveTorch(*functor->target, it->id);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_800ab743

// @f4 0x140dd32a0  bscore/BSTArray.h:712
namespace Movement { struct MaxSpeeds; }
class BGSMovementType
{
public:
    static BGSMovementType* GetMovementTypeFromID(const BSFixedString& arID);
    char pad[0x28];
    char speeds[1];     // 0x28
};
namespace MovementUtils { bool CanStrafe(const Movement::MaxSpeeds& arSpeeds); }

struct StrafeFunctor
{
    bool* pCanStrafe;

    int operator()(const BSFixedString& arID) const
    {
        BGSMovementType* t = BGSMovementType::GetMovementTypeFromID(arID);
        *pCanStrafe = t && MovementUtils::CanStrafe(*(const Movement::MaxSpeeds*)t->speeds);
        return *pCanStrafe == 0 ? 1 : 0;
    }
};

class ArrayOfStrings
{
public:
    int BSTArray_BSFixedString_BSTArrayHeapAllocator_ForEach_lambda_83310ab6(const StrafeFunctor& functor) const;

    BSFixedString* data;    // 0x00
    uint32_t cap;           // 0x08
    uint32_t pad0c;
    uint32_t size;          // 0x10
};

int ArrayOfStrings::BSTArray_BSFixedString_BSTArrayHeapAllocator_ForEach_lambda_83310ab6(const StrafeFunctor& functor) const
{
    const BSFixedString* it = size == 0 ? 0 : data;
    const BSFixedString* end = size == 0 ? 0 : data + size;
    int result = 1;
    for (; it != end; ++it)
    {
        result = functor(*it);
        if (result != 1)
            break;
    }
    return result;
}

// @f4 0x140dd3340  bscore/BSTArray.h:712
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_8f566b79 {
// BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_8f566b79: hands each item of an array whose object has the filter's type to Actor_lambda_a33f43eb_operator_call with the filter's
// target, stopping with that result when it is anything but 1 (continue); 1 otherwise. The array, its items and the
// filter are private stand-ins; BSTArray's begin/end are written as the shared header's fields allow.

struct TypedObject
{
    uint8_t unknown000[0x1a];
    uint8_t type;
};

struct Item
{
    TypedObject* object;
    uint8_t unknown008[0x20];
};

class Target;

uint32_t Actor_lambda_a33f43eb_operator_call(Target* target, Item* item);

struct TypeFilter
{
    uint32_t operator()(Item& item) const
    {
        return item.object->type == *type ? Actor_lambda_a33f43eb_operator_call(*target, &item) : 1;
    }

    const uint8_t* type;
    Target** target;
};

struct ItemArray
{
    bool empty() const { return base.size == 0; }
    Item* begin() { return empty() ? 0 : static_cast<Item*>(allocator.data); }
    Item* end() { return empty() ? 0 : static_cast<Item*>(allocator.data) + base.size; }

    uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_8f566b79(TypeFilter& filter);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t ItemArray::BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_8f566b79(TypeFilter& functor)
{
    uint32_t result = 1;
    for (Item& item : *this)
    {
        result = functor(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_8f566b79

// @f4 0x140dd34d0  shared/extradata/ExtraDataObjects.h:3379
namespace ns_ExtraInteraction_ForEach_lambda_8fcb0e5b {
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
};

void BSTArray_ForEach_lambda_8fcb0e5b(void* part, void* argument) throw();  // the work done under the lock

// src: reasoned name (one instance of a template). Runs 0x1409c7060 on the part at +0x18 with the argument while
// holding the shared lock.
void ExtraInteraction_ForEach_lambda_8fcb0e5b(ExtraInteraction* owner, void* arFunctor)
{
    BSAutoSpinLock locker(&ExtraInteraction_Lock);
    BSTArray_ForEach_lambda_8fcb0e5b(owner->part, arFunctor);
}
}   // namespace ns_ExtraInteraction_ForEach_lambda_8fcb0e5b

// @f4 0x140dd3540  bscore/BSTArray.h:712
namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_971a580d {
extern "C" void MagicItem_Unload(void* element, uint8_t flag);

class ObjectArray
{
public:
    uint32_t BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_971a580d();

    void** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ObjectArray::BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_971a580d()
{
    void** begin = count == 0 ? 0 : items;
    void** end = count == 0 ? 0 : items + count;
    for (void** element = begin; element != end; ++element)
    {
        void* item = *element;
        if (item)
            MagicItem_Unload(item, 1);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_971a580d

// @f4 0x140dd3590  bscore/BSTArray.h:712
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_98ac00c4 {
// BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_98ac00c4: hands each item of an array whose object has the filter's type to Actor_lambda_f6f6bef4_operator_call with the filter's
// target, stopping with that result when it is anything but 1 (continue); 1 otherwise. The array, its items and the
// filter are private stand-ins; BSTArray's begin/end are written as the shared header's fields allow.

struct TypedObject
{
    uint8_t unknown000[0x1a];
    uint8_t type;
};

struct Item
{
    TypedObject* object;
    uint8_t unknown008[0x20];
};

class Target;

uint32_t Actor_lambda_f6f6bef4_operator_call(Target* target, Item* item);

struct TypeFilter
{
    uint32_t operator()(Item& item) const
    {
        return item.object->type == *type ? Actor_lambda_f6f6bef4_operator_call(*target, &item) : 1;
    }

    const uint8_t* type;
    Target** target;
};

struct ItemArray
{
    bool empty() const { return base.size == 0; }
    Item* begin() { return empty() ? 0 : static_cast<Item*>(allocator.data); }
    Item* end() { return empty() ? 0 : static_cast<Item*>(allocator.data) + base.size; }

    uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_98ac00c4(TypeFilter& filter);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t ItemArray::BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_98ac00c4(TypeFilter& functor)
{
    uint32_t result = 1;
    for (Item& item : *this)
    {
        result = functor(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_98ac00c4

// @f4 0x140dd36c0  shared/extradata/ExtraDataObjects.h:3379
namespace ns_ExtraInteraction_ForEach_lambda_9a100de1 {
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

void BSTArray_ForEach_lambda_9a100de1(void* part, void* argument) throw();  // the work done under the lock

// src: reasoned name (one instance of a template). Runs 0x1409c7060 on the part at +0x18 with the argument while
// holding the shared lock.
void ExtraInteraction::ForEach(void* arFunctor)
{
    BSAutoSpinLock locker(&ExtraInteraction_Lock);
    BSTArray_ForEach_lambda_9a100de1(part, arFunctor);
}
}   // namespace ns_ExtraInteraction_ForEach_lambda_9a100de1

// @f4 0x140dd3730  bscore/BSTArray.h:712
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_a1711b5a {
struct Target
{
    char pad00[0x1a];
    uint8_t type;               // 0x1a
};

struct Entry
{
    Target* target;   // 0x00
    char pad08[0x18];
    void* handler;              // 0x20
};

struct Functor
{
    const uint8_t* type;        // 0x00
    uint8_t*** value;           // 0x08
};

struct Array
{
    Entry* data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    Entry* begin() { return size == 0 ? 0 : data; }
    Entry* end() { return size == 0 ? 0 : data + size; }
};

void EquippedWeaponData_ReleaseSounds(void* handler, uint8_t value) throw();

int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_a1711b5a(Array* array, Functor* functor)
{
    Entry* it = array->begin();
    Entry* last = array->end();
    for (; it != last; ++it)
    {
        if (it->target->type == *functor->type)
            EquippedWeaponData_ReleaseSounds(it->handler, ***functor->value);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_a1711b5a

// @f4 0x140dd37c0  bscore/BSTArray.h:712
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_a8ca9de1 {
// Calls EquippedWeaponData_StopLoopingFireSounds on the object (+0x20) of every 0x28-byte entry whose form has the wanted form type; always
// continues. Reached only through a pointer table, so its real name is unknown.

struct TESForm
{
    char unk00[0x1a];
    uint8_t formType;   // 1a
};

struct Target;
void EquippedWeaponData_StopLoopingFireSounds(Target* target);

struct FormEntry
{
    TESForm* form;          // 00
    char unk08[0x20 - 0x08];
    Target* target;         // 20
};

struct FormEntryArray
{
    FormEntry* data;        // 00
    uint64_t capacity;      // 08
    uint32_t size;          // 10

    FormEntry* begin() { FormEntry* p = 0; if (size) p = data; return p; }
    FormEntry* end() { FormEntry* p = 0; if (size) p = data + size; return p; }
};

struct FormTypeFilter
{
    const uint8_t* formType;
};

int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_a8ca9de1(FormEntryArray& entries, const FormTypeFilter& functor)
{
    for (FormEntry* it = entries.begin(), *last = entries.end(); it != last; ++it) {
        if (it->form->formType == *functor.formType)
            EquippedWeaponData_StopLoopingFireSounds(it->target);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_a8ca9de1

// @f4 0x140dd3840  bscore/BSTArray.h:700
namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_aaae007d {
// A 40-byte array entry; its fields are not known yet.
struct Entry {
    uint64_t data[5];
};

// The owner: an array of entries after an 8-byte header.
struct Owner {
    void* header;
    BSTArrayHeapAllocator entries;
    BSTArrayBase entryCount;
};

int Actor_lambda_aaae007d_operator_call(void* context, Entry* entry);

int BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_aaae007d(Owner* owner, void* functor) {
    Entry* last = 0;
    Entry* it = 0;
    if (owner->entryCount.size) {
        it = static_cast<Entry*>(owner->entries.data);
    }
    if (owner->entryCount.size) {
        last = static_cast<Entry*>(owner->entries.data) + owner->entryCount.size;
    }
    int result = 1;
    for (; it != last; ++it) {
        result = Actor_lambda_aaae007d_operator_call(functor, it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_aaae007d

// @f4 0x140dd38c0  bscore/BSTArray.h:712
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_ac3b6c98 {
struct Form
{
    const void* dispatch;
    void* sourceFiles;
    uint32_t flags;
    uint32_t id;
    uint16_t revision;
    uint8_t type;
};

struct FormEntry
{
    Form* form;
    unsigned char entryState[0x20];
};

struct FormArray
{
    FormEntry* entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;

    FormEntry* Begin() const
    {
        FormEntry* first = 0;
        if (count)
            first = entries;
        return first;
    }

    FormEntry* End() const
    {
        FormEntry* end = 0;
        if (count)
            end = entries + count;
        return end;
    }
};

enum VisitResult
{
    Continue = 1
};

VisitResult Actor_lambda_8f1e6343_operator_call(Visitor* visitor, FormEntry* entry);

struct VisitContext
{
    const uint8_t* formType;
    Visitor* const* visitor;


};

VisitResult BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_ac3b6c98(const FormArray* forms, const VisitContext& functor)
{
    FormEntry* entry = forms->Begin();
    FormEntry* end = forms->End();
    if (entry != end)
    {
        VisitResult result;
        do
        {
            if (entry->form->type == *functor.formType)
            {
                const VisitResult callbackResult = Actor_lambda_8f1e6343_operator_call(*functor.visitor, entry);
                result = callbackResult;
                if (callbackResult != Continue)
                    return callbackResult;
            }
            else
            {
                result = Continue;
            }
            ++entry;
        } while (entry != end);
        return result;
    }
    return Continue;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_ac3b6c98

// @f4 0x140dd3960  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_b23d0e6b {
// BSTArray_ForEach_lambda_b23d0e6b: visits every ref-counted entry of an array with a visitor,
// stopping at the first result other than 1 (continue).


template <class T>
class NiPointer
{
public:
	NiPointer(T* a_object) : object(a_object)
	{
		if (object)
			_InterlockedIncrement((long*)&object->refCount);
	}

	NiPointer(const NiPointer& a_rhs) : object(a_rhs.object)
	{
		if (object)
			_InterlockedIncrement((long*)&object->refCount);
	}

	~NiPointer()
	{
		if (object && _InterlockedDecrement((long*)&object->refCount) == 0)
			object = 0;
	}

	T* object;
};

struct EntryArray
{
	struct iterator
	{
		iterator(RefCounted** a_ptr) : ptr(a_ptr) {}
		bool operator!=(const iterator& a_rhs) const { return ptr != a_rhs.ptr; }
		iterator& operator++() { ++ptr; return *this; }
		RefCounted* operator*() const { return *ptr; }

		RefCounted** ptr;
	};

	iterator begin() { return iterator(size == 0 ? 0 : (RefCounted**)allocator.data); }
	iterator end() { return iterator(size == 0 ? 0 : (RefCounted**)allocator.data + size); }

	BSTArrayHeapAllocator allocator;
	uint32_t size;
};

uint32_t Actor_lambda_b23d0e6b_operator_call(void* visitor, NiPointer<RefCounted> entry);

uint32_t BSTArray_ForEach_lambda_b23d0e6b(EntryArray* entries, void* functor)
{
	uint32_t result = 1;
	for (EntryArray::iterator it = entries->begin(), last = entries->end(); it != last; ++it) {
		result = [&it, functor]() { return Actor_lambda_b23d0e6b_operator_call(functor, NiPointer<RefCounted>(*it)); }();
		if (result != 1)
			break;
	}
	return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_b23d0e6b

// @f4 0x140dd3a00  shared/extradata/ExtraDataObjects.h:3379
namespace ns_ExtraInteraction_ForEach_lambda_b23d0e6b {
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


struct ExtraInteraction
{
    char pad000[0x18];
    Part part;        // 0x18
    void ForEach(void* argument);
};

extern BSSpinLock ExtraInteraction_Lock;

void BSTArray_ForEach_lambda_b23d0e6b(Part* part, void* argument) throw();

void ExtraInteraction::ForEach(void* arFunctor)
{
    BSAutoLock guard(&ExtraInteraction_Lock);
    BSTArray_ForEach_lambda_b23d0e6b(&part, arFunctor);
}
}   // namespace ns_ExtraInteraction_ForEach_lambda_b23d0e6b

// @f4 0x140dd3a70  bscore/BSTArray.h:712
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_ba68b3c5 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}


// A form.  src: RTTI; layout src: modding community (TESForm, form type at +0x1a)
class TESForm {
public:
    uint8_t pad00[0x1a];
    uint8_t formType;
};

// The instance data of a base object (its mods).  src: RTTI

// An equip slot form.  src: RTTI

// An object with its instance data.  src: modding community (CommonLibF4, name); layout src: reasoned
struct BGSObjectInstance {
    TESForm* object;
    TBO_InstanceData* instanceData;
};


// The reference count policy of a smart pointer.  src: modding community (Buffout 4 PDB, name)
struct BSTSmartPointerIntrusiveRefCount;

// A pointer that holds a reference on its object.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* get() const { return ptr; }
    T* operator->() const { return ptr; }

    T* ptr;
};

// An item an actor has equipped.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (0x28 bytes)
struct EquippedItem {
    BGSObjectInstance item;
    BGSEquipSlot* equipSlot;                  // src: reasoned (+0x10)
    uint32_t equipIndex;                      // src: reasoned (+0x18)
    BSTSmartPointer<EquippedItemData> data;   // src: reasoned (+0x20)
};

// The data of an equipped weapon.  src: RTTI
class EquippedWeaponData : public EquippedItemData {
public:
    // EquippedWeaponData::ReleaseSounds  // src: modding community (Buffout 4 PDB)
    void EquippedWeaponData_ReleaseSounds(bool immediately);
};

// The array of an actor's equipped items.  src: modding community (Buffout 4 PDB, name)
class EquippedItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    EquippedItem* begin() { return empty() ? 0 : static_cast<EquippedItem*>(data); }
    EquippedItem* end() { return empty() ? 0 : static_cast<EquippedItem*>(data) + size; }

    // BSTArray<EquippedItem,BSTArrayHeapAllocator>::ForEach<_lambda_ba68b3c5b2f4f46fec81c7cc02385626_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_ba68b3c5(F& functor);
};

// _lambda_ba68b3c5b2f4f46fec81c7cc02385626_: releases the sounds of the equipped items of one form type (its type has
// no name in C++).
struct ReleaseSoundsBa68b3c5 {
    BSContainer::ForEachResult operator()(EquippedItem& item)
    {
        if (item.item.object->formType == formType) {
            static_cast<EquippedWeaponData*>(item.data.get())->EquippedWeaponData_ReleaseSounds(false);
        }
        return BSContainer::kContinue;
    }

    const uint8_t& formType;
};

// Calls the lambda on each equipped item until it says to stop.
template <>
BSContainer::ForEachResult EquippedItemArray::BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_ba68b3c5<ReleaseSoundsBa68b3c5>(ReleaseSoundsBa68b3c5& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (EquippedItem& item : *this) {
        result = functor(item);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_ba68b3c5

// @f4 0x140dd3af0  bscore/BSTArray.h:700
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_c535e4f1 {
struct Element
{
    unsigned char unknown000[0x10];
};

struct ElementArray
{
    Element* begin;
    uint8_t unknown008[0x8];
    uint32_t count;
};

void BGSInventoryItem_Unequip_UnequipObjectFunctor(Element* element, const void* source);

uint32_t BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_c535e4f1(const ElementArray* array, const void* const& functor)
{
    uint32_t count = array->count;
    Element* last = 0;
    Element* first = 0;
    if (count != 0)
    {
        first = array->begin;
        last = first + count;
    }
    for (Element* element = first; element != last; ++element)
        BGSInventoryItem_Unequip_UnequipObjectFunctor(element, functor);
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_c535e4f1

// @f4 0x140dd3be0  bscore/BSTArray.h:712
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_db719a40 {

class TESForm {
public:
    uint64_t unk00;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint16_t sInGameFormFlags;
    uint8_t formType;
};

class TESObjectWEAP : public TESForm {};


class TaskQueueInterface {
public:
    void QueueReparentWeapon(Actor* apActor, const TESObjectWEAP* apWeapon, BGSEquipIndex aEquipIndex, bool abForce);
};

extern TaskQueueInterface* TaskQueueInterface_pInstance;

struct EquippedItem {
    TESForm* object;
    uint64_t instanceData;
    uint64_t equipSlot;
    BGSEquipIndex equipIndex;
    uint32_t pad1C;
    uint64_t data;
};

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct ActorOwner {
    Actor* actor;
};

struct ReparentWeaponsFunctor {
    const uint8_t& formType;
    ActorOwner* const& owner;

    BSContainer::ForEachResult operator()(const EquippedItem& item) const {
        TESObjectWEAP* weapon = item.object->formType == formType ? static_cast<TESObjectWEAP*>(item.object) : 0;
        if (weapon) {
            TaskQueueInterface_pInstance->QueueReparentWeapon(owner->actor, weapon, item.equipIndex, false);
        }
        return BSContainer::kContinue;
    }
};

class EquippedItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    struct const_iterator {
        const EquippedItem* ptr;
        const_iterator() : ptr(0) {}
        explicit const_iterator(const EquippedItem* p) : ptr(p) {}
        const EquippedItem& operator*() const { return *ptr; }
        const_iterator& operator++() { ++ptr; return *this; }
        bool operator!=(const const_iterator& other) const { return ptr != other.ptr; }
    };

    const EquippedItem* GetData() const { return static_cast<const EquippedItem*>(data); }

    BSContainer::ForEachResult BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_db719a40(const ReparentWeaponsFunctor& functor) const;
};

// src: PC_PDB_2019 0x140dd3be0
BSContainer::ForEachResult EquippedItemArray::BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_db719a40(const ReparentWeaponsFunctor& functor) const {
    const EquippedItem* endIt = 0;
    const EquippedItem* it = 0;
    if (size) {
        it = GetData();
    }
    if (size) {
        endIt = GetData() + size;
    }
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (; it != endIt && result == BSContainer::kContinue; ++it) {
        result = functor(*it);
    }
    return result;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_db719a40

// @f4 0x140dd3c80  bscore/BSTArray.h:712
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_dee7d91d {
namespace BSContainer{enum ForEachResult{Stop,Continue};}
class ActorValueInfo;class TESBoundObject:public TESForm{};
template<class T>class NiPointer{public:T* pObject;};
template<class T>class BSTArrayConstIterator{const T* item;public:BSTArrayConstIterator():item(0){}explicit BSTArrayConstIterator(const T* p):item(p){}const T& operator*()const{return *item;}bool operator!=(const T* end)const{return item!=end;}BSTArrayConstIterator& operator++(){++item;return *this;}};
template<class T,class A>class BSTArray:public A,public BSTArrayBase{public:BSTArrayConstIterator<T> begin()const{if(size==0)return BSTArrayConstIterator<T>();return BSTArrayConstIterator<T>(static_cast<const T*>(this->data));}const T* end()const{if(size==0)return 0;return static_cast<const T*>(this->data)+size;}template<class F>BSContainer::ForEachResult ForEach(const F& functor)const{BSTArrayConstIterator<T> current=begin();const T* finish=end();BSContainer::ForEachResult result=BSContainer::Continue;for(;current!=finish;++current){result=functor(*current);if(result!=BSContainer::Continue)break;}return result;}};
class BGSObjectInstance{public:TESBoundObject* object;TBO_InstanceData* data;};class EquippedItem{public:BGSObjectInstance Item;const BGSEquipSlot* pEquipSlot;BGSEquipIndex EquipIndex;NiPointer<EquippedItemData> spData;};
class TESObjectWEAP:public TESBoundObject{public:class InstanceData{public:unsigned char precedingInstanceData[48];BGSSoundDescriptorForm* pIdleSound;};BGSSoundDescriptorForm* GetIdleSound()const{return *reinterpret_cast<BGSSoundDescriptorForm*const*>(reinterpret_cast<const char*>(this)+456);}};
template<class T>class BGSObjectInstanceT:public BGSObjectInstance{};
class EquippedWeaponData:public EquippedItemData{public:void PreloadWeapon(Actor*,const BGSObjectInstanceT<TESObjectWEAP>&);void SetupFireSounds(const Actor&,const BGSObjectInstanceT<TESObjectWEAP>&);};
namespace ActorSounds{void PlayWeaponIdleSound(const Actor&,BGSEquipIndex,const BGSSoundDescriptorForm&);}
struct WeaponSetupAction{Actor* actor;const bool& playIdle;
 void operator()(const EquippedItem& entry,BGSEquipIndex index)const{
 const BGSObjectInstance& item=entry.Item;
 const BGSObjectInstanceT<TESObjectWEAP>& instance=static_cast<const BGSObjectInstanceT<TESObjectWEAP>&>(item);
 static_cast<EquippedWeaponData*>(entry.spData.pObject)->PreloadWeapon(actor,instance);static_cast<EquippedWeaponData*>(entry.spData.pObject)->SetupFireSounds(*actor,instance);
 if(playIdle){const TESObjectWEAP::InstanceData* data=static_cast<const TESObjectWEAP::InstanceData*>(static_cast<const void*>(item.data));BGSSoundDescriptorForm* sound=data?data->pIdleSound:static_cast<const TESObjectWEAP*>(item.object)->GetIdleSound();if(sound)ActorSounds::PlayWeaponIdleSound(*actor,index,*sound);}
 }
};
struct WeaponSetupVisitor{const unsigned char& formType;WeaponSetupAction*const& setup;
 BSContainer::ForEachResult operator()(const EquippedItem& item)const{if(item.Item.object->cFormType==formType)(*setup)(item,item.EquipIndex);return BSContainer::Continue;}
};
// src: PC_PDB_2019 0x140dd3c80
// src: reasoned names for weapon preload and idle-sound captures
template<>template<>BSContainer::ForEachResult BSTArray<EquippedItem,BSTArrayHeapAllocator>::ForEach<WeaponSetupVisitor>(const WeaponSetupVisitor& functor)const{
 BSTArrayConstIterator<EquippedItem> current=begin();const EquippedItem* finish=end();BSContainer::ForEachResult result=BSContainer::Continue;for(;current!=finish;++current){result=functor(*current);if(result!=BSContainer::Continue)break;}return result;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_dee7d91d

// @f4 0x140dd3d60  bscore/BSTArray.h:712
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_f00d9f8d {
// BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_f00d9f8d: hands each item of an array whose object has the filter's type to Actor_lambda_05b5fd17_operator_call with the filter's
// target, stopping with that result when it is anything but 1 (continue); 1 otherwise. The array, its items and the
// filter are private stand-ins; BSTArray's begin/end are written as the shared header's fields allow.

struct TypedObject
{
    uint8_t unknown000[0x1a];
    uint8_t type;
};

struct Item
{
    TypedObject* object;
    uint8_t unknown008[0x20];
};

class Target;

uint32_t Actor_lambda_05b5fd17_operator_call(Target* target, Item* item);

struct TypeFilter
{
    uint32_t operator()(Item& item) const
    {
        return item.object->type == *type ? Actor_lambda_05b5fd17_operator_call(*target, &item) : 1;
    }

    const uint8_t* type;
    Target** target;
};

struct ItemArray
{
    bool empty() const { return base.size == 0; }
    Item* begin() { return empty() ? 0 : static_cast<Item*>(allocator.data); }
    Item* end() { return empty() ? 0 : static_cast<Item*>(allocator.data) + base.size; }

    uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_f00d9f8d(TypeFilter& filter);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t ItemArray::BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_f00d9f8d(TypeFilter& functor)
{
    uint32_t result = 1;
    for (Item& item : *this)
    {
        result = functor(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_f00d9f8d

// @f4 0x140dd3e00  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_lambda_f0df1c2c {
class FilteredElement;
class FilterVisitor;

bool Projectile_Manager_IsProjectileCellAttached(FilteredElement** element);                         // whether the element takes part
uint32_t Actor_lambda_efdc1428_operator_call(FilterVisitor* visitor, FilteredElement** element);  // visits it; returns 1 to go on

// A BSTArray of element pointers.
struct FilteredElementArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

inline FilteredElement** BeginOf(FilteredElementArray* array)
{
    return array->size == 0 ? 0 : static_cast<FilteredElement**>(array->data);
}

inline FilteredElement** EndOf(FilteredElementArray* array)
{
    return array->size == 0 ? 0 : static_cast<FilteredElement**>(array->data) + array->size;
}

// Visits the element when it passes the filter; returns 1 (go on) for one that does not.
inline uint32_t VisitIfKept(FilterVisitor** visitor, FilteredElement** element)
{
    uint32_t result = 1;
    if (Projectile_Manager_IsProjectileCellAttached(element)) {
        result = Actor_lambda_efdc1428_operator_call(*visitor, element);
    }
    return result;
}

// src: reasoned name (one instance of a filtered walk template). Hands each element that passes the filter to the
// visitor until it asks to stop, and returns its last answer (1 when the walk reached the end).
uint32_t BSTArray_ForEach_lambda_f0df1c2c(FilteredElementArray* array, FilterVisitor** functor)
{
    FilteredElement** it = BeginOf(array);
    FilteredElement** end = EndOf(array);
    uint32_t result = 1;
    for (; it != end; ++it) {
        result = VisitIfKept(functor, it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_f0df1c2c

// @f4 0x140dd3ea0  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_f2f103e8 {
// An interaction the reference can be made to perform.  // src: PDB 1.10.155
class RefrInteraction
{
public:
    void* pVtbl;            // 0x00
    volatile long refCount; // 0x08
};

// BSTArrayIterator<BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount> >  // src: PDB 1.10.155
struct InteractionIterator
{
    RefrInteraction* const* pCurrent;
};

// BSTArray<BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct InteractionArray : BSTArrayHeapAllocator, BSTArrayBase
{
    InteractionIterator begin() const
    {
        InteractionIterator it;
        it.pCurrent = nullptr;
        if (size != 0)
            it.pCurrent = reinterpret_cast<RefrInteraction* const*>(data);
        return it;
    }

    RefrInteraction* const* end() const
    {
        RefrInteraction* const* p = nullptr;
        if (size != 0)
            p = reinterpret_cast<RefrInteraction* const*>(data) + size;
        return p;
    }
};

// Actor::SetFlyState lambda.  // src: PDB 1.10.155
int Actor_lambda_f2f103e8_operator_call(void* functor, RefrInteraction** ppInteraction);

// BSTArray<...>::ForEach<Actor::SetFlyState lambda>  // src: PDB 1.10.155
int BSTArray_ForEach_lambda_f2f103e8(InteractionArray* array, void* functor)
{
    InteractionIterator it[1];
    it[0] = array->begin();
    RefrInteraction* const* pEnd = array->end();

    int result = 1;
    while (it[0].pCurrent != pEnd)
    {
        RefrInteraction* pInteraction = *it[0].pCurrent;
        if (pInteraction != nullptr)
            _InterlockedIncrement(&pInteraction->refCount);
        result = Actor_lambda_f2f103e8_operator_call(functor, &pInteraction);
        if (result != 1)
            break;
        ++it[0].pCurrent;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_f2f103e8

// @f4 0x140dd3f40  shared/extradata/ExtraDataObjects.h:3379
namespace ns_ExtraInteraction_ForEach_lambda_f2f103e8 {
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

void BSTArray_ForEach_lambda_f2f103e8(void* part, void* argument) throw();  // the work done under the lock

// src: reasoned name (one instance of a template). Runs 0x1409c7060 on the part at +0x18 with the argument while
// holding the shared lock.
void ExtraInteraction::ForEach(void* arFunctor)
{
    BSAutoSpinLock locker(&ExtraInteraction_Lock);
    BSTArray_ForEach_lambda_f2f103e8(part, arFunctor);
}
}   // namespace ns_ExtraInteraction_ForEach_lambda_f2f103e8

// @f4 0x140dd3fc0  shared/tesforms/world/BGSLoadedReferenceCollection.h:58
namespace ns_LoadedReferenceMap_ForEach_lambda_f5c7c855 {
void BSReadWriteLock_LockForRead(void*);
void BSTScatterTableBase_ForEachImpl_lambda_f5c7c855(void*, void*);
void BSReadWriteLock_UnlockRead(void*);

void LoadedReferenceMap_ForEach_lambda_f5c7c855(void* apArg1, void* arFunctor)
{
    BSReadWriteLock_LockForRead(apArg1);
    BSTScatterTableBase_ForEachImpl_lambda_f5c7c855((uint8_t*)apArg1 + 0x10, arFunctor);
    if (apArg1 != 0)
    {
        BSReadWriteLock_UnlockRead(apArg1);
    }
}
}   // namespace ns_LoadedReferenceMap_ForEach_lambda_f5c7c855

// @f4 0x140dd40f0  bscore/BSTArray.h:712
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_ff10f3e6 {
// The object a stored entry points at.  src: reasoned name
struct EntryType
{
    char pad0[0x1A];
    unsigned char m_ucKind;  // +0x1A
};

// One stored entry.  src: reasoned name
struct Entry
{
    EntryType* m_pType;      // +0x00
    char pad08[0x10];
    unsigned int m_uiValue;  // +0x18
    char pad1C[0x0C];
};

// The array of stored entries.  src: reasoned name
struct EntryArray
{
    Entry* m_pData;          // +0x00
    char pad08[8];
    unsigned int m_uiCount;  // +0x10
};

// The lookup context.  src: reasoned name
struct LookupContext
{
    void* m_pKey;       // +0x00
    void* m_pFlagsRef;  // +0x08
};

// The engine object the lookup reads from.  src: reasoned name
extern "C" void* TaskQueueInterface_pInstance;

void TaskQueueInterface_QueueAttachTorch(void* aOwner, void* aFlags, EntryType* aType, unsigned int aValue);

// The first entry, or NULL when the array is empty.  src: reasoned name
static Entry* Begin(EntryArray* self)
{
    if (self->m_uiCount == 0)
        return NULL;
    return self->m_pData;
}

// One past the last entry, or NULL when the array is empty.  src: reasoned name
static Entry* End(EntryArray* self)
{
    if (self->m_uiCount == 0)
        return NULL;
    return self->m_pData + self->m_uiCount;
}

// Applies the context to every stored entry whose kind matches the context key.
// src: reasoned name
int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_ff10f3e6(EntryArray* self, LookupContext* functor)
{
    Entry* begin = Begin(self);
    Entry* end = End(self);

    for (Entry* entry = begin; entry != end; entry = (Entry*)((char*)entry + 0x28))
    {
        unsigned char key = *(unsigned char*)functor->m_pKey;
        if (entry->m_pType->m_ucKind == key)
            TaskQueueInterface_QueueAttachTorch(TaskQueueInterface_pInstance, *(void**)functor->m_pFlagsRef, entry->m_pType, entry->m_uiValue);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_ff10f3e6

// @f4 0x140dd41d0  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_EquipActorOutfitItemsFunctor {
struct Element
{
    uint8_t unknown000[0x10];
};

class EquipActorOutfitItemsFunctor
{
public:
    virtual void unknown000();
    virtual uint32_t unknown008(Element* element);
};

class ElementArray
{
public:
    uint32_t BSTArray_ForEach_EquipActorOutfitItemsFunctor(EquipActorOutfitItemsFunctor* visitor);

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::BSTArray_ForEach_EquipActorOutfitItemsFunctor(EquipActorOutfitItemsFunctor* functor)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        result = functor->unknown008(element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_EquipActorOutfitItemsFunctor

// @f4 0x140dd4240  shared/misc/BGSInventoryList.h:147
namespace ns_BGSInventoryList_ForEach_EquipActorOutfitItemsFunctor {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_EquipActorOutfitItemsFunctor(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_EquipActorOutfitItemsFunctor(void* items, void* argument) throw();

// Run BSTArray_ForEach_EquipActorOutfitItemsFunctor on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_EquipActorOutfitItemsFunctor(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_ForEach_EquipActorOutfitItemsFunctor(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_EquipActorOutfitItemsFunctor

// @f4 0x140dd4290  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_FindObjRefIDFunctor {
// The search arguments: the key to look for, an optional comparison function
// and the flag it or the caller sets on a match.  src: reasoned name
struct FindObjRefIDFunctor {
    uint64_t key;     // 0x00
    int32_t iID;  // 0x08
    bool bFound;       // 0x0c
};

// One element of the searched array.  src: reasoned name
struct FindItem {
    uint64_t key;     // 0x00
    uint64_t value;   // 0x08
};

// The searched array: the block and the element count.  src: reasoned name
struct FindArray {
    FindItem* data;       // 0x00
    unsigned char pad08[8];
    uint32_t count;       // 0x10

    // First element of the block, or null when the array is empty.
    // src: reasoned name
    FindItem* begin() const { return count == 0 ? 0 : data; }
    // One past the last element, or null when the array is empty.
    // src: reasoned name
    FindItem* end() const { return count == 0 ? 0 : data + count; }
};

// Compares one element in detail with the search arguments.  src: traced callee
extern "C" void BGSInventoryItem_ForEachExtraList_FindObjRefIDFunctor(FindItem* item, FindObjRefIDFunctor* args);

// Searches the array for the key; returns 0 when the arguments report a match
// and 1 when the key is not found.  src: reasoned name
int32_t BSTArray_ForEach_FindObjRefIDFunctor(FindArray* self, FindObjRefIDFunctor* functor)
{
    int32_t keep = 1;
    uint32_t count = self->count;
    FindItem* first = self->begin();
    FindItem* last = self->end();
    if (first != last) {
        for (FindItem* it = first; it != last; ++it) {
            if (it->key == functor->key) {
                if (functor->iID != 0)
                    BGSInventoryItem_ForEachExtraList_FindObjRefIDFunctor(it, functor);
                else
                    functor->bFound = true;
            }
            keep = functor->bFound == false;
            if (keep != 1)
                break;
        }
    }
    return keep;
}
}   // namespace ns_BSTArray_ForEach_FindObjRefIDFunctor

// @f4 0x140dd4330  shared/misc/BGSInventoryList.h:147
namespace ns_BGSInventoryList_ForEach_FindObjRefIDFunctor {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_FindObjRefIDFunctor(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_FindObjRefIDFunctor(void* items, void* argument) throw();

// Run BSTArray_ForEach_FindObjRefIDFunctor on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_FindObjRefIDFunctor(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_ForEach_FindObjRefIDFunctor(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_FindObjRefIDFunctor

// @f4 0x140dd4380  bscore/BSTArray.h:688
#pragma push_macro("LocalReferenceEffect")
namespace ns_BSTArray_ForEach_FlagRestartMagicShaderForActorFunctor {
// addr: 0x140dd4380
// src: public symbol name, PC_PDB_2019 0x140dd4380
// BSTArray<NiPointer<BSTempEffect>,BSTArrayHeapAllocator>::ForEach<FlagRestartMagicShaderForActorFunctor>:
// walks the temp effects and flags every reference effect of type 10 that targets the functor's actor
// for a magic shader restart.

#define LocalReferenceEffect ReferenceEffect

class Actor;

namespace BSContainer {
enum ForEachResult {
    Stop = 0,
    Continue = 1,
};
}

class LocalBSTempEffect
{
public:
    virtual void vfn00();
    virtual void vfn01();
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void vfn05();
    virtual void vfn06();
    virtual void vfn07();
    virtual void vfn08();
    virtual void vfn09();
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual void vfn13();
    virtual void vfn14();
    virtual void vfn15();
    virtual void vfn16();
    virtual void vfn17();
    virtual void vfn18();
    virtual void vfn19();
    virtual void vfn20();
    virtual void vfn21();
    virtual void vfn22();
    virtual void vfn23();
    virtual void vfn24();
    virtual void vfn25();
    virtual void vfn26();
    virtual void vfn27();
    virtual void vfn28();
    virtual void vfn29();
    virtual void vfn30();
    virtual void vfn31();
    virtual void vfn32();
    virtual void vfn33();
    virtual void vfn34();
    virtual void vfn35();
    virtual void vfn36();
    virtual void vfn37();
    virtual void vfn38();
    virtual void vfn39();
    virtual void vfn40();
    virtual void vfn41();
    virtual void vfn42();
    virtual void vfn43();
    virtual void vfn44();
    virtual void vfn45();
    virtual void vfn46();
    virtual int GetEffectType();

    unsigned char pad08[0x118 - 8];
    unsigned int uiFlags;
};

class LocalReferenceEffect : public LocalBSTempEffect
{
public:
    Actor* GetTargetActor();
};

struct EffectPointer
{
    LocalBSTempEffect* pObject;
};

struct FlagRestartMagicShaderForActorFunctor
{
    Actor* pEffectTarget;

    BSContainer::ForEachResult operator()(LocalBSTempEffect* apEffect) const
    {
        if (!apEffect)
            return BSContainer::Continue;

        if (apEffect->GetEffectType() != 10)
            return BSContainer::Continue;

        if (static_cast<LocalReferenceEffect*>(apEffect)->GetTargetActor() != pEffectTarget)
            return BSContainer::Continue;

        apEffect->uiFlags |= 4;
        return BSContainer::Continue;
    }
};

struct EffectArray
{
    EffectPointer* pData;
    unsigned int uiCapacity;
    unsigned int pad0c;
    unsigned int uiSize;

    class iterator
    {
    public:
        explicit iterator(const EffectPointer* apCurrent = 0) : pCurrent(apCurrent) {}
        const EffectPointer& operator*() const { return *pCurrent; }
        iterator& operator++() { ++pCurrent; return *this; }
        bool operator!=(const iterator& arOther) const { return pCurrent != arOther.pCurrent; }

    private:
        const EffectPointer* pCurrent;
    };

    iterator begin() const
    {
        if (!uiSize)
            return iterator();
        return iterator(pData);
    }

    iterator end() const
    {
        return iterator(uiSize ? pData + uiSize : 0);
    }

    BSContainer::ForEachResult BSTArray_ForEach_FlagRestartMagicShaderForActorFunctor(FlagRestartMagicShaderForActorFunctor& arFunctor) const;
};

BSContainer::ForEachResult EffectArray::BSTArray_ForEach_FlagRestartMagicShaderForActorFunctor(
    FlagRestartMagicShaderForActorFunctor& functor) const
{
    for (iterator iter = begin(), iterEnd = end(); iter != iterEnd; ++iter)
    {
        if (functor((*iter).pObject) == BSContainer::Stop)
            return BSContainer::Stop;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_FlagRestartMagicShaderForActorFunctor
#pragma pop_macro("LocalReferenceEffect")

// @f4 0x140dd4410  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_GetBestFoodItemFunctor {
struct Actor {
    virtual void V0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void V5();
    virtual void V6();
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
    virtual bool CanUse();
    virtual void IsWater();
    virtual void V50();
    virtual void V51();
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
    virtual void IsAutoCalc();
    virtual void SetAutoCalc();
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
    virtual void IgnoreLOS();
    virtual bool IsFree();
};

struct Pair {
    Actor* object;
    void* unk08;
};

struct PairArray {
    Pair* data;         // 00
    uint32_t capacity;  // 08
    uint32_t unk0c;
    uint32_t size;      // 10
    Pair* begin() { return size == 0 ? 0 : data; }
    Pair* end() { return size == 0 ? 0 : data + size; }
};

static inline int Check(Pair* p, Actor** out)
{
    int r = 1;
    if (p->object && p->object->CanUse() && p->object->IsFree()) {
        *out = p->object;
        r = 0;
    }
    return r;
}

int BSTArray_ForEach_GetBestFoodItemFunctor(PairArray* self, Actor** functor)
{
    int result = 1;
    Pair* it = self->begin();
    Pair* last = self->end();
    while (it != last) {
        result = Check(it, functor);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_GetBestFoodItemFunctor

// @f4 0x140dd44c0  shared/misc/BGSInventoryList.h:147
namespace ns_BGSInventoryList_ForEach_GetBestFoodItemFunctor {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_GetBestFoodItemFunctor(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_GetBestFoodItemFunctor(void* items, void* argument) throw();

// Run BSTArray_ForEach_GetBestFoodItemFunctor on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_GetBestFoodItemFunctor(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_ForEach_GetBestFoodItemFunctor(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_GetBestFoodItemFunctor

// @f4 0x140dd4510  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_HasObjectsFunctor {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};


// A base object that can be placed in the world.  src: RTTI
class TESBoundObject : public TESForm {
};

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {
    // BGSInventoryItem::SumStackCounts  // src: modding community (Buffout 4 PDB)
    int32_t SumStackCounts();

    TESBoundObject* object;
    void* stacks;
};

// The kind of object a package uses.  src: modding community (Buffout 4 PDB, name)
enum PACKAGE_OBJECT_TYPE {
    kNone = 0
};

// src: RTTI
class TESPackage {
public:
    // TESPackage::FormMatchesPackageObjectType  // src: modding community (Buffout 4 PDB)
    static bool FormMatchesPackageObjectType(TESForm* form, PACKAGE_OBJECT_TYPE type);
    // TESPackage::GetObjectTypeFromForm  // src: modding community (Buffout 4 PDB)
    static PACKAGE_OBJECT_TYPE GetObjectTypeFromForm(TESForm* form);
};

// src: RTTI
class AIProcess {
public:
    // AIProcess::SetItemBeingUsed  // src: modding community (Buffout 4 PDB)
    void SetItemBeingUsed(TESBoundObject* object);
};

// Counts the items that are one object or one package object type, up to a number.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned
struct HasObjectsFunctor {
    BSContainer::ForEachResult operator()(BGSInventoryItem& item)
    {
        if ((object && object == item.object) || (!object && type && TESPackage::FormMatchesPackageObjectType(item.object, type))) {
            count += item.SumStackCounts();
            if (process) {
                process->SetItemBeingUsed(item.object);
            }
            foundType = TESPackage::GetObjectTypeFromForm(item.object);
        }
        return count < wanted ? BSContainer::kContinue : BSContainer::kStop;
    }

    TESBoundObject* object;
    PACKAGE_OBJECT_TYPE type;       // src: reasoned (+0x8)
    int32_t wanted;                 // src: reasoned (+0xc)
    AIProcess* process;             // src: reasoned (+0x10)
    PACKAGE_OBJECT_TYPE foundType;  // src: reasoned (+0x18)
    int32_t count;                  // src: reasoned (+0x1c)
};

// Calls the functor on each item until it says to stop.
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<HasObjectsFunctor>(HasObjectsFunctor& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (BGSInventoryItem& item : *this) {
        result = functor(item);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_HasObjectsFunctor

// @f4 0x140dd45d0  shared/misc/BGSInventoryList.h:147
namespace ns_BGSInventoryList_ForEach_HasObjectsFunctor {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_HasObjectsFunctor(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_HasObjectsFunctor(void* items, void* argument) throw();

// Run BSTArray_ForEach_HasObjectsFunctor on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_HasObjectsFunctor(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_ForEach_HasObjectsFunctor(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_HasObjectsFunctor

// @f4 0x140dd4620  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_IsQuestObjectFunctor {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t BGSInventoryList_IsQuestObjectFunctor_operator_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_ForEach_IsQuestObjectFunctor(EntryArray* entries, void* functor)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = BGSInventoryList_IsQuestObjectFunctor_operator_call(functor, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_IsQuestObjectFunctor

// @f4 0x140dd4690  shared/misc/BGSInventoryList.h:147
namespace ns_BGSInventoryList_ForEach_BGSInventoryList_IsQuestObjectFunctor {
struct Entry;
struct EntryArray
{
    Entry* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;
    void* allocator;
};


void BSReadWriteLock_LockForRead(ReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);
uint32_t BSTArray_ForEach_IsQuestObjectFunctor(EntryArray* entries, Visitor* visitor);

struct ReadScope
{
    ReadWriteLock* lock;

    void Enter(ReadWriteLock* target)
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

struct BGSInventoryList
{
    uint8_t ownerState[0x58];
    EntryArray DataA;
    ReadWriteLock lock;

    void BGSInventoryList_ForEach_BGSInventoryList_IsQuestObjectFunctor(Visitor* visitor);
};

void BGSInventoryList::BGSInventoryList_ForEach_BGSInventoryList_IsQuestObjectFunctor(Visitor* arFunctor)
{
    ReadScope scope;
    scope.Enter(&lock);
    BSTArray_ForEach_IsQuestObjectFunctor(&DataA, arFunctor);
    scope.Leave();
}
}   // namespace ns_BGSInventoryList_ForEach_BGSInventoryList_IsQuestObjectFunctor

// @f4 0x140dd46f0  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_PutItemInReferenceFunctor {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t PutItemInReferenceFunctor_operator_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_ForEach_PutItemInReferenceFunctor(EntryArray* entries, void* functor)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = PutItemInReferenceFunctor_operator_call(functor, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_PutItemInReferenceFunctor

// @f4 0x140dd4760  shared/misc/BGSInventoryList.h:147
namespace ns_BGSInventoryList_ForEach_PutItemInReferenceFunctor {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_PutItemInReferenceFunctor(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_PutItemInReferenceFunctor(void* items, void* argument) throw();

// Run BSTArray_ForEach_PutItemInReferenceFunctor on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_PutItemInReferenceFunctor(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_ForEach_PutItemInReferenceFunctor(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_PutItemInReferenceFunctor

// @f4 0x140dd47b0  game/magic/MagicTarget.h:260
namespace ns_MagicTarget_ForEachActiveEffect_lambda_1f3cc53e {
void BSTArray_ForEach_lambda_1f3cc53e(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void MagicTarget_ForEachActiveEffect_lambda_1f3cc53e(char* self, char* arFunc)
{
    char* value1 = *reinterpret_cast<char**>(self);
    char* result2 = (*reinterpret_cast<char* (***)(char*)>(self))[7](self);
    if (result2 != 0) {
        *((result2 + 0x18)) += 1;
        BSTArray_ForEach_lambda_1f3cc53e(result2, arFunc);
        *((result2 + 0x18)) -= 1;
    }
}
}   // namespace ns_MagicTarget_ForEachActiveEffect_lambda_1f3cc53e

// @f4 0x140dd47f0  game/ai/AIProcess.h:1724
namespace ns_AIProcess_ForEachActorKnowledge_CalculateFactionFightReactionFunctor {

class BSAutoReadLock
{
public:
    BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }
    BSReadWriteLock* pLock;
};

namespace { struct CalculateFactionFightReactionFunctor; }

enum FIGHT_REACTION { FIGHT_REACTION_NONE };

class ActorKnowledge
{
    friend struct CalculateFactionFightReactionFunctor;
protected:
    FIGHT_REACTION CalculateFightReaction() throw();
public:
    char pad00[0x18];
    int32_t eFightReaction;
};

struct KnowledgeEntry
{
    uint64_t Key;
    ActorKnowledge* pKnowledge;
};

struct KnowledgeArray
{
    struct Iterator
    {
        Iterator(KnowledgeEntry* ap) : p(ap) {}
        bool operator!=(const Iterator& r) const { return p != r.p; }
        Iterator& operator++() { ++p; return *this; }
        KnowledgeEntry& operator*() const { return *p; }
        KnowledgeEntry* operator->() const { return p; }
        KnowledgeEntry* p;
    };
    Iterator begin() { return Iterator(uiSize == 0 ? 0 : pData); }
    Iterator end() { return Iterator(uiSize == 0 ? 0 : pData + uiSize); }
    KnowledgeEntry* pData;
    uint32_t uiCapacity;
    uint32_t uiPad0C;
    uint32_t uiSize;
};

namespace
{
    struct CalculateFactionFightReactionFunctor
    {
        void operator()(ActorKnowledge* apKnowledge) { if (apKnowledge->eFightReaction == 4) apKnowledge->CalculateFightReaction(); }
    };
}

class AIProcess;
BSReadWriteLock* AIProcess_QKnowledgeLock(AIProcess* apProcess) throw();
KnowledgeArray* AIProcess_QKnowledgeArray(AIProcess* apProcess) throw();

class MiddleLowProcessData;
class MiddleHighProcessData;
class HighProcessData;
class AIProcess
{
public:
    BSReadWriteLock& QKnowledgeLock() { return *AIProcess_QKnowledgeLock(this); }
    KnowledgeArray& QKnowledgeArray() { return *AIProcess_QKnowledgeArray(this); }
    template <class Functor> void ForEachActorKnowledge(Functor& arFunctor);

    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
};

// src: PC_PDB_2019 0x140dd47f0
template <class Functor>
void AIProcess::ForEachActorKnowledge(Functor& arFunctor)
{
    if (pHigh)
    {
        BSAutoReadLock lock(QKnowledgeLock());
        for (KnowledgeEntry& rEntry : QKnowledgeArray())
            arFunctor(rEntry.pKnowledge);
    }
}

template void AIProcess::ForEachActorKnowledge<CalculateFactionFightReactionFunctor>(CalculateFactionFightReactionFunctor&);
}   // namespace ns_AIProcess_ForEachActorKnowledge_CalculateFactionFightReactionFunctor

// @f4 0x140dd4910  shared/ai/ActorValue.h:330
namespace ns_ActorValue_ForEachActorValue_lambda_5e633b69 {
struct VisitEntry
{
    uint8_t formData[0x16c];
    uint32_t flags;
    uint32_t category;

    bool IsHidden() const { return (flags & 2) ? true : false; }
};

struct EntryRange
{
    VisitEntry** entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;

    VisitEntry** Begin() const
    {
        VisitEntry** begin = 0;
        if (count)
            begin = entries;
        return begin;
    }

    VisitEntry** End() const
    {
        VisitEntry** end = 0;
        if (count)
            end = entries + count;
        return end;
    }
};

struct LocalEntries
{
    uint8_t managerData[0x438];
    EntryRange activeEntries;
};

struct GlobalEntries
{
    uint8_t managerData[0x998];
    EntryRange allEntries;
};

struct Actor {
    virtual void OnEntry(VisitEntry* entry);
    virtual void Visit(VisitEntry* entry);
};

struct EntryOwner {
    uint8_t ownerState[0x58];
    Actor visitor;
};
extern GlobalEntries* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
LocalEntries* BSTSingletonImplicit_ActorValue_QInstance();


void ActorValue_ForEachActorValue_lambda_5e633b69(EntryOwner** arFunctor, uint32_t aeType)
{
    if (aeType == 5)
    {
        const EntryRange& range = BSTSingletonImplicit_ActorValue_QInstance()->activeEntries;
        VisitEntry** current = range.Begin();
        VisitEntry** end = range.End();
        for (; current != end; ++current)
        {
            VisitEntry* entry = *current;
            if (entry)
                (*arFunctor)->visitor.Visit(entry);
        }
    }
    else
    {
        const EntryRange& range = BSTSingletonSDMBase_pinstanceS_TESDataHandler->allEntries;
        VisitEntry** current = range.Begin();
        VisitEntry** end = range.End();
        for (; current != end; ++current)
        {
            VisitEntry* entry = *current;
            if (entry && (aeType == 10 || entry->category == aeType) && !entry->IsHidden())
                (*arFunctor)->visitor.Visit(entry);
        }
    }
}
}   // namespace ns_ActorValue_ForEachActorValue_lambda_5e633b69

// @f4 0x140dd4b60  game/ai/AIProcess.h:1457
namespace ns_AIProcess_ForEachAimModel_lambda_9f862c18 {
void AIProcess_ForEachEquippedItem_lambda_6c638dbb(void* owner, uint8_t kind, void* argument);   // the general form

// src: the function's name is not known. AIProcess_ForEachEquippedItem_lambda_6c638dbb with kind 0x2B and the address of a pointer to the second argument.
void AIProcess_ForEachAimModel_lambda_9f862c18(void* owner, void* value)
{
    void* copy = value;
    void* pointer = &copy;
    AIProcess_ForEachEquippedItem_lambda_6c638dbb(owner, 0x2b, &pointer);
}
}   // namespace ns_AIProcess_ForEachAimModel_lambda_9f862c18

// @f4 0x140dd4c70  bsanimation/BSAnimationGraphManager.h:157
namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_lambda_df9493e8 {
struct RuntimeNode;

struct RuntimeNodeDispatch
{
    void* baseMethods[5];
    void (*SetState)(RuntimeNode* node, uint32_t state);
    void* intermediateMethods[14];
    void (*Reset)(RuntimeNode* node);
};

struct RuntimeNode
{
    const RuntimeNodeDispatch* dispatch;
};

struct NodeArray
{
    uint32_t capacityFlags;
    union
    {
        RuntimeNode** heapNodes;
        RuntimeNode* inlineNode;
    };
    uint32_t count;

    RuntimeNode*& At(uint32_t index)
    {
        RuntimeNode** nodes = capacityFlags & 0x80000000 ? &inlineNode : heapNodes;
        return nodes[index];
    }
};

struct BSSpinLock
{
    volatile long owner;
    volatile long depth;
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount);
extern __declspec(thread) int32_t etMemContextS;

struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

struct ScopedNodeLock
{
    BSSpinLock* lock;

    void Enter(BSSpinLock& nodeLock)
    {
        lock = &nodeLock;
        BSSpinLock_Lock(lock, 0);
    }

    void Leave()
    {
        if (lock)
        {
            long depth = lock->depth;
            if (depth - 1 == 0)
            {
                lock->owner = 0;
                _mm_mfence();
                _InterlockedCompareExchange(&lock->depth, 0, depth);
            }
            else
            {
                _InterlockedDecrement(&lock->depth);
            }
        }
    }
};

struct BSAnimationGraphManager
{
    uint8_t groupHeader[0x40];
    NodeArray nodes;
    uint8_t groupState[0x70];
    BSSpinLock slUpdateLock;

    void BSAnimationGraphManager_ForEachAnimationGraph_lambda_df9493e8();
};

void BSAnimationGraphManager::BSAnimationGraphManager_ForEachAnimationGraph_lambda_df9493e8()
{
    AllocationContext context;
    context.Enter(0x73);
    ScopedNodeLock guard;
    guard.Enter(slUpdateLock);

    for (uint32_t index = 0; index < nodes.count; ++index)
    {
        RuntimeNode*& node = nodes.At(index);
        if (node)
        {
            node->dispatch->Reset(node);
            node->dispatch->SetState(node, 0);
        }
    }

    guard.Leave();
    context.Leave();
}
}   // namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_lambda_df9493e8

// @f4 0x140dd4d70  bsanimation/BSAnimationGraphManager.h:157
namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_lambda_f6b56162 {
// addr: 0x140dd4d70
// src: public symbols, PC_PDB_2019 0x140dd4d70

// BSAnimationGraphManager::ForEachAnimationGraph, instantiated for a lambda in Actor.cpp

extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

// BSContainer::ForEachResult
enum LocalForEachResult {
    kStop = 0,
    kContinue = 1
};

class BShkbAnimationGraph {
public:
    virtual void VirtualFunction00();
    virtual void VirtualFunction01();
    virtual void VirtualFunction02();
    virtual void VirtualFunction03();
    virtual void VirtualFunction04();
    virtual void VirtualFunction05();
    virtual void VirtualFunction06();
    virtual void VirtualFunction07();
    virtual void VirtualFunction08();
    virtual void VirtualFunction09();
    virtual void VirtualFunction10();
    virtual void VirtualFunction11();
    virtual void VirtualFunction12();
    virtual void VirtualFunction13();
    virtual void VirtualFunction14();
    virtual void VirtualFunction15();
    virtual void VirtualFunction16();
    virtual void VirtualFunction17();
    virtual void VirtualFunction18();
    virtual bool VirtualFunction19();
};

// The lambda: stores the graph's answer and stops at the first graph that says yes.
struct AskEachGraph {
    LocalForEachResult operator()(BShkbAnimationGraph* apGraph) const
    {
        rbResult = apGraph->VirtualFunction19();
        return rbResult ? kStop : kContinue;
    }
    bool& rbResult;
};

// BSTSmallArray of graph pointers with one local slot.
struct GraphSmallArray {
    typedef BShkbAnimationGraph* value_type;
    value_type* GetData() { return (uiCapacity & 0x80000000) ? &pLocalOrHeap : (value_type*)pLocalOrHeap; }
    value_type& operator[](uint32_t i) { return GetData()[i]; }
    uint32_t size() const { return uiSize; }

    uint32_t uiCapacity;                // 00 high bit set = local storage
    uint32_t pad04;
    value_type pLocalOrHeap;            // 08 heap pointer, or the local element
    uint32_t uiSize;                    // 10
    uint32_t pad14;
};

struct BSAnimationGraphManager {
    uint64_t vtable;                    // 00 BSTEventSink<BSAnimationGraphEvent>
    uint32_t uiRefCount;                  // 08 BSIntrusiveRefCounted
    uint32_t pad0C;
    uint8_t spBoundChannelA[0x18];      // 10
    uint8_t spBumpedChannelA[0x18];     // 28
    GraphSmallArray spGraphs; // 40
    uint8_t spSubManagersA[0x18];       // 58
    uint8_t EventQueueA[0x18];          // 70
    uint8_t VariableCache[0x40];        // 88
    BSSpinLock slUpdateLock;            // c8
    BSSpinLock slDependentManagerLock;  // d0
    uint32_t uiActiveGraph;             // d8
    uint32_t uiGenerateDepth;           // dc

    void BSAnimationGraphManager_ForEachAnimationGraph_lambda_f6b56162(const AskEachGraph& arFunctor) throw();
};

void BSAnimationGraphManager::BSAnimationGraphManager_ForEachAnimationGraph_lambda_f6b56162(const AskEachGraph& arFunctor) throw()
{
    ScopedMemoryContext scope(0x73);
    BSAutoLock<BSSpinLock> locker(slUpdateLock);
    LocalForEachResult result = kContinue;
    for (uint32_t i = 0; i < spGraphs.size() && result == kContinue; ++i) {
        result = arFunctor(spGraphs[i]);
    }
}
}   // namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_lambda_f6b56162

// @f4 0x140dd4e60  bsanimation/BSAnimationGraphManager.h:157
namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_GetAnimCharacterFunctor {
// Under memory context 0x73 and the owner's lock: walks the owner's small
// array and hands each element whose object has the wanted exact type to the
// visitor, stopping once the visitor asks to stop.

extern __declspec(thread) uint32_t etMemContextS;
extern void* BShkbAnimationGraph_GraphTypeName;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void** BShkbAnimationGraph_GetGraphTypeImpl(void* element);
int AnimationSystemUtils_GetAnimCharacterFunctor_operator_call(void* visitor, void* element);

struct ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_GetAnimCharacterFunctor
{
    explicit ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_GetAnimCharacterFunctor(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_GetAnimCharacterFunctor
{
    explicit LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_GetAnimCharacterFunctor(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    void Release()
    {
        if (lock)
        {
            lock->Unlock();
        }
    }
    BSSpinLock* lock;
};

struct BSAnimationGraphManager
{
    char pad00[0x40];
    uint32_t arrayFlags;   // 40: high bit set = elements stored inline
    void* spGraphA_ExtendedBuffer_Core_Buffer;       // 48: inline storage or heap pointer
    uint32_t spGraphA_iSize;    // 50
    char pad54[0xc8 - 0x54];
    BSSpinLock lock;       // c8
};

void BSAnimationGraphManager_ForEachAnimationGraph_GetAnimCharacterFunctor(BSAnimationGraphManager* owner, void** arFunctor)
{
    ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_GetAnimCharacterFunctor save(0x73);
    LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_GetAnimCharacterFunctor guard(&owner->lock);
    int result = 1;
    for (uint32_t i = 0; i < owner->spGraphA_iSize; ++i)
    {
        if (result != 1)
            break;
        void** data = (owner->arrayFlags & 0x80000000) ? (void**)&owner->spGraphA_ExtendedBuffer_Core_Buffer : (void**)owner->spGraphA_ExtendedBuffer_Core_Buffer;
        void** slot = &data[i];
        result = 1;
        if (*slot && *BShkbAnimationGraph_GetGraphTypeImpl(*slot) == BShkbAnimationGraph_GraphTypeName)
            result = AnimationSystemUtils_GetAnimCharacterFunctor_operator_call(*arFunctor, *slot);
    }
    guard.Release();
    save.Restore();
}
}   // namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_GetAnimCharacterFunctor

// @f4 0x140dd5060  shared/animation/IAnimationGraphManagerHolder.h:98
namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_ChangeMotionOnAttachments {
// IAnimationGraphManagerHolder_ForEachAnimationGraph_ChangeMotionOnAttachments: asks the object for a reference-counted result (its virtual function 4 fills a pointer); when it
// gives one, hands it with a_arg to BSAnimationGraphManager_ForEachAnimationGraph_ChangeMotionOnAttachments, then drops the reference (deleting the result at zero).
// src: reasoned (the shape of a smart pointer local; name unknown)

class BSAnimationGraphManager {
public:
    virtual ~BSAnimationGraphManager();

    volatile long refCount;  // 08
};

void BSAnimationGraphManager_ForEachAnimationGraph_ChangeMotionOnAttachments(BSAnimationGraphManager* a_result, void* a_arg);

class IAnimationGraphManagerHolder {
public:
    virtual void Unk00();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual bool GetAnimationGraphManagerImpl(BSAnimationGraphManager** a_result);  // 20

    void IAnimationGraphManagerHolder_ForEachAnimationGraph_ChangeMotionOnAttachments(void* a_arg);
};

void IAnimationGraphManagerHolder::IAnimationGraphManagerHolder_ForEachAnimationGraph_ChangeMotionOnAttachments(void* arFunctor)
{
    BSAnimationGraphManager* spmanager = 0;
    if (GetAnimationGraphManagerImpl(&spmanager)) {
        BSAnimationGraphManager_ForEachAnimationGraph_ChangeMotionOnAttachments(spmanager, arFunctor);
    }
    BSAnimationGraphManager* held = spmanager;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        delete held;
    }
}
}   // namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_ChangeMotionOnAttachments

// @f4 0x140dd5190  shared/animation/IAnimationGraphManagerHolder.h:98
namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_RagdollInstanceCreated {
// IAnimationGraphManagerHolder_ForEachAnimationGraph_RagdollInstanceCreated: asks the object for a reference-counted result (its virtual function 4 fills a pointer); when it
// gives one, hands it with a_arg to BSAnimationGraphManager_ForEachAnimationGraph_RagdollInstanceCreated, then drops the reference (deleting the result at zero).
// src: reasoned (the shape of a smart pointer local; name unknown)

class BSAnimationGraphManager {
public:
    virtual ~BSAnimationGraphManager();

    volatile long refCount;  // 08
};

void BSAnimationGraphManager_ForEachAnimationGraph_RagdollInstanceCreated(BSAnimationGraphManager* a_result, void* a_arg);

class IAnimationGraphManagerHolder {
public:
    virtual void Unk00();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual bool GetAnimationGraphManagerImpl(BSAnimationGraphManager** a_result);  // 20

    void IAnimationGraphManagerHolder_ForEachAnimationGraph_RagdollInstanceCreated(void* a_arg);
};

void IAnimationGraphManagerHolder::IAnimationGraphManagerHolder_ForEachAnimationGraph_RagdollInstanceCreated(void* arFunctor)
{
    BSAnimationGraphManager* spmanager = 0;
    if (GetAnimationGraphManagerImpl(&spmanager)) {
        BSAnimationGraphManager_ForEachAnimationGraph_RagdollInstanceCreated(spmanager, arFunctor);
    }
    BSAnimationGraphManager* held = spmanager;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        delete held;
    }
}
}   // namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_RagdollInstanceCreated

// @f4 0x140dd52c0  shared/animation/IAnimationGraphManagerHolder.h:98
namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_RemoveAttachmentsFromWorldFunctor {
// IAnimationGraphManagerHolder_ForEachAnimationGraph_RemoveAttachmentsFromWorldFunctor: asks the object for a reference-counted result (its virtual function 4 fills a pointer); when it
// gives one, hands it with a_arg to BSAnimationGraphManager_ForEachAnimationGraph_RemoveAttachmentsFromWorldFunctor, then drops the reference (deleting the result at zero).
// src: reasoned (the shape of a smart pointer local; name unknown)

class BSAnimationGraphManager {
public:
    virtual ~BSAnimationGraphManager();

    volatile long refCount;  // 08
};

void BSAnimationGraphManager_ForEachAnimationGraph_RemoveAttachmentsFromWorldFunctor(BSAnimationGraphManager* a_result, void* a_arg);

class IAnimationGraphManagerHolder {
public:
    virtual void Unk00();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual bool GetAnimationGraphManagerImpl(BSAnimationGraphManager** a_result);  // 20

    void IAnimationGraphManagerHolder_ForEachAnimationGraph_RemoveAttachmentsFromWorldFunctor(void* a_arg);
};

void IAnimationGraphManagerHolder::IAnimationGraphManagerHolder_ForEachAnimationGraph_RemoveAttachmentsFromWorldFunctor(void* arFunctor)
{
    BSAnimationGraphManager* spmanager = 0;
    if (GetAnimationGraphManagerImpl(&spmanager)) {
        BSAnimationGraphManager_ForEachAnimationGraph_RemoveAttachmentsFromWorldFunctor(spmanager, arFunctor);
    }
    BSAnimationGraphManager* held = spmanager;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        delete held;
    }
}
}   // namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_RemoveAttachmentsFromWorldFunctor

// @f4 0x140dd53f0  shared/animation/IAnimationGraphManagerHolder.h:98
namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_RemoveRagdollFromWorldFunctor {
// IAnimationGraphManagerHolder_ForEachAnimationGraph_RemoveRagdollFromWorldFunctor: asks the object for a reference-counted result (its virtual function 4 fills a pointer); when it
// gives one, hands it with a_arg to BSAnimationGraphManager_ForEachAnimationGraph_RemoveRagdollFromWorldFunctor, then drops the reference (deleting the result at zero).
// src: reasoned (the shape of a smart pointer local; name unknown)

class BSAnimationGraphManager {
public:
    virtual ~BSAnimationGraphManager();

    volatile long refCount;  // 08
};

void BSAnimationGraphManager_ForEachAnimationGraph_RemoveRagdollFromWorldFunctor(BSAnimationGraphManager* a_result, void* a_arg);

class IAnimationGraphManagerHolder {
public:
    virtual void Unk00();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual bool GetAnimationGraphManagerImpl(BSAnimationGraphManager** a_result);  // 20

    void IAnimationGraphManagerHolder_ForEachAnimationGraph_RemoveRagdollFromWorldFunctor(void* a_arg);
};

void IAnimationGraphManagerHolder::IAnimationGraphManagerHolder_ForEachAnimationGraph_RemoveRagdollFromWorldFunctor(void* arFunctor)
{
    BSAnimationGraphManager* spmanager = 0;
    if (GetAnimationGraphManagerImpl(&spmanager)) {
        BSAnimationGraphManager_ForEachAnimationGraph_RemoveRagdollFromWorldFunctor(spmanager, arFunctor);
    }
    BSAnimationGraphManager* held = spmanager;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        delete held;
    }
}
}   // namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_RemoveRagdollFromWorldFunctor

// @f4 0x140dd5520  shared/animation/IAnimationGraphManagerHolder.h:98
namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_SetRagdollGraphSyncFunctor {

struct IAnimationGraphManagerHolder
{
	virtual void Unk00();
	virtual void NotifyAnimationGraphImpl();
	virtual void EventSuccessfullyProcessed();
	virtual void ModifyInitialAnimationStateImpl();
	virtual bool GetObject(RefCountedObject** a_out);

	void IAnimationGraphManagerHolder_ForEachAnimationGraph_SetRagdollGraphSyncFunctor(void* a_target);
};

void BSAnimationGraphManager_ForEachAnimationGraph_SetRagdollGraphSyncFunctor(RefCountedObject* a_object, void* a_target);

// Fetches the provider's object (virtual slot 4, which hands back a reference) and, when it succeeds, applies it to
// the target; then drops the reference.
void IAnimationGraphManagerHolder::IAnimationGraphManagerHolder_ForEachAnimationGraph_SetRagdollGraphSyncFunctor(void* arFunctor)
{
	RefCountedObject* spmanager = 0;
	if (GetObject(&spmanager))
		BSAnimationGraphManager_ForEachAnimationGraph_SetRagdollGraphSyncFunctor(spmanager, arFunctor);
	RefCountedObject* release = spmanager;
	if (release && _InterlockedDecrement(&release->refCount) == 0)
		delete release;
}
}   // namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_SetRagdollGraphSyncFunctor

// @f4 0x140dd5650  shared/animation/IAnimationGraphManagerHolder.h:98
namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_SetRagdollInWorldCacheValue {
// Reference-counted object; the count sits right after the vtable pointer.
struct BSAnimationGraphManager {
    virtual void Delete(int32_t flags);
    long uiRefCount;
};

// Source of a counted object; GetObject fills the output pointer and reports success.
struct IAnimationGraphManagerHolder {
    virtual void Slot0();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual bool GetObject(BSAnimationGraphManager** out);
    void ForEachAnimationGraph(void* context);
};

void BSAnimationGraphManager_ForEachAnimationGraph_SetRagdollInWorldCacheValue(BSAnimationGraphManager* object, void* context);

// Fetches an object from the source, hands it to BSAnimationGraphManager_ForEachAnimationGraph_SetRagdollInWorldCacheValue when available, then releases it.
void IAnimationGraphManagerHolder::ForEachAnimationGraph(void* arFunctor)
{
    BSAnimationGraphManager* spmanager = nullptr;
    if (GetObject(&spmanager)) {
        BSAnimationGraphManager_ForEachAnimationGraph_SetRagdollInWorldCacheValue(spmanager, arFunctor);
    }
    BSAnimationGraphManager* held = spmanager;
    if (held != nullptr && _InterlockedDecrement(&held->uiRefCount) == 0) {
        held->Delete(1);
    }
}
}   // namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_SetRagdollInWorldCacheValue

// @f4 0x140dd5780  shared/animation/IAnimationGraphManagerHolder.h:98
namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_UpdateRagdollConstraintStateFunctor {
// IAnimationGraphManagerHolder_ForEachAnimationGraph_UpdateRagdollConstraintStateFunctor: asks the object for a reference-counted result (its virtual function 4 fills a pointer); when it
// gives one, hands it with a_arg to BSAnimationGraphManager_ForEachAnimationGraph_UpdateRagdollConstraintStateFunctor, then drops the reference (deleting the result at zero).
// src: reasoned (the shape of a smart pointer local; name unknown)

class BSAnimationGraphManager {
public:
    virtual ~BSAnimationGraphManager();

    volatile long refCount;  // 08
};

void BSAnimationGraphManager_ForEachAnimationGraph_UpdateRagdollConstraintStateFunctor(BSAnimationGraphManager* a_result, void* a_arg);

class IAnimationGraphManagerHolder {
public:
    virtual void Unk00();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual bool GetAnimationGraphManagerImpl(BSAnimationGraphManager** a_result);  // 20

    void IAnimationGraphManagerHolder_ForEachAnimationGraph_UpdateRagdollConstraintStateFunctor(void* a_arg);
};

void IAnimationGraphManagerHolder::IAnimationGraphManagerHolder_ForEachAnimationGraph_UpdateRagdollConstraintStateFunctor(void* arFunctor)
{
    BSAnimationGraphManager* spmanager = 0;
    if (GetAnimationGraphManagerImpl(&spmanager)) {
        BSAnimationGraphManager_ForEachAnimationGraph_UpdateRagdollConstraintStateFunctor(spmanager, arFunctor);
    }
    BSAnimationGraphManager* held = spmanager;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        delete held;
    }
}
}   // namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_UpdateRagdollConstraintStateFunctor

// @f4 0x140dd58b0  shared/animation/IAnimationGraphManagerHolder.h:98
namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_UpdateRagdollConstraints {
// IAnimationGraphManagerHolder_ForEachAnimationGraph_UpdateRagdollConstraints: asks the object for a reference-counted result (its virtual function 4 fills a pointer); when it
// gives one, hands it with a_arg to BSAnimationGraphManager_ForEachAnimationGraph_UpdateRagdollConstraints, then drops the reference (deleting the result at zero).
// src: reasoned (the shape of a smart pointer local; name unknown)

class BSAnimationGraphManager {
public:
    virtual ~BSAnimationGraphManager();

    volatile long refCount;  // 08
};

void BSAnimationGraphManager_ForEachAnimationGraph_UpdateRagdollConstraints(BSAnimationGraphManager* a_result, void* a_arg);

class IAnimationGraphManagerHolder {
public:
    virtual void Unk00();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual bool GetAnimationGraphManagerImpl(BSAnimationGraphManager** a_result);  // 20

    void IAnimationGraphManagerHolder_ForEachAnimationGraph_UpdateRagdollConstraints(void* a_arg);
};

void IAnimationGraphManagerHolder::IAnimationGraphManagerHolder_ForEachAnimationGraph_UpdateRagdollConstraints(void* arFunctor)
{
    BSAnimationGraphManager* spmanager = 0;
    if (GetAnimationGraphManagerImpl(&spmanager)) {
        BSAnimationGraphManager_ForEachAnimationGraph_UpdateRagdollConstraints(spmanager, arFunctor);
    }
    BSAnimationGraphManager* held = spmanager;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        delete held;
    }
}
}   // namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_UpdateRagdollConstraints

// @f4 0x140dd5900  shared/animation/IAnimationGraphManagerHolder.h:110

class ObjectSource {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual bool GetObject(RefCountedObject** out);
};

extern void BSAnimationGraphManager_ForEachAnimationGraph_lambda_45bbf941(RefCountedObject* object, void* target);

// src: reasoned name (fetches the source's object and applies it to the target)
void IAnimationGraphManagerHolder_ForEachAnimationGraph_lambda_45bbf941(ObjectSource* source, void* target)
{
    RefCountedObject* object = 0;
    if (source->GetObject(&object)) {
        BSAnimationGraphManager_ForEachAnimationGraph_lambda_45bbf941(object, target);
    }
    RefCountedObject* released = object;
    if (released && _InterlockedDecrement(&released->refCount) == 0) {
        delete released;
    }
}

// @f4 0x140dd5950  shared/animation/IAnimationGraphManagerHolder.h:110
namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_lambda_df9493e8 {
// IAnimationGraphManagerHolder_ForEachAnimationGraph_lambda_df9493e8: asks the object for a reference-counted result (its virtual function 4 fills a pointer); when it
// gives one, hands it with a_arg to BSAnimationGraphManager_ForEachAnimationGraph_lambda_df9493e8, then drops the reference (deleting the result at zero).
// src: reasoned (the shape of a smart pointer local; name unknown)

class BSAnimationGraphManager {
public:
    virtual ~BSAnimationGraphManager();

    volatile long refCount;  // 08
};

void BSAnimationGraphManager_ForEachAnimationGraph_lambda_df9493e8(BSAnimationGraphManager* a_result, void* a_arg);

class IAnimationGraphManagerHolder {
public:
    virtual void Unk00();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual bool GetAnimationGraphManagerImpl(BSAnimationGraphManager** a_result);  // 20

    void IAnimationGraphManagerHolder_ForEachAnimationGraph_lambda_df9493e8(void* a_arg);
};

void IAnimationGraphManagerHolder::IAnimationGraphManagerHolder_ForEachAnimationGraph_lambda_df9493e8(void* arFunctor)
{
    BSAnimationGraphManager* spmanager = 0;
    if (GetAnimationGraphManagerImpl(&spmanager)) {
        BSAnimationGraphManager_ForEachAnimationGraph_lambda_df9493e8(spmanager, arFunctor);
    }
    BSAnimationGraphManager* held = spmanager;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        delete held;
    }
}
}   // namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_lambda_df9493e8

// @f4 0x140dd59a0  shared/animation/IAnimationGraphManagerHolder.h:110
namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_lambda_f6b56162 {
// IAnimationGraphManagerHolder_ForEachAnimationGraph_lambda_f6b56162: asks the object for a reference-counted result (its virtual function 4 fills a pointer); when it
// gives one, hands it with a_arg to BSAnimationGraphManager_ForEachAnimationGraph_lambda_f6b56162, then drops the reference (deleting the result at zero).
// src: reasoned (the shape of a smart pointer local; name unknown)

class BSAnimationGraphManager {
public:
    virtual ~BSAnimationGraphManager();

    volatile long refCount;  // 08
};

void BSAnimationGraphManager_ForEachAnimationGraph_lambda_f6b56162(BSAnimationGraphManager* a_result, void* a_arg);

class IAnimationGraphManagerHolder {
public:
    virtual void Unk00();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual bool GetAnimationGraphManagerImpl(BSAnimationGraphManager** a_result);  // 20

    void IAnimationGraphManagerHolder_ForEachAnimationGraph_lambda_f6b56162(void* a_arg);
};

void IAnimationGraphManagerHolder::IAnimationGraphManagerHolder_ForEachAnimationGraph_lambda_f6b56162(void* arFunctor)
{
    BSAnimationGraphManager* spmanager = 0;
    if (GetAnimationGraphManagerImpl(&spmanager)) {
        BSAnimationGraphManager_ForEachAnimationGraph_lambda_f6b56162(spmanager, arFunctor);
    }
    BSAnimationGraphManager* held = spmanager;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        delete held;
    }
}
}   // namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_lambda_f6b56162

// @f4 0x140dd59f0  game/ai/Actor.h:3130
namespace ns_Actor_ForEachAttackState_lambda_86b9eb0a {
// src: PC_PDB_2019 0x140dd59f0 (declaration types; members are read and written at byte offsets)

extern uint32_t BGSEquipIndex_DEFAULT;
uint64_t AIProcess_ForEachEquippedItem_lambda_b8a506a9(uint64_t, uint8_t, uint8_t*);
void BGSObjectInstance_ctor_TESForm(uint8_t*, uint8_t*, uint8_t*);

uint32_t Actor_ForEachAttackState_lambda_86b9eb0a(uint8_t* self, uint64_t arFunctor)
{
    uint64_t l28[2];
    uint64_t l18[2];
    uint8_t h8;
    uint64_t h10;
    uint64_t t0;
    uint32_t result;
    uint64_t t2;
    uint64_t t3;
    uint64_t r4;
    uint64_t t5;
    t0 = *(uint64_t *)&((fields::Actor *)self)->pCurrentProcess;
    *(uint64_t*)(l28) = (uint64_t)(uint8_t*)&h8;
    *(uint64_t*)((uint8_t*)l28 + 0x8) = arFunctor;
    h10 = (uint64_t)(l28);
    h8 = (uint8_t)0x0;
    result = (uint32_t)AIProcess_ForEachEquippedItem_lambda_b8a506a9(t0, (uint8_t)0x2b, (uint8_t*)&h10);
    if (result == 1 && h8 == 0 && (*(uint32_t*)(self + 0x130) & 0xe000000) != 0) {
        BGSObjectInstance_ctor_TESForm(((uint8_t*)l18), 0, 0);
        uint32_t state = (*(uint32_t*)(self + 0x130) >> 25) & 7;
        if (state >= 9 && state <= 11) {
            t2 = *(uint64_t*)((uint8_t*)(uint8_t*)arFunctor);
            t3 = *(uint64_t*)((uint8_t*)(uint8_t*)t2);
            r4 = ((uint64_t (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)t3 + 0x510))(t2);
            ((void (*)(uint64_t, uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t3 + 0x768))(*(uint64_t*)((uint8_t*)(uint8_t*)arFunctor), r4, BGSEquipIndex_DEFAULT);
        }
        t5 = *(uint64_t*)((uint8_t*)l18 + 0x8);
        if ((t5 != (uint64_t)0)) {
            if ((_InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t5 + 0x8)) == 0)) {
                ((void (*)(uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t5)))(t5, 1);
            }
        }
        return BSContainer::Continue;
    }
    return result;
}
}   // namespace ns_Actor_ForEachAttackState_lambda_86b9eb0a

// @f4 0x140dd5ac0  shared/tesforms/character/BGSEquipSlot.h:126
namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_c3b4a79b_lambda_cb57c1df {
struct BGSEquipSlot;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    BGSEquipSlot** begin() const { return base.size == 0 ? 0 : static_cast<BGSEquipSlot**>(allocator.data); }
    BGSEquipSlot** end() const { return base.size == 0 ? 0 : static_cast<BGSEquipSlot**>(allocator.data) + base.size; }
};

struct BGSEquipSlot {
    void* field_00[4];
    ItemArray ParentSlotA;
    uint32_t uiFlags;
    uint32_t field_3c;
    Key* pConditionActorValue;

    bool IsNotFlagged() const { return ((~(uiFlags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t BGSEquipSlot_ForEachBaseSlot_lambda_c3b4a79b_lambda_cb57c1df(BGSEquipSlot* list, void* arCheckSlotFunctor, Key** arFunctor)
{
    if (list->ParentSlotA.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (BGSEquipSlot* item : list->ParentSlotA) {
                result = BGSEquipSlot_ForEachBaseSlot_lambda_c3b4a79b_lambda_cb57c1df(item, arCheckSlotFunctor, arFunctor);
                if (result != 1)
                    break;
            }
            return result;
        }
        return BSContainer::Continue;
    }
    return list->pConditionActorValue != *reinterpret_cast<Key**>(*arFunctor);
}
}   // namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_c3b4a79b_lambda_cb57c1df

// @f4 0x140dd5b90  shared/misc/BipedAnim.h:189
namespace ns_BipedAnim_ForEachBipedObject_lambda_c3bf1d01 {
extern "C" void TESObjectREFR_InitModHavok(void* a, void* b, void* c, void* d);
extern "C" void BipedAnim_InitHavok(void* a, uint32_t b, void* c);

struct BipedAnim {
    uint8_t unk00[0x40];
    uint8_t unk40[0x2c * 0x58];
};

struct Cls_arg {
    uint8_t unk00[8];
    void** unk08;
    void* unk10;
};

extern "C" void BipedAnim_ForEachBipedObject_lambda_c3bf1d01(BipedAnim* self, Cls_arg* visitor)
{
    void* rsi = visitor;
    uint32_t edi = 0;
    uint8_t* rbx = self->unk40;
    for (;;) {
        void* r8 = *reinterpret_cast<void**>(rbx - 0x20);
        if (r8 != nullptr) {
            void* rcx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rsi) + 8);
            void* rdx = *reinterpret_cast<void**>(rbx);
            rcx = *reinterpret_cast<void**>(rcx);
            TESObjectREFR_InitModHavok(rcx, rdx, r8, nullptr);
        }
        void* r8b = *reinterpret_cast<void**>(rbx);
        void* rcx2 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rsi) + 0x10);
        BipedAnim_InitHavok(rcx2, edi, r8b);
        ++edi;
        rbx += 0x58;
        if (edi >= 0x2c) break;
    }
}
}   // namespace ns_BipedAnim_ForEachBipedObject_lambda_c3bf1d01

// @f4 0x140dd5c00  game/ai/Actor.h:2295
namespace ns_Actor_ForEachCastingSource_LoadGameMagicCasterVisitor {
// The object's vtable: slot 1 takes the index and reports whether to stop.
// src: reasoned name
struct ObjectVtbl {
    void* m_pad00;
    bool (*slot1)(void* self, int iIndex);   // +0x08
};

// The object iterated by the loop.  src: reasoned name
struct LoadGameMagicCasterVisitor {
    ObjectVtbl* m_pVTable;   // +0x00
};

// Calls slot 1 for indices 0..3 until it reports false.  src: reasoned name
//
// Keeping the previous result in a bool loop variable reproduces the game's
// `mov al,1; test al,al; ... jl` loop with the condition at the top.
void Actor_ForEachCastingSource_LoadGameMagicCasterVisitor(void* pUnused, LoadGameMagicCasterVisitor* visitor)
{
    (void)pUnused;

    bool bContinue = true;
    for (int i = 0; i < 4 && bContinue; i++)
        bContinue = visitor->m_pVTable->slot1(visitor, i);
}
}   // namespace ns_Actor_ForEachCastingSource_LoadGameMagicCasterVisitor

// @f4 0x140dd5c40  game/ai/Actor.h:2295
namespace ns_Actor_ForEachCastingSource_RevertSelectedSpellFunctor {
struct RevertSelectedSpellFunctor
{
    virtual void V0();
    virtual bool V1(int i);
};

void Actor_ForEachCastingSource_RevertSelectedSpellFunctor(void* self, RevertSelectedSpellFunctor* visitor)
{
    bool ok = true;
    for (int i = 0; i < 4; ++i)
    {
        if (!ok)
            break;
        ok = visitor->V1(i);
    }
}
}   // namespace ns_Actor_ForEachCastingSource_RevertSelectedSpellFunctor

// @f4 0x140dd5c80  game/ai/Actor.h:2295
struct SaveGameMagicCasterVisitor
{
    virtual void V0();
    virtual bool V1(int i);
};

void Actor_ForEachCastingSource_SaveGameMagicCasterVisitor(void* self, SaveGameMagicCasterVisitor* obj)
{
    bool ok = true;
    for (int i = 0; i < 4; ++i)
    {
        if (!ok)
            break;
        ok = obj->V1(i);
    }
}

// @f4 0x140dd5cc0  gamebryo/corelibs/nimain/NiNode.inl:64
namespace ns_NiNode_ForEachChild_lambda_16f6f5d8 {
extern const char* BSFixedString_QString(const BSFixedString* apString);    // BSFixedString::QString
extern unsigned int BSFixedString_QLength(const BSFixedString* apString);   // BSFixedString::QLength
extern BSFixedString FXPickEndBaseName;   // "FXPickEndNode" prefix

struct AxisValue
{
    __m128 data;
    AxisValue(__m128 v) : data(v) {}
    operator __m128() const { return data; }
    AxisValue operator+(AxisValue v) const { return _mm_add_ps(data, v.data); }
    AxisValue operator*(AxisValue v) const { return _mm_mul_ps(data, v.data); }
    template <int lane> AxisValue splat() const
    {
        return _mm_shuffle_ps(data, data, _MM_SHUFFLE(lane, lane, lane, lane));
    }
};

class __declspec(align(16)) NiPoint4
{
public:
    float m_pt[4];

    __m128 vector() const { return _mm_load_ps(m_pt); }
    operator __m128() const { return vector(); }
    NiPoint4& operator=(__m128 v)
    {
        _mm_store_ps(m_pt, v);
        return *this;
    }
    NiPoint4& operator=(const NiPoint4& rhs)
    {
        m_pt[0] = rhs.m_pt[0];
        m_pt[1] = rhs.m_pt[1];
        m_pt[2] = rhs.m_pt[2];
        m_pt[3] = rhs.m_pt[3];
        return *this;
    }
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];

    NiMatrix3() {}
    NiMatrix3(__m128 x, __m128 y, __m128 z)
    {
        m_pEntry[2] = z;
        m_pEntry[1] = y;
        m_pEntry[0] = x;
    }

    bool Inverse(NiMatrix3& arInverse) const;

    static NiMatrix3 Zero()
    {
        NiMatrix3 kResult;
        kResult.m_pEntry[0] = _mm_setzero_ps();
        kResult.m_pEntry[1] = _mm_setzero_ps();
        kResult.m_pEntry[2] = _mm_setzero_ps();
        return kResult;
    }

    NiMatrix3 Inverse() const
    {
        NiMatrix3 kInverse;
        if (!Inverse(kInverse)) {
            return Zero();
        }
        return NiMatrix3(kInverse.m_pEntry[0].vector(), kInverse.m_pEntry[1].vector(),
                         kInverse.m_pEntry[2].vector());
    }

    NiMatrix3 operator*(const NiMatrix3& arRight) const
    {
        NiMatrix3 kProduct;
        AxisValue xAxis = AxisValue(m_pEntry[0].vector());
        AxisValue yAxis = AxisValue(m_pEntry[1].vector());
        AxisValue zAxis = AxisValue(m_pEntry[2].vector());
        AxisValue first(arRight.m_pEntry[0].vector());
        AxisValue second(arRight.m_pEntry[1].vector());
        AxisValue firstX = first.splat<0>() * xAxis;
        kProduct.m_pEntry[0] = (first.splat<1>() * yAxis + firstX) + first.splat<2>() * zAxis;
        kProduct.m_pEntry[1] = (second.splat<1>() * yAxis + second.splat<0>() * xAxis) + second.splat<2>() * zAxis;
        AxisValue third(arRight.m_pEntry[2].vector());
        kProduct.m_pEntry[2] = (third.splat<1>() * yAxis + third.splat<0>() * xAxis) + third.splat<2>() * zAxis;
        return kProduct;
    }
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiRTTI;
class NiNode;

class NiTimeController;
class NiExtraDataContainer;
class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;

    unsigned int m_uiRefCount;   // 0x08
    BSFixedString m_kName;       // 0x10
    NiTimeController* m_spControllers;       // 0x18
    NiExtraDataContainer* m_pExtra;              // 0x20
    NiNode* m_pkParent;          // 0x28
    NiTransform m_kLocal;        // 0x30
    NiTransform m_kWorld;        // 0x70
    char padB0[0x70];            // 0xB0
};

class NiTObjectArray
{
public:
    void* vtable;
    NiAVObject** m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class NiNode : public NiAVObject
{
public:
    NiTObjectArray m_kChildren;   // 0x120
};

static_assert(offsetof(NiAVObject, m_kName) == 0x10, "child name");
static_assert(offsetof(NiAVObject, m_pkParent) == 0x28, "parent");
static_assert(offsetof(NiAVObject, m_kLocal) == 0x30, "local transform");
static_assert(offsetof(NiNode, m_kChildren) == 0x120, "child array");

struct ChildIterator
{
    NiNode* pNode;
    unsigned int uiIndex;

    explicit ChildIterator(NiNode* apNode) : pNode(apNode), uiIndex(0) {}
    void Advance() { ++uiIndex; }
    bool Read(NiAVObject*& arpChild) const
    {
        if (uiIndex >= pNode->m_kChildren.m_usSize) {
            return false;
        }
        arpChild = pNode->m_kChildren.m_pBase[uiIndex];
        return true;
    }
};

struct PickEndClosure
{
    const NiPoint3* pTranslate;
    const NiMatrix3* pRotate;
};

// NiNode::ForEachChild<lambda> with the lambda inlined, written as a plain function over its closure.
// src: PC_PDB_2019 0x140dd5cc0
BSContainer::ForEachResult NiNode_ForEachChild_lambda_16f6f5d8(NiNode* apNode, const PickEndClosure* aFunctor)
{
    ChildIterator it(apNode);
    NiAVObject* pChild;
    for (; it.Read(pChild); it.Advance()) {
        if (!pChild || !pChild->IsNode() || !BSFixedString_QString(&pChild->m_kName)) {
            continue;
        }

        const char* pPrefix = BSFixedString_QString(&FXPickEndBaseName);
        const char* pName = BSFixedString_QString(&pChild->m_kName);
        if (_strnicmp(pName, pPrefix, BSFixedString_QLength(&FXPickEndBaseName)) == 0) {
            pChild->m_kLocal.m_Translate = *aFunctor->pTranslate;
            pChild->m_kLocal.m_Rotate = pChild->m_pkParent->m_kWorld.m_Rotate.Inverse() * *aFunctor->pRotate;
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_NiNode_ForEachChild_lambda_16f6f5d8

// @f4 0x140dd61d0  gamebryo/corelibs/nimain/NiNode.inl:64
namespace ns_NiNode_ForEachChild_lambda_6bdf3dfc {
// addr: 0x140dd61d0
// src: PC_PDB_2019 0x140dd61d0
// src: public symbol name, PC_PDB_2019 0x140dd61d0

// scene graph object carrying a collision object

// bhkUtilFunctions::RemovePhysicsSubSystemFromWorld
extern "C" void bhkUtilFunctions_RemovePhysicsSubSystemFromWorld(NiAVObject* apObject);

// BSContainer::ForEachResult
enum LocalForEachResult
{
    kStop = 0,
    kContinue = 1
};

// visitor that removes each child from the physics world and records that it did
struct Functor
{
    bool* pbResult;

    LocalForEachResult operator()(NiAVObject* apChild) const
    {
        if (apChild && apChild->m_spCollisionObject)
        {
            bhkUtilFunctions_RemovePhysicsSubSystemFromWorld(apChild);
            *pbResult = true;
        }
        return kContinue;
    }
};

struct NiNode
{
    char pad0[0x128];
    NiAVObject** m_kChildren_m_pBase;
    unsigned short m_kChildren_m_usMaxSize;
    unsigned short m_kChildren_m_usSize;

    // ForEach
    LocalForEachResult NiNode_ForEachChild_lambda_6bdf3dfc(Functor& arFunctor);
};

LocalForEachResult NiNode::NiNode_ForEachChild_lambda_6bdf3dfc(Functor& aFunctor)
{
    LocalForEachResult eResult = kContinue;
    for (unsigned int i = 0; eResult == kContinue; ++i)
    {
        if (i >= m_kChildren_m_usSize)
        {
            break;
        }
        eResult = aFunctor(m_kChildren_m_pBase[i]);
    }
    return eResult;
}
}   // namespace ns_NiNode_ForEachChild_lambda_6bdf3dfc

// @f4 0x140dd6380  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_2e089f5d {
struct Item;

struct Stack
{
    std::aligned_storage<0x20, 8>::type displayState;
    uint32_t quantity;
};

struct BGSInventoryItem
{
    Item* item;
    Stack* display;

    void Set(Item* selectedItem, uint32_t quantity)
    {
        item = selectedItem;
        if (display)
        {
            display->quantity = quantity < 1 ? 1 : quantity;
        }
    }
};

struct ContainerObject
{
    uint32_t quantity;
    Item* item;
};

struct TESContainer
{
    void* owner;
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
};

struct InventoryVisitor;
uint32_t BGSInventoryList_IsQuestObjectFunctor_operator_call(InventoryVisitor* visitor, BGSInventoryItem* selection);

struct EntryVisit
{
    BGSInventoryItem* selection;
    InventoryVisitor* visitor;

    uint32_t Visit(const ContainerObject* entry) const
    {
        uint32_t result = 1;
        if (entry)
        {
            selection->Set(entry->item, entry->quantity);
            result = BGSInventoryList_IsQuestObjectFunctor_operator_call(visitor, selection);
        }
        return result;
    }
};

uint32_t TESContainer_ForEachContainerObject_lambda_2e089f5d(const TESContainer* inventory, const EntryVisit* arFunc)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < inventory->uiNumContainerObjects; ++index)
    {
        result = arFunc->Visit(inventory->pContainerObjectsA[index]);
        if (result != 1)
        {
            index = inventory->uiNumContainerObjects;
        }
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_2e089f5d

// @f4 0x140dd6410  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_36dd7852 {
namespace BSContainer {enum ForEachResult {kStop,kContinue};}
class TESBoundObject:public TESForm {};
class MagicItem:public TESBoundObject {
public:
 // ABI view of MagicItem virtual slot113, verified against the current class vtables.
 bool IsFood()const {typedef bool(*Call)(const MagicItem*);return reinterpret_cast<Call>((*reinterpret_cast<void* const* const*>(this))[113])(this);}
};
struct BSTSmartPointerIntrusiveRefCount;
template<class T,class Policy=BSTSmartPointerIntrusiveRefCount>class BSTSmartPointer {public:T* pPtr;T* get()const{return pPtr;}T* operator->()const{return pPtr;}};
class ExtraDataList;
class BGSInventoryItem {
public:class Stack:public BSIntrusiveRefCounted {
 public:virtual ~Stack();BSTSmartPointer<Stack> spNextStack;BSTSmartPointer<ExtraDataList> spExtra;unsigned int uiCount;unsigned short usFlags;
 bool HasFlagBit(unsigned int bit)const {return ((usFlags>>bit)&1)!=0;}
 };
 TESBoundObject* pObject;BSTSmartPointer<Stack> spStackData;
};
class ContainerObject {public:unsigned int uiCount;TESBoundObject* pObject;};
class TESContainer:public BaseFormComponent {
public:ContainerObject** pContainerObjectsA;unsigned int uiNumContainerObjects;
 template<class F>BSContainer::ForEachResult ForEachContainerObject(const F&);
};
// Descriptive names for the source callback and its reference captures.
struct FindFoodObject {
 TESBoundObject*& food;
 BSContainer::ForEachResult operator()(const BGSInventoryItem& item)const {
  BSContainer::ForEachResult result=BSContainer::kContinue;
  TESBoundObject*& foodOutput=food;
  TESBoundObject* object=item.pObject;
  if(object&&object->IsMagicItem()&&static_cast<MagicItem*>(item.pObject)->IsFood()) {
   foodOutput=item.pObject;
   result=BSContainer::kStop;
  }
  return result;
 }
};
struct ContainerFoodVisitor {
 BGSInventoryItem& item;FindFoodObject functor;
 BSContainer::ForEachResult operator()(const ContainerObject* entry)const {
  BSContainer::ForEachResult result=BSContainer::kContinue;
  if(entry) {
   unsigned int count=entry->uiCount;
   BGSInventoryItem& current=item;
   current.pObject=entry->pObject;
   if(current.spStackData.pPtr)current.spStackData.pPtr->uiCount=count<1?1:count;
   result=functor(item);
  }
  return result;
 }
};
// src: PC_PDB_2019 0x140dd6410
// src: reasoned names for the food-object visitor and captures
template<>BSContainer::ForEachResult TESContainer::ForEachContainerObject<ContainerFoodVisitor>(const ContainerFoodVisitor& arFunc) {
 using namespace BSContainer;
 ForEachResult result=kContinue;
 for(unsigned int i=0;i<uiNumContainerObjects;++i) {
  result=arFunc(pContainerObjectsA[i]);
  if(result!=kContinue)i=uiNumContainerObjects;
 }
 return result;
}

}   // namespace ns_TESContainer_ForEachContainerObject_lambda_36dd7852

// @f4 0x140dd6500  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_5b78de36 {
namespace BSContainer {enum ForEachResult {kStop,kContinue};}
struct BSTSmartPointerIntrusiveRefCount;
template<class T,class Manager=BSTSmartPointerIntrusiveRefCount>class BSTSmartPointer {public:T* pPtr;};
class TESBoundObject:public TESObject {};
class BGSInventoryItem {
public:
    class Stack:public BSIntrusiveRefCounted {
    public:virtual ~Stack();BSTSmartPointer<Stack> spNextStack;BSTSmartPointer<ExtraDataList> spExtra;unsigned int uiCount;unsigned short usFlags;
    };
    TESBoundObject* pObject;
    BSTSmartPointer<Stack> spStackData;
    unsigned int SumStackCounts()const;
};
class ContainerObject {public:unsigned int uiCount;TESBoundObject* pObject;};
class TESContainer:public BaseFormComponent {
public:
    ContainerObject** pContainerObjectsA;
    unsigned int uiNumContainerObjects;
    template<class F>BSContainer::ForEachResult ForEachContainerObject(const F& arFunc);
};
enum PACKAGE_OBJECT_TYPE {NoPackageObjectType=0};
class TESPackage {
public:
    static bool FormMatchesPackageObjectType(TESForm*,PACKAGE_OBJECT_TYPE);
    static PACKAGE_OBJECT_TYPE GetObjectTypeFromForm(TESForm*);
};
class AIProcess {public:void SetItemBeingUsed(TESBoundObject*);};
struct PackageItemCountVisitor {
    TESForm* form;
    PACKAGE_OBJECT_TYPE requestedType;
    int requestedCount;
    AIProcess* process;
    PACKAGE_OBJECT_TYPE matchedType;
    int count;
    BSContainer::ForEachResult operator()(const BGSInventoryItem& item) {
        if((form && form==item.pObject) || (!form && requestedType!=NoPackageObjectType && TESPackage::FormMatchesPackageObjectType(item.pObject,requestedType))) {
            count+=item.SumStackCounts();
            if(process)process->SetItemBeingUsed(item.pObject);
            matchedType=TESPackage::GetObjectTypeFromForm(item.pObject);
        }
        return count<requestedCount?BSContainer::kContinue:BSContainer::kStop;
    }
};
struct ContainerPackageItemCountVisitor {
    BGSInventoryItem& item;
    PackageItemCountVisitor& functor;
    BSContainer::ForEachResult operator()(const ContainerObject* entry)const {
        BSContainer::ForEachResult result=BSContainer::kContinue;
        if(entry) {
            unsigned int count=entry->uiCount;
            BGSInventoryItem& current=item;
            current.pObject=entry->pObject;
            if(current.spStackData.pPtr)current.spStackData.pPtr->uiCount=count<1?1:count;
            result=functor(item);
        }
        return result;
    }
};
// src: PC_PDB_2019 0x140dd6500
// src: reasoned capture names for matching a package item request and accumulating its count
 template<>BSContainer::ForEachResult TESContainer::ForEachContainerObject<ContainerPackageItemCountVisitor>(const ContainerPackageItemCountVisitor& arFunc) {
    using namespace BSContainer;
    ForEachResult result=kContinue;
    for(unsigned int i=0;i<uiNumContainerObjects;++i) {
        result=arFunc(pContainerObjectsA[i]);
        if(result!=kContinue)i=uiNumContainerObjects;
    }
    return result;
}

}   // namespace ns_TESContainer_ForEachContainerObject_lambda_5b78de36

// @f4 0x140dd6600  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_92c00fa0 {
struct Inner {
    uint8_t field_00[0x20];
    uint32_t limit;
};

struct Target {
    void* field_00;
    Inner* inner;
};

class TESBoundObject;


struct Holder {
    Target* target;
    void* owner;
};

uint32_t GetObjectbyPackObjTypeFunctor_operator_call(void* owner, Target* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(ContainerObject* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        Target* target = holder->target;
        uint32_t count = record->i_count;
        target->field_00 = record->pObj;
        if (target->inner)
            target->inner->limit = count < 1 ? 1 : count;
        result = GetObjectbyPackObjTypeFunctor_operator_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_lambda_92c00fa0(TESContainer* list, Holder* arFunc)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->uiNumContainerObjects; ++index) {
        result = ApplyRecord(list->pContainerObjectsA[index], arFunc);
        if (result != 1)
            index = list->uiNumContainerObjects;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_92c00fa0

// @f4 0x140dd6690  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_9511011f {
// addr: 0x140dd6690
// src: PC_PDB_2019 0x140dd6690
// src: public symbol name, PC_PDB_2019 0x140dd6690

struct Stack
{
    char pad0[0x20];
    unsigned int uiCount;
};

struct BGSInventoryItem
{
    void* pObject;
    Stack* spStackData;
};

extern "C" bool BGSInventoryItem_IsEquipped_uint(const void* apItem, unsigned int auiIndex);
extern "C" unsigned int BGSInventoryItem_SumStackCounts(const BGSInventoryItem* apItem);

class TESBoundObject;
struct ContainerObject
{
    unsigned int uiCount;
    TESBoundObject* pForm;
};

enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};

struct Outer
{
    void** ppTarget;
    bool* pbFound;
    bool* pbActive;
    unsigned short* pusTotal;
};

struct Lambda
{
    BGSInventoryItem* pItem;
    Outer* pOuter;

    ForEachResult operator()(ContainerObject* apObj) const
    {
        ForEachResult eResult = kContinue;
        if (apObj)
        {
            unsigned int uiCount = apObj->uiCount;
            BGSInventoryItem* pFirst = pItem;
            pFirst->pObject = apObj->pForm;
            Stack* pStack = pFirst->spStackData;
            if (pStack)
            {
                pStack->uiCount = uiCount < 1 ? 1 : uiCount;
            }
            Outer* pO = pOuter;
            BGSInventoryItem* pCur = pItem;
            eResult = kContinue;
            if (pCur->pObject == *pO->ppTarget)
            {
                *pO->pbFound = true;
                *pO->pbActive = BGSInventoryItem_IsEquipped_uint(pCur, 0);
                *pO->pusTotal = (unsigned short)BGSInventoryItem_SumStackCounts(pCur);
                eResult = kStop;
            }
        }
        return eResult;
    }
};

struct TESContainer
{
    char pad0[8];
    ContainerObject** ppObjects;
    unsigned int uiNum;

    ForEachResult TESContainer_ForEachContainerObject_lambda_9511011f(const Lambda& arFunc);
};

ForEachResult TESContainer::TESContainer_ForEachContainerObject_lambda_9511011f(const Lambda& arFunc)
{
    ForEachResult eResult = kContinue;
    for (unsigned int i = 0; i < uiNum; ++i)
    {
        eResult = arFunc(ppObjects[i]);
        if (eResult != kContinue)
        {
            i = uiNum;
        }
    }
    return eResult;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_9511011f

// @f4 0x140dd6770  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_dc0542dd {
struct Stack
{
    uint8_t pad[0x20];
    uint32_t value;
};

class TESBoundObject;
struct BGSInventoryItem
{
    void* key;
    Stack* inner;
};

struct FindObjRefIDFunctor
{
    void* key;
    uint32_t count;
    uint8_t bFound;
};

struct Args
{
    BGSInventoryItem* ctx;
    FindObjRefIDFunctor* node;
};

struct ContainerObject
{
    uint32_t count;
    void* key;
};

void BGSInventoryItem_ForEachExtraList_FindObjRefIDFunctor(BGSInventoryItem* ctx, FindObjRefIDFunctor* node);

struct TESContainer
{
    uint8_t pad00[8];
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;

    int TESContainer_ForEachContainerObject_lambda_dc0542dd(Args* args);
};

int TESContainer::TESContainer_ForEachContainerObject_lambda_dc0542dd(Args* arFunc)
{
    int result = 1;
    for (uint32_t i = 0; i < uiNumContainerObjects; ++i)
    {
        ContainerObject* e = pContainerObjectsA[i];
        int r = 1;
        if (e)
        {
            BGSInventoryItem* ctx = arFunc->ctx;
            void* key = e->key;
            uint32_t count = e->count;
            ctx->key = key;
            if (ctx->inner)
                ctx->inner->value = count < 1 ? 1 : count;
            FindObjRefIDFunctor* node = arFunc->node;
            ctx = arFunc->ctx;
            if (ctx->key == node->key)
            {
                if (node->count != 0)
                    BGSInventoryItem_ForEachExtraList_FindObjRefIDFunctor(ctx, node);
                else
                    node->bFound = 1;
            }
            r = node->bFound == 0;
        }
        result = r;
        if (r != 1)
            i = uiNumContainerObjects;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_dc0542dd

// @f4 0x140dd6830  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_f674fdb0 {
class TESBoundObject;
struct ContainerObject
{
	uint32_t count;
	TESBoundObject* item;
};

struct Stack
{
	uint8_t unk00[0x20];
	uint32_t count;
};

struct BGSInventoryItem
{
	TESBoundObject* item;
	Stack* extra;
};

class EquipActorOutfitItemsFunctor
{
public:
	virtual ~EquipActorOutfitItemsFunctor();
	virtual uint32_t Visit(BGSInventoryItem* cursor);
};

struct ItemVisitor
{
	BGSInventoryItem* cursor;
	EquipActorOutfitItemsFunctor* functor;
};

struct TESContainer
{
	void* unk00;
	ContainerObject** pContainerObjectsA;
	uint32_t uiNumContainerObjects;
    uint32_t ForEachContainerObject(ItemVisitor* visitor);
};

// Visits every entry, stopping as soon as the functor does not ask to continue (1).
uint32_t TESContainer::ForEachContainerObject(ItemVisitor* arFunc)
{
	uint32_t result = 1;
	for (uint32_t i = 0; i < uiNumContainerObjects; ++i)
	{
		uint32_t visit = 1;
		ContainerObject* entry = pContainerObjectsA[i];
		if (entry)
		{
			uint32_t count = entry->count;
			BGSInventoryItem* cursor = arFunc->cursor;
			cursor->item = entry->item;
			if (cursor->extra)
				cursor->extra->count = count < 1 ? 1 : count;
			visit = arFunc->functor->Visit(arFunc->cursor);
		}
		result = visit;
		if (result != 1)
			i = uiNumContainerObjects;
	}
	return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_f674fdb0

// @f4 0x140dd68d0  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_f7f223bd {
struct Stack {
    uint8_t field_00[0x20];
    uint32_t limit;
};

class TESBoundObject;
struct BGSInventoryItem {
    TESBoundObject* pObject;
    Stack* spStackData;
};

struct ContainerObject {
    uint32_t i_count;
    uint32_t field_04;
    TESBoundObject* pObj;
};

struct TESContainer {
    uint64_t field_00;
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
};

struct Holder {
    BGSInventoryItem* target;
    void* owner;
};

uint32_t PutItemInReferenceFunctor_operator_call(void* owner, BGSInventoryItem* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(ContainerObject* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        BGSInventoryItem* target = holder->target;
        uint32_t count = record->i_count;
        target->pObject = record->pObj;
        if (target->spStackData)
            target->spStackData->limit = count < 1 ? 1 : count;
        result = PutItemInReferenceFunctor_operator_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_lambda_f7f223bd(TESContainer* list, Holder* arFunc)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->uiNumContainerObjects; ++index) {
        result = ApplyRecord(list->pContainerObjectsA[index], arFunc);
        if (result != 1)
            index = list->uiNumContainerObjects;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_f7f223bd

// @f4 0x140dd6960  shared/formcomponents/TESEnchantableForm.h:84
namespace ns_TESEnchantableForm_ForEachEnchantingOnForm_lambda_56ca07aa {

struct Enchantment;
class TESEnchantableForm
{
public:
    virtual void ClearEnchantment();

    Enchantment* enchantment;
};

struct EnchantmentList
{
    Enchantment** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    Enchantment** GetIterator(uint32_t index)
    {
        Enchantment** result = 0;
        if (count)
            result = entries + index;
        return result;
    }
};

struct TBO_InstanceData
{
    virtual void Delete();
    virtual void Load();
    virtual void Save();
    virtual void Reset();
    virtual void Attach();
    virtual void Detach();
    virtual void Refresh();
    virtual EnchantmentList* GetEnchantments();
};

TBO_InstanceData* ExtraDataList_GetInstanceData(ExtraDataList* extraData);
Enchantment* ExtraDataList_GetEnchantment(ExtraDataList* extraData);
void MagicItem_Preload(Enchantment* enchantment);

void TESEnchantableForm_ForEachEnchantingOnForm_lambda_56ca07aa(TESForm* apForm, ExtraDataList* apExtra, TBO_InstanceData* apData)
{
    TESEnchantableForm* enchantable = dynamic_cast<TESEnchantableForm*>(apForm);
    if (!enchantable)
        return;

    if (!apData && apExtra)
        apData = ExtraDataList_GetInstanceData(apExtra);
    if (apData)
    {
        EnchantmentList* list = apData->GetEnchantments();
        if (list)
        {
            Enchantment** entry = list->GetIterator(0);
            Enchantment** end = list->GetIterator(list->count);
            while (entry != end)
            {
                if (*entry)
                    MagicItem_Preload(*entry);
                ++entry;
            }
        }
    }

    Enchantment* enchantment = enchantable->enchantment;
    if (!enchantment && apExtra)
        enchantment = ExtraDataList_GetEnchantment(apExtra);
    if (enchantment)
        MagicItem_Preload(enchantment);
}
}   // namespace ns_TESEnchantableForm_ForEachEnchantingOnForm_lambda_56ca07aa

// @f4 0x140dd6a30  shared/formcomponents/TESEnchantableForm.h:84
namespace ns_TESEnchantableForm_ForEachEnchantingOnForm_lambda_7ec0060f {
class EnchantmentItem;
class TESEnchantableForm
{
public:
    virtual void v0();
    EnchantmentItem* pFormEnchanting;      // 0x08
};

struct ItemList
{
    void** data;        // 0x00
    uint32_t capacity;  // 0x08
    uint32_t pad0c;
    uint32_t size;      // 0x10

    void** begin() { return size == 0 ? 0 : data; }
    void** end() { return size == 0 ? 0 : data + size; }
};

class TBO_InstanceData
{
public:
    virtual void v0();
    virtual void GetKeywordData();
    virtual void DeleteKeywordData();
    virtual void CreateKeywordData();
    virtual void GetBlockBashData();
    virtual void DeleteBlockBashData();
    virtual void CreateBlockBashData();
    virtual ItemList* GetItems();
};

void MagicItem_Preload(void* item);
TBO_InstanceData* ExtraDataList_GetInstanceData(void* a);
void* ExtraDataList_GetEnchantment(void* a);


void TESEnchantableForm_ForEachEnchantingOnForm_lambda_7ec0060f(TESForm* apForm, void* apExtra, TBO_InstanceData* apData)
{
    TESEnchantableForm* ench = dynamic_cast<TESEnchantableForm*>(apForm);
    if (ench)
    {
        if (!apData && apExtra)
            apData = ExtraDataList_GetInstanceData(apExtra);
        if (apData)
        {
            ItemList* list = apData->GetItems();
            if (list)
            {
                void** it = list->begin();
                void** last = list->end();
                for (; it != last; ++it)
                {
                    if (*it)
                        MagicItem_Preload(*it);
                }
            }
        }
        void* obj = ench->pFormEnchanting;
        if (!obj && apExtra)
            obj = ExtraDataList_GetEnchantment(apExtra);
        if (obj)
            MagicItem_Preload(obj);
    }
}
}   // namespace ns_TESEnchantableForm_ForEachEnchantingOnForm_lambda_7ec0060f

// @f4 0x140dd6b00  shared/formcomponents/TESEnchantableForm.h:84
namespace ns_TESEnchantableForm_ForEachEnchantingOnForm_lambda_971a580d {
// src: PC_PDB_2019 0x140dd6b00
// TESEnchantableForm::ForEachEnchantingOnForm<lambda> (Game/AI/Actor.cpp): run a functor on every enchantment of an
// item: the ones of its instance data first, then the form's own (or the extra data's) enchantment. The lambda of
// this instance unloads each enchantment.




class MagicItem
{
public:
    void Unload(bool abClearEffects);
};

class EnchantmentItem : public MagicItem
{
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>, reduced to what is read here)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* begin() const
    {
        T* p = 0;
        if (size)
            p = static_cast<T*>(this->data);
        return p;
    }
    T* end() const
    {
        T* p = 0;
        if (size)
            p = static_cast<T*>(this->data) + size;
        return p;
    }
};

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
    virtual void* GetKeywordData() const;
    virtual void DeleteKeywordData();
    virtual void CreateKeywordData();
    virtual void* GetBlockBashData() const;
    virtual void DeleteBlockBashData();
    virtual void CreateBlockBashData();
    virtual BSTArray<EnchantmentItem*>* GetEnchantmentArray() const;

    unsigned int uiRefCount;   // 08 (BSIntrusiveRefCounted)
};

class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;
    EnchantmentItem* GetEnchantment() const;
};

class TESEnchantableForm : public BaseFormComponent
{
public:
    template <class F>
    static void ForEachEnchantingOnForm(TESForm* apForm, const ExtraDataList* apExtra, const TBO_InstanceData* apData,
        const F& arFunc);

    EnchantmentItem* pFormEnchanting;   // 08
    unsigned short eCastingType;        // 10
    unsigned short iAmountofEnchantment; // 12
};

template <class F>
void TESEnchantableForm::ForEachEnchantingOnForm(TESForm* apForm, const ExtraDataList* apExtra,
    const TBO_InstanceData* apData, const F& arFunc)
{
    TESEnchantableForm* pEnchantable = dynamic_cast<TESEnchantableForm*>(apForm);
    if (pEnchantable) {
        if (!apData && apExtra)
            apData = apExtra->GetInstanceData();
        if (apData) {
            const BSTArray<EnchantmentItem*>* pEnchantments = apData->GetEnchantmentArray();
            if (pEnchantments) {
                for (EnchantmentItem** it = pEnchantments->begin(), **itEnd = pEnchantments->end(); it != itEnd; ++it)
                    arFunc(*it);
            }
        }

        EnchantmentItem* pEnchantment = pEnchantable->pFormEnchanting;
        if (!pEnchantment && apExtra)
            pEnchantment = apExtra->GetEnchantment();
        if (pEnchantment)
            arFunc(pEnchantment);
    }
}

// The lambda of this instance (in Actor.cpp): unload every enchantment.
struct UnloadEnchantmentFunctor
{
    void operator()(EnchantmentItem* apEnchantment) const
    {
        if (apEnchantment)
            apEnchantment->Unload(true);
    }
};

template void TESEnchantableForm::ForEachEnchantingOnForm<UnloadEnchantmentFunctor>(TESForm* apForm,
    const ExtraDataList* apExtra, const TBO_InstanceData* apData, const UnloadEnchantmentFunctor& arFunc);
}   // namespace ns_TESEnchantableForm_ForEachEnchantingOnForm_lambda_971a580d

// @f4 0x140dd6be0  shared/misc/BGSInventoryEquipSlots.h:80
namespace ns_BGSInventoryEquipSlots_ForEachEquipSlotIndex_lambda_80a476fc {
extern "C" void* BGSEquipType_GetEquipSlot_uint(void* self, uint32_t index);
extern "C" void ActorEquipManager_UnequipObject(void* rcx, void* rdx, void* r8, uint32_t r9d, void* stack20, uint32_t stack28, uint8_t stack30, uint8_t stack38, uint8_t stack40, uint8_t stack48, uint64_t stack50);
extern "C" void* BSTSingletonSDMBase_pinstanceS_ActorEquipManager;


struct Cls_arg {
    void** unk00;
    void* unk08;
};

extern "C" uint32_t BGSInventoryEquipSlots_ForEachEquipSlotIndex_lambda_80a476fc(BGSInventoryEquipSlots* self, Cls_arg* arFunctor)
{
    uint32_t edi = 0;
    uint32_t ebx = 1;
    do {
        if (self->uiSlots & ebx) {
            void* rax = BGSEquipType_GetEquipSlot_uint(arFunctor->unk08, edi);
            void* rdx = *arFunctor->unk00;
            void* r8 = arFunctor->unk08;
            void* rcx = BSTSingletonSDMBase_pinstanceS_ActorEquipManager;
            ActorEquipManager_UnequipObject(rcx, rdx, r8, 1, rax, 0xffffffffU, 0, 0, 1, 0, 0);
        }
        ebx = (ebx << 1) | (ebx >> 31);
        ++edi;
    } while (edi < 3);
    return BSContainer::Continue;
}
}   // namespace ns_BGSInventoryEquipSlots_ForEachEquipSlotIndex_lambda_80a476fc

// @f4 0x140dd6c90  game/ai/AIProcess.h:1438
namespace ns_AIProcess_ForEachEquippedItem_lambda_0024e561 {
namespace BSContainer {
enum ForEachResult {
    kContinue = 0,
    kBreak = 1
};
}

typedef volatile long InterlockedLong;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount) throw();

struct BSAutoLock {
    BSAutoLock(BSSpinLock* lock) : lock(lock)
    {
        if (lock)
            BSSpinLock_Lock(lock, 0);
    }
    ~BSAutoLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            if (count - 1 == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange(reinterpret_cast<InterlockedLong*>(&lock->lockCount), 0, count);
            } else {
                _InterlockedDecrement(reinterpret_cast<InterlockedLong*>(&lock->lockCount));
            }
        }
    }
    BSSpinLock* lock;
};



struct EquippedItem {
    TESForm* info;
    uint8_t pad08[0x10];
    BGSEquipIndex equipIndex;
    uint8_t pad1c[0xc];
};

struct EquippedItemArray {
    BSTArrayHeapAllocator entries;
    BSTArrayBase entryCount;

    struct Iterator {
        EquippedItem* current;
        Iterator(EquippedItem* at) : current(at) {}
        bool operator!=(const Iterator& other) const { return current != other.current; }
        void operator++() { ++current; }
        EquippedItem* operator*() const { return current; }
    };

    Iterator begin()
    {
        return Iterator(entryCount.size == 0 ? 0 : static_cast<EquippedItem*>(entries.data));
    }
    Iterator end()
    {
        return Iterator(entryCount.size == 0 ? 0 : static_cast<EquippedItem*>(entries.data) + entryCount.size);
    }
};



struct LambdaHolder {
    Actor* actor;
};

struct Lambda {
    LambdaHolder* holder;
};

class AIProcess {
public:
    BSContainer::ForEachResult ForEachEquippedItem(unsigned char aeFormType, const Lambda& arFunctor) const throw();
};

BSSpinLock* AIProcess_GetEquippedItemArrayLock(const AIProcess* owner) throw();
EquippedItemArray* AIProcess_GetEquippedItemArray(const AIProcess* owner) throw();

extern "C" NiAVObject* Actor_GetFireNode(Actor* actor, BGSEquipIndex equipIndex) throw();

// src: PC_PDB_2019 0x140dd6c90
BSContainer::ForEachResult AIProcess::ForEachEquippedItem(unsigned char aeFormType, const Lambda& arFunctor) const throw()
{
    BSAutoLock guard(AIProcess_GetEquippedItemArrayLock(this));
    EquippedItemArray* array = AIProcess_GetEquippedItemArray(this);
    BSContainer::ForEachResult result = BSContainer::kBreak;
    if (array) {
        for (EquippedItemArray::Iterator it = array->begin(), end = array->end(); it != end; ++it) {
            EquippedItem* item = *it;
            if (item->info->cFormType == aeFormType)
                Actor_GetFireNode(arFunctor.holder->actor, item->equipIndex);
        }
    }
    return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_0024e561

// @f4 0x140dd6f10  game/ai/AIProcess.h:1438
namespace ns_AIProcess_ForEachEquippedItem_lambda_345806c1 {
// addr: 0x140d23300
// src: public symbol name, PC_PDB_2019 0x140d23300
// AIProcess::ForEachEquippedItem<lambda>(aeFormType, arFunctor): walks the equipped
// items under the equip lock and calls the functor for every item of the given form type.

namespace BSContainer {
enum ForEachResult : __int32 {
	Stop = 0x0,
	Continue = 0x1,
	SkipChildren = 0x2,
};
}

struct LocalAIProcess;

struct TESForm {
	__int64 pad0;
	__int64 pad8;
	__int64 pad10;
	unsigned __int16 pad18;
	unsigned char ucFormType;
};

struct EquippedItem {
	TESForm* pObject;
	__int64 pad8;
	__int64 pad10;
	__int64 pad18;
	__int64 pad20;
};

struct EquippedItemArray {
	EquippedItem* pData;
	unsigned int uiCapacity;
	unsigned int pad0c;
	unsigned int uiSize;
};

struct Lambda_1214fe9eccfa2beaaceb14232bf98925 {
};

struct Lambda_46c95da931c95f837b881d834a372dc9 {
	const Lambda_1214fe9eccfa2beaaceb14232bf98925* arFunctor;
};

BSSpinLock* __fastcall AIProcess_GetEquippedItemArrayLock(LocalAIProcess* thisPtr);
EquippedItemArray* __fastcall AIProcess_GetEquippedItemArray(LocalAIProcess* thisPtr);

BSContainer::ForEachResult __fastcall Actor_lambda_05b5fd17_operator_call(
	const Lambda_1214fe9eccfa2beaaceb14232bf98925* arFunctor,
	EquippedItem* arItem);

BSContainer::ForEachResult __fastcall AIProcess_ForEachEquippedItem_lambda_345806c1(
	LocalAIProcess* thisPtr,
	unsigned char aeFormType,
	const Lambda_46c95da931c95f837b881d834a372dc9& arFunctor)
{
	BSSpinLock* pLock = AIProcess_GetEquippedItemArrayLock(thisPtr);
	if (pLock) {
		pLock->Lock();
	}
	EquippedItemArray* pItems = AIProcess_GetEquippedItemArray(thisPtr);
	BSContainer::ForEachResult result;
	if (!pItems) {
		result = BSContainer::Continue;
	} else {
		result = BSContainer::Continue;
		EquippedItem* pIter = nullptr;
		if (pItems->uiSize) {
			pIter = pItems->pData;
		}
		EquippedItem* pEnd = pItems->uiSize == 0 ? nullptr : pItems->pData + pItems->uiSize;
		for (; pIter != pEnd; ++pIter) {
			if (pIter->pObject->ucFormType == aeFormType) {
				result = Actor_lambda_05b5fd17_operator_call(arFunctor.arFunctor, pIter);
			} else {
				result = BSContainer::Continue;
			}
			if (result != BSContainer::Continue) {
				break;
			}
		}
	}
	if (pLock) {
		pLock->Unlock();
	}
	return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_345806c1

// @f4 0x140dd7100  game/ai/AIProcess.h:1438
namespace ns_AIProcess_ForEachEquippedItem_lambda_407bcde5 {
// addr: 0x140dd7100
// src: public symbol name, PC_PDB_2019 0x140dd7100
// AIProcess::ForEachEquippedItem<lambda>(aeFormType, arFunctor): walks the equipped
// items under the equip lock and calls the functor for every item of the given form type.

namespace BSContainer {
enum ForEachResult : __int32 {
	Stop = 0x0,
	Continue = 0x1,
	SkipChildren = 0x2,
};
}

struct LocalAIProcess;

struct TESForm {
	__int64 pad0;
	__int64 pad8;
	__int64 pad10;
	unsigned __int16 pad18;
	unsigned char ucFormType;
};

struct EquippedItem {
	TESForm* pObject;
	__int64 pad8;
	__int64 pad10;
	__int64 pad18;
	__int64 pad20;
};

struct EquippedItemArray {
	EquippedItem* pData;
	unsigned int uiCapacity;
	unsigned int pad0c;
	unsigned int uiSize;
};

struct Lambda_1214fe9eccfa2beaaceb14232bf98925 {
};

struct Lambda_46c95da931c95f837b881d834a372dc9 {
	const Lambda_1214fe9eccfa2beaaceb14232bf98925* arFunctor;
};

BSSpinLock* __fastcall AIProcess_GetEquippedItemArrayLock(LocalAIProcess* thisPtr);
EquippedItemArray* __fastcall AIProcess_GetEquippedItemArray(LocalAIProcess* thisPtr);

BSContainer::ForEachResult __fastcall Actor_lambda_a33f43eb_operator_call(
	const Lambda_1214fe9eccfa2beaaceb14232bf98925* arFunctor,
	EquippedItem* arItem);

BSContainer::ForEachResult __fastcall AIProcess_ForEachEquippedItem_lambda_407bcde5(
	LocalAIProcess* thisPtr,
	unsigned char aeFormType,
	const Lambda_46c95da931c95f837b881d834a372dc9& arFunctor)
{
	BSSpinLock* pLock = AIProcess_GetEquippedItemArrayLock(thisPtr);
	if (pLock) {
		pLock->Lock();
	}
	EquippedItemArray* pItems = AIProcess_GetEquippedItemArray(thisPtr);
	BSContainer::ForEachResult result;
	if (!pItems) {
		result = BSContainer::Continue;
	} else {
		result = BSContainer::Continue;
		EquippedItem* pIter = nullptr;
		if (pItems->uiSize) {
			pIter = pItems->pData;
		}
		EquippedItem* pEnd = pItems->uiSize == 0 ? nullptr : pItems->pData + pItems->uiSize;
		for (; pIter != pEnd; ++pIter) {
			if (pIter->pObject->ucFormType == aeFormType) {
				result = Actor_lambda_a33f43eb_operator_call(arFunctor.arFunctor, pIter);
			} else {
				result = BSContainer::Continue;
			}
			if (result != BSContainer::Continue) {
				break;
			}
		}
	}
	if (pLock) {
		pLock->Unlock();
	}
	return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_407bcde5

// @f4 0x140dd7280  game/ai/AIProcess.h:1438
namespace ns_AIProcess_ForEachEquippedItem_lambda_55818fe8 {
// addr: 0x140d23300
// src: public symbol name, PC_PDB_2019 0x140d23300
// AIProcess::ForEachEquippedItem<lambda>(aeFormType, arFunctor): walks the equipped
// items under the equip lock and calls the functor for every item of the given form type.

namespace BSContainer {
enum ForEachResult : __int32 {
	Stop = 0x0,
	Continue = 0x1,
	SkipChildren = 0x2,
};
}

struct LocalAIProcess;

struct TESForm {
	__int64 pad0;
	__int64 pad8;
	__int64 pad10;
	unsigned __int16 pad18;
	unsigned char ucFormType;
};

struct EquippedItem {
	TESForm* pObject;
	__int64 pad8;
	__int64 pad10;
	__int64 pad18;
	__int64 pad20;
};

struct EquippedItemArray {
	EquippedItem* pData;
	unsigned int uiCapacity;
	unsigned int pad0c;
	unsigned int uiSize;
};

struct Lambda_1214fe9eccfa2beaaceb14232bf98925 {
};

struct Lambda_46c95da931c95f837b881d834a372dc9 {
	const Lambda_1214fe9eccfa2beaaceb14232bf98925* arFunctor;
};

BSSpinLock* __fastcall AIProcess_GetEquippedItemArrayLock(LocalAIProcess* thisPtr);
EquippedItemArray* __fastcall AIProcess_GetEquippedItemArray(LocalAIProcess* thisPtr);

BSContainer::ForEachResult __fastcall Actor_lambda_8f1e6343_operator_call(
	const Lambda_1214fe9eccfa2beaaceb14232bf98925* arFunctor,
	EquippedItem* arItem);

BSContainer::ForEachResult __fastcall AIProcess_ForEachEquippedItem_lambda_55818fe8(
	LocalAIProcess* thisPtr,
	unsigned char aeFormType,
	const Lambda_46c95da931c95f837b881d834a372dc9& arFunctor)
{
	BSSpinLock* pLock = AIProcess_GetEquippedItemArrayLock(thisPtr);
	if (pLock) {
		pLock->Lock();
	}
	EquippedItemArray* pItems = AIProcess_GetEquippedItemArray(thisPtr);
	BSContainer::ForEachResult result;
	if (!pItems) {
		result = BSContainer::Continue;
	} else {
		result = BSContainer::Continue;
		EquippedItem* pIter = nullptr;
		if (pItems->uiSize) {
			pIter = pItems->pData;
		}
		EquippedItem* pEnd = pItems->uiSize == 0 ? nullptr : pItems->pData + pItems->uiSize;
		for (; pIter != pEnd; ++pIter) {
			if (pIter->pObject->ucFormType == aeFormType) {
				result = Actor_lambda_8f1e6343_operator_call(arFunctor.arFunctor, pIter);
			} else {
				result = BSContainer::Continue;
			}
			if (result != BSContainer::Continue) {
				break;
			}
		}
	}
	if (pLock) {
		pLock->Unlock();
	}
	return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_55818fe8

// @f4 0x140dd7370  game/ai/AIProcess.h:1438
namespace ns_AIProcess_ForEachEquippedItem_lambda_5a7c05b1 {
struct EntryTarget {
    char field_00[0x1a];
    uint8_t kind;
};

struct ListEntry {
    EntryTarget* target;
    char field_08[0x20];
};

// A BSTArray<ListEntry> laid out as the engine's arrays are.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ListEntry* begin() const {
        return base.size == 0 ? 0 : static_cast<ListEntry*>(allocator.data);
    }
    ListEntry* end() const {
        return base.size == 0 ? 0 : static_cast<ListEntry*>(allocator.data) + base.size;
    }
};

BSSpinLock* AIProcess_GetEquippedItemArrayLock(void* container);
EntryArray* AIProcess_GetEquippedItemArray(void* container);
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* target, ListEntry* entry);

int AIProcess_ForEachEquippedItem_lambda_5a7c05b1(void* container, uint8_t aeFormType, void* const* arFunctor)
{
    BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock(container);
    if (lock) {
        BSSpinLock_Lock(lock, NULL);
    }
    EntryArray* entries = AIProcess_GetEquippedItemArray(container);
    if (entries) {
        for (ListEntry& entry : *entries) {
            if (entry.target->kind == aeFormType) {
                BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*arFunctor, &entry);
            }
        }
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        uint32_t newCount = lockCount - 1;
        if (newCount == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
            return newCount + 1;
        }
        _InterlockedDecrement((long*)&lock->lockCount);
    }
    return BSContainer::Continue;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_5a7c05b1

// @f4 0x140dd7450  game/ai/AIProcess.h:1438
namespace ns_AIProcess_ForEachEquippedItem_lambda_5ce2c1dc {
// AIProcess::ForEachEquippedItem<lambda> from Game/AI/Actor.cpp, written as a plain member taking a named functor
// (the lambda type cannot be named). src: PC_PDB_2019 0x140dd7450
// Under the equipped-items lock, calls the functor for every equipped item whose form has the given type; here the
// functor takes every equipped torch off the actor.

// src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer {
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// src: PC_PDB_2019 (BSTArray<T, BSTArrayHeapAllocator>, reduced)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T* begin() const { return size ? data : 0; }
    T* end() const { return size ? data + size : 0; }
};

// src: PC_PDB_2019 (TESForm, reduced)
class TESForm
{
public:
    void* vtable;                 // 00
    char pad08[0x12];             // 08
    unsigned char formType;       // 1a
};


struct RemoveTorchFunctor;

// src: PC_PDB_2019 (Actor, reduced)
class Actor
{
    friend struct RemoveTorchFunctor;

protected:
    void RemoveTorch(BGSEquipIndex aEquipIndex) throw();
};

// src: PC_PDB_2019 (EquippedItem)
struct EquippedItem
{
    TESForm* pObject;                  // 00 BGSObjectInstance::pObject
    TBO_InstanceData* spInstanceData;              // 08 BGSObjectInstance::spInstanceData
    const BGSEquipSlot* pEquipSlot;            // 10
    BGSEquipIndex equipIndex;          // 18
    EquippedItemData* spData;                      // 20
};

// The lambda's captures: the actor losing its torches.
struct RemoveTorchFunctor
{
    void operator()(const EquippedItem& arItem) const
    {
        pActor->RemoveTorch(arItem.equipIndex);
    }

    Actor* pActor;   // 00
};

// src: PC_PDB_2019 (AIProcess, reduced)
class AIProcess
{
public:
    BSSpinLock* AIProcess_GetEquippedItemArrayLock() const;                        // GetEquippedItemArray (its lock)
    const BSTArray<EquippedItem>* AIProcess_GetEquippedItemArray() const;      // GetEquippedItemArray

    BSContainer::ForEachResult ForEachEquippedItem(unsigned char aeFormType, const RemoveTorchFunctor& arFunctor) const;
};

BSContainer::ForEachResult AIProcess::ForEachEquippedItem(unsigned char aeFormType, const RemoveTorchFunctor& arFunctor) const
{
    BSSpinLock* pLock = AIProcess_GetEquippedItemArrayLock();
    if (pLock)
        pLock->Lock();
    const BSTArray<EquippedItem>* pItems = AIProcess_GetEquippedItemArray();
    if (pItems)
    {
        EquippedItem* pItem = !pItems->size ? 0 : (EquippedItem*)pItems->data;
        EquippedItem* pEnd = !pItems->size ? 0 : (EquippedItem*)pItems->data + pItems->size;
        for (; pItem != pEnd; ++pItem)
        {
            if (pItem->pObject->formType == aeFormType)
                arFunctor(*pItem);
        }
    }
    if (pLock)
        pLock->Unlock();
    return BSContainer::kContinue;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_5ce2c1dc

// @f4 0x140dd7530  game/ai/AIProcess.h:1438
namespace ns_AIProcess_ForEachEquippedItem_lambda_67fe10fa {
struct RecursiveSpinLock
{
    uint32_t owner;
    long depth;

    void Release()
    {
        const long previous = depth;
        if (previous - 1 == 0)
        {
            owner = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&depth, 0, previous);
        }
        else
        {
            _InterlockedDecrement(&depth);
        }
    }
};

void BSSpinLock_Lock(RecursiveSpinLock* lock, uint32_t spinCount);

struct Form
{
    const void* dispatch;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formID;
    uint16_t formDetails;
    uint8_t type;
};

struct Target;

struct FormEntry
{
    Form* form;
    unsigned char entryState[0x10];
    uint32_t flags;
    Target* target;
};

struct FormEntryArray
{
    FormEntry* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

    FormEntry* Iterator(uint32_t index)
    {
        if (!count)
        {
            return 0;
        }
        return entries + index;
    }
};

struct Object;
struct FormCollection;
struct FormRegistry;

extern FormRegistry* TaskQueueInterface_pInstance;
RecursiveSpinLock* AIProcess_GetEquippedItemArrayLock(FormCollection* collection);
FormEntryArray* AIProcess_GetEquippedItemArray(FormCollection* collection);
void TaskQueueInterface_QueueAttachTorch(FormRegistry* registry, Object* target, Form* form, uint32_t flags);

uint32_t AIProcess_ForEachEquippedItem_lambda_67fe10fa(FormCollection* collection, uint8_t aeFormType, Object* const& arFunctor)
{
    RecursiveSpinLock* lock = AIProcess_GetEquippedItemArrayLock(collection);
    if (lock)
    {
        BSSpinLock_Lock(lock, 0);
    }

    FormEntryArray* array = AIProcess_GetEquippedItemArray(collection);
    if (array)
    {
        FormEntry* entry = array->Iterator(0);
        FormEntry* end = array->Iterator(array->count);
        for (FormEntry* current = entry; current != end; ++current)
        {
            Form* form = current->form;
            if (form->type == aeFormType)
            {
                TaskQueueInterface_QueueAttachTorch(TaskQueueInterface_pInstance, arFunctor, form, current->flags);
            }
        }
    }

    if (lock)
    {
        lock->Release();
    }
    return BSContainer::Continue;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_67fe10fa

// @f4 0x140dd7620  game/ai/AIProcess.h:1438
namespace ns_AIProcess_ForEachEquippedItem_lambda_6c638dbb {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct BSAutoLock
{
	explicit BSAutoLock(BSSpinLock* lock) throw() : lock(lock) { if (lock) BSSpinLock_Lock(lock, 0); }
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

extern float appTimer_fDelta;

struct Target;
void AimModel_Update(Target* target, float value) throw();

struct EntryInfo
{
	char pad00[0x1a];
	uint8_t kind;           // 0x1a
};

struct EntryTarget
{
	char pad00[0x20];
	Target* target;   // 0x20
};

struct Entry
{
	EntryInfo* info;      // 0x00
	char pad08[0x20 - 0x08];
	EntryTarget* owner;   // 0x20
};

struct EntryList
{
	Entry* data;      // 0x00
	uint32_t capacity;          // 0x08
	uint32_t pad0c;
	uint32_t size;              // 0x10

	Entry* begin() { return size == 0 ? 0 : data; }
	Entry* end() { return size == 0 ? 0 : data + size; }
};

struct Owner;
BSSpinLock* AIProcess_GetEquippedItemArrayLock(Owner* self) throw();
EntryList* AIProcess_GetEquippedItemArray(Owner* self) throw();

int AIProcess_ForEachEquippedItem_lambda_6c638dbb(Owner* self, uint8_t aeFormType)
{
	BSAutoLock guard(AIProcess_GetEquippedItemArrayLock(self));
	EntryList* list = AIProcess_GetEquippedItemArray(self);
	if (list)
	{
		Entry* it = list->begin();
		Entry* last = list->end();
		for (; it != last; ++it)
		{
			if (it->info->kind == aeFormType)
			{
				Target* target = it->owner->target;
				if (target)
					AimModel_Update(target, appTimer_fDelta);
			}
		}
	}
	return BSContainer::Continue;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_6c638dbb

// @f4 0x140dd77d0  game/ai/AIProcess.h:1438
namespace ns_AIProcess_ForEachEquippedItem_lambda_89d643fa {
BSSpinLock* AIProcess_GetEquippedItemArrayLock(void* object);
void* AIProcess_GetEquippedItemArray(void* object);
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_6952106a(void* object, PointerPair* pair);

uint32_t AIProcess_ForEachEquippedItem_lambda_89d643fa(void* object, FlagValue aeFormType, void* arFunctor)
{
    BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock(object);
    if (lock) {
        BSSpinLock_Lock(lock, NULL);
    }
    uint32_t result;
    void* target = AIProcess_GetEquippedItemArray(object);
    if (target) {
        PointerPair pair = { &aeFormType, arFunctor };
        result = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_6952106a(target, &pair);
    } else {
        result = 1;
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_89d643fa

// @f4 0x140dd7880  game/ai/AIProcess.h:1438
namespace ns_AIProcess_ForEachEquippedItem_lambda_8c842921 {
// The interlocked intrinsics take a pointer to a volatile long.
typedef volatile long InterlockedLong;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount) throw();

struct BSAutoLock {
    BSAutoLock(BSSpinLock* lock) : lock(lock)
    {
        if (lock)
            BSSpinLock_Lock(lock, 0);
    }
    ~BSAutoLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            if (count - 1 == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((InterlockedLong*)&lock->lockCount, 0, count);
            } else {
                _InterlockedDecrement((InterlockedLong*)&lock->lockCount);
            }
        }
    }
    BSSpinLock* lock;
};

struct TypedEntryInfo {
    uint8_t unknown00[0x1a];
    uint8_t type;
};

struct TypedEntry {
    TypedEntryInfo* info;
    uint8_t unknown08[0x20];
};

struct TypedEntryArray {
    BSTArrayHeapAllocator entries;
    BSTArrayBase entryCount;

    struct Iterator {
        TypedEntry* current;
        Iterator(TypedEntry* at) : current(at) {}
        bool operator!=(const Iterator& other) const { return current != other.current; }
        void operator++() { ++current; }
        TypedEntry* operator*() const { return current; }
    };

    Iterator begin() { return Iterator(entryCount.size == 0 ? 0 : static_cast<TypedEntry*>(entries.data)); }
    Iterator end()
    {
        return Iterator(entryCount.size == 0 ? 0 : static_cast<TypedEntry*>(entries.data) + entryCount.size);
    }
};

struct TypedEntrySink {
    void** target;
};

BSSpinLock* AIProcess_GetEquippedItemArrayLock(void* owner) throw();
TypedEntryArray* AIProcess_GetEquippedItemArray(void* owner) throw();
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* target, TypedEntry* entry) throw();

// src: reasoned name (under the owner's lock, passes every entry of the given type to the sink's target)
int CollectEntriesOfType(void* owner, uint8_t aeFormType, TypedEntrySink* arFunctor)
{
    BSAutoLock guard(AIProcess_GetEquippedItemArrayLock(owner));
    TypedEntryArray* array = AIProcess_GetEquippedItemArray(owner);
    if (array) {
        for (TypedEntryArray::Iterator it = array->begin(), end = array->end(); it != end; ++it) {
            TypedEntry* entry = *it;
            if (entry->info->type == aeFormType)
                BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*arFunctor->target, entry);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_8c842921

// @f4 0x140dd7960  game/ai/AIProcess.h:1438
namespace ns_AIProcess_ForEachEquippedItem_lambda_916f0b18 {
BSSpinLock* AIProcess_GetEquippedItemArrayLock(void* object);
void* AIProcess_GetEquippedItemArray(void* object);
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_333b013a(void* object, PointerPair* pair);

uint32_t AIProcess_ForEachEquippedItem_lambda_916f0b18(void* object, FlagValue aeFormType, void* arFunctor)
{
    BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock(object);
    if (lock) {
        BSSpinLock_Lock(lock, NULL);
    }
    uint32_t result;
    void* target = AIProcess_GetEquippedItemArray(object);
    if (target) {
        PointerPair pair = { &aeFormType, arFunctor };
        result = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_333b013a(target, &pair);
    } else {
        result = 1;
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_916f0b18

// @f4 0x140dd7a10  game/ai/AIProcess.h:1438
namespace ns_AIProcess_ForEachEquippedItem_lambda_b8a506a9 {
// addr: 0x140d23300
// src: public symbol name, PC_PDB_2019 0x140d23300
// AIProcess::ForEachEquippedItem<lambda>(aeFormType, arFunctor): walks the equipped
// items under the equip lock and calls the functor for every item of the given form type.

namespace BSContainer {
enum ForEachResult : __int32 {
	Stop = 0x0,
	Continue = 0x1,
	SkipChildren = 0x2,
};
}

struct LocalAIProcess;

struct TESForm {
	__int64 pad0;
	__int64 pad8;
	__int64 pad10;
	unsigned __int16 pad18;
	unsigned char ucFormType;
};

struct EquippedItem {
	TESForm* pObject;
	__int64 pad8;
	__int64 pad10;
	__int64 pad18;
	__int64 pad20;
};

struct EquippedItemArray {
	EquippedItem* pData;
	unsigned int uiCapacity;
	unsigned int pad0c;
	unsigned int uiSize;
};

struct Lambda_1214fe9eccfa2beaaceb14232bf98925 {
};

struct Lambda_46c95da931c95f837b881d834a372dc9 {
	const Lambda_1214fe9eccfa2beaaceb14232bf98925* arFunctor;
};

BSSpinLock* __fastcall AIProcess_GetEquippedItemArrayLock(LocalAIProcess* thisPtr);
EquippedItemArray* __fastcall AIProcess_GetEquippedItemArray(LocalAIProcess* thisPtr);

BSContainer::ForEachResult __fastcall Actor_lambda_8d7d4a04_operator_call(
	const Lambda_1214fe9eccfa2beaaceb14232bf98925* arFunctor,
	EquippedItem* arItem);

BSContainer::ForEachResult __fastcall AIProcess_ForEachEquippedItem_lambda_b8a506a9(
	LocalAIProcess* thisPtr,
	unsigned char aeFormType,
	const Lambda_46c95da931c95f837b881d834a372dc9& arFunctor)
{
	BSSpinLock* pLock = AIProcess_GetEquippedItemArrayLock(thisPtr);
	if (pLock) {
		pLock->Lock();
	}
	EquippedItemArray* pItems = AIProcess_GetEquippedItemArray(thisPtr);
	BSContainer::ForEachResult result;
	if (!pItems) {
		result = BSContainer::Continue;
	} else {
		result = BSContainer::Continue;
		EquippedItem* pIter = nullptr;
		if (pItems->uiSize) {
			pIter = pItems->pData;
		}
		EquippedItem* pEnd = pItems->uiSize == 0 ? nullptr : pItems->pData + pItems->uiSize;
		for (; pIter != pEnd; ++pIter) {
			if (pIter->pObject->ucFormType == aeFormType) {
				result = Actor_lambda_8d7d4a04_operator_call(arFunctor.arFunctor, pIter);
			} else {
				result = BSContainer::Continue;
			}
			if (result != BSContainer::Continue) {
				break;
			}
		}
	}
	if (pLock) {
		pLock->Unlock();
	}
	return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_b8a506a9

// @f4 0x140dd7ce0  shared/tesforms/world/TESObjectREFR.h:1068
namespace ns_TESObjectREFR_ForEachEquippedItem_lambda_ce679d6a {
struct InventoryLists;
struct ReadWriteLock;
struct InventoryEntry;

void BSReadWriteLock_LockForRead(ReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_47a53347(InventoryLists* lists, InventoryEntry* const& entry);

struct Inventory
{
    InventoryLists& GetLists()
    {
        return *reinterpret_cast<InventoryLists*>(reinterpret_cast<uint8_t*>(this) + 0x58);
    }

    ReadWriteLock* GetLock()
    {
        return reinterpret_cast<ReadWriteLock*>(reinterpret_cast<uint8_t*>(this) + 0x78);
    }
};

struct TESObjectREFR
{
    Inventory* GetInventory()
    {
        return *reinterpret_cast<Inventory**>(reinterpret_cast<uint8_t*>(this) + 0xf8);
    }
    void ForEachEquippedItem(InventoryEntry* entry);
};

struct InventoryReadScope
{
    ReadWriteLock* lock;

    void Enter(Inventory* inventory)
    {
        lock = inventory->GetLock();
        BSReadWriteLock_LockForRead(lock);
    }

    void Leave()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

void TESObjectREFR::ForEachEquippedItem(InventoryEntry* arFunctor)
{
    Inventory* inventory = GetInventory();
    if (inventory)
    {
        InventoryEntry* entryToAdd = arFunctor;
        InventoryReadScope scope;
        scope.Enter(inventory);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_47a53347(&inventory->GetLists(), entryToAdd);
        scope.Leave();
    }
}
}   // namespace ns_TESObjectREFR_ForEachEquippedItem_lambda_ce679d6a

// @f4 0x140dd7d30  game/ai/AIProcess.h:1438
namespace ns_AIProcess_ForEachEquippedItem_lambda_d7252f00 {
// addr: 0x140d23300
// src: public symbol name, PC_PDB_2019 0x140d23300
// AIProcess::ForEachEquippedItem<lambda>(aeFormType, arFunctor): walks the equipped
// items under the equip lock and calls the functor for every item of the given form type.

namespace BSContainer {
enum ForEachResult : __int32 {
	Stop = 0x0,
	Continue = 0x1,
	SkipChildren = 0x2,
};
}

struct LocalAIProcess;

struct TESForm {
	__int64 pad0;
	__int64 pad8;
	__int64 pad10;
	unsigned __int16 pad18;
	unsigned char ucFormType;
};

struct EquippedItem {
	TESForm* pObject;
	__int64 pad8;
	__int64 pad10;
	__int64 pad18;
	__int64 pad20;
};

struct EquippedItemArray {
	EquippedItem* pData;
	unsigned int uiCapacity;
	unsigned int pad0c;
	unsigned int uiSize;
};

struct Lambda_1214fe9eccfa2beaaceb14232bf98925 {
};

struct Lambda_46c95da931c95f837b881d834a372dc9 {
	const Lambda_1214fe9eccfa2beaaceb14232bf98925* arFunctor;
};

BSSpinLock* __fastcall AIProcess_GetEquippedItemArrayLock(LocalAIProcess* thisPtr);
EquippedItemArray* __fastcall AIProcess_GetEquippedItemArray(LocalAIProcess* thisPtr);

BSContainer::ForEachResult __fastcall Actor_lambda_f6f6bef4_operator_call(
	const Lambda_1214fe9eccfa2beaaceb14232bf98925* arFunctor,
	EquippedItem* arItem);

BSContainer::ForEachResult __fastcall AIProcess_ForEachEquippedItem_lambda_d7252f00(
	LocalAIProcess* thisPtr,
	unsigned char aeFormType,
	const Lambda_46c95da931c95f837b881d834a372dc9& arFunctor)
{
	BSSpinLock* pLock = AIProcess_GetEquippedItemArrayLock(thisPtr);
	if (pLock) {
		pLock->Lock();
	}
	EquippedItemArray* pItems = AIProcess_GetEquippedItemArray(thisPtr);
	BSContainer::ForEachResult result;
	if (!pItems) {
		result = BSContainer::Continue;
	} else {
		result = BSContainer::Continue;
		EquippedItem* pIter = nullptr;
		if (pItems->uiSize) {
			pIter = pItems->pData;
		}
		EquippedItem* pEnd = pItems->uiSize == 0 ? nullptr : pItems->pData + pItems->uiSize;
		for (; pIter != pEnd; ++pIter) {
			if (pIter->pObject->ucFormType == aeFormType) {
				result = Actor_lambda_f6f6bef4_operator_call(arFunctor.arFunctor, pIter);
			} else {
				result = BSContainer::Continue;
			}
			if (result != BSContainer::Continue) {
				break;
			}
		}
	}
	if (pLock) {
		pLock->Unlock();
	}
	return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_d7252f00

// @f4 0x140dd7e20  game/ai/AIProcess.h:1438
namespace ns_AIProcess_ForEachEquippedItem_lambda_db9b5a7e {
// Holds the spin lock (if any) for its scope.
struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* lock) throw() : lock(lock)
    {
        if (lock)
            lock->Lock();
    }
    ~BSAutoLock() throw()
    {
        if (lock)
            lock->Unlock();
    }

    BSSpinLock* lock;
};

struct Target
{
    char pad00[0x1a];
    uint8_t type;                   // 0x1a
};

struct Handler
{
    void EquippedWeaponData_ReleaseSounds(int arg) throw();
};

struct Entry
{
    Target* target;       // 0x00
    char pad08[0x18];
    Handler* handler;     // 0x20
};

struct EntryArray
{
    Entry* begin() { return size == 0 ? 0 : data; }
    Entry* end() { return size == 0 ? 0 : data + size; }

    Entry* data;          // 0x00
    uint32_t capacity;              // 0x08
    uint32_t pad0c;
    uint32_t size;                  // 0x10
};

struct AIProcess
{
    BSSpinLock* AIProcess_GetEquippedItemArrayLock() throw();
    EntryArray* AIProcess_GetEquippedItemArray() throw();

    int AIProcess_ForEachEquippedItem_lambda_db9b5a7e(uint8_t type);
};

// Under the owner's lock, notifies the handler of every entry whose target has this type.
int AIProcess::AIProcess_ForEachEquippedItem_lambda_db9b5a7e(uint8_t aeFormType)
{
    BSAutoLock guard(AIProcess_GetEquippedItemArrayLock());
    EntryArray* entries = AIProcess_GetEquippedItemArray();
    if (entries)
    {
        Entry* it = entries->begin();
        Entry* last = entries->end();
        for (; it != last; ++it)
        {
            if (it->target->type == aeFormType)
                it->handler->EquippedWeaponData_ReleaseSounds(0);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_db9b5a7e

// @f4 0x140dd7f00  game/ai/AIProcess.h:1438
namespace ns_AIProcess_ForEachEquippedItem_lambda_e166874b {
BSSpinLock* AIProcess_GetEquippedItemArrayLock(void* object);
void* AIProcess_GetEquippedItemArray(void* object);
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_7207c04f(void* object, PointerPair* pair);

uint32_t AIProcess_ForEachEquippedItem_lambda_e166874b(void* object, FlagValue aeFormType, void* arFunctor)
{
    BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock(object);
    if (lock) {
        BSSpinLock_Lock(lock, NULL);
    }
    uint32_t result;
    void* target = AIProcess_GetEquippedItemArray(object);
    if (target) {
        PointerPair pair = { &aeFormType, arFunctor };
        result = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_7207c04f(target, &pair);
    } else {
        result = 1;
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_e166874b

// @f4 0x140dd80a0  game/ai/AIProcess.h:1438
namespace ns_AIProcess_ForEachEquippedItem_lambda_f3301b1a {
BSSpinLock* AIProcess_GetEquippedItemArrayLock(void* object);
void* AIProcess_GetEquippedItemArray(void* object);
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_dee7d91d(void* object, PointerPair* pair);

uint32_t AIProcess_ForEachEquippedItem_lambda_f3301b1a(void* object, FlagValue aeFormType, void* arFunctor)
{
    BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock(object);
    if (lock) {
        BSSpinLock_Lock(lock, NULL);
    }
    uint32_t result;
    void* target = AIProcess_GetEquippedItemArray(object);
    if (target) {
        PointerPair pair = { &aeFormType, arFunctor };
        result = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_dee7d91d(target, &pair);
    } else {
        result = 1;
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_f3301b1a

// @f4 0x140dd8150  game/ai/AIProcess.h:1438
namespace ns_AIProcess_ForEachEquippedItem_lambda_f6a63d52 {
BSSpinLock* AIProcess_GetEquippedItemArrayLock(void* object);
void* AIProcess_GetEquippedItemArray(void* object);
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_1bb1f159(void* object, PointerPair* pair);

uint32_t AIProcess_ForEachEquippedItem_lambda_f6a63d52(void* object, FlagValue aeFormType, void* arFunctor)
{
    BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock(object);
    if (lock) {
        BSSpinLock_Lock(lock, NULL);
    }
    uint32_t result;
    void* target = AIProcess_GetEquippedItemArray(object);
    if (target) {
        PointerPair pair = { &aeFormType, arFunctor };
        result = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_1bb1f159(target, &pair);
    } else {
        result = 1;
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_f6a63d52

// @f4 0x140dd83e0  shared/tesforms/world/TESObjectREFR.h:1058
namespace ns_TESObjectREFR_ForEachEquippedItem_ActorUtils_ArmorRatingVisitor {
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }


void BSReadWriteLock_LockForRead(BSReadWriteLock* lock) throw();
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock) throw();

struct ReadLockGuard {
    BSReadWriteLock* lock;
    ReadLockGuard(BSReadWriteLock* target) : lock(target) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

struct Entry {
    void* first;
    void* second;
};

struct BGSInventoryList {
    uint8_t unk00[0x58];
    Entry* DataA_pBuffer;
    uint32_t DataA_iAllocSize;
    uint32_t pad64;
    uint32_t DataA_iSize;
    uint8_t unk6C[0xc];
    BSReadWriteLock RWLock;

    inline Entry* Begin() { return !DataA_iSize ? 0 : DataA_pBuffer; }
    inline Entry* End() { return !DataA_iSize ? 0 : DataA_pBuffer + DataA_iSize; }
};

struct EntryOwner {
    uint8_t unk00[0xf8];
    BGSInventoryList* list;
};

struct EntryVisitor;

bool BGSInventoryItem_IsEquipped_uint(Entry* entry, void* filter) throw();
uint32_t ActorUtils_ArmorRatingVisitorBase_operator_call(EntryVisitor* visitor, Entry* entry, uint32_t index) throw();

class TESObjectREFR
{
public:
    uint8_t pad00[0xf8];
    BGSInventoryList* pInventoryList;

    template <class F> void ForEachEquippedItem(F& arFunctor) const;
};

namespace ActorUtils
{
    class ArmorRatingVisitorBase
    {
    public:
        uint8_t pad00[0x20];
    };

    class ArmorRatingVisitor : public ArmorRatingVisitorBase
    {
    public:
        uint8_t FoundArmorA[0x20];
    };
}

// src: PC_PDB_2019 0x140dd83e0
template <class F> void TESObjectREFR::ForEachEquippedItem(F& arFunctor) const
{
    BGSInventoryList* list = pInventoryList;
    if (!list)
        return;
    ReadLockGuard guard(&list->RWLock);
    struct { Entry* p; } it;
    it.p = list->Begin();
    Entry* end = list->End();
    for (; it.p != end; ++it.p) {
        if (BGSInventoryItem_IsEquipped_uint(it.p, 0)) {
            if (ActorUtils_ArmorRatingVisitorBase_operator_call((EntryVisitor*)&arFunctor, it.p, (uint32_t)-1) != 1)
                break;
        }
    }
}

template void TESObjectREFR::ForEachEquippedItem<ActorUtils::ArmorRatingVisitor>(ActorUtils::ArmorRatingVisitor&) const;
}   // namespace ns_TESObjectREFR_ForEachEquippedItem_ActorUtils_ArmorRatingVisitor

// @f4 0x140dd8490  shared/tesforms/world/TESObjectREFR.h:1058
namespace ns_TESObjectREFR_ForEachEquippedItem_CalcEquippedWeightFunctor {
// Read lock taken around the walk.  src: reasoned (lock/unlock pair on +0x78)
struct EntryLock {
    uint32_t words[2];
};

void BSReadWriteLock_LockForRead(EntryLock* lock) throw();
void BSReadWriteLock_UnlockRead(EntryLock* lock) throw();

struct ReadLockGuard {
    EntryLock* lock;
    ReadLockGuard(EntryLock* target) : lock(target) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

// 16-byte entry.  src: reasoned layout
struct LocalEntry {
    void* first;
    void* second;
};

// Entry list: array data at +0x58, count at +0x68, lock at +0x78.  src: reasoned layout
struct EntryList {
    uint8_t unk00[0x58];
    LocalEntry* entries;
    uint32_t capacity;
    uint32_t pad64;
    uint32_t count;
    uint8_t unk6C[0xc];
    EntryLock lock;

    inline LocalEntry* Begin() { return !count ? 0 : entries; }
    inline LocalEntry* End() { return !count ? 0 : entries + count; }
};

struct EntryOwner {
    uint8_t unk00[0xf8];
    EntryList* list;
};

struct EntryVisitor;

bool BGSInventoryItem_IsEquipped_uint(LocalEntry* entry, void* filter) throw();
uint32_t CalcEquippedWeightFunctor_operator_call(EntryVisitor* visitor, LocalEntry* entry) throw();

// src: reasoned name (under the list's read lock, passes every accepted entry to the visitor until it stops)
void EntryOwner_VisitEntries(EntryOwner* owner, EntryVisitor* arFunctor)
{
    EntryList* list = owner->list;
    if (!list)
        return;
    ReadLockGuard guard(&list->lock);
    struct { LocalEntry* p; } it;
    it.p = list->Begin();
    LocalEntry* end = list->End();
    for (; it.p != end; ++it.p) {
        if (BGSInventoryItem_IsEquipped_uint(it.p, 0)) {
            if (CalcEquippedWeightFunctor_operator_call(arFunctor, it.p) != 1)
                break;
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachEquippedItem_CalcEquippedWeightFunctor

// @f4 0x140dd8540  shared/tesforms/world/TESObjectREFR.h:1058
namespace ns_TESObjectREFR_ForEachEquippedItem_GetClothingValueVisitor {
// Read lock taken around the walk.  src: reasoned (lock/unlock pair on +0x78)
struct EntryLock {
    uint32_t words[2];
};

void BSReadWriteLock_LockForRead(EntryLock* lock) throw();
void BSReadWriteLock_UnlockRead(EntryLock* lock) throw();

struct ReadLockGuard {
    EntryLock* lock;
    ReadLockGuard(EntryLock* target) : lock(target) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

// 16-byte entry.  src: reasoned layout
struct LocalEntry {
    void* first;
    void* second;
};

// Entry list: array data at +0x58, count at +0x68, lock at +0x78.  src: reasoned layout
struct EntryList {
    uint8_t unk00[0x58];
    LocalEntry* entries;
    uint32_t capacity;
    uint32_t pad64;
    uint32_t count;
    uint8_t unk6C[0xc];
    EntryLock lock;

    inline LocalEntry* Begin() { return !count ? 0 : entries; }
    inline LocalEntry* End() { return !count ? 0 : entries + count; }
};

struct EntryOwner {
    uint8_t unk00[0xf8];
    EntryList* list;
};

struct EntryVisitor;

bool BGSInventoryItem_IsEquipped_uint(LocalEntry* entry, void* filter) throw();
uint32_t GetClothingValueVisitor_operator_call(EntryVisitor* visitor, LocalEntry* entry) throw();

// src: reasoned name (under the list's read lock, passes every accepted entry to the visitor until it stops)
void EntryOwner_VisitEntries(EntryOwner* owner, EntryVisitor* arFunctor)
{
    EntryList* list = owner->list;
    if (!list)
        return;
    ReadLockGuard guard(&list->lock);
    struct { LocalEntry* p; } it;
    it.p = list->Begin();
    LocalEntry* end = list->End();
    for (; it.p != end; ++it.p) {
        if (BGSInventoryItem_IsEquipped_uint(it.p, 0)) {
            if (GetClothingValueVisitor_operator_call(arFunctor, it.p) != 1)
                break;
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachEquippedItem_GetClothingValueVisitor

// @f4 0x140dd85f0  game/ai/AIProcess.h:1452
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_05b5fd17 {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_lambda_345806c1(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_lambda_05b5fd17(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_lambda_345806c1(process, 0x2b, &slot);
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_05b5fd17

// @f4 0x140dd8610  game/ai/AIProcess.h:1452
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_18c83139 {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_lambda_b991f485(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_lambda_18c83139(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_lambda_b991f485(process, 0x2b, &slot);
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_18c83139

// @f4 0x140dd8630  game/ai/AIProcess.h:1452
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_lambda_ea6aa37b(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_lambda_227351bf(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_lambda_ea6aa37b(process, 0x2b, &slot);
}

// @f4 0x140dd8650  game/ai/AIProcess.h:1452
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_25d22f8b {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_lambda_085c1c85(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_lambda_25d22f8b(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_lambda_085c1c85(process, 0x2b, &slot);
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_25d22f8b

// @f4 0x140dd8670  game/ai/AIProcess.h:1452
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_lambda_bc7914cb(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_lambda_27e767d5(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_lambda_bc7914cb(process, 0x2b, &slot);
}

// @f4 0x140dd8690  game/ai/AIProcess.h:1452
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_299ca26b {
// Stand-in (Q5 flagged until include/ has the class).
class AIProcess {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
public:
    int ForEachEquippedWeapon(void* arFunctor);
};

extern void* AIProcess_GetEquippedItemArrayLock(void*);
extern void BSSpinLock_Lock(void*, int);
extern void* AIProcess_GetEquippedItemArray(void*);
extern int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_333b013a(void*, void**);

int AIProcess::ForEachEquippedWeapon(void* arFunctor)
{
    void* q = arFunctor;
    char c = '+';
    AIProcess* obj = (AIProcess*)AIProcess_GetEquippedItemArrayLock(this);
    if (obj) {
        BSSpinLock_Lock(obj, 0);
    }
    int res;
    void* t = AIProcess_GetEquippedItemArray(this);
    if (t) {
        void* pr[2] = { &c, &q };
        res = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_333b013a(t, pr);
    } else {
        res = 1;
    }
    if (obj) {
        long old = obj->refc;
        long nw = old - 1;
        if (nw == 0) {
            obj->f00 = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&obj->refc, 0, old);
        } else {
            _InterlockedDecrement(&obj->refc);
        }
    }
    return res;
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_299ca26b

// @f4 0x140dd8730  game/ai/AIProcess.h:1452
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_2bf67c7c {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_lambda_fd48fa0c(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_lambda_2bf67c7c(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_lambda_fd48fa0c(process, 0x2b, &slot);
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_2bf67c7c

// @f4 0x140dd8750  game/ai/AIProcess.h:1452
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_377511b3 {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_lambda_6c638dbb(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_lambda_377511b3(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_lambda_6c638dbb(process, 0x2b, &slot);
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_377511b3

// @f4 0x140dd8770  game/ai/AIProcess.h:1452
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_3c1d99f4 {
// Stand-in (Q5 flagged until include/ has the class).
class AIProcess {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
public:
    int ForEachEquippedWeapon(void* arFunctor);
};

extern void* AIProcess_GetEquippedItemArrayLock(void*);
extern void BSSpinLock_Lock(void*, int);
extern void* AIProcess_GetEquippedItemArray(void*);
extern int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_1bb1f159(void*, void**);

int AIProcess::ForEachEquippedWeapon(void* arFunctor)
{
    void* q = arFunctor;
    char c = '+';
    AIProcess* obj = (AIProcess*)AIProcess_GetEquippedItemArrayLock(this);
    if (obj) {
        BSSpinLock_Lock(obj, 0);
    }
    int res;
    void* t = AIProcess_GetEquippedItemArray(this);
    if (t) {
        void* pr[2] = { &c, &q };
        res = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_1bb1f159(t, pr);
    } else {
        res = 1;
    }
    if (obj) {
        long old = obj->refc;
        long nw = old - 1;
        if (nw == 0) {
            obj->f00 = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&obj->refc, 0, old);
        } else {
            _InterlockedDecrement(&obj->refc);
        }
    }
    return res;
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_3c1d99f4

// @f4 0x140dd8810  game/ai/AIProcess.h:1452
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_lambda_8c842921(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_lambda_41e2e89f(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_lambda_8c842921(process, 0x2b, &slot);
}

// @f4 0x140dd8830  game/ai/AIProcess.h:1452
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_5f10216f {
// Stand-in (Q5 flagged until include/ has the class).
class AIProcess {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
public:
    int ForEachEquippedWeapon(void* arFunctor);
};

extern void* AIProcess_GetEquippedItemArrayLock(void*);
extern void BSSpinLock_Lock(void*, int);
extern void* AIProcess_GetEquippedItemArray(void*);
extern int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_7207c04f(void*, void**);

int AIProcess::ForEachEquippedWeapon(void* arFunctor)
{
    void* q = arFunctor;
    char c = '+';
    AIProcess* obj = (AIProcess*)AIProcess_GetEquippedItemArrayLock(this);
    if (obj) {
        BSSpinLock_Lock(obj, 0);
    }
    int res;
    void* t = AIProcess_GetEquippedItemArray(this);
    if (t) {
        void* pr[2] = { &c, &q };
        res = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_7207c04f(t, pr);
    } else {
        res = 1;
    }
    if (obj) {
        long old = obj->refc;
        long nw = old - 1;
        if (nw == 0) {
            obj->f00 = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&obj->refc, 0, old);
        } else {
            _InterlockedDecrement(&obj->refc);
        }
    }
    return res;
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_5f10216f

// @f4 0x140dd88d0  game/ai/AIProcess.h:1452
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_lambda_78a1ec2e(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_lambda_620db403(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_lambda_78a1ec2e(process, 0x2b, &slot);
}

// @f4 0x140dd88f0  game/ai/AIProcess.h:1452
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_74ec4ce6 {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_lambda_db9b5a7e(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_lambda_74ec4ce6(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_lambda_db9b5a7e(process, 0x2b, &slot);
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_74ec4ce6

// @f4 0x140dd8910  game/ai/AIProcess.h:1452
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_765c7404 {
// Stand-in (Q5 flagged until include/ has the class).
class AIProcess {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
public:
    int ForEachEquippedWeapon(void* arFunctor);
};

extern void* AIProcess_GetEquippedItemArrayLock(void*);
extern void BSSpinLock_Lock(void*, int);
extern void* AIProcess_GetEquippedItemArray(void*);
extern int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_6952106a(void*, void**);

int AIProcess::ForEachEquippedWeapon(void* arFunctor)
{
    void* q = arFunctor;
    char c = '+';
    AIProcess* obj = (AIProcess*)AIProcess_GetEquippedItemArrayLock(this);
    if (obj) {
        BSSpinLock_Lock(obj, 0);
    }
    int res;
    void* t = AIProcess_GetEquippedItemArray(this);
    if (t) {
        void* pr[2] = { &c, &q };
        res = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_6952106a(t, pr);
    } else {
        res = 1;
    }
    if (obj) {
        long old = obj->refc;
        long nw = old - 1;
        if (nw == 0) {
            obj->f00 = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&obj->refc, 0, old);
        } else {
            _InterlockedDecrement(&obj->refc);
        }
    }
    return res;
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_765c7404

// @f4 0x140dd89b0  game/ai/AIProcess.h:1452
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_777d0212 {
void AIProcess_ForEachEquippedItem_lambda_04f11981(void* owner, uint8_t eventType, void** eventData);

void AIProcess_ForEachEquippedWeapon_lambda_777d0212(void* owner, void* eventData)
{
    void* data = eventData;
    AIProcess_ForEachEquippedItem_lambda_04f11981(owner, 0x2b, &data);
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_777d0212

// @f4 0x140dd89d0  game/ai/AIProcess.h:1452
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_8c509d59 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount) throw();

// Holds a spin lock (when there is one) for the scope; the release clears the owner on the last level.
struct OptionalSpinLockGuard
{
    explicit OptionalSpinLockGuard(BSSpinLock* l) : lock(l)
    {
        if (lock)
            BSSpinLock_Lock(lock, 0);
    }
    ~OptionalSpinLockGuard()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = remaining;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct EntryOwner;
struct EntryContainer;
struct EntryKey;

// Match criteria handed to the container's visit.
struct EntryMatcher
{
    const uint8_t* type;
    EntryKey* const* key;
};

BSSpinLock* AIProcess_GetEquippedItemArrayLock(EntryOwner* owner) throw();
EntryContainer* AIProcess_GetEquippedItemArray(EntryOwner* owner) throw();
uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_dee7d91d(EntryContainer* container, EntryMatcher* matcher) throw();

// Under the owner's lock, visits its entries with type 0x2b and the given key; 1 when there are none.
uint32_t AIProcess_ForEachEquippedWeapon_lambda_8c509d59(EntryOwner* owner, EntryKey* key)
{
    EntryKey* target = key;
    uint8_t type = 0x2b;
    OptionalSpinLockGuard guard(AIProcess_GetEquippedItemArrayLock(owner));
    EntryContainer* container = AIProcess_GetEquippedItemArray(owner);
    uint32_t result;
    if (container)
    {
        EntryMatcher matcher = { &type, &target };
        result = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_dee7d91d(container, &matcher);
    }
    else
    {
        result = 1;
    }
    return result;
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_8c509d59

// @f4 0x140dd8a70  game/ai/AIProcess.h:1452
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_8d7d4a04 {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_lambda_b8a506a9(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_lambda_8d7d4a04(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_lambda_b8a506a9(process, 0x2b, &slot);
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_8d7d4a04

// @f4 0x140dd8a90  game/ai/AIProcess.h:1452
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_8f1e6343 {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_lambda_55818fe8(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_lambda_8f1e6343(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_lambda_55818fe8(process, 0x2b, &slot);
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_8f1e6343

// @f4 0x140dd8ab0  game/ai/AIProcess.h:1452
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_lambda_0024e561(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_lambda_95afeccb(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_lambda_0024e561(process, 0x2b, &slot);
}

// @f4 0x140dd8ad0  game/ai/AIProcess.h:1452
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_a33f43eb {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_lambda_407bcde5(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_lambda_a33f43eb(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_lambda_407bcde5(process, 0x2b, &slot);
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_a33f43eb

// @f4 0x140dd8af0  game/ai/AIProcess.h:1452
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_f19ded63 {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_lambda_3560a192(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_lambda_f19ded63(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_lambda_3560a192(process, 0x2b, &slot);
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_f19ded63

// @f4 0x140dd8b10  game/ai/AIProcess.h:1452
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_f6f6bef4 {
// Typed setter: forwards the value by address under key 0x2B.

struct AIProcess
{
	void* AIProcess_ForEachEquippedItem_lambda_d7252f00(uint8_t a_key, const void* a_value);
	void* AIProcess_ForEachEquippedWeapon_lambda_f6f6bef4(void* a_value);
};

void* AIProcess::AIProcess_ForEachEquippedWeapon_lambda_f6f6bef4(void* a_value)
{
	void* value = a_value;
	return AIProcess_ForEachEquippedItem_lambda_d7252f00(0x2B, &value);
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_f6f6bef4

// @f4 0x140dd8b30  shared/misc/BGSInventoryItem.h:274
namespace ns_BGSInventoryItem_ForEachExtraList_FindObjRefIDFunctor {

template <unsigned A, unsigned B>
class BSUntypedPointerHandle
{
public:
    uint32_t bits;
};


class ExtraDataList
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetOriginalReferenceHandle() const throw();
};

struct NiRefObject
{
    virtual void v0();
    virtual void DeleteThis();
    volatile long count;              // 0x08
};

struct LocalTESObjectREFR
{
    char pad00[0x14];
    uint32_t formID;                  // 0x14
    char pad18[8];
    NiRefObject handleRefObject;   // 0x20
};

struct SmartPtr
{
    LocalTESObjectREFR* ptr;
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;
void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const uint32_t* handle, SmartPtr* out) throw();

struct Stack
{
    char pad00[0x10];
    Stack* next;         // 0x10
    ExtraDataList* list;              // 0x18
};


struct BGSInventoryItem
{
    char pad00[8];
    Stack* spStackData;         // 0x08

    int BGSInventoryItem_ForEachExtraList_FindObjRefIDFunctor(FindObjRefIDFunctor* query);
};

int BGSInventoryItem::BGSInventoryItem_ForEachExtraList_FindObjRefIDFunctor(FindObjRefIDFunctor* arFunctor)
{
    int result = 1;
    Stack* node = spStackData;
    do
    {
        if (!node)
            break;
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > handle = node->list->GetOriginalReferenceHandle();
        if (handle.bits != BSUntypedPointerHandle_21_5_hNull)
        {
            SmartPtr sp;
            sp.ptr = 0;
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&handle.bits, &sp);
            LocalTESObjectREFR* refr = sp.ptr;
            if (refr)
            {
                if (refr->formID == arFunctor->iID)
                    arFunctor->bFound = 1;
                NiRefObject* o = &refr->handleRefObject;
                if (((_InterlockedExchangeAdd(&o->count, -1) - 1) & 0x3ff) == 0)
                    o->DeleteThis();
            }
        }
        node = node->next;
        result = arFunctor->bFound == 0;
    } while (result == 1);
    return result;
}
}   // namespace ns_BGSInventoryItem_ForEachExtraList_FindObjRefIDFunctor

// @f4 0x140dd8be0  shared/fileio/TESDataHandler.h:384
namespace ns_TESDataHandler_ForEachFormOfType_FindNPCActorInFactionFunctor {
struct Form;
struct ReferenceVisitor;

uint32_t FindNPCActorInFactionFunctor_operator_call(ReferenceVisitor* visitor, Form* entry);

struct FormArray
{
    Form** entries;
    size_t capacity;
    uint32_t count;

    Form** GetIterator(uint32_t index) const
    {
        Form** iterator = 0;
        if (count)
        {
            iterator = entries + index;
        }
        return iterator;
    }
};

struct TESDataHandler
{
    uint8_t cellState[0x68];
    FormArray lists[1];
    void ForEachFormOfType(int32_t category, ReferenceVisitor* visitor) const;
};

void TESDataHandler::ForEachFormOfType(int32_t aeType, ReferenceVisitor* arFunc) const
{
    const FormArray& list = lists[aeType];
    Form** current = list.GetIterator(0);
    Form** end = list.GetIterator(list.count);
    while (current != end)
    {
        Form* entry = *current;
        if (entry && FindNPCActorInFactionFunctor_operator_call(arFunc, entry) == 0)
        {
            break;
        }
        ++current;
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_FindNPCActorInFactionFunctor

// @f4 0x140dd8c50  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_90a2a01d {

class TESForm
{
public:
	char pad000[0x16c];
	unsigned int uiFlags;
	bool IsExcluded() const { return ((uiFlags >> 1) & 1) != 0; }
	int iTypeValue;
};

class Actor
{
public:
	virtual void V00();
	virtual void Visit(TESForm* apForm);
};

class VisitorOwner
{
public:
	char pad00[0x58];
	Actor Visitor;
};

template <class T> struct BSTArray
{
	typedef T* iterator;
	iterator begin() { return !size ? 0 : data; }
	iterator end() { return !size ? 0 : data + size; }

	T* data;
	unsigned int capacity;
	unsigned int pad0c;
	unsigned int size;
};

// The lambda from Actor.cpp: visits each form whose value matches the wanted one (10 matches all) unless flagged.
struct ActorFormLambda
{
	void operator()(TESForm* apForm) const
	{
		if (apForm && (*piWanted == 10 || apForm->iTypeValue == *piWanted) && !apForm->IsExcluded())
			(*ppOwner)->Visitor.Visit(apForm);
	}

	const int* piWanted;
	VisitorOwner** ppOwner;
};

class TESDataHandler
{
public:
	template <class F> void ForEachFormOfType(ENUM_FORM_ID aeType, const F& arFunc)
	{
		for (auto& pForm : pFormArrayA[aeType])
			arFunc(pForm);
	}

	char pad00[0x68];
	BSTArray<TESForm*> pFormArrayA[159];
};

// src: PC_PDB_2019 0x140dd8c50 (Game/AI/Actor.cpp)
template void TESDataHandler::ForEachFormOfType<ActorFormLambda>(ENUM_FORM_ID aeType, const ActorFormLambda& arFunc);
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_90a2a01d

// @f4 0x140dd8cf0  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_a1e9fbd1 {
struct Item {
    uint8_t field_000[0x16c];
    uint32_t flags;
    uint32_t kind;
};

struct ItemList {
    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct TESDataHandler {
    uint64_t mLock;
    uint64_t pSinksA_pBuffer;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t field_40;
    uint64_t field_48;
    uint64_t field_50;
    uint64_t field_58;
    uint64_t pObjectList;
    ItemList lists[1];
};

struct Query {
    const int* wanted;
    void* target;
};

int Actor_lambda_e91425d5_operator_call(void* target, Item* item);

// Walks one list and stops at the first matching item the target rejects.
void TESDataHandler_ForEachFormOfType_lambda_a1e9fbd1(TESDataHandler* owner, int aeType, Query* arFunc) {
    for (Item* item : owner->lists[aeType]) {
        if (item) {
            int kind = *arFunc->wanted;
            if (kind == 10 || item->kind == kind) {
                bool disabled = ((item->flags >> 1) & 1) != 0;
                if (!disabled) {
                    if (Actor_lambda_e91425d5_operator_call(arFunc->target, item) == 0)
                        break;
                }
            }
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_a1e9fbd1

// @f4 0x140dd8d90  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_f5c7c855 {
// BSTScatterTableBase_ForEachImpl_lambda_f5c7c855: hands every entry of a scatter table (a 32-bit key and a reference handle) to the visitor
// (Actor_lambda_f5c7c855_operator_call), stopping early when it answers anything but 1 (go on). The handle goes by value, so the call gets
// a copy. The table, its iterator and the handle are private stand-ins in own words (BSTScatterTable in CommonLibF4
// BSTHashMap.h, the handle after CommonLibF4 BSPointerHandle.h) until include/ has them.

// A reference handle, copied through its copy constructor.
class ReferenceHandle
{
public:
    ReferenceHandle(const ReferenceHandle& other) : _handle(other._handle) {}

    uint32_t _handle;
};

// True while an iterator is inside the entry array on an unused entry.
template <class Entry>
inline bool IsEmptySlot(const Entry* entry, const Entry* end)
{
    return entry < end && entry->next == 0;
}

class EntryVisitor
{
public:
    uint32_t Actor_lambda_f5c7c855_operator_call(uint32_t key, ReferenceHandle value) const;
};

class ScatterTable
{
public:
    struct Entry
    {
        uint32_t key;
        ReferenceHandle value;
        Entry* next;
    };

    struct Iterator
    {
        Iterator& operator++()
        {
            do
                ++entry;
            while (entry < last && !entry->next);
            return *this;
        }

        Entry* entry;
        Entry* last;
    };

    Iterator begin() const
    {
        Iterator it = { 0, 0 };
        if (entries)
        {
            it.entry = entries;
            it.last = entries + capacity;
            while (IsEmptySlot(it.entry, it.last))
                ++it.entry;
        }
        return it;
    }

    Iterator end() const
    {
        Iterator it = { 0, 0 };
        if (entries)
        {
            it.entry = entries + capacity;
            it.last = entries + capacity;
        }
        return it;
    }

    void BSTScatterTableBase_ForEachImpl_lambda_f5c7c855(const EntryVisitor& visitor) const;

    uint8_t unknown000[0x4];
    uint32_t capacity;
    uint8_t unknown008[0x18];
    Entry* entries;
};

void ScatterTable::BSTScatterTableBase_ForEachImpl_lambda_f5c7c855(const EntryVisitor& aFunctor) const
{
    Iterator it = begin();
    Iterator last = end();
    uint32_t result = 1;
    for (; it.entry != last.entry && result == 1; ++it)
        result = aFunctor.Actor_lambda_f5c7c855_operator_call(it.entry->key, it.entry->value);
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_f5c7c855

// @f4 0x140dd8e40  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_DamageImpactData {
extern "C" uint32_t ProcessDamageImpactsVisitor_operator_call(void* visitor, uint64_t key, uint64_t val);

struct Entry {
    uint64_t key;
    uint64_t val;
    Entry* next;
};

struct Iter {
    Entry* cur;
    Entry* end;

    Iter(Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry* entries;

    Iter Begin() const {
        return Iter(entries, cap);
    }

    Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied key/value hash-table entries until visitor returns 0.
// src: reasoned name
void TraverseEntries(Table* table, void* aFunctor) {
    Iter it = table->Begin();
    Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = ProcessDamageImpactsVisitor_operator_call(aFunctor, it.cur->key, it.cur->val);
        it.Advance();
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_DamageImpactData

// @f4 0x140dd8f50  shared/tesforms/world/TESObjectREFR.h:709
namespace ns_TESObjectREFR_ForEachInteraction_lambda_21e7ff94 {
void* TESObjectREFR_GetInteractionExtra(void* self);
void ExtraInteraction_ForEach_lambda_21e7ff94(void* object, void* argument);

void TESObjectREFR_ForEachInteraction_lambda_21e7ff94(void* self, void* aFunc)
{
    void* object = TESObjectREFR_GetInteractionExtra(self);
    if (object)
        ExtraInteraction_ForEach_lambda_21e7ff94(object, aFunc);
}
}   // namespace ns_TESObjectREFR_ForEachInteraction_lambda_21e7ff94

// @f4 0x140dd8f80  shared/tesforms/world/TESObjectREFR.h:709
namespace ns_TESObjectREFR_ForEachInteraction_lambda_8fcb0e5b {
void* TESObjectREFR_GetInteractionExtra(void* self);
void ExtraInteraction_ForEach_lambda_8fcb0e5b(void* target, void* arg);

void TESObjectREFR_ForEachInteraction_lambda_8fcb0e5b(void* self, void* aFunc)
{
    void* target = TESObjectREFR_GetInteractionExtra(self);
    if (target)
        ExtraInteraction_ForEach_lambda_8fcb0e5b(target, aFunc);
}
}   // namespace ns_TESObjectREFR_ForEachInteraction_lambda_8fcb0e5b

// @f4 0x140dd9570  shared/formcomponents/BGSKeywordForm.h:81
#pragma push_macro("LocalBGSListForm")
#pragma push_macro("LocalTESForm")
namespace ns_BGSKeywordForm_ForEachKeyword_lambda_3c5f421d {
// addr: 0x140dd9570
// src: reasoned, PC_PDB_2019 0x140dd9570
// BGSKeywordForm::ForEachKeyword with the race keyword list lambda: records whether a keyword of the form is in
// the list, stops at the first hit, then also checks the default keyword.

#define LocalBGSListForm BGSListForm
#define LocalTESForm TESForm

class LocalTESForm;


class BGSListForm
{
public:
    int GetItemIndex(const LocalTESForm* apForm) const;
};

struct TESFaction
{
    uint8_t pad[0xc8];
    BGSListForm* VendorData_pVendorSellBuyList;
};

struct Actor
{
    uint8_t pad[0x330];
    TESFaction* pRace;

    BGSListForm* GetList() const { return pRace->VendorData_pVendorSellBuyList; }
};

struct KeywordFunc
{
    bool* pResult;
    Actor* pActor;

    int operator()(const BGSKeyword* apKeyword) const
    {
        *pResult = apKeyword && pActor->GetList()->GetItemIndex((const LocalTESForm*)apKeyword) >= 0;
        return *pResult ? 0 : 1;
    }
};

class BGSKeywordForm
{
public:
    virtual ~BGSKeywordForm();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk28();
    virtual void Unk30();
    virtual BGSKeyword* GetDefaultKeyword() const;

    void* pad08;
    BGSKeyword** pKeywordsA;
    unsigned int uiNumKeywords;

    void BGSKeywordForm_ForEachKeyword_lambda_3c5f421d(const KeywordFunc& arFunc) const;
};

void BGSKeywordForm::BGSKeywordForm_ForEachKeyword_lambda_3c5f421d(const KeywordFunc& arFunc) const
{
    for (unsigned int i = 0; i < uiNumKeywords; ++i)
    {
        if (arFunc(pKeywordsA[i]) == 0)
            i = uiNumKeywords;
    }
    BGSKeyword* pDefault = GetDefaultKeyword();
    if (pDefault)
        arFunc(pDefault);
}
}   // namespace ns_BGSKeywordForm_ForEachKeyword_lambda_3c5f421d
#pragma pop_macro("LocalBGSListForm")
#pragma pop_macro("LocalTESForm")

// @f4 0x140dd9640  shared/formcomponents/BGSKeywordForm.h:81
namespace ns_BGSKeywordForm_ForEachKeyword_lambda_d9bb3bad {
extern "C" void AddUnique_BGSKeyword_BSScrapArrayAllocator_BGSMod_Container(void* a, void** b);

struct BGSKeywordForm {
    void* vtable;
    uint8_t unk08[8];
    void** pKeywordsA;
    uint32_t uiNumKeywords;
};

extern "C" void BGSKeywordForm_ForEachKeyword_lambda_d9bb3bad(BGSKeywordForm* self, void** arFunc)
{
    uint32_t i = 0;
    if (self->uiNumKeywords > 0) {
        do {
            void* item = self->pKeywordsA[i];
            void* local = item;
            if (item != nullptr) {
                AddUnique_BGSKeyword_BSScrapArrayAllocator_BGSMod_Container(*arFunc, &local);
            }
            ++i;
        } while (i < self->uiNumKeywords);
    }
    void** vtbl = static_cast<void**>(self->vtable);
    void* result = reinterpret_cast<void*(*)(BGSKeywordForm*)>(vtbl[7])(self);
    if (result != nullptr) {
        void* local = result;
        AddUnique_BGSKeyword_BSScrapArrayAllocator_BGSMod_Container(*arFunc, &local);
    }
}
}   // namespace ns_BGSKeywordForm_ForEachKeyword_lambda_d9bb3bad

// @f4 0x140dd96c0  game/ai/Actor.h:2283
namespace ns_Actor_ForEachMagicCaster_ClearMagicNodeVisitor {

struct Actor {
    char pad000[0x3c8];
    ActorMagicCaster* subsystems[4];
    void ForEachMagicCaster();
};

void Actor::ForEachMagicCaster()
{
    ActorMagicCaster** slot = subsystems;
    uint64_t remaining = 4;
    do {
        ActorMagicCaster* subsystem = *slot;
        if (subsystem != 0) {
            subsystem->ClearMagicNode();
        }
        ++slot;
        --remaining;
    } while (remaining != 0);
}
}   // namespace ns_Actor_ForEachMagicCaster_ClearMagicNodeVisitor

// @f4 0x140dd9700  game/ai/Actor.h:2283
namespace ns_Actor_ForEachMagicCaster_FinishLoadGameMagicCasterVisitor {
class ActorMagicCaster;

class ActorMagicCaster
{
public:
    virtual void unk00();
    virtual void Update();
    virtual void CastSpellImmediate();
    virtual void FindTouchTarget();
    virtual void RequestCastImpl();
    virtual void StartChargeImpl();
    virtual void StartReadyImpl();
    virtual void StartCastImpl();
    virtual void FinishCastImpl();
    virtual void InterruptCastImpl();
    virtual void SpellCast();
    virtual void CheckCast();
    virtual void GetCasterStatsObject();
    virtual void GetCasterAsActor();
    virtual void GetCasterObjectReference();
    virtual void GetMagicNode();
    virtual void ClearMagicNode();
    virtual void SetCurrentSpellImpl();
    virtual void SelectSpellImpl();
    virtual void DeselectSpellImpl();
    virtual void SetSkipCheckCast();
    virtual void SetCastingTimerForCharge();
    virtual void GetCastingSource();
    virtual void GetIsDualCasting();
    virtual void SetDualCasting();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void FinishLoadGame(void* event);
};

struct Actor
{
    uint8_t unk000[0x3c8];
    ActorMagicCaster* handlers[4];
    void ForEachMagicCaster(void** event);
};

void Actor::ForEachMagicCaster(void** visitor)
{
    for (int i = 0; i < 4; ++i)
    {
        ActorMagicCaster* handler = handlers[i];
        if (handler != 0)
            handler->FinishLoadGame(*visitor);
    }
}
}   // namespace ns_Actor_ForEachMagicCaster_FinishLoadGameMagicCasterVisitor

// @f4 0x140dd9880  shared/formcomponents/TESForm.h:1571
namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_3c472706 {
struct TESFaction
{
    uint8_t unk00[0xb1];
    uint8_t VendorData_VendorValues_bNotBuySell;
    uint8_t unkb2[0x16];
    BGSListForm* VendorData_pVendorSellBuyList;
};

struct Actor
{
    uint8_t unk00[0x330];
    TESFaction* pVendorFaction;
};

struct Context
{
    Actor* level;
    uint8_t* result;
};

struct Object
{
    uint8_t unk00[0x1a];
    uint8_t kind;
};

struct Element
{
    Object* object;
    uint64_t unk08;
};

struct Object2
{
    Element* data;
    uint8_t unk08[8];
    uint32_t count;
};

int BGSListForm_GetItemIndex(void* argument, Object* object);

void BGSTypedFormValuePair_ForEachPair_lambda_3c472706(Context* arFunc, Object2* apPairs)
{
    if (apPairs == 0)
        return;

    uint32_t count = apPairs->count;
    Element* end = 0;
    Element* begin = 0;
    if (count != 0) {
        begin = apPairs->data;
        end = begin + count;
    }

    for (Element* element = begin; element != end; ++element) {
        Object* object = element->object;
        if (object != 0 && object->kind == 8) {
            if (BGSListForm_GetItemIndex(arFunc->level->pVendorFaction->VendorData_pVendorSellBuyList, object) >= 0) {
                TESFaction* target = arFunc->level->pVendorFaction;
                uint8_t* out = arFunc->result;
                *out = (target->VendorData_VendorValues_bNotBuySell == 0);
                return;
            }
        }
    }
}
}   // namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_3c472706

// @f4 0x140dd9930  shared/formcomponents/TESForm.h:1571
namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_ca9b9bcf {
extern float real_3f800000;
extern float real_bf800000;

struct Item
{
    char pad[0x1a];
    uint8_t type;           // 0x1a
};

class Actor
{
public:
    virtual void v0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v5();
    virtual void Apply(uint32_t flag, Item* item, float value);
};

struct Target
{
    char pad[0x58];
    Actor sink;    // 0x58
};

struct Entry
{
    Item* item;   // 0x00
    uint32_t count;         // 0x08
    uint32_t pad0c;
};

struct EntryArray
{
    Entry* data;  // 0x00
    uint32_t capacity;      // 0x08
    uint32_t pad0c;
    uint32_t size;          // 0x10

    Entry* begin() { return size == 0 ? 0 : data; }
    Entry* end() { return size == 0 ? 0 : data + size; }
};

struct Owner
{
    Target* target;   // 0x00
    bool* useFirst;             // 0x08

    void BGSTypedFormValuePair_ForEachPair_lambda_ca9b9bcf(EntryArray* entries);
};

void Owner::BGSTypedFormValuePair_ForEachPair_lambda_ca9b9bcf(EntryArray* apPairs)
{
    if (!apPairs)
        return;
    Entry* it = apPairs->begin();
    Entry* last = apPairs->end();
    if (it != last)
    {
        float scaleA = real_3f800000;
        float scaleB = real_bf800000;
        for (; it != last; ++it)
        {
        Item* item = it->item;
        uint32_t count = it->count;
        if (item && item->type == 0x62 && count)
        {
            float scale = *useFirst ? scaleA : scaleB;
            target->sink.Apply(1, item, (float)count * scale);
        }
        }
    }
}
}   // namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_ca9b9bcf

// @f4 0x140dd99f0  shared/formcomponents/TESForm.h:1571
namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_f97533fe {
// BGSTypedFormValuePair::ForEachPair<<lambda_a2a3701dddf765035b85d4cc8f7f87d3> > (src: PC_PDB_2019 0x140ca8dd0)
class TESForm
{
public:
    char pad[0x1a];
    unsigned char formType;   // +0x1a
};

class ActorValueOwner
{
public:
    virtual void Fn00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Fn05();
    virtual void ModActorValue(int aeModifier, TESForm* apActorValue, float afDelta); // slot 6
};

struct Owner
{
    char pad[0x58];
    ActorValueOwner kValues;  // +0x58
};

struct SharedVal
{
    TESForm* pForm;           // +0x00
    unsigned int uiValue;     // +0x08
    unsigned int pad0c;
};

template <class T> class PairArray
{
public:
    T* begin() const { return size == 0 ? NULL : (T*)data; }
    T* end() const { return size == 0 ? NULL : (T*)data + size; }
    void* data;
    unsigned int capacity;
    unsigned int pad0c;
    unsigned int size;
};


struct Lambda
{
    Owner* pOwner;
    const bool* pbAdd;
    void operator()(TESForm* apForm, unsigned int auiValue) const
    {
        pOwner->kValues.ModActorValue(1, apForm, (float)auiValue * (*pbAdd ? 1.0f : -1.0f));
    }
};

void BGSTypedFormValuePair_ForEachPair_lambda_f97533fe(const Lambda& arFunc, const PairArray<SharedVal>* apPairs)
{
    if (apPairs)
    {
        for (SharedVal* it = apPairs->begin(), *last = apPairs->end(); it != last; ++it)
        {
            TESForm* pForm = it->pForm;
            unsigned int uiValue = it->uiValue;
            if (pForm && pForm->formType == 0x62 && uiValue)
                arFunc(pForm, uiValue);
        }
    }
}
}   // namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_f97533fe

// @f4 0x140dd9ab0  shared/tesforms/character/BGSBodyPartData.h:75
uint64_t BGSBodyPart_RemoveOnCrippleArtObject(uint64_t, uint64_t);

void BGSBodyPartData_ForEachPart_lambda_af75cfe1(uint64_t self, uint64_t arFunctor)
{
    uint64_t loopValue1 = self + 0x58;
    uint64_t loopValue2 = static_cast<uint64_t>(0x1a);
    for (;;) {
        const uint64_t value321 = *reinterpret_cast<const uint64_t*>(loopValue1);
        if (!(value321 == 0)) {
            const uint64_t value401 = *reinterpret_cast<const uint64_t*>(arFunctor);
            BGSBodyPart_RemoveOnCrippleArtObject(value321, value401);
        }
        loopValue1 = (loopValue1 + 8);
        loopValue2 = (loopValue2 - 1);
        if (!(loopValue2 != 0)) {
            break;
        }
    }
}

// @f4 0x140dd9b00  shared/tesforms/character/BGSBodyPartData.h:75
namespace ns_BGSBodyPartData_ForEachPart_lambda_bc9255b1 {
class HitData;

class ActorValueInfo;
class BGSBodyPart {
public:
    unsigned char pad0[0x100];
    ActorValueInfo* Data_pActorValue;
    unsigned char pad104[0xc];
    unsigned char Data_cFlags;
    unsigned char Data_cType;
};

class Block {
public:
    uint32_t values[0x20];
    Block* next;
};

class LimbSet {
public:
    unsigned char pad0[8];
    Block* m8;
    unsigned char pad10[8];
    Block* m18;
    unsigned char pad20[8];
    uint32_t* m28;
    uint32_t* m30;
};

class Visitor {
public:
    LimbSet* m0;
    unsigned char* visited;
    bool* m_state;
    bool* m18;
    bool* m20;
    Actor* m28;
    const HitData* m30;
    const BGSObjectInstance* m38;
    bool* m40;
    Actor* m48;
};

class BGSBodyPartData {
public:
    unsigned char pad0[0x58];
    BGSBodyPart* pPartArray[26];

    void ForEachPart(const Visitor& arFunctor);
};

void CheckLimbExplodeOrDismember(Actor*, const BGSBodyPart*, const HitData&, const BGSObjectInstance&, bool, bool&, bool&);
extern "C" void Actor_lambda_7773402c_operator_call(Actor*, BGSBodyPart*, bool, bool, bool, bool);

struct Range {
    uint32_t* begin;
    Block* block;
    Range(uint32_t* b, Block* p) : begin(b), block(p) {}
};

static inline uint32_t* AdjustEnd(Block* pBlock, uint32_t* pEnd) {
    if (pBlock != 0 && (char*)pEnd >= (char*)pBlock + 0x80) {
        if (pBlock->next != 0) pEnd = (uint32_t*)pBlock->next;
    }
    return pEnd;
}

// src: PC_PDB_2019 0x140dd9b00
void BGSBodyPartData::ForEachPart(const Visitor& arFunctor) {
    void* zero = 0;
    BGSBodyPart** pPart = pPartArray;
    uint64_t count = 26;
    do {
        BGSBodyPart* part = *pPart;
        if (part != zero && part->Data_cType != 0 && part->Data_pActorValue != zero) {
            LimbSet* set = arFunctor.m0;
            uint32_t value = part->Data_cType;
            const Range& range = (set->m30 == set->m28)
                ? Range(AdjustEnd(set->m18, set->m28), (Block*)zero)
                : Range(set->m8 != zero ? set->m30 : (uint32_t*)zero, set->m8);
            uint32_t* end = AdjustEnd(set->m18, set->m28);
            uint32_t* it = range.begin;
            Block* block = range.block;
            bool found;
            for (;;) {
                if (it == end) {
                    found = false;
                    break;
                }
                if (*it == value) {
                    found = true;
                    break;
                }
                ++it;
                if ((char*)it < (char*)block + 0x80) continue;
                block = block->next;
                if (block != zero) it = (uint32_t*)block;
            }
            bool enabled = *arFunctor.visited == 0 || (part->Data_cFlags & 0x10) != 0;
            if (!found && enabled) {
                *arFunctor.m_state = false;
                *arFunctor.m18 = *arFunctor.m20;
                CheckLimbExplodeOrDismember(arFunctor.m28, part, *arFunctor.m30, *arFunctor.m38,
                                            *arFunctor.m40, *arFunctor.m18, *arFunctor.m_state);
                Actor_lambda_7773402c_operator_call(arFunctor.m48, part, *arFunctor.m18, *arFunctor.m_state,
                              *arFunctor.m20, *arFunctor.m40);
            }
        }
        ++pPart;
        --count;
    } while (count != 0);
}
}   // namespace ns_BGSBodyPartData_ForEachPart_lambda_bc9255b1

// @f4 0x140dd9cd0  game/ai/combat/Projectile.h:354
namespace ns_Projectile_Manager_ForEachProjectile_lambda_efdc1428 {
// src: PC_PDB_2019 (projectile array element type)
class Projectile;


template <class HandleInterface>
class BSPointerHandleSmartPointer {
public:
    TESObjectREFR* const& GetReference() const { return reference; }

private:
    TESObjectREFR* reference;
};


// src: PC_PDB_2019 (collector result type, continuation value inferred from traversal)
enum class ForEachResult { Continue = 1 };

// src: PC_PDB_2019 (projectile array layout and ForEach member)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size)
            first = static_cast<T*>(this->data);
        return BSTArrayIterator<T>(first);
    }

    BSTArrayIterator<T> end()
    {
        return BSTArrayIterator<T>(!size ? nullptr : static_cast<T*>(this->data) + size);
    }

    template <class Functor>
    ForEachResult ForEach(Functor& visit)
    {
        // Q14: Bind the starting iterator to its temporary for the duration of the traversal.
        auto&& current = begin();
        const auto last = end();
        for (; current != last; ++current) {
            const auto result = visit(*current);
            if (result != ForEachResult::Continue)
                return result;
        }
        return ForEachResult::Continue;
    }
};

// src: PC_PDB_2019 (manager base)
template <class T>
struct BSTSingletonSDM {
    uint8_t singletonBasePad;
};

// Q14: the functor is a lambda in the original (its type name cannot be spelled); this stand-in calls its
// operator() at 0x140dcc830 by the placeholder name.
class Lambda {
public:
    ForEachResult Actor_lambda_efdc1428_operator_call(TESObjectREFR* const& reference) const throw(); // Q14: The lambda has no unwind path.
    ForEachResult operator()(TESObjectREFR* const& reference) const throw() { return Actor_lambda_efdc1428_operator_call(reference); }
};

class Projectile {
public:
    class Manager;
};

// src: PC_PDB_2019 (manager fields)
class Projectile::Manager : public BSTSingletonSDM<Projectile::Manager> {
public:
    template <class Functor>
    void ForEachProjectile(
        const Functor& arFunctor, bool abIncludeUnlimited, bool abIncludeLimited, bool abIncludePending);

    typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> > ProjectilePointer;

    static bool IsProjectileCellAttached(const ProjectilePointer& projectile) throw(); // Q14: The attachment check has no unwind path.

private:

    BSTArray<ProjectilePointer> UnlimitedA;
    BSTArray<ProjectilePointer> LimitedA;
    BSTArray<ProjectilePointer> PendingA;
    BSSpinLock ProjectileLock;
};

// src: PC_PDB_2019 0x140dd9cd0
template <>
void Projectile::Manager::ForEachProjectile(
    const Lambda& arFunctor, bool abIncludeUnlimited, bool abIncludeLimited, bool abIncludePending)
{
    BSAutoLock<BSSpinLock> lock(ProjectileLock);

    const auto visitAttached = [&arFunctor](const ProjectilePointer& projectile) throw() {
        if (IsProjectileCellAttached(projectile))
            return arFunctor(projectile.GetReference());
        return ForEachResult::Continue;
    };

    if (abIncludeUnlimited)
        UnlimitedA.ForEach(visitAttached);
    if (abIncludeLimited)
        LimitedA.ForEach(visitAttached);
    if (abIncludePending)
        PendingA.ForEach(visitAttached);
}
}   // namespace ns_Projectile_Manager_ForEachProjectile_lambda_efdc1428

// @f4 0x140dd9e70  shared/misc/BGSInventoryItem.h:265
namespace ns_BGSInventoryItem_ForEachStack_lambda_c0ccfbcf {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}


// A form.  src: RTTI

// A base object that can be placed in the world.  src: RTTI
class TESBoundObject;

// The instance data of a base object (its mods).  src: RTTI


// The state of one inventory stack.  src: modding community (Buffout 4 PDB, name)
struct InventoryStackState {
    // src: modding community (Buffout 4 PDB)
    bool HaveEquivalentStackData(const InventoryStackState* other) const;
};

// An object with its instance data.  src: modding community (CommonLibF4, name); layout src: reasoned
struct BGSObjectInstance {
    TESForm* object;
    TBO_InstanceData* instanceData;
};

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {
    // One stack of the item.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
    struct Stack : InventoryStackState {
        uint8_t pad00[0x10];
        Stack* nextStack;      // src: reasoned (+0x10)
        ExtraDataList* extra;  // src: reasoned (+0x18)
        uint32_t count;        // src: reasoned (+0x20)
        uint16_t flags;        // src: reasoned (+0x24)

        bool IsFlag20() const { return (flags & 0x20) != 0; }
    };

    // BGSInventoryItem::ForEachStack<_lambda_c0ccfbcf04b1d915306451c507f63e47_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult BGSInventoryItem_ForEachStack_lambda_c0ccfbcf(F& functor);

    TESBoundObject* object;
    Stack* stacks;
};

// _lambda_c0ccfbcf04b1d915306451c507f63e47_: finds the stack with one instance (its type has no name in C++).
struct FindInstanceC0ccfbcf {
    BSContainer::ForEachResult operator()(BGSInventoryItem::Stack& stack)
    {
        TBO_InstanceData* wanted = instance.instanceData;
        if (wanted == stack.extra->GetInstanceData()) {
            found = &stack;
            return BSContainer::kStop;
        }
        ++index;
        return BSContainer::kContinue;
    }

    const BGSObjectInstance& instance;
    BGSInventoryItem::Stack*& found;
    uint32_t& index;
};

// Calls the lambda on each stack until it says to stop.
template <>
BSContainer::ForEachResult BGSInventoryItem::BGSInventoryItem_ForEachStack_lambda_c0ccfbcf<FindInstanceC0ccfbcf>(FindInstanceC0ccfbcf& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    Stack* stack = stacks;
    while (result == BSContainer::kContinue && stack) {
        result = functor(*stack);
        stack = stack->nextStack;
    }
    return result;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_lambda_c0ccfbcf

// @f4 0x140dda020  game/ai/combat/CombatGroup.h:632
namespace ns_CombatGroup_ForEachTargetT_lambda_ffaa2836 {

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

    // src: reasoned name (bit 26 of the actor flags: the actor is a teammate of the player)
    bool IsPlayerTeammate() const { return (m_uFlags >> 26) & 1; }
};

// src: PC_PDB_2019 (NiPointer<Actor>)
// Holds the pointer only: the reference it stands for is dropped by ActorRefHolder below.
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
    // src: PC_PDB_2019 0x140023740
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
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

// src: PC_PDB_2019 (CombatTarget, the element of CombatGroup::TargetArray)
// src: reasoned layout (0xd0 bytes by the stride of the array, the target's actor handle first)
class CombatTarget
{
public:
    BSPointerHandle<Actor> hTarget;         // 00
    uint32_t fWeightedDPS;                         // 04
    uint64_t unk08;                         // 08
    uint64_t unk10;                         // 10
    uint64_t unk18;                         // 18
    uint64_t unk20;                         // 20
    uint64_t LastKnownLocation_pSpace;                         // 28
    uint64_t unk30;                         // 30
    uint64_t unk38;                         // 38
    uint64_t LastDetectedLocation_pSpace;                         // 40
    uint64_t unk48;                         // 48
    uint64_t unk50;                         // 50
    uint64_t LastSeenLocation_pSpace;                         // 58
    uint64_t unk60;                         // 60
    uint64_t unk68;                         // 68
    uint64_t LastVisibleLocation_pSpace;                         // 70
    uint64_t unk78;                         // 78
    uint64_t unk80;                         // 80
    uint64_t LastAttackLocation_pSpace;                         // 88
    uint64_t unk90;                         // 90
    uint64_t unk98;                         // 98
    uint64_t LastDetectedEventLocation_pSpace;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    uint64_t unkb8;                         // b8
    uint64_t unkc0;                         // c0
    uint64_t unkc8;                         // c8
};

// src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator>: the heap block at 00, then the count at 10)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t auiIndex) const { return static_cast<T*>(data)[auiIndex]; }
};

// src: PC_PDB_2019 (CombatGroup; the members after TargetArray are not used here)
class CombatGroup
{
public:
    template <class F>
    BSContainer::ForEachResult ForEachTargetT(const F& arFunctor, Actor* apIgnoreTarget) const;

    uint32_t uiGroupID;                     // 00
    uint32_t uiGroupNum;                    // 04
    BSTArray<CombatTarget> TargetArray;     // 08
};

// The player as a reference.
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;

// src: reasoned name (whether the actor is the player or one of the player's teammates)
// Q14: the test is a bool helper that the closure turns into its answer; written straight into the closure's
// conditional, the compiler folds the bool away and the answer is set without the separate yes/no value.
inline bool IsPlayerOrTeammate(const Actor* apActor)
{
    return apActor == TESObjectREFR_pPlayerRefr || apActor->IsPlayerTeammate();
}

// src: reasoned name (holds a looked-up actor: the lookup's own pointer, then the owning copy that drops the
// reference when the holder goes out of scope)
// Q14: the lookup's pointer and the owning copy are two members of one holder in memory; with the owning copy kept
// apart from the lookup (an inline lookup returning the pointer, then a scoped owner), the copy lives in a register
// and the stack frame comes out smaller.
class ActorRefHolder
{
public:
    explicit ActorRefHolder(BSPointerHandle<Actor> ahandle)
    {
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahandle, spref);
        pObject = spref.m_pObject;
    }
    ~ActorRefHolder()
    {
        if (pObject)
            pObject->DecRefCount();
    }
    operator Actor*() const { return pObject; }

    NiPointer<Actor> spref;
    Actor* pObject;
};

// src: PC_PDB_2019 (the closure of a lambda in Game/AI/Actor.cpp: nothing captured)
struct lambda_ffaa28360c355760ed27f166aba0242c
{
    // Stop at the first target that is the player or one of the player's teammates.
    BSContainer::ForEachResult operator()(Actor* apTarget) const
    {
        return IsPlayerOrTeammate(apTarget) ? BSContainer::kStop : BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x140dda020
template <>
BSContainer::ForEachResult CombatGroup::ForEachTargetT<const lambda_ffaa28360c355760ed27f166aba0242c>(
    const lambda_ffaa28360c355760ed27f166aba0242c& arFunctor, Actor* apIgnoreTarget) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (uint32_t i = 0; i < TargetArray.GetSize() && eResult == BSContainer::kContinue; ++i) {
        ActorRefHolder sptarget(TargetArray[i].hTarget);
        if (sptarget && sptarget != apIgnoreTarget)
            eResult = arFunctor(sptarget);
    }
    return eResult;
}
}   // namespace ns_CombatGroup_ForEachTargetT_lambda_ffaa2836

// @f4 0x140dda100  bspathfinding/MovementMessageWarpToMultiple.h:58
namespace ns_MovementMessageWarpToMultiple_ForEachWarpMessage_OnWarpToMultipleAdapter {
int Actor_OnWarpActor(void* owner, void* item);

struct Rec {
    char data[80];
};

class MovementMessageWarpToMultiple {
public:
    void* unk00;
    void* unk08;
    Rec* LocationsA_pBuffer;  // +0x10: array of 80-byte records
    void* unk18;
    unsigned int LocationsA_iSize;   // +0x20

    void MovementMessageWarpToMultiple_ForEachWarpMessage_OnWarpToMultipleAdapter(void** arg);
};

void MovementMessageWarpToMultiple::MovementMessageWarpToMultiple_ForEachWarpMessage_OnWarpToMultipleAdapter(void** arFunctor)
{
    int ret = 1;
    for (unsigned int i = 0; i < LocationsA_iSize; i++) {
        if (ret != 1)
            break;
        ret = Actor_OnWarpActor(*arFunctor, &LocationsA_pBuffer[i]);
    }
}
}   // namespace ns_MovementMessageWarpToMultiple_ForEachWarpMessage_OnWarpToMultipleAdapter

// @f4 0x140dda530  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_Actor {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_Actor(TableHeader* table, TableEntry* apTable, uint32_t auiHashValue, const uint32_t* aKey, void** aValue)
{
	TableEntry* found = NULL;
	if (apTable)
	{
		TableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *aKey)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*aValue = found->value;
	return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_Actor

// @f4 0x140dda5a0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_Actor_2 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_Actor_2(TableHeader* table, TableEntry* apTable, uint32_t auiHashValue, const uint32_t* aKey, void** aValue)
{
	TableEntry* found = NULL;
	if (apTable)
	{
		TableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *aKey)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*aValue = found->value;
	return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_Actor_2

// @f4 0x140dda610  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_Actor_3 {
// A chain entry of the bucket map: the key, the value and the next entry.
struct MapNode {
    uint64_t key;      // 0x00
    void* value;       // 0x08
    MapNode* next;     // 0x10
};

// The part of the map the lookup reads: the bucket count and the chain terminator.
struct MapTable {
    char pad00[4];
    uint32_t capacity;  // 0x04
    char pad08[8];
    MapNode* end;       // 0x10
};

// A reference-counted object; the count sits at +8, behind the vtable.
// src: reasoned name
class RefCountedObject {
public:
    virtual void DeleteThis(uint32_t flags) = 0;
    volatile long refCount;  // 0x08
};

// The owning slot the found value is copied into.
struct RefPointer {
    RefCountedObject* object;  // 0x00
};

// Copies a reference into the slot, keeping the reference counts right.  src: reasoned name
static inline void AssignRef(RefPointer* slot, RefCountedObject* object)
{
    RefCountedObject* old = slot->object;
    if (object != old) {
        if (object != NULL)
            _InterlockedIncrement(&object->refCount);
        slot->object = object;
        if (old != NULL && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis(1);
    }
}

// Looks a key up in the bucket chain and copies the stored reference out.  src: reasoned name
bool BSTScatterTableKernel_GetAt_Actor_3(MapTable* self, MapNode* apTable, uint32_t auiHashValue, const uint64_t* aKey, RefPointer* aValue)
{
    MapNode* result = 0;
    if (apTable != NULL) {
        uint64_t index = (uint64_t)(self->capacity - 1) & auiHashValue;
        MapNode* node = &apTable[index];
        if (node != 0 && node->next != 0) {
            uint64_t wanted = *aKey;
            do {
                if (node->key == wanted) {
                    result = node;
                    break;
                }
                node = node->next;
                if (!node)
                    break;
            } while (node != self->end);
        }
    }

    bool found = result != 0;
    if (found)
        AssignRef(aValue, (RefCountedObject*)result->value);
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_Actor_3

// @f4 0x140dda6b0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_Actor_4 {
// BSTScatterTableKernel_GetAt_Actor_4: looks a 64-bit key up in the chain of the bucket of the given hash in a scatter table; when it is
// there, assigns its value (a reference-counted pointer) to the caller's. Returns whether it was found.
// The table is a private stand-in of BSTScatterTable (field names after CommonLibF4 BSTHashMap.h); the counted object
// and its pointer are private stand-ins (BSTSmartPointer-style: the last release deletes the object).

class RefCounted
{
public:
    virtual ~RefCounted();

    long refCount;
};

template <class T>
class CountedPointer
{
public:
    CountedPointer& operator=(T* ptr)
    {
        T* old = _ptr;
        if (ptr != old)
        {
            if (ptr)
                _InterlockedIncrement(&ptr->refCount);
            _ptr = ptr;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                delete old;
        }
        return *this;
    }

    CountedPointer& operator=(const CountedPointer& other) { return *this = other._ptr; }

    T* _ptr;
};

class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        CountedPointer<RefCounted> value;
        Entry* next;
    };

    bool BSTScatterTableKernel_GetAt_Actor_4(Entry* table, uint32_t hash, const uint64_t& key, CountedPointer<RefCounted>& value) const;

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
};

bool ScatterTable::BSTScatterTableKernel_GetAt_Actor_4(Entry* apTable, uint32_t auiHashValue, const uint64_t& aKey,
                                 CountedPointer<RefCounted>& aValue) const
{
    Entry* result = 0;
    if (apTable)
    {
        Entry* entry = &apTable[auiHashValue & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == aKey)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }

    bool found = result != 0;
    if (found)
        aValue = result->value;
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_Actor_4

// @f4 0x140dda860  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSMovementDataChangedEvent_ArrayEqualFunctor {
struct BSTEventSinkBSMovementDataChangedEvent;  // BSTEventSink<BSMovementDataChangedEvent>

// BSTArray<BSTEventSink<BSMovementDataChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSMovementDataChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSMovementDataChangedEvent>*, BSTEventSink<BSMovementDataChangedEvent>*>: tells whether two items are the same.
struct BSTEventSinkBSMovementDataChangedEventEqualFunctor {
    bool operator()(const BSTEventSinkBSMovementDataChangedEvent* a, const BSTEventSinkBSMovementDataChangedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSMovementDataChangedEventPtrArray& arArray, BSTEventSinkBSMovementDataChangedEvent*& arValue, BSTEventSinkBSMovementDataChangedEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBSMovementDataChangedEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSMovementDataChangedEvent_ArrayEqualFunctor

// @f4 0x140dda8c0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BSMovementDataChangedEvent {
struct BSTEventSinkBSMovementDataChangedEvent;  // BSTEventSink<BSMovementDataChangedEvent>

// BSTArray<BSTEventSink<BSMovementDataChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSMovementDataChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSMovementDataChangedEventPtrArray& arArray, BSTEventSinkBSMovementDataChangedEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSMovementDataChangedEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_BSMovementDataChangedEvent

// @f4 0x140dda920  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSSubGraphActivationUpdate_ArrayEqualFunctor {
struct BSTEventSinkBSSubGraphActivationUpdate;  // BSTEventSink<BSSubGraphActivationUpdate>

// BSTArray<BSTEventSink<BSSubGraphActivationUpdate>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSSubGraphActivationUpdatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSSubGraphActivationUpdate>*, BSTEventSink<BSSubGraphActivationUpdate>*>: tells whether two items are the same.
struct BSTEventSinkBSSubGraphActivationUpdateEqualFunctor {
    bool operator()(const BSTEventSinkBSSubGraphActivationUpdate* a, const BSTEventSinkBSSubGraphActivationUpdate* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSSubGraphActivationUpdatePtrArray& arArray, BSTEventSinkBSSubGraphActivationUpdate*& arValue, BSTEventSinkBSSubGraphActivationUpdateEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBSSubGraphActivationUpdate**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSSubGraphActivationUpdate_ArrayEqualFunctor

// @f4 0x140dda980  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BSSubGraphActivationUpdate {
struct BSTEventSinkBSSubGraphActivationUpdate;  // BSTEventSink<BSSubGraphActivationUpdate>

// BSTArray<BSTEventSink<BSSubGraphActivationUpdate>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSSubGraphActivationUpdatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSSubGraphActivationUpdatePtrArray& arArray, BSTEventSinkBSSubGraphActivationUpdate*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSSubGraphActivationUpdate**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_BSSubGraphActivationUpdate

// @f4 0x140dda9e0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_ActorItemEquipped_Event_ArrayEqualFunctor {
struct BSTEventSinkActorItemEquipped_Event;  // BSTEventSink<ActorItemEquipped::Event>

// BSTArray<BSTEventSink<ActorItemEquipped::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorItemEquipped_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<ActorItemEquipped::Event>*, BSTEventSink<ActorItemEquipped::Event>*>: tells whether two items are the same.
struct BSTEventSinkActorItemEquipped_EventEqualFunctor {
    bool operator()(const BSTEventSinkActorItemEquipped_Event* a, const BSTEventSinkActorItemEquipped_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkActorItemEquipped_EventPtrArray& arArray, BSTEventSinkActorItemEquipped_Event*& arValue, BSTEventSinkActorItemEquipped_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkActorItemEquipped_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_ActorItemEquipped_Event_ArrayEqualFunctor

// @f4 0x140ddaa40  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_ActorItemEquipped_Event {
struct BSTEventSinkActorItemEquipped_Event;  // BSTEventSink<ActorItemEquipped::Event>

// BSTArray<BSTEventSink<ActorItemEquipped::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorItemEquipped_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkActorItemEquipped_EventPtrArray& arArray, BSTEventSinkActorItemEquipped_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkActorItemEquipped_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_ActorItemEquipped_Event

// @f4 0x140ddaaa0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_ActorKill_Event_ArrayEqualFunctor {
struct BSTEventSinkActorKill_Event;  // BSTEventSink<ActorKill::Event>

// BSTArray<BSTEventSink<ActorKill::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorKill_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<ActorKill::Event>*, BSTEventSink<ActorKill::Event>*>: tells whether two items are the same.
struct BSTEventSinkActorKill_EventEqualFunctor {
    bool operator()(const BSTEventSinkActorKill_Event* a, const BSTEventSinkActorKill_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkActorKill_EventPtrArray& arArray, BSTEventSinkActorKill_Event*& arValue, BSTEventSinkActorKill_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkActorKill_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_ActorKill_Event_ArrayEqualFunctor

// @f4 0x140ddab00  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_ActorKill_Event {
struct BSTEventSinkActorKill_Event;  // BSTEventSink<ActorKill::Event>

// BSTArray<BSTEventSink<ActorKill::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorKill_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkActorKill_EventPtrArray& arArray, BSTEventSinkActorKill_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkActorKill_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_ActorKill_Event

// @f4 0x140ddab60  bscore/bstarrayalg.h:305
namespace ns_IsInArray_AssaultCrime_Event_ArrayEqualFunctor {
struct BSTEventSinkAssaultCrime_Event;  // BSTEventSink<AssaultCrime::Event>

// BSTArray<BSTEventSink<AssaultCrime::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkAssaultCrime_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<AssaultCrime::Event>*, BSTEventSink<AssaultCrime::Event>*>: tells whether two items are the same.
struct BSTEventSinkAssaultCrime_EventEqualFunctor {
    bool operator()(const BSTEventSinkAssaultCrime_Event* a, const BSTEventSinkAssaultCrime_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkAssaultCrime_EventPtrArray& arArray, BSTEventSinkAssaultCrime_Event*& arValue, BSTEventSinkAssaultCrime_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkAssaultCrime_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_AssaultCrime_Event_ArrayEqualFunctor

// @f4 0x140ddabc0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_AssaultCrime_Event {
struct BSTEventSinkAssaultCrime_Event;  // BSTEventSink<AssaultCrime::Event>

// BSTArray<BSTEventSink<AssaultCrime::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkAssaultCrime_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkAssaultCrime_EventPtrArray& arArray, BSTEventSinkAssaultCrime_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkAssaultCrime_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_AssaultCrime_Event

// @f4 0x140ddac20  bscore/bstarrayalg.h:305
namespace ns_IsInArray_AttachReference_Event_ArrayEqualFunctor {
struct BSTEventSinkAttachReference_Event;  // BSTEventSink<AttachReference::Event>

// BSTArray<BSTEventSink<AttachReference::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkAttachReference_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<AttachReference::Event>*, BSTEventSink<AttachReference::Event>*>: tells whether two items are the same.
struct BSTEventSinkAttachReference_EventEqualFunctor {
    bool operator()(const BSTEventSinkAttachReference_Event* a, const BSTEventSinkAttachReference_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkAttachReference_EventPtrArray& arArray, BSTEventSinkAttachReference_Event*& arValue, BSTEventSinkAttachReference_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkAttachReference_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_AttachReference_Event_ArrayEqualFunctor

// @f4 0x140ddac80  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_AttachReference_Event {
struct BSTEventSinkAttachReference_Event;  // BSTEventSink<AttachReference::Event>

// BSTArray<BSTEventSink<AttachReference::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkAttachReference_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkAttachReference_EventPtrArray& arArray, BSTEventSinkAttachReference_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkAttachReference_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_AttachReference_Event

// @f4 0x140ddace0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_DisarmedEvent_Event_ArrayEqualFunctor {
struct BSTEventSinkDisarmedEvent_Event;  // BSTEventSink<DisarmedEvent::Event>

// BSTArray<BSTEventSink<DisarmedEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDisarmedEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<DisarmedEvent::Event>*, BSTEventSink<DisarmedEvent::Event>*>: tells whether two items are the same.
struct BSTEventSinkDisarmedEvent_EventEqualFunctor {
    bool operator()(const BSTEventSinkDisarmedEvent_Event* a, const BSTEventSinkDisarmedEvent_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkDisarmedEvent_EventPtrArray& arArray, BSTEventSinkDisarmedEvent_Event*& arValue, BSTEventSinkDisarmedEvent_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkDisarmedEvent_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_DisarmedEvent_Event_ArrayEqualFunctor

// @f4 0x140ddad40  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_DisarmedEvent_Event {
struct BSTEventSinkDisarmedEvent_Event;  // BSTEventSink<DisarmedEvent::Event>

// BSTArray<BSTEventSink<DisarmedEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDisarmedEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkDisarmedEvent_EventPtrArray& arArray, BSTEventSinkDisarmedEvent_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkDisarmedEvent_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_DisarmedEvent_Event

// @f4 0x140ddada0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_FactionRankChange_Event_ArrayEqualFunctor {
struct BSTEventSinkFactionRankChange_Event;  // BSTEventSink<FactionRankChange::Event>

// BSTArray<BSTEventSink<FactionRankChange::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFactionRankChange_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<FactionRankChange::Event>*, BSTEventSink<FactionRankChange::Event>*>: tells whether two items are the same.
struct BSTEventSinkFactionRankChange_EventEqualFunctor {
    bool operator()(const BSTEventSinkFactionRankChange_Event* a, const BSTEventSinkFactionRankChange_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkFactionRankChange_EventPtrArray& arArray, BSTEventSinkFactionRankChange_Event*& arValue, BSTEventSinkFactionRankChange_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkFactionRankChange_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_FactionRankChange_Event_ArrayEqualFunctor

// @f4 0x140ddae00  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_FactionRankChange_Event {
struct BSTEventSinkFactionRankChange_Event;  // BSTEventSink<FactionRankChange::Event>

// BSTArray<BSTEventSink<FactionRankChange::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFactionRankChange_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkFactionRankChange_EventPtrArray& arArray, BSTEventSinkFactionRankChange_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkFactionRankChange_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_FactionRankChange_Event

// @f4 0x140ddae60  bscore/bstarrayalg.h:305
namespace ns_IsInArray_GrandTheftHorse_Event_ArrayEqualFunctor {
struct BSTEventSinkGrandTheftHorse_Event;  // BSTEventSink<GrandTheftHorse::Event>

// BSTArray<BSTEventSink<GrandTheftHorse::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkGrandTheftHorse_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<GrandTheftHorse::Event>*, BSTEventSink<GrandTheftHorse::Event>*>: tells whether two items are the same.
struct BSTEventSinkGrandTheftHorse_EventEqualFunctor {
    bool operator()(const BSTEventSinkGrandTheftHorse_Event* a, const BSTEventSinkGrandTheftHorse_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkGrandTheftHorse_EventPtrArray& arArray, BSTEventSinkGrandTheftHorse_Event*& arValue, BSTEventSinkGrandTheftHorse_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkGrandTheftHorse_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_GrandTheftHorse_Event_ArrayEqualFunctor

// @f4 0x140ddaec0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_GrandTheftHorse_Event {
struct BSTEventSinkGrandTheftHorse_Event;  // BSTEventSink<GrandTheftHorse::Event>

// BSTArray<BSTEventSink<GrandTheftHorse::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkGrandTheftHorse_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkGrandTheftHorse_EventPtrArray& arArray, BSTEventSinkGrandTheftHorse_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkGrandTheftHorse_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_GrandTheftHorse_Event

// @f4 0x140ddaf20  bscore/bstarrayalg.h:305
namespace ns_IsInArray_MurderCrime_Event_ArrayEqualFunctor {
// BSTArray of pointers: heap block at offset 0, element count at 0x10.
struct PointerArray {
    void* data;
    uint32_t capacity;
    uint32_t reserved;
    uint32_t size;
};

// src: reasoned from loop semantics - linear search of a pointer array for a value
bool PointerArrayContains(const PointerArray* arArray, void* const* arValue)
{
    uint32_t count = arArray->size;
    uint32_t i = 0;
    int index = -1;
    while (i < count && index == -1) {
        if (static_cast<void* const*>(arArray->data)[i] == *arValue) {
            index = static_cast<int>(i);
        }
        ++i;
    }
    return index != -1;
}
}   // namespace ns_IsInArray_MurderCrime_Event_ArrayEqualFunctor

// @f4 0x140ddaf80  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_MurderCrime_Event {
struct BSTEventSinkMurderCrime_Event;  // BSTEventSink<MurderCrime::Event>

// BSTArray<BSTEventSink<MurderCrime::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkMurderCrime_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkMurderCrime_EventPtrArray& arArray, BSTEventSinkMurderCrime_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkMurderCrime_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_MurderCrime_Event

// @f4 0x140ddafe0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_bhkCharacterMoveFinishEvent_ArrayEqualFunctor {
struct BSTEventSinkBhkCharacterMoveFinishEvent;  // BSTEventSink<bhkCharacterMoveFinishEvent>

// BSTArray<BSTEventSink<bhkCharacterMoveFinishEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBhkCharacterMoveFinishEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<bhkCharacterMoveFinishEvent>*, BSTEventSink<bhkCharacterMoveFinishEvent>*>: tells whether two items are the same.
struct BSTEventSinkBhkCharacterMoveFinishEventEqualFunctor {
    bool operator()(const BSTEventSinkBhkCharacterMoveFinishEvent* a, const BSTEventSinkBhkCharacterMoveFinishEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBhkCharacterMoveFinishEventPtrArray& arArray, BSTEventSinkBhkCharacterMoveFinishEvent*& arValue, BSTEventSinkBhkCharacterMoveFinishEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBhkCharacterMoveFinishEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_bhkCharacterMoveFinishEvent_ArrayEqualFunctor

// @f4 0x140ddb040  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_bhkCharacterMoveFinishEvent {
struct BSTEventSinkBhkCharacterMoveFinishEvent;  // BSTEventSink<bhkCharacterMoveFinishEvent>

// BSTArray<BSTEventSink<bhkCharacterMoveFinishEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBhkCharacterMoveFinishEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBhkCharacterMoveFinishEventPtrArray& arArray, BSTEventSinkBhkCharacterMoveFinishEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBhkCharacterMoveFinishEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_bhkCharacterMoveFinishEvent

// @f4 0x140ddb0a0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_bhkCharacterStateChangeEvent_ArrayEqualFunctor {
struct BSTEventSinkBhkCharacterStateChangeEvent;  // BSTEventSink<bhkCharacterStateChangeEvent>

// BSTArray<BSTEventSink<bhkCharacterStateChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBhkCharacterStateChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<bhkCharacterStateChangeEvent>*, BSTEventSink<bhkCharacterStateChangeEvent>*>: tells whether two items are the same.
struct BSTEventSinkBhkCharacterStateChangeEventEqualFunctor {
    bool operator()(const BSTEventSinkBhkCharacterStateChangeEvent* a, const BSTEventSinkBhkCharacterStateChangeEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBhkCharacterStateChangeEventPtrArray& arArray, BSTEventSinkBhkCharacterStateChangeEvent*& arValue, BSTEventSinkBhkCharacterStateChangeEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBhkCharacterStateChangeEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_bhkCharacterStateChangeEvent_ArrayEqualFunctor

// @f4 0x140ddb100  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_bhkCharacterStateChangeEvent {
struct BSTEventSinkBhkCharacterStateChangeEvent;  // BSTEventSink<bhkCharacterStateChangeEvent>

// BSTArray<BSTEventSink<bhkCharacterStateChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBhkCharacterStateChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBhkCharacterStateChangeEventPtrArray& arArray, BSTEventSinkBhkCharacterStateChangeEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBhkCharacterStateChangeEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_bhkCharacterStateChangeEvent

// @f4 0x140ddb160  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESBoundObject {
// Returns whether the owner's pointer array holds the given pointer.

struct PointerArray
{
	uint32_t IndexOf(void* const& a_item) const
	{
		uint32_t found = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && found == 0xFFFFFFFF; ++i) {
			if (static_cast<void**>(allocator.data)[i] == a_item)
				found = i;
		}
		return found;
	}

	BSTArrayHeapAllocator allocator;  // 00
	BSTArrayBase base;                // 10
};

struct PointerArrayOwner
{
	bool IsInArray_TESBoundObject(void* const& a_item);

	uint64_t unk00;        // 00
	PointerArray items;    // 08
};

bool PointerArrayOwner::IsInArray_TESBoundObject(void* const& arValue)
{
	return items.IndexOf(arValue) != 0xFFFFFFFF;
}
}   // namespace ns_IsInArray_TESBoundObject

// @f4 0x140ddb1c0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_TESBoundObject_BSScrapArrayAllocator_TESBoundObject {
// A holder with a pointer array at +0x08 (BSTArray<T*> layout).
struct PointerArrayHolder {
    void* header;
    BSTArrayHeapAllocator items;
    BSTArrayBase count;

    bool IsInArray_TESBoundObject_BSScrapArrayAllocator_TESBoundObject(void* const& item);
};

// src: reasoned name (linear search of the pointer array, true when found)
bool PointerArrayHolder::IsInArray_TESBoundObject_BSScrapArrayAllocator_TESBoundObject(void* const& arValue)
{
    uint32_t size = count.size;
    int32_t index = -1;
    for (uint32_t i = 0; i < size && index == -1; ++i) {
        if (static_cast<void**>(items.data)[i] == arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_TESBoundObject_BSScrapArrayAllocator_TESBoundObject

// @f4 0x140ddb220  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESPackage_BSScrapArrayAllocator {
// A holder with a pointer array at +0x08 (BSTArray<T*> layout).
struct PointerArrayHolder {
    void* header;
    BSTArrayHeapAllocator items;
    BSTArrayBase count;

    bool IsInArray_TESPackage(void* const& item);
};

// src: reasoned name (linear search of the pointer array, true when found)
bool PointerArrayHolder::IsInArray_TESPackage(void* const& arValue)
{
    uint32_t size = count.size;
    int32_t index = -1;
    for (uint32_t i = 0; i < size && index == -1; ++i) {
        if (static_cast<void**>(items.data)[i] == arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_TESPackage_BSScrapArrayAllocator

// @f4 0x140ddb280  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESPackage_ArrayEqualFunctor {
struct TESPackage;  // TESPackage

// BSTArray<TESPackage*, BSTArrayHeapAllocator>
struct TESPackagePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<TESPackage*, TESPackage*>: tells whether two items are the same.
struct TESPackageEqualFunctor {
    bool operator()(const TESPackage* a, const TESPackage* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(TESPackagePtrArray& arArray, TESPackage*& arValue, TESPackageEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<TESPackage**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESPackage_ArrayEqualFunctor

// @f4 0x140ddb2e0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_TESPackage_BSScrapArrayAllocator_TESPackage {
// A holder with a pointer array at +0x08 (BSTArray<T*> layout).
struct PointerArrayHolder {
    void* header;
    BSTArrayHeapAllocator items;
    BSTArrayBase count;

    bool IsInArray_TESPackage_BSScrapArrayAllocator_TESPackage(void* const& item);
};

// src: reasoned name (linear search of the pointer array, true when found)
bool PointerArrayHolder::IsInArray_TESPackage_BSScrapArrayAllocator_TESPackage(void* const& arValue)
{
    uint32_t size = count.size;
    int32_t index = -1;
    for (uint32_t i = 0; i < size && index == -1; ++i) {
        if (static_cast<void**>(items.data)[i] == arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_TESPackage_BSScrapArrayAllocator_TESPackage

// @f4 0x140ddb340  bscore/bstarrayalg.h:310
namespace ns_IsInArray_TESPackage_BSTArrayHeapAllocator_TESPackage {
struct TESPackage;  // TESPackage

// BSTArray<TESPackage*, BSTArrayHeapAllocator>
struct TESPackagePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(TESPackagePtrArray& arArray, TESPackage*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<TESPackage**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESPackage_BSTArrayHeapAllocator_TESPackage

// @f4 0x140ddb3a0  bscore/bstarrayalg.h:315
namespace ns_IsInObjectArena_BSFixedString {
// Segmented pointer array: blocks of 32 pointers, the next block's address stored right after the last slot.
// src: reasoned layout (block walk at +0x100, cursors at +0x28/+0x30)
struct PointerBlock {
    void* items[32];
    PointerBlock* next;
};

struct SegmentIterator {
    void** current;
    PointerBlock* block;

    SegmentIterator(void** position, PointerBlock* owner) : current(position), block(owner) {}
    SegmentIterator(const SegmentIterator& other) : current(other.current), block(other.block) {}
};

struct SegmentedPointerArray {
    void* unk00;
    PointerBlock* readBlock;
    void* unk10;
    PointerBlock* lastBlock;
    void* unk20;
    void** writeCursor;
    void** readCursor;

    inline void** Normalize(void** position) const
    {
        PointerBlock* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (void**)block->next;
        }
        return position;
    }

    inline SegmentIterator Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator(Normalize(writeCursor), 0)
                                         : SegmentIterator(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (true when an element equal to *value is in the array)
bool SegmentedPointerArray_Contains(SegmentedPointerArray* arObjectArena, void* const* arValue)
{
    SegmentIterator it = arObjectArena->Begin();
    void** end = arObjectArena->Normalize(arObjectArena->writeCursor);
    void** current = it.current;
    PointerBlock* block = it.block;
    while (current != end) {
        if (*current == *arValue)
            return true;
        ++current;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (void**)block;
        }
    }
    return false;
}
}   // namespace ns_IsInObjectArena_BSFixedString

// @f4 0x140ddb480  bscore/bstarrayalg.h:315
namespace ns_IsInObjectArena_BGSBodyPartDefs {
// Segmented dword array: blocks of 32 dwords, the next block's address stored right after the last slot.
// src: reasoned layout (block walk at +0x100, cursors at +0x28/+0x30)
struct DwordBlock {
    uint32_t items[32];
    DwordBlock* next;
};

struct SegmentIterator {
    uint32_t* current;
    DwordBlock* block;

    SegmentIterator(uint32_t* position, DwordBlock* owner) : current(position), block(owner) {}
    SegmentIterator(const SegmentIterator& other) : current(other.current), block(other.block) {}
};

struct SegmentedDwordArray {
    void* unk00;
    DwordBlock* readBlock;
    void* unk10;
    DwordBlock* lastBlock;
    void* unk20;
    uint32_t* writeCursor;
    uint32_t* readCursor;

    inline uint32_t* Normalize(uint32_t* position) const
    {
        DwordBlock* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (uint32_t*)block->next;
        }
        return position;
    }

    inline SegmentIterator Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator(Normalize(writeCursor), 0)
                                         : SegmentIterator(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (true when an element equal to *value is in the array)
bool SegmentedDwordArray_Contains(SegmentedDwordArray* arObjectArena, const uint32_t* arValue)
{
    SegmentIterator it = arObjectArena->Begin();
    uint32_t* end = arObjectArena->Normalize(arObjectArena->writeCursor);
    uint32_t* current = it.current;
    DwordBlock* block = it.block;
    while (current != end) {
        if (*current == *arValue)
            return true;
        ++current;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (uint32_t*)block;
        }
    }
    return false;
}
}   // namespace ns_IsInObjectArena_BGSBodyPartDefs

// @f4 0x140ddb910  bscore/BSTScatterTable.h:962
struct MapEntry {
    void* key;
    void* value;
    MapEntry* next;
};

struct HashMapWithCallbacks {
    uint8_t unk0000[0x198];
    MapEntry* buckets;
};

struct ExtendedMap {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint8_t unk18[0x180];
    MapEntry* buckets;
};

typedef void (*EntryCallback)(MapEntry* entry, void** value);

void BSTScatterTableBase_KillTable_BSTFreeListElem(ExtendedMap* map, EntryCallback callback, bool freeBuckets)
{
    MapEntry* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    callback(entry, &entry->value);
                    entry->next = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeBuckets) {
            map->count = 0;
            map->buckets = 0;
        }
    } else {
        map->count = 0;
    }
    map->unk08 = map->count;
    map->unk0c = map->count;
}

// @f4 0x140ddb9e0  bscore/BSTGlobalEvent.h:86
struct Singleton
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

extern Singleton* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCommandTypeEvent;
extern Descriptor* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerCommandTypeEvent[];

Singleton* BSTGlobalEvent_EventSource_PlayerCommandTypeEvent_ctor(void* source, void* descriptor);
void* BSTEventSource_PlayerCommandTypeEvent_Notify(void* object, void* context);

void* BSTGlobalEvent_Notify_PlayerCommandTypeEvent(void* context)
{
    Singleton* singleton = BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCommandTypeEvent;
    if (singleton == NULL)
    {
        singleton = BSTGlobalEvent_EventSource_PlayerCommandTypeEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerCommandTypeEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->unknown010);
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCommandTypeEvent = singleton;
    }
    return BSTEventSource_PlayerCommandTypeEvent_Notify(&singleton->unknown010, context);
}

// @f4 0x140ddc1f0  game/ai/combat/CombatController.h:297
namespace ns_CombatController_QueueNotify_CombatAnimationEvent {
// src: PC_PDB_2019 0x140ddc1f0


class CombatQueuedEvent {
public:
    uint8_t pad00[8];
};

template <int Bits, int Generation>
class BSUntypedPointerHandle {
public:
    uint32_t value;
};

template <class T, class H>
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& other) : value(other.value) {}
    uint32_t value;
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;


template <class T>
class CombatQueuedEventT : public CombatQueuedEvent {
public:
    __declspec(nothrow) CombatQueuedEventT(const T& event);
};

class CombatController;

class MemoryManager {
public:
    void* Allocate(uint64_t size, unsigned int alignment, bool clear);
protected:
    friend class CombatController;
    static void UpdateInitState(char* buffer, unsigned int* fence);
};

class TaskQueueInterface {
public:
    void QueueCombatEvent(ActorHandle hAttacker, CombatQueuedEvent* pEvent);
};

extern "C" __declspec(dllimport) uint32_t GetCurrentThreadId(void);

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern uint32_t CombatEventT_CombatAnimationEvent_uiEventID;
extern TaskQueueInterface* TaskQueueInterface_pInstance;

class CombatEventSource {
protected:
    template <class T>
    bool NotifyInternal(T& event);

    uint8_t pad0[0x30];
    BSSpinLock eventLock;
    uint32_t eventFlags;
    uint8_t pad1[4];
};

class CombatController : public CombatEventSource {
public:
    CombatGroup* pCombatGroup;
    CombatState* pCombatState;
    CombatInventory* pCombatInventory;
    CombatBlackboard* pCombatBlackboard;
    CombatBehaviorController* pBehaviorController;
    ActorHandle hAttacker;

    template <class T>
    void QueueNotify(const T& arEvent);
};

template <>
void CombatController::QueueNotify<CombatAnimationEvent>(const CombatAnimationEvent& arEvent)
{
    uint32_t one = 1;
    uint32_t mask = one << CombatEventT_CombatAnimationEvent_uiEventID;

    if ((eventFlags & mask) > 0) {
        uint32_t threadId = GetCurrentThreadId();
        if (eventLock.owningThread == threadId) {
            _InterlockedIncrement((long *)&eventLock.lockCount);
        } else {
            bool acquired = (_InterlockedCompareExchange((long *)&eventLock.lockCount, (long)one, 0) == 0);
            if (acquired) {
                eventLock.owningThread = threadId;
                _mm_mfence();
            } else {
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                void *storage = reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Allocate(0x20, 0, false);
                CombatQueuedEvent* pEvent = static_cast<CombatQueuedEvent*>(storage);
                if (storage != 0)
                    pEvent = static_cast<CombatQueuedEvent*>(
                        new (storage) CombatQueuedEventT<CombatAnimationEvent>(arEvent));
                else
                    pEvent = 0;
                TaskQueueInterface_pInstance->QueueCombatEvent(hAttacker, pEvent);
                return;
            }
        }
        NotifyInternal(arEvent);
        eventLock.Unlock();
    }
}
}   // namespace ns_CombatController_QueueNotify_CombatAnimationEvent

// @f4 0x140ddc310  game/ai/movement/movementmessagemap.h:185
namespace ns_ActorMovementMessageMap_RegisterMessageHandler_CombatPathMovementMessage {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    __forceinline Object(const Object& rhs_) : m0((&rhs_.m0)[0]) {  }
    Object() {}
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10;
    uint8_t pad18[0x208];
    unsigned char m220;
};

struct Object3
{
    uint8_t pad0[0x18];
    void* m18;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    int8_t pad0[0x198];
    void* m198;
    __forceinline Object5(const Object5& rhs_) { m198 = (&rhs_.m198)[0]; memcpy(pad0, (&rhs_.pad0)[0], sizeof(pad0)); }
    Object5() {}
};

extern unsigned char ActorMovementMessageMap_MessageHandlerWrapper_vftable_CombatPathMovementMessage[];
__declspec(noalias) char BSTScatterTableKernel_SetAt_Actor(Object5*, void*, int, void*, void*, void*);
void* ActorMovementMessageMap_UnregisterMessageHandler_CombatPathMovementMessage(void*, Object*);
void* BSTScatterTableBase_Rehash_BSTFreeListElem(Object5*);
class CombatObjectBase
{
public:
    static unsigned int GenerateClassType(const char* apName);
};

extern unsigned int CombatPathMovementMessage_GetClassType_local_static_guard;
extern unsigned int CombatPathMovementMessage_GetClassType_uiclassType;
extern "C" void* BSCRC32_GenerateCRC_2(void*, int, int);

inline void Help_1(unsigned char& result6, Object5*& sub, int32_t& value10, int& tmp3, Object4*& tmp, NoOpFunctor& tmp4)
{
    result6 = BSTScatterTableKernel_SetAt_Actor(sub, (&sub->m198)[0], value10, &tmp3, &tmp, &tmp4);
}

static inline bool Pop(Object2* apArg1, Object4*& pfreeElem)
{
    while (_InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 1, 0) != 0)
    {
    }
    _mm_mfence();
    Object3* head = (&apArg1->m10)[0];
    bool bResult;

    if (head != 0)
    {
        void* __restrict value2 = (&head->m18)[0];
        pfreeElem = (Object4*)head;
        (&apArg1->m10)[0] = (Object3*)value2;
        (&head->m18)[0] = 0;
        bResult = true;
    }
    else
    {
        bResult = false;
        pfreeElem = 0;
    }
    _mm_mfence();
    _InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 0, 1);
    return bResult;
}
static __forceinline bool Cond_1(Object4* elem)
{
    return elem != 0;
}

unsigned char ActorMovementMessageMap_RegisterMessageHandler_CombatPathMovementMessage(Object2* apArg1, Object* apArg2)
{
    {
      Object4* pfreeElem;

      __declspec(align(16)) int tmp3;
      if ((&apArg2->m0)[0] != 0)
      {
          NoOpFunctor tmp4;
          ActorMovementMessageMap_UnregisterMessageHandler_CombatPathMovementMessage(apArg1, apArg2);
          int tmp2;
          if (Pop(apArg1, pfreeElem))
          {
              Object4* elem = pfreeElem;
              if (elem != 0)
              {
                  auto t2 = (float*)apArg2;
                  __m128 xmm0;
                  xmm0 = _mm_loadu_ps(t2);
                  (&elem->m0)[0] = ActorMovementMessageMap_MessageHandlerWrapper_vftable_CombatPathMovementMessage;
                  _mm_storeu_ps((float*)((uint8_t*)elem + 8), xmm0);
              }
              if (!(CombatPathMovementMessage_GetClassType_local_static_guard & 1))
              {
                  CombatPathMovementMessage_GetClassType_local_static_guard |= 1;
                  CombatPathMovementMessage_GetClassType_uiclassType = CombatObjectBase::GenerateClassType("CombatPathMovementMessage");
              }
              int result2 = CombatPathMovementMessage_GetClassType_uiclassType;
              tmp3 = result2;
              Object5* sub = (Object5*)&apArg1->m220;
              BSCRC32_GenerateCRC_2(&tmp2, result2, 0);
              int value10 = tmp2;
              unsigned char result4 = BSTScatterTableKernel_SetAt_Actor(sub, (&sub->m198)[0], tmp2, &tmp3, &pfreeElem, &tmp4);
              if (result4 != 0)
              {
                  return result4;
              } else {
                unsigned char result6;
                do
                {
                    BSTScatterTableBase_Rehash_BSTFreeListElem(sub);
                    Help_1(result6, sub, value10, tmp3, pfreeElem, tmp4);
                } while (result6 == 0);
                return result6;
              }
          }
      }
    }
    return 0;
}
}   // namespace ns_ActorMovementMessageMap_RegisterMessageHandler_CombatPathMovementMessage

// @f4 0x140ddc470  game/ai/movement/movementmessagemap.h:185
namespace ns_ActorMovementMessageMap_RegisterMessageHandler_MovementMessageActivateDoor {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    __forceinline Object(const Object& rhs_) : m0((&rhs_.m0)[0]) {  }
    Object() {}
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10;
    uint8_t pad18[0x208];
    unsigned char m220;
};

struct Object3
{
    uint8_t pad0[0x18];
    void* m18;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    int8_t pad0[0x198];
    void* m198;
    __forceinline Object5(const Object5& rhs_) { m198 = (&rhs_.m198)[0]; memcpy(pad0, (&rhs_.pad0)[0], sizeof(pad0)); }
    Object5() {}
};

extern unsigned char ActorMovementMessageMap_MessageHandlerWrapper_vftable_MovementMessageActivateDoor[];
__declspec(noalias) char BSTScatterTableKernel_SetAt_Actor(Object5*, void*, int, void*, void*, void*);
void* ActorMovementMessageMap_UnregisterMessageHandler_MovementMessageActivateDoor(void*, Object*);
void* BSTScatterTableBase_Rehash_BSTFreeListElem(Object5*);
int MovementMessageActivateDoor_GetClassType();
extern "C" void* BSCRC32_GenerateCRC_2(void*, int, int);

inline void Help_1(unsigned char& result6, Object5*& sub, int32_t& value10, int& tmp3, Object4*& tmp, NoOpFunctor& tmp4)
{
    result6 = BSTScatterTableKernel_SetAt_Actor(sub, (&sub->m198)[0], value10, &tmp3, &tmp, &tmp4);
}

static inline bool Pop(Object2* apArg1, Object4*& pfreeElem)
{
    while (_InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 1, 0) != 0)
    {
    }
    _mm_mfence();
    Object3* head = (&apArg1->m10)[0];
    bool bResult;

    if (head != 0)
    {
        void* __restrict value2 = (&head->m18)[0];
        pfreeElem = (Object4*)head;
        (&apArg1->m10)[0] = (Object3*)value2;
        (&head->m18)[0] = 0;
        bResult = true;
    }
    else
    {
        bResult = false;
        pfreeElem = 0;
    }
    _mm_mfence();
    _InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 0, 1);
    return bResult;
}
static __forceinline bool Cond_1(Object4* elem)
{
    return elem != 0;
}

unsigned char ActorMovementMessageMap_RegisterMessageHandler_MovementMessageActivateDoor(Object2* apArg1, Object* apArg2)
{
    {
      Object4* pfreeElem;

      __declspec(align(16)) int tmp3;
      if ((&apArg2->m0)[0] != 0)
      {
          NoOpFunctor tmp4;
          ActorMovementMessageMap_UnregisterMessageHandler_MovementMessageActivateDoor(apArg1, apArg2);
          int tmp2;
          if (Pop(apArg1, pfreeElem))
          {
              Object4* elem = pfreeElem;
              if (elem != 0)
              {
                  auto t2 = (float*)apArg2;
                  __m128 xmm0;
                  xmm0 = _mm_loadu_ps(t2);
                  (&elem->m0)[0] = ActorMovementMessageMap_MessageHandlerWrapper_vftable_MovementMessageActivateDoor;
                  _mm_storeu_ps((float*)((uint8_t*)elem + 8), xmm0);
              }
              int result2 = MovementMessageActivateDoor_GetClassType();
              tmp3 = result2;
              Object5* sub = (Object5*)&apArg1->m220;
              BSCRC32_GenerateCRC_2(&tmp2, result2, 0);
              int value10 = tmp2;
              unsigned char result4 = BSTScatterTableKernel_SetAt_Actor(sub, (&sub->m198)[0], tmp2, &tmp3, &pfreeElem, &tmp4);
              if (result4 != 0)
              {
                  return result4;
              } else {
                unsigned char result6;
                do
                {
                    BSTScatterTableBase_Rehash_BSTFreeListElem(sub);
                    Help_1(result6, sub, value10, tmp3, pfreeElem, tmp4);
                } while (result6 == 0);
                return result6;
              }
          }
      }
    }
    return 0;
}
}   // namespace ns_ActorMovementMessageMap_RegisterMessageHandler_MovementMessageActivateDoor

// @f4 0x140ddc5a0  game/ai/movement/movementmessagemap.h:185
namespace ns_ActorMovementMessageMap_RegisterMessageHandler_MovementMessageActorCollision {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    __forceinline Object(const Object& rhs_) : m0((&rhs_.m0)[0]) {  }
    Object() {}
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10;
    uint8_t pad18[0x208];
    unsigned char m220;
};

struct Object3
{
    uint8_t pad0[0x18];
    void* m18;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    int8_t pad0[0x198];
    void* m198;
    __forceinline Object5(const Object5& rhs_) { m198 = (&rhs_.m198)[0]; memcpy(pad0, (&rhs_.pad0)[0], sizeof(pad0)); }
    Object5() {}
};

extern unsigned char ActorMovementMessageMap_MessageHandlerWrapper_vftable_MovementMessageActorCollision[];
__declspec(noalias) char BSTScatterTableKernel_SetAt_Actor(Object5*, void*, int, void*, void*, void*);
void* ActorMovementMessageMap_UnregisterMessageHandler_MovementMessageActorCollision(void*, Object*);
void* BSTScatterTableBase_Rehash_BSTFreeListElem(Object5*);
int MovementMessageActorCollision_GetClassType();
extern "C" void* BSCRC32_GenerateCRC_2(void*, int, int);

inline void Help_1(unsigned char& result6, Object5*& sub, int32_t& value10, int& tmp3, Object4*& tmp, NoOpFunctor& tmp4)
{
    result6 = BSTScatterTableKernel_SetAt_Actor(sub, (&sub->m198)[0], value10, &tmp3, &tmp, &tmp4);
}

static inline bool Pop(Object2* apArg1, Object4*& pfreeElem)
{
    while (_InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 1, 0) != 0)
    {
    }
    _mm_mfence();
    Object3* head = (&apArg1->m10)[0];
    bool bResult;

    if (head != 0)
    {
        void* __restrict value2 = (&head->m18)[0];
        pfreeElem = (Object4*)head;
        (&apArg1->m10)[0] = (Object3*)value2;
        (&head->m18)[0] = 0;
        bResult = true;
    }
    else
    {
        bResult = false;
        pfreeElem = 0;
    }
    _mm_mfence();
    _InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 0, 1);
    return bResult;
}
static __forceinline bool Cond_1(Object4* elem)
{
    return elem != 0;
}

unsigned char ActorMovementMessageMap_RegisterMessageHandler_MovementMessageActorCollision(Object2* apArg1, Object* apArg2)
{
    {
      Object4* pfreeElem;

      __declspec(align(16)) int tmp3;
      if ((&apArg2->m0)[0] != 0)
      {
          NoOpFunctor tmp4;
          ActorMovementMessageMap_UnregisterMessageHandler_MovementMessageActorCollision(apArg1, apArg2);
          int tmp2;
          if (Pop(apArg1, pfreeElem))
          {
              Object4* elem = pfreeElem;
              if (elem != 0)
              {
                  auto t2 = (float*)apArg2;
                  __m128 xmm0;
                  xmm0 = _mm_loadu_ps(t2);
                  (&elem->m0)[0] = ActorMovementMessageMap_MessageHandlerWrapper_vftable_MovementMessageActorCollision;
                  _mm_storeu_ps((float*)((uint8_t*)elem + 8), xmm0);
              }
              int result2 = MovementMessageActorCollision_GetClassType();
              tmp3 = result2;
              Object5* sub = (Object5*)&apArg1->m220;
              BSCRC32_GenerateCRC_2(&tmp2, result2, 0);
              int value10 = tmp2;
              unsigned char result4 = BSTScatterTableKernel_SetAt_Actor(sub, (&sub->m198)[0], tmp2, &tmp3, &pfreeElem, &tmp4);
              if (result4 != 0)
              {
                  return result4;
              } else {
                unsigned char result6;
                do
                {
                    BSTScatterTableBase_Rehash_BSTFreeListElem(sub);
                    Help_1(result6, sub, value10, tmp3, pfreeElem, tmp4);
                } while (result6 == 0);
                return result6;
              }
          }
      }
    }
    return 0;
}
}   // namespace ns_ActorMovementMessageMap_RegisterMessageHandler_MovementMessageActorCollision

// @f4 0x140ddc6d0  game/ai/movement/movementmessagemap.h:185
namespace ns_ActorMovementMessageMap_RegisterMessageHandler_MovementMessageApproachingDoor {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    __forceinline Object(const Object& rhs_) : m0((&rhs_.m0)[0]) {  }
    Object() {}
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10;
    uint8_t pad18[0x208];
    unsigned char m220;
};

struct Object3
{
    uint8_t pad0[0x18];
    void* m18;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    int8_t pad0[0x198];
    void* m198;
    __forceinline Object5(const Object5& rhs_) { m198 = (&rhs_.m198)[0]; memcpy(pad0, (&rhs_.pad0)[0], sizeof(pad0)); }
    Object5() {}
};

extern unsigned char ActorMovementMessageMap_MessageHandlerWrapper_vftable_MovementMessageApproachingDoor[];
__declspec(noalias) char BSTScatterTableKernel_SetAt_Actor(Object5*, void*, int, void*, void*, void*);
void* ActorMovementMessageMap_UnregisterMessageHandler_MovementMessageApproachingDoor(void*, Object*);
void* BSTScatterTableBase_Rehash_BSTFreeListElem(Object5*);
int MovementMessageApproachingDoor_GetClassType();
extern "C" void* BSCRC32_GenerateCRC_2(void*, int, int);

inline void Help_1(unsigned char& result6, Object5*& sub, int32_t& value10, int& tmp3, Object4*& tmp, NoOpFunctor& tmp4)
{
    result6 = BSTScatterTableKernel_SetAt_Actor(sub, (&sub->m198)[0], value10, &tmp3, &tmp, &tmp4);
}

static inline bool Pop(Object2* apArg1, Object4*& pfreeElem)
{
    while (_InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 1, 0) != 0)
    {
    }
    _mm_mfence();
    Object3* head = (&apArg1->m10)[0];
    bool bResult;

    if (head != 0)
    {
        void* __restrict value2 = (&head->m18)[0];
        pfreeElem = (Object4*)head;
        (&apArg1->m10)[0] = (Object3*)value2;
        (&head->m18)[0] = 0;
        bResult = true;
    }
    else
    {
        bResult = false;
        pfreeElem = 0;
    }
    _mm_mfence();
    _InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 0, 1);
    return bResult;
}
static __forceinline bool Cond_1(Object4* elem)
{
    return elem != 0;
}

unsigned char ActorMovementMessageMap_RegisterMessageHandler_MovementMessageApproachingDoor(Object2* apArg1, Object* apArg2)
{
    {
      Object4* pfreeElem;

      __declspec(align(16)) int tmp3;
      if ((&apArg2->m0)[0] != 0)
      {
          NoOpFunctor tmp4;
          ActorMovementMessageMap_UnregisterMessageHandler_MovementMessageApproachingDoor(apArg1, apArg2);
          int tmp2;
          if (Pop(apArg1, pfreeElem))
          {
              Object4* elem = pfreeElem;
              if (elem != 0)
              {
                  auto t2 = (float*)apArg2;
                  __m128 xmm0;
                  xmm0 = _mm_loadu_ps(t2);
                  (&elem->m0)[0] = ActorMovementMessageMap_MessageHandlerWrapper_vftable_MovementMessageApproachingDoor;
                  _mm_storeu_ps((float*)((uint8_t*)elem + 8), xmm0);
              }
              int result2 = MovementMessageApproachingDoor_GetClassType();
              tmp3 = result2;
              Object5* sub = (Object5*)&apArg1->m220;
              BSCRC32_GenerateCRC_2(&tmp2, result2, 0);
              int value10 = tmp2;
              unsigned char result4 = BSTScatterTableKernel_SetAt_Actor(sub, (&sub->m198)[0], tmp2, &tmp3, &pfreeElem, &tmp4);
              if (result4 != 0)
              {
                  return result4;
              } else {
                unsigned char result6;
                do
                {
                    BSTScatterTableBase_Rehash_BSTFreeListElem(sub);
                    Help_1(result6, sub, value10, tmp3, pfreeElem, tmp4);
                } while (result6 == 0);
                return result6;
              }
          }
      }
    }
    return 0;
}
}   // namespace ns_ActorMovementMessageMap_RegisterMessageHandler_MovementMessageApproachingDoor

// @f4 0x140ddc800  game/ai/movement/movementmessagemap.h:185
namespace ns_ActorMovementMessageMap_16_RegisterMessageHandler_MovementMessageBlocked {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    __forceinline Object(const Object& rhs_) : m0((&rhs_.m0)[0]) {  }
    Object() {}
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10;
    uint8_t pad18[0x208];
    unsigned char m220;
};

struct Object3
{
    uint8_t pad0[0x18];
    void* m18;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    int8_t pad0[0x198];
    void* m198;
    __forceinline Object5(const Object5& rhs_) { m198 = (&rhs_.m198)[0]; memcpy(pad0, (&rhs_.pad0)[0], sizeof(pad0)); }
    Object5() {}
};

extern unsigned char ActorMovementMessageMap_MessageHandlerWrapper_vftable_MovementMessageBlocked[];
__declspec(noalias) char BSTScatterTableKernel_SetAt_Actor(Object5*, void*, int, void*, void*, void*);
void* ActorMovementMessageMap_UnregisterMessageHandler_MovementMessageBlocked(void*, Object*);
void* BSTScatterTableBase_Rehash_BSTFreeListElem(Object5*);
int MovementMessageBlocked_GetClassType();
extern "C" void* BSCRC32_GenerateCRC_2(void*, int, int);

inline void Help_1(unsigned char& result6, Object5*& sub, int32_t& value10, int& tmp3, Object4*& tmp, NoOpFunctor& tmp4)
{
    result6 = BSTScatterTableKernel_SetAt_Actor(sub, (&sub->m198)[0], value10, &tmp3, &tmp, &tmp4);
}

static inline bool Pop(Object2* apArg1, Object4*& pfreeElem)
{
    while (_InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 1, 0) != 0)
    {
    }
    _mm_mfence();
    Object3* head = (&apArg1->m10)[0];
    bool bResult;

    if (head != 0)
    {
        void* __restrict value2 = (&head->m18)[0];
        pfreeElem = (Object4*)head;
        (&apArg1->m10)[0] = (Object3*)value2;
        (&head->m18)[0] = 0;
        bResult = true;
    }
    else
    {
        bResult = false;
        pfreeElem = 0;
    }
    _mm_mfence();
    _InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 0, 1);
    return bResult;
}
static __forceinline bool Cond_1(Object4* elem)
{
    return elem != 0;
}

unsigned char ActorMovementMessageMap_16_RegisterMessageHandler_MovementMessageBlocked(Object2* apArg1, Object* apArg2)
{
    {
      Object4* pfreeElem;

      __declspec(align(16)) int tmp3;
      if ((&apArg2->m0)[0] != 0)
      {
          NoOpFunctor tmp4;
          ActorMovementMessageMap_UnregisterMessageHandler_MovementMessageBlocked(apArg1, apArg2);
          int tmp2;
          if (Pop(apArg1, pfreeElem))
          {
              Object4* elem = pfreeElem;
              if (elem != 0)
              {
                  auto t2 = (float*)apArg2;
                  __m128 xmm0;
                  xmm0 = _mm_loadu_ps(t2);
                  (&elem->m0)[0] = ActorMovementMessageMap_MessageHandlerWrapper_vftable_MovementMessageBlocked;
                  _mm_storeu_ps((float*)((uint8_t*)elem + 8), xmm0);
              }
              int result2 = MovementMessageBlocked_GetClassType();
              tmp3 = result2;
              Object5* sub = (Object5*)&apArg1->m220;
              BSCRC32_GenerateCRC_2(&tmp2, result2, 0);
              int value10 = tmp2;
              unsigned char result4 = BSTScatterTableKernel_SetAt_Actor(sub, (&sub->m198)[0], tmp2, &tmp3, &pfreeElem, &tmp4);
              if (result4 != 0)
              {
                  return result4;
              } else {
                unsigned char result6;
                do
                {
                    BSTScatterTableBase_Rehash_BSTFreeListElem(sub);
                    Help_1(result6, sub, value10, tmp3, pfreeElem, tmp4);
                } while (result6 == 0);
                return result6;
              }
          }
      }
    }
    return 0;
}
}   // namespace ns_ActorMovementMessageMap_16_RegisterMessageHandler_MovementMessageBlocked

// @f4 0x140ddc930  game/ai/movement/movementmessagemap.h:185
namespace ns_ActorMovementMessageMap_RegisterMessageHandler_MovementMessageFreezeDirection {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    __forceinline Object(const Object& rhs_) : m0((&rhs_.m0)[0]) {  }
    Object() {}
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10;
    uint8_t pad18[0x208];
    unsigned char m220;
};

struct Object3
{
    uint8_t pad0[0x18];
    void* m18;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    int8_t pad0[0x198];
    void* m198;
    __forceinline Object5(const Object5& rhs_) { m198 = (&rhs_.m198)[0]; memcpy(pad0, (&rhs_.pad0)[0], sizeof(pad0)); }
    Object5() {}
};

extern unsigned char ActorMovementMessageMap_MessageHandlerWrapper_vftable_MovementMessageFreezeDirection[];
__declspec(noalias) char BSTScatterTableKernel_SetAt_Actor(Object5*, void*, int, void*, void*, void*);
void* ActorMovementMessageMap_UnregisterMessageHandler_MovementMessageFreezeDirection(void*, Object*);
void* BSTScatterTableBase_Rehash_BSTFreeListElem(Object5*);
int MovementMessageFreezeDirection_GetClassType();
extern "C" void* BSCRC32_GenerateCRC_2(void*, int, int);

inline void Help_1(unsigned char& result6, Object5*& sub, int32_t& value10, int& tmp3, Object4*& tmp, NoOpFunctor& tmp4)
{
    result6 = BSTScatterTableKernel_SetAt_Actor(sub, (&sub->m198)[0], value10, &tmp3, &tmp, &tmp4);
}

static inline bool Pop(Object2* apArg1, Object4*& pfreeElem)
{
    while (_InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 1, 0) != 0)
    {
    }
    _mm_mfence();
    Object3* head = (&apArg1->m10)[0];
    bool bResult;

    if (head != 0)
    {
        void* __restrict value2 = (&head->m18)[0];
        pfreeElem = (Object4*)head;
        (&apArg1->m10)[0] = (Object3*)value2;
        (&head->m18)[0] = 0;
        bResult = true;
    }
    else
    {
        bResult = false;
        pfreeElem = 0;
    }
    _mm_mfence();
    _InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 0, 1);
    return bResult;
}
static __forceinline bool Cond_1(Object4* elem)
{
    return elem != 0;
}

unsigned char ActorMovementMessageMap_RegisterMessageHandler_MovementMessageFreezeDirection(Object2* apArg1, Object* apArg2)
{
    {
      Object4* pfreeElem;

      __declspec(align(16)) int tmp3;
      if ((&apArg2->m0)[0] != 0)
      {
          NoOpFunctor tmp4;
          ActorMovementMessageMap_UnregisterMessageHandler_MovementMessageFreezeDirection(apArg1, apArg2);
          int tmp2;
          if (Pop(apArg1, pfreeElem))
          {
              Object4* elem = pfreeElem;
              if (elem != 0)
              {
                  auto t2 = (float*)apArg2;
                  __m128 xmm0;
                  xmm0 = _mm_loadu_ps(t2);
                  (&elem->m0)[0] = ActorMovementMessageMap_MessageHandlerWrapper_vftable_MovementMessageFreezeDirection;
                  _mm_storeu_ps((float*)((uint8_t*)elem + 8), xmm0);
              }
              int result2 = MovementMessageFreezeDirection_GetClassType();
              tmp3 = result2;
              Object5* sub = (Object5*)&apArg1->m220;
              BSCRC32_GenerateCRC_2(&tmp2, result2, 0);
              int value10 = tmp2;
              unsigned char result4 = BSTScatterTableKernel_SetAt_Actor(sub, (&sub->m198)[0], tmp2, &tmp3, &pfreeElem, &tmp4);
              if (result4 != 0)
              {
                  return result4;
              } else {
                unsigned char result6;
                do
                {
                    BSTScatterTableBase_Rehash_BSTFreeListElem(sub);
                    Help_1(result6, sub, value10, tmp3, pfreeElem, tmp4);
                } while (result6 == 0);
                return result6;
              }
          }
      }
    }
    return 0;
}
}   // namespace ns_ActorMovementMessageMap_RegisterMessageHandler_MovementMessageFreezeDirection

// @f4 0x140ddca60  game/ai/movement/movementmessagemap.h:185
namespace ns_ActorMovementMessageMap_16_RegisterMessageHandler_MovementMessageJump {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    __forceinline Object(const Object& rhs_) : m0((&rhs_.m0)[0]) {  }
    Object() {}
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10;
    uint8_t pad18[0x208];
    unsigned char m220;
};

struct Object3
{
    uint8_t pad0[0x18];
    void* m18;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    int8_t pad0[0x198];
    void* m198;
    __forceinline Object5(const Object5& rhs_) { m198 = (&rhs_.m198)[0]; memcpy(pad0, (&rhs_.pad0)[0], sizeof(pad0)); }
    Object5() {}
};

extern unsigned char ActorMovementMessageMap_MessageHandlerWrapper_vftable_MovementMessageJump[];
__declspec(noalias) char BSTScatterTableKernel_SetAt_Actor(Object5*, void*, int, void*, void*, void*);
void* ActorMovementMessageMap_16_UnregisterMessageHandler_MovementMessageJump(void*, Object*);
void* BSTScatterTableBase_Rehash_BSTFreeListElem(Object5*);
int MovementMessageJump_GetClassType();
extern "C" void* BSCRC32_GenerateCRC_2(void*, int, int);

inline void Help_1(unsigned char& result6, Object5*& sub, int32_t& value10, int& tmp3, Object4*& tmp, NoOpFunctor& tmp4)
{
    result6 = BSTScatterTableKernel_SetAt_Actor(sub, (&sub->m198)[0], value10, &tmp3, &tmp, &tmp4);
}

static inline bool Pop(Object2* apArg1, Object4*& pfreeElem)
{
    while (_InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 1, 0) != 0)
    {
    }
    _mm_mfence();
    Object3* head = (&apArg1->m10)[0];
    bool bResult;

    if (head != 0)
    {
        void* __restrict value2 = (&head->m18)[0];
        pfreeElem = (Object4*)head;
        (&apArg1->m10)[0] = (Object3*)value2;
        (&head->m18)[0] = 0;
        bResult = true;
    }
    else
    {
        bResult = false;
        pfreeElem = 0;
    }
    _mm_mfence();
    _InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 0, 1);
    return bResult;
}
static __forceinline bool Cond_1(Object4* elem)
{
    return elem != 0;
}

unsigned char ActorMovementMessageMap_16_RegisterMessageHandler_MovementMessageJump(Object2* apArg1, Object* apArg2)
{
    {
      Object4* pfreeElem;

      __declspec(align(16)) int tmp3;
      if ((&apArg2->m0)[0] != 0)
      {
          NoOpFunctor tmp4;
          ActorMovementMessageMap_16_UnregisterMessageHandler_MovementMessageJump(apArg1, apArg2);
          int tmp2;
          if (Pop(apArg1, pfreeElem))
          {
              Object4* elem = pfreeElem;
              if (elem != 0)
              {
                  auto t2 = (float*)apArg2;
                  __m128 xmm0;
                  xmm0 = _mm_loadu_ps(t2);
                  (&elem->m0)[0] = ActorMovementMessageMap_MessageHandlerWrapper_vftable_MovementMessageJump;
                  _mm_storeu_ps((float*)((uint8_t*)elem + 8), xmm0);
              }
              int result2 = MovementMessageJump_GetClassType();
              tmp3 = result2;
              Object5* sub = (Object5*)&apArg1->m220;
              BSCRC32_GenerateCRC_2(&tmp2, result2, 0);
              int value10 = tmp2;
              unsigned char result4 = BSTScatterTableKernel_SetAt_Actor(sub, (&sub->m198)[0], tmp2, &tmp3, &pfreeElem, &tmp4);
              if (result4 != 0)
              {
                  return result4;
              } else {
                unsigned char result6;
                do
                {
                    BSTScatterTableBase_Rehash_BSTFreeListElem(sub);
                    Help_1(result6, sub, value10, tmp3, pfreeElem, tmp4);
                } while (result6 == 0);
                return result6;
              }
          }
      }
    }
    return 0;
}
}   // namespace ns_ActorMovementMessageMap_16_RegisterMessageHandler_MovementMessageJump

// @f4 0x140ddcb90  game/ai/movement/movementmessagemap.h:185
namespace ns_ActorMovementMessageMap_16_RegisterMessageHandler_MovementMessageNewPath {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    __forceinline Object(const Object& rhs_) : m0((&rhs_.m0)[0]) {  }
    Object() {}
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10;
    uint8_t pad18[0x208];
    unsigned char m220;
};

struct Object3
{
    uint8_t pad0[0x18];
    void* m18;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    int8_t pad0[0x198];
    void* m198;
    __forceinline Object5(const Object5& rhs_) { m198 = (&rhs_.m198)[0]; memcpy(pad0, (&rhs_.pad0)[0], sizeof(pad0)); }
    Object5() {}
};

extern unsigned char ActorMovementMessageMap_MessageHandlerWrapper_vftable_MovementMessageNewPath[];
__declspec(noalias) char BSTScatterTableKernel_SetAt_Actor(Object5*, void*, int, void*, void*, void*);
void* ActorMovementMessageMap_UnregisterMessageHandler_MovementMessageNewPath(void*, Object*);
void* BSTScatterTableBase_Rehash_BSTFreeListElem(Object5*);
namespace BSCRC32
{
    enum ForceCaseMode
    {
        kForceCaseNone = 0
    };
    unsigned int GenerateCRC(unsigned int& auiCRC, const char* __restrict apString, ForceCaseMode aeMode, unsigned int auiSeed);
}

extern unsigned int MovementMessageNewPath_GetClassType_icrc;
extern "C" void* BSCRC32_GenerateCRC_2(void*, int, int);

inline void Help_1(unsigned char& result6, Object5*& sub, int32_t& value10, int& tmp3, Object4*& tmp, NoOpFunctor& tmp4)
{
    result6 = BSTScatterTableKernel_SetAt_Actor(sub, (&sub->m198)[0], value10, &tmp3, &tmp, &tmp4);
}

static inline bool Pop(Object2* apArg1, Object4*& pfreeElem)
{
    while (_InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 1, 0) != 0)
    {
    }
    _mm_mfence();
    Object3* head = (&apArg1->m10)[0];
    bool bResult;

    if (head != 0)
    {
        void* __restrict value2 = (&head->m18)[0];
        pfreeElem = (Object4*)head;
        (&apArg1->m10)[0] = (Object3*)value2;
        (&head->m18)[0] = 0;
        bResult = true;
    }
    else
    {
        bResult = false;
        pfreeElem = 0;
    }
    _mm_mfence();
    _InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 0, 1);
    return bResult;
}
static __forceinline bool Cond_1(Object4* elem)
{
    return elem != 0;
}

unsigned char ActorMovementMessageMap_16_RegisterMessageHandler_MovementMessageNewPath(Object2* apArg1, Object* apArg2)
{
    {
      Object4* pfreeElem;

      __declspec(align(16)) int tmp3;
      if ((&apArg2->m0)[0] != 0)
      {
          NoOpFunctor tmp4;
          ActorMovementMessageMap_UnregisterMessageHandler_MovementMessageNewPath(apArg1, apArg2);
          int tmp2;
          if (Pop(apArg1, pfreeElem))
          {
              Object4* elem = pfreeElem;
              if (elem != 0)
              {
                  auto t2 = (float*)apArg2;
                  __m128 xmm0;
                  xmm0 = _mm_loadu_ps(t2);
                  (&elem->m0)[0] = ActorMovementMessageMap_MessageHandlerWrapper_vftable_MovementMessageNewPath;
                  _mm_storeu_ps((float*)((uint8_t*)elem + 8), xmm0);
              }
              if (MovementMessageNewPath_GetClassType_icrc == 0)
                  BSCRC32::GenerateCRC(MovementMessageNewPath_GetClassType_icrc, "MovementMessageNewPath", BSCRC32::kForceCaseNone, 0);
              int result2 = MovementMessageNewPath_GetClassType_icrc;
              tmp3 = result2;
              Object5* sub = (Object5*)&apArg1->m220;
              BSCRC32_GenerateCRC_2(&tmp2, result2, 0);
              int value10 = tmp2;
              unsigned char result4 = BSTScatterTableKernel_SetAt_Actor(sub, (&sub->m198)[0], tmp2, &tmp3, &pfreeElem, &tmp4);
              if (result4 != 0)
              {
                  return result4;
              } else {
                unsigned char result6;
                do
                {
                    BSTScatterTableBase_Rehash_BSTFreeListElem(sub);
                    Help_1(result6, sub, value10, tmp3, pfreeElem, tmp4);
                } while (result6 == 0);
                return result6;
              }
          }
      }
    }
    return 0;
}
}   // namespace ns_ActorMovementMessageMap_16_RegisterMessageHandler_MovementMessageNewPath

// @f4 0x140ddcce0  game/ai/movement/movementmessagemap.h:185
namespace ns_ActorMovementMessageMap_RegisterMessageHandler_MovementMessagePathComplete {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    __forceinline Object(const Object& rhs_) : m0((&rhs_.m0)[0]) {  }
    Object() {}
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10;
    uint8_t pad18[0x208];
    unsigned char m220;
};

struct Object3
{
    uint8_t pad0[0x18];
    void* m18;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    int8_t pad0[0x198];
    void* m198;
    __forceinline Object5(const Object5& rhs_) { m198 = (&rhs_.m198)[0]; memcpy(pad0, (&rhs_.pad0)[0], sizeof(pad0)); }
    Object5() {}
};

extern unsigned char ActorMovementMessageMap_MessageHandlerWrapper_vftable_MovementMessagePathComplete[];
__declspec(noalias) char BSTScatterTableKernel_SetAt_Actor(Object5*, void*, int, void*, void*, void*);
void* ActorMovementMessageMap_UnregisterMessageHandler_MovementMessagePathComplete(void*, Object*);
void* BSTScatterTableBase_Rehash_BSTFreeListElem(Object5*);
namespace BSCRC32
{
    enum ForceCaseMode
    {
        kForceCaseNone = 0
    };
    unsigned int GenerateCRC(unsigned int& auiCRC, const char* __restrict apString, ForceCaseMode aeMode, unsigned int auiSeed);
}

extern unsigned int MovementMessagePathComplete_GetClassType_icrc;
extern "C" void* BSCRC32_GenerateCRC_2(void*, int, int);

inline void Help_1(unsigned char& result6, Object5*& sub, int32_t& value10, int& tmp3, Object4*& tmp, NoOpFunctor& tmp4)
{
    result6 = BSTScatterTableKernel_SetAt_Actor(sub, (&sub->m198)[0], value10, &tmp3, &tmp, &tmp4);
}

static inline bool Pop(Object2* apArg1, Object4*& pfreeElem)
{
    while (_InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 1, 0) != 0)
    {
    }
    _mm_mfence();
    Object3* head = (&apArg1->m10)[0];
    bool bResult;

    if (head != 0)
    {
        void* __restrict value2 = (&head->m18)[0];
        pfreeElem = (Object4*)head;
        (&apArg1->m10)[0] = (Object3*)value2;
        (&head->m18)[0] = 0;
        bResult = true;
    }
    else
    {
        bResult = false;
        pfreeElem = 0;
    }
    _mm_mfence();
    _InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 0, 1);
    return bResult;
}
static __forceinline bool Cond_1(Object4* elem)
{
    return elem != 0;
}

unsigned char ActorMovementMessageMap_RegisterMessageHandler_MovementMessagePathComplete(Object2* apArg1, Object* apArg2)
{
    {
      Object4* pfreeElem;

      __declspec(align(16)) int tmp3;
      if ((&apArg2->m0)[0] != 0)
      {
          NoOpFunctor tmp4;
          ActorMovementMessageMap_UnregisterMessageHandler_MovementMessagePathComplete(apArg1, apArg2);
          int tmp2;
          if (Pop(apArg1, pfreeElem))
          {
              Object4* elem = pfreeElem;
              if (elem != 0)
              {
                  auto t2 = (float*)apArg2;
                  __m128 xmm0;
                  xmm0 = _mm_loadu_ps(t2);
                  (&elem->m0)[0] = ActorMovementMessageMap_MessageHandlerWrapper_vftable_MovementMessagePathComplete;
                  _mm_storeu_ps((float*)((uint8_t*)elem + 8), xmm0);
              }
              if (MovementMessagePathComplete_GetClassType_icrc == 0)
                  BSCRC32::GenerateCRC(MovementMessagePathComplete_GetClassType_icrc, "MovementMessagePathComplete", BSCRC32::kForceCaseNone, 0);
              int result2 = MovementMessagePathComplete_GetClassType_icrc;
              tmp3 = result2;
              Object5* sub = (Object5*)&apArg1->m220;
              BSCRC32_GenerateCRC_2(&tmp2, result2, 0);
              int value10 = tmp2;
              unsigned char result4 = BSTScatterTableKernel_SetAt_Actor(sub, (&sub->m198)[0], tmp2, &tmp3, &pfreeElem, &tmp4);
              if (result4 != 0)
              {
                  return result4;
              } else {
                unsigned char result6;
                do
                {
                    BSTScatterTableBase_Rehash_BSTFreeListElem(sub);
                    Help_1(result6, sub, value10, tmp3, pfreeElem, tmp4);
                } while (result6 == 0);
                return result6;
              }
          }
      }
    }
    return 0;
}
}   // namespace ns_ActorMovementMessageMap_RegisterMessageHandler_MovementMessagePathComplete

// @f4 0x140ddce30  game/ai/movement/movementmessagemap.h:185
namespace ns_ActorMovementMessageMap_RegisterMessageHandler_MovementMessagePathFailed {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    __forceinline Object(const Object& rhs_) : m0((&rhs_.m0)[0]) {  }
    Object() {}
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10;
    uint8_t pad18[0x208];
    unsigned char m220;
};

struct Object3
{
    uint8_t pad0[0x18];
    void* m18;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    int8_t pad0[0x198];
    void* m198;
    __forceinline Object5(const Object5& rhs_) { m198 = (&rhs_.m198)[0]; memcpy(pad0, (&rhs_.pad0)[0], sizeof(pad0)); }
    Object5() {}
};

extern unsigned char ActorMovementMessageMap_MessageHandlerWrapper_vftable_MovementMessagePathFailed[];
__declspec(noalias) char BSTScatterTableKernel_SetAt_Actor(Object5*, void*, int, void*, void*, void*);
void* ActorMovementMessageMap_UnregisterMessageHandler_MovementMessagePathFailed(void*, Object*);
void* BSTScatterTableBase_Rehash_BSTFreeListElem(Object5*);
namespace BSCRC32
{
    enum ForceCaseMode
    {
        kForceCaseNone = 0
    };
    unsigned int GenerateCRC(unsigned int& auiCRC, const char* __restrict apString, ForceCaseMode aeMode, unsigned int auiSeed);
}

extern unsigned int MovementMessagePathFailed_GetClassType_icrc;
extern "C" void* BSCRC32_GenerateCRC_2(void*, int, int);

inline void Help_1(unsigned char& result6, Object5*& sub, int32_t& value10, int& tmp3, Object4*& tmp, NoOpFunctor& tmp4)
{
    result6 = BSTScatterTableKernel_SetAt_Actor(sub, (&sub->m198)[0], value10, &tmp3, &tmp, &tmp4);
}

static inline bool Pop(Object2* apArg1, Object4*& pfreeElem)
{
    while (_InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 1, 0) != 0)
    {
    }
    _mm_mfence();
    Object3* head = (&apArg1->m10)[0];
    bool bResult;

    if (head != 0)
    {
        void* __restrict value2 = (&head->m18)[0];
        pfreeElem = (Object4*)head;
        (&apArg1->m10)[0] = (Object3*)value2;
        (&head->m18)[0] = 0;
        bResult = true;
    }
    else
    {
        bResult = false;
        pfreeElem = 0;
    }
    _mm_mfence();
    _InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 0, 1);
    return bResult;
}
static __forceinline bool Cond_1(Object4* elem)
{
    return elem != 0;
}

unsigned char ActorMovementMessageMap_RegisterMessageHandler_MovementMessagePathFailed(Object2* apArg1, Object* apArg2)
{
    {
      Object4* pfreeElem;

      __declspec(align(16)) int tmp3;
      if ((&apArg2->m0)[0] != 0)
      {
          NoOpFunctor tmp4;
          ActorMovementMessageMap_UnregisterMessageHandler_MovementMessagePathFailed(apArg1, apArg2);
          int tmp2;
          if (Pop(apArg1, pfreeElem))
          {
              Object4* elem = pfreeElem;
              if (elem != 0)
              {
                  auto t2 = (float*)apArg2;
                  __m128 xmm0;
                  xmm0 = _mm_loadu_ps(t2);
                  (&elem->m0)[0] = ActorMovementMessageMap_MessageHandlerWrapper_vftable_MovementMessagePathFailed;
                  _mm_storeu_ps((float*)((uint8_t*)elem + 8), xmm0);
              }
              if (MovementMessagePathFailed_GetClassType_icrc == 0)
                  BSCRC32::GenerateCRC(MovementMessagePathFailed_GetClassType_icrc, "MovementMessagePathFailed", BSCRC32::kForceCaseNone, 0);
              int result2 = MovementMessagePathFailed_GetClassType_icrc;
              tmp3 = result2;
              Object5* sub = (Object5*)&apArg1->m220;
              BSCRC32_GenerateCRC_2(&tmp2, result2, 0);
              int value10 = tmp2;
              unsigned char result4 = BSTScatterTableKernel_SetAt_Actor(sub, (&sub->m198)[0], tmp2, &tmp3, &pfreeElem, &tmp4);
              if (result4 != 0)
              {
                  return result4;
              } else {
                unsigned char result6;
                do
                {
                    BSTScatterTableBase_Rehash_BSTFreeListElem(sub);
                    Help_1(result6, sub, value10, tmp3, pfreeElem, tmp4);
                } while (result6 == 0);
                return result6;
              }
          }
      }
    }
    return 0;
}
}   // namespace ns_ActorMovementMessageMap_RegisterMessageHandler_MovementMessagePathFailed

// @f4 0x140ddcf80  game/ai/movement/movementmessagemap.h:185
namespace ns_ActorMovementMessageMap_RegisterMessageHandler_MovementMessagePlayIdle {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    __forceinline Object(const Object& rhs_) : m0((&rhs_.m0)[0]) {  }
    Object() {}
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10;
    uint8_t pad18[0x208];
    unsigned char m220;
};

struct Object3
{
    uint8_t pad0[0x18];
    void* m18;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    int8_t pad0[0x198];
    void* m198;
    __forceinline Object5(const Object5& rhs_) { m198 = (&rhs_.m198)[0]; memcpy(pad0, (&rhs_.pad0)[0], sizeof(pad0)); }
    Object5() {}
};

extern unsigned char ActorMovementMessageMap_MessageHandlerWrapper_vftable_MovementMessagePlayIdle[];
__declspec(noalias) char BSTScatterTableKernel_SetAt_Actor(Object5*, void*, int, void*, void*, void*);
void* ActorMovementMessageMap_UnregisterMessageHandler_MovementMessagePlayIdle(void*, Object*);
void* BSTScatterTableBase_Rehash_BSTFreeListElem(Object5*);
int MovementMessagePlayIdle_GetClassType();
extern "C" void* BSCRC32_GenerateCRC_2(void*, int, int);

inline void Help_1(unsigned char& result6, Object5*& sub, int32_t& value10, int& tmp3, Object4*& tmp, NoOpFunctor& tmp4)
{
    result6 = BSTScatterTableKernel_SetAt_Actor(sub, (&sub->m198)[0], value10, &tmp3, &tmp, &tmp4);
}

static inline bool Pop(Object2* apArg1, Object4*& pfreeElem)
{
    while (_InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 1, 0) != 0)
    {
    }
    _mm_mfence();
    Object3* head = (&apArg1->m10)[0];
    bool bResult;

    if (head != 0)
    {
        void* __restrict value2 = (&head->m18)[0];
        pfreeElem = (Object4*)head;
        (&apArg1->m10)[0] = (Object3*)value2;
        (&head->m18)[0] = 0;
        bResult = true;
    }
    else
    {
        bResult = false;
        pfreeElem = 0;
    }
    _mm_mfence();
    _InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 0, 1);
    return bResult;
}
static __forceinline bool Cond_1(Object4* elem)
{
    return elem != 0;
}

unsigned char ActorMovementMessageMap_RegisterMessageHandler_MovementMessagePlayIdle(Object2* apArg1, Object* apArg2)
{
    {
      Object4* pfreeElem;

      __declspec(align(16)) int tmp3;
      if ((&apArg2->m0)[0] != 0)
      {
          NoOpFunctor tmp4;
          ActorMovementMessageMap_UnregisterMessageHandler_MovementMessagePlayIdle(apArg1, apArg2);
          int tmp2;
          if (Pop(apArg1, pfreeElem))
          {
              Object4* elem = pfreeElem;
              if (elem != 0)
              {
                  auto t2 = (float*)apArg2;
                  __m128 xmm0;
                  xmm0 = _mm_loadu_ps(t2);
                  (&elem->m0)[0] = ActorMovementMessageMap_MessageHandlerWrapper_vftable_MovementMessagePlayIdle;
                  _mm_storeu_ps((float*)((uint8_t*)elem + 8), xmm0);
              }
              int result2 = MovementMessagePlayIdle_GetClassType();
              tmp3 = result2;
              Object5* sub = (Object5*)&apArg1->m220;
              BSCRC32_GenerateCRC_2(&tmp2, result2, 0);
              int value10 = tmp2;
              unsigned char result4 = BSTScatterTableKernel_SetAt_Actor(sub, (&sub->m198)[0], tmp2, &tmp3, &pfreeElem, &tmp4);
              if (result4 != 0)
              {
                  return result4;
              } else {
                unsigned char result6;
                do
                {
                    BSTScatterTableBase_Rehash_BSTFreeListElem(sub);
                    Help_1(result6, sub, value10, tmp3, pfreeElem, tmp4);
                } while (result6 == 0);
                return result6;
              }
          }
      }
    }
    return 0;
}
}   // namespace ns_ActorMovementMessageMap_RegisterMessageHandler_MovementMessagePlayIdle

// @f4 0x140ddd0b0  game/ai/movement/movementmessagemap.h:185
namespace ns_ActorMovementMessageMap_RegisterMessageHandler_MovementMessageSetStaticPath {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    __forceinline Object(const Object& rhs_) : m0((&rhs_.m0)[0]) {  }
    Object() {}
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10;
    uint8_t pad18[0x208];
    unsigned char m220;
};

struct Object3
{
    uint8_t pad0[0x18];
    void* m18;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    int8_t pad0[0x198];
    void* m198;
    __forceinline Object5(const Object5& rhs_) { m198 = (&rhs_.m198)[0]; memcpy(pad0, (&rhs_.pad0)[0], sizeof(pad0)); }
    Object5() {}
};

extern unsigned char ActorMovementMessageMap_MessageHandlerWrapper_vftable_MovementMessageSetStaticPath[];
__declspec(noalias) char BSTScatterTableKernel_SetAt_Actor(Object5*, void*, int, void*, void*, void*);
void* ActorMovementMessageMap_UnregisterMessageHandler_MovementMessageSetStaticPath(void*, Object*);
void* BSTScatterTableBase_Rehash_BSTFreeListElem(Object5*);
int MovementMessageSetStaticPath_GetClassType();
extern "C" void* BSCRC32_GenerateCRC_2(void*, int, int);

inline void Help_1(unsigned char& result6, Object5*& sub, int32_t& value10, int& tmp3, Object4*& tmp, NoOpFunctor& tmp4)
{
    result6 = BSTScatterTableKernel_SetAt_Actor(sub, (&sub->m198)[0], value10, &tmp3, &tmp, &tmp4);
}

static inline bool Pop(Object2* apArg1, Object4*& pfreeElem)
{
    while (_InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 1, 0) != 0)
    {
    }
    _mm_mfence();
    Object3* head = (&apArg1->m10)[0];
    bool bResult;

    if (head != 0)
    {
        void* __restrict value2 = (&head->m18)[0];
        pfreeElem = (Object4*)head;
        (&apArg1->m10)[0] = (Object3*)value2;
        (&head->m18)[0] = 0;
        bResult = true;
    }
    else
    {
        bResult = false;
        pfreeElem = 0;
    }
    _mm_mfence();
    _InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 0, 1);
    return bResult;
}
static __forceinline bool Cond_1(Object4* elem)
{
    return elem != 0;
}

unsigned char ActorMovementMessageMap_RegisterMessageHandler_MovementMessageSetStaticPath(Object2* apArg1, Object* apArg2)
{
    {
      Object4* pfreeElem;

      __declspec(align(16)) int tmp3;
      if ((&apArg2->m0)[0] != 0)
      {
          NoOpFunctor tmp4;
          ActorMovementMessageMap_UnregisterMessageHandler_MovementMessageSetStaticPath(apArg1, apArg2);
          int tmp2;
          if (Pop(apArg1, pfreeElem))
          {
              Object4* elem = pfreeElem;
              if (elem != 0)
              {
                  auto t2 = (float*)apArg2;
                  __m128 xmm0;
                  xmm0 = _mm_loadu_ps(t2);
                  (&elem->m0)[0] = ActorMovementMessageMap_MessageHandlerWrapper_vftable_MovementMessageSetStaticPath;
                  _mm_storeu_ps((float*)((uint8_t*)elem + 8), xmm0);
              }
              int result2 = MovementMessageSetStaticPath_GetClassType();
              tmp3 = result2;
              Object5* sub = (Object5*)&apArg1->m220;
              BSCRC32_GenerateCRC_2(&tmp2, result2, 0);
              int value10 = tmp2;
              unsigned char result4 = BSTScatterTableKernel_SetAt_Actor(sub, (&sub->m198)[0], tmp2, &tmp3, &pfreeElem, &tmp4);
              if (result4 != 0)
              {
                  return result4;
              } else {
                unsigned char result6;
                do
                {
                    BSTScatterTableBase_Rehash_BSTFreeListElem(sub);
                    Help_1(result6, sub, value10, tmp3, pfreeElem, tmp4);
                } while (result6 == 0);
                return result6;
              }
          }
      }
    }
    return 0;
}
}   // namespace ns_ActorMovementMessageMap_RegisterMessageHandler_MovementMessageSetStaticPath

// @f4 0x140ddd1e0  game/ai/movement/movementmessagemap.h:185
namespace ns_ActorMovementMessageMap_RegisterMessageHandler_MovementMessageUpdateRequestImmediate {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    __forceinline Object(const Object& rhs_) : m0((&rhs_.m0)[0]) {  }
    Object() {}
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10;
    uint8_t pad18[0x208];
    unsigned char m220;
};

struct Object3
{
    uint8_t pad0[0x18];
    void* m18;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    int8_t pad0[0x198];
    void* m198;
    __forceinline Object5(const Object5& rhs_) { m198 = (&rhs_.m198)[0]; memcpy(pad0, (&rhs_.pad0)[0], sizeof(pad0)); }
    Object5() {}
};

extern unsigned char ActorMovementMessageMap_MessageHandlerWrapper_vftable_MovementMessageUpdateRequestImmediate[];
__declspec(noalias) char BSTScatterTableKernel_SetAt_Actor(Object5*, void*, int, void*, void*, void*);
void* ActorMovementMessageMap_UnregisterMessageHandler_MovementMessageUpdateRequestImmediate(void*, Object*);
void* BSTScatterTableBase_Rehash_BSTFreeListElem(Object5*);
namespace BSCRC32
{
    enum ForceCaseMode
    {
        kForceCaseNone = 0
    };
    unsigned int GenerateCRC(unsigned int& auiCRC, const char* __restrict apString, ForceCaseMode aeMode, unsigned int auiSeed);
}

extern unsigned int MovementMessageUpdateRequestImmediate_GetClassType_icrc;
extern "C" void* BSCRC32_GenerateCRC_2(void*, int, int);

inline void Help_1(unsigned char& result6, Object5*& sub, int32_t& value10, int& tmp3, Object4*& tmp, NoOpFunctor& tmp4)
{
    result6 = BSTScatterTableKernel_SetAt_Actor(sub, (&sub->m198)[0], value10, &tmp3, &tmp, &tmp4);
}

static inline bool Pop(Object2* apArg1, Object4*& pfreeElem)
{
    while (_InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 1, 0) != 0)
    {
    }
    _mm_mfence();
    Object3* head = (&apArg1->m10)[0];
    bool bResult;

    if (head != 0)
    {
        void* __restrict value2 = (&head->m18)[0];
        pfreeElem = (Object4*)head;
        (&apArg1->m10)[0] = (Object3*)value2;
        (&head->m18)[0] = 0;
        bResult = true;
    }
    else
    {
        bResult = false;
        pfreeElem = 0;
    }
    _mm_mfence();
    _InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 0, 1);
    return bResult;
}
static __forceinline bool Cond_1(Object4* elem)
{
    return elem != 0;
}

unsigned char ActorMovementMessageMap_RegisterMessageHandler_MovementMessageUpdateRequestImmediate(Object2* apArg1, Object* apArg2)
{
    {
      Object4* pfreeElem;

      __declspec(align(16)) int tmp3;
      if ((&apArg2->m0)[0] != 0)
      {
          NoOpFunctor tmp4;
          ActorMovementMessageMap_UnregisterMessageHandler_MovementMessageUpdateRequestImmediate(apArg1, apArg2);
          int tmp2;
          if (Pop(apArg1, pfreeElem))
          {
              Object4* elem = pfreeElem;
              if (elem != 0)
              {
                  auto t2 = (float*)apArg2;
                  __m128 xmm0;
                  xmm0 = _mm_loadu_ps(t2);
                  (&elem->m0)[0] = ActorMovementMessageMap_MessageHandlerWrapper_vftable_MovementMessageUpdateRequestImmediate;
                  _mm_storeu_ps((float*)((uint8_t*)elem + 8), xmm0);
              }
              if (MovementMessageUpdateRequestImmediate_GetClassType_icrc == 0)
                  BSCRC32::GenerateCRC(MovementMessageUpdateRequestImmediate_GetClassType_icrc, "MovementMessageNewPathImmediate", BSCRC32::kForceCaseNone, 0);
              int result2 = MovementMessageUpdateRequestImmediate_GetClassType_icrc;
              tmp3 = result2;
              Object5* sub = (Object5*)&apArg1->m220;
              BSCRC32_GenerateCRC_2(&tmp2, result2, 0);
              int value10 = tmp2;
              unsigned char result4 = BSTScatterTableKernel_SetAt_Actor(sub, (&sub->m198)[0], tmp2, &tmp3, &pfreeElem, &tmp4);
              if (result4 != 0)
              {
                  return result4;
              } else {
                unsigned char result6;
                do
                {
                    BSTScatterTableBase_Rehash_BSTFreeListElem(sub);
                    Help_1(result6, sub, value10, tmp3, pfreeElem, tmp4);
                } while (result6 == 0);
                return result6;
              }
          }
      }
    }
    return 0;
}
}   // namespace ns_ActorMovementMessageMap_RegisterMessageHandler_MovementMessageUpdateRequestImmediate

// @f4 0x140ddd330  game/ai/movement/movementmessagemap.h:185
namespace ns_ActorMovementMessageMap_RegisterMessageHandler_MovementMessageWarpToLocation {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    __forceinline Object(const Object& rhs_) : m0((&rhs_.m0)[0]) {  }
    Object() {}
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10;
    uint8_t pad18[0x208];
    unsigned char m220;
};

struct Object3
{
    uint8_t pad0[0x18];
    void* m18;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    int8_t pad0[0x198];
    void* m198;
    __forceinline Object5(const Object5& rhs_) { m198 = (&rhs_.m198)[0]; memcpy(pad0, (&rhs_.pad0)[0], sizeof(pad0)); }
    Object5() {}
};

extern unsigned char ActorMovementMessageMap_MessageHandlerWrapper_vftable_MovementMessageWarpToLocation[];
__declspec(noalias) char BSTScatterTableKernel_SetAt_Actor(Object5*, void*, int, void*, void*, void*);
void* ActorMovementMessageMap_UnregisterMessageHandler_MovementMessageWarpToLocation(void*, Object*);
void* BSTScatterTableBase_Rehash_BSTFreeListElem(Object5*);
int MovementMessageWarpToLocation_GetClassType();
extern "C" void* BSCRC32_GenerateCRC_2(void*, int, int);

inline void Help_1(unsigned char& result6, Object5*& sub, int32_t& value10, int& tmp3, Object4*& tmp, NoOpFunctor& tmp4)
{
    result6 = BSTScatterTableKernel_SetAt_Actor(sub, (&sub->m198)[0], value10, &tmp3, &tmp, &tmp4);
}

static inline bool Pop(Object2* apArg1, Object4*& pfreeElem)
{
    while (_InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 1, 0) != 0)
    {
    }
    _mm_mfence();
    Object3* head = (&apArg1->m10)[0];
    bool bResult;

    if (head != 0)
    {
        void* __restrict value2 = (&head->m18)[0];
        pfreeElem = (Object4*)head;
        (&apArg1->m10)[0] = (Object3*)value2;
        (&head->m18)[0] = 0;
        bResult = true;
    }
    else
    {
        bResult = false;
        pfreeElem = 0;
    }
    _mm_mfence();
    _InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 0, 1);
    return bResult;
}
static __forceinline bool Cond_1(Object4* elem)
{
    return elem != 0;
}

unsigned char ActorMovementMessageMap_RegisterMessageHandler_MovementMessageWarpToLocation(Object2* apArg1, Object* apArg2)
{
    {
      Object4* pfreeElem;

      __declspec(align(16)) int tmp3;
      if ((&apArg2->m0)[0] != 0)
      {
          NoOpFunctor tmp4;
          ActorMovementMessageMap_UnregisterMessageHandler_MovementMessageWarpToLocation(apArg1, apArg2);
          int tmp2;
          if (Pop(apArg1, pfreeElem))
          {
              Object4* elem = pfreeElem;
              if (elem != 0)
              {
                  auto t2 = (float*)apArg2;
                  __m128 xmm0;
                  xmm0 = _mm_loadu_ps(t2);
                  (&elem->m0)[0] = ActorMovementMessageMap_MessageHandlerWrapper_vftable_MovementMessageWarpToLocation;
                  _mm_storeu_ps((float*)((uint8_t*)elem + 8), xmm0);
              }
              int result2 = MovementMessageWarpToLocation_GetClassType();
              tmp3 = result2;
              Object5* sub = (Object5*)&apArg1->m220;
              BSCRC32_GenerateCRC_2(&tmp2, result2, 0);
              int value10 = tmp2;
              unsigned char result4 = BSTScatterTableKernel_SetAt_Actor(sub, (&sub->m198)[0], tmp2, &tmp3, &pfreeElem, &tmp4);
              if (result4 != 0)
              {
                  return result4;
              } else {
                unsigned char result6;
                do
                {
                    BSTScatterTableBase_Rehash_BSTFreeListElem(sub);
                    Help_1(result6, sub, value10, tmp3, pfreeElem, tmp4);
                } while (result6 == 0);
                return result6;
              }
          }
      }
    }
    return 0;
}
}   // namespace ns_ActorMovementMessageMap_RegisterMessageHandler_MovementMessageWarpToLocation

// @f4 0x140ddd460  game/ai/movement/movementmessagemap.h:185
namespace ns_ActorMovementMessageMap_RegisterMessageHandler_MovementMessageWarpToMultiple {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    __forceinline Object(const Object& rhs_) : m0((&rhs_.m0)[0]) {  }
    Object() {}
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10;
    uint8_t pad18[0x208];
    unsigned char m220;
};

struct Object3
{
    uint8_t pad0[0x18];
    void* m18;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    int8_t pad0[0x198];
    void* m198;
    __forceinline Object5(const Object5& rhs_) { m198 = (&rhs_.m198)[0]; memcpy(pad0, (&rhs_.pad0)[0], sizeof(pad0)); }
    Object5() {}
};

extern unsigned char ActorMovementMessageMap_MessageHandlerWrapper_vftable_MovementMessageWarpToMultiple[];
__declspec(noalias) char BSTScatterTableKernel_SetAt_Actor(Object5*, void*, int, void*, void*, void*);
void* ActorMovementMessageMap_UnregisterMessageHandler_MovementMessageWarpToMultiple(void*, Object*);
void* BSTScatterTableBase_Rehash_BSTFreeListElem(Object5*);
int MovementMessageWarpToMultiple_GetClassType();
extern "C" void* BSCRC32_GenerateCRC_2(void*, int, int);

inline void Help_1(unsigned char& result6, Object5*& sub, int32_t& value10, int& tmp3, Object4*& tmp, NoOpFunctor& tmp4)
{
    result6 = BSTScatterTableKernel_SetAt_Actor(sub, (&sub->m198)[0], value10, &tmp3, &tmp, &tmp4);
}

static inline bool Pop(Object2* apArg1, Object4*& pfreeElem)
{
    while (_InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 1, 0) != 0)
    {
    }
    _mm_mfence();
    Object3* head = (&apArg1->m10)[0];
    bool bResult;

    if (head != 0)
    {
        void* __restrict value2 = (&head->m18)[0];
        pfreeElem = (Object4*)head;
        (&apArg1->m10)[0] = (Object3*)value2;
        (&head->m18)[0] = 0;
        bResult = true;
    }
    else
    {
        bResult = false;
        pfreeElem = 0;
    }
    _mm_mfence();
    _InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 0, 1);
    return bResult;
}
static __forceinline bool Cond_1(Object4* elem)
{
    return elem != 0;
}

unsigned char ActorMovementMessageMap_RegisterMessageHandler_MovementMessageWarpToMultiple(Object2* apArg1, Object* apArg2)
{
    {
      Object4* pfreeElem;

      __declspec(align(16)) int tmp3;
      if ((&apArg2->m0)[0] != 0)
      {
          NoOpFunctor tmp4;
          ActorMovementMessageMap_UnregisterMessageHandler_MovementMessageWarpToMultiple(apArg1, apArg2);
          int tmp2;
          if (Pop(apArg1, pfreeElem))
          {
              Object4* elem = pfreeElem;
              if (elem != 0)
              {
                  auto t2 = (float*)apArg2;
                  __m128 xmm0;
                  xmm0 = _mm_loadu_ps(t2);
                  (&elem->m0)[0] = ActorMovementMessageMap_MessageHandlerWrapper_vftable_MovementMessageWarpToMultiple;
                  _mm_storeu_ps((float*)((uint8_t*)elem + 8), xmm0);
              }
              int result2 = MovementMessageWarpToMultiple_GetClassType();
              tmp3 = result2;
              Object5* sub = (Object5*)&apArg1->m220;
              BSCRC32_GenerateCRC_2(&tmp2, result2, 0);
              int value10 = tmp2;
              unsigned char result4 = BSTScatterTableKernel_SetAt_Actor(sub, (&sub->m198)[0], tmp2, &tmp3, &pfreeElem, &tmp4);
              if (result4 != 0)
              {
                  return result4;
              } else {
                unsigned char result6;
                do
                {
                    BSTScatterTableBase_Rehash_BSTFreeListElem(sub);
                    Help_1(result6, sub, value10, tmp3, pfreeElem, tmp4);
                } while (result6 == 0);
                return result6;
              }
          }
      }
    }
    return 0;
}
}   // namespace ns_ActorMovementMessageMap_RegisterMessageHandler_MovementMessageWarpToMultiple

// @f4 0x140ddd680  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_Actor {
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_BSTFreeListElem(HashTable* table, HashEntry* entries);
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
bool BSTScatterTableKernel_SetAt_Actor(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const uintptr_t* aValue)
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
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSTFreeListElem(table, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_Actor

// @f4 0x140ddd7f0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_Actor_2 {

extern "C" void BSFixedString_ctor_2(FixedStr* dst, const FixedStr* src);

struct RefObj {
    virtual ~RefObj();
    volatile long refCount;
};

struct SmartPtr {
    RefObj* ptr;

    __forceinline void InitFrom(const SmartPtr& o) {
        ptr = o.ptr;
        if (o.ptr) {
            _InterlockedIncrement(&o.ptr->refCount);
        }
    }

    __forceinline void Assign(const SmartPtr& o) {
        RefObj* old = ptr;
        RefObj* np = o.ptr;
        if (np != old) {
            if (np) {
                _InterlockedIncrement(&np->refCount);
            }
            ptr = np;
            if (old && (_InterlockedExchangeAdd(&old->refCount, -1) - 1) == 0) {
                delete old;
            }
        }
    }
};

struct ScatterEntry;
struct ScatterTable;

extern "C" void BSTScatterTableKernel_ConstructEntry_BSResponse(ScatterEntry* dst, ScatterEntry* next, const FixedStr* key, const SmartPtr* value);
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSResponse(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, const void* key, uint32_t seed);

struct ScatterEntry {
    FixedStr key;
    SmartPtr value;
    ScatterEntry* next;

    __forceinline ScatterEntry(ScatterEntry* nextEntry, const FixedStr& newKey, const SmartPtr& newValue) {
        BSFixedString_ctor_2(&key, &newKey);
        value.InitFrom(newValue);
        next = nextEntry;
    }
};

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const FixedStr* key, const SmartPtr* value);
};

// src: PC_PDB_2019 0x140ddd7f0
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const FixedStr* aKey, const SmartPtr* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(sentinel, *aKey, *aValue);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key.pData == aKey->pData) {
                    cur->value.Assign(*aValue);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSResponse(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key.pData, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_BSResponse(freeEntry, entry->next, aKey, aValue);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_BSResponse(entry, sentinel, aKey, aValue);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_Actor_2

// @f4 0x140ddd9a0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTFreeListElem_Actor {
extern "C" {
void BSCRC32_GenerateCRC_2(unsigned int* outSlot, unsigned int, unsigned int);
unsigned char BSTScatterTableKernel_SetAt_Actor(void* self, void* list, unsigned int index, void* item, void* arg5, void* arg6);
void BSTScatterTableBase_Rehash_BSTFreeListElem(void* self);
}

struct EntryOwner
{
    char pad_0[0x198];
    void* entryList_198;
};

// src: reasoned name
unsigned char ResolveEntryAndInvoke(EntryOwner* self, void** aKey, void* aValue, void* arPreviousValue)
{
    unsigned int slot;
    unsigned int index;
    unsigned char result;

    BSCRC32_GenerateCRC_2(&slot, *(unsigned int*)aKey, 0);
    index = slot;
    result = BSTScatterTableKernel_SetAt_Actor(self, self->entryList_198, index, aKey, aValue, arPreviousValue);
    while (result == 0)
    {
        BSTScatterTableBase_Rehash_BSTFreeListElem(self);
        result = BSTScatterTableKernel_SetAt_Actor(self, self->entryList_198, index, aKey, aValue, arPreviousValue);
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTFreeListElem_Actor

// @f4 0x140ddda40  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_Actor {
void BSTScatterTableBase_Rehash_BSResponse(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_Actor_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_Actor(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_Actor_2(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BSResponse(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_Actor

// @f4 0x140dddb00  bsmain/bsnodevisitation.h:431
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_64299df6 {
struct TraversalVisitor;

int Actor_lambda_64299df6_operator_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_lambda_64299df6(TraversalNode* apAVObject, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        result = Actor_lambda_64299df6_operator_call(visitor, apAVObject);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = apAVObject->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects_lambda_64299df6(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_64299df6

// @f4 0x140dddbd0  bsmain/bsnodevisitation.h:431
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_7144bcd0 {
struct NiRTTI;
class NiNode;

// What the walk looks for; BSClothExtraData_ReleaseInstances is applied to every object of this kind.
class WalkedKind {
public:
    void BSClothExtraData_ReleaseInstances();
};

// The run-time type record of the kind.
extern const NiRTTI BSClothExtraData_ExtraDataStr;

// A scene object.  src: Gamebryo naming
class NiAVObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual NiNode* IsNode();

    // The object as the type the record stands for, or null.
    void* NiObjectNET_GetExtraData(const NiRTTI* type);
};


// A scene node: an object with children.  src: Gamebryo naming
class NiNode : public NiAVObject {
public:
    uint64_t unk08;
    uint64_t m_kName_pData;
    uint64_t m_spControllers_m_pObject;
    uint64_t pExtra;
    uint64_t m_pkParent;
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
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t m_spCollisionObject_m_pObject;
    uint64_t m_uFlags_Flags;
    uint64_t uiUserData;
    uint64_t unk118;
    uint64_t unk120;
    NiAVObject* GetAt(uint32_t index) const { return children[index]; }

    NiPointer<NiAVObject>* children;
    uint16_t childCapacity;
    uint16_t childCount;
};

// Applies BSClothExtraData_ReleaseInstances to an object when it is of the walked kind.
struct ApplyToKind {
    uint32_t operator()(NiAVObject* object) const
    {
        WalkedKind* kind = static_cast<WalkedKind*>(object->NiObjectNET_GetExtraData(&BSClothExtraData_ExtraDataStr));
        if (kind) {
            kind->BSClothExtraData_ReleaseInstances();
        }
        return 0;
    }
};

// Walks an object and everything below it, showing each to the functor; stops going through a node's children
// once a subtree answers 1.
uint32_t BSVisit_TraverseScenegraphAVObjects_lambda_7144bcd0(NiAVObject* apAVObject, ApplyToKind& visitor)
{
    uint32_t result = 0;
    if (apAVObject) {
        result = visitor(apAVObject);
        NiNode* node = apAVObject->IsNode();
        if (node) {
            uint32_t count = node->childCount;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1) {
                    break;
                }
                result = BSVisit_TraverseScenegraphAVObjects_lambda_7144bcd0(node->GetAt(i), visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_7144bcd0

// @f4 0x140dddca0  bsmain/bsnodevisitation.h:431
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_b5b5fd7d {
struct TraversalVisitor;

int Actor_lambda_b5b5fd7d_operator_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_lambda_b5b5fd7d(TraversalNode* apAVObject, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        result = Actor_lambda_b5b5fd7d_operator_call(visitor, apAVObject);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = apAVObject->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects_lambda_b5b5fd7d(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_b5b5fd7d

// @f4 0x140dddd70  bsmain/bsnodevisitation.h:431
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_ff58aef5 {
extern uint8_t BSClothExtraData_ExtraDataStr;
void* NiObjectNET_GetExtraData(void* obj, void* rtti);
void BSClothExtraData_SetWorld(void* casted, void* target);

struct NiAVObject;

struct NiPointer {
    NiAVObject* ptr;
    operator NiAVObject*() const { return ptr; }
};

struct NiTArray {
    void* vtbl;
    NiPointer* data;
    uint16_t size;
    uint16_t esize;
};

struct Node {
    uint64_t pad[0x24];
    NiTArray children;
};

struct NiAVObject {
    virtual void v0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v3();
    virtual Node* v4();
};

int BSVisit_TraverseScenegraphAVObjects_lambda_ff58aef5(NiAVObject* apAVObject, void** visitor)
{
    int result = 0;
    if (apAVObject) {
        void* casted = NiObjectNET_GetExtraData(apAVObject, &BSClothExtraData_ExtraDataStr);
        if (casted) {
            BSClothExtraData_SetWorld(casted, *visitor);
        }
        Node* node = apAVObject->v4();
        if (node) {
            uint32_t count = node->children.esize;
            for (uint32_t i = 0; i < count && result != 1; ++i) {
                result = BSVisit_TraverseScenegraphAVObjects_lambda_ff58aef5(node->children.data[i], visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_ff58aef5

// @f4 0x140ddde30  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_770c739d {
struct Node;
struct Leaf;

class NiAVObject {
public:
    virtual void unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unk18();
    virtual Node* unk20();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual Leaf* IsGeometry();
};

struct Node {
    uint8_t unk00[0x128];
    NiAVObject** children;
    uint16_t capacity;
    uint16_t count;
};

extern uint8_t BSDismember_BSShaderDismembermentExtraData_sTag;

void NiObjectNET_RemoveExtraData(Leaf* leaf, uint8_t* data);

int BSVisit_TraverseScenegraphGeometries_lambda_770c739d(NiAVObject* apAVObject, void* visitor)
{
    int result = 0;
    if (apAVObject) {
        if (Leaf* leaf = apAVObject->IsGeometry()) {
            NiObjectNET_RemoveExtraData(leaf, &BSDismember_BSShaderDismembermentExtraData_sTag);
        } else if (Node* node = apAVObject->unk20()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                NiAVObject* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_lambda_770c739d(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_770c739d

// @f4 0x140dddf00  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_dd887424 {
struct Node;
struct Leaf;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class NiAVObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk18();
    virtual Node* AsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual Leaf* AsLeaf();
};

struct Node {
    uint8_t unk00[0x128];
    NiAVObject** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int Actor_lambda_dd887424_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_lambda_dd887424(NiAVObject* apAVObject, void* visitor)
{
    int result = 0;
    if (apAVObject) {
        if (Leaf* leaf = apAVObject->AsLeaf()) {
            result = Actor_lambda_dd887424_operator_call(visitor, leaf);
        } else if (Node* node = apAVObject->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                NiAVObject* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_lambda_dd887424(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_dd887424

// @f4 0x140dddfc0  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_670f62c2 {
class NiNode;
class CollisionTraversalState;

class CFilter {
public:
    uint32_t value;
};

class bhkNPCollisionObject {
public:
    virtual void v00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v18();
    virtual void v20();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void* GetBody();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void SetSceneGraphObject();
    virtual void UpdateWorldData();
    virtual void Initialize();
    virtual void Convert();
    virtual void LockMotionImpl();
    virtual void CreateInstance();
    virtual void AddToWorld();
    virtual void RemoveFromWorld();
    virtual void SetFilterInfo(uint32_t filterInfo);

    CFilter GetCollisionFilterInfo() const;
};

class NiAVObject {
public:
    virtual void v00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v18();
    virtual NiNode* IsNode();

    uint64_t unk08;
    uint64_t m_kName_pData;
    uint64_t m_spControllers_m_pObject;
    uint64_t pExtra;
    uint64_t m_pkParent;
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
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    bhkNPCollisionObject* collisionObject;
};

struct CollisionNodeChildren {
    NiAVObject** entries;
    uint16_t capacity;
    uint16_t extent;
};

class NiNode : public NiAVObject {
public:
    uint64_t m_uFlags_Flags;
    uint64_t uiUserData;
    uint64_t unk118;
    uint64_t unk120;
    CollisionNodeChildren children;
};

// src: reasoned name from setting collision filter bit 14 on the scene object and its descendants.
uint32_t SetSceneCollisionFilterBit14(NiAVObject* object, CollisionTraversalState* visitor)
{
    uint32_t index = 0;
    uint32_t result = 0;
    if (object) {
        bhkNPCollisionObject* collision = object->collisionObject;
        if (collision) {
            if (collision->GetBody()) {
                CFilter filterInfo = collision->GetCollisionFilterInfo();
                filterInfo.value |= (1u << 14);
                collision->SetFilterInfo(filterInfo.value);
            }
        }

        NiNode* node = object->IsNode();
        if (node) {
            const uint32_t count = node->children.extent;
            if (count != 0) {
                do {
                    if (result == 1) {
                        break;
                    }
                    NiAVObject* child = node->children.entries[index];
                    result = SetSceneCollisionFilterBit14(child, visitor);
                    ++index;
                } while (index < count);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_670f62c2

// @f4 0x140dde0a0  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_0b9c2137 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int Actor_lambda_0b9c2137_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_0b9c2137(Node* apAVObject, Context* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        Node* child = apAVObject->child;
        if (child && child->vtable->queryChild(child)) {
            result = Actor_lambda_0b9c2137_operator_call(visitor, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = apAVObject->vtable->getOwner(apAVObject);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_0b9c2137(item, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_0b9c2137

// @f4 0x140dde180  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_4a732a31 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int Actor_lambda_4a732a31_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_4a732a31(Node* apAVObject, Context* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        Node* child = apAVObject->child;
        if (child && child->vtable->queryChild(child)) {
            result = Actor_lambda_4a732a31_operator_call(visitor, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = apAVObject->vtable->getOwner(apAVObject);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_4a732a31(item, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_4a732a31
