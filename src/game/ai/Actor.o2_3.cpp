// Functions of game/ai/Actor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MagicTarget.h"
#include <intrin.h>
#include <string.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <new>
#include <xmmintrin.h>
#include "TESObjectREFR.h"
#include <float.h>
#include <algorithm>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include <cstdint>
#include "shared/ArenaPage.h"
#include "shared/ArrayCount.h"
#include "shared/BGSObjectInstance.h"
#include "shared/BSPathingSolution.h"
#include "shared/FactoryCreator.h"
#include "shared/InitializedOwner.h"
#include "shared/ObjectArena.h"
#include "shared/OwnedObject.h"
#include "shared/PointerBlockPool.h"
#include "shared/RefObject.h"
#include "shared/TableEntry.h"
#include "Actor.h"
#include "shared/RefCounted.h"
#include "shared/CFilter.h"
#include "BSTArray_inst.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "fields/Actor.h"
#include "types/ScrapHeap.h"
#include "types/ExtraDataList.h"
#include "types/MovementMessageActivateDoor.h"
#include "types/TESPackage.h"
#include "types/BGSRefAlias.h"
#include "types/ActorKnowledge.h"
#include "shared/RefPtr.h"
#include "types/MovementMessageActorCollision.h"
#include "types/CombatAnimationEvent.h"
#include "types/BGSKeyword.h"
#include "ActorPackage.h"
#include "enums/BSCRC32.h"
#include "enums/BSContainer.h"
#include "enums/FIGHT_REACTION.h"
#include "shared/IMovementPlayIdleResult.h"

// @f4 0x140dde260  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_4f954974 {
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

int Actor_lambda_4f954974_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_4f954974(Node* apAVObject, Context* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        Node* child = apAVObject->child;
        if (child && child->vtable->queryChild(child)) {
            result = Actor_lambda_4f954974_operator_call(visitor, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = apAVObject->vtable->getOwner(apAVObject);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_4f954974(item, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_4f954974

// @f4 0x140dde340  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_547add61 {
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

int Actor_lambda_547add61_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_547add61(Node* apAVObject, Context* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        Node* child = apAVObject->child;
        if (child && child->vtable->queryChild(child)) {
            result = Actor_lambda_547add61_operator_call(visitor, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = apAVObject->vtable->getOwner(apAVObject);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_547add61(item, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_547add61

// @f4 0x140dde420  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_71c87d0d {
// src: PC_PDB_2019 0x140dde420
// BSVisit::TraverseScenegraphNPCollision<lambda> (Game/AI/Actor.cpp): depth-first walk over a scene graph, handing each
// object's Havok NP collision object to the visitor, until the visitor asks to stop.

class NiNode;

// src: PC_PDB_2019 (bhkNPCollisionObject::SetVelocity); slot 25 tells whether the object is in a physics world
class NiCollisionObject
{
public:
    virtual ~NiCollisionObject();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void* GetWorld();
};

class bhkNPCollisionObject : public NiCollisionObject
{
public:
    bool SetVelocity(const hkVector4f& arLinear, const hkVector4f& arAngular);
};

// src: RTTI / vtable layout; fields from PC_PDB_2019 (NiAVObject; slot 4 IsNode returns this in NiNode)
class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void VirtualSlot01();
    virtual void* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;

    char pad08[0x100 - 0x08];                     // NiObjectNET data, transforms, bounds: not used here
    bhkNPCollisionObject* m_spCollisionObject;    // 100 NiPointer<NiCollisionObject>
};

class NiNode : public NiAVObject
{
public:
    char pad108[0x128 - sizeof(NiAVObject)];   // NiAVObject tail and NiNode data before the children, not used here
    NiAVObject** m_children;                   // 128 NiTObjectArray<NiPointer<NiAVObject>>
    uint16_t m_childrenCapacity;               // 130
    uint16_t m_childrenSize;                   // 132
};

extern const hkVector4f g_vectorfConstants_2_m128_f32_0;   // the zero vector

namespace BSVisit
{
    enum BSVisitControl
    {
        kContinue = 0,
        kStop = 1
    };

    // The Actor.cpp lambda this traversal was instantiated with: stops every collision object that is in a world.
    struct StopCollisionVelocityFunctor
    {
        BSVisitControl operator()(bhkNPCollisionObject* collision) const
        {
            if (collision->GetWorld())
                collision->SetVelocity(g_vectorfConstants_2_m128_f32_0, g_vectorfConstants_2_m128_f32_0);
            return kContinue;
        }
    };

    template <class Functor>
    BSVisitControl TraverseScenegraphNPCollision(NiAVObject* apAVObject, const Functor& visitor)
    {
        uint32_t i = 0;
        BSVisitControl result = kContinue;
        if (apAVObject) {
            bhkNPCollisionObject* collision = apAVObject->m_spCollisionObject;
            if (collision)
                visitor(collision);
            NiNode* node = apAVObject->IsNode();
            if (node) {
                uint32_t count = node->m_childrenSize;
                for (; i < count; ++i) {
                    if (result == kStop)
                        break;
                    NiAVObject* child = node->m_children[i];
                    result = TraverseScenegraphNPCollision(child, visitor);
                }
            }
        }
        return result;
    }

    template BSVisitControl TraverseScenegraphNPCollision<StopCollisionVelocityFunctor>(NiAVObject* apAVObject, const StopCollisionVelocityFunctor& visitor);
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_71c87d0d

// @f4 0x140dde4f0  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_9e0ce77e {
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

int Actor_lambda_9e0ce77e_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_9e0ce77e(Node* apAVObject, Context* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        Node* child = apAVObject->child;
        if (child && child->vtable->queryChild(child)) {
            result = Actor_lambda_9e0ce77e_operator_call(visitor, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = apAVObject->vtable->getOwner(apAVObject);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_9e0ce77e(item, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_9e0ce77e

// @f4 0x140dde5d0  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_9f4591ff {
struct Arg;

class Node;

class bhkNPCollisionObject
{
public:
    virtual void v00(); virtual void DeleteThis(); virtual void GetRTTI(); virtual void v03();
    virtual void v04(); virtual void IsSwitchNode(); virtual void IsFadeNode(); virtual void IsMultiBoundNode();
    virtual void IsGeometry(); virtual void IsTriStrips(); virtual void IsTriShape(); virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape(); virtual void IsSubIndexTriShape(); virtual void IsNiGeometry(); virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape(); virtual void IsParticlesGeom(); virtual void IsParticleSystem(); virtual void IsLinesGeom();
    virtual void IsLight(); virtual void IsBhkNiCollisionObject(); virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void* GetTarget();      // 0xc8
    virtual void CreateClone(); virtual void LoadBinary(); virtual void LinkObject(); virtual void RegisterStreamables();
    virtual void SaveBinary(); virtual void IsEqual(); virtual void ProcessClone(); virtual void PostLinkObject();
    virtual void StreamCanSkip(); virtual void GetStreamableRTTI(); virtual void GetBlockAllocationSize(); virtual void GetGroup();
    virtual void SetGroup(); virtual void IsNiControllerManager(); virtual void SetSceneGraphObject(); virtual void UpdateWorldData();
    virtual void Initialize(); virtual void Convert(); virtual void LockMotionImpl();
    virtual void Notify(Arg* arg);    // 0x168
};

class Node;
struct List
{
    void* data;
    inline Node* operator[](uint32_t i) const;
};

class Node
{
public:
    virtual void v0(); virtual void DeleteThis(); virtual void GetRTTI(); virtual void v3();
    virtual Node* GetNode();  // 0x20

    int BSVisit_TraverseScenegraphNPCollision_lambda_9f4591ff(Arg** arg);

    char pad08[0xf8];
    bhkNPCollisionObject* child;             // 0x100
    char pad108[0x20];
    List children;            // 0x128
    char pad130[2];
    uint16_t childCount;                // 0x132
};

inline Node* List::operator[](uint32_t i) const { return ((Node**)data)[i]; }

int Node::BSVisit_TraverseScenegraphNPCollision_lambda_9f4591ff(Arg** visitor)
{
    uint32_t i = 0;
    int result = i;
    if (this)
    {
        bhkNPCollisionObject* c = child;
        if (c)
        {
            if (c->GetTarget())
                c->Notify(*visitor);
        }
        Node* node = GetNode();
        if (node)
        {
            uint32_t count = node->childCount;
            for (; i < count && result != 1; ++i)
                result = node->children[i]->BSVisit_TraverseScenegraphNPCollision_lambda_9f4591ff(visitor);
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_9f4591ff

// @f4 0x140dde6a0  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_bfcd35c4 {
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

int Actor_lambda_bfcd35c4_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_bfcd35c4(Node* apAVObject, Context* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        Node* child = apAVObject->child;
        if (child && child->vtable->queryChild(child)) {
            result = Actor_lambda_bfcd35c4_operator_call(visitor, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = apAVObject->vtable->getOwner(apAVObject);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_bfcd35c4(item, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_bfcd35c4

// @f4 0x140dde780  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_c16cb036 {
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

int Actor_lambda_c16cb036_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_c16cb036(Node* apAVObject, Context* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        Node* child = apAVObject->child;
        if (child && child->vtable->queryChild(child)) {
            result = Actor_lambda_c16cb036_operator_call(visitor, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = apAVObject->vtable->getOwner(apAVObject);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_c16cb036(item, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_c16cb036

// @f4 0x140ddea40  game/ai/movement/movementmessagemap.h:225
namespace ns_ActorMovementMessageMap_UnregisterMessageHandler_CombatPathMovementMessage {
extern "C" {
extern uint32_t CombatPathMovementMessage_GetClassType_local_static_guard;
extern uint32_t CombatPathMovementMessage_GetClassType_uiclassType;
extern const char str_CombatPathMovementMessage[];
unsigned int __fastcall CombatObjectBase_GenerateClassType(const char* str);
void __fastcall BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t val, uint32_t seed);
}

struct Handler {
    uint8_t pad00[0x18];
    Handler* pNext;
};

struct Entry {
    uint32_t key;
    uint32_t pad04;
    Handler* val;
    Entry* next;
};

struct Table {
    uint8_t pad00[0x08];
    volatile long kLock;
    uint32_t pad0c;
    Handler* pDeferredHead;
    uint8_t pad18[0x224 - 0x18];
    uint32_t uiCapacity;
    uint32_t uiFreeCount;
    uint32_t pad22c;
    Entry* pSentinel;
    uint8_t pad238[0x3b8 - 0x238];
    Entry* pEntries;

    __forceinline bool EraseBucket(Entry* cur, uint32_t key, Handler** outVal) {
        Entry* prev = 0;
        do {
            if (cur->key == key) {
                if (outVal) {
                    *outVal = cur->val;
                }
                Entry* next = cur->next;
                if (next == pSentinel) {
                    if (prev) {
                        prev->next = pSentinel;
                    }
                    cur->next = 0;
                } else {
                    cur->next = 0;
                    memcpy_s(cur, sizeof(Entry), next, sizeof(Entry));
                    next->next = 0;
                }
                ++uiFreeCount;
                return true;
            }
            prev = cur;
            cur = cur->next;
        } while (cur != pSentinel);
        return false;
    }

    bool UnregisterMessageHandler();
};

// Removes the registered message handler from the scatter table and queues it for deferred cleanup.
// src: PC_PDB_2019 0x140ddea40
bool Table::UnregisterMessageHandler() {
    if ((CombatPathMovementMessage_GetClassType_local_static_guard & 1) == 0) {
        CombatPathMovementMessage_GetClassType_local_static_guard |= 1;
        CombatPathMovementMessage_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathMovementMessage);
    }
    uint32_t key = CombatPathMovementMessage_GetClassType_uiclassType;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    if (pEntries) {
        Entry* cur = &pEntries[hash & (uiCapacity - 1)];
        if (cur->next) {
            Handler* pprevElem;
            if (EraseBucket(cur, key, &pprevElem)) {
                while (_InterlockedCompareExchange(&kLock, 1, 0) != 0) {}
                _mm_mfence();
                pprevElem->pNext = pDeferredHead;
                pDeferredHead = pprevElem;
                _mm_mfence();
                _InterlockedCompareExchange(&kLock, 0, 1);
                return true;
            }
            return false;
        }
    }
    return false;
}
}   // namespace ns_ActorMovementMessageMap_UnregisterMessageHandler_CombatPathMovementMessage

// @f4 0x140ddeb90  game/ai/movement/movementmessagemap.h:225
namespace ns_ActorMovementMessageMap_UnregisterMessageHandler_MovementMessageActivateDoor {
class MovementMessageActivateDoor;

extern uint32_t MovementMessageActivateDoor_GetClassType();    // MovementMessageActivateDoor::GetClassType

namespace BSCRC32 {
void GenerateCRC(uint32_t& result, uint32_t key, uint32_t seed);
}

template <int N>
class ActorMovementMessageMap {
public:
    struct FreeListElem {
        uint8_t RawElem[24];
        FreeListElem* pNext;
    };

    struct ScatterEntry {
        uint32_t key;
        FreeListElem* value;
        ScatterEntry* next;
    };

    struct AlwaysMatchExtractValueFunctor {
        FreeListElem** pValueStore;
        AlwaysMatchExtractValueFunctor(FreeListElem** p) : pValueStore(p) {}
        void operator()(FreeListElem* v) const
        {
            if (pValueStore) {
                *pValueStore = v;
            }
        }
    };

    void* vftable;                  // +0x000
    volatile long uiLock;           // +0x008
    uint32_t unk00c;                // +0x00c
    FreeListElem* pFree;            // +0x010
    uint8_t Elems[0x208];           // +0x018
    uint32_t tableUnk;              // +0x220
    uint32_t uiSize;                // +0x224
    uint32_t uiFree;                // +0x228
    uint32_t uiLastFree;            // +0x22c
    ScatterEntry* pTerminator;      // +0x230
    uint8_t staticBuf[0x180];       // +0x238
    ScatterEntry* pTable;           // +0x3b8

    template <class Functor>
    __forceinline bool ConditionalRemoveAt(ScatterEntry* apTable, uint32_t auiHashValue, const uint32_t& arKey, Functor& arFunctor)
    {
        if (apTable) {
            ScatterEntry* entry = &apTable[auiHashValue & (uiSize - 1)];
            if (entry->next) {
                ScatterEntry* pprevElem = 0;
                do {
                    if (entry->key == arKey) {
                        arFunctor(entry->value);
                        ScatterEntry* next = entry->next;
                        if (next == pTerminator) {
                            if (pprevElem) {
                                pprevElem->next = pTerminator;
                            }
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(ScatterEntry), next, sizeof(ScatterEntry));
                            next->next = 0;
                        }
                        ++uiFree;
                        return true;
                    }
                    pprevElem = entry;
                    entry = entry->next;
                } while (entry != pTerminator);
                return false;
            }
        }
        return false;
    }

    template <class T>
    bool UnregisterMessageHandler();
};

// src: PC_PDB_2019 0x140ddeb90
template <>
template <>
bool ActorMovementMessageMap<16>::UnregisterMessageHandler<MovementMessageActivateDoor>()
{
    uint32_t key = MovementMessageActivateDoor_GetClassType();
    uint32_t hash;
    BSCRC32::GenerateCRC(hash, key, 0);

    FreeListElem* removed;
    AlwaysMatchExtractValueFunctor fn(&removed);
    bool result = ConditionalRemoveAt(pTable, hash, key, fn);
    if (result) {
        while (_InterlockedCompareExchange(&uiLock, 1, 0) != 0) {
        }
        _mm_mfence();
        removed->pNext = pFree;
        pFree = removed;
        _mm_mfence();
        _InterlockedCompareExchange(&uiLock, 0, 1);
    }
    return result;
}
}   // namespace ns_ActorMovementMessageMap_UnregisterMessageHandler_MovementMessageActivateDoor

// @f4 0x140ddecb0  game/ai/movement/movementmessagemap.h:225
namespace ns_ActorMovementMessageMap_UnregisterMessageHandler_MovementMessageActorCollision {
class MovementMessageActorCollision {
public:
    static uint32_t GetClassType();
};

namespace BSCRC32 {
void GenerateCRC(uint32_t& result, uint32_t key, uint32_t seed);
}

template <int N>
class ActorMovementMessageMap {
public:
    struct FreeListElem {
        uint8_t RawElem[24];
        FreeListElem* pNext;
    };

    struct ScatterEntry {
        uint32_t key;
        FreeListElem* value;
        ScatterEntry* next;
    };

    struct AlwaysMatchExtractValueFunctor {
        FreeListElem** pValueStore;
        AlwaysMatchExtractValueFunctor(FreeListElem** p) : pValueStore(p) {}
        void operator()(FreeListElem* v) const
        {
            if (pValueStore) {
                *pValueStore = v;
            }
        }
    };

    void* vftable;                  // +0x000
    volatile long uiLock;           // +0x008
    uint32_t unk00c;                // +0x00c
    FreeListElem* pFree;            // +0x010
    uint8_t Elems[0x208];           // +0x018
    uint32_t tableUnk;              // +0x220
    uint32_t uiSize;                // +0x224
    uint32_t uiFree;                // +0x228
    uint32_t uiLastFree;            // +0x22c
    ScatterEntry* pTerminator;      // +0x230
    uint8_t staticBuf[0x180];       // +0x238
    ScatterEntry* pTable;           // +0x3b8

    template <class Functor>
    __forceinline bool ConditionalRemoveAt(ScatterEntry* apTable, uint32_t auiHashValue, const uint32_t& arKey, Functor& arFunctor)
    {
        if (apTable) {
            ScatterEntry* entry = &apTable[auiHashValue & (uiSize - 1)];
            if (entry->next) {
                ScatterEntry* pprevElem = 0;
                do {
                    if (entry->key == arKey) {
                        arFunctor(entry->value);
                        ScatterEntry* next = entry->next;
                        if (next == pTerminator) {
                            if (pprevElem) {
                                pprevElem->next = pTerminator;
                            }
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(ScatterEntry), next, sizeof(ScatterEntry));
                            next->next = 0;
                        }
                        ++uiFree;
                        return true;
                    }
                    pprevElem = entry;
                    entry = entry->next;
                } while (entry != pTerminator);
                return false;
            }
        }
        return false;
    }

    template <class T>
    bool UnregisterMessageHandler();
};

// src: PC_PDB_2019 0x140ddecb0
template <>
template <>
bool ActorMovementMessageMap<16>::UnregisterMessageHandler<MovementMessageActorCollision>()
{
    uint32_t key = MovementMessageActorCollision::GetClassType();
    uint32_t hash;
    BSCRC32::GenerateCRC(hash, key, 0);

    FreeListElem* removed;
    AlwaysMatchExtractValueFunctor fn(&removed);
    bool result = ConditionalRemoveAt(pTable, hash, key, fn);
    if (result) {
        while (_InterlockedCompareExchange(&uiLock, 1, 0) != 0) {
        }
        _mm_mfence();
        removed->pNext = pFree;
        pFree = removed;
        _mm_mfence();
        _InterlockedCompareExchange(&uiLock, 0, 1);
    }
    return result;
}
}   // namespace ns_ActorMovementMessageMap_UnregisterMessageHandler_MovementMessageActorCollision

// @f4 0x140ddedd0  game/ai/movement/movementmessagemap.h:225
namespace ns_ActorMovementMessageMap_UnregisterMessageHandler_MovementMessageApproachingDoor {
class MovementMessageApproachingDoor;

extern uint32_t MovementMessageApproachingDoor_GetClassType();    // MovementMessageApproachingDoor::GetClassType

namespace BSCRC32 {
void GenerateCRC(uint32_t& result, uint32_t key, uint32_t seed);
}

template <int N>
class ActorMovementMessageMap {
public:
    struct FreeListElem {
        uint8_t RawElem[24];
        FreeListElem* pNext;
    };

    struct ScatterEntry {
        uint32_t key;
        FreeListElem* value;
        ScatterEntry* next;
    };

    struct AlwaysMatchExtractValueFunctor {
        FreeListElem** pValueStore;
        AlwaysMatchExtractValueFunctor(FreeListElem** p) : pValueStore(p) {}
        void operator()(FreeListElem* v) const
        {
            if (pValueStore) {
                *pValueStore = v;
            }
        }
    };

    void* vftable;                  // +0x000
    volatile long uiLock;           // +0x008
    uint32_t unk00c;                // +0x00c
    FreeListElem* pFree;            // +0x010
    uint8_t Elems[0x208];           // +0x018
    uint32_t tableUnk;              // +0x220
    uint32_t uiSize;                // +0x224
    uint32_t uiFree;                // +0x228
    uint32_t uiLastFree;            // +0x22c
    ScatterEntry* pTerminator;      // +0x230
    uint8_t staticBuf[0x180];       // +0x238
    ScatterEntry* pTable;           // +0x3b8

    template <class Functor>
    __forceinline bool ConditionalRemoveAt(ScatterEntry* apTable, uint32_t auiHashValue, const uint32_t& arKey, Functor& arFunctor)
    {
        if (apTable) {
            ScatterEntry* entry = &apTable[auiHashValue & (uiSize - 1)];
            if (entry->next) {
                ScatterEntry* pprevElem = 0;
                do {
                    if (entry->key == arKey) {
                        arFunctor(entry->value);
                        ScatterEntry* next = entry->next;
                        if (next == pTerminator) {
                            if (pprevElem) {
                                pprevElem->next = pTerminator;
                            }
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(ScatterEntry), next, sizeof(ScatterEntry));
                            next->next = 0;
                        }
                        ++uiFree;
                        return true;
                    }
                    pprevElem = entry;
                    entry = entry->next;
                } while (entry != pTerminator);
                return false;
            }
        }
        return false;
    }

    template <class T>
    bool UnregisterMessageHandler();
};

// src: PC_PDB_2019 0x140ddedd0
template <>
template <>
bool ActorMovementMessageMap<16>::UnregisterMessageHandler<MovementMessageApproachingDoor>()
{
    uint32_t key = MovementMessageApproachingDoor_GetClassType();
    uint32_t hash;
    BSCRC32::GenerateCRC(hash, key, 0);

    FreeListElem* removed;
    AlwaysMatchExtractValueFunctor fn(&removed);
    bool result = ConditionalRemoveAt(pTable, hash, key, fn);
    if (result) {
        while (_InterlockedCompareExchange(&uiLock, 1, 0) != 0) {
        }
        _mm_mfence();
        removed->pNext = pFree;
        pFree = removed;
        _mm_mfence();
        _InterlockedCompareExchange(&uiLock, 0, 1);
    }
    return result;
}
}   // namespace ns_ActorMovementMessageMap_UnregisterMessageHandler_MovementMessageApproachingDoor

// @f4 0x140ddeef0  game/ai/movement/movementmessagemap.h:225
namespace ns_ActorMovementMessageMap_UnregisterMessageHandler_MovementMessageBlocked {
class MovementMessageBlocked;

extern uint32_t MovementMessageBlocked_GetClassType();    // MovementMessageBlocked::GetClassType

namespace BSCRC32 {
void GenerateCRC(uint32_t& result, uint32_t key, uint32_t seed);
}

template <int N>
class ActorMovementMessageMap {
public:
    struct FreeListElem {
        uint8_t RawElem[24];
        FreeListElem* pNext;
    };

    struct ScatterEntry {
        uint32_t key;
        FreeListElem* value;
        ScatterEntry* next;
    };

    struct AlwaysMatchExtractValueFunctor {
        FreeListElem** pValueStore;
        AlwaysMatchExtractValueFunctor(FreeListElem** p) : pValueStore(p) {}
        void operator()(FreeListElem* v) const
        {
            if (pValueStore) {
                *pValueStore = v;
            }
        }
    };

    void* vftable;                  // +0x000
    volatile long uiLock;           // +0x008
    uint32_t unk00c;                // +0x00c
    FreeListElem* pFree;            // +0x010
    uint8_t Elems[0x208];           // +0x018
    uint32_t tableUnk;              // +0x220
    uint32_t uiSize;                // +0x224
    uint32_t uiFree;                // +0x228
    uint32_t uiLastFree;            // +0x22c
    ScatterEntry* pTerminator;      // +0x230
    uint8_t staticBuf[0x180];       // +0x238
    ScatterEntry* pTable;           // +0x3b8

    template <class Functor>
    __forceinline bool ConditionalRemoveAt(ScatterEntry* apTable, uint32_t auiHashValue, const uint32_t& arKey, Functor& arFunctor)
    {
        if (apTable) {
            ScatterEntry* entry = &apTable[auiHashValue & (uiSize - 1)];
            if (entry->next) {
                ScatterEntry* pprevElem = 0;
                do {
                    if (entry->key == arKey) {
                        arFunctor(entry->value);
                        ScatterEntry* next = entry->next;
                        if (next == pTerminator) {
                            if (pprevElem) {
                                pprevElem->next = pTerminator;
                            }
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(ScatterEntry), next, sizeof(ScatterEntry));
                            next->next = 0;
                        }
                        ++uiFree;
                        return true;
                    }
                    pprevElem = entry;
                    entry = entry->next;
                } while (entry != pTerminator);
                return false;
            }
        }
        return false;
    }

    template <class T>
    bool UnregisterMessageHandler();
};

// src: PC_PDB_2019 0x140ddeef0
template <>
template <>
bool ActorMovementMessageMap<16>::UnregisterMessageHandler<MovementMessageBlocked>()
{
    uint32_t key = MovementMessageBlocked_GetClassType();
    uint32_t hash;
    BSCRC32::GenerateCRC(hash, key, 0);

    FreeListElem* removed;
    AlwaysMatchExtractValueFunctor fn(&removed);
    bool result = ConditionalRemoveAt(pTable, hash, key, fn);
    if (result) {
        while (_InterlockedCompareExchange(&uiLock, 1, 0) != 0) {
        }
        _mm_mfence();
        removed->pNext = pFree;
        pFree = removed;
        _mm_mfence();
        _InterlockedCompareExchange(&uiLock, 0, 1);
    }
    return result;
}
}   // namespace ns_ActorMovementMessageMap_UnregisterMessageHandler_MovementMessageBlocked

// @f4 0x140ddf010  game/ai/movement/movementmessagemap.h:225
namespace ns_ActorMovementMessageMap_UnregisterMessageHandler_MovementMessageFreezeDirection {
class MovementMessageFreezeDirection;

extern uint32_t MovementMessageFreezeDirection_GetClassType();    // MovementMessageFreezeDirection::GetClassType

namespace BSCRC32 {
void GenerateCRC(uint32_t& result, uint32_t key, uint32_t seed);
}

template <int N>
class ActorMovementMessageMap {
public:
    struct FreeListElem {
        uint8_t RawElem[24];
        FreeListElem* pNext;
    };

    struct ScatterEntry {
        uint32_t key;
        FreeListElem* value;
        ScatterEntry* next;
    };

    struct AlwaysMatchExtractValueFunctor {
        FreeListElem** pValueStore;
        AlwaysMatchExtractValueFunctor(FreeListElem** p) : pValueStore(p) {}
        void operator()(FreeListElem* v) const
        {
            if (pValueStore) {
                *pValueStore = v;
            }
        }
    };

    void* vftable;                  // +0x000
    volatile long uiLock;           // +0x008
    uint32_t unk00c;                // +0x00c
    FreeListElem* pFree;            // +0x010
    uint8_t Elems[0x208];           // +0x018
    uint32_t tableUnk;              // +0x220
    uint32_t uiSize;                // +0x224
    uint32_t uiFree;                // +0x228
    uint32_t uiLastFree;            // +0x22c
    ScatterEntry* pTerminator;      // +0x230
    uint8_t staticBuf[0x180];       // +0x238
    ScatterEntry* pTable;           // +0x3b8

    template <class Functor>
    __forceinline bool ConditionalRemoveAt(ScatterEntry* apTable, uint32_t auiHashValue, const uint32_t& arKey, Functor& arFunctor)
    {
        if (apTable) {
            ScatterEntry* entry = &apTable[auiHashValue & (uiSize - 1)];
            if (entry->next) {
                ScatterEntry* pprevElem = 0;
                do {
                    if (entry->key == arKey) {
                        arFunctor(entry->value);
                        ScatterEntry* next = entry->next;
                        if (next == pTerminator) {
                            if (pprevElem) {
                                pprevElem->next = pTerminator;
                            }
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(ScatterEntry), next, sizeof(ScatterEntry));
                            next->next = 0;
                        }
                        ++uiFree;
                        return true;
                    }
                    pprevElem = entry;
                    entry = entry->next;
                } while (entry != pTerminator);
                return false;
            }
        }
        return false;
    }

    template <class T>
    bool UnregisterMessageHandler();
};

// src: PC_PDB_2019 0x140ddf010
template <>
template <>
bool ActorMovementMessageMap<16>::UnregisterMessageHandler<MovementMessageFreezeDirection>()
{
    uint32_t key = MovementMessageFreezeDirection_GetClassType();
    uint32_t hash;
    BSCRC32::GenerateCRC(hash, key, 0);

    FreeListElem* removed;
    AlwaysMatchExtractValueFunctor fn(&removed);
    bool result = ConditionalRemoveAt(pTable, hash, key, fn);
    if (result) {
        while (_InterlockedCompareExchange(&uiLock, 1, 0) != 0) {
        }
        _mm_mfence();
        removed->pNext = pFree;
        pFree = removed;
        _mm_mfence();
        _InterlockedCompareExchange(&uiLock, 0, 1);
    }
    return result;
}
}   // namespace ns_ActorMovementMessageMap_UnregisterMessageHandler_MovementMessageFreezeDirection

// @f4 0x140ddf130  game/ai/movement/movementmessagemap.h:225
namespace ns_ActorMovementMessageMap_16_UnregisterMessageHandler_MovementMessageJump {
class MovementMessageJump {
public:
    static uint32_t GetClassType();
};

namespace BSCRC32 {
void GenerateCRC(uint32_t& result, uint32_t key, uint32_t seed);
}

template <int N>
class ActorMovementMessageMap {
public:
    struct FreeListElem {
        uint8_t RawElem[24];
        FreeListElem* pNext;
    };

    struct ScatterEntry {
        uint32_t key;
        FreeListElem* value;
        ScatterEntry* next;
    };

    struct AlwaysMatchExtractValueFunctor {
        FreeListElem** pValueStore;
        AlwaysMatchExtractValueFunctor(FreeListElem** p) : pValueStore(p) {}
        void operator()(FreeListElem* v) const
        {
            if (pValueStore) {
                *pValueStore = v;
            }
        }
    };

    void* vftable;                  // +0x000
    volatile long uiLock;           // +0x008
    uint32_t unk00c;                // +0x00c
    FreeListElem* pFree;            // +0x010
    uint8_t Elems[0x208];           // +0x018
    uint32_t tableUnk;              // +0x220
    uint32_t uiSize;                // +0x224
    uint32_t uiFree;                // +0x228
    uint32_t uiLastFree;            // +0x22c
    ScatterEntry* pTerminator;      // +0x230
    uint8_t staticBuf[0x180];       // +0x238
    ScatterEntry* pTable;           // +0x3b8

    template <class Functor>
    __forceinline bool ConditionalRemoveAt(ScatterEntry* apTable, uint32_t auiHashValue, const uint32_t& arKey, Functor& arFunctor)
    {
        if (apTable) {
            ScatterEntry* entry = &apTable[auiHashValue & (uiSize - 1)];
            if (entry->next) {
                ScatterEntry* pprevElem = 0;
                do {
                    if (entry->key == arKey) {
                        arFunctor(entry->value);
                        ScatterEntry* next = entry->next;
                        if (next == pTerminator) {
                            if (pprevElem) {
                                pprevElem->next = pTerminator;
                            }
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(ScatterEntry), next, sizeof(ScatterEntry));
                            next->next = 0;
                        }
                        ++uiFree;
                        return true;
                    }
                    pprevElem = entry;
                    entry = entry->next;
                } while (entry != pTerminator);
                return false;
            }
        }
        return false;
    }

    template <class T>
    bool UnregisterMessageHandler();
};

// src: PC_PDB_2019 0x140ddf130
template <>
template <>
bool ActorMovementMessageMap<16>::UnregisterMessageHandler<MovementMessageJump>()
{
    uint32_t key = MovementMessageJump::GetClassType();
    uint32_t hash;
    BSCRC32::GenerateCRC(hash, key, 0);

    FreeListElem* removed;
    AlwaysMatchExtractValueFunctor fn(&removed);
    bool result = ConditionalRemoveAt(pTable, hash, key, fn);
    if (result) {
        while (_InterlockedCompareExchange(&uiLock, 1, 0) != 0) {
        }
        _mm_mfence();
        removed->pNext = pFree;
        pFree = removed;
        _mm_mfence();
        _InterlockedCompareExchange(&uiLock, 0, 1);
    }
    return result;
}
}   // namespace ns_ActorMovementMessageMap_16_UnregisterMessageHandler_MovementMessageJump

// @f4 0x140ddf250  game/ai/movement/movementmessagemap.h:225
namespace ns_ActorMovementMessageMap_UnregisterMessageHandler_MovementMessageNewPath {
extern "C" {
extern uint32_t MovementMessageNewPath_GetClassType_icrc;
extern const char string_2[];
void __fastcall BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* outHash, const char* str, uint32_t len, uint32_t seed);
void __fastcall BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t val, uint32_t seed);
}

struct Handler {
    uint8_t pad00[0x18];
    Handler* pNext;
};

struct Entry {
    uint32_t key;
    uint32_t pad04;
    Handler* val;
    Entry* next;
};

struct Table {
    uint8_t pad00[0x08];
    volatile long kLock;
    uint32_t pad0c;
    Handler* pDeferredHead;
    uint8_t pad18[0x224 - 0x18];
    uint32_t uiCapacity;
    uint32_t uiFreeCount;
    uint32_t pad22c;
    Entry* pSentinel;
    uint8_t pad238[0x3b8 - 0x238];
    Entry* pEntries;

    __forceinline bool EraseBucket(Entry* cur, uint32_t key, Handler** outVal) {
        Entry* prev = 0;
        do {
            if (cur->key == key) {
                if (outVal) {
                    *outVal = cur->val;
                }
                Entry* next = cur->next;
                if (next == pSentinel) {
                    if (prev) {
                        prev->next = pSentinel;
                    }
                    cur->next = 0;
                } else {
                    cur->next = 0;
                    memcpy_s(cur, sizeof(Entry), next, sizeof(Entry));
                    next->next = 0;
                }
                ++uiFreeCount;
                return true;
            }
            prev = cur;
            cur = cur->next;
        } while (cur != pSentinel);
        return false;
    }

    bool UnregisterMessageHandler();
};

// Removes the registered message handler from the scatter table and queues it for deferred cleanup.
// src: PC_PDB_2019 0x140ddf250
bool Table::UnregisterMessageHandler() {
    if (MovementMessageNewPath_GetClassType_icrc == 0) {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&MovementMessageNewPath_GetClassType_icrc, string_2, BSCRC32::FORCE_CASE_NONE, 0);
    }
    uint32_t key = MovementMessageNewPath_GetClassType_icrc;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    if (pEntries) {
        Entry* cur = &pEntries[hash & (uiCapacity - 1)];
        if (cur->next) {
            Handler* pprevElem;
            if (EraseBucket(cur, key, &pprevElem)) {
                while (_InterlockedCompareExchange(&kLock, 1, 0) != 0) {}
                _mm_mfence();
                pprevElem->pNext = pDeferredHead;
                pDeferredHead = pprevElem;
                _mm_mfence();
                _InterlockedCompareExchange(&kLock, 0, 1);
                return true;
            }
            return false;
        }
    }
    return false;
}
}   // namespace ns_ActorMovementMessageMap_UnregisterMessageHandler_MovementMessageNewPath

// @f4 0x140ddf390  game/ai/movement/movementmessagemap.h:225
namespace ns_ActorMovementMessageMap_UnregisterMessageHandler_MovementMessagePathComplete {
extern "C" {
extern uint32_t MovementMessagePathComplete_GetClassType_icrc;
extern const char string_4[];
void __fastcall BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* outHash, const char* str, uint32_t len, uint32_t seed);
void __fastcall BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t val, uint32_t seed);
}

struct Handler {
    uint8_t pad00[0x18];
    Handler* pNext;
};

struct Entry {
    uint32_t key;
    uint32_t pad04;
    Handler* val;
    Entry* next;
};

struct Table {
    uint8_t pad00[0x08];
    volatile long kLock;
    uint32_t pad0c;
    Handler* pDeferredHead;
    uint8_t pad18[0x224 - 0x18];
    uint32_t uiCapacity;
    uint32_t uiFreeCount;
    uint32_t pad22c;
    Entry* pSentinel;
    uint8_t pad238[0x3b8 - 0x238];
    Entry* pEntries;

    __forceinline bool EraseBucket(Entry* cur, uint32_t key, Handler** outVal) {
        Entry* prev = 0;
        do {
            if (cur->key == key) {
                if (outVal) {
                    *outVal = cur->val;
                }
                Entry* next = cur->next;
                if (next == pSentinel) {
                    if (prev) {
                        prev->next = pSentinel;
                    }
                    cur->next = 0;
                } else {
                    cur->next = 0;
                    memcpy_s(cur, sizeof(Entry), next, sizeof(Entry));
                    next->next = 0;
                }
                ++uiFreeCount;
                return true;
            }
            prev = cur;
            cur = cur->next;
        } while (cur != pSentinel);
        return false;
    }

    bool UnregisterMessageHandler();
};

// Removes the registered message handler from the scatter table and queues it for deferred cleanup.
// src: PC_PDB_2019 0x140ddf390
bool Table::UnregisterMessageHandler() {
    if (MovementMessagePathComplete_GetClassType_icrc == 0) {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&MovementMessagePathComplete_GetClassType_icrc, string_4, BSCRC32::FORCE_CASE_NONE, 0);
    }
    uint32_t key = MovementMessagePathComplete_GetClassType_icrc;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    if (pEntries) {
        Entry* cur = &pEntries[hash & (uiCapacity - 1)];
        if (cur->next) {
            Handler* pprevElem;
            if (EraseBucket(cur, key, &pprevElem)) {
                while (_InterlockedCompareExchange(&kLock, 1, 0) != 0) {}
                _mm_mfence();
                pprevElem->pNext = pDeferredHead;
                pDeferredHead = pprevElem;
                _mm_mfence();
                _InterlockedCompareExchange(&kLock, 0, 1);
                return true;
            }
            return false;
        }
    }
    return false;
}
}   // namespace ns_ActorMovementMessageMap_UnregisterMessageHandler_MovementMessagePathComplete

// @f4 0x140ddf4d0  game/ai/movement/movementmessagemap.h:225
namespace ns_ActorMovementMessageMap_UnregisterMessageHandler_MovementMessagePathFailed {
extern "C" {
extern uint32_t MovementMessagePathFailed_GetClassType_icrc;
extern const char string_5[];
void __fastcall BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* outHash, const char* str, uint32_t len, uint32_t seed);
void __fastcall BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t val, uint32_t seed);
}

struct Handler {
    uint8_t pad00[0x18];
    Handler* pNext;
};

struct Entry {
    uint32_t key;
    uint32_t pad04;
    Handler* val;
    Entry* next;
};

struct Table {
    uint8_t pad00[0x08];
    volatile long kLock;
    uint32_t pad0c;
    Handler* pDeferredHead;
    uint8_t pad18[0x224 - 0x18];
    uint32_t uiCapacity;
    uint32_t uiFreeCount;
    uint32_t pad22c;
    Entry* pSentinel;
    uint8_t pad238[0x3b8 - 0x238];
    Entry* pEntries;

    __forceinline bool EraseBucket(Entry* cur, uint32_t key, Handler** outVal) {
        Entry* prev = 0;
        do {
            if (cur->key == key) {
                if (outVal) {
                    *outVal = cur->val;
                }
                Entry* next = cur->next;
                if (next == pSentinel) {
                    if (prev) {
                        prev->next = pSentinel;
                    }
                    cur->next = 0;
                } else {
                    cur->next = 0;
                    memcpy_s(cur, sizeof(Entry), next, sizeof(Entry));
                    next->next = 0;
                }
                ++uiFreeCount;
                return true;
            }
            prev = cur;
            cur = cur->next;
        } while (cur != pSentinel);
        return false;
    }

    bool UnregisterMessageHandler();
};

// Removes the registered message handler from the scatter table and queues it for deferred cleanup.
// src: PC_PDB_2019 0x140ddf4d0
bool Table::UnregisterMessageHandler() {
    if (MovementMessagePathFailed_GetClassType_icrc == 0) {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&MovementMessagePathFailed_GetClassType_icrc, string_5, BSCRC32::FORCE_CASE_NONE, 0);
    }
    uint32_t key = MovementMessagePathFailed_GetClassType_icrc;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    if (pEntries) {
        Entry* cur = &pEntries[hash & (uiCapacity - 1)];
        if (cur->next) {
            Handler* pprevElem;
            if (EraseBucket(cur, key, &pprevElem)) {
                while (_InterlockedCompareExchange(&kLock, 1, 0) != 0) {}
                _mm_mfence();
                pprevElem->pNext = pDeferredHead;
                pDeferredHead = pprevElem;
                _mm_mfence();
                _InterlockedCompareExchange(&kLock, 0, 1);
                return true;
            }
            return false;
        }
    }
    return false;
}
}   // namespace ns_ActorMovementMessageMap_UnregisterMessageHandler_MovementMessagePathFailed

// @f4 0x140ddf610  game/ai/movement/movementmessagemap.h:225
namespace ns_ActorMovementMessageMap_UnregisterMessageHandler_MovementMessagePlayIdle {
class MovementMessagePlayIdle;

extern uint32_t MovementMessagePlayIdle_GetClassType();    // MovementMessagePlayIdle::GetClassType

namespace BSCRC32 {
void GenerateCRC(uint32_t& result, uint32_t key, uint32_t seed);
}

template <int N>
class ActorMovementMessageMap {
public:
    struct FreeListElem {
        uint8_t RawElem[24];
        FreeListElem* pNext;
    };

    struct ScatterEntry {
        uint32_t key;
        FreeListElem* value;
        ScatterEntry* next;
    };

    struct AlwaysMatchExtractValueFunctor {
        FreeListElem** pValueStore;
        AlwaysMatchExtractValueFunctor(FreeListElem** p) : pValueStore(p) {}
        void operator()(FreeListElem* v) const
        {
            if (pValueStore) {
                *pValueStore = v;
            }
        }
    };

    void* vftable;                  // +0x000
    volatile long uiLock;           // +0x008
    uint32_t unk00c;                // +0x00c
    FreeListElem* pFree;            // +0x010
    uint8_t Elems[0x208];           // +0x018
    uint32_t tableUnk;              // +0x220
    uint32_t uiSize;                // +0x224
    uint32_t uiFree;                // +0x228
    uint32_t uiLastFree;            // +0x22c
    ScatterEntry* pTerminator;      // +0x230
    uint8_t staticBuf[0x180];       // +0x238
    ScatterEntry* pTable;           // +0x3b8

    template <class Functor>
    __forceinline bool ConditionalRemoveAt(ScatterEntry* apTable, uint32_t auiHashValue, const uint32_t& arKey, Functor& arFunctor)
    {
        if (apTable) {
            ScatterEntry* entry = &apTable[auiHashValue & (uiSize - 1)];
            if (entry->next) {
                ScatterEntry* pprevElem = 0;
                do {
                    if (entry->key == arKey) {
                        arFunctor(entry->value);
                        ScatterEntry* next = entry->next;
                        if (next == pTerminator) {
                            if (pprevElem) {
                                pprevElem->next = pTerminator;
                            }
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(ScatterEntry), next, sizeof(ScatterEntry));
                            next->next = 0;
                        }
                        ++uiFree;
                        return true;
                    }
                    pprevElem = entry;
                    entry = entry->next;
                } while (entry != pTerminator);
                return false;
            }
        }
        return false;
    }

    template <class T>
    bool UnregisterMessageHandler();
};

// src: PC_PDB_2019 0x140ddf610
template <>
template <>
bool ActorMovementMessageMap<16>::UnregisterMessageHandler<MovementMessagePlayIdle>()
{
    uint32_t key = MovementMessagePlayIdle_GetClassType();
    uint32_t hash;
    BSCRC32::GenerateCRC(hash, key, 0);

    FreeListElem* removed;
    AlwaysMatchExtractValueFunctor fn(&removed);
    bool result = ConditionalRemoveAt(pTable, hash, key, fn);
    if (result) {
        while (_InterlockedCompareExchange(&uiLock, 1, 0) != 0) {
        }
        _mm_mfence();
        removed->pNext = pFree;
        pFree = removed;
        _mm_mfence();
        _InterlockedCompareExchange(&uiLock, 0, 1);
    }
    return result;
}
}   // namespace ns_ActorMovementMessageMap_UnregisterMessageHandler_MovementMessagePlayIdle

// @f4 0x140ddf730  game/ai/movement/movementmessagemap.h:225
namespace ns_ActorMovementMessageMap_UnregisterMessageHandler_MovementMessageSetStaticPath {
class MovementMessageSetStaticPath;

extern uint32_t MovementMessageSetStaticPath_GetClassType();    // MovementMessageSetStaticPath::GetClassType

namespace BSCRC32 {
void GenerateCRC(uint32_t& result, uint32_t key, uint32_t seed);
}

template <int N>
class ActorMovementMessageMap {
public:
    struct FreeListElem {
        uint8_t RawElem[24];
        FreeListElem* pNext;
    };

    struct ScatterEntry {
        uint32_t key;
        FreeListElem* value;
        ScatterEntry* next;
    };

    struct AlwaysMatchExtractValueFunctor {
        FreeListElem** pValueStore;
        AlwaysMatchExtractValueFunctor(FreeListElem** p) : pValueStore(p) {}
        void operator()(FreeListElem* v) const
        {
            if (pValueStore) {
                *pValueStore = v;
            }
        }
    };

    void* vftable;                  // +0x000
    volatile long uiLock;           // +0x008
    uint32_t unk00c;                // +0x00c
    FreeListElem* pFree;            // +0x010
    uint8_t Elems[0x208];           // +0x018
    uint32_t tableUnk;              // +0x220
    uint32_t uiSize;                // +0x224
    uint32_t uiFree;                // +0x228
    uint32_t uiLastFree;            // +0x22c
    ScatterEntry* pTerminator;      // +0x230
    uint8_t staticBuf[0x180];       // +0x238
    ScatterEntry* pTable;           // +0x3b8

    template <class Functor>
    __forceinline bool ConditionalRemoveAt(ScatterEntry* apTable, uint32_t auiHashValue, const uint32_t& arKey, Functor& arFunctor)
    {
        if (apTable) {
            ScatterEntry* entry = &apTable[auiHashValue & (uiSize - 1)];
            if (entry->next) {
                ScatterEntry* pprevElem = 0;
                do {
                    if (entry->key == arKey) {
                        arFunctor(entry->value);
                        ScatterEntry* next = entry->next;
                        if (next == pTerminator) {
                            if (pprevElem) {
                                pprevElem->next = pTerminator;
                            }
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(ScatterEntry), next, sizeof(ScatterEntry));
                            next->next = 0;
                        }
                        ++uiFree;
                        return true;
                    }
                    pprevElem = entry;
                    entry = entry->next;
                } while (entry != pTerminator);
                return false;
            }
        }
        return false;
    }

    template <class T>
    bool UnregisterMessageHandler();
};

// src: PC_PDB_2019 0x140ddf730
template <>
template <>
bool ActorMovementMessageMap<16>::UnregisterMessageHandler<MovementMessageSetStaticPath>()
{
    uint32_t key = MovementMessageSetStaticPath_GetClassType();
    uint32_t hash;
    BSCRC32::GenerateCRC(hash, key, 0);

    FreeListElem* removed;
    AlwaysMatchExtractValueFunctor fn(&removed);
    bool result = ConditionalRemoveAt(pTable, hash, key, fn);
    if (result) {
        while (_InterlockedCompareExchange(&uiLock, 1, 0) != 0) {
        }
        _mm_mfence();
        removed->pNext = pFree;
        pFree = removed;
        _mm_mfence();
        _InterlockedCompareExchange(&uiLock, 0, 1);
    }
    return result;
}
}   // namespace ns_ActorMovementMessageMap_UnregisterMessageHandler_MovementMessageSetStaticPath

// @f4 0x140ddf850  game/ai/movement/movementmessagemap.h:225
namespace ns_ActorMovementMessageMap_UnregisterMessageHandler_MovementMessageUpdateRequestImmediate {
extern "C" {
extern uint32_t MovementMessageUpdateRequestImmediate_GetClassType_icrc;
extern const char string_3[];
void __fastcall BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* outHash, const char* str, uint32_t len, uint32_t seed);
void __fastcall BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t val, uint32_t seed);
}

struct Handler {
    uint8_t pad00[0x18];
    Handler* pNext;
};

struct Entry {
    uint32_t key;
    uint32_t pad04;
    Handler* val;
    Entry* next;
};

struct Table {
    uint8_t pad00[0x08];
    volatile long kLock;
    uint32_t pad0c;
    Handler* pDeferredHead;
    uint8_t pad18[0x224 - 0x18];
    uint32_t uiCapacity;
    uint32_t uiFreeCount;
    uint32_t pad22c;
    Entry* pSentinel;
    uint8_t pad238[0x3b8 - 0x238];
    Entry* pEntries;

    __forceinline bool EraseBucket(Entry* cur, uint32_t key, Handler** outVal) {
        Entry* prev = 0;
        do {
            if (cur->key == key) {
                if (outVal) {
                    *outVal = cur->val;
                }
                Entry* next = cur->next;
                if (next == pSentinel) {
                    if (prev) {
                        prev->next = pSentinel;
                    }
                    cur->next = 0;
                } else {
                    cur->next = 0;
                    memcpy_s(cur, sizeof(Entry), next, sizeof(Entry));
                    next->next = 0;
                }
                ++uiFreeCount;
                return true;
            }
            prev = cur;
            cur = cur->next;
        } while (cur != pSentinel);
        return false;
    }

    bool UnregisterMessageHandler();
};

// Removes the registered message handler from the scatter table and queues it for deferred cleanup.
// src: PC_PDB_2019 0x140ddf850
bool Table::UnregisterMessageHandler() {
    if (MovementMessageUpdateRequestImmediate_GetClassType_icrc == 0) {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&MovementMessageUpdateRequestImmediate_GetClassType_icrc, string_3, BSCRC32::FORCE_CASE_NONE, 0);
    }
    uint32_t key = MovementMessageUpdateRequestImmediate_GetClassType_icrc;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    if (pEntries) {
        Entry* cur = &pEntries[hash & (uiCapacity - 1)];
        if (cur->next) {
            Handler* pprevElem;
            if (EraseBucket(cur, key, &pprevElem)) {
                while (_InterlockedCompareExchange(&kLock, 1, 0) != 0) {}
                _mm_mfence();
                pprevElem->pNext = pDeferredHead;
                pDeferredHead = pprevElem;
                _mm_mfence();
                _InterlockedCompareExchange(&kLock, 0, 1);
                return true;
            }
            return false;
        }
    }
    return false;
}
}   // namespace ns_ActorMovementMessageMap_UnregisterMessageHandler_MovementMessageUpdateRequestImmediate

// @f4 0x140ddf990  game/ai/movement/movementmessagemap.h:225
namespace ns_ActorMovementMessageMap_UnregisterMessageHandler_MovementMessageWarpToLocation {
class MovementMessageWarpToLocation;

extern uint32_t MovementMessageWarpToLocation_GetClassType();    // MovementMessageWarpToLocation::GetClassType

namespace BSCRC32 {
void GenerateCRC(uint32_t& result, uint32_t key, uint32_t seed);
}

template <int N>
class ActorMovementMessageMap {
public:
    struct FreeListElem {
        uint8_t RawElem[24];
        FreeListElem* pNext;
    };

    struct ScatterEntry {
        uint32_t key;
        FreeListElem* value;
        ScatterEntry* next;
    };

    struct AlwaysMatchExtractValueFunctor {
        FreeListElem** pValueStore;
        AlwaysMatchExtractValueFunctor(FreeListElem** p) : pValueStore(p) {}
        void operator()(FreeListElem* v) const
        {
            if (pValueStore) {
                *pValueStore = v;
            }
        }
    };

    void* vftable;                  // +0x000
    volatile long uiLock;           // +0x008
    uint32_t unk00c;                // +0x00c
    FreeListElem* pFree;            // +0x010
    uint8_t Elems[0x208];           // +0x018
    uint32_t tableUnk;              // +0x220
    uint32_t uiSize;                // +0x224
    uint32_t uiFree;                // +0x228
    uint32_t uiLastFree;            // +0x22c
    ScatterEntry* pTerminator;      // +0x230
    uint8_t staticBuf[0x180];       // +0x238
    ScatterEntry* pTable;           // +0x3b8

    template <class Functor>
    __forceinline bool ConditionalRemoveAt(ScatterEntry* apTable, uint32_t auiHashValue, const uint32_t& arKey, Functor& arFunctor)
    {
        if (apTable) {
            ScatterEntry* entry = &apTable[auiHashValue & (uiSize - 1)];
            if (entry->next) {
                ScatterEntry* pprevElem = 0;
                do {
                    if (entry->key == arKey) {
                        arFunctor(entry->value);
                        ScatterEntry* next = entry->next;
                        if (next == pTerminator) {
                            if (pprevElem) {
                                pprevElem->next = pTerminator;
                            }
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(ScatterEntry), next, sizeof(ScatterEntry));
                            next->next = 0;
                        }
                        ++uiFree;
                        return true;
                    }
                    pprevElem = entry;
                    entry = entry->next;
                } while (entry != pTerminator);
                return false;
            }
        }
        return false;
    }

    template <class T>
    bool UnregisterMessageHandler();
};

// src: PC_PDB_2019 0x140ddf990
template <>
template <>
bool ActorMovementMessageMap<16>::UnregisterMessageHandler<MovementMessageWarpToLocation>()
{
    uint32_t key = MovementMessageWarpToLocation_GetClassType();
    uint32_t hash;
    BSCRC32::GenerateCRC(hash, key, 0);

    FreeListElem* removed;
    AlwaysMatchExtractValueFunctor fn(&removed);
    bool result = ConditionalRemoveAt(pTable, hash, key, fn);
    if (result) {
        while (_InterlockedCompareExchange(&uiLock, 1, 0) != 0) {
        }
        _mm_mfence();
        removed->pNext = pFree;
        pFree = removed;
        _mm_mfence();
        _InterlockedCompareExchange(&uiLock, 0, 1);
    }
    return result;
}
}   // namespace ns_ActorMovementMessageMap_UnregisterMessageHandler_MovementMessageWarpToLocation

// @f4 0x140ddfab0  game/ai/movement/movementmessagemap.h:225
namespace ns_ActorMovementMessageMap_UnregisterMessageHandler_MovementMessageWarpToMultiple {
class MovementMessageWarpToMultiple;

extern uint32_t MovementMessageWarpToMultiple_GetClassType();    // MovementMessageWarpToMultiple::GetClassType

namespace BSCRC32 {
void GenerateCRC(uint32_t& result, uint32_t key, uint32_t seed);
}

template <int N>
class ActorMovementMessageMap {
public:
    struct FreeListElem {
        uint8_t RawElem[24];
        FreeListElem* pNext;
    };

    struct ScatterEntry {
        uint32_t key;
        FreeListElem* value;
        ScatterEntry* next;
    };

    struct AlwaysMatchExtractValueFunctor {
        FreeListElem** pValueStore;
        AlwaysMatchExtractValueFunctor(FreeListElem** p) : pValueStore(p) {}
        void operator()(FreeListElem* v) const
        {
            if (pValueStore) {
                *pValueStore = v;
            }
        }
    };

    void* vftable;                  // +0x000
    volatile long uiLock;           // +0x008
    uint32_t unk00c;                // +0x00c
    FreeListElem* pFree;            // +0x010
    uint8_t Elems[0x208];           // +0x018
    uint32_t tableUnk;              // +0x220
    uint32_t uiSize;                // +0x224
    uint32_t uiFree;                // +0x228
    uint32_t uiLastFree;            // +0x22c
    ScatterEntry* pTerminator;      // +0x230
    uint8_t staticBuf[0x180];       // +0x238
    ScatterEntry* pTable;           // +0x3b8

    template <class Functor>
    __forceinline bool ConditionalRemoveAt(ScatterEntry* apTable, uint32_t auiHashValue, const uint32_t& arKey, Functor& arFunctor)
    {
        if (apTable) {
            ScatterEntry* entry = &apTable[auiHashValue & (uiSize - 1)];
            if (entry->next) {
                ScatterEntry* pprevElem = 0;
                do {
                    if (entry->key == arKey) {
                        arFunctor(entry->value);
                        ScatterEntry* next = entry->next;
                        if (next == pTerminator) {
                            if (pprevElem) {
                                pprevElem->next = pTerminator;
                            }
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(ScatterEntry), next, sizeof(ScatterEntry));
                            next->next = 0;
                        }
                        ++uiFree;
                        return true;
                    }
                    pprevElem = entry;
                    entry = entry->next;
                } while (entry != pTerminator);
                return false;
            }
        }
        return false;
    }

    template <class T>
    bool UnregisterMessageHandler();
};

// src: PC_PDB_2019 0x140ddfab0
template <>
template <>
bool ActorMovementMessageMap<16>::UnregisterMessageHandler<MovementMessageWarpToMultiple>()
{
    uint32_t key = MovementMessageWarpToMultiple_GetClassType();
    uint32_t hash;
    BSCRC32::GenerateCRC(hash, key, 0);

    FreeListElem* removed;
    AlwaysMatchExtractValueFunctor fn(&removed);
    bool result = ConditionalRemoveAt(pTable, hash, key, fn);
    if (result) {
        while (_InterlockedCompareExchange(&uiLock, 1, 0) != 0) {
        }
        _mm_mfence();
        removed->pNext = pFree;
        pFree = removed;
        _mm_mfence();
        _InterlockedCompareExchange(&uiLock, 0, 1);
    }
    return result;
}
}   // namespace ns_ActorMovementMessageMap_UnregisterMessageHandler_MovementMessageWarpToMultiple

// @f4 0x140ddfd70  game/ai/movement/movementmessagemap.h:172
namespace ns_ActorMovementMessageMap_16_ctor {
extern const uint32_t BSTScatterTableKernel_deadbeef_BSTFreeListElem;

// The fixed free list of handler wrappers at the start of the map.
struct HandlerFreeList {
	void* vtable;
	uint32_t lock;
	uint32_t pad0C;
	void* freeHead;
	uint8_t storage[0x200];

	HandlerFreeList* BSTStaticFreeList_ctor();
};

// Hash map of message handlers with inline storage for sixteen entries.
struct HandlerTable {
	uint64_t unk00;
	uint32_t unk08;
	uint32_t capacity;  // 0x0C
	uint32_t free;      // 0x10
	uint32_t good;      // 0x14
	const void* sentinel;  // 0x18
	uint8_t storage[0x180];
	void* entries;  // 0x1A0
};

struct ActorMovementMessageMap16 {
	HandlerFreeList freeList;
	HandlerTable handlers;  // 0x218

	ActorMovementMessageMap16* ActorMovementMessageMap_16_ctor();
};

// Builds the free list, then an empty handler table.
ActorMovementMessageMap16* ActorMovementMessageMap16::ActorMovementMessageMap_16_ctor()
{
	freeList.BSTStaticFreeList_ctor();
	handlers.capacity = 0;
	handlers.free = 0;
	handlers.good = 0;
	handlers.sentinel = &BSTScatterTableKernel_deadbeef_BSTFreeListElem;
	handlers.entries = 0;
	return this;
}
}   // namespace ns_ActorMovementMessageMap_16_ctor

// @f4 0x140ddfdb0  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_Actor_ctor_uint {
class Actor;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<Actor*>: a BSTArray<Actor*, BSScrapArrayAllocator>.
class ActorPtrScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    ActorPtrScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
ActorPtrScrapArray* ActorPtrScrapArray::BSScrapArray(uint32_t auiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, auiReserveSize, sizeof(Actor*));
    return this;
}
}   // namespace ns_BSScrapArray_Actor_ctor_uint

// @f4 0x140ddfe20  bscore/BSScrapArray.inl:48
namespace ns_BSScrapArray_TESBoundObject_ctor_Actor {
void BSTArray_TESBoundObject_BSScrapArrayAllocator_ctor_uint(void* apThis);

void* BSScrapArray_TESBoundObject_ctor_uint(void* apThis)
{
	BSTArray_TESBoundObject_BSScrapArrayAllocator_ctor_uint(apThis);
	return apThis;
}
}   // namespace ns_BSScrapArray_TESBoundObject_ctor_Actor

// @f4 0x140ddfe40  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_TESPackage_ctor {
// Object whose fields are anonymous in the game's type information.
struct UnkObject {
    void* unk00;      // +0x00
    void* unk08;      // +0x08
    uint32_t unk10;   // +0x10
    void* unk18;      // +0x18
};

extern void BSTArrayBase_ctor(void*);

UnkObject* BSScrapArray_TESPackage_ctor(UnkObject* obj)
{
    obj->unk00 = 0;
    obj->unk08 = 0;
    obj->unk10 = 0;
    BSTArrayBase_ctor(&obj->unk18);
    return obj;
}
}   // namespace ns_BSScrapArray_TESPackage_ctor

// @f4 0x140ddfe70  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_BSTTuple_unsigned_int_unsigned_int_ctor_Actor {
// Object whose fields are anonymous in the game's type information.
struct UnkObject {
    void* unk00;      // +0x00
    void* unk08;      // +0x08
    uint32_t unk10;   // +0x10
    void* unk18;      // +0x18
};

extern void BSTArrayBase_ctor(void*);

UnkObject* BSScrapArray_BSTTuple_unsigned_int_unsigned_int_ctor(UnkObject* obj)
{
    obj->unk00 = 0;
    obj->unk08 = 0;
    obj->unk10 = 0;
    BSTArrayBase_ctor(&obj->unk18);
    return obj;
}
}   // namespace ns_BSScrapArray_BSTTuple_unsigned_int_unsigned_int_ctor_Actor

// @f4 0x140ddfea0  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_InteractionUtils_InteractionData_ctor_Actor {
// Object whose fields are anonymous in the game's type information.
struct UnkObject {
    void* unk00;      // +0x00
    void* unk08;      // +0x08
    uint32_t unk10;   // +0x10
    void* unk18;      // +0x18
};

extern void BSTArrayBase_ctor(void*);

UnkObject* BSScrapArray_InteractionUtils_InteractionData_ctor_Actor(UnkObject* obj)
{
    obj->unk00 = 0;
    obj->unk08 = 0;
    obj->unk10 = 0;
    BSTArrayBase_ctor(&obj->unk18);
    return obj;
}
}   // namespace ns_BSScrapArray_InteractionUtils_InteractionData_ctor_Actor

// @f4 0x140ddfed0  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_AnimationSpeedInformationTypes_RequestedSpeed_ctor {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<AnimationSpeedInformationTypes::RequestedSpeed>: a BSTArray<AnimationSpeedInformationTypes::RequestedSpeed, BSScrapArrayAllocator>.
class AnimationSpeedInformationTypes_RequestedSpeedScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    AnimationSpeedInformationTypes_RequestedSpeedScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
AnimationSpeedInformationTypes_RequestedSpeedScrapArray* AnimationSpeedInformationTypes_RequestedSpeedScrapArray::BSScrapArray(uint32_t auiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, auiReserveSize, 4  /* sizeof(AnimationSpeedInformationTypes::RequestedSpeed) */);
    return this;
}
}   // namespace ns_BSScrapArray_AnimationSpeedInformationTypes_RequestedSpeed_ctor

// @f4 0x140ddff40  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_BGSObjectInstance_ctor {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BGSObjectInstance>: a BSTArray<BGSObjectInstance, BSScrapArrayAllocator>.
class BGSObjectInstanceScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BGSObjectInstanceScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BGSObjectInstanceScrapArray* BGSObjectInstanceScrapArray::BSScrapArray(uint32_t auiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, auiReserveSize, 16  /* sizeof(BGSObjectInstance) */);
    return this;
}
}   // namespace ns_BSScrapArray_BGSObjectInstance_ctor

// @f4 0x140ddffb0  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_EquippedWeapon_ctor {
// Object whose fields are anonymous in the game's type information.
struct UnkObject {
    void* unk00;      // +0x00
    void* unk08;      // +0x08
    uint32_t unk10;   // +0x10
    void* unk18;      // +0x18
};

extern void BSTArrayBase_ctor(void*);

UnkObject* BSScrapArray_EquippedWeapon_ctor(UnkObject* obj)
{
    obj->unk00 = 0;
    obj->unk08 = 0;
    obj->unk10 = 0;
    BSTArrayBase_ctor(&obj->unk18);
    return obj;
}
}   // namespace ns_BSScrapArray_EquippedWeapon_ctor

// @f4 0x140ddffe0  bsanimation/BSAnimationGraphChannel.h:109
namespace ns_BSTAnimationGraphDataChannel_Actor_int_ActorWantBlockChannel_ctor {
// BSFixedString: one pooled string pointer.  src: symbol map (copy constructor name)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    const char* data;
};

class Actor;
class ActorWantBlockChannel;

// Intrusive reference count base.  src: reasoned (zeroed before the vtable store, i.e. by a base constructor)
struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}
    uint32_t refCount;
};

// src: RTTI (BSAnimationGraphChannel): a named, reference-counted channel feeding a value into an animation graph
class BSAnimationGraphChannel : public BSIntrusiveRefCounted {
public:
    // Copies the name; the count is zeroed by the base.
    BSAnimationGraphChannel(const BSFixedString& name) : name(name) {}
    virtual ~BSAnimationGraphChannel();

    BSFixedString name;
};

// src: RTTI (BSTAnimationGraphDataChannel<Ref, T, Channel>): the channel's value and the object it reads it from
template <class Ref, class T, class Channel>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel {
public:
    // Zeroes the value before copying the initial one.
    BSTAnimationGraphDataChannel(const BSFixedString& name, Ref* ref, const T& initial)
        : BSAnimationGraphChannel(name), value(0), ref(ref)
    {
        value = initial;
    }
    virtual ~BSTAnimationGraphDataChannel();

    T value;
    Ref* ref;
};

// src: RTTI (constructor of the BSTAnimationGraphDataChannel whose vtable it stores)
template BSTAnimationGraphDataChannel<Actor, int, ActorWantBlockChannel>::BSTAnimationGraphDataChannel(
    const BSFixedString& name, Actor* ref, const int& initial);
}   // namespace ns_BSTAnimationGraphDataChannel_Actor_int_ActorWantBlockChannel_ctor

// @f4 0x140de0040  bsanimation/BSAnimationGraphChannel.h:109
namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorCCNormDotUpChannel_ctor {
// BSFixedString: one pooled string pointer.  src: symbol map (copy constructor name)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    const char* data;
};

class Actor;
class ActorCCNormDotUpChannel;

// Intrusive reference count base.  src: reasoned (zeroed before the vtable store, i.e. by a base constructor)
struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}
    uint32_t refCount;
};

// src: RTTI (BSAnimationGraphChannel): a named, reference-counted channel feeding a value into an animation graph
class BSAnimationGraphChannel : public BSIntrusiveRefCounted {
public:
    // Copies the name; the count is zeroed by the base.
    BSAnimationGraphChannel(const BSFixedString& name) : name(name) {}
    virtual ~BSAnimationGraphChannel();

    BSFixedString name;
};

// src: RTTI (BSTAnimationGraphDataChannel<Ref, T, Channel>): the channel's value and the object it reads it from
template <class Ref, class T, class Channel>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel {
public:
    // Zeroes the value before copying the initial one.
    BSTAnimationGraphDataChannel(const BSFixedString& name, Ref* ref, const T& initial)
        : BSAnimationGraphChannel(name), value(0), ref(ref)
    {
        value = initial;
    }
    virtual ~BSTAnimationGraphDataChannel();

    T value;
    Ref* ref;
};

// src: RTTI (constructor of the BSTAnimationGraphDataChannel whose vtable it stores)
template BSTAnimationGraphDataChannel<Actor, float, ActorCCNormDotUpChannel>::BSTAnimationGraphDataChannel(
    const BSFixedString& name, Actor* ref, const float& initial);
}   // namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorCCNormDotUpChannel_ctor

// @f4 0x140de00a0  bsanimation/BSAnimationGraphChannel.h:109
namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorDirectionChannel_ctor {
// src: Bethesda's BSFixedString (copy constructor is an import)
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& other) throw();
    void* data;
};

// src: Bethesda's intrusive reference count base
struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted() : refCount(0) {}
    uint32_t refCount;
};

void ActorDirectionChannel_Actor_float_ctor(void* member) throw(); // constructor of the member at 0x20

struct BSAnimationGraphChannel_Member
{
    BSAnimationGraphChannel_Member() throw() { ActorDirectionChannel_Actor_float_ctor(this); }
    uint64_t data;
};

// src: RTTI
class BSAnimationGraphChannel : public BSIntrusiveRefCounted
{
public:
    BSAnimationGraphChannel(const BSFixedString& name) throw() : channelName(name), value(0) {}
    virtual ~BSAnimationGraphChannel();

    BSFixedString                  channelName; // 0x10
    uint32_t                       value;       // 0x18
    BSAnimationGraphChannel_Member unk20;       // 0x20
};

class ActorDirectionChannel;

// src: RTTI
template <class T, class V, class C>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel
{
public:
    BSTAnimationGraphDataChannel(const BSFixedString& name, T* object, const uint32_t& initial) throw()
        : BSAnimationGraphChannel(name), object(object)
    {
        value = initial;
    }
    virtual ~BSTAnimationGraphDataChannel();

    BSTAnimationGraphDataChannel* BSTAnimationGraphDataChannel_Actor_float_ActorDirectionChannel_ctor(const BSFixedString& name, T* object, const uint32_t& initial);

    T* object; // 0x28
};

typedef BSTAnimationGraphDataChannel<Actor, float, ActorDirectionChannel> ActorDirectionDataChannel;

// Constructor of the actor direction channel.
template <>
ActorDirectionDataChannel* ActorDirectionDataChannel::BSTAnimationGraphDataChannel_Actor_float_ActorDirectionChannel_ctor(const BSFixedString& arChannelName, Actor* arObject, const uint32_t& arInitialVal)
{
    this->ActorDirectionDataChannel::BSTAnimationGraphDataChannel(arChannelName, arObject, arInitialVal);
    return this;
}
}   // namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorDirectionChannel_ctor

// @f4 0x140de0180  bsanimation/BSAnimationGraphChannel.h:109
namespace ns_BSTAnimationGraphDataChannel_ctor_ActorLeftWeaponSpeedChannel {
// BSFixedString: one pooled string pointer.  src: symbol map (copy constructor name)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    const char* data;
};

class Actor;
class ActorLeftWeaponSpeedChannel;

// Intrusive reference count base.  src: reasoned (zeroed before the vtable store, i.e. by a base constructor)
struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}
    uint32_t refCount;
};

// src: RTTI (BSAnimationGraphChannel): a named, reference-counted channel feeding a value into an animation graph
class BSAnimationGraphChannel : public BSIntrusiveRefCounted {
public:
    // Copies the name; the count is zeroed by the base.
    BSAnimationGraphChannel(const BSFixedString& name) : name(name) {}
    virtual ~BSAnimationGraphChannel();

    BSFixedString name;
};

// src: RTTI (BSTAnimationGraphDataChannel<Ref, T, Channel>): the channel's value and the object it reads it from
template <class Ref, class T, class Channel>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel {
public:
    // Zeroes the value before copying the initial one.
    BSTAnimationGraphDataChannel(const BSFixedString& name, Ref* ref, const T& initial)
        : BSAnimationGraphChannel(name), value(0), ref(ref)
    {
        value = initial;
    }
    virtual ~BSTAnimationGraphDataChannel();

    T value;
    Ref* ref;
};

// src: RTTI (constructor of the BSTAnimationGraphDataChannel whose vtable it stores)
template BSTAnimationGraphDataChannel<Actor, float, ActorLeftWeaponSpeedChannel>::BSTAnimationGraphDataChannel(
    const BSFixedString& name, Actor* ref, const float& initial);
}   // namespace ns_BSTAnimationGraphDataChannel_ctor_ActorLeftWeaponSpeedChannel

// @f4 0x140de01e0  bsanimation/BSAnimationGraphChannel.h:109
namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorPitchChannel_ctor {
// BSFixedString: one pooled string pointer.  src: symbol map (copy constructor name)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    const char* data;
};

class Actor;
class ActorPitchChannel;

// Intrusive reference count base.  src: reasoned (zeroed before the vtable store, i.e. by a base constructor)
struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}
    uint32_t refCount;
};

// src: RTTI (BSAnimationGraphChannel): a named, reference-counted channel feeding a value into an animation graph
class BSAnimationGraphChannel : public BSIntrusiveRefCounted {
public:
    // Copies the name; the count is zeroed by the base.
    BSAnimationGraphChannel(const BSFixedString& name) : name(name) {}
    virtual ~BSAnimationGraphChannel();

    BSFixedString name;
};

// src: RTTI (BSTAnimationGraphDataChannel<Ref, T, Channel>): the channel's value and the object it reads it from
template <class Ref, class T, class Channel>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel {
public:
    // Zeroes the value before copying the initial one.
    BSTAnimationGraphDataChannel(const BSFixedString& name, Ref* ref, const T& initial)
        : BSAnimationGraphChannel(name), value(0), ref(ref)
    {
        value = initial;
    }
    virtual ~BSTAnimationGraphDataChannel();

    T value;
    Ref* ref;
};

// src: RTTI (constructor of the BSTAnimationGraphDataChannel whose vtable it stores)
template BSTAnimationGraphDataChannel<Actor, float, ActorPitchChannel>::BSTAnimationGraphDataChannel(
    const BSFixedString& name, Actor* ref, const float& initial);
}   // namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorPitchChannel_ctor

// @f4 0x140de0240  bsanimation/BSAnimationGraphChannel.h:109
namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorPitchDeltaChannel_ctor {
// BSFixedString: one pooled string pointer.  src: symbol map (copy constructor name)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    const char* data;
};

class Actor;
class ActorPitchDeltaChannel;

// Intrusive reference count base.  src: reasoned (zeroed before the vtable store, i.e. by a base constructor)
struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}
    uint32_t refCount;
};

// src: RTTI (BSAnimationGraphChannel): a named, reference-counted channel feeding a value into an animation graph
class BSAnimationGraphChannel : public BSIntrusiveRefCounted {
public:
    // Copies the name; the count is zeroed by the base.
    BSAnimationGraphChannel(const BSFixedString& name) : name(name) {}
    virtual ~BSAnimationGraphChannel();

    BSFixedString name;
};

// src: RTTI (BSTAnimationGraphDataChannel<Ref, T, Channel>): the channel's value and the object it reads it from
template <class Ref, class T, class Channel>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel {
public:
    // Zeroes the value before copying the initial one.
    BSTAnimationGraphDataChannel(const BSFixedString& name, Ref* ref, const T& initial)
        : BSAnimationGraphChannel(name), value(0), ref(ref)
    {
        value = initial;
    }
    virtual ~BSTAnimationGraphDataChannel();

    T value;
    Ref* ref;
};

// src: RTTI (constructor of the BSTAnimationGraphDataChannel whose vtable it stores)
template BSTAnimationGraphDataChannel<Actor, float, ActorPitchDeltaChannel>::BSTAnimationGraphDataChannel(
    const BSFixedString& name, Actor* ref, const float& initial);
}   // namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorPitchDeltaChannel_ctor

// @f4 0x140de02a0  bsanimation/BSAnimationGraphChannel.h:109
namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorRollChannel_ctor {
// BSFixedString: one pooled string pointer.  src: symbol map (copy constructor name)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    const char* data;
};

class Actor;
class ActorRollChannel;

// Intrusive reference count base.  src: reasoned (zeroed before the vtable store, i.e. by a base constructor)
struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}
    uint32_t refCount;
};

// src: RTTI (BSAnimationGraphChannel): a named, reference-counted channel feeding a value into an animation graph
class BSAnimationGraphChannel : public BSIntrusiveRefCounted {
public:
    // Copies the name; the count is zeroed by the base.
    BSAnimationGraphChannel(const BSFixedString& name) : name(name) {}
    virtual ~BSAnimationGraphChannel();

    BSFixedString name;
};

// src: RTTI (BSTAnimationGraphDataChannel<Ref, T, Channel>): the channel's value and the object it reads it from
template <class Ref, class T, class Channel>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel {
public:
    // Zeroes the value before copying the initial one.
    BSTAnimationGraphDataChannel(const BSFixedString& name, Ref* ref, const T& initial)
        : BSAnimationGraphChannel(name), value(0), ref(ref)
    {
        value = initial;
    }
    virtual ~BSTAnimationGraphDataChannel();

    T value;
    Ref* ref;
};

// src: RTTI (constructor of the BSTAnimationGraphDataChannel whose vtable it stores)
template BSTAnimationGraphDataChannel<Actor, float, ActorRollChannel>::BSTAnimationGraphDataChannel(
    const BSFixedString& name, Actor* ref, const float& initial);
}   // namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorRollChannel_ctor

// @f4 0x140de0370  bsanimation/BSAnimationGraphChannel.h:109
namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorSpeedSmoothedChannel_ctor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    int m18; // +0x18
    uint8_t pad1c[0x4];
    void* m20; // +0x20
    uint8_t pad28[0x20];
    void* m48; // +0x48
};

struct Object2
{
    int m0; // +0x0
};

extern unsigned char BSAnimationGraphChannel_vftable[];
extern unsigned char BSTAnimationGraphDataChannel_vftable_ActorSpeedSmoothedChannel_BSAnimationGraphChannel[];
extern unsigned char BSTAnimationGraphDataChannel_vftable_ActorSpeedSmoothedChannel[];
void ActorSpeedSmoothedChannel_Actor_float_ctor(void*);
void BSFixedString_ctor_2(void*, void*, void*, void*);

void* BSTAnimationGraphDataChannel_Actor_float_ActorSpeedSmoothedChannel_ctor(Object* arChannelName, void* arObject, void* arInitialVal, Object2* apArg1)
{
    arChannelName->m8 = 0;
    (&arChannelName->m0)[0] = BSAnimationGraphChannel_vftable;
    BSFixedString_ctor_2(&arChannelName->m10, arObject, arInitialVal, apArg1);
    arChannelName->m18 = 0;
    ActorSpeedSmoothedChannel_Actor_float_ctor(&arChannelName->m20);
    arChannelName->m48 = arInitialVal;
    arChannelName->m0 = BSTAnimationGraphDataChannel_vftable_ActorSpeedSmoothedChannel_BSAnimationGraphChannel;
    arChannelName->m20 = BSTAnimationGraphDataChannel_vftable_ActorSpeedSmoothedChannel;
    arChannelName->m18 = apArg1->m0;
    return arChannelName;
}
}   // namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorSpeedSmoothedChannel_ctor

// @f4 0x140de03f0  bsanimation/BSAnimationGraphChannel.h:109
namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorTimeDeltaChannel_ctor {
// BSFixedString: one pooled string pointer.  src: symbol map (copy constructor name)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    const char* data;
};

class Actor;
class ActorTimeDeltaChannel;

// Intrusive reference count base.  src: reasoned (zeroed before the vtable store, i.e. by a base constructor)
struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}
    uint32_t refCount;
};

// src: RTTI (BSAnimationGraphChannel): a named, reference-counted channel feeding a value into an animation graph
class BSAnimationGraphChannel : public BSIntrusiveRefCounted {
public:
    // Copies the name; the count is zeroed by the base.
    BSAnimationGraphChannel(const BSFixedString& name) : name(name) {}
    virtual ~BSAnimationGraphChannel();

    BSFixedString name;
};

// src: RTTI (BSTAnimationGraphDataChannel<Ref, T, Channel>): the channel's value and the object it reads it from
template <class Ref, class T, class Channel>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel {
public:
    // Zeroes the value before copying the initial one.
    BSTAnimationGraphDataChannel(const BSFixedString& name, Ref* ref, const T& initial)
        : BSAnimationGraphChannel(name), value(0), ref(ref)
    {
        value = initial;
    }
    virtual ~BSTAnimationGraphDataChannel();

    T value;
    Ref* ref;
};

// src: RTTI (constructor of the BSTAnimationGraphDataChannel whose vtable it stores)
template BSTAnimationGraphDataChannel<Actor, float, ActorTimeDeltaChannel>::BSTAnimationGraphDataChannel(
    const BSFixedString& name, Actor* ref, const float& initial);
}   // namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorTimeDeltaChannel_ctor

// @f4 0x140de0450  bsanimation/BSAnimationGraphChannel.h:109
namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorTurnDeltaChannel_ctor {
// src: modding community; interned animation channel name.
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    const char* data;
};

// src: reasoned name; initialization of the channel synchronization state.
extern void ActorTurnDeltaChannel_Actor_float_ctor(void* state);

// src: reasoned name; shared reference count initialized before channel construction.
class AnimationChannelReferenceCount {
public:
    AnimationChannelReferenceCount() : referenceCount(0) {}

    uint32_t referenceCount;
};

// src: RTTI.
class BSAnimationGraphChannel : public AnimationChannelReferenceCount {
public:
    BSAnimationGraphChannel(const BSFixedString& channelName)
        : name(channelName), channelIndex(0) {
        ActorTurnDeltaChannel_Actor_float_ctor(&state);
    }
    virtual ~BSAnimationGraphChannel();

    BSFixedString name;
    uint32_t channelIndex;
    void* state;
};

// src: RTTI.
// src: RTTI.
class ActorTurnDeltaChannel;

// src: RTTI.
template <class Owner, class Value, class Channel>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel {
public:
    BSTAnimationGraphDataChannel(const BSFixedString& channelName, Owner* channelOwner,
                                const uint32_t& index);
    virtual ~BSTAnimationGraphDataChannel();

    Owner* owner;
};

// src: RTTI; constructs the actor turn delta animation channel.
template <>
BSTAnimationGraphDataChannel<Actor, float, ActorTurnDeltaChannel>::BSTAnimationGraphDataChannel(
    const BSFixedString& channelName, Actor* channelOwner, const uint32_t& index)
    : BSAnimationGraphChannel(channelName), owner(channelOwner) {
    channelIndex = index;
}
}   // namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorTurnDeltaChannel_ctor

// @f4 0x140de04c0  bsanimation/BSAnimationGraphChannel.h:109
namespace ns_BSTAnimationGraphDataChannel_ctor_ActorTurnDeltaSmoothedChannel {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    int m18; // +0x18
    uint8_t pad1c[0x4];
    void* m20; // +0x20
    uint8_t pad28[0x18];
    void* m40; // +0x40
};

struct Object2
{
    int m0; // +0x0
};

extern unsigned char BSAnimationGraphChannel_vftable[];
extern unsigned char BSTAnimationGraphDataChannel_vftable_ActorTurnDeltaSmoothedChannel_BSAnimationGraphChannel[];
extern unsigned char BSTAnimationGraphDataChannel_vftable_ActorTurnDeltaSmoothedChannel[];
void ActorTurnDeltaSmoothedChannel_Actor_float_ctor(void*);
void BSFixedString_ctor_2(void*, void*, void*, void*);

void* BSTAnimationGraphDataChannel_ctor_ActorTurnDeltaSmoothedChannel(Object* arChannelName, void* arObject, void* arInitialVal, Object2* apArg1)
{
    arChannelName->m8 = 0;
    (&arChannelName->m0)[0] = BSAnimationGraphChannel_vftable;
    BSFixedString_ctor_2(&arChannelName->m10, arObject, arInitialVal, apArg1);
    arChannelName->m18 = 0;
    ActorTurnDeltaSmoothedChannel_Actor_float_ctor(&arChannelName->m20);
    arChannelName->m40 = arInitialVal;
    arChannelName->m0 = BSTAnimationGraphDataChannel_vftable_ActorTurnDeltaSmoothedChannel_BSAnimationGraphChannel;
    arChannelName->m20 = BSTAnimationGraphDataChannel_vftable_ActorTurnDeltaSmoothedChannel;
    arChannelName->m18 = apArg1->m0;
    return arChannelName;
}
}   // namespace ns_BSTAnimationGraphDataChannel_ctor_ActorTurnDeltaSmoothedChannel

// @f4 0x140de0540  bsanimation/BSAnimationGraphChannel.h:109
namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorWeaponSpeedChannel_ctor {
// BSFixedString: one pooled string pointer.  src: symbol map (copy constructor name)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    const char* data;
};

class Actor;
class ActorWeaponSpeedChannel;

// Intrusive reference count base.  src: reasoned (zeroed before the vtable store, i.e. by a base constructor)
struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}
    uint32_t refCount;
};

// src: RTTI (BSAnimationGraphChannel): a named, reference-counted channel feeding a value into an animation graph
class BSAnimationGraphChannel : public BSIntrusiveRefCounted {
public:
    // Copies the name; the count is zeroed by the base.
    BSAnimationGraphChannel(const BSFixedString& name) : name(name) {}
    virtual ~BSAnimationGraphChannel();

    BSFixedString name;
};

// src: RTTI (BSTAnimationGraphDataChannel<Ref, T, Channel>): the channel's value and the object it reads it from
template <class Ref, class T, class Channel>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel {
public:
    // Zeroes the value before copying the initial one.
    BSTAnimationGraphDataChannel(const BSFixedString& name, Ref* ref, const T& initial)
        : BSAnimationGraphChannel(name), value(0), ref(ref)
    {
        value = initial;
    }
    virtual ~BSTAnimationGraphDataChannel();

    T value;
    Ref* ref;
};

// src: RTTI (constructor of the BSTAnimationGraphDataChannel whose vtable it stores)
template BSTAnimationGraphDataChannel<Actor, float, ActorWeaponSpeedChannel>::BSTAnimationGraphDataChannel(
    const BSFixedString& name, Actor* ref, const float& initial);
}   // namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorWeaponSpeedChannel_ctor

// @f4 0x140de05a0  bsanimation/BSAnimationGraphChannel.h:109
namespace ns_BSTAnimationGraphDataChannel_Actor_bool_ActorCCOnStairsChannel_ctor {
// BSFixedString: one pooled string pointer.  src: symbol map (copy constructor name)
class BSFixedString {
public:
    // members
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    const char* data;
};

class Actor;
class ActorCCOnStairsChannel;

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
template <class Ref, class T, class Channel>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel {
public:
    // members
    BSTAnimationGraphDataChannel(const BSFixedString& name, Ref* ref, const T& initial)
        : BSAnimationGraphChannel(name), value(0), ref(ref)
    {
        value = initial;
    }
    virtual ~BSTAnimationGraphDataChannel();

    uint32_t value;  // a bool channel keeps its value in 32 bits
    Ref* ref;
};

// src: RTTI (constructor of the BSTAnimationGraphDataChannel whose vtable it stores)
template BSTAnimationGraphDataChannel<Actor, bool, ActorCCOnStairsChannel>::BSTAnimationGraphDataChannel(
    const BSFixedString& name, Actor* ref, const bool& initial);
}   // namespace ns_BSTAnimationGraphDataChannel_Actor_bool_ActorCCOnStairsChannel_ctor

// @f4 0x140de0600  bsanimation/BSAnimationGraphChannel.h:109
namespace ns_BSTAnimationGraphDataChannel_Actor_bool_ActorCCSuportChannel_ctor {
// BSFixedString: one pooled string pointer.  src: symbol map (copy constructor name)
class BSFixedString {
public:
    // members
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    const char* data;
};

class Actor;
class ActorCCSuportChannel;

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
template <class Ref, class T, class Channel>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel {
public:
    // members
    BSTAnimationGraphDataChannel(const BSFixedString& name, Ref* ref, const T& initial)
        : BSAnimationGraphChannel(name), value(0), ref(ref)
    {
        value = initial;
    }
    virtual ~BSTAnimationGraphDataChannel();

    uint32_t value;  // a bool channel keeps its value in 32 bits
    Ref* ref;
};

// src: RTTI (constructor of the BSTAnimationGraphDataChannel whose vtable it stores)
template BSTAnimationGraphDataChannel<Actor, bool, ActorCCSuportChannel>::BSTAnimationGraphDataChannel(
    const BSFixedString& name, Actor* ref, const bool& initial);
}   // namespace ns_BSTAnimationGraphDataChannel_Actor_bool_ActorCCSuportChannel_ctor

// @f4 0x140de0660  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_ActorCPMEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_ActorCPMEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_ActorCPMEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140de0680  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_ActorItemEquipped_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_ActorItemEquipped_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_ActorItemEquipped_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140de06a0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_ActorKill_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_ActorKill_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_ActorKill_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140de06c0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_AssaultCrime_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_AssaultCrime_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_AssaultCrime_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140de06e0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_AttachReference_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_AttachReference_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_AttachReference_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140de0700  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_DisarmedEvent_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_DisarmedEvent_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_DisarmedEvent_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140de0720  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_FactionRankChange_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_FactionRankChange_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_FactionRankChange_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140de0740  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_GrandTheftHorse_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_GrandTheftHorse_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_GrandTheftHorse_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140de0760  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_MurderCrime_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_MurderCrime_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_MurderCrime_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140de0780  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_PerkEntryUpdatedEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_PerkEntryUpdatedEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_PerkEntryUpdatedEvent

// @f4 0x140de07a0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_PerkValueChangedEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_PerkValueChangedEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_PerkValueChangedEvent

// @f4 0x140de07c0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_MovementMessageUpdateRequestImmediate {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_MovementMessageUpdateRequestImmediate(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_MovementMessageUpdateRequestImmediate

// @f4 0x140de07e0  bscore/BSTArray.inl:56
namespace ns_BSTArray_Actor_BSScrapArrayAllocator_ctor_uint {
// An allocator object: its vtable, a pointer to the object it serves and a scratch slot.
class BSScrapArrayAllocator {
public:
    const ScrapHeap* vtable;    // +0x00
    void* owner;           // +0x08
    uint32_t scratch;      // +0x10
};

// A dynamic array of pointers whose storage comes from the thread's scrap heap.
struct BSScrapArray {
    BSScrapArrayAllocator allocator;  // +0x00
    uint32_t size;                    // +0x18
    uint32_t capacity;                // +0x1c
};

// Zeroes the element count of an array base.
void BSTArrayBase_ctor(void* arrayBase);
// Copies the array's elements into the block the functor allocates.
void BSTArrayBase_InitialReserve(void* arrayBase, BSTArrayBase::IAllocatorFunctor* functor, uint32_t capacity, uint32_t itemSize);

// Builds a copy of the array on this array's own storage.  src: reasoned name (copies a BSScrapArray)
void* BSTArray_Actor_BSScrapArrayAllocator_ctor_uint(BSScrapArray* array, uint32_t aiReserveSize)
{
    array->allocator.vtable = 0;
    array->allocator.owner = 0;
    array->allocator.scratch = 0;

    BSTArrayBase_ctor(&array->size);

    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    BSTArrayBase::IAllocatorFunctor* baseFunctor = &functor;
    BSTArrayBase_InitialReserve(&array->size, baseFunctor, aiReserveSize, 8);
    return array;
}
}   // namespace ns_BSTArray_Actor_BSScrapArrayAllocator_ctor_uint

// @f4 0x140de0850  bscore/BSTArray.inl:43
namespace ns_BSTArray_SpellItem_BSTSmallArrayHeapAllocator_8_ctor {
void BSTArrayBase_ctor(void*);

void* BSTArray_SpellItem_BSTSmallArrayHeapAllocator_8_ctor(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    BSTArrayBase_ctor((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace ns_BSTArray_SpellItem_BSTSmallArrayHeapAllocator_8_ctor

// @f4 0x140de0880  bscore/BSTArray.inl:72
namespace ns_BSTArray_TESBoundObject_BSScrapArrayAllocator_ctor_Actor {
void BSTArrayBase_ctor(void* self) throw();

// BSTArrayBase member (not declared in BSTArray.h yet): sizes the block for count items.
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

class ScrapArray : public BSScrapArrayAllocator
{
public:
    ScrapArray* BSTArray_TESBoundObject_BSScrapArrayAllocator_ctor_uint(uint32_t minCount, uint32_t count);

    BSTArrayBase base;      // 0x18
};

ScrapArray* ScrapArray::BSTArray_TESBoundObject_BSScrapArrayAllocator_ctor_uint(uint32_t aiReserveSize, uint32_t aiInitialSize)
{
    heap = 0;
    data = 0;
    capacity = 0;
    BSTArrayBase_ctor(&base);
    base.size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t reserve = aiInitialSize;
    if (aiReserveSize > aiInitialSize)
        reserve = aiReserveSize;
    if (BSTArrayBase_InitialReserve(&base, functor, reserve, 8) && aiInitialSize)
        base.size = aiInitialSize;
    return this;
}
}   // namespace ns_BSTArray_TESBoundObject_BSScrapArrayAllocator_ctor_Actor

// @f4 0x140de0910  bscore/BSTArray.inl:43
namespace ns_BSTArray_TESPackage_BSScrapArrayAllocator_ctor {
// Object whose leading fields are anonymous in the game's type information;
// its last member is the element-count block of a dynamic array.
struct UnkObject {
    void* unk00;             // +0x00
    void* unk08;             // +0x08
    uint32_t unk10;          // +0x10
    uint32_t unk14;          // +0x14
    BSTArrayBase unk18;      // +0x18
};

void* BSTArrayBase_ctor(BSTArrayBase*);

UnkObject* BSTArray_TESPackage_BSScrapArrayAllocator_ctor(UnkObject* obj)
{
    obj->unk00 = 0;
    obj->unk08 = 0;
    obj->unk10 = 0;
    BSTArrayBase_ctor(&obj->unk18);
    return obj;
}
}   // namespace ns_BSTArray_TESPackage_BSScrapArrayAllocator_ctor

// @f4 0x140de0940  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTTuple_unsigned_int_unsigned_int_BSScrapArrayAllocator_ctor_Actor {
// Object whose leading fields are anonymous in the game's type information;
// its last member is the element-count block of a dynamic array.
struct UnkObject {
    void* unk00;             // +0x00
    void* unk08;             // +0x08
    uint32_t unk10;          // +0x10
    uint32_t unk14;          // +0x14
    BSTArrayBase unk18;      // +0x18
};

void* BSTArrayBase_ctor(BSTArrayBase*);

UnkObject* BSTArray_BSTTuple_unsigned_int_unsigned_int_BSScrapArrayAllocator_ctor_Actor(UnkObject* obj)
{
    obj->unk00 = 0;
    obj->unk08 = 0;
    obj->unk10 = 0;
    BSTArrayBase_ctor(&obj->unk18);
    return obj;
}
}   // namespace ns_BSTArray_BSTTuple_unsigned_int_unsigned_int_BSScrapArrayAllocator_ctor_Actor

// @f4 0x140de0970  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSPathingRequest {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* BSTArrayBase_ctor(BSTArrayBase* base);

PointerListB* BSTArray_ctor_BSPathingRequest(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSPathingRequest

// @f4 0x140de09a0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSTTuple_BSPathingSolution {
// Two pointers and a count, then a member at +0x18.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    void* first;
    void* second;
    uint32_t count;
    uint32_t unknown014;
    Member member;

    Holder* BSTArray_ctor_BSTTuple_BSPathingSolution();
};

void BSTArrayBase_ctor(Member* member);

// Starts empty and constructs the member.
Holder* Holder::BSTArray_ctor_BSTTuple_BSPathingSolution()
{
    first = 0;
    second = 0;
    count = 0;
    BSTArrayBase_ctor(&member);
    return this;
}
}   // namespace ns_BSTArray_ctor_BSTTuple_BSPathingSolution

// @f4 0x140de09d0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_IMovementPlayIdleResult {
void BSTArrayBase_ctor(void* child);

InitializedOwner* BSTArray_ctor_IMovementPlayIdleResult(InitializedOwner* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace ns_BSTArray_ctor_IMovementPlayIdleResult

// @f4 0x140de0a00  bscore/BSTArray.inl:43
namespace ns_BSTArray_InteractionUtils_InteractionData_BSScrapArrayAllocator_ctor_Actor {
void BSTArrayBase_ctor(void* child);

InitializedOwner* BSTArray_InteractionUtils_InteractionData_BSScrapArrayAllocator_ctor_Actor(InitializedOwner* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace ns_BSTArray_InteractionUtils_InteractionData_BSScrapArrayAllocator_ctor_Actor

// @f4 0x140de0a30  bscore/BSTArray.inl:56
namespace ns_BSTArray_ctor_AnimationSpeedInformationTypes_RequestedSpeed_BSScrapArrayAllocator {
// The scrap heap a scratch array takes its blocks from.
class ScrapHeap;

void* BSTArrayBase_ctor(BSTArrayBase* base);
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* functor,
                   uint32_t count, uint32_t itemSize);

// An array of 32-bit items taken from a scrap heap.
class UintScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase
{
};

// Builds an empty array with room for count items and returns it.
UintScrapBSTArray* BSTArray_ctor_AnimationSpeedInformationTypes_RequestedSpeed_uint(UintScrapBSTArray* array, uint32_t aiReserveSize)
{
    array->heap = nullptr;
    array->data = nullptr;
    array->capacity = 0;
    BSTArrayBase_ctor(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    BSTArrayBase_InitialReserve(array, &functor, aiReserveSize, sizeof(uint32_t));
    return array;
}
}   // namespace ns_BSTArray_ctor_AnimationSpeedInformationTypes_RequestedSpeed_BSScrapArrayAllocator

// @f4 0x140de0aa0  bscore/BSTArray.inl:56
namespace ns_BSTArray_BGSObjectInstance_BSScrapArrayAllocator_ctor {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BGSObjectInstance, BSScrapArrayAllocator>
class BGSObjectInstanceScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BGSObjectInstanceScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BGSObjectInstanceScrapBSTArray* BGSObjectInstanceScrapBSTArray::BSTArray(uint32_t aiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, aiReserveSize, 16  /* sizeof(BGSObjectInstance) */);
    return this;
}
}   // namespace ns_BSTArray_BGSObjectInstance_BSScrapArrayAllocator_ctor

// @f4 0x140de0b10  bscore/BSTArray.inl:43
namespace ns_BSTArray_EquippedWeapon_BSScrapArrayAllocator_ctor {
void BSTArrayBase_ctor(void* child);

InitializedOwner* BSTArray_EquippedWeapon_BSScrapArrayAllocator_ctor(InitializedOwner* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace ns_BSTArray_EquippedWeapon_BSScrapArrayAllocator_ctor

// @f4 0x140de0d90  bscore/bstevent.h:126
namespace ns_BSTEventSource_ActorCPMEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140DE0D90 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140DE0D90();
};

// Starts unlocked with empty lists.
LockedLists140DE0D90::LockedLists140DE0D90() : flag(false)
{
}
}   // namespace ns_BSTEventSource_ActorCPMEvent_ctor

// @f4 0x140de0e00  bscore/bstevent.h:126
namespace ns_BSTEventSource_ActorItemEquipped_Event_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140DE0E00 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140DE0E00();
};

// Starts unlocked with empty lists.
LockedLists140DE0E00::LockedLists140DE0E00() : flag(false)
{
}
}   // namespace ns_BSTEventSource_ActorItemEquipped_Event_ctor

// @f4 0x140de0e70  bscore/bstevent.h:126
namespace ns_BSTEventSource_ActorKill_Event_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140DE0E70 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140DE0E70();
};

// Starts unlocked with empty lists.
LockedLists140DE0E70::LockedLists140DE0E70() : flag(false)
{
}
}   // namespace ns_BSTEventSource_ActorKill_Event_ctor

// @f4 0x140de0ee0  bscore/bstevent.h:126
namespace ns_BSTEventSource_AssaultCrime_Event_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140DE0EE0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140DE0EE0();
};

// Starts unlocked with empty lists.
LockedLists140DE0EE0::LockedLists140DE0EE0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_AssaultCrime_Event_ctor

// @f4 0x140de0f50  bscore/bstevent.h:126
namespace ns_BSTEventSource_AttachReference_Event_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140DE0F50 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140DE0F50();
};

// Starts unlocked with empty lists.
LockedLists140DE0F50::LockedLists140DE0F50() : flag(false)
{
}
}   // namespace ns_BSTEventSource_AttachReference_Event_ctor

// @f4 0x140de0fc0  bscore/bstevent.h:126
namespace ns_BSTEventSource_DisarmedEvent_Event_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140DE0FC0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140DE0FC0();
};

// Starts unlocked with empty lists.
LockedLists140DE0FC0::LockedLists140DE0FC0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_DisarmedEvent_Event_ctor

// @f4 0x140de1030  bscore/bstevent.h:126
namespace ns_BSTEventSource_FactionRankChange_Event_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140DE1030 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140DE1030();
};

// Starts unlocked with empty lists.
LockedLists140DE1030::LockedLists140DE1030() : flag(false)
{
}
}   // namespace ns_BSTEventSource_FactionRankChange_Event_ctor

// @f4 0x140de10a0  bscore/bstevent.h:126
namespace ns_BSTEventSource_GrandTheftHorse_Event_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140DE10A0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140DE10A0();
};

// Starts unlocked with empty lists.
LockedLists140DE10A0::LockedLists140DE10A0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_GrandTheftHorse_Event_ctor

// @f4 0x140de1110  bscore/bstevent.h:126
namespace ns_BSTEventSource_MurderCrime_Event_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140DE1110 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140DE1110();
};

// Starts unlocked with empty lists.
LockedLists140DE1110::LockedLists140DE1110() : flag(false)
{
}
}   // namespace ns_BSTEventSource_MurderCrime_Event_ctor

// @f4 0x140de1180  bscore/bstevent.h:126
namespace ns_BSTEventSource_PerkValueEvents_PerkEntryUpdatedEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140DE1180 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140DE1180();
};

// Starts unlocked with empty lists.
LockedLists140DE1180::LockedLists140DE1180() : flag(false)
{
}
}   // namespace ns_BSTEventSource_PerkValueEvents_PerkEntryUpdatedEvent_ctor

// @f4 0x140de11f0  bscore/bstevent.h:126
namespace ns_BSTEventSource_PerkValueEvents_PerkValueChangedEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140DE11F0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140DE11F0();
};

// Starts unlocked with empty lists.
LockedLists140DE11F0::LockedLists140DE11F0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_PerkValueEvents_PerkValueChangedEvent_ctor

// @f4 0x140de1260  bscore/bstevent.h:126
namespace ns_BSTEventSource_MovementMessageUpdateRequestImmediate_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140DE1260 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140DE1260();
};

// Starts unlocked with empty lists.
LockedLists140DE1260::LockedLists140DE1260() : flag(false)
{
}
}   // namespace ns_BSTEventSource_MovementMessageUpdateRequestImmediate_ctor

// @f4 0x140de1340  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_ctor {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_ctor

// @f4 0x140de1380  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_ctor_BSFixedString_float {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_BSFixedString_float(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_BSFixedString_float

// @f4 0x140de13c0  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_32_ctor {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_32_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_32_ctor

// @f4 0x140de1400  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_ctor_BGSBodyPartDefs {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_BGSBodyPartDefs(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_BGSBodyPartDefs

// @f4 0x140de1450
namespace ns_BSTPathingSmartPointerMap_ctor_BSPathingRequest {
void BSTArrayBase_ctor(void* child);

InitializedOwner* BSTPathingSmartPointerMap_ctor_BSPathingRequest(InitializedOwner* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace ns_BSTPathingSmartPointerMap_ctor_BSPathingRequest

// @f4 0x140de1480
namespace ns_BSTPathingSmartPointerMap_ctor_BSPathingSolution {
struct __declspec(align(8)) ReadWriteLock
{
    uint32_t state;
};

ReadWriteLock* BSTArrayBase_ctor(ReadWriteLock* lock);

struct LockedArray
{
    void* entries;
    void* allocator;
    uint32_t count;
    ReadWriteLock lock;

    LockedArray* BSTPathingSmartPointerMap_ctor_BSPathingSolution();
};

LockedArray* LockedArray::BSTPathingSmartPointerMap_ctor_BSPathingSolution()
{
    entries = 0;
    allocator = 0;
    count = 0;
    BSTArrayBase_ctor(&lock);
    return this;
}
}   // namespace ns_BSTPathingSmartPointerMap_ctor_BSPathingSolution

// @f4 0x140de14b0
namespace ns_BSTPathingSmartPointerMap_ctor_IMovementPlayIdleResult {
void BSTArrayBase_ctor(BSTArrayBase* self);

struct Object
{
    void* first;            // 0x00
    void* second;           // 0x08
    uint32_t third;         // 0x10
    uint32_t pad14;
    BSTArrayBase base;      // 0x18
};

Object* BSTPathingSmartPointerMap_ctor_IMovementPlayIdleResult(Object* self)
{
    self->first = 0;
    self->second = 0;
    self->third = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTPathingSmartPointerMap_ctor_IMovementPlayIdleResult

// @f4 0x140de1530  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSResponse {
uint64_t BSFixedString_ctor_2();
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};

uint64_t BSTScatterTableDefaultKVStorage_ctor_BSResponse(uint64_t self, uint64_t aKey, uint64_t aValue)
{
    BSFixedString_ctor_2();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(aValue);
    *reinterpret_cast<uint64_t*>(self + 0x8) = value2;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(aValue);
    if (value4 == 0) {
        return self;
    }
    _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value4)->value);
    return self;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSResponse

// @f4 0x140de1590  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_BSResponse {
extern "C" void BSFixedString_ctor_2(void* self, const void* other);


struct Target {
    BSFixedString str;
    RefCounted* ptr;
    void* unk10;
};

extern "C" Target* BSTScatterTableEntry_ctor_BSResponse(Target* self, void* apNext, const void* aKey, RefCounted** aValue)
{
    BSFixedString_ctor_2(&self->str, aKey);
    RefCounted* obj = *aValue;
    self->ptr = obj;
    RefCounted* obj2 = *aValue;
    if (obj2 != nullptr) {
        _InterlockedIncrement(&obj2->refCount);
    }
    self->unk10 = apNext;
    return self;
}
}   // namespace ns_BSTScatterTableEntry_ctor_BSResponse

// @f4 0x140de1670  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_SpellItem_1_ctor {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_SpellItem_1_ctor(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    BSTArrayBase_ctor((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace ns_BSTSmallArray_SpellItem_1_ctor

// @f4 0x140de1790
namespace ns_BSTStaticHashMap_ctor_uint {
extern char BSTScatterTableKernel_deadbeef_BSTFreeListElem;

void* BSTStaticHashMap_ctor_uint(void* rcx)
{
    *(uint64_t*)((uint8_t*)rcx + 0x0c) = 0;
    *(uint32_t*)((uint8_t*)rcx + 0x14) = 0;
    *(void**)((uint8_t*)rcx + 0x18) = (void*)&BSTScatterTableKernel_deadbeef_BSTFreeListElem;
    *(uint64_t*)((uint8_t*)rcx + 0x1a0) = 0;
    return rcx;
}
}   // namespace ns_BSTStaticHashMap_ctor_uint

// @f4 0x140de17b0  bscore/BSTValueEvent.h:133
namespace ns_BSTValueEvent_COMMAND_TYPE_ctor_Actor {
// Reasoned: an optional 32-bit value; assignment resets it, then stores and engages.
struct BSTValueEvent_COMMAND_TYPE_ctor_Actor_Optional
{
    BSTValueEvent_COMMAND_TYPE_ctor_Actor_Optional* BSTValueEvent_COMMAND_TYPE_ctor_Actor(const uint32_t& v);

    uint32_t value;   // 0x00
    bool     engaged; // 0x04
};

BSTValueEvent_COMMAND_TYPE_ctor_Actor_Optional* BSTValueEvent_COMMAND_TYPE_ctor_Actor_Optional::BSTValueEvent_COMMAND_TYPE_ctor_Actor(const uint32_t& arEventValue)
{
    engaged = false;
    new (&value) uint32_t(arEventValue);
    engaged = true;
    return this;
}
}   // namespace ns_BSTValueEvent_COMMAND_TYPE_ctor_Actor

// @f4 0x140de17c0  bscore/BSTValueEvent.h:132
namespace ns_BSTValueEvent_COMMAND_TYPE_ctor_Actor_2 {
struct Object
{
    Object* BSTValueEvent_COMMAND_TYPE_ctor_Actor_2();

    uint8_t unk00[0x4];
    uint8_t value; // 0x04
};

// Constructor: sets the field at 0x4 to 0.
Object* Object::BSTValueEvent_COMMAND_TYPE_ctor_Actor_2()
{
    value = 0;
    return this;
}
}   // namespace ns_BSTValueEvent_COMMAND_TYPE_ctor_Actor_2

// @f4 0x140de17d0  game/ai/combat/CombatEvent.h:91
namespace ns_CombatQueuedEventT_CombatAnimationEvent_ctor {
extern "C" void* CombatQueuedEventT_CombatAnimationEvent_vftable;
extern "C" void BSFixedString_ctor_2(void* self, void* src);

struct CombatQueuedEventT {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

extern "C" CombatQueuedEventT* CombatQueuedEventT_CombatAnimationEvent_ctor(CombatQueuedEventT* self, void* arEvent)
{
    self->vtable = &CombatQueuedEventT_CombatAnimationEvent_vftable;
    self->unk08 = *reinterpret_cast<uint64_t*>(arEvent);
    BSFixedString_ctor_2(&self->unk10, reinterpret_cast<uint8_t*>(arEvent) + 8);
    BSFixedString_ctor_2(&self->unk18, reinterpret_cast<uint8_t*>(arEvent) + 0x10);
    return self;
}
}   // namespace ns_CombatQueuedEventT_CombatAnimationEvent_ctor

// @f4 0x140de1a80  shared/animation/AnimationSystemUtils.h:124
namespace ns_AnimationSystemUtils_ActiveSyncInfo_ctor {
struct ActiveSyncInfo;

struct ActiveSyncInfo
{
    bool pad0[8];
    void* __restrict m8; // +0x8
    void* SyncPointA_ppTail; // +0x10
    void* SyncPointA_pCurr; // +0x18
    void* SyncPointA_pAvail; // +0x20
    void* __restrict m28; // +0x28
    void* SyncPointA_pCurrHeadPos; // +0x30
    int SyncPointA_Size; // +0x38
    int8_t pad3c[0x4];
    int fCurrentTime; // +0x40
    uint32_t fTimeMultiplier; // +0x44
    uint32_t fDuration; // +0x48
};

void BSTObjectArenaScrapAllocBase_ctor(void*) throw();
void* AnimationSystemUtils_ActiveSyncInfo_ctor(ActiveSyncInfo* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    apArg1->m8 = 0;
    (&apArg1->SyncPointA_pCurr)[0] = 0;
    (&apArg1->SyncPointA_ppTail)[0] = &apArg1->m8;
    (&apArg1->SyncPointA_pAvail)[0] = 0;
    (&apArg1->m28)[0] = 0;
    (&apArg1->SyncPointA_pCurrHeadPos)[0] = 0;
    apArg1->SyncPointA_Size = 0;
    (&apArg1->fCurrentTime)[0] = 0;
    (&apArg1->fTimeMultiplier)[0] = 0x3f800000u;
    (&apArg1->fDuration)[0] = 3212836864;
    return apArg1;
}
}   // namespace ns_AnimationSystemUtils_ActiveSyncInfo_ctor

// @f4 0x140de1b00
namespace ns_ActorMovementData_ctor {
extern "C" float NiPoint3_ZERO;
extern "C" float NiPoint3_ZERO_y;
extern "C" float NiPoint3_ZERO_z;

// A three-component float vector.  src: reasoned name
struct Vec3 {
    float x;
    float y;
    float z;
};

// An initialisation record holding four padded vectors and a disabled flag.
// src: reasoned name
struct ActorMovementData {
    Vec3 HandlerData;              // +0x00
    char pad0c[4];           // +0x0c
    Vec3 HandlerData_RotationSpeed;             // +0x10
    char pad1c[4];           // +0x1c
    volatile int32_t disabled;  // +0x20
    char pad24[12];          // +0x24
    Vec3 TweenerData;              // +0x30
    Vec3 TweenerData_RotationSpeed;             // +0x3c
};

// src: reasoned name
ActorMovementData* ActorMovementData_ctor(ActorMovementData* self)
{
    self->HandlerData.x = NiPoint3_ZERO;
    self->HandlerData.y = NiPoint3_ZERO_y;
    self->HandlerData.z = NiPoint3_ZERO_z;
    self->HandlerData_RotationSpeed.x = NiPoint3_ZERO;
    self->HandlerData_RotationSpeed.y = NiPoint3_ZERO_y;
    self->HandlerData_RotationSpeed.z = NiPoint3_ZERO_z;
    self->disabled = 0;
    self->TweenerData.x = NiPoint3_ZERO;
    self->TweenerData.y = NiPoint3_ZERO_y;
    self->TweenerData.z = NiPoint3_ZERO_z;
    self->TweenerData_RotationSpeed.x = NiPoint3_ZERO;
    self->TweenerData_RotationSpeed.y = NiPoint3_ZERO_y;
    self->TweenerData_RotationSpeed.z = NiPoint3_ZERO_z;
    return self;
}
}   // namespace ns_ActorMovementData_ctor

// @f4 0x140de1bb0  shared/ai/ActorDefShared.h:115
namespace ns_ActorStance_ctor {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* ActorStance_ctor(char* self, uint8_t aeStance, uint8_t aeStanceModifier, bool abMirrored)
{
    *self = aeStance;
    *((self + 0x1)) = aeStanceModifier;
    *((self + 0x2)) = abMirrored;
    return self;
}
}   // namespace ns_ActorStance_ctor

// @f4 0x140de1bc0  game/ai/Actor.cpp:1427
namespace ns_AddPackagesToListFunc_ctor {
struct AddPackagesToListFunc {
    void* m_vt;
    void* rListA;
};

extern "C" char AddPackagesToListFunc_vftable;
AddPackagesToListFunc* AddPackagesToListFunc_ctor(AddPackagesToListFunc* self, void* arListA) { self->rListA = arListA; self->m_vt = &AddPackagesToListFunc_vftable; return self; }
}   // namespace ns_AddPackagesToListFunc_ctor

// @f4 0x140de1be0  game/ai/Actor.cpp:1463
extern char AliasAddPackagesToListFunc_vftable[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* AliasAddPackagesToListFunc_ctor(char* self, char* arListA, char* arCurrentPackage)
{
    *reinterpret_cast<char**>((self + 0x8)) = arListA;
    *reinterpret_cast<char**>((self + 0x10)) = arCurrentPackage;
    *reinterpret_cast<char**>(self) = AliasAddPackagesToListFunc_vftable;
    *((self + 0x18)) = 0x0;
    return self;
}

// @f4 0x140de1c00  bscore/BSTScatterTable.h:135
struct PointerAtStart {
  void *pointer;
};

void *BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_ctor_BSTFreeListElem(PointerAtStart *object, void *value) {
  object->pointer = value;
  return object;
}

// @f4 0x140de1c10  game/misc/ActorUtils.h:132
namespace ns_ActorUtils_ArmorRatingVisitor_ctor {
class Actor;
class TESBoundObject;
class ScrapHeap;

extern "C" const unsigned char ActorUtils_ArmorRatingVisitor_vftable[];  // vtable of ActorUtils::ArmorRatingVisitor  // src: PDB 1.10.155

// src: PDB 1.10.155
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
};

namespace ActorUtils {

// src: PDB 1.10.155
class ArmorRatingVisitorBase {
public:
    void* __vftable;
    const Actor* rActor;
    float fRating;
    float fArmorPerks;
    bool bCheckEquipped;
};

// src: PDB 1.10.155
class ArmorRatingVisitor : public ArmorRatingVisitorBase {
public:
    BSScrapArray<TESBoundObject*> FoundArmorA;
};

}  // namespace ActorUtils

extern "C" {
void ActorUtils_ArmorRatingVisitorBase_ctor(ActorUtils::ArmorRatingVisitorBase* self, const Actor* arActor, bool abCheckEquipped);  // ArmorRatingVisitorBase ctor
void BSTArrayBase_ctor(BSTArrayBase* self);  // BSTArrayBase ctor
void BSTArrayBase_InitialReserve(BSTArrayBase* self, BSTArrayBase::IAllocatorFunctor* functor, uint32_t itemCount, uint32_t itemSize);  // InitialReserve
}

// src: PDB 1.10.155 ActorUtils::ArmorRatingVisitor::ArmorRatingVisitor
ActorUtils::ArmorRatingVisitor* ActorUtils_ArmorRatingVisitor_ctor(ActorUtils::ArmorRatingVisitor* self, const Actor& arActor, bool abCheckEquipped)
{
    ActorUtils_ArmorRatingVisitorBase_ctor(self, &arActor, abCheckEquipped);
    auto* foundArmor = &self->FoundArmorA;
    self->__vftable = (void*)ActorUtils_ArmorRatingVisitor_vftable;
    foundArmor->heap = nullptr;
    foundArmor->data = nullptr;
    foundArmor->capacity = 0;
    BSTArrayBase_ctor(foundArmor);
    foundArmor->size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> arFunctor(foundArmor);
    BSTArrayBase_InitialReserve(foundArmor, &arFunctor, 0x2C, 8);
    return self;
}
}   // namespace ns_ActorUtils_ArmorRatingVisitor_ctor

// @f4 0x140de1ca0  game/ai/bgsactorevents.h:76
namespace ns_BGSFootstepEvent_ctor {
void BSFixedString_ctor_2(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* BGSFootstepEvent_ctor(char* self, void* arTag, char* arActor)
{
    uint32_t v1 = *reinterpret_cast<uint32_t*>(arActor);
    *reinterpret_cast<uint32_t*>(((self + 0x8) - 0x8)) = v1;
    BSFixedString_ctor_2((self + 0x8));
    return self;
}
}   // namespace ns_BGSFootstepEvent_ctor

// @f4 0x140de1d30  game/ai/combat/CombatEvents.h:165
namespace ns_CombatAnimationEvent_ctor_Actor {
extern "C" void BSFixedString_ctor_2(void* self, void* ptr);

struct CombatAnimationEvent {
    void* rActor;
    void* Event;
    void* Payload;
};

extern "C" CombatAnimationEvent* CombatAnimationEvent_ctor_Actor(CombatAnimationEvent* self, void* arActor, void* arEvent, void* arPayload)
{
    self->rActor = arActor;
    BSFixedString_ctor_2(&self->Event, arEvent);
    BSFixedString_ctor_2(&self->Payload, arPayload);
    return self;
}
}   // namespace ns_CombatAnimationEvent_ctor_Actor

// @f4 0x140de1d70
namespace ns_CombatAnimationEvent_ctor_Actor_2 {
// A counted pointer to a shared object; it is declared and defined in the unit.

// The shape of the counted pointer's assignment routine.
typedef void RefAssignFn(RefPtr* self, const RefPtr* rhs);
extern RefAssignFn BSFixedString_ctor_2;

// A record with two counted pointers.
struct CombatAnimationEvent {
    int64_t rActor;
    void* Event;
    void* Payload;
};

// Copy assignment: the leading word is copied and both counted pointers are
// assigned one after the other.
CombatAnimationEvent* CombatAnimationEvent_ctor_Actor_2(CombatAnimationEvent* self, const CombatAnimationEvent& rhs)
{
    self->rActor = rhs.rActor;
    BSFixedString_ctor_2((RefPtr*)&self->Event, (const RefPtr*)&rhs.Event);
    BSFixedString_ctor_2((RefPtr*)&self->Payload, (const RefPtr*)&rhs.Payload);
    return self;
}
}   // namespace ns_CombatAnimationEvent_ctor_Actor_2

// @f4 0x140de1db0  game/ai/combat/CombatEvents.h:48
namespace ns_CombatNonSupportContactEvent_ctor {
class NiRefObject
{
public:
    virtual void unknown000();
    virtual void DeleteThis();

    long m_uiRefCount;
};

struct InnerObject
{
    uint8_t unknown000[0x20];
    NiRefObject counted;
};

struct Value
{
    uint32_t first;
    uint32_t second;
    uint32_t third;
    InnerObject* inner;
};

struct RefPtr
{
    InnerObject* object;
};

Value& CombatNonSupportContactEvent_ctor(Value* object, const Value* arPoint, RefPtr* aspObstacle)
{
    object->first = arPoint->first;
    object->second = arPoint->second;
    object->third = arPoint->third;
    object->inner = aspObstacle->object;
    InnerObject* added = aspObstacle->object;
    if (added != NULL)
        _InterlockedIncrement(&added->counted.m_uiRefCount);
    object->inner = added;
    InnerObject* released = aspObstacle->object;
    if (released != NULL)
    {
        NiRefObject* counted = &released->counted;
        long newCount = _InterlockedExchangeAdd(&counted->m_uiRefCount, -1) - 1;
        if ((newCount & 0x3ff) == 0)
            counted->DeleteThis();
    }
    return *object;
}
}   // namespace ns_CombatNonSupportContactEvent_ctor

// @f4 0x140de1eb0  shared/tempeffects/BSDismember.h:562
namespace ns_DISMEMBERMENT_CREATION_DATA_ctor_Actor {
// addr: 0x140de1eb0
// src: public symbol name, PC_PDB_2019 0x140de1eb0
// DISMEMBERMENT_CREATION_DATA::DISMEMBERMENT_CREATION_DATA: identity transform,
// empty object instance and the default dismemberment settings.

struct LocalBGSObjectInstance
{
    void* pObject;
    void* pInstanceData;
};

// BGSObjectInstance::BGSObjectInstance
void* BGSObjectInstance_ctor_TESForm(LocalBGSObjectInstance* instance, void* form, void* data);

struct BGSObjectInstanceInit : public LocalBGSObjectInstance
{
    BGSObjectInstanceInit(void* form, void* data) throw() { BGSObjectInstance_ctor_TESForm(this, form, data); }
};

// Identity rotation rows and zero translation.
extern __m128 NiTransform_IDENTITY;
extern __m128 NiTransform_IDENTITY_m_Rotate_m_pEntry_1_v_x;
extern __m128 NiTransform_IDENTITY_m_Rotate_m_pEntry_2_v_x;
extern __m128 NiTransform_IDENTITY_m_Translate_x;

struct NiTransform
{
    NiTransform()
    {
        _mm_store_ps((float*)&m_Rotate[0], _mm_load_ps((const float*)&NiTransform_IDENTITY));
        _mm_store_ps((float*)&m_Rotate[1], _mm_load_ps((const float*)&NiTransform_IDENTITY_m_Rotate_m_pEntry_1_v_x));
        _mm_store_ps((float*)&m_Rotate[2], _mm_load_ps((const float*)&NiTransform_IDENTITY_m_Rotate_m_pEntry_2_v_x));
        m_Translate.m128_f32[3] = 1.0f;
        _mm_store_ps((float*)&m_Translate, _mm_load_ps((const float*)&NiTransform_IDENTITY_m_Translate_x));
    }

    __m128 m_Rotate[3];
    __m128 m_Translate;
};

struct LocalDISMEMBERMENT_CREATION_DATA
{
    LocalDISMEMBERMENT_CREATION_DATA();

    NiTransform kTransform;   // +0x00
    unsigned int uiUnk40;               // +0x40
    void* pUnk48;                       // +0x48
    void* pUnk50;                       // +0x50
    void* pUnk58;                       // +0x58
    void* pUnk60;                       // +0x60
    BGSObjectInstanceInit kInstance;        // +0x68
    void* pUnk78;                       // +0x78
    unsigned int uiUnk80;               // +0x80
    float fUnk84;                       // +0x84
    float fUnk88;                       // +0x88
    int iUnk8C;                         // +0x8c
    int iUnk90;                         // +0x90
    unsigned int uiUnk94;               // +0x94
    bool bUnk98;                        // +0x98
    bool bUnk99;                        // +0x99
    bool bUnk9A;                        // +0x9a
    bool bUnk9B;                        // +0x9b
    unsigned int uiUnk9C;               // +0x9c
};

LocalDISMEMBERMENT_CREATION_DATA::LocalDISMEMBERMENT_CREATION_DATA()
    : uiUnk40(0), pUnk48(0), pUnk50(0), pUnk58(0), pUnk60(0), kInstance(0, 0), pUnk78(0), uiUnk80(0),
      fUnk84(3.0f), fUnk88(16.0f), iUnk8C(-1), iUnk90(-1), uiUnk94(0), bUnk98(false), bUnk99(true),
      bUnk9A(true), bUnk9B(false), uiUnk9C(0)
{
}
}   // namespace ns_DISMEMBERMENT_CREATION_DATA_ctor_Actor

// @f4 0x140de1f80  game/ai/Actor.cpp:32826
namespace ns_DefaultMessageMap_ctor {
namespace BSContainer { enum ForEachResult { Continue,Stop }; }
class MovementMessageWarpToLocation;
class MovementMessageBlocked;
class MovementMessagePlayIdle;
class MovementMessageNewPath;
class MovementMessagePathComplete;
class MovementMessagePathFailed;
class MovementMessageFreezeDirection;
class MovementMessageSetStaticPath;
class MovementMessageJump;
class MovementMessageApproachingDoor;
class MovementMessageWarpToMultiple;
class CombatPathMovementMessage;
class MovementMessageUpdateRequestImmediate;
class Actor:public TESObjectREFR,public MagicTarget {
public:
    BSContainer::ForEachResult OnWarpActor(const MovementMessageWarpToLocation&);
    BSContainer::ForEachResult OnActivateDoor(const MovementMessageActivateDoor&);
    BSContainer::ForEachResult OnMovementBlocked(const MovementMessageBlocked&);
    BSContainer::ForEachResult OnPlayIdle(const MovementMessagePlayIdle&);
    BSContainer::ForEachResult OnActorCollision(const MovementMessageActorCollision&);
    BSContainer::ForEachResult OnNewPath(const MovementMessageNewPath&);
    BSContainer::ForEachResult OnPathComplete(const MovementMessagePathComplete&);
    BSContainer::ForEachResult OnPathFailed(const MovementMessagePathFailed&);
    BSContainer::ForEachResult OnFreezeDirection(const MovementMessageFreezeDirection&);
    BSContainer::ForEachResult OnSetStaticPath(const MovementMessageSetStaticPath&);
    BSContainer::ForEachResult OnJump(const MovementMessageJump&);
    BSContainer::ForEachResult OnApproachDoor(const MovementMessageApproachingDoor&);
    BSContainer::ForEachResult OnWarpActorMultiple(const MovementMessageWarpToMultiple&);
    BSContainer::ForEachResult OnCombatPathMovementMessage(const CombatPathMovementMessage&);
    BSContainer::ForEachResult OnUpdateRequestImmediate(const MovementMessageUpdateRequestImmediate&);
};
template<class T,unsigned int Count>struct BSTStaticFreeList {
    unsigned char storage[536];
    BSTStaticFreeList();
};
extern const char BSTScatterTableKernel_deadbeef_BSTFreeListElem;
struct StaticMessageHandlerMapABI {
    unsigned char policyState[12];
    unsigned int size,freeCount,lastFree;
    const void* terminator;
    unsigned char staticEntries[384];
    void* table;
    StaticMessageHandlerMapABI():size(0),freeCount(0),lastFree(0),terminator(&BSTScatterTableKernel_deadbeef_BSTFreeListElem),table(0) {}
};
template<unsigned int Count>class ActorMovementMessageMap {
public:
    struct RawMessageHandlerWrapperType { unsigned char value[32]; };
    BSTStaticFreeList<RawMessageHandlerWrapperType,Count> MessageTypeWrappers;
    StaticMessageHandlerMapABI MessageTypeToMessageHandlerWrapperMap;
    template<class Message>bool RegisterMessageHandler(BSContainer::ForEachResult (Actor::*handler)(const Message&));
};
extern void* BSTSingletonSDMBase_pinstanceS_DefaultMessageMap;
template<class T>class BSTSingletonSDM {
public: BSTSingletonSDM() { BSTSingletonSDMBase_pinstanceS_DefaultMessageMap=static_cast<T*>(this); }
};
namespace {
class DefaultMessageMap:public ActorMovementMessageMap<16>,public BSTSingletonSDM<DefaultMessageMap> {
public:DefaultMessageMap();
};
// src: PC_PDB_2019 0x140de1f80
DefaultMessageMap::DefaultMessageMap() {
    RegisterMessageHandler(&Actor::OnWarpActor);
    RegisterMessageHandler(&Actor::OnActivateDoor);
    RegisterMessageHandler(&Actor::OnMovementBlocked);
    RegisterMessageHandler(&Actor::OnPlayIdle);
    RegisterMessageHandler(&Actor::OnActorCollision);
    RegisterMessageHandler(&Actor::OnNewPath);
    RegisterMessageHandler(&Actor::OnPathComplete);
    RegisterMessageHandler(&Actor::OnPathFailed);
    RegisterMessageHandler(&Actor::OnFreezeDirection);
    RegisterMessageHandler(&Actor::OnSetStaticPath);
    RegisterMessageHandler(&Actor::OnJump);
    RegisterMessageHandler(&Actor::OnApproachDoor);
    RegisterMessageHandler(&Actor::OnWarpActorMultiple);
    RegisterMessageHandler(&Actor::OnCombatPathMovementMessage);
    RegisterMessageHandler(&Actor::OnUpdateRequestImmediate);
}
}
}   // namespace ns_DefaultMessageMap_ctor

// @f4 0x140de2200
namespace ns_DetectionData_ctor_Actor {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* DetectionData_ctor_Actor(char* self, char* arg1)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>(arg1);
    *reinterpret_cast<uint32_t*>(self) = value1;
    uint32_t value2 = *reinterpret_cast<uint32_t*>((arg1 + 0x4));
    *reinterpret_cast<uint32_t*>((self + 0x4)) = value2;
    uint32_t value3 = *reinterpret_cast<uint32_t*>((arg1 + 0x8));
    *reinterpret_cast<uint32_t*>((self + 0x8)) = value3;
    uint32_t value4 = *reinterpret_cast<uint32_t*>((arg1 + 0xC));
    *reinterpret_cast<uint32_t*>((self + 0xC)) = value4;
    uint32_t value5 = *reinterpret_cast<uint32_t*>((arg1 + 0x10));
    *reinterpret_cast<uint32_t*>((self + 0x10)) = value5;
    uint32_t value6 = *reinterpret_cast<uint32_t*>((arg1 + 0x14));
    *reinterpret_cast<uint32_t*>((self + 0x14)) = value6;
    uint32_t value7 = *reinterpret_cast<uint32_t*>((arg1 + 0x18));
    *reinterpret_cast<uint32_t*>((self + 0x18)) = value7;
    uint32_t value8 = *reinterpret_cast<uint32_t*>((arg1 + 0x1C));
    *reinterpret_cast<uint32_t*>((self + 0x1C)) = value8;
    uint32_t value9 = *reinterpret_cast<uint32_t*>((arg1 + 0x20));
    *reinterpret_cast<uint32_t*>((self + 0x20)) = value9;
    uint32_t value10 = *reinterpret_cast<uint32_t*>((arg1 + 0x24));
    *reinterpret_cast<uint32_t*>((self + 0x24)) = value10;
    uint32_t value11 = *reinterpret_cast<uint32_t*>((arg1 + 0x28));
    *reinterpret_cast<uint32_t*>((self + 0x28)) = value11;
    uint32_t value12 = *reinterpret_cast<uint32_t*>((arg1 + 0x2C));
    *reinterpret_cast<uint32_t*>((self + 0x2C)) = value12;
    uint32_t value13 = *reinterpret_cast<uint32_t*>((arg1 + 0x30));
    *reinterpret_cast<uint32_t*>((self + 0x30)) = value13;
    uint32_t value14 = *reinterpret_cast<uint32_t*>((arg1 + 0x34));
    *reinterpret_cast<uint32_t*>((self + 0x34)) = value14;
    uint32_t value15 = *reinterpret_cast<uint32_t*>((arg1 + 0x38));
    *reinterpret_cast<uint32_t*>((self + 0x38)) = value15;
    uint32_t value16 = *reinterpret_cast<uint32_t*>((arg1 + 0x3C));
    *reinterpret_cast<uint32_t*>((self + 0x3C)) = value16;
    uint32_t value17 = *reinterpret_cast<uint32_t*>((arg1 + 0x40));
    *reinterpret_cast<uint32_t*>((self + 0x40)) = value17;
    uint32_t value18 = *reinterpret_cast<uint32_t*>((arg1 + 0x44));
    *reinterpret_cast<uint32_t*>((self + 0x44)) = value18;
    uint32_t value19 = *reinterpret_cast<uint32_t*>((arg1 + 0x48));
    *reinterpret_cast<uint32_t*>((self + 0x48)) = value19;
    uint32_t value20 = *reinterpret_cast<uint32_t*>((arg1 + 0x4C));
    *reinterpret_cast<uint32_t*>((self + 0x4C)) = value20;
    uint32_t value21 = *reinterpret_cast<uint32_t*>((arg1 + 0x50));
    *reinterpret_cast<uint32_t*>((self + 0x50)) = value21;
    uint32_t value22 = *reinterpret_cast<uint32_t*>((arg1 + 0x54));
    *reinterpret_cast<uint32_t*>((self + 0x54)) = value22;
    uint32_t value23 = *reinterpret_cast<uint32_t*>((arg1 + 0x58));
    *reinterpret_cast<uint32_t*>((self + 0x58)) = value23;
    uint32_t value24 = *reinterpret_cast<uint32_t*>((arg1 + 0x5C));
    *reinterpret_cast<uint32_t*>((self + 0x5C)) = value24;
    uint32_t value25 = *reinterpret_cast<uint32_t*>((arg1 + 0x60));
    *reinterpret_cast<uint32_t*>((self + 0x60)) = value25;
    uint32_t value26 = *reinterpret_cast<uint32_t*>((arg1 + 0x64));
    *reinterpret_cast<uint32_t*>((self + 0x64)) = value26;
    uint32_t value27 = *reinterpret_cast<uint32_t*>((arg1 + 0x68));
    *reinterpret_cast<uint32_t*>((self + 0x68)) = value27;
    uint32_t value28 = *reinterpret_cast<uint32_t*>((arg1 + 0x6C));
    *reinterpret_cast<uint32_t*>((self + 0x6C)) = value28;
    uint32_t value29 = *reinterpret_cast<uint32_t*>((arg1 + 0x70));
    *reinterpret_cast<uint32_t*>((self + 0x70)) = value29;
    uint32_t value30 = *reinterpret_cast<uint32_t*>((arg1 + 0x74));
    *reinterpret_cast<uint32_t*>((self + 0x74)) = value30;
    uint32_t value31 = *reinterpret_cast<uint32_t*>((arg1 + 0x78));
    *reinterpret_cast<uint32_t*>((self + 0x78)) = value31;
    uint32_t value32 = *reinterpret_cast<uint32_t*>((arg1 + 0x7C));
    *reinterpret_cast<uint32_t*>((self + 0x7C)) = value32;
    uint32_t value33 = *reinterpret_cast<uint32_t*>((arg1 + 0x80));
    *reinterpret_cast<uint32_t*>((self + 0x80)) = value33;
    uint32_t value34 = *reinterpret_cast<uint32_t*>((arg1 + 0x84));
    *reinterpret_cast<uint32_t*>((self + 0x84)) = value34;
    return self;
}
}   // namespace ns_DetectionData_ctor_Actor

// @f4 0x140de22e0  game/ai/detection/DetectionDefs.h:77
namespace ns_DetectionLevels_ctor {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* DetectionLevels_ctor(char* self, uint16_t aiVisualLevel, uint16_t aiSoundLevel)
{
    *reinterpret_cast<uint16_t*>(self) = aiVisualLevel;
    *reinterpret_cast<uint16_t*>((self + 0x2)) = aiSoundLevel;
    return self;
}
}   // namespace ns_DetectionLevels_ctor

// @f4 0x140de22f0  game/ai/Actor.cpp:37727
namespace ns_EnsureAliasCanBePickpocketedFunc_ctor {
extern const void* const EnsureAliasCanBePickpocketedFunc_vftable[];

// src: REASONED sets the initial flag and the dispatch table identified by RTTI.
uint8_t* InitializeEnsureAliasCanBePickpocketedFuncAndSetFlagAt8(uint8_t* fields) {
    fields[8] = 1;
    *reinterpret_cast<const void* const**>(fields) = EnsureAliasCanBePickpocketedFunc_vftable;
    return fields;
}
}   // namespace ns_EnsureAliasCanBePickpocketedFunc_ctor

// @f4 0x140de2310  game/ai/Actor.cpp:10046
namespace ns_EquipActorOutfitItemsFunctor_ctor {
extern "C" void TESObjectREFR_HandleOutfitItemsFunctor_ctor(void* self);
extern "C" void* EquipActorOutfitItemsFunctor_vftable;

struct EquipActorOutfitItemsFunctor {
    void* vtable;
    uint8_t unk08[0x38];
    uint8_t bQueueItem;
};

extern "C" EquipActorOutfitItemsFunctor* EquipActorOutfitItemsFunctor_ctor(EquipActorOutfitItemsFunctor* self, uint32_t auiOutfitID, uint32_t arInventoryOwner, bool abQueueItem)
{
    uint8_t flag = abQueueItem;
    EquipActorOutfitItemsFunctor* obj = self;
    TESObjectREFR_HandleOutfitItemsFunctor_ctor(obj);
    obj->vtable = &EquipActorOutfitItemsFunctor_vftable;
    obj->bQueueItem = flag;
    return obj;
}
}   // namespace ns_EquipActorOutfitItemsFunctor_ctor

// @f4 0x140de2390  game/ai/Actor.cpp:25000
namespace ns_FindActorsToRespondToCrimeinHighListVisitor_ctor {
void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(uint32_t*, char*);
void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(uint32_t*, char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FindActorsToRespondToCrimeinHighListVisitor_ctor(char* self, char* arOutActorArray, char* arCrime)
{
    uint32_t l30;
    *reinterpret_cast<char**>(self) = arOutActorArray;
    uint32_t v1 = *reinterpret_cast<uint32_t*>((arCrime + 0xC));
    l30 = v1;
    *reinterpret_cast<char**>((self + 0x8)) = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&l30, (self + 0x8));
    uint32_t v3 = *reinterpret_cast<uint32_t*>((arCrime + 0x8));
    l30 = v3;
    *reinterpret_cast<char**>((self + 0x10)) = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&l30, (self + 0x10));
    return self;
}
}   // namespace ns_FindActorsToRespondToCrimeinHighListVisitor_ctor

// @f4 0x140de24b0  shared/misc/BGSInventoryInterface.h:48
void InventoryInterface_Handle_ConstructHandle(char*, uint32_t*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* InventoryInterface_Handle_ctor_BSPointerHandle_TESObjectREFR(char* self, char* ahItemOwner)
{
    uint32_t out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>(ahItemOwner);
    out1 = value1;
    InventoryInterface_Handle_ConstructHandle(self, &out1);
    return self;
}

// @f4 0x140de2540  bspathfinding/IdleSelectionMovementData.h:95
namespace ns_IdleMovementData_ctor_Actor {
// src: PC_PDB_2019 (class name)
class NiPoint3 {
public:
    NiPoint3& operator=(const NiPoint3& pt)
    {
        x = pt.x;
        y = pt.y;
        z = pt.z;
        return *this;
    }
    float x;
    float y;
    float z;
};
// A point padded to 16 bytes.  src: PC_PDB_2019 (class name NiPoint3A); layout src: reasoned
class NiPoint3A : public NiPoint3 {
public:
    NiPoint3A& operator=(const NiPoint3& pt)
    {
        NiPoint3::operator=(pt);
        return *this;
    }
    float fPad;
};
// NiPoint3::ZERO.  src: modding community (Gamebryo)
extern const NiPoint3 NiPoint3_ZERO;

// The movement an idle animation makes.  src: PC_PDB_2019 (struct name, field names and types)
struct IdleMovementData {
    // src: PC_PDB_2019 (bound name)
    IdleMovementData();

    NiPoint3A Translation;                     // +00
    NiPoint3A Rotation;                        // +10
    NiPoint3A StartVelocity;                   // +20
    NiPoint3A EndVelocity;                     // +30
    NiPoint3A StartRotSpeed;                   // +40
    NiPoint3A EndRotSpeed;                     // +50
    NiPoint3A AverageRotSpeed;                 // +60
    NiPoint3A TranslationUntilAllowRotation;   // +70
    NiPoint3A VelocityAtAllowRotation;         // +80
    NiPoint3A RotSpeedAtAllowRotation;         // +90
    float fDuration;                         // +A0
    float fTweenStart;                       // +A4
    float fTweenEnd;                         // +A8
    float fRotationTweenStart;               // +AC
    float fRotationTweenEnd;                 // +B0
    float SyncAnimTimes[4];                  // +B4
    bool bUsesAllowRotation;                 // +C4
};

// Builds empty movement data: every vector zero, no tweens, and the sync times unset.
// src: PC_PDB_2019 0x140de2540
IdleMovementData::IdleMovementData()
{
    Translation = NiPoint3_ZERO;
    Rotation = NiPoint3_ZERO;
    StartVelocity = NiPoint3_ZERO;
    EndVelocity = NiPoint3_ZERO;
    StartRotSpeed = NiPoint3_ZERO;
    EndRotSpeed = NiPoint3_ZERO;
    AverageRotSpeed = NiPoint3_ZERO;
    TranslationUntilAllowRotation = NiPoint3_ZERO;
    VelocityAtAllowRotation = NiPoint3_ZERO;
    RotSpeedAtAllowRotation = NiPoint3_ZERO;
    fDuration = 0;
    fTweenStart = 0;
    fTweenEnd = 0;
    fRotationTweenStart = 0;
    fRotationTweenEnd = 0;
    bUsesAllowRotation = false;
    float* pTimes = SyncAnimTimes;
    std::fill(pTimes, pTimes + 4, -FLT_MAX);
}
}   // namespace ns_IdleMovementData_ctor_Actor

// @f4 0x140de2730  bspathfinding/IdleSelectionMovementData.h:130
void IdleMovementData_ctor_Actor(char*);
void BSFixedString_ctor(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* IdleResultMovementData_ctor_Actor(char* self)
{
    IdleMovementData_ctor_Actor(self);
    BSFixedString_ctor((self + 0xD0));
    *reinterpret_cast<uint32_t*>((self + 0xD8)) = 0x0;
    return self;
}

// @f4 0x140de27c0  bspathfinding/movementhandleroutputdata.h:146
namespace ns_MovementHandlerOutputDataLargeDelta_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct MovementHandlerOutputDataLargeDelta { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
MovementHandlerOutputDataLargeDelta* MovementHandlerOutputDataLargeDelta_ctor(MovementHandlerOutputDataLargeDelta* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_MovementHandlerOutputDataLargeDelta_ctor

// @f4 0x140de28f0
namespace ns_PathingStreamLoadGameScrapMaps_ctor {
struct PathingStreamLoadGameScrapMaps;
void PathingStreamScrapMaps_ctor(void* apThis);

void* PathingStreamLoadGameScrapMaps_ctor(PathingStreamLoadGameScrapMaps* apThis)
{
	PathingStreamScrapMaps_ctor(apThis);
	return apThis;
}
}   // namespace ns_PathingStreamLoadGameScrapMaps_ctor

// @f4 0x140de2910
namespace ns_PathingStreamSaveGameScrapMaps_ctor {
struct PathingStreamSaveGameScrapMaps;
void PathingStreamScrapMaps_ctor(void* apThis);

void* PathingStreamSaveGameScrapMaps_ctor(PathingStreamSaveGameScrapMaps* apThis)
{
	PathingStreamScrapMaps_ctor(apThis);
	return apThis;
}
}   // namespace ns_PathingStreamSaveGameScrapMaps_ctor

// @f4 0x140de2930  game/ai/movement/PathingStreamSaveLoadGame.h:86
namespace ns_PathingStreamScrapMaps_ctor {
uint64_t BSTArrayBase_ctor(uint64_t);

extern __declspec(thread) uint64_t PathingStreamScrapMaps_pInstance;

uint64_t PathingStreamScrapMaps_ctor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>((self + 0x18) - 0x18) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>((self + 0x18) - 0x10) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>((self + 0x18) - 0x8) = 0;
    BSTArrayBase_ctor((self + 0x18));
    *reinterpret_cast<uint64_t*>(self + 0x20) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(self + 0x28) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(self + 0x30) = 0;
    BSTArrayBase_ctor(self + 0x38);
    *reinterpret_cast<uint64_t*>(self + 0x40) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(self + 0x48) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(self + 0x50) = 0;
    BSTArrayBase_ctor(self + 0x58);
    PathingStreamScrapMaps_pInstance = self;
    return self;
}
}   // namespace ns_PathingStreamScrapMaps_ctor

// @f4 0x140de2b30  game/ai/Actor.cpp:37586
namespace ns_SetSubGraphFloatVariableFunctor_ctor {
uint64_t BSFixedString_ctor_2();

uint64_t SetSubGraphFloatVariableFunctor_ctor(uint64_t self, uint64_t arVariableName, float afVal)
{
    BSFixedString_ctor_2();
    *reinterpret_cast<uint8_t*>(self + 0xc) = 1;
    *reinterpret_cast<float*>(self + 0x8) = afVal;
    return self;
}
}   // namespace ns_SetSubGraphFloatVariableFunctor_ctor

// @f4 0x140de2bc0  bshavok/bhkWorld.h:721
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace ns_bhkPickData_ctor_NiPoint3A {
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo

struct hkcdRay {
    hkVector4f m_origin, m_direction, m_invDirection;
    void setEndPoints(const hkVector4f& start, const hkVector4f& end) {

        hkVector4f delta;
        delta.setSub(end, start);
        setOriginDirection(start,delta,hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    }
    void setOriginDirection(const hkVector4f& start, const hkVector4f& direction, const hkSimdFloat32& fraction) {
        hkVector4f dir;
        dir.setXYZ_W(direction,fraction);
        dir.zeroIfTrue(dir.equalZero());
        hkVector4f inv;
        inv.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(dir);
        inv.setInt24W(int(dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
        m_direction = dir;
        m_invDirection = inv;
        m_origin = start;
    }
};
class hknpCollisionFilter;
struct hknpQueryFilterData {
    hkHandle<unsigned short,0xffff,struct MaterialTag> m_materialId;
    hkPadSpu<unsigned> m_collisionFilterInfo;
    hkPadSpu<hkUlong> m_userData;
    hknpQueryFilterData() : m_materialId(hkHandle<unsigned short,0xffff,struct MaterialTag>::invalid()), m_collisionFilterInfo(0), m_userData(0) {}
};
struct hknpCollisionQuery {
    hkPadSpu<hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
    hknpCollisionQuery() { m_filter=0; m_levelOfDetail=0; }
};
struct hknpCollisionResult
{
    struct BodyInfo
    {
        hkHandle<unsigned, 0x7fffffff, struct BodyTag> m_bodyId;
        hkHandle<unsigned short, 0xffff, struct MaterialTag> m_shapeMaterialId;
        hkPadSpu<unsigned> m_shapeKey;
        hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
        hkPadSpu<hkUlong> m_shapeUserData;
        void reset() {
            m_bodyId = m_bodyId.invalid(); m_shapeKey = ~0u; m_shapeMaterialId = m_shapeMaterialId.invalid();
            m_shapeCollisionFilterInfo = 0; m_shapeUserData = 0;
        }
    };
    hkVector4f m_position;
    hkVector4f m_normal;
    float m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    unsigned m_queryType;
    unsigned m_hitResult;
    hknpCollisionResult() { reset(); }
    void reset() {
        m_queryType = 0; m_hitResult = 0;
        m_position.setZero(); m_normal.setZero();
        m_fraction = 3.40282e38f;
        m_queryBodyInfo.reset(); m_hitBodyInfo.reset();
    }
};

struct hknpRayCastQueryResult : hknpCollisionResult {};
struct hknpRayCastQuery : hknpCollisionQuery {
    hkcdRay m_ray;
    unsigned m_flags;
    hknpRayCastQuery() : m_flags(0) {}
};
class hknpBSWorld : public hkReferencedObject {};
class hknpCollisionQueryCollector;
extern __declspec(align(16)) const __m128 vBS2HkScaleSC_Actor;
extern __declspec(align(16)) const __m128 DirectX_g_XMMask3;
class NiPoint3A {
public:
    __m128 point;
    hkVector4f ToHavok() const {
        hkVector4f result;
        result.m_quad = _mm_and_ps(_mm_mul_ps(point, vBS2HkScaleSC_Actor), DirectX_g_XMMask3);
        return result;
    }
};
class bhkPickData {
public:
    hknpRayCastQuery npCastQuery;
    hknpRayCastQueryResult npResult;
    hkRefPtr<const hknpBSWorld> spCastWorld;
    unsigned __int64 CustomCollideLayers;
    hknpCollisionQueryCollector* pnpCollector;
    unsigned eCollectorType;
    bool IncrementPickTime, AllowFailedPicks, bPickFailed;
    bhkPickData(CFilter aiFilter, const NiPoint3A& arFrom, const NiPoint3A& arTo);
};

// src: PC_PDB_2019 0x140de2bc0
bhkPickData::bhkPickData(CFilter aiFilter, const NiPoint3A& arFrom, const NiPoint3A& arTo) : CustomCollideLayers(0), pnpCollector(0), eCollectorType(3),
        IncrementPickTime(true), AllowFailedPicks(true), bPickFailed(false) {
        npCastQuery.m_filterData.m_collisionFilterInfo = aiFilter.uiFilter;
        npCastQuery.m_ray.setEndPoints(arFrom.ToHavok(), arTo.ToHavok());
    }
}   // namespace ns_bhkPickData_ctor_NiPoint3A
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x140de2d80  game/ai/movement/movementmessagemap.h:176
namespace ns_ActorMovementMessageMap_16_dtor {
void BSTScatterTableBase_dtor_BSTFreeListElem(char*);
extern char BSTFreeList_vftable_ActorMovementMessageMap[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void ActorMovementMessageMap_16_dtor(char* self)
{
    BSTScatterTableBase_dtor_BSTFreeListElem((self + 0x220));
    *reinterpret_cast<char**>(self) = BSTFreeList_vftable_ActorMovementMessageMap;
}
}   // namespace ns_ActorMovementMessageMap_16_dtor

// @f4 0x140de2db0
namespace ns_BSScrapArray_TESPackage_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_TESPackage_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_TESPackage_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_TESPackage_dtor

// @f4 0x140de2de0
namespace ns_BSScrapArray_AnimationSpeedInformationTypes_RequestedSpeed_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_AnimationSpeedInformationTypes_RequestedSpeed_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_AnimationSpeedInformationTypes_RequestedSpeed_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_AnimationSpeedInformationTypes_RequestedSpeed_dtor

// @f4 0x140de2f50
namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorSpeedSmoothedChannel_dtor {
extern "C" {
    void ActorSpeedSmoothedChannel_Actor_float_dtor(void* param);
    void BSFixedString_dtor(void* param);
}

extern "C" {
    const void* BSAnimationGraphChannel_vftable[];
}

void BSTAnimationGraphDataChannel_Actor_float_ActorSpeedSmoothedChannel_dtor(void* param) {
    ActorSpeedSmoothedChannel_Actor_float_dtor((uint8_t*)param + 0x20);
    *(const void**)param = BSAnimationGraphChannel_vftable;
    BSFixedString_dtor((uint8_t*)param + 0x10);
}
}   // namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorSpeedSmoothedChannel_dtor

// @f4 0x140de2fc0
namespace ns_BSTAnimationGraphDataChannel_dtor_ActorTurnDeltaSmoothedChannel {
extern "C" {
    void ActorTurnDeltaSmoothedChannel_Actor_float_dtor(void* param);
    void BSFixedString_dtor(void* param);
}

extern "C" {
    const void* BSAnimationGraphChannel_vftable[];
}

void BSTAnimationGraphDataChannel_dtor_ActorTurnDeltaSmoothedChannel(void* param) {
    ActorTurnDeltaSmoothedChannel_Actor_float_dtor((uint8_t*)param + 0x20);
    *(const void**)param = BSAnimationGraphChannel_vftable;
    BSFixedString_dtor((uint8_t*)param + 0x10);
}
}   // namespace ns_BSTAnimationGraphDataChannel_dtor_ActorTurnDeltaSmoothedChannel

// @f4 0x140de3050  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_ActorCPMEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkActorCPMEvent;  // BSTEventSink<ActorCPMEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ActorCPMEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorCPMEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_ActorCPMEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkActorCPMEventPtrArray::BSTArray_BSTEventSink_ActorCPMEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_ActorCPMEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140de3090  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_ActorItemEquipped_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkActorItemEquipped_Event;  // BSTEventSink<ActorItemEquipped::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ActorItemEquipped::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorItemEquipped_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_ActorItemEquipped_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkActorItemEquipped_EventPtrArray::BSTArray_BSTEventSink_ActorItemEquipped_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_ActorItemEquipped_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140de30d0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_ActorKill_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkActorKill_Event;  // BSTEventSink<ActorKill::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ActorKill::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorKill_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_ActorKill_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkActorKill_EventPtrArray::BSTArray_BSTEventSink_ActorKill_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_ActorKill_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140de3110  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_AssaultCrime_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkAssaultCrime_Event;  // BSTEventSink<AssaultCrime::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<AssaultCrime::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkAssaultCrime_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_AssaultCrime_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkAssaultCrime_EventPtrArray::BSTArray_BSTEventSink_AssaultCrime_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_AssaultCrime_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140de3150  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_AttachReference_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkAttachReference_Event;  // BSTEventSink<AttachReference::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<AttachReference::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkAttachReference_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_AttachReference_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkAttachReference_EventPtrArray::BSTArray_BSTEventSink_AttachReference_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_AttachReference_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140de3190  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_DisarmedEvent_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkDisarmedEvent_Event;  // BSTEventSink<DisarmedEvent::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<DisarmedEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDisarmedEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_DisarmedEvent_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkDisarmedEvent_EventPtrArray::BSTArray_BSTEventSink_DisarmedEvent_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_DisarmedEvent_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140de31d0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_FactionRankChange_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkFactionRankChange_Event;  // BSTEventSink<FactionRankChange::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<FactionRankChange::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFactionRankChange_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_FactionRankChange_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkFactionRankChange_EventPtrArray::BSTArray_BSTEventSink_FactionRankChange_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_FactionRankChange_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140de3210  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_GrandTheftHorse_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkGrandTheftHorse_Event;  // BSTEventSink<GrandTheftHorse::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<GrandTheftHorse::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkGrandTheftHorse_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_GrandTheftHorse_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkGrandTheftHorse_EventPtrArray::BSTArray_BSTEventSink_GrandTheftHorse_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_GrandTheftHorse_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140de3250  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_MurderCrime_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkMurderCrime_Event;  // BSTEventSink<MurderCrime::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<MurderCrime::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkMurderCrime_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_MurderCrime_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkMurderCrime_EventPtrArray::BSTArray_BSTEventSink_MurderCrime_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_MurderCrime_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140de3290  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_PerkEntryUpdatedEvent {
struct BSTEventSinkPerkValueEvents_PerkEntryUpdatedEvent;  // BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPerkValueEvents_PerkEntryUpdatedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_PerkEntryUpdatedEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkPerkValueEvents_PerkEntryUpdatedEventPtrArray::BSTArray_dtor_PerkEntryUpdatedEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_PerkEntryUpdatedEvent

// @f4 0x140de32d0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_PerkValueChangedEvent {
struct BSTEventSinkPerkValueEvents_PerkValueChangedEvent;  // BSTEventSink<PerkValueEvents::PerkValueChangedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<PerkValueEvents::PerkValueChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPerkValueEvents_PerkValueChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_PerkValueChangedEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkPerkValueEvents_PerkValueChangedEventPtrArray::BSTArray_dtor_PerkValueChangedEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_PerkValueChangedEvent

// @f4 0x140de3310  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_MovementMessageUpdateRequestImmediate {
struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_MovementMessageUpdateRequestImmediate();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray::BSTArray_dtor_MovementMessageUpdateRequestImmediate()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_MovementMessageUpdateRequestImmediate

// @f4 0x140de3350  bscore/BSTArray.inl:155
namespace ns_BSTArray_SpellItem_BSTSmallArrayHeapAllocator_8_dtor {
// An array that keeps a few items inline: the top bit of the first word says which storage is live.  src: modding community (BSTSmallArray)
struct SmallArray {
    uint32_t capacity;
    uint32_t unknown004;
    union {
        void* heap;
        char local[8];
    } storage;
    BSTArrayBase base;

    void BSTArray_SpellItem_BSTSmallArrayHeapAllocator_8_dtor();
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallArray* array);
// The count's destructor.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);

// Frees the storage if there is any, empties the array and destroys the count.
void SmallArray::BSTArray_SpellItem_BSTSmallArrayHeapAllocator_8_dtor()
{
    void* data = (capacity & 0x80000000) ? storage.local : storage.heap;
    if (data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTArray_SpellItem_BSTSmallArrayHeapAllocator_8_dtor

// @f4 0x140de3390  bscore/BSTArray.inl:155
namespace ns_BSTArray_TESPackage_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_TESPackage_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_TESPackage_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_TESPackage_BSScrapArrayAllocator_dtor

// @f4 0x140de33c0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSPathingRequest {
extern "C" long _InterlockedDecrement(long* value);

struct BSPathingRequest
{
    virtual void unknown000(int value);
    long uiRefCount;
};

struct Entry
{
    uint8_t unknown000[8];
    BSPathingRequest* ref;
};

struct Object
{
    uint8_t unknown000[8];
    Entry* entries;
    uint8_t unknown010[8];
    uint32_t count;
};

void BSScrapArrayAllocator_Deallocate(Object* object);
void BSTArrayBase_dtor(uint32_t* count);

void BSTArray_dtor_BSPathingRequest(Object* object)
{
    Entry* entries = object->entries;
    if (entries != NULL)
    {
        uint32_t count = object->count;
        if (count != 0)
        {
            uint64_t remaining = count;
            do
            {
                BSPathingRequest* ref = entries->ref;
                if (ref != NULL && _InterlockedDecrement(&ref->uiRefCount) == 0)
                    ref->unknown000(1);
                ++entries;
            } while (--remaining != 0);
        }
        BSScrapArrayAllocator_Deallocate(object);
        object->count = 0;
    }
    BSTArrayBase_dtor(&object->count);
}
}   // namespace ns_BSTArray_dtor_BSPathingRequest

// @f4 0x140de3430  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSPathingSolution_BSTSmartPointer {
void BSTArray_Clear_BSTTuple_BSPathingSolution(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSTArray_dtor_BSTTuple_BSPathingSolution(void* apArg1)
{
    BSTArray_Clear_BSTTuple_BSPathingSolution(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x18));
}
}   // namespace ns_BSTArray_dtor_BSPathingSolution_BSTSmartPointer

// @f4 0x140de3450  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_IMovementPlayIdleResult {
typedef uint64_t (*Callback1R)(uint64_t);
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void BSTArrayBase_dtor(uint64_t);
extern void BSScrapArrayAllocator_Deallocate(uint64_t);

void BSTArray_dtor_IMovementPlayIdleResult(int64_t self)
{
  int64_t *value1;
  int value2;
  uint64_t value3;
  int64_t *value4;

  if (*(int64_t *)(self + 8) != 0) {
    if (*(uint32_t *)(self + 0x18) != 0) {
      value4 = (int64_t *)(*(int64_t *)(self + 8) + 8);
      value3 = (uint64_t)*(uint32_t *)(self + 0x18);
      do {
        value1 = (int64_t *)*value4;
        if ((value1 != (int64_t *)0x0) &&
           (value2 = (int32_t)(((Callback1R)(*(uint64_t *)(*value1 + 0x18))))((uint64_t)(value1)), value2 == 0)) {
          ((Callback2V)(*(uint64_t *)*value1))((uint64_t)(value1), (uint64_t)(1));
        }
        value4 = value4 + 2;
        value3 = value3 - 1;
      } while (value3 != 0);
    }
    BSScrapArrayAllocator_Deallocate((uint64_t)(self));
    *(uint32_t *)(self + 0x18) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(self + 0x18));
  return;
}
}   // namespace ns_BSTArray_dtor_IMovementPlayIdleResult

// @f4 0x140de34e0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_AnimationSpeedInformationTypes_RequestedSpeed_BSScrapArrayAllocator {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_AnimationSpeedInformationTypes_RequestedSpeed_BSScrapArrayAllocator();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_AnimationSpeedInformationTypes_RequestedSpeed_BSScrapArrayAllocator()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_dtor_AnimationSpeedInformationTypes_RequestedSpeed_BSScrapArrayAllocator

// @f4 0x140de3510  bscore/BSTArray.inl:155
namespace ns_BSTArray_BGSObjectInstance_BSScrapArrayAllocator_dtor {
extern "C" long _InterlockedDecrement(long* value);

struct TBO_InstanceData
{
    virtual void unknown000(int value);
    long uiRefCount;
};

struct Entry
{
    uint8_t unknown000[8];
    TBO_InstanceData* ref;
};

struct Object
{
    uint8_t unknown000[8];
    Entry* entries;
    uint8_t unknown010[8];
    uint32_t count;
};

void BSScrapArrayAllocator_Deallocate(Object* object);
void BSTArrayBase_dtor(uint32_t* count);

void BSTArray_BGSObjectInstance_BSScrapArrayAllocator_dtor(Object* object)
{
    Entry* entries = object->entries;
    if (entries != NULL)
    {
        uint32_t count = object->count;
        if (count != 0)
        {
            uint64_t remaining = count;
            do
            {
                TBO_InstanceData* ref = entries->ref;
                if (ref != NULL && _InterlockedDecrement(&ref->uiRefCount) == 0)
                    ref->unknown000(1);
                ++entries;
            } while (--remaining != 0);
        }
        BSScrapArrayAllocator_Deallocate(object);
        object->count = 0;
    }
    BSTArrayBase_dtor(&object->count);
}
}   // namespace ns_BSTArray_BGSObjectInstance_BSScrapArrayAllocator_dtor

// @f4 0x140de3580  bscore/BSTArray.inl:155
namespace ns_BSTArray_EquippedWeapon_BSScrapArrayAllocator_dtor {
struct Object;
struct Object2;
struct Object3;
struct NiRefObject;
struct TBO_InstanceData;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    uint8_t pad10[0x8];
    int m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object3
{
    TBO_InstanceData* m0; // +0x0
    uint8_t pad8[0x10];
    NiRefObject* m18; // +0x18
};

struct NiRefObject
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};

struct TBO_InstanceData
{
    virtual void vf0(int);
    int uiRefCount; // +0x8
};


void BSTArrayBase_dtor(void*);
void BSScrapArrayAllocator_Deallocate(Object*);

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_dtor(Object* apArg1)
{
    Object3* value8 = (Object3*)apArg1->m8;
    if (apArg1->m8 != 0)
    {
        Object3* value7 = (Object3*)apArg1->m8;
        if (apArg1->m18 != 0)
        {
            void* value = &apArg1->m8->m8;
            int value2 = apArg1->m18;
            Object3* cur = (Object3*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                if (cur->m18 != 0)
                {
                    NiRefObject* value5 = cur->m18;
                    long count0 = _InterlockedDecrement((long*)&cur->m18->m_uiRefCount);
                    if (count0 == 0)
                    {
                        value5->DeleteThis();
                    }
                }
                if (cur->m0 != 0)
                {
                    TBO_InstanceData* value6 = cur->m0;
                    if (_InterlockedDecrement((long*)&cur->m0->uiRefCount) == 0)
                    {
                        value6->vf0(1);
                    }
                }
                cur = (Object3*)((uint8_t*)cur + 0x28);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value7 = cur;
        }
        BSScrapArrayAllocator_Deallocate(apArg1);
        apArg1->m18 = 0;
        value8 = value7;
    }
    BSTArrayBase_dtor(&apArg1->m18);
}
}   // namespace ns_BSTArray_EquippedWeapon_BSScrapArrayAllocator_dtor

// @f4 0x140de3840
namespace ns_BSTEventSource_ActorCPMEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_ActorCPMEvent_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_ActorCPMEvent_dtor

// @f4 0x140de38e0
namespace ns_BSTEventSource_ActorItemEquipped_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_ActorItemEquipped_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_ActorItemEquipped_Event_dtor

// @f4 0x140de3980
namespace ns_BSTEventSource_ActorKill_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_ActorKill_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_ActorKill_Event_dtor

// @f4 0x140de3a20
namespace ns_BSTEventSource_AssaultCrime_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_AssaultCrime_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_AssaultCrime_Event_dtor

// @f4 0x140de3ac0
namespace ns_BSTEventSource_AttachReference_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_AttachReference_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_AttachReference_Event_dtor

// @f4 0x140de3b60
namespace ns_BSTEventSource_DisarmedEvent_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_DisarmedEvent_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_DisarmedEvent_Event_dtor

// @f4 0x140de3c00
namespace ns_BSTEventSource_FactionRankChange_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_FactionRankChange_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_FactionRankChange_Event_dtor

// @f4 0x140de3ca0
namespace ns_BSTEventSource_GrandTheftHorse_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_GrandTheftHorse_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_GrandTheftHorse_Event_dtor

// @f4 0x140de3d40
namespace ns_BSTEventSource_MurderCrime_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_MurderCrime_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_MurderCrime_Event_dtor

// @f4 0x140de3de0
namespace ns_BSTEventSource_PerkValueEvents_PerkEntryUpdatedEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_PerkValueEvents_PerkEntryUpdatedEvent_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_PerkValueEvents_PerkEntryUpdatedEvent_dtor

// @f4 0x140de3e80
namespace ns_BSTEventSource_PerkValueEvents_PerkValueChangedEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_PerkValueEvents_PerkValueChangedEvent_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_PerkValueEvents_PerkValueChangedEvent_dtor

// @f4 0x140de3f20
namespace ns_BSTEventSource_MovementMessageUpdateRequestImmediate_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_MovementMessageUpdateRequestImmediate_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_MovementMessageUpdateRequestImmediate_dtor

// @f4 0x140de4000  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_dtor {
void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);
void BSTObjectArenaScrapAllocBase_dtor(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_dtor(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(arena);
}
}   // namespace ns_BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_dtor

// @f4 0x140de4120  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_BSFixedString_float {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct Item {
    void* str;
    uint64_t val;
    ~Item() {
        BSFixedString_dtor(this);
    }
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }

    ~ChunkQueue();
};

// Destroys remaining items and releases active and free-list pages.
// src: reasoned name
ChunkQueue::~ChunkQueue() {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_dtor_BSFixedString_float

// @f4 0x140de4240  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_32_dtor {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refCount;

    void DecRef() {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

struct TargetObj {
    uint8_t pad[0x20];
    NiRefObject ref;
};

struct Item {
    TargetObj* ptr;

    ~Item() {
        TargetObj* p = ptr;
        if (p) {
            p->ref.DecRef();
        }
    }
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }

    ~ChunkQueue();
};

// Releases remaining handle-ref items and frees active and free-list pages.
// src: reasoned name
ChunkQueue::~ChunkQueue() {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_32_dtor

// @f4 0x140de4380  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_BGSBodyPartDefs {
extern "C" void ScrapHeap_Deallocate(void* alloc, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct Page {
    uint32_t items[32];
    Page* next;
};

struct ChunkQueue {
    void* alloc;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    uint32_t* headPtr;
    uint32_t* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        ScrapHeap_Deallocate(alloc, cur);
        head = next;
    }

    ~ChunkQueue();
};

// Drains remaining uint32 items and releases active and free-list pages.
// src: reasoned name
ChunkQueue::~ChunkQueue() {
    while (count != 0) {
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page* next = freeList->next;
        ScrapHeap_Deallocate(alloc, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_dtor_BGSBodyPartDefs

// @f4 0x140de44b0
namespace ns_BSTPathingSmartPointerMap_dtor {
void BSTArray_Clear_BSTTuple_BSPathingSolution(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSTPathingSmartPointerMap_dtor(void* apArg1)
{
    BSTArray_Clear_BSTTuple_BSPathingSolution(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x18));
}
}   // namespace ns_BSTPathingSmartPointerMap_dtor

// @f4 0x140de44f0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSTFreeListElem {
// Destroys a hash table with sixteen inline entries: each used entry's key and value go to a do-nothing functor and the
// entry is marked free, then the counters are reset and the table pointer cleared.
// Names from the PDB (src: PDB 1.10.155): the counters, the table pointer, the value type and the do-nothing functor.
// The table and its entry are private stand-ins (the game's are instances of the BSTScatterTableBase and
// BSTScatterTableEntry templates, src: PDB 1.10.155), with offset names for what this function does not touch.

template <class T> struct BSTFreeListElem;   // src: PDB 1.10.155
struct RawMessageHandlerWrapperType;         // src: PDB 1.10.155

typedef BSTFreeListElem<RawMessageHandlerWrapperType>* HandlerNode;

struct ScatterTableEntry
{
    uint32_t           key;
    HandlerNode        value;
    ScatterTableEntry* next;
};

class StaticScatterTable
{
public:
    ~StaticScatterTable();

    // NoOpFunctor (src: PDB 1.10.155)
    static void BSTScatterTableKernel_NoOpFunctor_BSTFreeListElem(const uint32_t& key, HandlerNode const& value);

    uint8_t            unknown000[0x4];
    uint32_t           uiSize;       // 04
    uint32_t           uiFree;       // 08
    uint32_t           uiLastFree;   // 0C
    uint8_t            unknown010[0x188];
    ScatterTableEntry* pTable;       // 198
};

StaticScatterTable::~StaticScatterTable()
{
    if (pTable)
    {
        ScatterTableEntry* entry = pTable;
        for (uint32_t count = uiSize; count; )
        {
            --count;
            if (entry->next)
            {
                BSTScatterTableKernel_NoOpFunctor_BSTFreeListElem(entry->key, entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        uiSize = 0;
        uiFree = 0;
        pTable = 0;
        uiLastFree = 0;
    }
    else
    {
        uiSize = 0;
        uiFree = 0;
        uiLastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BSTFreeListElem

// @f4 0x140de4580
namespace ns_BSTScatterTableDefaultKVStorage_dtor_BSResponse {
// An object holding a counted pointer at +0x8.  src: reasoned name
struct Holder {
    char unknown000[0x8];
    RefObject* object;

    void BSTScatterTableDefaultKVStorage_dtor_BSResponse();
};

void BSFixedString_dtor(Holder* holder);

// Drops the held reference, then finishes the teardown.
void Holder::BSTScatterTableDefaultKVStorage_dtor_BSResponse()
{
    if (RefObject* held = object) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    BSFixedString_dtor(this);
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_BSResponse

// @f4 0x140de4600
namespace ns_BSTSmallArray_SpellItem_1_dtor {
// An array that keeps a few items inline: the top bit of the first word says which storage is live.  src: modding community (BSTSmallArray)
struct SmallArray {
    uint32_t capacity;
    uint32_t unknown004;
    union {
        void* heap;
        char local[8];
    } storage;
    BSTArrayBase base;

    void BSTSmallArray_SpellItem_1_dtor();
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallArray* array);
// The count's destructor.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);

// Frees the storage if there is any, empties the array and destroys the count.
void SmallArray::BSTSmallArray_SpellItem_1_dtor()
{
    void* data = (capacity & 0x80000000) ? storage.local : storage.heap;
    if (data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTSmallArray_SpellItem_1_dtor

// @f4 0x140de46a0  bssystem/BSTSmartPointer.h:165
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTSmartPointer_dtor_IMovementPlayIdleResult(char* self)
{
    char* value1 = *reinterpret_cast<char**>(self);
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(value1);
        uint32_t result3 = (*reinterpret_cast<uint32_t (***)(char*)>(value1))[3](value1);
        if (result3 == 0) {
            char* value4 = *reinterpret_cast<char**>(value1);
            (*reinterpret_cast<void (***)(char*, uint32_t)>(value1))[0](value1, 1);
        }
        return;
    }
}

// @f4 0x140de4720
namespace ns_BSTTuple_dtor_BSPathingSolution {

struct BSPathingSolution
{
    long uiRefCount;
};

struct Reference
{
    uint8_t unknown000[8];
    BSPathingSolution* object;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

extern "C" long _InterlockedDecrement(long* addend);

void BSPathingSolution_dtor(BSPathingSolution* object);
void MemoryManager_UpdateInitState(MemoryManager* pool, int* state);
void MemoryManager_Deallocate(MemoryManager* pool, void* object, int flags);

void BSTTuple_dtor_BSPathingSolution(Reference* reference)
{
    BSPathingSolution* object = reference->object;
    if (object != NULL)
    {
        if (_InterlockedDecrement(&object->uiRefCount) == 0)
        {
            BSPathingSolution_dtor(object);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
        }
    }
}
}   // namespace ns_BSTTuple_dtor_BSPathingSolution

// @f4 0x140de4780
namespace ns_BSTTuple_dtor_IMovementPlayIdleResult {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTTuple_dtor_IMovementPlayIdleResult(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x8));
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(value1);
        uint32_t result3 = (*reinterpret_cast<uint32_t (***)(char*)>(value1))[3](value1);
        if (result3 == 0) {
            char* value4 = *reinterpret_cast<char**>(value1);
            (*reinterpret_cast<void (***)(char*, uint32_t)>(value1))[0](value1, 1);
        }
        return;
    }
}
}   // namespace ns_BSTTuple_dtor_IMovementPlayIdleResult

// @f4 0x140de47e0
namespace ns_CombatQueuedEventT_CombatAnimationEvent_dtor {
void BSFixedString_dtor(char*);
extern char CombatQueuedEvent_vftable[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void CombatQueuedEventT_CombatAnimationEvent_dtor(char* self)
{
    BSFixedString_dtor((self + 0x18));
    BSFixedString_dtor((self + 0x10));
    *reinterpret_cast<char**>(self) = CombatQueuedEvent_vftable;
}
}   // namespace ns_CombatQueuedEventT_CombatAnimationEvent_dtor

// @f4 0x140de4960
namespace ns_ActorUtils_ArmorRatingVisitor_dtor {
extern "C" void BSScrapArrayAllocator_Deallocate(void* sub);
extern "C" void BSTArrayBase_dtor(void* field);

// src: reasoned name
struct Sub
{
    uint8_t  m_auGap00[8];
    void*    m_pField8;    // 0x08
    uint8_t  m_auGap10[8];
    uint32_t m_uField18;   // 0x18
};

// src: reasoned name
struct ArmorRatingVisitor
{
    uint8_t m_auGap00[0x20];
    Sub     FoundArmorA;  // 0x20
};

// src: reasoned name
void ActorUtils_ArmorRatingVisitor_dtor(ArmorRatingVisitor* self)
{
    Sub* sub = &self->FoundArmorA;
    if (sub->m_pField8)
    {
        BSScrapArrayAllocator_Deallocate(sub);
        sub->m_uField18 = 0;
    }
    BSTArrayBase_dtor(&sub->m_uField18);
}
}   // namespace ns_ActorUtils_ArmorRatingVisitor_dtor

// @f4 0x140de49a0
namespace ns_CombatAnimationEvent_dtor {


void BSFixedString_dtor(BSFixedString* slot);

// Releases both held references, the second one in tail position.
void CombatAnimationEvent_dtor(CombatAnimationEvent* self)
{
    BSFixedString_dtor(&self->Payload);
    return BSFixedString_dtor(&self->Event);
}
}   // namespace ns_CombatAnimationEvent_dtor

// @f4 0x140de4a50
namespace ns_CombatPathStartedEvent_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void BSPathingSolution_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void CombatPathStartedEvent_dtor(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x8));
    if (value1 != 0) {
        long interlockedDecrement = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (interlockedDecrement == 0) {
            BSPathingSolution_dtor(value1);
            int value4 = MemoryManager_Instance_uiinitFence;
            if (value4 != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace ns_CombatPathStartedEvent_dtor

// @f4 0x140de4ae0
namespace ns_DefaultMessageMap_dtor {
void BSTScatterTableBase_dtor_BSTFreeListElem(char*);
extern char BSTFreeList_vftable_ActorMovementMessageMap[];
extern char* BSTSingletonSDMBase_pinstanceS_DefaultMessageMap;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void DefaultMessageMap_dtor(char* self)
{
    BSTSingletonSDMBase_pinstanceS_DefaultMessageMap = 0;
    BSTScatterTableBase_dtor_BSTFreeListElem((self + 0x220));
    *reinterpret_cast<char**>(self) = BSTFreeList_vftable_ActorMovementMessageMap;
}
}   // namespace ns_DefaultMessageMap_dtor

// @f4 0x140de4b20
namespace ns_EquipActorOutfitItemsFunctor_dtor {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void BSTArrayBase_dtor(BSTArrayBase* apThis);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apThis);

void EquipActorOutfitItemsFunctor_dtor(char* apThis)
{
	Array* pArray = reinterpret_cast<Array*>(apThis + 8);
	if (pArray->kAlloc.data)
	{
		pArray->kAlloc.Deallocate();
		pArray->kBase.size = 0;
	}
	BSTArrayBase_dtor(&pArray->kBase);
	BSTArrayHeapAllocator_dtor(&pArray->kAlloc);
}
}   // namespace ns_EquipActorOutfitItemsFunctor_dtor

// @f4 0x140de4b60
namespace ns_FindActorsToRespondToCrimeinHighListVisitor_dtor {
class NiRefObject
{
public:
    virtual void unknown000();
    virtual void DeleteThis();

    long m_uiRefCount;
};

struct CountedHolder
{
    uint8_t unknown000[0x20];
    NiRefObject counted;
};

struct FindActorsToRespondToCrimeinHighListVisitor
{
    uint8_t unknown000[8];
    CountedHolder* second;
    CountedHolder* first;
};

static inline void DecRefCount(NiRefObject* counted)
{
    if ((_InterlockedDecrement(&counted->m_uiRefCount) & 0x3ff) == 0)
        counted->DeleteThis();
}

void FindActorsToRespondToCrimeinHighListVisitor_dtor(FindActorsToRespondToCrimeinHighListVisitor* object)
{
    CountedHolder* first = object->first;
    if (first != NULL)
        DecRefCount(&first->counted);
    CountedHolder* second = object->second;
    if (second != NULL)
        DecRefCount(&second->counted);
}
}   // namespace ns_FindActorsToRespondToCrimeinHighListVisitor_dtor

// @f4 0x140de4c10
namespace ns_MovementHandlerOutputDataLargeDelta_dtor {
extern void BSFixedString_dtor(void* elem);
extern void BSTArrayBase_dtor(void* base);
extern void BSTArrayHeapAllocator_dtor(void* alloc);

void MovementHandlerOutputDataLargeDelta_dtor(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                BSFixedString_dtor(data);
                data += 0x8;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_MovementHandlerOutputDataLargeDelta_dtor

// @f4 0x140de4df0  bshavok/bhkCharProxyController.h:69
namespace ns_bhkCharProxyController_operator_new {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* bhkCharProxyController_operator_new(size_t blocksize)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, blocksize, 16, true);
}
}   // namespace ns_bhkCharProxyController_operator_new

// @f4 0x140de4e40  bshavok/bhkCharRigidBodyController.h:69
namespace ns_bhkCharRigidBodyController_operator_new {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* bhkCharRigidBodyController_operator_new(size_t blocksize)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, blocksize, 16, true);
}
}   // namespace ns_bhkCharRigidBodyController_operator_new

// @f4 0x140de4e90  bshavok/bhkRagdollPenetrationUtil.h:56
namespace ns_bhkRagdollPenetrationUtil_operator_new {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* bhkRagdollPenetrationUtil_operator_new(size_t blocksize)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, blocksize, 16, true);
}
}   // namespace ns_bhkRagdollPenetrationUtil_operator_new

// @f4 0x140de4ef0  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_BSResponse_Actor {
class RefCounted
{
public:
    virtual void* Destroy(uint32_t flags);
    uint32_t refCount;              // 0x08
};

struct SmartPtr_BSTSmartPointer_operator_assign_BSResponse_Actor
{
    SmartPtr_BSTSmartPointer_operator_assign_BSResponse_Actor* BSTSmartPointer_operator_assign_BSResponse_Actor(SmartPtr_BSTSmartPointer_operator_assign_BSResponse_Actor* other);

    RefCounted* object;
};

SmartPtr_BSTSmartPointer_operator_assign_BSResponse_Actor* SmartPtr_BSTSmartPointer_operator_assign_BSResponse_Actor::BSTSmartPointer_operator_assign_BSResponse_Actor(SmartPtr_BSTSmartPointer_operator_assign_BSResponse_Actor* aRhs)
{
    RefCounted* newObj = aRhs->object;
    RefCounted* old = object;
    if (newObj != old)
    {
        if (newObj)
            _InterlockedIncrement((long*)&newObj->refCount);
        object = newObj;
        if (old && _InterlockedDecrement((long*)&old->refCount) == 0)
            old->Destroy(1);
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSResponse_Actor

// @f4 0x140de4f30  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_IHandlerFunctor_Actor {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer {
    RefCounted* object;

    SmartPointer* BSTSmartPointer_operator_assign_IHandlerFunctor_Actor(const SmartPointer& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer* SmartPointer::BSTSmartPointer_operator_assign_IHandlerFunctor_Actor(const SmartPointer& aRhs)
{
    RefCounted* newObject = aRhs.object;
    RefCounted* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->refCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_IHandlerFunctor_Actor

// @f4 0x140de4f70  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_IMovementParameters_Actor {
// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* BSTSmartPointer_operator_assign_IMovementParameters_Actor(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_operator_assign_IMovementParameters_Actor(RefObject* apRhs)
{
    RefObject* old = object;
    if (apRhs != old) {
        if (apRhs)
            _InterlockedIncrement(&apRhs->refCount);
        object = apRhs;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_IMovementParameters_Actor

// @f4 0x140de4fb0  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_MovementControllerNPC {
// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* BSTSmartPointer_operator_assign_MovementControllerNPC(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_operator_assign_MovementControllerNPC(RefObject* apRhs)
{
    RefObject* old = object;
    if (apRhs != old) {
        if (apRhs)
            _InterlockedIncrement(&apRhs->refCount);
        object = apRhs;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_MovementControllerNPC

// @f4 0x140de4ff0  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_PathingRequestClosePoint_Actor {
// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* BSTSmartPointer_operator_assign_PathingRequestClosePoint_Actor(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_operator_assign_PathingRequestClosePoint_Actor(RefObject* apRhs)
{
    RefObject* old = object;
    if (apRhs != old) {
        if (apRhs)
            _InterlockedIncrement(&apRhs->refCount);
        object = apRhs;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_PathingRequestClosePoint_Actor

// @f4 0x140de5030  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_bhkRagdollPenetrationUtil_Actor {
// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* BSTSmartPointer_operator_assign_bhkRagdollPenetrationUtil_Actor(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_operator_assign_bhkRagdollPenetrationUtil_Actor(RefObject* apRhs)
{
    RefObject* old = object;
    if (apRhs != old) {
        if (apRhs)
            _InterlockedIncrement(&apRhs->refCount);
        object = apRhs;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_bhkRagdollPenetrationUtil_Actor

// @f4 0x140de5070  gamebryo/corelibs/nimain/nismartpointer.h:155
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_BSShaderTextureSet_operator_assign_Actor(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}

// @f4 0x140de5890  game/ai/movement/movementmessagemap.h:118
namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_operator_call_CombatPathMovementMessage {
struct Obj {
    char m_pad_0[0x8];
    void (*m_fn)(unsigned __int64, void*);
    int m_off;
};

void ActorMovementMessageMap_MessageHandlerWrapper_operator_call_CombatPathMovementMessage(Obj* self, unsigned __int64 arActor, void* arMessage) { self->m_fn(self->m_off + arActor, arMessage); }
}   // namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_operator_call_CombatPathMovementMessage

// @f4 0x140de58b0  game/ai/movement/movementmessagemap.h:118
namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_operator_call_MovementMessageActivateDoor {
struct Obj {
    char m_pad_0[0x8];
    void (*m_fn)(unsigned __int64, void*);
    int m_off;
};

void ActorMovementMessageMap_MessageHandlerWrapper_operator_call_MovementMessageActivateDoor(Obj* self, unsigned __int64 arActor, void* arMessage) { self->m_fn(self->m_off + arActor, arMessage); }
}   // namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_operator_call_MovementMessageActivateDoor

// @f4 0x140de58d0  game/ai/movement/movementmessagemap.h:118
namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_operator_call_MovementMessageActorCollision {
struct Obj {
    char m_pad_0[0x8];
    void (*m_fn)(unsigned __int64, void*);
    int m_off;
};

void ActorMovementMessageMap_MessageHandlerWrapper_operator_call_MovementMessageActorCollision(Obj* self, unsigned __int64 arActor, void* arMessage) { self->m_fn(self->m_off + arActor, arMessage); }
}   // namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_operator_call_MovementMessageActorCollision

// @f4 0x140de58f0  game/ai/movement/movementmessagemap.h:118
namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_operator_call_MovementMessageApproachingDoor {
struct Obj {
    char m_pad_0[0x8];
    void (*m_fn)(unsigned __int64, void*);
    int m_off;
};

void ActorMovementMessageMap_MessageHandlerWrapper_operator_call_MovementMessageApproachingDoor(Obj* self, unsigned __int64 arActor, void* arMessage) { self->m_fn(self->m_off + arActor, arMessage); }
}   // namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_operator_call_MovementMessageApproachingDoor

// @f4 0x140de5910  game/ai/movement/movementmessagemap.h:118
namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_operator_call_MovementMessageBlocked {
struct Obj {
    char m_pad_0[0x8];
    void (*m_fn)(unsigned __int64, void*);
    int m_off;
};

void ActorMovementMessageMap_MessageHandlerWrapper_operator_call_MovementMessageBlocked(Obj* self, unsigned __int64 arActor, void* arMessage) { self->m_fn(self->m_off + arActor, arMessage); }
}   // namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_operator_call_MovementMessageBlocked

// @f4 0x140de5930  game/ai/movement/movementmessagemap.h:118
namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_operator_call_MovementMessageFreezeDirection {
struct Obj {
    char m_pad_0[0x8];
    void (*m_fn)(unsigned __int64, void*);
    int m_off;
};

void ActorMovementMessageMap_MessageHandlerWrapper_operator_call_MovementMessageFreezeDirection(Obj* self, unsigned __int64 arActor, void* arMessage) { self->m_fn(self->m_off + arActor, arMessage); }
}   // namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_operator_call_MovementMessageFreezeDirection

// @f4 0x140de5950  game/ai/movement/movementmessagemap.h:118
namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_operator_call_MovementMessageJump {
struct Obj {
    char m_pad_0[0x8];
    void (*m_fn)(unsigned __int64, void*);
    int m_off;
};

void ActorMovementMessageMap_MessageHandlerWrapper_operator_call_MovementMessageJump(Obj* self, unsigned __int64 arActor, void* arMessage) { self->m_fn(self->m_off + arActor, arMessage); }
}   // namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_operator_call_MovementMessageJump

// @f4 0x140de5970  game/ai/movement/movementmessagemap.h:118
namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_operator_call_MovementMessageNewPath {
struct Obj {
    char m_pad_0[0x8];
    void (*m_fn)(unsigned __int64, void*);
    int m_off;
};

void ActorMovementMessageMap_MessageHandlerWrapper_operator_call_MovementMessageNewPath(Obj* self, unsigned __int64 arActor, void* arMessage) { self->m_fn(self->m_off + arActor, arMessage); }
}   // namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_operator_call_MovementMessageNewPath

// @f4 0x140de5990  game/ai/movement/movementmessagemap.h:118
namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_operator_call_MovementMessagePathComplete {
struct Obj {
    char m_pad_0[0x8];
    void (*m_fn)(unsigned __int64, void*);
    int m_off;
};

void ActorMovementMessageMap_MessageHandlerWrapper_operator_call_MovementMessagePathComplete(Obj* self, unsigned __int64 arActor, void* arMessage) { self->m_fn(self->m_off + arActor, arMessage); }
}   // namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_operator_call_MovementMessagePathComplete

// @f4 0x140de59b0  game/ai/movement/movementmessagemap.h:118
namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_operator_call_MovementMessagePathFailed {
class MovementMessagePathFailed;
class Actor;

template <int N>
struct ActorMovementMessageMap
{
    template <class Msg>
    struct MessageHandlerWrapper
    {
        virtual ~MessageHandlerWrapper() {}
        virtual void ActorMovementMessageMap_MessageHandlerWrapper_operator_call_MovementMessagePathFailed(Actor* target, void* msg);

        void (Actor::*handler)(void*);
    };
};

class MovementBaseA { public: virtual void a0(); };
class MovementBaseB { public: virtual void b0(); };
class Actor : public MovementBaseA, public MovementBaseB
{
public:
    virtual void v0();
};

template <int N>
template <class Msg>
void ActorMovementMessageMap<N>::MessageHandlerWrapper<Msg>::ActorMovementMessageMap_MessageHandlerWrapper_operator_call_MovementMessagePathFailed(Actor* arActor, void* arMessage)
{
    (arActor->*handler)(arMessage);
}

template struct ActorMovementMessageMap<16>::MessageHandlerWrapper<MovementMessagePathFailed>;
}   // namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_operator_call_MovementMessagePathFailed

// @f4 0x140de59d0  game/ai/movement/movementmessagemap.h:118
namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_operator_call_MovementMessagePlayIdle {
struct Obj {
    char m_pad_0[0x8];
    void (*m_fn)(unsigned __int64, void*);
    int m_off;
};

void ActorMovementMessageMap_MessageHandlerWrapper_operator_call_MovementMessagePlayIdle(Obj* self, unsigned __int64 arActor, void* arMessage) { self->m_fn(self->m_off + arActor, arMessage); }
}   // namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_operator_call_MovementMessagePlayIdle

// @f4 0x140de59f0  game/ai/movement/movementmessagemap.h:118
namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_operator_call_MovementMessageSetStaticPath {
struct Obj {
    char m_pad_0[0x8];
    void (*m_fn)(unsigned __int64, void*);
    int m_off;
};

void ActorMovementMessageMap_MessageHandlerWrapper_operator_call_MovementMessageSetStaticPath(Obj* self, unsigned __int64 arActor, void* arMessage) { self->m_fn(self->m_off + arActor, arMessage); }
}   // namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_operator_call_MovementMessageSetStaticPath

// @f4 0x140de5a10  game/ai/movement/movementmessagemap.h:118
namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_operator_call_MovementMessageUpdateRequestImmediate {
struct Obj {
    char m_pad_0[0x8];
    void (*m_fn)(unsigned __int64, void*);
    int m_off;
};

void ActorMovementMessageMap_MessageHandlerWrapper_operator_call_MovementMessageUpdateRequestImmediate(Obj* self, unsigned __int64 arActor, void* arMessage) { self->m_fn(self->m_off + arActor, arMessage); }
}   // namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_operator_call_MovementMessageUpdateRequestImmediate

// @f4 0x140de5a30  game/ai/movement/movementmessagemap.h:118
namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_operator_call_MovementMessageWarpToLocation {
struct Obj {
    char m_pad_0[0x8];
    void (*m_fn)(unsigned __int64, void*);
    int m_off;
};

void ActorMovementMessageMap_MessageHandlerWrapper_operator_call_MovementMessageWarpToLocation(Obj* self, unsigned __int64 arActor, void* arMessage) { self->m_fn(self->m_off + arActor, arMessage); }
}   // namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_operator_call_MovementMessageWarpToLocation

// @f4 0x140de5a50  game/ai/movement/movementmessagemap.h:118
namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_operator_call_MovementMessageWarpToMultiple {
// A bound callback: a function and the offset of the object it is called on, from a base address.
struct OffsetCallback
{
	void* m_unk00;
	void (*m_function)(void* a_object, void* a_argument);
	int32_t m_offset;

	void ActorMovementMessageMap_MessageHandlerWrapper_operator_call_MovementMessageWarpToMultiple(char* a_base, void* a_argument);
};

// Calls the function on the object at the stored offset from the base.
void OffsetCallback::ActorMovementMessageMap_MessageHandlerWrapper_operator_call_MovementMessageWarpToMultiple(char* arActor, void* arMessage)
{
	m_function(arActor + m_offset, arMessage);
}
}   // namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_operator_call_MovementMessageWarpToMultiple

// @f4 0x140de5a70  shared/animation/animationsystemutils_visitor.h:28
struct UnkTyped
{
    void* type;  // 00
};

struct UnkOwner
{
    void* handler;  // 00
};

extern void* BShkbAnimationGraph_GraphTypeName;

UnkTyped* BShkbAnimationGraph_GetGraphTypeImpl(void* object);
int AnimationSystemUtils_GetAnimCharacterFunctor_operator_call(void* handler, void* object, UnkTyped* typed);
int AnimationSystemUtils_VisithkbGraphFunctor_operator_call_GetAnimCharacterFunctor(UnkOwner* owner, void** object)
{
    int result = 1;
    if (*object)
    {
        UnkTyped* typed = BShkbAnimationGraph_GetGraphTypeImpl(*object);
        if (typed->type == BShkbAnimationGraph_GraphTypeName)
        {
            result = AnimationSystemUtils_GetAnimCharacterFunctor_operator_call(owner->handler, *object, typed);
        }
    }
    return result;
}

// @f4 0x140de5ad0  game/ai/Actor.cpp:1438
namespace ns_AddPackagesToListFunc_operator_call {
struct Container
{
    uint8_t unknown000[8];
    void* unknown008;
};

void AddUnique_TESPackage_BSScrapArrayAllocator(void* object, void** value);

int AddPackagesToListFunc_operator_call(Container* object, void* apPack)
{
    if (apPack != nullptr)
    {
        AddUnique_TESPackage_BSScrapArrayAllocator(object->unknown008, &apPack);
    }
    return BSContainer::Continue;
}
}   // namespace ns_AddPackagesToListFunc_operator_call

// @f4 0x140de5b00  game/ai/Actor.cpp:1466
namespace ns_AliasAddPackagesToListFunc_operator_call {

template<class T>
class BSTArray<T, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T* begin() const { return size == 0 ? 0 : static_cast<T*>(data); }
    T* end() const { return size == 0 ? 0 : static_cast<T*>(data) + size; }
};

template<class T, class Allocator>
uint32_t AddUnique(BSTArray<T, Allocator>& arArray, const T& arItem);

typedef BSTArray<TESPackage*, BSTArrayHeapAllocator> PackageArray;
typedef BSTArray<TESPackage*, BSScrapArrayAllocator> ScrapPackages;
template<class K, class V> struct BSTScatterTableDefaultKVStorage
{
    K Key;
    V Value;
};
template<class Key, class Value, template<class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};
typedef BSTScatterTableEntry<const BGSRefAlias*, PackageArray*, BSTScatterTableDefaultKVStorage> AliasEntry;

extern AliasEntry* BGSRefAlias_AllPackageArraysMap_pTable;
extern uint32_t BGSRefAlias_AllPackageArraysMap_uiSize;
extern AliasEntry* BGSRefAlias_AllPackageArraysMap_pTerminator;
PackageArray* BGSRefAlias_QAliasPackageArray(const BGSRefAlias* apAlias);

// Lookup in the alias-to-package table.
inline AliasEntry* FindEntry(const BGSRefAlias* alias)
{
    AliasEntry* found = 0;
    if (BGSRefAlias_AllPackageArraysMap_pTable) {
        uint32_t hash = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(alias) >> 3);
        AliasEntry* entry = &BGSRefAlias_AllPackageArraysMap_pTable[static_cast<size_t>(hash) & (BGSRefAlias_AllPackageArraysMap_uiSize - 1)];
        if (entry && entry->pNext) {
            do {
                if (entry->Key == alias) {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry && entry != BGSRefAlias_AllPackageArraysMap_pTerminator);
        }
    }
    return found;
}

namespace BSContainer { enum ForEachResult { kStop, kContinue }; }

namespace {
class AliasAddPackagesToListFunc
{
public:
    virtual ~AliasAddPackagesToListFunc();
    virtual BSContainer::ForEachResult operator()(const BGSRefAlias& arRefAlias);
    // Field names inferred from use.
    ScrapPackages& destination;
    TESPackage* wanted;
    bool found;
};

// src: PC_PDB_2019 0x140de5b00
BSContainer::ForEachResult AliasAddPackagesToListFunc::operator()(const BGSRefAlias& arRefAlias)
{
    const BGSRefAlias* alias = &arRefAlias;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    AliasEntry* entry = FindEntry(alias);
    PackageArray* array = entry ? entry->Value : 0;
    if (array) {
        PackageArray& packages = *array;
        TESPackage* requested = wanted;
        uint32_t index = UINT32_MAX;
        for (uint32_t i = 0; i < packages.size && index == UINT32_MAX; ++i) {
            if (static_cast<TESPackage**>(packages.data)[i] == requested)
                index = i;
        }
        if (index != UINT32_MAX) {
            found = true;
            ScrapPackages& output = destination;
            PackageArray& source = *BGSRefAlias_QAliasPackageArray(alias);
            for (TESPackage* package : source) {
                if (package)
                    AddUnique(output, package);
            }
            result = BSContainer::kStop;
        }
    }
    return result;
}
}
}   // namespace ns_AliasAddPackagesToListFunc_operator_call

// @f4 0x140de5c60  game/ai/Actor.cpp:14519
namespace ns_CalcEquippedWeightFunctor_operator_call {
namespace BSContainer
{
	enum ForEachResult
	{
		kStop = 0,
		kContinue = 1
	};
}

class TBO_InstanceData
{
public:
	virtual ~TBO_InstanceData();

	void DecRefCount()
	{
		if (!_InterlockedDecrement(&refCount))
		{
			delete this;
		}
	}

	volatile long refCount;
};

class TESBoundObject : public TESForm
{
};


template <class T>
class BSTSmartPointer
{
public:
	~BSTSmartPointer()
	{
		T* pObj = pObject;
		if (pObj && _InterlockedDecrement(&pObj->refCount) == 0)
		{
			delete pObj;
		}
	}

	T* pObject;
};

class BGSObjectInstance
{
public:
	BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData) throw();

	TESForm* pObject;
	BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

class BGSInventoryItem
{
public:
	TBO_InstanceData* GetInstanceData(unsigned auiStackIndex) const throw();
	unsigned GetEquippedCount() const throw();

	TESBoundObject* pObject;
	void* spStackData;
};

class TESWeightForm
{
public:
	static float GetFormWeight(const TESForm* apForm, const TBO_InstanceData* apInstanceData) throw();
};

class BGSEntryPoint
{
public:
	enum ENTRY_POINT
	{
		ENTRY_POINT_MOD_ARMOR_WEIGHT = 0x20
	};

	static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor* apPerkOwner, ...) throw();
};

enum FormType
{
	FORM_TYPE_ARMO = 0x1D,
	FORM_TYPE_WEAP = 0x2B,
	FORM_TYPE_AMMO = 0x2C
};

class CalcEquippedWeightFunctor
{
public:
	BSContainer::ForEachResult operator()(const BGSInventoryItem& arEquippedItem);

	Actor* pOwner;
	float fTotal;
};

// src: PC_PDB_2019 0x140de5c60
BSContainer::ForEachResult CalcEquippedWeightFunctor::operator()(const BGSInventoryItem& arEquippedItem)
{
	const TESBoundObject* pItemObject = arEquippedItem.pObject;
	float fweight = TESWeightForm::GetFormWeight(pItemObject, arEquippedItem.GetInstanceData(0));
	TESBoundObject* pObject = arEquippedItem.pObject;
	unsigned count = 1;
	switch (pObject->cFormType)
	{
	case FORM_TYPE_ARMO:
		{
			BGSObjectInstance instance(pObject, arEquippedItem.GetInstanceData(0));
			BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::ENTRY_POINT_MOD_ARMOR_WEIGHT, pOwner, &instance, &fweight);
		}
		break;
	case FORM_TYPE_WEAP:
		count = arEquippedItem.GetEquippedCount();
		break;
	case FORM_TYPE_AMMO:
		count = 0;
		break;
	}
	fTotal += (float)count * fweight;
	return BSContainer::kContinue;
}
}   // namespace ns_CalcEquippedWeightFunctor_operator_call

// @f4 0x140de5d50  game/ai/Actor.cpp:26194
namespace ns_CalculateFactionFightReactionFunctor_operator_call {
struct Context;
struct Arg;


void ActorKnowledge_CalculateFightReaction(ActorKnowledge* object);

// Handles objects of kind 4; always continues.
int CalculateFactionFightReactionFunctor_operator_call(Context* context, Arg* arg, ActorKnowledge** arspKnowledge)
{
    ActorKnowledge* object = *arspKnowledge;
    if (object->eFactionFightReaction == FIGHT_REACTION_COUNT)
        ActorKnowledge_CalculateFightReaction(object);
    return BSContainer::Continue;
}
}   // namespace ns_CalculateFactionFightReactionFunctor_operator_call

// @f4 0x140de5d70  game/ai/Actor.cpp:23575
namespace ns_ClearActorCachedFightReactionFunctor_operator_call {

struct ActorKnowledge {
    uint8_t pad00[0x18];
    uint32_t eFactionFightReaction;              // 0x18
    uint32_t fShouldAttackTargetTimeStamp;              // 0x1c
};

struct Manager;

struct Actor {
    uint8_t pad00[0x20];
    RefCounted refObj;
    uint8_t pad30[0x300 - 0x30];
    Manager* pCurrentProcess; // 0x300
};

struct SmartRef {
    Actor* ptr;
};

struct Handle {
    uint32_t handle;
};

extern "C" void __fastcall BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(Handle* handle, SmartRef* out);
ActorKnowledge* AIProcess_GetActorKnowledge(Manager* manager, uint64_t key);
void AIProcess_ForceDetectionUpdate(Manager* manager);
extern const float real_ff7fffff;

union FloatBits {
    float f;
    uint32_t u;
};

struct Source {
    uint64_t key;               // 0x00

    bool ClearActorCachedFightReactionFunctor_operator_call(Handle* handle);
};

bool Source::ClearActorCachedFightReactionFunctor_operator_call(Handle* ahActor)
{
    SmartRef spactor;
    spactor.ptr = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ahActor, &spactor);
    Actor* form = spactor.ptr;
    if (form) {
        if (form->pCurrentProcess) {
            ActorKnowledge* entry = AIProcess_GetActorKnowledge(form->pCurrentProcess, key);
            if (entry) {
                FloatBits v;
                v.f = real_ff7fffff;
                entry->eFactionFightReaction = FIGHT_REACTION_COUNT;
                entry->fShouldAttackTargetTimeStamp = v.u;
                AIProcess_ForceDetectionUpdate(form->pCurrentProcess);
            }
        }
        RefCounted* rc = &form->refObj;
        if ((_InterlockedExchangeAdd(&rc->refCount, -1) - 1 & 0x3ff) == 0) {
            typedef void (__fastcall *Fn)(void*);
            (*(Fn**)rc)[1](rc);
        }
    }
    return true;
}
}   // namespace ns_ClearActorCachedFightReactionFunctor_operator_call

// @f4 0x140de5e40  game/ai/Actor.cpp:30830
namespace ns_ClearMagicNodeVisitor_operator_call {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool ClearMagicNodeVisitor_operator_call(char* arg0, char* apCaster)
{
    if (apCaster != 0) {
        char* value1 = *reinterpret_cast<char**>(apCaster);
        (*reinterpret_cast<void (***)(char*)>(apCaster))[16](apCaster);
    }
    return true;
}
}   // namespace ns_ClearMagicNodeVisitor_operator_call

// @f4 0x140de5e60  game/ai/Actor.cpp:1973
namespace ns_DeathItemAdder_operator_call {
struct Object;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned char u10;
};

unsigned __int64 BGSRefAlias_GetDeathItem(unsigned __int64);
unsigned char AddLevItemToActor(unsigned __int64, unsigned __int64);

unsigned int DeathItemAdder_operator_call(Object* apThis, unsigned __int64 arRefAlias)
{
	unsigned __int64 deathItem = BGSRefAlias_GetDeathItem(arRefAlias);
	unsigned __int64 v0 = deathItem;
	unsigned char r1 = AddLevItemToActor(v0, apThis->u8);
	apThis->u10 = apThis->u10 | (unsigned char)r1;
	return BSContainer::Continue;
}
}   // namespace ns_DeathItemAdder_operator_call

// @f4 0x140de5e90  game/ai/Actor.cpp:37730
namespace ns_EnsureAliasCanBePickpocketedFunc_operator_call {
struct Source { char unknown000[0x1c]; uint32_t flags; };
struct Result { char unknown000[8]; bool enabled; };

// Enabled unless bit 21 is set; returns the result.
int EnsureAliasCanBePickpocketedFunc_operator_call(Result* out, const Source* arRefAlias) { out->enabled = !((arRefAlias->flags >> 21) & 1); return out->enabled ? 1 : 0; }
}   // namespace ns_EnsureAliasCanBePickpocketedFunc_operator_call

// @f4 0x140de5eb0  game/ai/Actor.cpp:10051
namespace ns_EquipActorOutfitItemsFunctor_operator_call_BSTTuple {
// Forward declarations

// BSTTuple<TESBoundObject*, SecondData> // src: PDB 1.10.155
struct BSTTuple_TESBoundObject_SecondData
{
	TESBoundObject* First;
	union SecondData
	{
		void* pExtra;
		unsigned int uiStackID;
	} Second;
};

// TBO_InstanceData (minimal) // src: PDB 1.10.155
struct TBO_InstanceData
{
	void** __vftable;
	long refCount; // +0x08, BSIntrusiveRefCounted
};

// HandleOutfitItemsFunctor (base) // src: PDB 1.10.155
// Disassembly: [rbx+0x30] = rInventoryOwner pointer, [rbx+0x40] = bQueueItem byte
struct HandleOutfitItemsFunctor
{
	void* __vftable; // +0x00
	char pad8[0x28]; // OutfitObjectCollectionA
	TESObjectREFR* rInventoryOwner; // +0x30
	char pad38[0x8]; // uiStackIndex + uiOutfitID
};

// EquipActorOutfitItemsFunctor // src: PDB 1.10.155
struct EquipActorOutfitItemsFunctor : HandleOutfitItemsFunctor
{
	bool bQueueItem; // +0x40
};

// Extern declarations for callees
void BGSObjectInstance_ctor_TESForm(BGSObjectInstance* instance, TESBoundObject* object, void* extraData); // BGSObjectInstance ctor
void ActorEquipManager_EquipObject( // ActorEquipManager::EquipObject
	void* pActorEquipManager,
	Actor* pInventoryOwner,
	BGSObjectInstance* pObject,
	unsigned int uiStackID,
	unsigned int count,
	void* a6,
	bool bQueueItem,
	bool a8,
	bool a9,
	bool a10,
	bool a11);

extern void* BSTSingletonSDMBase_pinstanceS_ActorEquipManager; // ActorEquipManager singleton pointer

// EquipActorOutfitItemsFunctor::operator() // src: PDB 1.10.155
__int64 __fastcall EquipActorOutfitItemsFunctor_operator_call_BSTTuple(
	EquipActorOutfitItemsFunctor* const thisPtr,
	const BSTTuple_TESBoundObject_SecondData* arTuple)
{
	BGSObjectInstance arObject;
	Actor* pInventoryOwner;

	BGSObjectInstance_ctor_TESForm(&arObject, arTuple->First, nullptr);
	pInventoryOwner = nullptr;
	if (thisPtr->rInventoryOwner->cFormType == 65)
		pInventoryOwner = (Actor*)thisPtr->rInventoryOwner;

	ActorEquipManager_EquipObject(
		BSTSingletonSDMBase_pinstanceS_ActorEquipManager,
		pInventoryOwner,
		&arObject,
		arTuple->Second.uiStackID,
		1u,
		nullptr,
		thisPtr->bQueueItem,
		false,
		false,
		false,
		false);

	TBO_InstanceData* pPtr = (TBO_InstanceData*)arObject.spInstanceData;
	if (pPtr != nullptr && _InterlockedDecrement(&pPtr->refCount) == 0)
	{
		((void(__fastcall*)(TBO_InstanceData*, __int64))pPtr->__vftable[0])(pPtr, 1);
	}
	return BSContainer::Continue;
}
}   // namespace ns_EquipActorOutfitItemsFunctor_operator_call_BSTTuple

// @f4 0x140de5f50  game/ai/Actor.cpp:10062
void TESObjectREFR_HandleOutfitItemsFunctor_operator_call();

void EquipActorOutfitItemsFunctor_operator_call_BGSInventoryItem(void)
{
    TESObjectREFR_HandleOutfitItemsFunctor_operator_call();
    return;
}

// @f4 0x140de5f60  game/ai/Actor.cpp:25005
namespace ns_FindActorsToRespondToCrimeinHighListVisitor_operator_call {
// src: PC_PDB_2019 0x140de5f60
// `anonymous namespace'::FindActorsToRespondToCrimeinHighListVisitor::operator() (Game/AI/Actor.cpp): for each
// high-process actor, an awake bystander that is not the criminal, not commanded and not otherwise excluded is told
// to detect the criminal (and the victim, when the victim is an actor) and is collected as a crime responder.

// src: PC_PDB_2019 (BSUntypedPointerHandle<21, 5>, BSPointerHandle<T>)
template <int FREE_LIST_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle {
public:
    bool operator==(const BSUntypedPointerHandle& arOther) const { return iBits == arOther.iBits; }

    uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

class Actor;

extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;   // the null handle


// src: modding community (NiPointer<T>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    // Takes over a reference the caller already holds.
    struct Adopted {
        explicit Adopted(T* apObject) : pObject(apObject) {}
        T* pObject;
    };
    NiPointer(Adopted aObject) : m_pObject(aObject.pObject) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (TESForm, reduced)
class TESForm {
public:
    virtual ~TESForm();
    virtual void DeleteThis();
    virtual void VirtualSlot002();
    virtual void VirtualSlot003();
    virtual void VirtualSlot004();
    virtual void VirtualSlot005();
    virtual void VirtualSlot006();
    virtual void VirtualSlot007();
    virtual void VirtualSlot008();
    virtual void VirtualSlot009();
    virtual void VirtualSlot010();
    virtual void VirtualSlot011();
    virtual void VirtualSlot012();
    virtual void VirtualSlot013();
    virtual void VirtualSlot014();
    virtual void VirtualSlot015();
    virtual void VirtualSlot016();
    virtual void VirtualSlot017();
    virtual void VirtualSlot018();
    virtual void VirtualSlot019();
    virtual void VirtualSlot020();
    virtual void VirtualSlot021();
    virtual void VirtualSlot022();
    virtual void VirtualSlot023();
    virtual void VirtualSlot024();
    virtual void VirtualSlot025();
    virtual void VirtualSlot026();
    virtual void VirtualSlot027();
    virtual void VirtualSlot028();
    virtual void VirtualSlot029();
    virtual void VirtualSlot030();
    virtual void VirtualSlot031();
    virtual void VirtualSlot032();
    virtual void VirtualSlot033();
    virtual void VirtualSlot034();
    virtual void VirtualSlot035();
    virtual void VirtualSlot036();
    virtual void VirtualSlot037();
    virtual void VirtualSlot038();
    virtual void VirtualSlot039();
    virtual void VirtualSlot040();
    virtual void VirtualSlot041();
    virtual void VirtualSlot042();
    virtual void VirtualSlot043();
    virtual void VirtualSlot044();
    virtual void VirtualSlot045();
    virtual void VirtualSlot046();
    virtual void VirtualSlot047();
    virtual void VirtualSlot048();
    virtual void VirtualSlot049();
    virtual void VirtualSlot050();
    virtual void VirtualSlot051();
    virtual void VirtualSlot052();
    virtual void VirtualSlot053();
    virtual void VirtualSlot054();
    virtual void VirtualSlot055();
    virtual void VirtualSlot056();
    virtual void VirtualSlot057();
    virtual void VirtualSlot058();
    virtual void VirtualSlot059();
    virtual void VirtualSlot060();
    virtual void VirtualSlot061();
    virtual void VirtualSlot062();
    virtual void VirtualSlot063();
    virtual void VirtualSlot064();
    virtual void VirtualSlot065();
    virtual void VirtualSlot066();
    virtual void VirtualSlot067();
    virtual void VirtualSlot068();
    virtual void VirtualSlot069();
    virtual void VirtualSlot070();
    virtual void VirtualSlot071();
    virtual void VirtualSlot072();
    virtual void VirtualSlot073();
    virtual void VirtualSlot074();
    virtual void VirtualSlot075();
    virtual void VirtualSlot076();
    virtual void VirtualSlot077();
    virtual void VirtualSlot078();
    virtual void VirtualSlot079();
    virtual void VirtualSlot080();
    virtual void VirtualSlot081();
    virtual void VirtualSlot082();
    virtual void VirtualSlot083();
    virtual void VirtualSlot084();
    virtual void VirtualSlot085();
    virtual void VirtualSlot086();
    virtual void VirtualSlot087();
    virtual void VirtualSlot088();
    virtual void VirtualSlot089();
    virtual void VirtualSlot090();
    virtual void VirtualSlot091();
    virtual void VirtualSlot092();
    virtual void VirtualSlot093();
    virtual void VirtualSlot094();
    virtual void VirtualSlot095();
    virtual void VirtualSlot096();
    virtual void VirtualSlot097();
    virtual void VirtualSlot098();
    virtual void VirtualSlot099();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual void VirtualSlot134();
    virtual void VirtualSlot135();
    virtual void VirtualSlot136();
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual void VirtualSlot139();
    virtual void VirtualSlot140();
    virtual void VirtualSlot141();
    virtual void VirtualSlot142();
    virtual void VirtualSlot143();
    virtual void VirtualSlot144();
    virtual void VirtualSlot145();
    virtual void VirtualSlot146();
    virtual void VirtualSlot147();
    virtual void VirtualSlot148();
    virtual void VirtualSlot149();
    virtual void VirtualSlot150();
    virtual void VirtualSlot151();
    virtual void VirtualSlot152();
    virtual void VirtualSlot153();
    virtual void VirtualSlot154();
    virtual void VirtualSlot155();
    virtual void VirtualSlot156();
    virtual void VirtualSlot157();
    virtual void VirtualSlot158();
    virtual void VirtualSlot159();
    virtual void VirtualSlot160();
    virtual void VirtualSlot161();
    virtual void VirtualSlot162();
    virtual void VirtualSlot163();
    virtual void VirtualSlot164();
    virtual void VirtualSlot165();
    virtual void VirtualSlot166();
    virtual void VirtualSlot167();
    virtual void VirtualSlot168();
    virtual void VirtualSlot169();
    virtual void VirtualSlot170();
    virtual void VirtualSlot171();
    virtual void VirtualSlot172();
    virtual void VirtualSlot173();
    virtual void VirtualSlot174();
    virtual void VirtualSlot175();
    virtual void VirtualSlot176();
    virtual void VirtualSlot177();
    virtual void VirtualSlot178();
    virtual void VirtualSlot179();
    virtual void VirtualSlot180();
    virtual void VirtualSlot181();
    virtual void VirtualSlot182();
    virtual void VirtualSlot183();
    virtual void VirtualSlot184();
    virtual void VirtualSlot185();
    virtual void VirtualSlot186();
    virtual void VirtualSlot187();
    virtual void VirtualSlot188();
    virtual void VirtualSlot189();
    virtual void VirtualSlot190();
    virtual void VirtualSlot191();
    virtual bool IsInFaction192(bool abCheck);     // slot 192 (reasoned: an exclusion test taking a flag)

    Actor* AsActor() { return cFormType == 0x41 ? (Actor*)this : 0; }
    bool IsDisabled() const { return ((uiFormFlags >> 11) & 1) != 0; }

    char unk08[0x10 - 0x08];
    uint32_t uiFormFlags;       // 10
    uint32_t uiFormID;          // 14
    uint16_t usInGameFormFlags; // 18
    uint8_t cFormType;          // 1a
};

enum DETECTION_PRIORITY {
    kDetectionPriority5 = 5
};

class AIProcess {
public:
    BSPointerHandle<Actor> GetCommandingActor() const;
};

// src: modding community (ActorState flags)
struct ActorStateFlags {
    uint32_t moveMode : 14;
    uint32_t flyState : 3;
    uint32_t lifeState : 4;
    uint32_t knockState : 4;
    uint32_t meleeAttackState : 3;
    uint32_t talkingToPlayer : 1;
    uint32_t forceRun : 1;
    uint32_t forceSneak : 1;
    uint32_t headTracking : 1;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

class Actor : public TESObjectREFR {
public:
    bool IsBeingRidden() const;
    int RequestDetectionLevel(Actor* apTarget, DETECTION_PRIORITY ePriority);

    bool GetBoolBit26() const { return ((uiBoolBits >> 26) & 1) != 0; }
    bool GetBoolBit31() const { return ((uiBoolBits >> 31) & 1) != 0; }

    char unk030[0x130 - 0x30];
    ActorStateFlags kStateFlags;    // 130
    char unk134[0x2d0 - 0x134];
    uint32_t uiBoolBits;            // 2d0
    char unk2d4[0x300 - 0x2d4];
    AIProcess* currentProcess;      // 300
};

// BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer: the out pointer receives a reference.
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const BSPointerHandle<Actor>& arHandle, Actor*& arpActor) throw();

inline NiPointer<Actor>::Adopted LookupActor(const BSPointerHandle<Actor>& arHandle)
{
    Actor* pActor = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(arHandle, pActor);
    return NiPointer<Actor>::Adopted(pActor);
}

// BSTArray<BSPointerHandle<Actor>, BSScrapArrayAllocator>::Add
struct ActorHandleScrapArray;
unsigned int BSTArray_Add_BSPointerHandle_Actor_BSUntypedPointerHandle_TESScriptFunctions_Console_2(ActorHandleScrapArray* apArray, const BSPointerHandle<Actor>& arHandle);

inline bool HasNoCommander(const AIProcess* apProcess)
{
    BSPointerHandle<Actor> hCommander = apProcess->GetCommandingActor();
    return hCommander == BSUntypedPointerHandle_21_5_hNull;
}

namespace {

struct FindActorsToRespondToCrimeinHighListVisitor {
    bool operator()(const BSPointerHandle<Actor>& hActor) throw();

    ActorHandleScrapArray* pResponders;    // 00
    Actor* pCriminal;                       // 08
    TESForm* pVictim;                       // 10
};

bool FindActorsToRespondToCrimeinHighListVisitor::operator()(const BSPointerHandle<Actor>& hActor) throw()
{
    NiPointer<Actor> spActor(LookupActor(hActor));
    Actor* pActor = spActor.m_pObject;
    if (pActor) {
        if (!pActor->IsBeingRidden() && pActor->kStateFlags.lifeState != 3 && !pActor->GetBoolBit31() &&
            pActor != pCriminal && !pActor->IsInFaction192(false) && !pActor->IsDisabled() &&
            (!pActor->currentProcess || HasNoCommander(pActor->currentProcess)) &&
            !pActor->GetBoolBit26()) {
            pActor->RequestDetectionLevel(pCriminal, kDetectionPriority5);
            if (pVictim->AsActor())
                pActor->RequestDetectionLevel(pVictim->AsActor(), kDetectionPriority5);
            BSTArray_Add_BSPointerHandle_Actor_BSUntypedPointerHandle_TESScriptFunctions_Console_2(pResponders, hActor);
        }
    }
    return true;
}

}
}   // namespace ns_FindActorsToRespondToCrimeinHighListVisitor_operator_call

// @f4 0x140de61a0  game/ai/Actor.cpp:25314
namespace ns_FindNPCActorInFactionFunctor_operator_call {
// addr: 0x140de61a0
// src: reasoned, PC_PDB_2019 0x140de61a0
// FindNPCActorInFactionFunctor::operator(), records the first NPC in the faction and stops on a unique actor in it

class TESFaction;
class TESNPC;

class TESActorBaseData {
public:
    bool TESActorBaseData_IsInFaction(const TESFaction* apFaction) const;
};

class Actor {
public:
    virtual void Pad000();
    virtual void Pad001();
    virtual void Pad002();
    virtual void Pad003();
    virtual void Pad004();
    virtual void Pad005();
    virtual void Pad006();
    virtual void Pad007();
    virtual void Pad008();
    virtual void Pad009();
    virtual void Pad00a();
    virtual void Pad00b();
    virtual void Pad00c();
    virtual void Pad00d();
    virtual void Pad00e();
    virtual void Pad00f();
    virtual void Pad010();
    virtual void Pad011();
    virtual void Pad012();
    virtual void Pad013();
    virtual void Pad014();
    virtual void Pad015();
    virtual void Pad016();
    virtual void Pad017();
    virtual void Pad018();
    virtual void Pad019();
    virtual void Pad01a();
    virtual void Pad01b();
    virtual void Pad01c();
    virtual void Pad01d();
    virtual void Pad01e();
    virtual void Pad01f();
    virtual void Pad020();
    virtual void Pad021();
    virtual void Pad022();
    virtual void Pad023();
    virtual void Pad024();
    virtual void Pad025();
    virtual void Pad026();
    virtual void Pad027();
    virtual void Pad028();
    virtual void Pad029();
    virtual void Pad02a();
    virtual void Pad02b();
    virtual void Pad02c();
    virtual void Pad02d();
    virtual void Pad02e();
    virtual void Pad02f();
    virtual void Pad030();
    virtual void Pad031();
    virtual void Pad032();
    virtual void Pad033();
    virtual void Pad034();
    virtual void Pad035();
    virtual void Pad036();
    virtual void Pad037();
    virtual void Pad038();
    virtual void Pad039();
    virtual void Pad03a();
    virtual void Pad03b();
    virtual void Pad03c();
    virtual void Pad03d();
    virtual void Pad03e();
    virtual void Pad03f();
    virtual void Pad040();
    virtual void Pad041();
    virtual void Pad042();
    virtual void Pad043();
    virtual void Pad044();
    virtual void Pad045();
    virtual void Pad046();
    virtual void Pad047();
    virtual void Pad048();
    virtual void Pad049();
    virtual void Pad04a();
    virtual void Pad04b();
    virtual void Pad04c();
    virtual void Pad04d();
    virtual void Pad04e();
    virtual void Pad04f();
    virtual void Pad050();
    virtual void Pad051();
    virtual void Pad052();
    virtual void Pad053();
    virtual void Pad054();
    virtual void Pad055();
    virtual void Pad056();
    virtual void Pad057();
    virtual void Pad058();
    virtual void Pad059();
    virtual void Pad05a();
    virtual void Pad05b();
    virtual void Pad05c();
    virtual void Pad05d();
    virtual void Pad05e();
    virtual void Pad05f();
    virtual void Pad060();
    virtual void Pad061();
    virtual void Pad062();
    virtual void Pad063();
    virtual void Pad064();
    virtual void Pad065();
    virtual void Pad066();
    virtual void Pad067();
    virtual void Pad068();
    virtual void Pad069();
    virtual void Pad06a();
    virtual void Pad06b();
    virtual void Pad06c();
    virtual void Pad06d();
    virtual void Pad06e();
    virtual void Pad06f();
    virtual void Pad070();
    virtual void Pad071();
    virtual void Pad072();
    virtual void Pad073();
    virtual void Pad074();
    virtual void Pad075();
    virtual void Pad076();
    virtual void Pad077();
    virtual void Pad078();
    virtual void Pad079();
    virtual void Pad07a();
    virtual void Pad07b();
    virtual void Pad07c();
    virtual void Pad07d();
    virtual void Pad07e();
    virtual void Pad07f();
    virtual void Pad080();
    virtual void Pad081();
    virtual void Pad082();
    virtual void Pad083();
    virtual void Pad084();
    virtual void Pad085();
    virtual void Pad086();
    virtual void Pad087();
    virtual void Pad088();
    virtual void Pad089();
    virtual void Pad08a();
    virtual void Pad08b();
    virtual void Pad08c();
    virtual void Pad08d();
    virtual void Pad08e();
    virtual void Pad08f();
    virtual void Pad090();
    virtual void Pad091();
    virtual void Pad092();
    virtual void Pad093();
    virtual void Pad094();
    virtual void Pad095();
    virtual void Pad096();
    virtual void Pad097();
    virtual void Pad098();
    virtual void Pad099();
    virtual void Pad09a();
    virtual void Pad09b();
    virtual void Pad09c();
    virtual void Pad09d();
    virtual void Pad09e();
    virtual void Pad09f();
    virtual void Pad0a0();
    virtual void Pad0a1();
    virtual void Pad0a2();
    virtual void Pad0a3();
    virtual void Pad0a4();
    virtual void Pad0a5();
    virtual void Pad0a6();
    virtual void Pad0a7();
    virtual void Pad0a8();
    virtual void Pad0a9();
    virtual void Pad0aa();
    virtual void Pad0ab();
    virtual void Pad0ac();
    virtual void Pad0ad();
    virtual void Pad0ae();
    virtual void Pad0af();
    virtual void Pad0b0();
    virtual void Pad0b1();
    virtual void Pad0b2();
    virtual void Pad0b3();
    virtual void Pad0b4();
    virtual void Pad0b5();
    virtual void Pad0b6();
    virtual void Pad0b7();
    virtual void Pad0b8();
    virtual void Pad0b9();
    virtual void Pad0ba();
    virtual void Pad0bb();
    virtual void Pad0bc();
    virtual void Pad0bd();
    virtual void Pad0be();
    virtual void Pad0bf();
    virtual void Pad0c0();
    virtual void Pad0c1();
    virtual void Pad0c2();
    virtual void Pad0c3();
    virtual void Pad0c4();
    virtual void Pad0c5();
    virtual void Pad0c6();
    virtual void Pad0c7();
    virtual void Pad0c8();
    virtual void Pad0c9();
    virtual void Pad0ca();
    virtual void Pad0cb();
    virtual void Pad0cc();
    virtual void Pad0cd();
    virtual void Pad0ce();
    virtual void Pad0cf();
    virtual void Pad0d0();
    virtual void Pad0d1();
    virtual void Pad0d2();
    virtual void Pad0d3();
    virtual void Pad0d4();
    virtual void Pad0d5();
    virtual void Pad0d6();
    virtual void Pad0d7();
    virtual void Pad0d8();
    virtual void Pad0d9();
    virtual void Pad0da();
    virtual void Pad0db();
    virtual void Pad0dc();
    virtual void Pad0dd();
    virtual void Pad0de();
    virtual void Pad0df();
    virtual void Pad0e0();
    virtual void Pad0e1();
    virtual void Pad0e2();
    virtual void Pad0e3();
    virtual void Pad0e4();
    virtual void Pad0e5();
    virtual void Pad0e6();
    virtual void Pad0e7();
    virtual void Pad0e8();
    virtual void Pad0e9();
    virtual void Pad0ea();
    virtual void Pad0eb();
    virtual void Pad0ec();
    virtual void Pad0ed();
    virtual void Pad0ee();
    virtual void Pad0ef();
    virtual void Pad0f0();
    virtual void Pad0f1();
    virtual void Pad0f2();
    virtual void Pad0f3();
    virtual void Pad0f4();
    virtual void Pad0f5();
    virtual void Pad0f6();
    virtual void Pad0f7();
    virtual void Pad0f8();
    virtual void Pad0f9();
    virtual void Pad0fa();
    virtual void Pad0fb();
    virtual void Pad0fc();
    virtual void Pad0fd();
    virtual void Pad0fe();
    virtual void Pad0ff();
    virtual void Pad100();
    virtual void Pad101();
    virtual void Pad102();
    virtual void Pad103();
    virtual void Pad104();
    virtual void Pad105();
    virtual void Pad106();
    virtual void Pad107();
    virtual void Pad108();
    virtual void Pad109();
    virtual bool IsInFaction(TESFaction* apFaction);
};

class TESNPC {
public:
    char pad00[0x1a];
    unsigned char cFormType;
    char pad1b[0x68 - 0x1b];
    TESActorBaseData kActorBaseData;
    char pad69[0x70 - 0x69];
    unsigned int uiFlags;

    bool GetUniqueFlag() const { return (uiFlags >> 5) & 1; }
    static Actor* TESNPC_GetUniqueActor(TESNPC* apNPC);
};

enum ForEachResult {
    kStop = 0,
    kContinue = 1
};

struct LocalFindNPCActorInFactionFunctor {
    TESNPC* pNPC;
    Actor* pActor;
    TESFaction* pFaction;

    ForEachResult operator()(TESNPC* apForm);
};

ForEachResult LocalFindNPCActorInFactionFunctor::operator()(TESNPC* apForm) {
    TESNPC* pForm = apForm->cFormType == 0x2d ? apForm : 0;
    if (pForm && pForm->GetUniqueFlag()) {
        if (!pNPC && pForm->kActorBaseData.TESActorBaseData_IsInFaction(pFaction)) {
            pNPC = pForm;
        }
        pActor = TESNPC::TESNPC_GetUniqueActor(pForm);
        if (pActor) {
            if (pActor->IsInFaction(pFaction)) {
                pNPC = pForm;
                return kStop;
            }
        }
        pActor = 0;
    }
    return kContinue;
}
}   // namespace ns_FindNPCActorInFactionFunctor_operator_call

// @f4 0x140de6230  game/ai/Actor.cpp:15264
namespace ns_FindObjRefIDFunctor_operator_call_BGSInventoryItem {
extern "C" void BGSInventoryItem_ForEachExtraList_FindObjRefIDFunctor(void* self, void* other);

struct FindObjRefIDFunctor_operator_call_BGSInventoryItem_Struct {
    uint64_t unk00;
    uint32_t unk08;
    uint8_t unk0c;
};

extern "C" bool FindObjRefIDFunctor_operator_call_BGSInventoryItem(FindObjRefIDFunctor_operator_call_BGSInventoryItem_Struct* self, FindObjRefIDFunctor_operator_call_BGSInventoryItem_Struct* arItem)
{
    if (arItem->unk00 == self->unk00) {
        if (self->unk08 != 0) {
            BGSInventoryItem_ForEachExtraList_FindObjRefIDFunctor(arItem, self);
        } else {
            self->unk0c = 1;
        }
    }
    return self->unk0c == 0;
}
}   // namespace ns_FindObjRefIDFunctor_operator_call_BGSInventoryItem

// @f4 0x140de6280  game/ai/Actor.cpp:15251
namespace ns_FindObjRefIDFunctor_operator_call_ExtraDataList {

struct NiRefObject
{
    void *__vftable;
    volatile long m_uiRefCount;
};

void __fastcall NiRefObject_DeleteThis(NiRefObject *pThis);

struct TESObjectREFR
{
    void *__vftable;          // +0x00 (TESForm vtable)
    char pad_08[0x0C];        // +0x08
    unsigned int iFormID;     // +0x14 (from TESForm)
    char pad_18[0x08];        // +0x18
    NiRefObject BSHandleRefObject;  // +0x20
};
struct BSUntypedPointerHandle_21_5
{
    unsigned int iBits;
};
struct BSPointerHandle_TESObjectREFR : BSUntypedPointerHandle_21_5
{
};
struct BSPointerHandleSmartPointer_TESObjectREFR
{
    TESObjectREFR *m_pObject;
};

extern unsigned int BSUntypedPointerHandle_21_5_hNull;

void __fastcall ExtraDataList_GetOriginalReferenceHandle(const ExtraDataList *arExtra, BSPointerHandle_TESObjectREFR *href);
void __fastcall BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(
    const BSPointerHandle_TESObjectREFR *handle,
    BSPointerHandleSmartPointer_TESObjectREFR *spref);

class TESBoundObject;
struct FindObjRefIDFunctor
{
    TESBoundObject* pObject;
    unsigned int iID;
    bool bFound;
    unsigned int __fastcall FindObjRefIDFunctor_operator_call_ExtraDataList(const ExtraDataList *arExtra);
};

unsigned int __fastcall FindObjRefIDFunctor::FindObjRefIDFunctor_operator_call_ExtraDataList(
    const ExtraDataList *arExtra)
{
    BSPointerHandle_TESObjectREFR href;
    ExtraDataList_GetOriginalReferenceHandle(arExtra, &href);
    unsigned int result = 0;
    if (href.iBits != BSUntypedPointerHandle_21_5_hNull)
    {
        BSPointerHandleSmartPointer_TESObjectREFR spref;
        spref.m_pObject = nullptr;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&href, &spref);
        if (spref.m_pObject != nullptr)
        {
            if (spref.m_pObject->iFormID == this->iID)
                this->bFound = true;
            NiRefObject *refObj = &spref.m_pObject->BSHandleRefObject;
            if ((_InterlockedDecrement(&refObj->m_uiRefCount) & 0x3FF) == 0)
            {
                void **vtable = (void **)refObj->__vftable;
                ((void(__fastcall *)(void *))vtable[1])(refObj);
            }
        }
    }
    result = !this->bFound;
    return result;
}
}   // namespace ns_FindObjRefIDFunctor_operator_call_ExtraDataList

// @f4 0x140de6310  game/ai/Actor.cpp:18750
struct VirtualObject {
  virtual void Unknown00();
  virtual void Unknown08();
  virtual void Unknown10();
  virtual void Unknown18();
  virtual void Unknown20();
  virtual void Unknown28();
  virtual void Unknown30();
  virtual void Unknown38();
  virtual void Unknown40();
  virtual void Unknown48();
  virtual void Unknown50();
  virtual void Unknown58();
  virtual void Unknown60();
  virtual void Unknown68();
  virtual void Unknown70();
  virtual void Unknown78();
  virtual void Unknown80();
  virtual void Unknown88();
  virtual void Unknown90();
  virtual void Unknown98();
  virtual void UnknownA0();
  virtual void UnknownA8();
  virtual void UnknownB0();
  virtual void UnknownB8();
  virtual void UnknownC0();
  virtual void UnknownC8();
  virtual void UnknownD0();
  virtual void SlotD8(void *value);
};

bool FinishLoadGameMagicCasterVisitor_operator_call(void *holder, VirtualObject *object) {
  if (object) {
    void *value = *reinterpret_cast<void **>(holder);
    object->SlotD8(value);
  }
  return true;
}

// @f4 0x140de6340  game/ai/Actor.cpp:9229
namespace ns_FlagRestartMagicShaderForActorFunctor_operator_call {
class Object
{
public:
    virtual void Slot00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Slot03();
    virtual void Slot04();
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
    virtual void Initialize();
    virtual void Attach();
    virtual void Detach();
    virtual void Update();
    virtual void Get3D();
    virtual void GetManagerHandlesSaveLoad();
    virtual void GetClearWhenCellIsUnloaded();
    virtual int GetType();      // 0x178
    char pad08[0x118 - 0x8];
    uint32_t flags;             // 0x118
};

void* ReferenceEffect_GetTargetActor(Object* object);

struct Owner
{
    void* key;
};

int FlagRestartMagicShaderForActorFunctor_operator_call(Owner* self, Object* apEffect)
{
    if (apEffect && apEffect->GetType() == 10 && ReferenceEffect_GetTargetActor(apEffect) == self->key)
        apEffect->flags |= 4;
    return BSContainer::Continue;
}
}   // namespace ns_FlagRestartMagicShaderForActorFunctor_operator_call

// @f4 0x140de63a0  game/ai/Actor.cpp:11169
namespace ns_GetBestFoodItemFunctor_operator_call {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t GetBestFoodItemFunctor_operator_call(char* arg0, char* arItem)
{
    char* value1 = *reinterpret_cast<char**>(arItem);
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(value1);
        uint8_t result3 = (*reinterpret_cast<uint8_t (***)(char*)>(value1))[48](value1);
        if (result3 != 0) {
            char* value4 = *reinterpret_cast<char**>(arItem);
            char* value5 = *reinterpret_cast<char**>(value4);
            uint8_t result6 = (*reinterpret_cast<uint8_t (***)(char*)>(value4))[113](value4);
            if (result6 != 0) {
                char* value7 = *reinterpret_cast<char**>(arItem);
                *reinterpret_cast<char**>(arg0) = value7;
                return BSContainer::Stop;
            }
            return BSContainer::Continue;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_GetBestFoodItemFunctor_operator_call

// @f4 0x140de64e0  game/ai/Actor.cpp:11232
namespace ns_HasObjectsFunctor_operator_call {
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

enum PACKAGE_OBJECT_TYPE { PACKAGE_OBJECT_TYPE_NONE = 0 };

class TESBoundObject;

class TESPackage
{
public:
    static bool FormMatchesPackageObjectType(TESForm* apForm, PACKAGE_OBJECT_TYPE aeType);
    static PACKAGE_OBJECT_TYPE GetObjectTypeFromForm(TESForm* apForm);
};

class AIProcess
{
public:
    void SetItemBeingUsed(TESBoundObject* apObject);
};

class BGSInventoryItem
{
public:
    unsigned int SumStackCounts() const;

    TESBoundObject* pObject;        // 0x00
    void* spStackData;              // 0x08
};

class HasObjectsFunctor
{
public:
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem);

    TESBoundObject* pObj;           // 0x00
    PACKAGE_OBJECT_TYPE eObjectType;    // 0x08
    int iNumber;                    // 0x0c
    AIProcess* pProcess;            // 0x10
    PACKAGE_OBJECT_TYPE eMatchID;   // 0x18
    int iAmount;                    // 0x1c
};

// src: PC_PDB_2019 0x140de64e0
BSContainer::ForEachResult HasObjectsFunctor::operator()(const BGSInventoryItem& arItem)
{
    if ((pObj && pObj == arItem.pObject) || (!pObj && eObjectType && TESPackage::FormMatchesPackageObjectType((TESForm*)arItem.pObject, eObjectType)))
    {
        iAmount += arItem.SumStackCounts();
        if (pProcess)
            pProcess->SetItemBeingUsed(arItem.pObject);
        eMatchID = TESPackage::GetObjectTypeFromForm((TESForm*)arItem.pObject);
    }
    return iAmount < iNumber ? BSContainer::kContinue : BSContainer::kStop;
}
}   // namespace ns_HasObjectsFunctor_operator_call

// @f4 0x140de6550  game/ai/Actor.cpp:18425
namespace ns_LoadGameMagicCasterVisitor_operator_call {
struct Cls {
    uint8_t unk00[8];
    void* obj08;
    uint8_t flags10;
};

extern "C" bool LoadGameMagicCasterVisitor_operator_call(Cls* self, uint32_t aeCastingSource)
{
    if ((self->flags10 & (1 << aeCastingSource)) != 0) {
        void* p = self->obj08;
        void** vt = *reinterpret_cast<void***>(p);
        // Actor::GetMagicCaster takes the casting source in EDX.
        typedef void* (__fastcall *Fn3e0)(void*, uint32_t);
        void* r = reinterpret_cast<Fn3e0>(vt[0x3e0 / 8])(p, aeCastingSource);
        void* arg = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x18);
        void** vt2 = *reinterpret_cast<void***>(r);
        typedef void (__fastcall *Fnd0)(void*, void*);
        reinterpret_cast<Fnd0>(vt2[0xd0 / 8])(r, arg);
    }
    return true;
}
}   // namespace ns_LoadGameMagicCasterVisitor_operator_call

// @f4 0x140de6a20  game/ai/Actor.cpp:7837
namespace ns_RemoveSinksVisitor_operator_call {
// The global data passed to the form cleanup.  src: reasoned name
extern "C" void* BSTSingletonSDMBase_pinstanceS_ActorMediator;

extern "C" void BSTEventSource_BSAnimationGraphEvent_UnregisterSink(void* object, void* data);
extern "C" void BSTEventSource_BSMovementDataChangedEvent_UnregisterSink(void* object, void* target);
extern "C" void BSTEventSource_BSSubGraphActivationUpdate_UnregisterSink(void* object, void* target);
extern "C" void BSTEventSource_BSTransformDeltaEvent_UnregisterSink(void* object, void* target);

// The object whose form is registered.  src: reasoned name
struct FormOwner
{
    void* m_pForm;  // 0x00
};

// The object holding the shared reference target.  src: reasoned name
struct TargetOwner
{
    void* m_pTarget;  // 0x00
};

// src: reasoned name — rebinds the form's three target slots to the owned target.
void RemoveSinksVisitor_operator_call(TargetOwner* self, FormOwner* aspGraph)
{
    if (!aspGraph->m_pForm)
        return;

    BSTEventSource_BSAnimationGraphEvent_UnregisterSink((char*)aspGraph->m_pForm + 0x68, BSTSingletonSDMBase_pinstanceS_ActorMediator);

    BSTEventSource_BSMovementDataChangedEvent_UnregisterSink((char*)aspGraph->m_pForm + 0xc0,
                  self->m_pTarget ? (char*)self->m_pTarget + 0x138 : NULL);
    BSTEventSource_BSSubGraphActivationUpdate_UnregisterSink((char*)aspGraph->m_pForm + 0x118,
                  self->m_pTarget ? (char*)self->m_pTarget + 0x148 : NULL);
    BSTEventSource_BSTransformDeltaEvent_UnregisterSink((char*)aspGraph->m_pForm + 0x170,
                  self->m_pTarget ? (char*)self->m_pTarget + 0x140 : NULL);
}
}   // namespace ns_RemoveSinksVisitor_operator_call

// @f4 0x140de6ad0  game/ai/Actor.cpp:19235
namespace ns_RevertSelectedSpellFunctor_operator_call {
void Actor_SetSelectedSpell(char*, void*, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint8_t RevertSelectedSpellFunctor_operator_call(char* p0, void* aeCastingSource)
{
    char* v1 = *reinterpret_cast<char**>((p0 + 0x8));
    Actor_SetSelectedSpell(v1, aeCastingSource, 0);
    return 1;
}
}   // namespace ns_RevertSelectedSpellFunctor_operator_call

// @f4 0x140de6af0  game/ai/Actor.cpp:18256
namespace ns_SaveGameMagicCasterVisitor_operator_call {
extern "C" void* Actor_GetMagicCasterAt(void* self, int32_t slot);

struct Cls {
    uint8_t unk00[8];
    void* unk08;
    uint8_t unk10;
    uint8_t unk11[7];
    void* unk18;
    uint8_t unk20;
};

extern "C" uint8_t SaveGameMagicCasterVisitor_operator_call(Cls* self, int aeCastingSource)
{
    if (self->unk20 != 0) {
        void* rax = Actor_GetMagicCasterAt(self->unk08, aeCastingSource);
        if (rax == nullptr) {
            return 1;
        }
        uint32_t mask = 1U << aeCastingSource;
        self->unk10 |= static_cast<uint8_t>(mask);
        return 1;
    }
    uint32_t mask = 1U << aeCastingSource;
    if ((self->unk10 & mask) == 0) {
        return 1;
    }
    void* rax = Actor_GetMagicCasterAt(self->unk08, aeCastingSource);
    void* rdx = self->unk18;
    void** vtbl = *reinterpret_cast<void***>(rax);
    reinterpret_cast<void(*)(void*, void*)>(vtbl[0x19])(rax, rdx);
    return 1;
}
}   // namespace ns_SaveGameMagicCasterVisitor_operator_call

// @f4 0x140de6b70  game/ai/Actor.cpp:37589
void BSAnimationGraphManager_ForEachAnimationGraph_float(void*, void*);

int SetSubGraphFloatVariableFunctor_operator_call(void* apArg1, void* apArg2)
{
    BSAnimationGraphManager_ForEachAnimationGraph_float(apArg2, apArg1);
    return 1;
}

// @f4 0x140de6b90  game/ai/Actor.cpp:11110
namespace ns_UnequipObjectFunctor_operator_call {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_ActorEquipManager;
void ActorEquipManager_UnequipObject(unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, unsigned __int64, unsigned int, unsigned char, unsigned char, unsigned char, unsigned char, unsigned __int64);

void UnequipObjectFunctor_operator_call(Object* apThis, unsigned __int64 arObject, unsigned __int64 apEquipSlot)
{
	ActorEquipManager_UnequipObject(BSTSingletonSDMBase_pinstanceS_ActorEquipManager, apThis->u0, arObject, 1, apEquipSlot, 0xffffffff, 0, 0, 1, 0, 0);
}
}   // namespace ns_UnequipObjectFunctor_operator_call

// @f4 0x140de6cb0
namespace ns_BGSObjectInstanceT_TESObjectWEAP_default_ctor_closure {
void BGSObjectInstance_ctor_TESForm(void*, int, int);

void BGSObjectInstanceT_TESObjectWEAP_default_ctor_closure(void* apArg1)
{
    BGSObjectInstance_ctor_TESForm(apArg1, 0, 0);
}
}   // namespace ns_BGSObjectInstanceT_TESObjectWEAP_default_ctor_closure

// @f4 0x140de6cc0
namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_ActorWantBlockChannel {
void BSFixedString_dtor(void* member);
extern const void* const BSAnimationGraphChannel_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTAnimationGraphDataChannelOfActor; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTAnimationGraphDataChannelOfActor(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = BSAnimationGraphChannel_vftable;
    BSFixedString_dtor(static_cast<unsigned char*>(object) + 0x10);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_ActorWantBlockChannel

// @f4 0x140de6d30
namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_ActorCCNormDotUpChannel {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSAnimationGraphChannel_vftable[];
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTAnimationGraphDataChannel_scalar_deleting_dtor_ActorCCNormDotUpChannel(void** self, uint32_t flags) {
    self[0] = BSAnimationGraphChannel_vftable;
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 16);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_ActorCCNormDotUpChannel

// @f4 0x140de6da0
namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_ActorDirectionChannel {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSAnimationGraphChannel_vftable[];
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTAnimationGraphDataChannel_scalar_deleting_dtor_ActorDirectionChannel(void** self, uint32_t flags) {
    self[0] = BSAnimationGraphChannel_vftable;
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 16);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_ActorDirectionChannel

// @f4 0x140de6e10
namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_ActorDirectionDegreesChannel {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSAnimationGraphChannel_vftable[];
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTAnimationGraphDataChannel_scalar_deleting_dtor_ActorDirectionDegreesChannel(void** self, uint32_t flags) {
    self[0] = BSAnimationGraphChannel_vftable;
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 16);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_ActorDirectionDegreesChannel

// @f4 0x140de6e80
namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_ActorLeftWeaponSpeedChannel {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSAnimationGraphChannel_vftable[];
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTAnimationGraphDataChannel_scalar_deleting_dtor_ActorLeftWeaponSpeedChannel(void** self, uint32_t flags) {
    self[0] = BSAnimationGraphChannel_vftable;
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 16);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_ActorLeftWeaponSpeedChannel

// @f4 0x140de6ef0
namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_ActorPitchChannel {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSAnimationGraphChannel_vftable[];
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTAnimationGraphDataChannel_scalar_deleting_dtor_ActorPitchChannel(void** self, uint32_t flags) {
    self[0] = BSAnimationGraphChannel_vftable;
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 16);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_ActorPitchChannel

// @f4 0x140de6f60
namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_ActorPitchDeltaChannel {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSAnimationGraphChannel_vftable[];
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTAnimationGraphDataChannel_scalar_deleting_dtor_ActorPitchDeltaChannel(void** self, uint32_t flags) {
    self[0] = BSAnimationGraphChannel_vftable;
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 16);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_ActorPitchDeltaChannel

// @f4 0x140de6fd0
namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_ActorRollChannel {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSAnimationGraphChannel_vftable[];
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTAnimationGraphDataChannel_scalar_deleting_dtor_ActorRollChannel(void** self, uint32_t flags) {
    self[0] = BSAnimationGraphChannel_vftable;
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 16);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_ActorRollChannel

// @f4 0x140de7040
namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_ActorSpeedChannel {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSAnimationGraphChannel_vftable[];
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTAnimationGraphDataChannel_scalar_deleting_dtor_ActorSpeedChannel(void** self, uint32_t flags) {
    self[0] = BSAnimationGraphChannel_vftable;
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 16);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_ActorSpeedChannel

// @f4 0x140de70b0
namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_ActorSpeedSmoothedChannel {
extern const unsigned char BSAnimationGraphChannel_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

extern void ActorSpeedSmoothedChannel_Actor_float_dtor(void* subobj);
extern void BSFixedString_dtor(void* str);
extern void MemoryManager_UpdateInitState(void* buffer, unsigned* fence);
extern void MemoryManager_Deallocate(void* buffer, void* object, bool deallocate);

struct ActorSpeedSmoothedChannel {
    char opaque[0x30];
};

// BSTAnimationGraphDataChannel<Actor,float,ActorSpeedSmoothedChannel> // src: PDB 1.10.155
struct GraphDataChannelSpeedSmoothed {
    const void* vftable;
    char gap08[8];
    BSFixedString channelName;
    char gap18[8];
    ActorSpeedSmoothedChannel speedChannel;
};

// Scalar deleting destructor // src: PDB 1.10.155
GraphDataChannelSpeedSmoothed* BSTAnimationGraphDataChannel_scalar_deleting_dtor_ActorSpeedSmoothedChannel(GraphDataChannelSpeedSmoothed* self, int flags)
{
    ActorSpeedSmoothedChannel_Actor_float_dtor(&self->speedChannel);
    self->vftable = BSAnimationGraphChannel_vftable;
    BSFixedString_dtor(&self->channelName);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_ActorSpeedSmoothedChannel

// @f4 0x140de7120
namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_ActorTimeDeltaChannel {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSAnimationGraphChannel_vftable[];
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTAnimationGraphDataChannel_scalar_deleting_dtor_ActorTimeDeltaChannel(void** self, uint32_t flags) {
    self[0] = BSAnimationGraphChannel_vftable;
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 16);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_ActorTimeDeltaChannel

// @f4 0x140de7190
namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_ActorTurnDeltaChannel {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSAnimationGraphChannel_vftable[];
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTAnimationGraphDataChannel_scalar_deleting_dtor_ActorTurnDeltaChannel(void** self, uint32_t flags) {
    self[0] = BSAnimationGraphChannel_vftable;
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 16);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_ActorTurnDeltaChannel

// @f4 0x140de7200
namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_ActorTurnDeltaSmoothedChannel {
extern "C" void ActorTurnDeltaSmoothedChannel_Actor_float_dtor(void* self);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* BSAnimationGraphChannel_vftable;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" int MemoryManager_Instance_cbuffer;

struct BSAnimationGraphChannel {
    void* vtable;
    uint64_t unk08;
    uint64_t ChannelName_pData;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

extern "C" void* BSTAnimationGraphDataChannel_scalar_deleting_dtor_ActorTurnDeltaSmoothedChannel(BSAnimationGraphChannel* self, uint32_t flags)
{
    ActorTurnDeltaSmoothedChannel_Actor_float_dtor(reinterpret_cast<uint8_t*>(self) + 0x20);
    self->vtable = &BSAnimationGraphChannel_vftable;
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_ActorTurnDeltaSmoothedChannel

// @f4 0x140de7270
namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_ActorWeaponSpeedChannel {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSAnimationGraphChannel_vftable[];
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTAnimationGraphDataChannel_scalar_deleting_dtor_ActorWeaponSpeedChannel(void** self, uint32_t flags) {
    self[0] = BSAnimationGraphChannel_vftable;
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 16);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_ActorWeaponSpeedChannel

// @f4 0x140de72e0
namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_ActorCCOnStairsChannel {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSAnimationGraphChannel_vftable[];
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTAnimationGraphDataChannel_scalar_deleting_dtor_ActorCCOnStairsChannel(void** self, uint32_t flags) {
    self[0] = BSAnimationGraphChannel_vftable;
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 16);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_ActorCCOnStairsChannel

// @f4 0x140de7350
namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_ActorCCSuportChannel {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSAnimationGraphChannel_vftable[];
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTAnimationGraphDataChannel_scalar_deleting_dtor_ActorCCSuportChannel(void** self, uint32_t flags) {
    self[0] = BSAnimationGraphChannel_vftable;
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 16);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_ActorCCSuportChannel

// @f4 0x140de73c0
namespace ns_BSTEventSink_BSMovementDataChangedEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BSMovementDataChangedEvent;

// src: RTTI (BSTEventSink<BSMovementDataChangedEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_BSMovementDataChangedEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<BSMovementDataChangedEvent>::BSTEventSink_BSMovementDataChangedEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_BSMovementDataChangedEvent_scalar_deleting_dtor

// @f4 0x140de7410
namespace ns_BSTEventSink_BSSubGraphActivationUpdate_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BSSubGraphActivationUpdate;

// src: RTTI (BSTEventSink<BSSubGraphActivationUpdate>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_BSSubGraphActivationUpdate_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<BSSubGraphActivationUpdate>::BSTEventSink_BSSubGraphActivationUpdate_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_BSSubGraphActivationUpdate_scalar_deleting_dtor

// @f4 0x140de7460
namespace ns_BSTEventSink_bhkCharacterMoveFinishEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class bhkCharacterMoveFinishEvent;

// src: RTTI (BSTEventSink<bhkCharacterMoveFinishEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_bhkCharacterMoveFinishEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<bhkCharacterMoveFinishEvent>::BSTEventSink_bhkCharacterMoveFinishEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_bhkCharacterMoveFinishEvent_scalar_deleting_dtor

// @f4 0x140de74b0
namespace ns_BSTEventSink_bhkCharacterStateChangeEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class bhkCharacterStateChangeEvent;

// src: RTTI (BSTEventSink<bhkCharacterStateChangeEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_bhkCharacterStateChangeEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<bhkCharacterStateChangeEvent>::BSTEventSink_bhkCharacterStateChangeEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_bhkCharacterStateChangeEvent_scalar_deleting_dtor

// @f4 0x140de7500
namespace ns_BSTEventSink_bhkNonSupportContactEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class bhkNonSupportContactEvent;

// src: RTTI (BSTEventSink<bhkNonSupportContactEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_bhkNonSupportContactEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<bhkNonSupportContactEvent>::BSTEventSink_bhkNonSupportContactEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_bhkNonSupportContactEvent_scalar_deleting_dtor

// @f4 0x140de7550
namespace ns_BSTFreeList_scalar_deleting_dtor_ActorMovementMessageMap {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTFreeList_vftable_ActorMovementMessageMap[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTFreeList_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = BSTFreeList_vftable_ActorMovementMessageMap;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTFreeList_scalar_deleting_dtor_ActorMovementMessageMap

// @f4 0x140de75a0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSTFreeListElem {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_dtor_BSTFreeListElem(OwnedObject* object, uint32_t flags)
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSTFreeListElem

// @f4 0x140de75f0
namespace ns_BSTStaticFreeList_scalar_deleting_dtor_ActorMovementMessageMap {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTFreeList_vftable_ActorMovementMessageMap[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTStaticFreeList_scalar_deleting_dtor_ActorMovementMessageMap(void** self, uint32_t flags) {
    *self = BSTFreeList_vftable_ActorMovementMessageMap;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTStaticFreeList_scalar_deleting_dtor_ActorMovementMessageMap

// @f4 0x140de7640
namespace ns_BSTTuple_scalar_deleting_dtor_BSPathingRequest {
// Releases a held reference-counted object and optionally frees the holder.

extern MemoryManager MemoryManager_Instance_cbuffer;

struct BSPathingRequest
{
    virtual void DeleteThis(unsigned int a_flags);
    long uiRefCount;
};

struct RefHolder
{
    void* owner;
    BSPathingRequest* object;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* a_manager, unsigned int* a_state);

RefHolder* BSTTuple_scalar_deleting_dtor_BSPathingRequest(RefHolder* a_this, unsigned int a_flags)
{
    BSPathingRequest* object = a_this->object;
    if (object && _InterlockedDecrement(&object->uiRefCount) == 0)
        object->DeleteThis(1);
    if (a_flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(a_this, false);
    }
    return a_this;
}
}   // namespace ns_BSTTuple_scalar_deleting_dtor_BSPathingRequest

// @f4 0x140de76b0
namespace ns_BSTTuple_scalar_deleting_dtor_BSPathingSolution {

extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

struct BSPathingSolution
{
    long uiRefCount;
};

struct Object
{
    uint64_t unk00;
    BSPathingSolution* child;
};

void BSPathingSolution_dtor(BSPathingSolution* child);
void MemoryManager_UpdateInitState(uint64_t*,int*);
void MemoryManager_Deallocate(uint64_t*,OwnedObject*,int);

static inline void freeObject(void* object)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState((uint64_t*)(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate((uint64_t*)(&MemoryManager_Instance_cbuffer), (OwnedObject*)object, false);
}

Object* BSTTuple_scalar_deleting_dtor_BSPathingSolution(Object* object, uint32_t flags)
{
    BSPathingSolution* child = object->child;
    if (child != 0)
    {
        if (_InterlockedDecrement(&child->uiRefCount) == 0)
        {
            BSPathingSolution_dtor(child);
            freeObject(child);
        }
    }
    if (flags & 1)
        freeObject(object);
    return object;
}
}   // namespace ns_BSTTuple_scalar_deleting_dtor_BSPathingSolution

// @f4 0x140de7750
namespace ns_BSTTuple_scalar_deleting_dtor_IMovementPlayIdleResult {
struct Object;
struct IMovementPlayIdleResult;

struct Object
{
    uint8_t pad0[0x8];
    IMovementPlayIdleResult* m8; // +0x8
};

struct IMovementPlayIdleResult
{
    virtual void vf0(int);
    virtual void OnPlayIdleResult();
    virtual void SelectIdleResultIncRef();
    virtual int SelectIdleResultDecRef(int);
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, Object*, int);
void MemoryManager_UpdateInitState(void*, void*);

Object* BSTTuple_scalar_deleting_dtor_IMovementPlayIdleResult(Object* apArg1, int apArg2)
{
    void* value2 = apArg1->m8;
    if (apArg1->m8 != 0)
    {
        IMovementPlayIdleResult* value = apArg1->m8;
        if (apArg1->m8->SelectIdleResultDecRef(apArg2) == 0)
        {
            value->vf0(1);
        }
        value2 = value;
    }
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
}   // namespace ns_BSTTuple_scalar_deleting_dtor_IMovementPlayIdleResult

// @f4 0x140de77d0
namespace ns_BSTTuple_BSFixedString_float_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTTuple_BSFixedString_float_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTTuple_BSFixedString_float_scalar_deleting_dtor

// @f4 0x140de7830
namespace ns_CombatQueuedEventT_CombatAnimationEvent_scalar_deleting_dtor {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t      MemoryManager_Instance_uiinitFence; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state) throw();
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned) throw();

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

extern void* CombatQueuedEvent_vftable[]; // ??_7CombatQueuedEvent@@6B@

void BSFixedString_dtor(void* str) throw(); // releases a fixed string

// src: RTTI (CombatQueuedEventT<CombatAnimationEvent>)
struct CombatQueuedAnimationEvent
{
    CombatQueuedAnimationEvent* CombatQueuedEventT_CombatAnimationEvent_scalar_deleting_dtor(uint32_t flags);

    void**  vtable;
    uint8_t unk08[8];
    uint8_t eventName[8]; // 0x10
    uint8_t payload[8];   // 0x18
};

// Virtual slot 0, the scalar deleting destructor: releases both strings, restores the base vtable and frees the
// block when asked.
CombatQueuedAnimationEvent* CombatQueuedAnimationEvent::CombatQueuedEventT_CombatAnimationEvent_scalar_deleting_dtor(uint32_t flags)
{
    BSFixedString_dtor(payload);
    BSFixedString_dtor(eventName);
    vtable = CombatQueuedEvent_vftable;
    if (flags & 1)
    {
        MemoryManager_Deallocate(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace ns_CombatQueuedEventT_CombatAnimationEvent_scalar_deleting_dtor

// @f4 0x140de78a0
namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_CombatPathMovementMessage {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t ActorMovementMessageMap_IMessageHandlerWrapper_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_CombatPathMovementMessage(void** self, uint32_t flags) {
    *self = ActorMovementMessageMap_IMessageHandlerWrapper_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_CombatPathMovementMessage

// @f4 0x140de78f0
namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_MovementMessageActivateDoor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t ActorMovementMessageMap_IMessageHandlerWrapper_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_MovementMessageActivateDoor(void** self, uint32_t flags) {
    *self = ActorMovementMessageMap_IMessageHandlerWrapper_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_MovementMessageActivateDoor

// @f4 0x140de7940
namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_MovementMessageActorCollision {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t ActorMovementMessageMap_IMessageHandlerWrapper_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_MovementMessageActorCollision(void** self, uint32_t flags) {
    *self = ActorMovementMessageMap_IMessageHandlerWrapper_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_MovementMessageActorCollision

// @f4 0x140de7990
namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_MovementMessageApproachingDoor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t ActorMovementMessageMap_IMessageHandlerWrapper_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_MovementMessageApproachingDoor(void** self, uint32_t flags) {
    *self = ActorMovementMessageMap_IMessageHandlerWrapper_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_MovementMessageApproachingDoor

// @f4 0x140de79e0
namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_MovementMessageBlocked {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t ActorMovementMessageMap_IMessageHandlerWrapper_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_MovementMessageBlocked(void** self, uint32_t flags) {
    *self = ActorMovementMessageMap_IMessageHandlerWrapper_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_MovementMessageBlocked

// @f4 0x140de7a30
namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_MovementMessageFreezeDirection {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t ActorMovementMessageMap_IMessageHandlerWrapper_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_MovementMessageFreezeDirection(void** self, uint32_t flags) {
    *self = ActorMovementMessageMap_IMessageHandlerWrapper_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_MovementMessageFreezeDirection

// @f4 0x140de7a80
namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_MovementMessageJump {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t ActorMovementMessageMap_IMessageHandlerWrapper_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_MovementMessageJump(void** self, uint32_t flags) {
    *self = ActorMovementMessageMap_IMessageHandlerWrapper_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_MovementMessageJump

// @f4 0x140de7ad0
namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_MovementMessageNewPath {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t ActorMovementMessageMap_IMessageHandlerWrapper_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_MovementMessageNewPath(void** self, uint32_t flags) {
    *self = ActorMovementMessageMap_IMessageHandlerWrapper_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_MovementMessageNewPath

// @f4 0x140de7b20
namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_MovementMessagePathComplete {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t ActorMovementMessageMap_IMessageHandlerWrapper_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_MovementMessagePathComplete(void** self, uint32_t flags) {
    *self = ActorMovementMessageMap_IMessageHandlerWrapper_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_MovementMessagePathComplete

// @f4 0x140de7b70
namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_MovementMessagePathFailed {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t ActorMovementMessageMap_IMessageHandlerWrapper_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_MovementMessagePathFailed(void** self, uint32_t flags) {
    *self = ActorMovementMessageMap_IMessageHandlerWrapper_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_MovementMessagePathFailed

// @f4 0x140de7bc0
namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_MovementMessagePlayIdle {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t ActorMovementMessageMap_IMessageHandlerWrapper_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_MovementMessagePlayIdle(void** self, uint32_t flags) {
    *self = ActorMovementMessageMap_IMessageHandlerWrapper_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_MovementMessagePlayIdle

// @f4 0x140de7c10
namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_MovementMessageSetStaticPath {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const ActorMovementMessageMap_IMessageHandlerWrapper_vftable[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink {
    const void* const* vftable;

    EventSink* ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_MovementMessageSetStaticPath(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink* EventSink::ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_MovementMessageSetStaticPath(uint32_t flags)
{
    vftable = ActorMovementMessageMap_IMessageHandlerWrapper_vftable;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_MovementMessageSetStaticPath

// @f4 0x140de7c60
namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_MovementMessageUpdateRequestImmediate {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t ActorMovementMessageMap_IMessageHandlerWrapper_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_MovementMessageUpdateRequestImmediate(void** self, uint32_t flags) {
    *self = ActorMovementMessageMap_IMessageHandlerWrapper_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_MovementMessageUpdateRequestImmediate

// @f4 0x140de7cb0
namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_MovementMessageWarpToLocation {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t ActorMovementMessageMap_IMessageHandlerWrapper_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_MovementMessageWarpToLocation(void** self, uint32_t flags) {
    *self = ActorMovementMessageMap_IMessageHandlerWrapper_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_MovementMessageWarpToLocation

// @f4 0x140de7d00
namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_MovementMessageWarpToMultiple {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t ActorMovementMessageMap_IMessageHandlerWrapper_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_MovementMessageWarpToMultiple(void** self, uint32_t flags) {
    *self = ActorMovementMessageMap_IMessageHandlerWrapper_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_MovementMessageWarpToMultiple

// @f4 0x140de7d50
namespace ns_Actor_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void Actor_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);

void* Actor_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Actor_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 1);
    }
    return apArg1;
}
}   // namespace ns_Actor_scalar_deleting_dtor

// @f4 0x140de7db0
namespace ns_AliasAddPackagesToListFunc_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVIAliasFunctor@TESObjectREFRDef@@)
namespace TESObjectREFRDef {
    class IAliasFunctor {
    public:
        virtual ~IAliasFunctor() {}
    };
}

// src: RTTI (.?AVAliasAddPackagesToListFunc@?A0xf44e5b54@@; in an anonymous namespace in the original)
class AliasAddPackagesToListFunc : public TESObjectREFRDef::IAliasFunctor {
public:
    virtual ~AliasAddPackagesToListFunc() {}
};

// src: RTTI (slot 0 of AliasAddPackagesToListFunc's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AliasAddPackagesToListFunc* object, unsigned int flags)
{
    object->AliasAddPackagesToListFunc::~AliasAddPackagesToListFunc();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AliasAddPackagesToListFunc_scalar_deleting_dtor

// @f4 0x140de7e00
namespace ns_CombatController_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatController_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatController_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatController_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatController_scalar_deleting_dtor

// @f4 0x140de7e60
namespace ns_CombatQueuedEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (CombatQueuedEvent, vtable slot 0 is its scalar deleting destructor)
class CombatQueuedEvent
{
public:
	virtual ~CombatQueuedEvent() {}

	void* CombatQueuedEvent_scalar_deleting_dtor(unsigned int flags);
};

void* CombatQueuedEvent::CombatQueuedEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->CombatQueuedEvent::~CombatQueuedEvent();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_CombatQueuedEvent_scalar_deleting_dtor

// @f4 0x140de7eb0
namespace ns_DeathItemAdder_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVIAliasFunctor@TESObjectREFRDef@@)
namespace TESObjectREFRDef {
    class IAliasFunctor {
    public:
        virtual ~IAliasFunctor() {}
    };
}

// src: RTTI (.?AVDeathItemAdder@?A0xf44e5b54@@; in an anonymous namespace in the original)
class DeathItemAdder : public TESObjectREFRDef::IAliasFunctor {
public:
    virtual ~DeathItemAdder() {}
};

// src: RTTI (slot 0 of DeathItemAdder's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(DeathItemAdder* object, unsigned int flags)
{
    object->DeathItemAdder::~DeathItemAdder();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_DeathItemAdder_scalar_deleting_dtor

// @f4 0x140de7f00
namespace ns_DefaultMessageMap_scalar_deleting_dtor {
struct DefaultMessageMap;

struct DefaultMessageMap
{
    void* m0; // +0x0
    uint8_t pad8[0x218];
    unsigned char m220; // +0x220
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSTFreeList_vftable_ActorMovementMessageMap[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_DefaultMessageMap;
void* BSTScatterTableBase_dtor_BSTFreeListElem(void*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* DefaultMessageMap_scalar_deleting_dtor(DefaultMessageMap* apArg1, int apArg2)
{
    BSTSingletonSDMBase_pinstanceS_DefaultMessageMap = 0;
    BSTScatterTableBase_dtor_BSTFreeListElem(&apArg1->m220, apArg2);
    apArg1->m0 = BSTFreeList_vftable_ActorMovementMessageMap;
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
}   // namespace ns_DefaultMessageMap_scalar_deleting_dtor

// @f4 0x140de7f80
namespace ns_DialogueItem_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void DialogueItem_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* DialogueItem_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    DialogueItem_dtor(apArg1, apArg2);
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
}   // namespace ns_DialogueItem_scalar_deleting_dtor

// @f4 0x140de7fe0
namespace ns_EnsureAliasCanBePickpocketedFunc_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVIAliasFunctor@TESObjectREFRDef@@)
namespace TESObjectREFRDef {
    class IAliasFunctor {
    public:
        virtual ~IAliasFunctor() {}
    };
}

// src: RTTI (.?AVEnsureAliasCanBePickpocketedFunc@?A0xf44e5b54@@; in an anonymous namespace in the original)
class EnsureAliasCanBePickpocketedFunc : public TESObjectREFRDef::IAliasFunctor {
public:
    virtual ~EnsureAliasCanBePickpocketedFunc() {}
};

// src: RTTI (slot 0 of EnsureAliasCanBePickpocketedFunc's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(EnsureAliasCanBePickpocketedFunc* object, unsigned int flags)
{
    object->EnsureAliasCanBePickpocketedFunc::~EnsureAliasCanBePickpocketedFunc();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_EnsureAliasCanBePickpocketedFunc_scalar_deleting_dtor

// @f4 0x140de8030
namespace ns_EquippedWeapon_scalar_deleting_dtor {
struct EquippedWeapon;
struct EquippedItemData;
struct TBO_InstanceData;

struct EquippedWeapon
{
    uint8_t pad0[0x8];
    TBO_InstanceData* Item_spInstanceData_pPtr; // +0x8
    uint8_t pad10[0x10];
    EquippedItemData* spData_m_pObject; // +0x20
};

struct EquippedItemData
{
    virtual void vf0();
    virtual void DeleteThis(int);
    int m_uiRefCount; // +0x8
};

struct TBO_InstanceData
{
    virtual void vf0(int);
    int uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* EquippedWeapon_scalar_deleting_dtor(EquippedWeapon* apArg1, int apArg2)
{
    if (apArg1->spData_m_pObject != 0)
    {
        EquippedItemData* value = apArg1->spData_m_pObject;
        long count0 = _InterlockedDecrement((long*)&apArg1->spData_m_pObject->m_uiRefCount);
        if (count0 == 0)
        {
            value->DeleteThis(apArg2);
        }
    }
    if (apArg1->Item_spInstanceData_pPtr != 0)
    {
        TBO_InstanceData* value2 = apArg1->Item_spInstanceData_pPtr;
        if (_InterlockedDecrement((long*)&apArg1->Item_spInstanceData_pPtr->uiRefCount) == 0)
        {
            value2->vf0(1);
        }
    }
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
}   // namespace ns_EquippedWeapon_scalar_deleting_dtor

// @f4 0x140de80c0
namespace ns_ActorMovementMessageMap_IMessageHandlerWrapper_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t ActorMovementMessageMap_IMessageHandlerWrapper_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* ActorMovementMessageMap_IMessageHandlerWrapper_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = ActorMovementMessageMap_IMessageHandlerWrapper_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_ActorMovementMessageMap_IMessageHandlerWrapper_scalar_deleting_dtor

// @f4 0x140de8110
namespace ns_IMovementState_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void IMovementInterface_dtor(void* object);

// src: RTTI (IMovementState, vtable slot 0 is its scalar deleting destructor)
class IMovementState
{
public:
	virtual ~IMovementState() { IMovementInterface_dtor(this); }

	void* IMovementState_scalar_deleting_dtor(unsigned int flags);
};

void* IMovementState::IMovementState_scalar_deleting_dtor(unsigned int flags)
{
	this->IMovementState::~IMovementState();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_IMovementState_scalar_deleting_dtor

// @f4 0x140de8170
namespace ns_IPostAnimationChannelUpdateFunctor_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void IPostAnimationChannelUpdateFunctor_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* IPostAnimationChannelUpdateFunctor_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    IPostAnimationChannelUpdateFunctor_dtor(apArg1, apArg2);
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
}   // namespace ns_IPostAnimationChannelUpdateFunctor_scalar_deleting_dtor

// @f4 0x140de81d0
namespace ns_LoadGameMagicCasterVisitor_scalar_deleting_dtor {
class SaveLoadMagicCasterVisitor {
public:
    virtual ~SaveLoadMagicCasterVisitor() {}
    SaveLoadMagicCasterVisitor* LoadGameMagicCasterVisitor_scalar_deleting_dtor(uint32_t deleteFlags);
};

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

SaveLoadMagicCasterVisitor* SaveLoadMagicCasterVisitor::LoadGameMagicCasterVisitor_scalar_deleting_dtor(uint32_t deleteFlags)
{
    SaveLoadMagicCasterVisitor::~SaveLoadMagicCasterVisitor();
    if (deleteFlags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_LoadGameMagicCasterVisitor_scalar_deleting_dtor

// @f4 0x140de8220
namespace ns_Perks_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void Perks_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* Perks_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Perks_dtor(apArg1, apArg2);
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
}   // namespace ns_Perks_scalar_deleting_dtor

// @f4 0x140de8280
namespace ns_RevertSelectedSpellFunctor_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (SaveLoadMagicCasterVisitor, vtable slot 0 is its scalar deleting destructor)
class SaveLoadMagicCasterVisitor
{
public:
	virtual ~SaveLoadMagicCasterVisitor() {}

	void* RevertSelectedSpellFunctor_scalar_deleting_dtor(unsigned int flags);
};

void* SaveLoadMagicCasterVisitor::RevertSelectedSpellFunctor_scalar_deleting_dtor(unsigned int flags)
{
	this->SaveLoadMagicCasterVisitor::~SaveLoadMagicCasterVisitor();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_RevertSelectedSpellFunctor_scalar_deleting_dtor

// @f4 0x140de82d0
namespace ns_SaveGameMagicCasterVisitor_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (SaveLoadMagicCasterVisitor, vtable slot 0 is its scalar deleting destructor)
class SaveLoadMagicCasterVisitor
{
public:
	virtual ~SaveLoadMagicCasterVisitor() {}

	void* SaveGameMagicCasterVisitor_scalar_deleting_dtor(unsigned int flags);
};

void* SaveLoadMagicCasterVisitor::SaveGameMagicCasterVisitor_scalar_deleting_dtor(unsigned int flags)
{
	this->SaveLoadMagicCasterVisitor::~SaveLoadMagicCasterVisitor();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_SaveGameMagicCasterVisitor_scalar_deleting_dtor

// @f4 0x140de8320
namespace ns_SaveLoadMagicCasterVisitor_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (SaveLoadMagicCasterVisitor, vtable slot 0 is its scalar deleting destructor)
class SaveLoadMagicCasterVisitor
{
public:
	virtual ~SaveLoadMagicCasterVisitor() {}

	void* SaveLoadMagicCasterVisitor_scalar_deleting_dtor(unsigned int flags);
};

void* SaveLoadMagicCasterVisitor::SaveLoadMagicCasterVisitor_scalar_deleting_dtor(unsigned int flags)
{
	this->SaveLoadMagicCasterVisitor::~SaveLoadMagicCasterVisitor();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_SaveLoadMagicCasterVisitor_scalar_deleting_dtor

// @f4 0x140de84b0  bscore/BSTArray.inl:602
namespace ns_BSTArray_float_BSTSmallArrayHeapAllocator_24_Add {
extern void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable;
extern uint32_t BSTArrayBase_AddUninitialized(void* pThis, void* pFunctor, uint32_t uiCapacity, uint32_t uiElemSize);

struct Functor {
    void* vftable;
    void* ptr;
};

struct Struct {
    uint32_t m_o00;
    uint32_t m_o04;
    void* m_o08;
    uint8_t m_o10[16];
    uint32_t m_o20;
};

uint32_t BSTArray_float_BSTSmallArrayHeapAllocator_24_Add(Struct* pThis, const uint32_t* amValue) {
    Functor functor;
    functor.vftable = &BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable;
    functor.ptr = pThis;
    uint32_t idx = BSTArrayBase_AddUninitialized(&pThis->m_o20, &functor, pThis->m_o00 & 0x7FFFFFFF, 4);
    uint32_t* pData = (pThis->m_o00 & 0x80000000) ? (uint32_t*)&pThis->m_o08 : (uint32_t*)pThis->m_o08;
    uint32_t* pElem = &pData[idx];
    if (pElem) {
        *pElem = *amValue;
    }
    return idx;
}
}   // namespace ns_BSTArray_float_BSTSmallArrayHeapAllocator_24_Add

// @f4 0x140de8520  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BSTEventSink_BSMovementDataChangedEvent {
struct Object;

struct ObjectPointerArray
{
    Object** entries;
    uint32_t capacity;
    uint32_t sizeAtLastAllocation;
    uint32_t count;

    uint32_t BSTArray_Add_BSTEventSink_BSMovementDataChangedEvent(Object* const& object);
};

struct AllocatorDispatch;
extern "C" const AllocatorDispatch BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;

struct HeapAllocationFunctor
{
    const AllocatorDispatch* dispatch;
    ObjectPointerArray* storage;
};

extern "C" uint32_t BSTArrayBase_AddUninitialized(uint32_t* count, HeapAllocationFunctor* allocator,
                                 uint32_t capacity, uint32_t elementSize);

uint32_t ObjectPointerArray::BSTArray_Add_BSTEventSink_BSMovementDataChangedEvent(Object* const& aValue)
{
    const uint32_t available = capacity;
    HeapAllocationFunctor allocator = { &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, this };
    uint32_t index = BSTArrayBase_AddUninitialized(&count, &allocator, available, sizeof(Object*));
    if (index != UINT32_MAX)
    {
        Object** storage = entries;
        Object** slot = storage + index;
        if (slot)
            *slot = aValue;
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTEventSink_BSMovementDataChangedEvent

// @f4 0x140de8580  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BSSubGraphActivationUpdate {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_BSSubGraphActivationUpdate(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSSubGraphActivationUpdate

// @f4 0x140de85e0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_ActorItemEquipped_Event_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_ActorItemEquipped_Event_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_ActorItemEquipped_Event_BSTArrayHeapAllocator_Add

// @f4 0x140de8640  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_ActorKill_Event_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_ActorKill_Event_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_ActorKill_Event_BSTArrayHeapAllocator_Add

// @f4 0x140de86a0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_AssaultCrime_Event_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_AssaultCrime_Event_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_AssaultCrime_Event_BSTArrayHeapAllocator_Add

// @f4 0x140de8700  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_AttachReference_Event_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_AttachReference_Event_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_AttachReference_Event_BSTArrayHeapAllocator_Add

// @f4 0x140de8760  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_DisarmedEvent_Event_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_DisarmedEvent_Event_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_DisarmedEvent_Event_BSTArrayHeapAllocator_Add

// @f4 0x140de87c0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_FactionRankChange_Event_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_FactionRankChange_Event_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_FactionRankChange_Event_BSTArrayHeapAllocator_Add

// @f4 0x140de8820  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_GrandTheftHorse_Event_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_GrandTheftHorse_Event_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_GrandTheftHorse_Event_BSTArrayHeapAllocator_Add

// @f4 0x140de8880  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_MurderCrime_Event_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_MurderCrime_Event_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_MurderCrime_Event_BSTArrayHeapAllocator_Add

// @f4 0x140de88e0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_bhkCharacterMoveFinishEvent {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_bhkCharacterMoveFinishEvent(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_bhkCharacterMoveFinishEvent

// @f4 0x140de8940  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_bhkCharacterStateChangeEvent {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_bhkCharacterStateChangeEvent(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_bhkCharacterStateChangeEvent

// @f4 0x140de89a0  bscore/BSTArray.inl:584
namespace ns_BSTArray_SpellItem_BSTSmallArrayHeapAllocator_8_Add {
// The allocator of a small array: the capacity in the top bit of the first word, then either the inline
// storage or the heap block the entries were moved to.
// src: RTTI (BSTSmallArrayHeapAllocator class template)
template <int InlineBytes>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacityAndStorage;  // 0x00, bit 31 set while the entries are still inline
    union
    {
        void* inlineEntries[InlineBytes / sizeof(void*)];  // 0x08
        void** heapEntries;                                // 0x08
    };
};

typedef BSTSmallArrayHeapAllocator<8> SmallPointerStorage;
typedef BSTArrayAllocatorFunctor<SmallPointerStorage> SmallPointerAllocator;

// An array of up to 1 pointers held inline, growing to a heap block as needed.
class SmallPointerArray : public SmallPointerStorage
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_SpellItem_BSTSmallArrayHeapAllocator_8_Add(SmallPointerArray* array, void* const& aValue)
{
    const uint32_t capacity = array->capacityAndStorage & 0x7fffffff;
    SmallPointerAllocator allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != uint32_t(-1))
    {
        void** entries = array->capacityAndStorage & 0x80000000 ? array->inlineEntries : array->heapEntries;
        new (entries + index) void*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_SpellItem_BSTSmallArrayHeapAllocator_8_Add

// @f4 0x140de8a20  bscore/BSTArray.inl:584
namespace ns_BSTArray_TESPackage_BSScrapArrayAllocator_Add {
// The scrap-heap array allocator (src: RTTI, ??_7?$BSTArrayAllocatorFunctor@VBSScrapArrayAllocator@@@@6B@).
class BSScrapArrayAllocator
{
public:
    ScrapHeap* heap;                 // 0x00
    void** data;                // 0x08
    uint32_t capacity;          // 0x10
};

class ScrapArray : public BSScrapArrayAllocator
{
public:
    uint32_t BSTArray_TESPackage_BSScrapArrayAllocator_Add(void* const* value);

    BSTArrayBase base;          // 0x18
};

// Appends a pointer; returns its index (0xFFFFFFFF on failure).
uint32_t ScrapArray::BSTArray_TESPackage_BSScrapArrayAllocator_Add(void* const* aValue)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, capacity, sizeof(void*));
    if (index != 0xffffffff)
    {
        void** item = data + index;
        if (item)
            *item = *aValue;
    }
    return index;
}
}   // namespace ns_BSTArray_TESPackage_BSScrapArrayAllocator_Add

// @f4 0x140de8a80  bscore/BSTArray.inl:602
namespace ns_BSTArray_BGSObjectInstance_BSScrapArrayAllocator_Add {
extern void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
extern void* BSTArrayBase_IAllocatorFunctor_vftable;
extern uint32_t BSTArrayBase_AddUninitialized(void* a_base, void* a_functor, uint32_t a_capacity, uint32_t a_elemSize);
extern void BGSObjectInstance_ctor(void* a_elem, const void* a_src);

struct Functor {
    void* vftable;
    void* m_allocator;
};

struct Array {
    uint64_t m_o00;
    uint8_t* m_o08;
    uint32_t m_o10;
    uint32_t m_o14;
    uint8_t m_o18[8];
};

uint32_t BSTArray_BGSObjectInstance_BSScrapArrayAllocator_Add(Array* a_this, const void* amValue) {
    Functor functor;
    functor.vftable = &BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    functor.m_allocator = a_this;
    uint32_t idx = BSTArrayBase_AddUninitialized(a_this->m_o18, &functor, a_this->m_o10, 0x10);
    functor.vftable = &BSTArrayBase_IAllocatorFunctor_vftable;
    uint8_t* elem = a_this->m_o08 + (static_cast<uint64_t>(idx) << 4);
    if (elem) {
        BGSObjectInstance_ctor(elem, amValue);
    }
    return idx;
}
}   // namespace ns_BSTArray_BGSObjectInstance_BSScrapArrayAllocator_Add

// @f4 0x140de8b00  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_Add_Actor {
void** BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_Reserve(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_Add_Actor(PointerBlockPool* pool, void* const* arElem)
{
    void** slot = BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_Reserve(pool);
    if (slot)
        *slot = *arElem;
    return pool->count - 1;
}
}   // namespace ns_BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_Add_Actor

// @f4 0x140de8b30  bscore/BSTObjectArena.h:176
char* BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_32_Reserve();

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_32_Add(char* self, char* arElem)
{
    char* result1 = BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_32_Reserve();
    if (result1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arElem);
        *reinterpret_cast<char**>(result1) = value2;
        char* value3 = *reinterpret_cast<char**>(arElem);
        if (value3 != 0) {
            long interlockedIncrement = _InterlockedIncrement(reinterpret_cast<long*>((value3 + 0x28)));
        }
        *reinterpret_cast<char**>(result1) = value3;
    }
    uint32_t value5 = *reinterpret_cast<uint32_t*>((self + 0x38));
    uint32_t value6 = value5 - 1;
    return value6;
}

// @f4 0x140de8b90  bscore/BSTArray.inl:731
namespace ns_BSTArray_float_BSTSmallArrayHeapAllocator_24_AddUninitialized {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x18>, public BSTArrayBase {
public:
    uint32_t BSTArray_float_BSTSmallArrayHeapAllocator_24_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_float_BSTSmallArrayHeapAllocator_24_AddUninitialized()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x18> > functor(this);
    return AddUninitialized(functor, oldCapacity, 4);
}
}   // namespace ns_BSTArray_float_BSTSmallArrayHeapAllocator_24_AddUninitialized

// @f4 0x140de8bd0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTEventSink_BSMovementDataChangedEvent {
struct BSTEventSinkBSMovementDataChangedEvent;  // BSTEventSink<BSMovementDataChangedEvent>

// BSTArray<BSTEventSink<BSMovementDataChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSMovementDataChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSMovementDataChangedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSMovementDataChangedEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTEventSink_BSMovementDataChangedEvent

// @f4 0x140de8c10  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSSubGraphActivationUpdate {
struct BSTEventSinkBSSubGraphActivationUpdate;  // BSTEventSink<BSSubGraphActivationUpdate>

// BSTArray<BSTEventSink<BSSubGraphActivationUpdate>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSSubGraphActivationUpdatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSSubGraphActivationUpdatePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSSubGraphActivationUpdate*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSSubGraphActivationUpdate

// @f4 0x140de8c50  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_ActorItemEquipped {
struct BSTEventSinkActorItemEquipped_Event;  // BSTEventSink<ActorItemEquipped::Event>

// BSTArray<BSTEventSink<ActorItemEquipped::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorItemEquipped_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkActorItemEquipped_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkActorItemEquipped_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_ActorItemEquipped

// @f4 0x140de8c90  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_ActorKill {
struct BSTEventSinkActorKill_Event;  // BSTEventSink<ActorKill::Event>

// BSTArray<BSTEventSink<ActorKill::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorKill_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkActorKill_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkActorKill_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_ActorKill

// @f4 0x140de8cd0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_AssaultCrime {
struct BSTEventSinkAssaultCrime_Event;  // BSTEventSink<AssaultCrime::Event>

// BSTArray<BSTEventSink<AssaultCrime::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkAssaultCrime_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkAssaultCrime_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkAssaultCrime_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_AssaultCrime

// @f4 0x140de8d10  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_AttachReference {
struct BSTEventSinkAttachReference_Event;  // BSTEventSink<AttachReference::Event>

// BSTArray<BSTEventSink<AttachReference::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkAttachReference_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkAttachReference_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkAttachReference_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_AttachReference

// @f4 0x140de8d50  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_DisarmedEvent {
struct BSTEventSinkDisarmedEvent_Event;  // BSTEventSink<DisarmedEvent::Event>

// BSTArray<BSTEventSink<DisarmedEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDisarmedEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkDisarmedEvent_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkDisarmedEvent_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_DisarmedEvent

// @f4 0x140de8d90  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_FactionRankChange {
struct BSTEventSinkFactionRankChange_Event;  // BSTEventSink<FactionRankChange::Event>

// BSTArray<BSTEventSink<FactionRankChange::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFactionRankChange_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkFactionRankChange_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkFactionRankChange_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_FactionRankChange

// @f4 0x140de8dd0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_GrandTheftHorse {
struct BSTEventSinkGrandTheftHorse_Event;  // BSTEventSink<GrandTheftHorse::Event>

// BSTArray<BSTEventSink<GrandTheftHorse::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkGrandTheftHorse_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkGrandTheftHorse_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkGrandTheftHorse_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_GrandTheftHorse

// @f4 0x140de8e10  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_MurderCrime {
struct BSTEventSinkMurderCrime_Event;  // BSTEventSink<MurderCrime::Event>

// BSTArray<BSTEventSink<MurderCrime::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkMurderCrime_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkMurderCrime_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkMurderCrime_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_MurderCrime

// @f4 0x140de8e50  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_bhkCharacterMoveFinishEvent {
struct BSTEventSinkBhkCharacterMoveFinishEvent;  // BSTEventSink<bhkCharacterMoveFinishEvent>

// BSTArray<BSTEventSink<bhkCharacterMoveFinishEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBhkCharacterMoveFinishEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBhkCharacterMoveFinishEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBhkCharacterMoveFinishEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_bhkCharacterMoveFinishEvent

// @f4 0x140de8e90  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_bhkCharacterStateChangeEvent {
struct BSTEventSinkBhkCharacterStateChangeEvent;  // BSTEventSink<bhkCharacterStateChangeEvent>

// BSTArray<BSTEventSink<bhkCharacterStateChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBhkCharacterStateChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBhkCharacterStateChangeEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBhkCharacterStateChangeEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_bhkCharacterStateChangeEvent

// @f4 0x140de8ed0  bscore/BSTArray.inl:731
namespace ns_BSTArray_SpellItem_BSTSmallArrayHeapAllocator_8_AddUninitialized {
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
	uint32_t capacity;
	char pad04[4];
	char local[N];
};

struct SmallArray
{
	BSTSmallArrayHeapAllocator<8> kAlloc;
	BSTArrayBase kBase;
};

uint32_t BSTArray_SpellItem_BSTSmallArrayHeapAllocator_8_AddUninitialized(SmallArray* apThis)
{
	BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> > kFunctor(&apThis->kAlloc);
	return apThis->kBase.AddUninitialized(kFunctor, apThis->kAlloc.capacity & 0x7fffffff, 8);
}
}   // namespace ns_BSTArray_SpellItem_BSTSmallArrayHeapAllocator_8_AddUninitialized

// @f4 0x140de8f10  bscore/BSTArray.inl:731
namespace ns_BSTArray_TESPackage_BSScrapArrayAllocator_AddUninitialized {
struct TESPackage;  // TESPackage
class ScrapHeap;

// BSTArray<TESPackage*, BSScrapArrayAllocator>
struct TESPackagePtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESPackagePtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESPackage*));
}
}   // namespace ns_BSTArray_TESPackage_BSScrapArrayAllocator_AddUninitialized

// @f4 0x140de8f50  bscore/BSTArray.inl:731
namespace ns_BSTArray_BGSObjectInstance_BSScrapArrayAllocator_AddUninitialized {
struct BGSObjectInstance;  // BGSObjectInstance
class ScrapHeap;

// BSTArray<BGSObjectInstance, BSScrapArrayAllocator>
struct BGSObjectInstanceArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSObjectInstanceArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BGSObjectInstance) */);
}
}   // namespace ns_BSTArray_BGSObjectInstance_BSScrapArrayAllocator_AddUninitialized

// @f4 0x140de9010  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSResponse {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSResponse(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSResponse

// @f4 0x140de90a0  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_Begin_BGSBodyPartDefs {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary80(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x80) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x80);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace ns_BSTObjectArena_Begin_BGSBodyPartDefs

// @f4 0x140de9150  bscore/BSTValueEvent.h:412
namespace ns_BSTValueEventSource_PlayerCommandTypeEvent_BroadcastEvent {
extern "C" void  BSSpinLock_Lock(BSSpinLock* pLock, uint32_t uiUnused);
extern "C" void* BSTGlobalEvent_EventSource_PlayerCommandTypeEvent_ctor(void* pOwner, void* pParam);
extern "C" void  BSTEventSource_PlayerCommandTypeEvent_Notify(void* pTarget, void* pParam);

// The lazily created shared object the value is written into.  src: reasoned name
extern "C" void* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCommandTypeEvent;
extern "C" char  BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerCommandTypeEvent[];
extern "C" char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

// The state block this update runs on: a value, its enable flag and the lock.
// src: reasoned name
struct StateBlock
{
    uint8_t    m_auGap00[0x08];
    uint32_t   m_uiValue08;   // +0x08
    uint8_t    m_ucEnabled0c; // +0x0c
    uint8_t    m_auGap0d[0x03];
    BSSpinLock m_lock;        // +0x10
};

// What the shared object stores: a value and whether it is set.  src: reasoned name
struct SetParam
{
    int32_t m_iValue;     // +0x00
    bool    m_bEnabled;   // +0x04
};

// Returns the shared object, creating it on first use.  src: reasoned name
static __forceinline void* GetSharedTarget()
{
    void* pTarget = BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCommandTypeEvent;
    if (pTarget == 0)
    {
        pTarget = BSTGlobalEvent_EventSource_PlayerCommandTypeEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerCommandTypeEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCommandTypeEvent = pTarget;
    }
    return pTarget;
}

// Drops one reference from the lock, clearing the owner with the last count.
// src: reasoned name (the layout matches BSSpinLock.h)
static __forceinline void Unlock(BSSpinLock* pLock)
{
    uint32_t uiOldCount = pLock->lockCount;
    uint32_t uiNewCount = uiOldCount - 1;
    if (uiNewCount == 0)
    {
        pLock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&pLock->lockCount, uiNewCount, uiOldCount);
    }
    else
    {
        _InterlockedDecrement((long*)&pLock->lockCount);
    }
}

// Publishes the state value to the shared object under the lock.  src: reasoned name
void BSTValueEventSource_PlayerCommandTypeEvent_BroadcastEvent(StateBlock* self)
{
    BSSpinLock* pLock = &self->m_lock;
    BSSpinLock_Lock(pLock, 0);

    if (self->m_ucEnabled0c != 0)
    {
        SetParam param;
        param.m_iValue = self->m_uiValue08;
        param.m_bEnabled = true;
        BSTEventSource_PlayerCommandTypeEvent_Notify((char*)GetSharedTarget() + 0x10, &param);
    }
    else
    {
        SetParam param;
        param.m_bEnabled = false;
        BSTEventSource_PlayerCommandTypeEvent_Notify((char*)GetSharedTarget() + 0x10, &param);
    }

    if (pLock != 0)
        Unlock(pLock);
}
}   // namespace ns_BSTValueEventSource_PlayerCommandTypeEvent_BroadcastEvent

// @f4 0x140de9220  game/ai/Actor.h:2325
// Does nothing (an empty override or callback).
void Actor_CheckTempModifiers()
{
}

// @f4 0x140de9230  bscore/BSTArray.inl:1188
namespace ns_BSTArray_float_BSTSmallArrayHeapAllocator_24_Clear {
// BSTArray_float_BSTSmallArrayHeapAllocator_24_Clear: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
};

struct SmallArray {
    void BSTArray_float_BSTSmallArrayHeapAllocator_24_Clear(bool a_freeMemory);

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 20
};

void SmallArray::BSTArray_float_BSTSmallArrayHeapAllocator_24_Clear(bool abFreeMemory)
{
    if (allocator.Data()) {
        if (abFreeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_float_BSTSmallArrayHeapAllocator_24_Clear

// @f4 0x140de9270  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_ActorCPMEvent_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkActorCPMEvent;  // BSTEventSink<ActorCPMEvent>

// BSTArray<BSTEventSink<ActorCPMEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorCPMEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkActorCPMEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_ActorCPMEvent_BSTArrayHeapAllocator_Clear

// @f4 0x140de92a0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_BGSFootstepEvent_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkBGSFootstepEvent;  // BSTEventSink<BGSFootstepEvent>

// BSTArray<BSTEventSink<BGSFootstepEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSFootstepEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBGSFootstepEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_BGSFootstepEvent_BSTArrayHeapAllocator_Clear

// @f4 0x140de92d0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_ActorItemEquipped {
struct BSTEventSinkActorItemEquipped_Event;  // BSTEventSink<ActorItemEquipped::Event>

// BSTArray<BSTEventSink<ActorItemEquipped::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorItemEquipped_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkActorItemEquipped_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_ActorItemEquipped

// @f4 0x140de9300  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_ActorKill_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkActorKill_Event;  // BSTEventSink<ActorKill::Event>

// BSTArray<BSTEventSink<ActorKill::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorKill_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkActorKill_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_ActorKill_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140de9330  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_AssaultCrime_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkAssaultCrime_Event;  // BSTEventSink<AssaultCrime::Event>

// BSTArray<BSTEventSink<AssaultCrime::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkAssaultCrime_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkAssaultCrime_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_AssaultCrime_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140de9360  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_AttachReference_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkAttachReference_Event;  // BSTEventSink<AttachReference::Event>

// BSTArray<BSTEventSink<AttachReference::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkAttachReference_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkAttachReference_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_AttachReference_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140de9390  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_DisarmedEvent_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkDisarmedEvent_Event;  // BSTEventSink<DisarmedEvent::Event>

// BSTArray<BSTEventSink<DisarmedEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDisarmedEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkDisarmedEvent_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_DisarmedEvent_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140de93c0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_FactionRankChange {
struct BSTEventSinkFactionRankChange_Event;  // BSTEventSink<FactionRankChange::Event>

// BSTArray<BSTEventSink<FactionRankChange::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFactionRankChange_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkFactionRankChange_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_FactionRankChange

// @f4 0x140de93f0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_GrandTheftHorse_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkGrandTheftHorse_Event;  // BSTEventSink<GrandTheftHorse::Event>

// BSTArray<BSTEventSink<GrandTheftHorse::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkGrandTheftHorse_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkGrandTheftHorse_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_GrandTheftHorse_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140de9420  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_MurderCrime_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkMurderCrime_Event;  // BSTEventSink<MurderCrime::Event>

// BSTArray<BSTEventSink<MurderCrime::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkMurderCrime_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkMurderCrime_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_MurderCrime_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140de9450  bscore/BSTArray.inl:1188
struct EntryArray
{
    void* entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;
};

void BSTArrayHeapAllocator_Deallocate(EntryArray* array);

void BSTArray_Clear_PerkValueEvents(EntryArray* array, bool releaseStorage)
{
    if (array->entries)
    {
        if (releaseStorage)
            BSTArrayHeapAllocator_Deallocate(array);
        array->count = 0;
    }
}

// @f4 0x140de9480  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_MovementMessageUpdateRequestImmediate {
struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_MovementMessageUpdateRequestImmediate

// @f4 0x140de94b0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_bhkCharacterStateChangeEvent {
struct BSTEventSinkBhkCharacterStateChangeEvent;  // BSTEventSink<bhkCharacterStateChangeEvent>

// BSTArray<BSTEventSink<bhkCharacterStateChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBhkCharacterStateChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBhkCharacterStateChangeEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_bhkCharacterStateChangeEvent

// @f4 0x140de94e0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_SpellItem_BSTSmallArrayHeapAllocator_8_Clear {
// BSTArray_SpellItem_BSTSmallArrayHeapAllocator_8_Clear: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
};

struct SmallArray {
    void BSTArray_SpellItem_BSTSmallArrayHeapAllocator_8_Clear(bool a_freeMemory);

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 10
};

void SmallArray::BSTArray_SpellItem_BSTSmallArrayHeapAllocator_8_Clear(bool abFreeMemory)
{
    if (allocator.Data()) {
        if (abFreeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_SpellItem_BSTSmallArrayHeapAllocator_8_Clear

// @f4 0x140de9520  bscore/BSTArray.inl:1188
namespace ns_BSTArray_TESPackage_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_TESPackage_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_TESPackage_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_TESPackage_BSScrapArrayAllocator_Clear

// @f4 0x140de9550  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSPathingRequest {
// A reference-counted object: vtable at +0x00, count at +0x08.
// src: reasoned name
struct BSPathingRequest {
    virtual void Delete(int freeMemory);
    long uiRefCount;   // +0x08
};

// One 0x10-byte slot in the tracked array; the object is at +0x08.
// src: reasoned name
struct Slot {
    uint64_t  pad000;
    BSPathingRequest* object;   // +0x08
};

// The owner holding the tracked array at +0x08 and its count at +0x18.
// src: reasoned name
struct Owner {
    uint64_t pad000;
    Slot*    slots;     // +0x08
    uint64_t pad010;
    uint32_t count;     // +0x18
};

extern "C" void BSScrapArrayAllocator_Deallocate(Owner* self);

// Releases every tracked object and optionally frees the array.
// src: reasoned name
void BSTArray_Clear_BSPathingRequest(Owner* self, bool abFreeMemory)
{
    if (self->slots != NULL)
    {
        uint32_t count = self->count;
        Slot* slots = self->slots;
        for (uint32_t i = 0; i < count; ++i)
        {
            BSPathingRequest* object = slots[i].object;
            if (object != NULL && _InterlockedDecrement(&object->uiRefCount) == 0)
                object->Delete(1);
        }

        if (abFreeMemory)
            BSScrapArrayAllocator_Deallocate(self);

        self->count = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSPathingRequest

// @f4 0x140de95d0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSPathingSolution_BSTSmartPointer {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, uint32_t*) throw();

void BSPathingSolution_dtor(BSPathingSolution*) throw();


struct PathSolutionPtr {
    BSPathingSolution* ptr;
    ~PathSolutionPtr() throw()
    {
        BSPathingSolution* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(p, false);
        }
    }
};

struct SolutionTuple {
    BSPathingSolution* key;
    PathSolutionPtr value;
};

template <class T, class Allocator>
struct BSTArrayBody : public Allocator {
    uint32_t size;      // 0x18
    void BSTArray_Clear_BSTTuple_BSPathingSolution(bool abFreeMemory);
};

// src: PC_PDB_2019 0x140de95d0
template <class T, class Allocator>
void BSTArrayBody<T, Allocator>::BSTArray_Clear_BSTTuple_BSPathingSolution(bool abFreeMemory)
{
    if (this->data)
    {
        uint32_t count = size;
        if (count)
        {
            T* items = (T*)this->data;
            for (uint32_t i = 0; i < count; i++)
                items[i].~T();
        }
        if (abFreeMemory)
            this->Deallocate();
        size = 0;
    }
}

template struct BSTArrayBody<SolutionTuple, BSScrapArrayAllocator>;
}   // namespace ns_BSTArray_Clear_BSPathingSolution_BSTSmartPointer

// @f4 0x140de9690  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_IMovementPlayIdleResult {
// One 16-byte slot of the list; the live object is its second word.
// src: reasoned name
struct ListEntry {
    uint64_t unused00; // +0x00
    void* object;      // +0x08
};

// A growable list of objects that owns its heap block.  src: reasoned name
struct ObjectList {
    void* heap;        // +0x00
    ListEntry* data;   // +0x08
    uint32_t capacity; // +0x10
    uint8_t pad14[4];
    uint32_t count;    // +0x18

    void Clear(bool freeMemory);
};

// The object's fourth vtable slot reports whether it is still wanted; the first
// is its deleting destructor.  src: reasoned name
typedef int (*IsWantedFn)(void* object);
typedef void (*DeleteObjectFn)(void* object, int flags);

// Releases the list's heap block.  src: reasoned name
extern "C" void BSScrapArrayAllocator_Deallocate(void* list);

// Deletes every object the list still holds, then optionally releases the
// storage and resets the count.  src: reasoned name
void ObjectList::Clear(bool abFreeMemory)
{
    ListEntry* entries = data;
    if (entries == NULL)
        return;

    uint32_t n = count;
    for (uint32_t i = 0; i < n; ++i) {
        void* object = entries[i].object;
        if (object != NULL && !((IsWantedFn)(*(void***)object)[3])(object)) {
            delete reinterpret_cast<IMovementPlayIdleResult*>(object);
        }
    }

    if (abFreeMemory)
        BSScrapArrayAllocator_Deallocate(this);

    count = 0;
}
}   // namespace ns_BSTArray_Clear_IMovementPlayIdleResult

// @f4 0x140de9730  bscore/BSTArray.inl:1188
namespace ns_BSTArray_IDLE_REPLAY_DELAY_BSTSmallArrayHeapAllocator_16_Clear {
struct Object
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* pointer;
    uint8_t unknown010[0x8];
    uint32_t value;
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(Object* object);

void BSTArray_IDLE_REPLAY_DELAY_BSTSmallArrayHeapAllocator_16_Clear(Object* object, bool abFreeMemory)
{
    void* target = (object->flags & 0x80000000) != 0 ? (void*)&object->pointer : object->pointer;
    if (target != NULL)
    {
        if (abFreeMemory)
        {
            BSTSmallArrayHeapAllocatorCore_Deallocate(object);
        }
        object->value = 0;
    }
}
}   // namespace ns_BSTArray_IDLE_REPLAY_DELAY_BSTSmallArrayHeapAllocator_16_Clear

// @f4 0x140de9770  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_AnimationSpeedInformationTypes_RequestedSpeed_BSScrapArrayAllocator {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_AnimationSpeedInformationTypes_RequestedSpeed_BSScrapArrayAllocator(bool enable);
};

void NiCamera::BSTArray_Clear_AnimationSpeedInformationTypes_RequestedSpeed_BSScrapArrayAllocator(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_Clear_AnimationSpeedInformationTypes_RequestedSpeed_BSScrapArrayAllocator

// @f4 0x140de97a0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BGSObjectInstance_BSScrapArrayAllocator_Clear {
class NiRefObject {
public:
    virtual void DeleteThis(uint32_t flags);

    volatile long refCount;
};

// A counted pointer.  src: modding community (NiPointer)
class NiObjectPointer {
public:
    ~NiObjectPointer() {
        NiRefObject* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            held->DeleteThis(1);
        }
    }

    NiRefObject* object;
};

struct PointerEntry {
    uint64_t key;
    NiObjectPointer object;
};

struct PointerEntryArray;
void BSScrapArrayAllocator_Deallocate(PointerEntryArray* array);

struct PointerEntryArray {
    void BSTArray_BGSObjectInstance_BSScrapArrayAllocator_Clear(bool freeMemory);

    uint64_t unk00;
    PointerEntry* data;
    uint32_t capacity;
    uint32_t unk14;
    uint32_t size;
};

// Releases every entry, optionally frees the storage, and empties the array.
void PointerEntryArray::BSTArray_BGSObjectInstance_BSScrapArrayAllocator_Clear(bool abFreeMemory) {
    PointerEntry* entry = data;
    if (entry) {
        uint32_t count = size;
        if (count) {
            size_t remaining = count;
            do {
                entry->~PointerEntry();
                ++entry;
            } while (--remaining);
        }
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BGSObjectInstance_BSScrapArrayAllocator_Clear

// @f4 0x140de9820  bscore/BSTArray.inl:1188
namespace ns_BSTArray_EquippedWeapon_BSScrapArrayAllocator_Clear {
// The reference type released through vtable slot 1.  src: reasoned name
class NiRefObject {
public:
    virtual void Slot0();
    virtual void Release();  // vtable slot 1

    long m_uiRefCount;  // +0x08
};

// The reference type deleted through vtable slot 0 with a flag.  src: reasoned name
class TBO_InstanceData {
public:
    virtual void DeleteThis(int32_t flags);  // vtable slot 0

    long uiRefCount;  // +0x08
};

// One entry of the managed array.  src: reasoned name
struct ManagedElement {
    TBO_InstanceData* m_pB;   // +0x00
    uint8_t m_pad08[0x10];
    NiRefObject* m_pA;   // +0x18
};

// The managed array: the block at +0x08 and the element count at +0x18.
// src: reasoned name
struct ManagedArray {
    uint8_t m_pad00[8];
    void* m_pData;      // +0x08
    uint8_t m_pad10[8];
    uint32_t m_uiCount; // +0x18
};

// Releases the block that holds the array's elements.  src: reasoned name
extern "C" void BSScrapArrayAllocator_Deallocate(void* array);

// Releases one reference-counted object through slot 1.  src: reasoned name
static __forceinline void ReleaseRefA(NiRefObject* ref)
{
    if (ref != NULL) {
        long remaining = _InterlockedDecrement(&ref->m_uiRefCount);
        if (remaining == 0)
            ref->Release();
    }
}

// Releases one reference-counted object through slot 0 with the deleting flag.
// src: reasoned name
static __forceinline void ReleaseRefB(TBO_InstanceData* ref)
{
    if (ref != NULL) {
        long remaining = _InterlockedDecrement(&ref->uiRefCount);
        if (remaining == 0)
            ref->DeleteThis(1);
    }
}

// Drops every element's references, optionally releases the block and clears
// the element count.  src: reasoned name
void ClearArray(ManagedArray* self, bool abFreeMemory)
{
    void* data = self->m_pData;
    if (data == NULL)
        return;

    uint32_t count = self->m_uiCount;
    if (count != 0) {
        size_t remaining = count;
        ManagedElement* element = (ManagedElement*)((char*)data + 8);
        do {
            ReleaseRefA(element->m_pA);
            ReleaseRefB(element->m_pB);
            element = (ManagedElement*)((char*)element + 0x28);
        } while (--remaining);
    }

    if (abFreeMemory)
        BSScrapArrayAllocator_Deallocate(self);

    self->m_uiCount = 0;
}
}   // namespace ns_BSTArray_EquippedWeapon_BSScrapArrayAllocator_Clear

// @f4 0x140de98b0  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_Clear {
struct Block {
    void* items[32];
    Block* next;
};

struct BlockList {
    uint64_t field_00;
    Block* head;
    Block** headSlot;
    Block* current;
    Block* freeList;
    void** field_28;
    void** cursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(BlockList* list, Block* block);

inline void DiscardBlock(BlockList* list, Block* block, Block* next, bool release)
{
    if (block == list->current) {
        list->field_28 = 0;
        list->cursor = 0;
        list->headSlot = &list->head;
        list->current = 0;
    } else {
        list->cursor = reinterpret_cast<void**>(next);
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(list, block);
    } else {
        block->next = list->freeList;
        list->freeList = list->head;
    }
    list->head = next;
}

// Releases the chained blocks of a list, optionally freeing them.
void BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_Clear(BlockList* list, bool abFreeMemory)
{
    if (list->count != 0) {
        do {
            Block* block = list->head;
            list->cursor += 1;
            if (list->cursor >= block->items + 32)
                DiscardBlock(list, block, block->next, abFreeMemory);
            --list->count;
        } while (list->count != 0);
    }
    if (list->head != 0) {
        do {
            DiscardBlock(list, list->head, list->head->next, abFreeMemory);
        } while (list->head != 0);
    }
    list->current = 0;
    list->field_28 = 0;
    list->cursor = 0;
    list->headSlot = &list->head;
    if (abFreeMemory) {
        while (list->freeList != 0) {
            Block* next = list->freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(list, list->freeList);
            list->freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_Clear

// @f4 0x140de9a00  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_BSFixedString_float {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct Item {
    void* str;
    uint64_t unk08;

    ~Item() {
        BSFixedString_dtor(this);
    }
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Destroys remaining 16-byte items and clears or frees backing queue pages.
// src: reasoned name
void ChunkQueue::Clear(bool abFreeMemory) {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, abFreeMemory);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, abFreeMemory);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (abFreeMemory) {
        while (freeList != NULL) {
            Page* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_BSFixedString_float

// @f4 0x140de9b50  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_32_Clear {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refCount;

    void DecRef() {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

struct TargetObj {
    uint8_t pad[0x20];
    NiRefObject ref;
};

struct Item {
    TargetObj* ptr;

    ~Item() {
        TargetObj* p = ptr;
        if (p) {
            p->ref.DecRef();
        }
    }
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Releases remaining handle-ref items and clears or frees backing queue pages.
// src: reasoned name
void ChunkQueue::Clear(bool abFreeMemory) {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, abFreeMemory);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, abFreeMemory);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (abFreeMemory) {
        while (freeList != NULL) {
            Page* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_32_Clear

// @f4 0x140de9cc0  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_BGSBodyPartDefs {
extern "C" void ScrapHeap_Deallocate(void* alloc, void* page);

struct Page {
    uint32_t items[32];
    Page* next;
};

struct ChunkQueue {
    void* alloc;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    uint32_t* headPtr;
    uint32_t* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            ScrapHeap_Deallocate(alloc, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Clears queued uint32 entries and optionally frees active and free-list pages.
// src: reasoned name
void ChunkQueue::Clear(bool abFreeMemory) {
    while (count != 0) {
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, abFreeMemory);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, abFreeMemory);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (abFreeMemory) {
        while (freeList != NULL) {
            Page* next = freeList->next;
            ScrapHeap_Deallocate(alloc, freeList);
            freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_BGSBodyPartDefs

// @f4 0x140de9e20  game/ai/AIProcess.h:1285
namespace ns_AIProcess_ClearArchetypeChangeType {
class AIProcess;
void AIProcess_SetArchetypeChangeType(void*, uint8_t*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void AIProcess_ClearArchetypeChangeType(AIProcess* self)
{
    uint8_t l38;
    l38 = 0x0;
    AIProcess_SetArchetypeChangeType(self, &l38);
}
}   // namespace ns_AIProcess_ClearArchetypeChangeType

// @f4 0x140de9f40  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_ClearFront {
// BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_ClearFront: drops the oldest slot of a pool that keeps its slots in linked blocks of 32. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[32];
    SlotBlock* next;
};

struct SlotPool
{
    void BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_ClearFront(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(SlotPool* pool, SlotBlock* block);

void SlotPool::BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_ClearFront(bool abFreeMemory)
{
    ++readCursor;
    if (readCursor >= head->slots + 32)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (abFreeMemory)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace ns_BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_ClearFront

// @f4 0x140de9fd0  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_BSFixedString_float {
struct BSFixedString
{
    uint8_t unknown000[0x10];
    ~BSFixedString();
};

struct Object
{
    uint8_t unknown000[0x8];
    BSFixedString* strings;
    uint8_t unknown010[0x20];
    BSFixedString* cursor;
    uint32_t count;
};

void BSTObjectArena_RemoveHeadPage_BSFixedString_float(Object* object, bool flag);

void BSTObjectArena_ClearFront_BSFixedString_float(Object* object, bool abFreeMemory)
{
    object->cursor->~BSFixedString();
    ++object->cursor;
    if (object->cursor >= object->strings + 32)
        BSTObjectArena_RemoveHeadPage_BSFixedString_float(object, abFreeMemory);
    --object->count;
}
}   // namespace ns_BSTObjectArena_ClearFront_BSFixedString_float

// @f4 0x140dea020  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_32_ClearFront {
class NiRefObject
{
public:
    virtual void unknown000();
    virtual void DeleteThis();

    long m_uiRefCount;
};

struct Inner
{
    uint8_t unknown000[0x20];
    NiRefObject counted;
};

struct Object
{
    uint8_t unknown000[0x8];
    Inner** base;
    uint8_t unknown010[0x20];
    Inner** cursor;
    uint32_t count;
};

void BSTObjectArena_RemoveHeadPage_NiPointer_Actor(Object* object, bool flag);

void BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_32_ClearFront(Object* object, bool abFreeMemory)
{
    Inner* inner = *object->cursor;
    if (inner != NULL)
    {
        NiRefObject* counted = &inner->counted;
        if ((_InterlockedDecrement(&counted->m_uiRefCount) & 0x3FF) == 0)
            counted->DeleteThis();
    }
    Inner** base = object->base;
    ++object->cursor;
    if (object->cursor >= base + 32)
        BSTObjectArena_RemoveHeadPage_NiPointer_Actor(object, abFreeMemory);
    --object->count;
}
}   // namespace ns_BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_32_ClearFront

// @f4 0x140dea090  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_BGSBodyPartDefs {

// The page allocator of an object arena: aligned pages from the scrap heap.  src: modding community (Buffout 4 PDB)
template <uint32_t ALIGN>
class BSTObjectArenaScrapAlignAlloc {
public:
    void Deallocate(void* block) { heap->Deallocate(block); }

    ScrapHeap* heap;  // src: reasoned (the pointer the free call is made on)
};

// A stand-in for BGSBodyPartDefs::LIMB_ENUM (4 bytes, read from the page size).  src: reasoned
struct BGSBodyPartDefs_LIMB_ENUMItem {
    uint8_t bytes[0x4];
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: modding community (Buffout 4 PDB)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void ClearFront(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Drops the front item (it needs no destructor); past the end of the first page, removes that page (RemoveHeadPage,
// with the page's link address kept).  src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<BGSBodyPartDefs_LIMB_ENUMItem, BSTObjectArenaScrapAlignAlloc<16>, 32>::ClearFront(bool abFreeMemory)
{
    ++front;
    Page* page = head;
    Page** link = &page->next;
    if (front >= reinterpret_cast<BGSBodyPartDefs_LIMB_ENUMItem*>(link)) {
        Page* next = *link;
        if (page == last) {
            tail = &head;
            back = 0;
            front = 0;
            last = 0;
        } else {
            front = next->items;
        }
        if (abFreeMemory) {
            Deallocate(page);
            head = next;
        } else {
            *link = freePages;
            freePages = head;
            head = next;
        }
    }
    --size;
}
}   // namespace ns_BSTObjectArena_ClearFront_BGSBodyPartDefs

// @f4 0x140dea170  shared/tesforms/character/TESNPC.h:353
namespace ns_TESNPC_ComputeDefaultPackage {
class Actor;
class TESNPC;
void* TESNPC_GetDefaultPackList(void*);
void TESNPC_ComputePackage(void*, void*, void*);

void TESNPC_ComputeDefaultPackage(TESNPC* object, Actor* apActor)
{
    TESNPC_ComputePackage(object, apActor, TESNPC_GetDefaultPackList(object));
}
}   // namespace ns_TESNPC_ComputeDefaultPackage

// @f4 0x140dea210  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_BSResponse {
struct RefCounted
{
    uint8_t unknown000[8];
    long refCount;
};

struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
    void* unknown010;
};

void BSFixedString_ctor_2(TargetObject* object, void* context);

extern "C" long _InterlockedIncrement(long* addend);

void BSTScatterTableKernel_ConstructEntry_BSResponse(TargetObject* apEntry, void* apNext, void* aKey, RefCounted** aValue)
{
    if (apEntry == NULL)
        return;
    BSFixedString_ctor_2(apEntry, aKey);
    apEntry->unknown008 = *aValue;
    if (*aValue != NULL)
        _InterlockedIncrement(&(*aValue)->refCount);
    apEntry->unknown010 = apNext;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BSResponse

// @f4 0x140dea260  bssystem/bstcreatefactory.h:79
namespace ns_BSTCreateFactoryManager_unsigned_int_BSPathingRequest_64_Create {
class BSFixedString;
class FactoryManager;

FactoryManager* BSTSingletonImplicit_QInstance_BSPathingRequest();
FactoryCreator* BSTFactoryManager_GetFactory_BSPathingRequest(FactoryManager* manager, const BSFixedString& name);

// src: reasoned name (singleton creator table lookup by name, then the creator's Create slot)
void* CreateByName(const BSFixedString& arIdentifier)
{
    void* result = 0;
    FactoryCreator* creator = BSTFactoryManager_GetFactory_BSPathingRequest(BSTSingletonImplicit_QInstance_BSPathingRequest(), arIdentifier);
    if (creator)
        result = creator->Create();
    return result;
}
}   // namespace ns_BSTCreateFactoryManager_unsigned_int_BSPathingRequest_64_Create

// @f4 0x140dea300  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSResponse {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSResponse(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSResponse

// @f4 0x140dea360  bscore/bstsingleton.h:225
namespace ns_BSTSingletonSDMOpStaticBuffer_DefaultMessageMap_Destroy {
void BSTScatterTableBase_dtor_BSTFreeListElem(char*);
extern char BSTFreeList_vftable_ActorMovementMessageMap[];
extern char* BSTSingletonSDMBase_pinstanceS_DefaultMessageMap;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void BSTSingletonSDMOpStaticBuffer_DefaultMessageMap_Destroy(char* apPtr)
{
    BSTSingletonSDMBase_pinstanceS_DefaultMessageMap = 0;
    BSTScatterTableBase_dtor_BSTFreeListElem((apPtr + 0x220));
    *reinterpret_cast<char**>(apPtr) = BSTFreeList_vftable_ActorMovementMessageMap;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_DefaultMessageMap_Destroy

// @f4 0x140dea3e0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_ActorItemEquipped {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_ActorItemEquipped()
{
}
}   // namespace ns_BSTArray_DestructItems_ActorItemEquipped

// @f4 0x140dea3f0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_ActorKill()
{
}

// @f4 0x140dea400  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_AssaultCrime {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_AssaultCrime()
{
}
}   // namespace ns_BSTArray_DestructItems_AssaultCrime

// @f4 0x140dea410  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_AttachReference {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_AttachReference()
{
}
}   // namespace ns_BSTArray_DestructItems_AttachReference

// @f4 0x140dea420  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_DisarmedEvent()
{
}

// @f4 0x140dea430  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_FactionRankChange()
{
}

// @f4 0x140dea440  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_GrandTheftHorse {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_GrandTheftHorse()
{
}
}   // namespace ns_BSTArray_DestructItems_GrandTheftHorse

// @f4 0x140dea450  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_MurderCrime {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_MurderCrime()
{
}
}   // namespace ns_BSTArray_DestructItems_MurderCrime

// @f4 0x140dea460  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_bhkCharacterMoveFinishEvent {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_bhkCharacterMoveFinishEvent()
{
}
}   // namespace ns_BSTArray_DestructItems_bhkCharacterMoveFinishEvent

// @f4 0x140dea470  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_bhkCharacterStateChangeEvent()
{
}

// @f4 0x140dea480  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_SpellItem_BSTSmallArrayHeapAllocator_8_DestructItems()
{
}

// @f4 0x140dea490  bscore/BSTArray.inl:1452
namespace ns_BSTArray_TESPackage_BSScrapArrayAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_TESPackage_BSScrapArrayAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_TESPackage_BSScrapArrayAllocator_DestructItems

// @f4 0x140dea4a0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_BSPathingRequest {
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    long refCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer()
    {
        T* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }
    T* ptr;
};

template<class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

typedef BSTTuple<BSPathingRequest*, BSTSmartPointer<BSPathingRequest> > RequestEntry;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x140dea4a0
void BSTArray<RequestEntry, BSScrapArrayAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    RequestEntry* first = static_cast<RequestEntry*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i)
        first[i].~RequestEntry();
}
}   // namespace ns_BSTArray_DestructItems_BSPathingRequest

// @f4 0x140dea4f0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_BSPathingSolution {
// src: reasoned name. Destroys a run of 16-byte entries of a scrap-allocator array (data at +8): each entry's
// intrusive smart pointer (+8) drops its reference, and the last reference destroys and frees the object.

extern int MemoryManager_Instance_uiinitFence;               // MemoryManager singleton init state
extern MemoryManager MemoryManager_Instance_cbuffer;     // MemoryManager singleton
void MemoryManager_UpdateInitState(MemoryManager* singleton, int* state);

struct SharedData;
void BSPathingSolution_dtor(SharedData* data) throw();   // ~SharedData

struct SharedData
{
    ~SharedData() { BSPathingSolution_dtor(this); }
    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(block, false);
    }

    long refCount;   // 00
};

template <class T>
struct BSTSmartPointer
{
    ~BSTSmartPointer()
    {
        T* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }

    T* ptr;
};

struct Entry
{
    void* key;                            // 00
    BSTSmartPointer<SharedData> data;     // 08
};

struct EntryScrapArray
{
    void DestroyItems(uint32_t index, uint32_t count);

    void* heap;     // 00
    Entry* data;    // 08
};

void EntryScrapArray::DestroyItems(uint32_t aiStartIndex, uint32_t aiCount)
{
    Entry* item = data + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i) {
        item->~Entry();
        ++item;
    }
}
}   // namespace ns_BSTArray_DestructItems_BSPathingSolution

// @f4 0x140dea580  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_IMovementPlayIdleResult {
class IMovementPlayIdleResult {
public:
    virtual ~IMovementPlayIdleResult();
    virtual void GetResult() = 0;
    virtual unsigned IncRef() = 0;
    virtual unsigned DecRef() = 0;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer() {
        T* previous = pPtr;
        if (previous && previous->DecRef() == 0)
            delete previous;
    }
    T* pPtr;
};

template <class Key, class Value>
struct BSTTuple {
    Key first;
    Value second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

typedef BSTTuple<IMovementPlayIdleResult*, BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount> > IdleEntry;

template <>
// src: PC_PDB_2019 0x140dea580
void BSTArray<IdleEntry, BSScrapArrayAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount) {
    IdleEntry* first = static_cast<IdleEntry*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i)
        first[i].~IdleEntry();
}
}   // namespace ns_BSTArray_DestructItems_IMovementPlayIdleResult

// @f4 0x140dea610  bscore/BSTArray.inl:1452
namespace ns_BSTArray_BGSObjectInstance_BSScrapArrayAllocator_DestructItems {
class TESBoundObject;
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long refCount;
};

class BGSObjectInstance {
public:
    TESBoundObject* object;
    TBO_InstanceData* instanceData;

    ~BGSObjectInstance()
    {
        TBO_InstanceData* instance = instanceData;
        if (instance && _InterlockedDecrement(&instance->refCount) == 0)
            delete instance;
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x140dea610
void BSTArray<BGSObjectInstance, BSScrapArrayAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    BGSObjectInstance* first = static_cast<BGSObjectInstance*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i)
        first[i].~BGSObjectInstance();
}
}   // namespace ns_BSTArray_BGSObjectInstance_BSScrapArrayAllocator_DestructItems

// @f4 0x140dea660  bscore/BSTArray.inl:1452
namespace ns_BSTArray_EquippedWeapon_BSScrapArrayAllocator_DestructItems {
struct TBO_InstanceData
{
    virtual void Destroy(uint32_t flags) throw();
    volatile long refCount;     // 0x08
};

struct NiRefObject
{
    virtual void Unknown00() throw();
    virtual void Release() throw();
    volatile long refCount;     // 0x08
};

struct PtrA
{
    TBO_InstanceData* object;
    ~PtrA() throw()
    {
        TBO_InstanceData* p = object;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
            p->Destroy(1);
    }
};

struct PtrB
{
    NiRefObject* object;
    ~PtrB() throw()
    {
        NiRefObject* p = object;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
            p->Release();
    }
};

struct Element
{
    uint64_t pad00;
    PtrA first;       // 0x08
    uint64_t pad10[2];
    PtrB second;      // 0x20
};

struct Array
{
    uint64_t pad00;
    Element* data;    // 0x08

    void BSTArray_EquippedWeapon_BSScrapArrayAllocator_DestructItems(uint32_t first, uint32_t count);
};

void Array::BSTArray_EquippedWeapon_BSScrapArrayAllocator_DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
{
    Element* element = &data[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i)
        element[i].~Element();
}
}   // namespace ns_BSTArray_EquippedWeapon_BSScrapArrayAllocator_DestructItems

// @f4 0x140dea870  gamebryo/corelibs/nimain/NiQuaternion.inl:196
struct NiQuaternion;

struct NiQuaternion
{
    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
    void FromAngleAxisZ(float amount);
};

float cosf_2(float);
float sinf_2(float);

void NiQuaternion::FromAngleAxisZ(float amount)
{
    float scale;

    scale = sinf_2(amount * 0.5f);
    m_fZ = scale;
    scale = cosf_2(amount * 0.5f);
    m_fX = 0.0f;
    m_fY = 0.0f;
    m_fW = scale;
}

// @f4 0x140dea8d0  game/ai/Actor.h:1331
namespace ns_Actor_GetAcrobatics {
extern float real_3f800000;

float Actor_GetAcrobatics()
{
    return real_3f800000;
}
}   // namespace ns_Actor_GetAcrobatics

// @f4 0x140dea8e0  game/ai/Actor.h:1805
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    long long unk88;
    long long unk90;
    long long unk98;
    long long unka0;
    long long unka8;
    long long unkb0;
    long long unkb8;
    long long unkc0;
    long long unkc8;
    long long unkd0;
    long long unkd8;
    long long unke0;
    long long unke8;
    long long unkf0;
    long long unkf8;
    long long unk100;
    long long unk108;
    long long unk110;
    long long unk118;
    long long unk120;
    long long unk128;
    long long unk130;
    long long unk138;
    long long unk140;
    long long unk148;
    long long unk150;
    long long unk158;
    long long unk160;
    long long unk168;
    long long unk170;
    long long unk178;
    long long unk180;
    long long unk188;
    long long unk190;
    long long unk198;
    long long unk1a0;
    long long unk1a8;
    long long unk1b0;
    long long unk1b8;
    long long unk1c0;
    long long unk1c8;
    long long unk1d0;
    long long unk1d8;
    long long unk1e0;
    long long unk1e8;
    long long unk1f0;
    long long unk1f8;
    long long unk200;
    long long unk208;
    long long unk210;
    long long unk218;
    long long unk220;
    long long unk228;
    long long unk230;
    long long unk238;
    long long unk240;
    long long unk248;
    long long unk250;
    long long unk258;
    long long unk260;
    long long unk268;
    long long unk270;
    long long unk278;
    long long unk280;
    long long unk288;
    long long unk290;
    long long unk298;
    long long unk2a0;
    long long unk2a8;
    long long unk2b0;
    long long unk2b8;
    long long unk2c0;
    long long unk2c8;
    long long unk2d0;
    long long unk2d8;
    long long unk2e0;
    long long unk2e8;
    long long unk2f0;
    long long unk2f8;
    long long unk300;
    long long unk308;
    long long unk310;
    long long unk318;
    long long unk320;
    long long unk328;
    long long unk330;
    long long unk338;
    long long unk340;
    long long unk348;
    long long unk350;
    long long unk358;
    long long unk360;
    long long unk368;
    long long unk370;
    long long unk378;
    long long unk380;
    long long unk388;
    long long unk390;
    unsigned char pad398;
    unsigned char pad399;
    unsigned char pad39a;
    unsigned char pad39b;
    unsigned int unk39c;
};

unsigned int Actor_GetActionSoundValue(C* self)
{
    return self->unk39c;
}

// @f4 0x140dea8f0  game/ai/Actor.h:916
namespace ns_Actor_GetActorLevel {
class Actor;
extern "C" {
    extern void TESActorBaseData_GetLevel(void* rcx);
}

void Actor_GetActorLevel(Actor* rcx) {
    void* rcx_ptr = *(void* *)&((fields::Actor *)rcx)->data_pObjectReference;
    void* target_rcx = (void*)((uintptr_t)rcx_ptr + 0x68);

    TESActorBaseData_GetLevel(target_rcx);
}
}   // namespace ns_Actor_GetActorLevel

// @f4 0x140dea900  game/ai/ActorState.h:78
namespace ns_ActorState_GetAllowedToFly {
struct ActorState
{
    uint32_t ActorState_GetAllowedToFly() const;

    uint8_t unk00[0xC];
    uint32_t unkBits : 8; // 0x0C
    uint32_t flag : 1;    // bit 8
};

// Returns flag bit 8.
uint32_t ActorState::ActorState_GetAllowedToFly() const
{
    return flag;
}
}   // namespace ns_ActorState_GetAllowedToFly

// @f4 0x140dea910  game/ai/ActorPackage.h:105
namespace ns_ActorPackage_GetAllowsSwim {
// src: reasoned name (a flag test: bit 18 of the uint32_t at offset 0x24; its real name is not known yet).
uint8_t ActorPackage_GetAllowsSwim(const ActorPackage* object)
{
    return (object->iModifiedPackageFlag & 0x40000) != 0;
}
}   // namespace ns_ActorPackage_GetAllowsSwim

// @f4 0x140dea920  game/ai/ActorPackage.h:104
namespace ns_ActorPackage_GetAlwaysSneak {
// src: reasoned name (a flag test: bit 17 of the uint32_t at offset 0x24; its real name is not known yet).
uint8_t ActorPackage_GetAlwaysSneak(const ActorPackage* object)
{
    return (object->iModifiedPackageFlag & 0x20000) != 0;
}
}   // namespace ns_ActorPackage_GetAlwaysSneak

// @f4 0x140dea930  game/dialogue/DialogueResponse.h:51
struct DialogueResponse {
    uint64_t cText;
    BGSKeyword* pAnimFaceArchType;
    BGSKeyword* GetAnimArchTypeKeyword();
};

BGSKeyword* DialogueResponse::GetAnimArchTypeKeyword() {
    return pAnimFaceArchType;
}

// @f4 0x140dea940  game/misc/ActorUtils.h:133
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
};
int ActorUtils_ArmorRatingVisitor_GetArmorCount(const UnknownRecord* record)
{
    return record->unk38;
}

// @f4 0x140dea950  bscore/BSTArray.inl:481
namespace ns_BSTArray_GetAt_BSPointerHandle {
struct Object
{
    uint32_t* BSTArray_GetAt_BSPointerHandle(uint32_t index) const;

    uint8_t unk00[0x8];
    uint32_t* items; // 0x08
};

// The address of the item at the index.
uint32_t* Object::BSTArray_GetAt_BSPointerHandle(uint32_t aiIndex) const
{
    return &items[aiIndex];
}
}   // namespace ns_BSTArray_GetAt_BSPointerHandle

// @f4 0x140dea960  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_BSTFreeListElem {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_BSTFreeListElem(void*);

void BSTHashMapBase_GetAt_BSTFreeListElem(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_BSTFreeListElem(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_GetAt_BSTFreeListElem

// @f4 0x140dea970  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_BSPathingRequest {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_BSPathingRequest_64(void*);

void BSTHashMapBase_GetAt_BSPathingRequest(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_BSPathingRequest_64(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_GetAt_BSPathingRequest

// @f4 0x140dea980  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_BSResponse {
struct HashTable;

void BSCRC32_GenerateCRC_uint64(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt_Actor_3(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(hash, key, 0);
        return BSTScatterTableKernel_GetAt_Actor_3(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool BSTHashMapBase_GetAt_BSResponse(TableOwner* owner, void* const& aKey, void*& aValue)
{
    return owner->table.Lookup(aKey, aValue);
}
}   // namespace ns_BSTHashMapBase_GetAt_BSResponse

// @f4 0x140dea9e0  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_IHandlerFunctor {
struct HashTable;

void BSCRC32_GenerateCRC_uint64(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt_Actor_4(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(hash, key, 0);
        return BSTScatterTableKernel_GetAt_Actor_4(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool BSTHashMapBase_GetAt_IHandlerFunctor(TableOwner* owner, void* const& aKey, void*& aValue)
{
    return owner->table.Lookup(aKey, aValue);
}
}   // namespace ns_BSTHashMapBase_GetAt_IHandlerFunctor

// @f4 0x140deaa40  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_Actor_5 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_Actor_5(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_Actor_5(TableEntry* apTable, uint32_t aHashValue, const uint32_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = aKey;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_Actor_5

// @f4 0x140deaaa0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_Actor_6 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_Actor_6(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_Actor_6(TableEntry* apTable, uint32_t aHashValue, const uint32_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = aKey;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_Actor_6

// @f4 0x140deab00  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_Actor_7 {
struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_Actor_7(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_Actor_7(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = aKey;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_Actor_7

// @f4 0x140deab60  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_Actor_8 {
struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_Actor_8(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_Actor_8(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = aKey;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_Actor_8
