// Functions of game/ai/AIProcess_MiddleHigh in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiBound.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BaseFormComponent.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <new>
#include <stdint.h>
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include "shared/ArenaPage.h"
#include "shared/BSFixedString_dtor_.h"
#include "shared/BSTArrayIterator.h"
#include "shared/BlockPool.h"
#include "shared/Container.h"
#include "shared/Cursor.h"
#include "shared/Member20_Object.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/NodeQueue.h"
#include "shared/ObjectArena.h"
#include "shared/OwnedRef.h"
#include "shared/PointerBlockPool.h"
#include "shared/PoolBlock.h"
#include "shared/QueueNode.h"
#include "shared/RefObject.h"
#include "shared/TraversalChildren.h"
#include "shared/TraversalNode.h"
#include "Setting.h"
#include "NiExtraData.h"
#include "NiTransform.h"
#include "shared/NiTObjectArray.h"
#include "NiObject.h"
#include "shared/SubgraphIdentifier.h"
#include "shared/QueuedFile.h"
#include "Actor.h"
#include "types/NiNode.h"
#include "types/NiTimeController.h"
#include "types/NiCollisionObject.h"
#include "types/BSClothExtraData.h"
#include "types/NiRTTI.h"
#include "NiObjectNET.h"
#include "NiAVObject.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/AIPerkData.h"
#include "enums/BSCRC32.h"

// @f4 0x140e8af70  bscore/bstarrayalg.h:315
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
bool SegmentedPointerArray_Contains(SegmentedPointerArray* array, void* const* value)
{
    SegmentIterator it = array->Begin();
    void** end = array->Normalize(array->writeCursor);
    void** current = it.current;
    PointerBlock* block = it.block;
    while (current != end) {
        if (*current == *value)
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

// @f4 0x140e8b050  game/savegame/buffers/BGSLoadGameBuffer.h:123
// src: RTTI
class TESAmmo : public TESForm {
};

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a TESAmmo; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_TESAmmo(Reader* reader, TESAmmo** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(reader, &formID);
    *out = dynamic_cast<TESAmmo*>(TESForm_GetFormByNumericID(formID));
    return result;
}

// @f4 0x140e8b0b0  bsmain/bsnodevisitation.h:431
struct TraversalVisitor;

int AIProcess_MiddleHigh_lambda_6edc2712_operator_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_lambda_6edc2712(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = AIProcess_MiddleHigh_lambda_6edc2712_operator_call(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects_lambda_6edc2712(child, visitor);
                }
            }
        }
    }
    return result;
}

// @f4 0x140e8b180  bsmain/bsnodevisitation.h:431








// src: PC_PDB_2019 Reserve declaration and BSTObjectArena Add symbols

template <class T, class Allocator, unsigned int BlockSize>
class BSTObjectArena
{
public:
    void Add(const T& item)
    {
        if (void* storage = Reserve()) {
            new (storage) T(item);
        }
    }

private:
    void* Reserve();
};

extern const BSFixedString BSClothExtraData_ExtraDataStr;

namespace BSVisit
{
    // src: PC_PDB_2019 traversal declaration and reasoned control names
    enum BSVisitControl
    {
        Continue,
        Stop
    };

    // src: reasoned name for the visitor that collects cloth extra data
    struct CollectClothExtraData
    {
        const void* context;
        BSTObjectArena<BSClothExtraData*, BSTObjectArenaScrapAlloc, 32>& clothData;

        BSVisitControl operator()(NiAVObject* object) const
        {
            BSClothExtraData* extraData = reinterpret_cast<BSClothExtraData*>(object->GetExtraData(BSClothExtraData_ExtraDataStr));
            if (extraData) {
                clothData.Add(extraData);
            }
            return Continue;
        }
    };

    // src: PC_PDB_2019 0x140e8b180
    template <class Visitor>
    BSVisitControl TraverseScenegraphAVObjects(NiAVObject* apAVObject, const Visitor& visitor)
    {
        BSVisitControl result = Continue;
        if (apAVObject) {
            result = visitor(apAVObject);
            if (result == Continue) {
                if (NiNode* node = apAVObject->IsNode()) {
                    const unsigned int childCount = node->m_kChildren.m_usSize;
                    for (unsigned int child = 0; child < childCount; ++child) {
                        if (result == Stop) {
                            break;
                        }
                        NiAVObject* childObject = node->m_kChildren.m_pBase[child];
                        result = TraverseScenegraphAVObjects(childObject, visitor);
                    }
                }
            }
        }
        return result;
    }

    template BSVisitControl TraverseScenegraphAVObjects(NiAVObject*, const CollectClothExtraData&);
}

// @f4 0x140e8b240  bsmain/bsnodevisitation.h:241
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

int AIProcess_MiddleHigh_lambda_2811bfb7_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_2811bfb7(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = AIProcess_MiddleHigh_lambda_2811bfb7_operator_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_2811bfb7(item, context);
                }
            }
        }
    }
    return result;
}

// @f4 0x140e8b320  Havok/common/base/container/array/hkArrayUtil.inl:15
namespace ns_hkArrayUtil_construct_hknpMotionCinfo {
// Resets the record.  src: reasoned name
extern "C" void hknpMotionCinfo_ctor(void* aRecord);

// The record, 0x70 bytes.  src: reasoned name
struct hknpMotionCinfo
{
    char m_auData[0x70];
};

// Resets a run of records.
// src: reasoned name
void hkArrayUtil_construct_hknpMotionCinfo(hknpMotionCinfo* t, int n)
{
    for (int i = 0; i < n; ++i)
    {
        if (t != NULL)
            hknpMotionCinfo_ctor(t);
        t = (hknpMotionCinfo*)((char*)t + 0x70);
    }
}
}   // namespace ns_hkArrayUtil_construct_hknpMotionCinfo

// @f4 0x140e8b360  bscore/bsbitfield.h:103
struct BitArray {
    void* data;
    void* unk08;
    uint32_t capacity;
};

void BSBitFieldHeapAllocator_Allocate(BitArray* array, uint32_t words);

BitArray* BSBitField_BSBitFieldHeapAllocator_ctor_bool(BitArray* array, uint32_t bitCount, uint8_t fill)
{
    uint32_t words = (bitCount + 0x1f) >> 5;
    array->data = 0;
    array->unk08 = 0;
    array->capacity = words;

    if (words > 1)
    {
        BSBitFieldHeapAllocator_Allocate(array, words);
        array->unk08 = array->data;
    }

    uint32_t capacity = array->capacity;
    int fillValue = fill ? -1 : 0;
    if (capacity > 1)
    {
        memset(array->unk08, fillValue, (size_t)capacity << 2);
    }
    else
    {
        *reinterpret_cast<int*>(&array->unk08) = fillValue;
    }

    return array;
}

// @f4 0x140e8b3e0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_ActorInventoryEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_ActorInventoryEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_ActorInventoryEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140e8b400  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSClothExtraData_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSClothExtraData_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSClothExtraData_BSTArrayHeapAllocator_ctor

// @f4 0x140e8b420  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_AnimationStanceFireLocationData_NiPoint3 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_AnimationStanceFireLocationData_NiPoint3(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_AnimationStanceFireLocationData_NiPoint3

// @f4 0x140e8b440  bscore/BSTArray.inl:43
namespace ns_BSTArray_CommandedActorData_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_CommandedActorData_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_CommandedActorData_BSTArrayHeapAllocator_ctor

// @f4 0x140e8b460  bscore/BSTArray.inl:43
namespace ns_BSTArray_SubGraphIdleRootData_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_SubGraphIdleRootData_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_SubGraphIdleRootData_BSTArrayHeapAllocator_ctor

// @f4 0x140e8b480  bscore/BSTArray.inl:43
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_EquippedItem_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ctor

// @f4 0x140e8b540  bscore/bstevent.h:126
namespace ns_BSTEventSource_ActorInventoryEvent_ctor {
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
struct LockedLists140E8B540 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140E8B540();
};

// Starts unlocked with empty lists.
LockedLists140E8B540::LockedLists140E8B540() : flag(false)
{
}
}   // namespace ns_BSTEventSource_ActorInventoryEvent_ctor

// @f4 0x140e8b5b0  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_BSClothExtraData_BSTObjectArenaScrapAlloc_32_ctor {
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

void* BSTObjectArena_BSClothExtraData_BSTObjectArenaScrapAlloc_32_ctor(void* apArg1)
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
}   // namespace ns_BSTObjectArena_BSClothExtraData_BSTObjectArenaScrapAlloc_32_ctor

// @f4 0x140e8b5f0  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_SubGraphData_BSTObjectArenaScrapAlloc_32_ctor {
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

void* BSTObjectArena_SubGraphData_BSTObjectArenaScrapAlloc_32_ctor(void* apArg1)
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
}   // namespace ns_BSTObjectArena_SubGraphData_BSTObjectArenaScrapAlloc_32_ctor

// @f4 0x140e8b630  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_SubgraphIdentifier_BSTObjectArenaScrapAlloc_32_ctor {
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

void* BSTObjectArena_SubgraphIdentifier_BSTObjectArenaScrapAlloc_32_ctor(void* apArg1)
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
}   // namespace ns_BSTObjectArena_SubgraphIdentifier_BSTObjectArenaScrapAlloc_32_ctor

// @f4 0x140e8b710
namespace ns_AIPerkData_ctor {
extern "C" void BSTArrayHeapAllocator_ctor(void* self);
extern "C" void BSTArrayBase_ctor(void* self);


extern "C" AIPerkData* AIPerkData_ctor(AIPerkData* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    int32_t i = 0x9D;
    do {
        BSTArrayHeapAllocator_ctor(p);
        BSTArrayBase_ctor(p + 0x10);
        p += 0x18;
        --i;
    } while (i >= 0);
    return self;
}
}   // namespace ns_AIPerkData_ctor

// @f4 0x140e8b780  game/ai/AIProcess_MiddleHigh.cpp:318
namespace ns_CommandedActorData_ctor {
// A handle to a reference.  src: modding community (BSPointerHandle)
class RefHandle {
public:
    RefHandle() : value(0) {}
    RefHandle(const RefHandle& other) : value(other.value) {}
    RefHandle& operator=(const RefHandle& other) {
        value = other.value;
        return *this;
    }

    uint32_t value;
};

extern RefHandle BSUntypedPointerHandle_21_5_hNull;

class TESObjectREFR {
public:
    RefHandle GetHandle();
};

// A reference handle with attached data.
struct HandleBinding {
    HandleBinding(TESObjectREFR* ref, void* data);

    RefHandle handle;
    void* data;
};

HandleBinding::HandleBinding(TESObjectREFR* ref, void* data) : data(data) {
    handle = ref ? RefHandle(ref->GetHandle()) : BSUntypedPointerHandle_21_5_hNull;
}
}   // namespace ns_CommandedActorData_ctor

// @f4 0x140e8b800  game/ai/AIProcess_MiddleHigh.cpp:10059
namespace ns_EditorDeadClothCacheExtraData_ctor {
namespace BSStringPool { struct Entry; }


class NiExtraData : public NiObject {
public:
    explicit NiExtraData(const BSFixedString& name);
    ~NiExtraData() override;

private:
    BSFixedString name;
};

extern "C" const BSFixedString EditorDeadClothCacheExtraData_ExtraDataStr; // CPA
extern "C" BSTArrayHeapAllocator* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern "C" BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase* storage);

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCountPolicy> class BSTSmartPointer;

template <class T, class Allocator>
class BSTArray {
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&storage);
    }

    ~BSTArray();

private:
    Allocator allocator;
    BSTArrayBase storage;
};

namespace {
class Parent;

struct VtblStore {
    VtblStore(void* self, void* vt) { *(void**)self = vt; }
};

class __declspec(novtable) EditorDeadClothCacheExtraData : public NiExtraData, public VtblStore {
public:
    EditorDeadClothCacheExtraData();
    ~EditorDeadClothCacheExtraData() override;

private:
    BSTArray<BSTSmartPointer<Parent, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> parents;
};
}

static_assert(sizeof(NiExtraData) == 0x18, "Named extra data layout");
static_assert(sizeof(EditorDeadClothCacheExtraData) == 0x30, "Dead cloth cache extra data layout");

// src: PC_PDB_2019 0x140e8b800
extern "C" char EditorDeadClothCacheExtraData_vftable[];

EditorDeadClothCacheExtraData::EditorDeadClothCacheExtraData() : NiExtraData(EditorDeadClothCacheExtraData_ExtraDataStr), VtblStore(this, EditorDeadClothCacheExtraData_vftable)
{
}
}   // namespace ns_EditorDeadClothCacheExtraData_ctor

// @f4 0x140e8b9a0
namespace ns_SitSleepUtilData_ctor {
struct SitSleepUtilData;

struct SitSleepUtilData
{
	char pad00[0x8];
	unsigned __int64 ResultsA_pScrapHeap;
	unsigned __int64 ResultsA_pBuffer;
	unsigned int ResultsA_uiAllocSize;
	char pad1c[0x4];
	Member20_Object k20;
};

void BSTArrayBase_ctor(void*);

SitSleepUtilData* SitSleepUtilData_ctor(SitSleepUtilData* apThis)
{
	apThis->ResultsA_pScrapHeap = 0;
	apThis->ResultsA_pBuffer = 0;
	apThis->ResultsA_uiAllocSize = 0;
	BSTArrayBase_ctor(&apThis->k20);
	return apThis;
}
}   // namespace ns_SitSleepUtilData_ctor

// @f4 0x140e8b9d0  game/ai/aiprocesspriv.h:125
namespace ns_SubGraphIdleRootData_ctor {
struct BSFixedString_ctor_2_ {
    BSFixedString_ctor_2_(const BSFixedString_ctor_2_& source) throw();
    const char* value;
};

struct Entry_SubGraphIdleRootData_ctor {
    Entry_SubGraphIdleRootData_ctor(void* const& object, const BSFixedString_ctor_2_& name, uint8_t flags) throw();

    void* object;
    BSFixedString_ctor_2_ name;
    uint8_t countLow;
    uint8_t countHigh;
    uint8_t flags;
};

Entry_SubGraphIdleRootData_ctor::Entry_SubGraphIdleRootData_ctor(void* const& object, const BSFixedString_ctor_2_& name,
                                       uint8_t flags) throw()
    : object(object), name(name), countLow(0), countHigh(0), flags(flags)
{
}
}   // namespace ns_SubGraphIdleRootData_ctor

// @f4 0x140e8ba50  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_ActorInventoryEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkActorInventoryEvent;  // BSTEventSink<ActorInventoryEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ActorInventoryEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorInventoryEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_ActorInventoryEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkActorInventoryEventPtrArray::BSTArray_BSTEventSink_ActorInventoryEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_ActorInventoryEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140e8ba90  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSClothExtraData_BSTArrayHeapAllocator_dtor {
struct BSClothExtraData;  // BSClothExtraData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSClothExtraData*, BSTArrayHeapAllocator>
struct BSClothExtraDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSClothExtraData_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSClothExtraDataPtrArray::BSTArray_BSClothExtraData_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSClothExtraData_BSTArrayHeapAllocator_dtor

// @f4 0x140e8bad0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_AnimationStanceFireLocationData_NiPoint3 {
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);
void AnimationStanceFireLocationData_NiPoint3_dtor(void*);

struct Element
{
    uint8_t pad0[0x30];
};

struct ArrayData
{
    void* data;
    uint32_t capacity;
    uint8_t padc[0x4];
    uint32_t size;
};

static void destroy_array(ArrayData* array)
{
    uint8_t* item = (uint8_t*)array->data;
    if (array->data != 0)
    {
        uint32_t count = array->size;
        if (count != 0)
        {
            uint64_t remaining = count;
            do
            {
                AnimationStanceFireLocationData_NiPoint3_dtor(item + 8);
                item += 0x30;
                --remaining;
            } while (remaining != 0);
        }
        BSTArrayHeapAllocator_Deallocate(array);
        array->size = 0;
    }
    BSTArrayBase_dtor(&array->size);
    BSTArrayHeapAllocator_dtor(array);
}

void BSTArray_dtor_AnimationStanceFireLocationData_NiPoint3(void* apArg1)
{
    destroy_array((ArrayData*)apArg1);
}
}   // namespace ns_BSTArray_dtor_AnimationStanceFireLocationData_NiPoint3

// @f4 0x140e8bb40  bscore/BSTArray.inl:155
namespace ns_BSTArray_CommandedActorData_BSTArrayHeapAllocator_dtor {
struct BufferOwner
{
    void* buffer;
    uint64_t capacity;
    uint32_t size;
};

void BSTArrayHeapAllocator_Deallocate(BufferOwner* owner);
void BSTArrayBase_dtor(uint32_t* size);
void BSTArrayHeapAllocator_dtor(BufferOwner* owner);

void BSTArray_CommandedActorData_BSTArrayHeapAllocator_dtor(BufferOwner* owner)
{
    if (owner->buffer)
    {
        BSTArrayHeapAllocator_Deallocate(owner);
        owner->size = 0;
    }

    BSTArrayBase_dtor(&owner->size);
    BSTArrayHeapAllocator_dtor(owner);
}
}   // namespace ns_BSTArray_CommandedActorData_BSTArrayHeapAllocator_dtor

// @f4 0x140e8bb80  bscore/BSTArray.inl:155
namespace ns_BSTArray_SubGraphIdleRootData_BSTArrayHeapAllocator_dtor {
// BSTArrayBase::~BSTArrayBase and BSTArrayHeapAllocator::~BSTArrayHeapAllocator (not declared in BSTArray.h yet;
// called by placeholder).
void BSTArrayBase_dtor(BSTArrayBase* array);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

class BSFixedString {
public:
    ~BSFixedString();

    const char* data;
};


struct SubGraphIdleRootData {
    SubgraphIdentifier subgraph;
    BSFixedString idleRoot;
    bool isPerspective;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() {
        if (this->data) {
            T* items = static_cast<T*>(this->data);
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

// src: PC_PDB_2019 0x140e8bb80
template class BSTArray<SubGraphIdleRootData, BSTArrayHeapAllocator>;
}   // namespace ns_BSTArray_SubGraphIdleRootData_BSTArrayHeapAllocator_dtor

// @f4 0x140e8bbf0  bscore/BSTArray.inl:155
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_dtor {
struct Object;
struct Object2;
struct Object3;
struct NiRefObject;
struct TBO_InstanceData;

struct Object
{
    Object2* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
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
void BSTArrayHeapAllocator_Deallocate(Object*);
void BSTArrayHeapAllocator_dtor(Object*);

void BSTArray_EquippedItem_BSTArrayHeapAllocator_dtor(Object* apArg1)
{
    Object3* value11 = (Object3*)apArg1->m0;
    if (apArg1->m0 != 0)
    {
        Object3* value9 = (Object3*)apArg1->m0;
        if (apArg1->m10 != 0)
        {
            void* value = &apArg1->m0->m8;
            int value2 = apArg1->m10;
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
                    TBO_InstanceData* value7 = cur->m0;
                    if (_InterlockedDecrement((long*)&cur->m0->uiRefCount) == 0)
                    {
                        value7->vf0(1);
                    }
                }
                cur = (Object3*)((uint8_t*)cur + 0x28);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value9 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(apArg1);
        apArg1->m10 = 0;
        value11 = value9;
    }
    BSTArrayBase_dtor(&apArg1->m10);
    BSTArrayHeapAllocator_dtor(apArg1);
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_dtor

// @f4 0x140e8bd00
namespace ns_BSTEventSource_ActorInventoryEvent_dtor {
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
void BSTEventSource_ActorInventoryEvent_dtor(Object* object) {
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
}   // namespace ns_BSTEventSource_ActorInventoryEvent_dtor

// @f4 0x140e8bda0  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_BSClothExtraData_BSTObjectArenaScrapAlloc_32_dtor {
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
void BSTObjectArena_BSClothExtraData_BSTObjectArenaScrapAlloc_32_dtor(ObjectArena* arena)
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
}   // namespace ns_BSTObjectArena_BSClothExtraData_BSTObjectArenaScrapAlloc_32_dtor

// @f4 0x140e8bec0  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_SubGraphData_BSTObjectArenaScrapAlloc_32_dtor {
void BSTObjectArena_SubGraphData_BSTObjectArenaScrapAlloc_32_Clear(void*, unsigned char);
void BSTObjectArenaScrapAllocBase_dtor(void*);

void BSTObjectArena_SubGraphData_BSTObjectArenaScrapAlloc_32_dtor(void* apArg1)
{
    BSTObjectArena_SubGraphData_BSTObjectArenaScrapAlloc_32_Clear(apArg1, 1);
    BSTObjectArenaScrapAllocBase_dtor(apArg1);
}
}   // namespace ns_BSTObjectArena_SubGraphData_BSTObjectArenaScrapAlloc_32_dtor

// @f4 0x140e8bee0  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_SubgraphIdentifier_BSTObjectArenaScrapAlloc_32_dtor {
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
void BSTObjectArena_SubgraphIdentifier_BSTObjectArenaScrapAlloc_32_dtor(ObjectArena* arena)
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
}   // namespace ns_BSTObjectArena_SubgraphIdentifier_BSTObjectArenaScrapAlloc_32_dtor

// @f4 0x140e8c030
namespace ns_AIPerkData_dtor {
uint64_t BSTArrayBase_dtor(uint64_t);
uint64_t BSTArrayHeapAllocator_dtor(uint64_t);
uint64_t BSTArrayHeapAllocator_Deallocate(uint64_t);

void AIPerkData_dtor(uint64_t self)
{
    uint64_t loopValue1 = self + 0xed0;
    uint32_t loopValue2 = 0x9d;
    for (;;) {
        loopValue1 = (loopValue1 - 0x18);
        const uint64_t value361 = *reinterpret_cast<const uint64_t*>(loopValue1);
        if (!(value361 == static_cast<uint64_t>(0))) {
            BSTArrayHeapAllocator_Deallocate(loopValue1);
            *reinterpret_cast<uint32_t*>(loopValue1 + 0x10) = 0;
        }
        BSTArrayBase_dtor(loopValue1 + 0x10);
        BSTArrayHeapAllocator_dtor(loopValue1);
        loopValue2 = (loopValue2 - 1);
        if (!(static_cast<int32_t>(loopValue2) >= 0)) {
            break;
        }
    }
}
}   // namespace ns_AIPerkData_dtor

// @f4 0x140e8c090
namespace ns_DeferredHideLimb_dtor {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};
// Two reference-counted pointers at +8 and +0x10; DeferredHideLimb_dtor releases them last to first.
struct DeferredHideLimb
{
	void*                  unk00;     // 00
	NiPointer<NiRefObject> m_first;   // 08
	NiPointer<NiRefObject> m_second;  // 10

	void DeferredHideLimb_dtor();
};

void DeferredHideLimb::DeferredHideLimb_dtor()
{
	m_second.Release();
	m_first.Release();
}
}   // namespace ns_DeferredHideLimb_dtor

// @f4 0x140e8c0e0
namespace ns_EditorDeadClothCacheExtraData_dtor {
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// A BSTArray: the heap block, then the count.  src: modding community (BSTArray layout)
struct HeapArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    // Frees the block and tears both halves down.
    void Destroy()
    {
        if (heap.data) {
            heap.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&heap);
    }
};

// An object whose array sits at +0x18.  src: reasoned name
struct EditorDeadClothCacheExtraData {
    char unknown000[0x18];
    HeapArray array;

    void EditorDeadClothCacheExtraData_dtor();
};

void NiExtraData_dtor(EditorDeadClothCacheExtraData* owner);

// Tears the array down, then runs the base teardown.
void EditorDeadClothCacheExtraData::EditorDeadClothCacheExtraData_dtor()
{
    array.Destroy();
    NiExtraData_dtor(this);
}
}   // namespace ns_EditorDeadClothCacheExtraData_dtor

// @f4 0x140e8c170
namespace ns_SitSleepUtilData_dtor {
extern "C" {
    void BSScrapArrayAllocator_Deallocate(void* param);
    void BSTArrayBase_dtor(void* param);
}

struct SitSleepUtilData {
    uint64_t pActor;
    uint64_t ResultsA_pScrapHeap;
    uint64_t ResultsA_pBuffer;
    uint32_t ResultsA_uiAllocSize;
};

void SitSleepUtilData_dtor(SitSleepUtilData* self) {
    SitSleepUtilData* sub_obj = reinterpret_cast<SitSleepUtilData*>(reinterpret_cast<uint8_t*>(self) + 8);

    if (self->ResultsA_pBuffer != 0) {
        BSScrapArrayAllocator_Deallocate(sub_obj);
        sub_obj->ResultsA_uiAllocSize = 0;
    }

    BSTArrayBase_dtor((reinterpret_cast<uint8_t*>(sub_obj) + 0x18));
}
}   // namespace ns_SitSleepUtilData_dtor

// @f4 0x140e8c1e0  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_AIProcess_MiddleHigh {
// A reference-counted object; slot 0 is its deleting destructor.
struct IAnimationStanceData {
    virtual void DeleteThis(uint32_t flags);
    long uiRefCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer {
    IAnimationStanceData* object;

    SmartPointer* BSTSmartPointer_operator_assign_AIProcess_MiddleHigh(const SmartPointer& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer* SmartPointer::BSTSmartPointer_operator_assign_AIProcess_MiddleHigh(const SmartPointer& aRhs)
{
    IAnimationStanceData* newObject = aRhs.object;
    IAnimationStanceData* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->uiRefCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->uiRefCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_AIProcess_MiddleHigh

// @f4 0x140e8c220  bssystem/BSTSmartPointer.h:175
// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* BSTSmartPointer_operator_assign_AIProcess_MiddleHigh_2(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_operator_assign_AIProcess_MiddleHigh_2(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}

// @f4 0x140e8c260  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_bhkRagdollPenetrationUtil_AIProcess_MiddleHigh {
// A reference-counted object; slot 0 is its deleting destructor.
struct bhkRagdollPenetrationUtil {
    virtual void DeleteThis(uint32_t flags);
    long uiRefCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer {
    bhkRagdollPenetrationUtil* object;

    SmartPointer* BSTSmartPointer_operator_assign_bhkRagdollPenetrationUtil_AIProcess_MiddleHigh(const SmartPointer& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer* SmartPointer::BSTSmartPointer_operator_assign_bhkRagdollPenetrationUtil_AIProcess_MiddleHigh(const SmartPointer& aRhs)
{
    bhkRagdollPenetrationUtil* newObject = aRhs.object;
    bhkRagdollPenetrationUtil* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->uiRefCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->uiRefCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_bhkRagdollPenetrationUtil_AIProcess_MiddleHigh

// @f4 0x140e8c2a0  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_BSCloneReserver_operator_assign_AIProcess_MiddleHigh {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct NiRefObject {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long m_uiRefCount;                       // 0x08
};

struct RefCell42a {
    NiRefObject* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_BSCloneReserver_operator_assign_AIProcess_MiddleHigh(RefCell42a* self, NiRefObject* apObject)
{
    NiRefObject* prev = self->held;

    if (prev != apObject) {
        if (apObject != NULL) {
            _InterlockedIncrement(&apObject->m_uiRefCount);
        }
        self->held = apObject;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->m_uiRefCount) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(apObject));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_BSCloneReserver_operator_assign_AIProcess_MiddleHigh

// @f4 0x140e8c2e0  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_EquippedWeaponData_operator_assign {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct NiRefObject {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long m_uiRefCount;                       // 0x08
};

struct RefCell42a {
    NiRefObject* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_EquippedWeaponData_operator_assign(RefCell42a* self, NiRefObject* apObject)
{
    NiRefObject* prev = self->held;

    if (prev != apObject) {
        if (apObject != NULL) {
            _InterlockedIncrement(&apObject->m_uiRefCount);
        }
        self->held = apObject;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->m_uiRefCount) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(apObject));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_EquippedWeaponData_operator_assign

// @f4 0x140e8c320  gamebryo/corelibs/nimain/nismartpointer.h:143
// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_bhkCharacterController_operator_assign_AIProcess_MiddleHigh(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}

// @f4 0x140e8c360  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_bhkCharacterController_operator_assign_AIProcess_MiddleHigh_2 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct NiRefObject {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long m_uiRefCount;                       // 0x08
};

struct RefCell42a {
    NiRefObject* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_bhkCharacterController_operator_assign_AIProcess_MiddleHigh_2(RefCell42a* self, NiRefObject* apObject)
{
    NiRefObject* prev = self->held;

    if (prev != apObject) {
        if (apObject != NULL) {
            _InterlockedIncrement(&apObject->m_uiRefCount);
        }
        self->held = apObject;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->m_uiRefCount) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(apObject));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_bhkCharacterController_operator_assign_AIProcess_MiddleHigh_2

// @f4 0x140e8c3a0  game/ai/combat/HitData.h:59
void HitData_Copy(void* apThis);

void* HitData_operator_assign(void* apThis)
{
	HitData_Copy(apThis);
	return apThis;
}

// @f4 0x140e8c610  bsmain/BSQueuedResourceCollection.h:300
namespace ns_BSAutoQueuedResourceCollection_operator_mul_AnimationSystemUtils {
// BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles>::operator*
// src: PC_PDB_2019 0x140e8c610
class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void* Allocate(unsigned __int64 auiSize, unsigned int auiAlignment, bool abAligned) throw();
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence) throw();
};

extern char MemoryManager_Instance_cbuffer[];        // cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;  // uiinitFence

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *(MemoryManager*)MemoryManager_Instance_cbuffer;
}

enum IO_TASK_PRIORITY {};

namespace AnimationSystemUtils {
class TESModelAndAnimationHandles
{
public:
    TESModelAndAnimationHandles(IO_TASK_PRIORITY aePriority, QueuedFile* apParent) throw();
    virtual ~TESModelAndAnimationHandles();
    char pad08[0x28];
    volatile long iRefCount; // +0x30
    char pad34[0xac];
};
}

template <class T> class BSTSmartPointer
{
public:
    BSTSmartPointer& operator=(T* apPtr)
    {
        T* pOld = pPtr;
        if (apPtr != pOld)
        {
            if (apPtr)
                _InterlockedIncrement(&apPtr->iRefCount);
            pPtr = apPtr;
            if (pOld && _InterlockedDecrement(&pOld->iRefCount) == 0)
                delete pOld;
        }
        return *this;
    }
    T& operator*() const { return *pPtr; }
    operator T*() const { return pPtr; }
    T* pPtr;
};

template <class T> class BSAutoQueuedResourceCollection
{
public:
    virtual ~BSAutoQueuedResourceCollection();
    T& operator*();
    BSTSmartPointer<T> spResource;  // +0x08
    QueuedFile* pParent;            // +0x10
    IO_TASK_PRIORITY ePriority;     // +0x18
};

template <> AnimationSystemUtils::TESModelAndAnimationHandles& BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles>::operator*()
{
    if (!spResource)
    {
        void* pMemory = MemoryManager::GetSingleton().Allocate(sizeof(AnimationSystemUtils::TESModelAndAnimationHandles), 0, false);
        spResource = new (pMemory) AnimationSystemUtils::TESModelAndAnimationHandles(ePriority, pParent);
    }
    return *spResource;
}
}   // namespace ns_BSAutoQueuedResourceCollection_operator_mul_AnimationSystemUtils

// @f4 0x140e8c810  game/ai/AIProcess_MiddleHigh.cpp:5891
namespace ns_DamageRootNodeSetter_operator_call {
struct NiObject
{
    virtual void v0(); virtual void DeleteThis(); virtual void GetRTTI(); virtual void v3();
    virtual void* Get();    // 0x20
};

struct Obj
{
    char pad[0x115];
    uint8_t slot;           // 0x115
};

struct Table
{
    char pad[0x120];
    void* entries[1];       // 0x120
};

bool BGSBodyPart_IsDamageable(Obj* obj);
void* BSFixedString_QString(Obj* obj);
NiObject* BSUtilities_GetObjectByName(void* ctx, Obj* obj, bool a, bool b);

struct Owner
{
    Table* table;     // 0x00
    void* ctx;                  // 0x08

    bool DamageRootNodeSetter_operator_call(Obj* obj);
};

bool Owner::DamageRootNodeSetter_operator_call(Obj* arPart)
{
    void* value;
    NiObject* r;
    if (BGSBodyPart_IsDamageable(arPart) && BSFixedString_QString(arPart) && (r = BSUtilities_GetObjectByName(ctx, arPart, true, true)) != 0)
        value = r->Get();
    else
        value = 0;
    table->entries[arPart->slot] = value;
    return true;
}
}   // namespace ns_DamageRootNodeSetter_operator_call

// @f4 0x140e8c900  game/ai/AIProcess_MiddleHigh.cpp:1549
extern "C" void InventoryUserUIUtils_ItemChangeComparator_SetItemInfoHelper(void* self, uint32_t unused, void* r8, void* r9);
extern "C" void* InventoryUserUIUtils_ItemChangeComparator_fAmmoDamage;
extern "C" void* InventoryUserUIUtils_ItemChangeComparator_iAmmoValue;

extern "C" int32_t SetAmmoItemInfoFunctor_operator_call(void** self, void** other)
{
    if (*other == *self) {
        InventoryUserUIUtils_ItemChangeComparator_SetItemInfoHelper(other, 0, &InventoryUserUIUtils_ItemChangeComparator_fAmmoDamage, &InventoryUserUIUtils_ItemChangeComparator_iAmmoValue);
        return 0;
    }
    return 1;
}

// @f4 0x140e8c940
namespace ns_BSTTuple_scalar_deleting_dtor_AnimationStanceFireLocationData_NiPoint3 {
extern void AnimationStanceFireLocationData_NiPoint3_dtor(void* member);
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern void MemoryManager_UpdateInitState(void* pool, int* initFlag);
extern void MemoryManager_Deallocate(void* pool, void* block, int flags);

struct OwnedMember140e8 {
    void* vtable;
    char member[8];
};

// src: reasoned name (scalar deleting destructor: destroys the member at +8, then frees to the heap pool)
OwnedMember140e8* BSTTuple_scalar_deleting_dtor_AnimationStanceFireLocationData_NiPoint3(OwnedMember140e8* obj, unsigned int flags)
{
    AnimationStanceFireLocationData_NiPoint3_dtor(obj->member);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, obj, 0);
    }
    return obj;
}
}   // namespace ns_BSTTuple_scalar_deleting_dtor_AnimationStanceFireLocationData_NiPoint3

// @f4 0x140e8c9a0
namespace ns_AIPerkData_scalar_deleting_dtor {
void BSTArrayBase_dtor(void* base);
void BSTArrayHeapAllocator_dtor(void* allocator);

struct ItemArray : BSTArrayHeapAllocator {
    BSTArrayBase items;

    void Destroy()
    {
        if (data) {
            Deallocate();
            items.size = 0;
        }
        BSTArrayBase_dtor(&items);
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct AIPerkData {
    ItemArray arrays[158];
};

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(uint64_t* manager, int* state);

void* AIPerkData_scalar_deleting_dtor(AIPerkData* object, uint32_t flags)
{
    ItemArray* array = object->arrays + 158;
    for (int i = 157; i >= 0; --i) {
        (--array)->Destroy();
    }

    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(object, false);
    }

    return object;
}
}   // namespace ns_AIPerkData_scalar_deleting_dtor

// @f4 0x140e8ca50
namespace ns_AimModel_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void AimModel_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* AimModel_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    AimModel_dtor(apArg1, apArg2);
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
}   // namespace ns_AimModel_scalar_deleting_dtor

// @f4 0x140e8cab0
namespace ns_DeferredHideLimb_scalar_deleting_dtor {
struct DeferredHideLimb;
struct NiNode;
struct NiRefObject;

struct DeferredHideLimb
{
    uint8_t pad0[0x8];
    NiRefObject* spDismemberedLimbRoot_m_pObject; // +0x8
    NiNode* spReplacementLimb_m_pObject; // +0x10
};

struct NiNode
{
    virtual void vf0();
    virtual void DeleteThis(int);
    int m_uiRefCount; // +0x8
};

struct NiRefObject
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* DeferredHideLimb_scalar_deleting_dtor(DeferredHideLimb* apArg1, int apArg2)
{
    if (apArg1->spReplacementLimb_m_pObject != 0)
    {
        NiNode* value = apArg1->spReplacementLimb_m_pObject;
        long count0 = _InterlockedDecrement((long*)&apArg1->spReplacementLimb_m_pObject->m_uiRefCount);
        if (count0 == 0)
        {
            value->DeleteThis(apArg2);
        }
    }
    if (apArg1->spDismemberedLimbRoot_m_pObject != 0)
    {
        NiRefObject* value2 = apArg1->spDismemberedLimbRoot_m_pObject;
        if (_InterlockedDecrement((long*)&apArg1->spDismemberedLimbRoot_m_pObject->m_uiRefCount) == 0)
        {
            value2->DeleteThis();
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
}   // namespace ns_DeferredHideLimb_scalar_deleting_dtor

// @f4 0x140e8cb40
namespace ns_EditorDeadClothCacheExtraData_scalar_deleting_dtor {
struct EditorDeadClothCacheExtraData;

struct EditorDeadClothCacheExtraData
{
    uint8_t pad0[0x18];
    void* ClothCache_pBuffer; // +0x18
    uint8_t pad20[0x8];
    int ClothCache_iSize; // +0x28
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, EditorDeadClothCacheExtraData*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*, int);
void* BSTArrayHeapAllocator_dtor(void*);
void* NiExtraData_dtor(EditorDeadClothCacheExtraData*);

EditorDeadClothCacheExtraData* EditorDeadClothCacheExtraData_scalar_deleting_dtor(EditorDeadClothCacheExtraData* apArg1, int apArg2)
{
    if (apArg1->ClothCache_pBuffer != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->ClothCache_pBuffer, apArg2);
        apArg1->ClothCache_iSize = 0;
    }
    BSTArrayBase_dtor(&apArg1->ClothCache_iSize);
    BSTArrayHeapAllocator_dtor(&apArg1->ClothCache_pBuffer);
    NiExtraData_dtor(apArg1);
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
}   // namespace ns_EditorDeadClothCacheExtraData_scalar_deleting_dtor

// @f4 0x140e8cbd0
namespace ns_EquippedItemData_scalar_deleting_dtor {
extern char NiRefObject_vftable;
extern long NiRefObject_ms_uiObjects;
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);

// Stand-in (Q5 flagged until include/ has the class).
class EquippedItemData {
public:
    void* vtbl;         // +0x00

    EquippedItemData* EquippedItemData_scalar_deleting_dtor(int flags);
};

EquippedItemData* EquippedItemData::EquippedItemData_scalar_deleting_dtor(int flags)
{
    vtbl = &NiRefObject_vftable;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_EquippedItemData_scalar_deleting_dtor

// @f4 0x140e8cc30
namespace ns_EquippedWeaponData_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class EquippedWeaponData;

void EquippedWeaponData_dtor(EquippedWeaponData* object);  // EquippedWeaponData's destructor

// src: RTTI (slot 0 of EquippedWeaponData's vtable, .?AVEquippedWeaponData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(EquippedWeaponData* object, unsigned int flags)
{
    EquippedWeaponData_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_EquippedWeaponData_scalar_deleting_dtor

// @f4 0x140e8cc90
namespace ns_QueuedItem_scalar_deleting_dtor {
struct QueuedItem;
struct QueuedFile;

struct QueuedItem
{
    uint8_t pad0[0x30];
    QueuedFile* spQueuedFiles_m_pObject; // +0x30
};

struct QueuedFile
{
    virtual void vf0(int);
    uint8_t pad8[0x28];
    int iRefCount; // +0x30
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* QueuedItem_scalar_deleting_dtor(QueuedItem* apArg1, int apArg2)
{
    if (apArg1->spQueuedFiles_m_pObject != 0)
    {
        QueuedFile* value = apArg1->spQueuedFiles_m_pObject;
        if (_InterlockedDecrement((long*)&apArg1->spQueuedFiles_m_pObject->iRefCount) == 0)
        {
            value->vf0(1);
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
}   // namespace ns_QueuedItem_scalar_deleting_dtor

// @f4 0x140e8cd00
namespace ns_SubGraphIdleRootData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* SubGraphIdleRootData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSFixedString_dtor((char*)apArg1 + 8, apArg2);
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
}   // namespace ns_SubGraphIdleRootData_scalar_deleting_dtor

// @f4 0x140e8cd80  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_ActorInventoryEvent_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_ActorInventoryEvent_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_BSTEventSink_ActorInventoryEvent_BSTArrayHeapAllocator_Add

// @f4 0x140e8cde0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSClothExtraData_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSClothExtraData_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_BSClothExtraData_BSTArrayHeapAllocator_Add

// @f4 0x140e8ce40  bscore/BSTArray.inl:584
namespace ns_BSTArray_CommandedActorData_BSTArrayHeapAllocator_Add {
struct Object;
struct CommandedActorData;
struct Elem2_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct CommandedActorData
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
};

struct Elem2_0
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
};

unsigned int BSTArray_CommandedActorData_BSTArrayHeapAllocator_Add(Object* apThis, CommandedActorData* aValue)
{
	unsigned int capacity2 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, capacity2, 0x10);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem2_0* v1 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = 0;
	v1->u0 = aValue->u0;
	v1->u8 = aValue->u8;
	}
	}
	return r0;
}
}   // namespace ns_BSTArray_CommandedActorData_BSTArrayHeapAllocator_Add

// @f4 0x140e8ceb0  bscore/BSTArray.inl:584
namespace ns_BSTArray_NiPointer_Actor_BSScrapArrayAllocator_Add {

template <class T>
class NiPointer
{
public:
    T* m_pObject;                           // +0x00
};


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    unsigned int Add(const T& aValue);
};

// src: PC_PDB_2019 0x140e8ceb0
template <class T, class Allocator>
unsigned int BSTArray<T, Allocator>::Add(const T& aValue)
{
    BSTArrayAllocatorFunctor<Allocator> functor(this);
    unsigned int index = AddUninitialized(functor, capacity, sizeof(T));
    if (index != 0xFFFFFFFF)
    {
        T* pNew = &((T*)data)[index];
        if (pNew)
        {
            pNew->m_pObject = aValue.m_pObject;
            auto pObject = aValue.m_pObject;
            if (pObject)
                pObject->IncRefCount();
            pNew->m_pObject = pObject;
        }
    }
    return index;
}

template class BSTArray<NiPointer<Actor>, BSScrapArrayAllocator>;
}   // namespace ns_BSTArray_NiPointer_Actor_BSScrapArrayAllocator_Add

// @f4 0x140e8cf20  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_BSClothExtraData_BSTObjectArenaScrapAlloc_32_Add {
void** BSTObjectArena_BSClothExtraData_BSTObjectArenaScrapAlloc_32_Reserve(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_BSClothExtraData_BSTObjectArenaScrapAlloc_32_Add(PointerBlockPool* pool, void* const* arElem)
{
    void** slot = BSTObjectArena_BSClothExtraData_BSTObjectArenaScrapAlloc_32_Reserve(pool);
    if (slot)
        *slot = *arElem;
    return pool->count - 1;
}
}   // namespace ns_BSTObjectArena_BSClothExtraData_BSTObjectArenaScrapAlloc_32_Add

// @f4 0x140e8cf50  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_SubgraphIdentifier_BSTObjectArenaScrapAlloc_32_Add {
void** BSTObjectArena_SubgraphIdentifier_BSTObjectArenaScrapAlloc_32_Reserve(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_SubgraphIdentifier_BSTObjectArenaScrapAlloc_32_Add(PointerBlockPool* pool, void* const* arElem)
{
    void** slot = BSTObjectArena_SubgraphIdentifier_BSTObjectArenaScrapAlloc_32_Reserve(pool);
    if (slot)
        *slot = *arElem;
    return pool->count - 1;
}
}   // namespace ns_BSTObjectArena_SubgraphIdentifier_BSTObjectArenaScrapAlloc_32_Add

// @f4 0x140e8cf80  bscore/BSTArray.inl:731
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArray_AddUninitialized_ActorInventoryEvent(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}

// @f4 0x140e8cfc0  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSClothExtraData_BSTArrayHeapAllocator_AddUninitialized {
struct BSClothExtraData;  // BSClothExtraData

// BSTArray<BSClothExtraData*, BSTArrayHeapAllocator>
struct BSClothExtraDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSClothExtraDataPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSClothExtraData*));
}
}   // namespace ns_BSTArray_BSClothExtraData_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140e8d000  bscore/BSTArray.inl:731
namespace ns_BSTArray_CommandedActorData_BSTArrayHeapAllocator_AddUninitialized {
struct CommandedActorData;  // CommandedActorData

// BSTArray<CommandedActorData, BSTArrayHeapAllocator>
struct CommandedActorDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CommandedActorDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(CommandedActorData) */);
}
}   // namespace ns_BSTArray_CommandedActorData_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140e8d040  bscore/BSTArray.inl:731
namespace ns_BSTArray_SubGraphIdleRootData_BSTArrayHeapAllocator_AddUninitialized {
struct SubGraphIdleRootData;  // SubGraphIdleRootData

// BSTArray<SubGraphIdleRootData, BSTArrayHeapAllocator>
struct SubGraphIdleRootDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t SubGraphIdleRootDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(SubGraphIdleRootData) */);
}
}   // namespace ns_BSTArray_SubGraphIdleRootData_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140e8d080  bscore/BSTArray.inl:731
namespace ns_BSTArray_NiPointer_Actor_BSScrapArrayAllocator_AddUninitialized {
struct NiPointerActor;  // NiPointer<Actor>
class ScrapHeap;

// BSTArray<NiPointer<Actor>, BSScrapArrayAllocator>
struct NiPointerActorArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerActorArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<Actor>) */);
}
}   // namespace ns_BSTArray_NiPointer_Actor_BSScrapArrayAllocator_AddUninitialized

// @f4 0x140e8d0c0  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_BSClothExtraData_BSTObjectArenaScrapAlloc_32_Begin {
inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_BSClothExtraData_BSTObjectArenaScrapAlloc_32_Begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_BSClothExtraData_BSTObjectArenaScrapAlloc_32_Begin

// @f4 0x140e8d130  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_SubgraphIdentifier_BSTObjectArenaScrapAlloc_32_Begin {
inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_SubgraphIdentifier_BSTObjectArenaScrapAlloc_32_Begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_SubgraphIdentifier_BSTObjectArenaScrapAlloc_32_Begin

// @f4 0x140e8d1b0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_ActorInventoryEvent_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkActorInventoryEvent;  // BSTEventSink<ActorInventoryEvent>

// BSTArray<BSTEventSink<ActorInventoryEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorInventoryEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkActorInventoryEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_ActorInventoryEvent_BSTArrayHeapAllocator_Clear

// @f4 0x140e8d1e0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSClothExtraData_BSTArrayHeapAllocator_Clear {
struct BSClothExtraData;  // BSClothExtraData

// BSTArray<BSClothExtraData*, BSTArrayHeapAllocator>
struct BSClothExtraDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSClothExtraDataPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSClothExtraData_BSTArrayHeapAllocator_Clear

// @f4 0x140e8d210  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_AnimationStanceFireLocationData_NiPoint3 {
extern "C" void AnimationStanceFireLocationData_NiPoint3_dtor(void* member);

struct Elem {
    uint8_t pad00[0x8];
    uint8_t member[0x28];
    ~Elem() { AnimationStanceFireLocationData_NiPoint3_dtor(member); }
};

struct ElementArray : BSTArrayHeapAllocator, BSTArrayBase {
    static __forceinline void DestroyItems(Elem* p, uint32_t count) {
        for (size_t i = count; i > 0; --i) {
            p->~Elem();
            ++p;
        }
    }

    void ClearElements(bool dealloc);
};

// Destroys all array elements via AnimationStanceFireLocationData_NiPoint3_dtor and optionally frees the buffer.
// src: reasoned name
void ElementArray::ClearElements(bool abFreeMemory) {
    if (data) {
        if (size) {
            DestroyItems((Elem*)data, size);
        }
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_AnimationStanceFireLocationData_NiPoint3

// @f4 0x140e8d280  bscore/BSTArray.inl:1188
namespace ns_BSTArray_CommandedActorData_BSTArrayHeapAllocator_Clear {
struct CommandedActorData;  // CommandedActorData

// BSTArray<CommandedActorData, BSTArrayHeapAllocator>
struct CommandedActorDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CommandedActorDataArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_CommandedActorData_BSTArrayHeapAllocator_Clear

// @f4 0x140e8d2b0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_SubGraphIdleRootData_BSTArrayHeapAllocator_Clear {
extern "C" void BSFixedString_dtor(void* member);

struct Elem {
    uint8_t pad00[0x8];
    uint8_t member[0x10];
    ~Elem() { BSFixedString_dtor(member); }
};

struct ElementArray : BSTArrayHeapAllocator, BSTArrayBase {
    static __forceinline void DestroyItems(Elem* p, uint32_t count) {
        for (size_t i = count; i > 0; --i) {
            p->~Elem();
            ++p;
        }
    }

    void ClearElements(bool dealloc);
};

// Destroys all array elements via BSFixedString_dtor and optionally frees the buffer.
// src: reasoned name
void ElementArray::ClearElements(bool abFreeMemory) {
    if (data) {
        if (size) {
            DestroyItems((Elem*)data, size);
        }
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_SubGraphIdleRootData_BSTArrayHeapAllocator_Clear

// @f4 0x140e8d320  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_BSClothExtraData_BSTObjectArenaScrapAlloc_32_Clear {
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
void BSTObjectArena_BSClothExtraData_BSTObjectArenaScrapAlloc_32_Clear(BlockList* list, bool abFreeMemory)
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
}   // namespace ns_BSTObjectArena_BSClothExtraData_BSTObjectArenaScrapAlloc_32_Clear

// @f4 0x140e8d470  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_SubgraphIdentifier_BSTObjectArenaScrapAlloc_32_Clear {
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
void BSTObjectArena_SubgraphIdentifier_BSTObjectArenaScrapAlloc_32_Clear(BlockList* list, bool abFreeMemory)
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
}   // namespace ns_BSTObjectArena_SubgraphIdentifier_BSTObjectArenaScrapAlloc_32_Clear

// @f4 0x140e8d5c0  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_BSClothExtraData_BSTObjectArenaScrapAlloc_32_ClearFront {
// BSTObjectArena_BSClothExtraData_BSTObjectArenaScrapAlloc_32_ClearFront: drops the oldest slot of a pool that keeps its slots in linked blocks of 32. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[32];
    SlotBlock* next;
};

struct SlotPool
{
    void BSTObjectArena_BSClothExtraData_BSTObjectArenaScrapAlloc_32_ClearFront(bool releaseBlock);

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

void SlotPool::BSTObjectArena_BSClothExtraData_BSTObjectArenaScrapAlloc_32_ClearFront(bool abFreeMemory)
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
}   // namespace ns_BSTObjectArena_BSClothExtraData_BSTObjectArenaScrapAlloc_32_ClearFront

// @f4 0x140e8d650  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_SubgraphIdentifier_BSTObjectArenaScrapAlloc_32_ClearFront {
// BSTObjectArena_SubgraphIdentifier_BSTObjectArenaScrapAlloc_32_ClearFront: drops the oldest slot of a pool that keeps its slots in linked blocks of 32. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[32];
    SlotBlock* next;
};

struct SlotPool
{
    void BSTObjectArena_SubgraphIdentifier_BSTObjectArenaScrapAlloc_32_ClearFront(bool releaseBlock);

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

void SlotPool::BSTObjectArena_SubgraphIdentifier_BSTObjectArenaScrapAlloc_32_ClearFront(bool abFreeMemory)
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
}   // namespace ns_BSTObjectArena_SubgraphIdentifier_BSTObjectArenaScrapAlloc_32_ClearFront

// @f4 0x140e8d710  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_AnimationStanceFireLocationData_NiPoint3 {
extern "C" void AnimationStanceFireLocationData_NiPoint3_dtor(void* aElem);

struct Self
{
    char* m_p0;
};

struct Elem
{
    char m_a[0x08];
    char m_sub8[0x28];
};

void BSTArray_DestructItems_AnimationStanceFireLocationData(Self* self, unsigned int aiStartIndex, unsigned int aiCount)
{
    Elem* e = (Elem*)self->m_p0 + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
    {
        AnimationStanceFireLocationData_NiPoint3_dtor(&e->m_sub8);
        ++e;
    }
}
}   // namespace ns_BSTArray_DestructItems_AnimationStanceFireLocationData_NiPoint3

// @f4 0x140e8d760  bscore/BSTArray.inl:1452
namespace ns_BSTArray_SubGraphIdleRootData_BSTArrayHeapAllocator_DestructItems {
struct Element
{
    uint64_t pad00;
    BSFixedString_dtor_ name;
    uint64_t pad10;
};

struct Array
{
    Element* data;
};

void BSTArray_SubGraphIdleRootData_BSTArrayHeapAllocator_DestructItems(Array* array, uint32_t aiStartIndex, uint32_t aiCount)
{
    Element* element = &array->data[aiStartIndex];
    if (aiCount) {
        uint64_t i = aiCount;
        do {
            element->name.~BSFixedString_dtor_();
            ++element;
            --i;
        } while (i != 0);
    }
}
}   // namespace ns_BSTArray_SubGraphIdleRootData_BSTArrayHeapAllocator_DestructItems

// @f4 0x140e8d830  game/ai/AIProcess.h:344
extern "C" uint32_t EquippedWeaponData_GetClassType_local_static_guard;
extern "C" uint32_t EquippedWeaponData_GetClassType_uitype;
extern "C" void BSCRC32_GenerateCRC_char_ForceCaseMode(void* out, const char* name, uint32_t r8, uint32_t r9);

extern "C" uint32_t EquippedWeaponData_GetClassType()
{
    uint32_t flags = EquippedWeaponData_GetClassType_local_static_guard;
    if ((flags & 1) == 0) {
        EquippedWeaponData_GetClassType_local_static_guard = flags | 1;
        uint32_t result;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&result, "EquippedWeaponData", BSCRC32::FORCE_CASE_NONE, 0);
        EquippedWeaponData_GetClassType_uitype = result;
        return result;
    }
    return EquippedWeaponData_GetClassType_uitype;
}

// @f4 0x140e8db20  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_ActorInventoryEvent {
struct BSTEventSinkActorInventoryEvent;  // BSTEventSink<ActorInventoryEvent>

// BSTArray<BSTEventSink<ActorInventoryEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorInventoryEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkActorInventoryEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkActorInventoryEvent*));
}
}   // namespace ns_BSTArray_MoveItems_ActorInventoryEvent

// @f4 0x140e8db50  bscore/BSTArray.inl:1478
namespace ns_BSTArray_CommandedActorData_BSTArrayHeapAllocator_MoveItems {
struct CommandedActorData;  // CommandedActorData

// BSTArray<CommandedActorData, BSTArrayHeapAllocator>
struct CommandedActorDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void CommandedActorDataArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 16  /* sizeof(CommandedActorData) */);
}
}   // namespace ns_BSTArray_CommandedActorData_BSTArrayHeapAllocator_MoveItems

// @f4 0x140e8db80  bscore/BSTArray.inl:1478
namespace ns_BSTArray_SubGraphIdleRootData_BSTArrayHeapAllocator_MoveItems {
struct SubGraphIdleRootData;  // SubGraphIdleRootData

// BSTArray<SubGraphIdleRootData, BSTArrayHeapAllocator>
struct SubGraphIdleRootDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void SubGraphIdleRootDataArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 24  /* sizeof(SubGraphIdleRootData) */);
}
}   // namespace ns_BSTArray_SubGraphIdleRootData_BSTArrayHeapAllocator_MoveItems

// @f4 0x140e8dbb0  bscore/bstevent.h:207
namespace ns_BSTEventSource_ActorInventoryEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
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
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_ActorInventoryEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_ActorInventoryEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_ActorInventoryEvent_Notify

// @f4 0x140e8e0b0  bscore/bstevent.h:131
namespace ns_BSTEventSource_ActorInventoryEvent_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_ActorInventoryEvent_RegisterSink(EventSinkLists* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_ActorInventoryEvent_RegisterSink

// @f4 0x140e8e280  bscore/BSTArray.inl:1040
namespace ns_BSTArray_SubGraphIdleRootData_BSTArrayHeapAllocator_Remove {
class BSFixedString {
    const char* data;
public:
    ~BSFixedString();
};

struct SubGraphIdleRootData {
    SubgraphIdentifier subGraphID;
    BSFixedString idleRootName;
    signed char count;
    signed char activeCount;
    bool forFirstPerson;
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    void Remove(unsigned aiIndex, unsigned aiHowMany);
};

template <>
// src: PC_PDB_2019 0x140e8e280
void BSTArray<SubGraphIdleRootData, BSTArrayHeapAllocator>::Remove(unsigned aiIndex, unsigned aiHowMany)
{
    if (aiHowMany == size) {
        SubGraphIdleRootData* item = static_cast<SubGraphIdleRootData*>(data);
        if (item) {
            const unsigned total = size;
            for (unsigned i = 0; i < total; ++i)
                item[i].~SubGraphIdleRootData();
            size = 0;
        }
    } else {
        SubGraphIdleRootData* item = static_cast<SubGraphIdleRootData*>(data) + aiIndex;
        if (aiHowMany) {
            size_t count = aiHowMany;
            do {
                item->~SubGraphIdleRootData();
                ++item;
            } while (--count);
        }
        MoveItems(data, aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany, sizeof(SubGraphIdleRootData));
        size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_SubGraphIdleRootData_BSTArrayHeapAllocator_Remove

// @f4 0x140e8e350  bscore/BSTArray.inl:1076
namespace ns_BSTArray_SubGraphIdleRootData_BSTArrayHeapAllocator_RemoveAt {
struct Element
{
    uint64_t a, b, c;
};

struct Vector
{
    Element* first;   // 0x00
    Element* last;    // 0x08
    uint32_t count;             // 0x10

    void BSTArray_SubGraphIdleRootData_BSTArrayHeapAllocator_Remove(uint32_t index, uint32_t n);
    Element** BSTArray_SubGraphIdleRootData_BSTArrayHeapAllocator_RemoveAt(Element** out, Element** where);
};

Element** Vector::BSTArray_SubGraphIdleRootData_BSTArrayHeapAllocator_RemoveAt(Element** out, Element** aWhere)
{
    uint32_t index = (uint32_t)(*aWhere - first);
    BSTArray_SubGraphIdleRootData_BSTArrayHeapAllocator_Remove(index, 1);
    if (count == 0)
    {
        *out = 0;
        return out;
    }
    *out = first + index;
    return out;
}
}   // namespace ns_BSTArray_SubGraphIdleRootData_BSTArrayHeapAllocator_RemoveAt

// @f4 0x140e8e3e0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_ActorInventoryEvent {
void BSTArray_RemoveFast_ActorInventoryEvent(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_ActorInventoryEvent

// @f4 0x140e8e440  bscore/BSTArray.inl:1146
void BSTArray_CommandedActorData_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 16);
    array->elements.size -= count;
}

// @f4 0x140e8e4a0  bscore/BSTArray.inl:1121
namespace ns_BSTArray_SubGraphIdleRootData_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator {
// An element of 24 bytes.
struct Entry18
{
	uint64_t m_value00;
	uint64_t m_value08;
	uint64_t m_value10;
};

// An iterator over the array: a pointer to the element.
struct EntryIterator
{
	EntryIterator(Entry18* a_entry) : m_entry(a_entry) {}

	Entry18* m_entry;
};

// A BSTArray of 24-byte elements.
struct EntryArray : public BSTArrayHeapAllocator, public BSTArrayBase
{

	void BSTArray_SubGraphIdleRootData_BSTArrayHeapAllocator_RemoveFast_uint(uint32_t a_index, uint32_t a_count);
	EntryIterator BSTArray_SubGraphIdleRootData_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator(const EntryIterator& a_where);
};

// Removes the element the iterator points at and returns an iterator to the element that took its place.
EntryIterator EntryArray::BSTArray_SubGraphIdleRootData_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator(const EntryIterator& aWhere)
{
	uint32_t index = (uint32_t)(aWhere.m_entry - (Entry18*)data);
	BSTArray_SubGraphIdleRootData_BSTArrayHeapAllocator_RemoveFast_uint(index, 1);
	if (size == 0)
		return EntryIterator(0);
	return EntryIterator((Entry18*)data + index);
}
}   // namespace ns_BSTArray_SubGraphIdleRootData_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator

// @f4 0x140e8e530  bscore/BSTArray.inl:1146
namespace ns_BSTArray_SubGraphIdleRootData_BSTArrayHeapAllocator_RemoveFast_uint {
class BSFixedString;
extern void BSFixedString_dtor(BSFixedString*);

class BSFixedString {
    const char* data;
public:
    ~BSFixedString() { BSFixedString_dtor(this); }
};

struct SubGraphIdleRootData {
    SubgraphIdentifier subGraphID;
    BSFixedString idleRootName;
    signed char count;
    signed char activeCount;
    bool forFirstPerson;
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    void RemoveFast(unsigned aiIndex, unsigned aiHowMany);
};

template<>
// src: PC_PDB_2019 0x140e8e530
void BSTArray<SubGraphIdleRootData, BSTArrayHeapAllocator>::RemoveFast(unsigned aiIndex, unsigned aiHowMany)
{
    unsigned remaining = size - aiIndex - aiHowMany;
    unsigned moved = remaining < aiHowMany ? remaining : aiHowMany;
    SubGraphIdleRootData* first = static_cast<SubGraphIdleRootData*>(data) + aiIndex;
    for (unsigned i = 0; i < aiHowMany; ++i)
        first[i].~SubGraphIdleRootData();
    MoveItems(data, aiIndex, size - moved, moved, sizeof(SubGraphIdleRootData));
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_SubGraphIdleRootData_BSTArrayHeapAllocator_RemoveFast_uint

// @f4 0x140e8e5e0  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_BSClothExtraData {
void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_RemoveHeadPage_BSClothExtraData(NodeQueue* queue, bool abFreeMemory)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (abFreeMemory)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BSClothExtraData

// @f4 0x140e8e660  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_SubgraphIdentifier_32 {
void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_RemoveHeadPage_SubgraphIdentifier_32(NodeQueue* queue, bool abFreeMemory)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (abFreeMemory)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_SubgraphIdentifier_32

// @f4 0x140e8e6e0  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_BSClothExtraData_BSTObjectArenaScrapAlloc_32_Reserve {
void* BSTObjectArenaScrapAlloc_Allocate(BlockPool* pool, size_t size);

void** BSTObjectArena_BSClothExtraData_BSTObjectArenaScrapAlloc_32_Reserve(BlockPool* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock*)BSTObjectArenaScrapAlloc_Allocate(pool, sizeof(PoolBlock));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace ns_BSTObjectArena_BSClothExtraData_BSTObjectArenaScrapAlloc_32_Reserve

// @f4 0x140e8e770  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_BGSBehaviorRootData_BSTObjectArenaScrapAlloc_32_Reserve {
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x400];
    Block* next;
};
struct Queue {
    uint64_t u0;
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_BGSBehaviorRootData_BSTObjectArenaScrapAlloc_32_Reserve(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x400) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaScrapAlloc_Allocate(q, 0x408);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x20;
    return slot;
}
}   // namespace ns_BSTObjectArena_BGSBehaviorRootData_BSTObjectArenaScrapAlloc_32_Reserve

// @f4 0x140e8e800  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_SubgraphIdentifier_BSTObjectArenaScrapAlloc_32_Reserve {
void* BSTObjectArenaScrapAlloc_Allocate(BlockPool* pool, size_t size);

void** BSTObjectArena_SubgraphIdentifier_BSTObjectArenaScrapAlloc_32_Reserve(BlockPool* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock*)BSTObjectArenaScrapAlloc_Allocate(pool, sizeof(PoolBlock));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace ns_BSTObjectArena_SubgraphIdentifier_BSTObjectArenaScrapAlloc_32_Reserve

// @f4 0x140e8e8a0  game/savegame/buffers/BGSSaveGameBuffer.h:95
int32_t BGSSaveGameBuffer_SaveDataEndian(void* a, void* b, void* c, uint32_t size, uint32_t d);   // the general form

// src: the function's name is not known. BGSSaveGameBuffer_SaveDataEndian with a size of 4.
int32_t BGSSaveGameBuffer_SaveData_hkVector4f(void* a, void* b, void* c, uint32_t d)
{
    return BGSSaveGameBuffer_SaveDataEndian(a, b, c, 4, d);
}

// @f4 0x140e8e910  bscore/BSTArray.inl:451
namespace ns_BSTArray_BSClothExtraData_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_BSClothExtraData_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_BSClothExtraData_BSTArrayHeapAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 8);
}
}   // namespace ns_BSTArray_BSClothExtraData_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x140e8e950  bscore/BSTArray.inl:451
namespace ns_BSTArray_IKeywordFormBase_BSScrapArrayAllocator_SetAllocSize {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_IKeywordFormBase_BSScrapArrayAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_IKeywordFormBase_BSScrapArrayAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 8);
}
}   // namespace ns_BSTArray_IKeywordFormBase_BSScrapArrayAllocator_SetAllocSize

// @f4 0x140e8ea50  bscore/BSTArray.inl:380
namespace ns_BSTArray_BSClothExtraData_BSTArrayHeapAllocator_SetSize {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_BSClothExtraData_BSTArrayHeapAllocator_SetSize(PointerArray* array, uint32_t aiNewSize)
{
    bool ok = true;
    if (aiNewSize == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (aiNewSize == array->base.size) {
        ok = true;
    } else if (aiNewSize > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(&array->allocator, aiNewSize, 8);
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(&array->allocator, aiNewSize, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = aiNewSize;
    }
    return ok;
}
}   // namespace ns_BSTArray_BSClothExtraData_BSTArrayHeapAllocator_SetSize

// @f4 0x140e8eaf0  bscore/bstevent.h:166
namespace ns_BSTEventSource_ActorInventoryEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_ActorInventoryEvent(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_ActorInventoryEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_ActorInventoryEvent_UnregisterSink

// @f4 0x140e8ec90  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hknpMotionCinfo_expandOne {
struct Allocator;

// A 0x70-byte element.
struct hknpMotionCinfo
{
    hknpMotionCinfo() { hknpMotionCinfo_ctor(); }
    void hknpMotionCinfo_ctor() throw(); // constructor

    uint8_t unk00[0x70];
};

// A Havok-style array: capacityAndFlags is negative when the storage is not owned.
struct Array
{
    hknpMotionCinfo& hkArrayBase_hknpMotionCinfo_expandOne(Allocator* allocator);

    hknpMotionCinfo* data;             // 0x00
    int32_t         size;             // 0x08
    int32_t         capacityAndFlags; // 0x0C
};

void hkArrayUtil_reserveMore(Allocator* allocator, Array* array, int32_t itemSize); // grows the array

// Appends a default-constructed item and returns it.
hknpMotionCinfo& Array::hkArrayBase_hknpMotionCinfo_expandOne(Allocator* alloc)
{
    if (size == (capacityAndFlags & 0x3FFFFFFF))
    {
        hkArrayUtil_reserveMore(alloc, this, sizeof(hknpMotionCinfo));
    }
    new (&data[size]) hknpMotionCinfo();
    return data[size++];
}
}   // namespace ns_hkArrayBase_hknpMotionCinfo_expandOne

// @f4 0x140e8eda0  bscore/BSTObjectArena.h:555
namespace ns_BSTObjectArena_BSClothExtraData_BSTObjectArenaScrapAlloc_32_begin {
inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_BSClothExtraData_BSTObjectArenaScrapAlloc_32_begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_BSClothExtraData_BSTObjectArenaScrapAlloc_32_begin

// @f4 0x140e8ee10  bscore/BSTObjectArena.h:555
namespace ns_BSTObjectArena_SubgraphIdentifier_BSTObjectArenaScrapAlloc_32_begin {
inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_SubgraphIdentifier_BSTObjectArenaScrapAlloc_32_begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_SubgraphIdentifier_BSTObjectArenaScrapAlloc_32_begin

// @f4 0x140e8eff0  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_hknpMotionCinfo_hkContainerHeapAllocator_expandOne {
extern "C" void hkArrayUtil_reserveMore(void* a, void* b, uint32_t c);
extern "C" void hknpMotionCinfo_ctor(void* self);
extern "C" char hkContainerHeapAllocator_s_alloc;

struct Cls {
    void* data;
    int32_t size;
    uint32_t flags;
};

extern "C" void* hkArray_hknpMotionCinfo_hkContainerHeapAllocator_expandOne(Cls* self)
{
    uint32_t cap = self->flags & 0x3FFFFFFF;
    if (static_cast<uint32_t>(self->size) == cap) {
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, self, 0x70);
    }
    void* item = reinterpret_cast<uint8_t*>(self->data) + static_cast<int64_t>(self->size) * 0x70;
    if (item != nullptr) {
        hknpMotionCinfo_ctor(item);
    }
    void* result = reinterpret_cast<uint8_t*>(self->data) + static_cast<int64_t>(self->size) * 0x70;
    self->size = self->size + 1;
    return result;
}
}   // namespace ns_hkArray_hknpMotionCinfo_hkContainerHeapAllocator_expandOne

// @f4 0x142aa8890  game/ai/AIProcess_MiddleHigh.cpp:201
namespace ns_init_MiddleHighProcessData_DoorRefListCrime {
void atexit_MiddleHighProcessData_DoorRefListCrime();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MiddleHighProcessData_DoorRefListCrime()
{
    atexit_atonexit(atexit_MiddleHighProcessData_DoorRefListCrime);
}
}   // namespace ns_init_MiddleHighProcessData_DoorRefListCrime

// @f4 0x142aa88a0  game/ai/AIProcess_MiddleHigh.cpp:10069
namespace ns_init_EditorDeadClothCacheExtraData_ExtraDataStr {
class BSFixedString;

extern BSFixedString EditorDeadClothCacheExtraData_ExtraDataStr;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_EditorDeadClothCacheExtraData_ExtraDataStr();

// src: The initializer's string literal supplies the name.
void InitializeCcedFixedString()
{
    BSFixedString_ctor_char(&EditorDeadClothCacheExtraData_ExtraDataStr, "CCED");
    atexit_atonexit(atexit_EditorDeadClothCacheExtraData_ExtraDataStr);
}
}   // namespace ns_init_EditorDeadClothCacheExtraData_ExtraDataStr

// @f4 0x142aa89c0  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_AIProcess_MiddleHigh {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_AIProcess_MiddleHigh();

void init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_AIProcess_MiddleHigh()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_AIProcess_MiddleHigh);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_AIProcess_MiddleHigh

// @f4 0x142aa89e0  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes_AIProcess_MiddleHigh {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes_AIProcess_MiddleHigh();

void init_BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes_AIProcess_MiddleHigh()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes_AIProcess_MiddleHigh);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes_AIProcess_MiddleHigh

// @f4 0x142aa8a00  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_AIProcess_MiddleHigh {
extern unsigned char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_AIProcess_MiddleHigh();

void init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_AIProcess_MiddleHigh()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_AIProcess_MiddleHigh);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_AIProcess_MiddleHigh

// @f4 0x142aa8a20  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureSandboxExecState_AIProcess_MiddleHigh {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureSandboxExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureSandboxExecState_AIProcess_MiddleHigh();

void init_BGSTypedItem_TypeName_BGSProcedureSandboxExecState_AIProcess_MiddleHigh()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureSandboxExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureSandboxExecState_AIProcess_MiddleHigh);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureSandboxExecState_AIProcess_MiddleHigh

// @f4 0x142aa8a40  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_AIProcess_MiddleHigh {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeProcedure[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_AIProcess_MiddleHigh();

void init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_AIProcess_MiddleHigh()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeProcedure);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_AIProcess_MiddleHigh);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_AIProcess_MiddleHigh

// @f4 0x142aa8a60  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_AIProcess_MiddleHigh {
extern const char* BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;
void BSFixedString_ctor(const char** string);
void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_AIProcess_MiddleHigh();
int atexit_atonexit(void (*callback)());

// src: REASONED initializes the static fixed string and registers its destructor.
int InitializeStaticEmptyFixedString() {
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName);
    return atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_AIProcess_MiddleHigh);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_AIProcess_MiddleHigh

// @f4 0x142aa8a80  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_AIProcess_MiddleHigh {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_AIProcess_MiddleHigh();

void init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_AIProcess_MiddleHigh()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_AIProcess_MiddleHigh);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_AIProcess_MiddleHigh

// @f4 0x142aa8aa0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_AIProcess_MiddleHigh {
extern unsigned char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_AIProcess_MiddleHigh();

void init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_AIProcess_MiddleHigh()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_AIProcess_MiddleHigh);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_AIProcess_MiddleHigh

// @f4 0x142aa8ac0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_AIProcess_MiddleHigh {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_AIProcess_MiddleHigh();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_AIProcess_MiddleHigh()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_AIProcess_MiddleHigh);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_AIProcess_MiddleHigh

// @f4 0x142aa8ae0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_AIProcess_MiddleHigh {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_AIProcess_MiddleHigh();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_AIProcess_MiddleHigh()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_AIProcess_MiddleHigh);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_AIProcess_MiddleHigh

// @f4 0x142aa8b00  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_AIProcess_MiddleHigh {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_AIProcess_MiddleHigh();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_AIProcess_MiddleHigh()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_AIProcess_MiddleHigh);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_AIProcess_MiddleHigh

// @f4 0x142aa8b20  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_AIProcess_MiddleHigh {
extern unsigned char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_AIProcess_MiddleHigh();

void init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_AIProcess_MiddleHigh()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_AIProcess_MiddleHigh);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_AIProcess_MiddleHigh

// @f4 0x142aa8b40  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_AIProcess_MiddleHigh {
// init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_AIProcess_MiddleHigh: 32 bytes.
// One-time registration hook: registers the global state object, then hands
// the dispatcher its work item in tail position.
// src: reasoned name from call graph (init hook -> dispatch).

extern char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;
extern char atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_AIProcess_MiddleHigh;

extern void BSFixedString_ctor(void* state);
extern void atexit_atonexit(void* item);

void init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_AIProcess_MiddleHigh()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState);
    return atexit_atonexit(&atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_AIProcess_MiddleHigh);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_AIProcess_MiddleHigh

// @f4 0x142aa8b60  game/ai/AIProcess_MiddleHigh.cpp:302
extern int CommandedActorDataSpinLock_uiLockCount;

void init_CommandedActorDataSpinLock()
{
    CommandedActorDataSpinLock_uiLockCount = 0;
}

// @f4 0x142aa8b70  bscore/bscoremath.h:47
namespace ns_init_DEG_15_AIProcess_MiddleHigh {
extern float DEG_1_AIProcess_MiddleHigh;
extern float real_41700000;
extern float DEG_15_AIProcess_MiddleHigh;

void init_DEG_15_AIProcess_MiddleHigh()
{
	DEG_15_AIProcess_MiddleHigh = real_41700000 * DEG_1_AIProcess_MiddleHigh;
}
}   // namespace ns_init_DEG_15_AIProcess_MiddleHigh

// @f4 0x142aa8b90  bscore/bscoremath.h:44
namespace ns_init_DEG_1_AIProcess_MiddleHigh {
extern float DEG_TO_RAD_AIProcess_MiddleHigh;
extern float DEG_1_AIProcess_MiddleHigh;

void init_DEG_1_AIProcess_MiddleHigh()
{
    DEG_1_AIProcess_MiddleHigh = DEG_TO_RAD_AIProcess_MiddleHigh;
}
}   // namespace ns_init_DEG_1_AIProcess_MiddleHigh

// @f4 0x142aa8bb0  bscore/bscoremath.h:52
namespace ns_init_DEG_90_AIProcess_MiddleHigh {
extern float DEG_1_AIProcess_MiddleHigh;
extern float real_42b40000;
extern float DEG_90_AIProcess_MiddleHigh;

void init_DEG_90_AIProcess_MiddleHigh()
{
	DEG_90_AIProcess_MiddleHigh = real_42b40000 * DEG_1_AIProcess_MiddleHigh;
}
}   // namespace ns_init_DEG_90_AIProcess_MiddleHigh

// @f4 0x142aa8bd0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_AIProcess_MiddleHigh[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_AIProcess_MiddleHigh()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_AIProcess_MiddleHigh, 0);
}

// @f4 0x142aa8be0  game/ai/AIProcess_MiddleHigh.cpp:5124
extern int MountNodeCreateLock_uiLockCount;

void init_MountNodeCreateLock()
{
    MountNodeCreateLock_uiLockCount = 0;
}

// @f4 0x142aa8bf0  game/ai/AIProcess_MiddleHigh.cpp:213
namespace ns_init_WeaponCullBooleanMask {
extern uint32_t WeaponCullBooleanNumBits;
extern uint32_t WeaponCullBooleanMask;

// Stores a mask of the low N bits (N at 0x145ac7994) into 0x145ac79a8.
void init_WeaponCullBooleanMask()
{
    WeaponCullBooleanMask = (1 << WeaponCullBooleanNumBits) - 1;
}
}   // namespace ns_init_WeaponCullBooleanMask

// @f4 0x142aa8c10  game/ai/AIProcess_MiddleHigh.cpp:209
namespace ns_init_WeaponCullBooleanNumBits {
extern int WeaponCullCounterNumBits;
extern int WeaponCullBooleanNumBits;

// Static initialiser: the remaining slot count out of eight.
void init_WeaponCullBooleanNumBits()
{
    WeaponCullBooleanNumBits = 8 - WeaponCullCounterNumBits;
}
}   // namespace ns_init_WeaponCullBooleanNumBits

// @f4 0x142aa8c30  game/ai/AIProcess_MiddleHigh.cpp:199
namespace ns_init_bAllowShadowcasterNPCLights {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INIPrefSettingCollection* SettingT_INIPrefSettingCollection_pCollection;   // the INIPrefSettingCollection singleton
extern Setting bAllowShadowcasterNPCLights;   // INIPrefSetting "bAllowShadowcasterNPCLights:Display"
void SettingT_INIPrefSettingCollection_InitCollection();   // creates the INIPrefSettingCollection singleton on first use
void atexit_bAllowShadowcasterNPCLights();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INIPrefSetting "bAllowShadowcasterNPCLights:Display": registers it with the INIPrefSettingCollection.
// src: STRING "bAllowShadowcasterNPCLights:Display" (the key of the setting at bAllowShadowcasterNPCLights)
void InitINIPrefSetting_bAllowShadowcasterNPCLights_Display()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->Add(&bAllowShadowcasterNPCLights);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bAllowShadowcasterNPCLights);
}
}   // namespace ns_init_bAllowShadowcasterNPCLights

// @f4 0x142aa8e50  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_AIProcess_MiddleHigh {
extern float fHk2BSScaleSC_AIProcess_MiddleHigh;
extern float fBS2HkScaleSC_AIProcess_MiddleHigh;

float init_bhkConvert_fBS2HkScaleSC_AIProcess_MiddleHigh()
{
    fBS2HkScaleSC_AIProcess_MiddleHigh = 1.0f / fHk2BSScaleSC_AIProcess_MiddleHigh;
    return 1.0f / fHk2BSScaleSC_AIProcess_MiddleHigh;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_AIProcess_MiddleHigh

// @f4 0x142aa9030  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_AIProcess_MiddleHigh {
extern float DEG_15_AIProcess_MiddleHigh;
extern float fMaxAngleToConsiderForwardC_AIProcess_MiddleHigh;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_AIProcess_MiddleHigh()
{
    fMaxAngleToConsiderForwardC_AIProcess_MiddleHigh = DEG_15_AIProcess_MiddleHigh;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_AIProcess_MiddleHigh

// @f4 0x142aa9050  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_AIProcess_MiddleHigh {
extern float DEG_15_AIProcess_MiddleHigh;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_AIProcess_MiddleHigh;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_AIProcess_MiddleHigh()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_AIProcess_MiddleHigh = DEG_15_AIProcess_MiddleHigh;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_AIProcess_MiddleHigh

// @f4 0x142aa9150  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_AIProcess_MiddleHigh {
extern float DEG_1_AIProcess_MiddleHigh;
extern float fSmallAngleS_AIProcess_MiddleHigh;

void init_Movement_Constants_fSmallAngleS_AIProcess_MiddleHigh()
{
    fSmallAngleS_AIProcess_MiddleHigh = DEG_1_AIProcess_MiddleHigh;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_AIProcess_MiddleHigh

// @f4 0x142aa9170  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_AIProcess_MiddleHigh {
extern float DEG_1_AIProcess_MiddleHigh;
extern float fSmallAngleSpeedS_AIProcess_MiddleHigh;

void init_Movement_Constants_fSmallAngleSpeedS_AIProcess_MiddleHigh()
{
    fSmallAngleSpeedS_AIProcess_MiddleHigh = DEG_1_AIProcess_MiddleHigh;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_AIProcess_MiddleHigh

// @f4 0x142aa9190  game/ai/AIProcess_MiddleHigh.cpp:1009
namespace ns_init_spPoseBoundUnitBoxShape {
void atexit_spPoseBoundUnitBoxShape();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_spPoseBoundUnitBoxShape()
{
    atexit_atonexit(atexit_spPoseBoundUnitBoxShape);
}
}   // namespace ns_init_spPoseBoundUnitBoxShape

// @f4 0x142aa91a0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_AIProcess_MiddleHigh {
extern float fBS2HkScaleSC_AIProcess_MiddleHigh;
extern float vBS2HkScaleSC_AIProcess_MiddleHigh;
extern float vBS2HkScaleSC_m128_f32_1_AIProcess_MiddleHigh;
extern float vBS2HkScaleSC_m128_f32_2_AIProcess_MiddleHigh;

void init_bhkConvert_vBS2HkScaleSC_AIProcess_MiddleHigh()
{
	vBS2HkScaleSC_AIProcess_MiddleHigh = fBS2HkScaleSC_AIProcess_MiddleHigh;
	vBS2HkScaleSC_m128_f32_1_AIProcess_MiddleHigh = fBS2HkScaleSC_AIProcess_MiddleHigh;
	vBS2HkScaleSC_m128_f32_2_AIProcess_MiddleHigh = fBS2HkScaleSC_AIProcess_MiddleHigh;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_AIProcess_MiddleHigh

// @f4 0x142aa91d0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_AIProcess_MiddleHigh {
extern float fHk2BSScaleSC_AIProcess_MiddleHigh;
extern float vHk2BSScaleSC_AIProcess_MiddleHigh;
extern float vHk2BSScaleSC_m128_f32_1_AIProcess_MiddleHigh;
extern float vHk2BSScaleSC_m128_f32_2_AIProcess_MiddleHigh;

void init_bhkConvert_vHk2BSScaleSC_AIProcess_MiddleHigh()
{
	vHk2BSScaleSC_AIProcess_MiddleHigh = fHk2BSScaleSC_AIProcess_MiddleHigh;
	vHk2BSScaleSC_m128_f32_1_AIProcess_MiddleHigh = fHk2BSScaleSC_AIProcess_MiddleHigh;
	vHk2BSScaleSC_m128_f32_2_AIProcess_MiddleHigh = fHk2BSScaleSC_AIProcess_MiddleHigh;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_AIProcess_MiddleHigh

// @f4 0x142bdf960
namespace ns_atexit_MiddleHighProcessData_DoorRefListCrime {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The engine's heap, set up on first use.
inline MemoryManager* GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct ListNode;
void BSSimpleList_TESObjectREFR_dtor(ListNode* node);

// A node of a singly linked list, freed through the engine's heap.
struct ListNode {
    ~ListNode() { BSSimpleList_TESObjectREFR_dtor(this); }
    void operator delete(void* block) { MemoryManager_Deallocate(GetMemoryManager(), block, false); }

    void* item;
    ListNode* next;
};

extern ListNode* MiddleHighProcessData_DoorRefListCrime_m_pkNext;
extern ListNode* MiddleHighProcessData_DoorRefListCrime;

// Exit-time teardown of a global list: unlinks and deletes the nodes one by one from the head, then clears the
// second pointer.
void atexit_MiddleHighProcessData_DoorRefListCrime()
{
    while (MiddleHighProcessData_DoorRefListCrime_m_pkNext) {
        ListNode* next = MiddleHighProcessData_DoorRefListCrime_m_pkNext->next;
        MiddleHighProcessData_DoorRefListCrime_m_pkNext->next = 0;
        delete MiddleHighProcessData_DoorRefListCrime_m_pkNext;
        MiddleHighProcessData_DoorRefListCrime_m_pkNext = next;
    }
    MiddleHighProcessData_DoorRefListCrime = 0;
}
}   // namespace ns_atexit_MiddleHighProcessData_DoorRefListCrime

// @f4 0x142bdf9f0
namespace ns_atexit_EditorDeadClothCacheExtraData_ExtraDataStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char EditorDeadClothCacheExtraData_ExtraDataStr;
void BSFixedString_dtor(void *object);

void atexit_EditorDeadClothCacheExtraData_ExtraDataStr() { BSFixedString_dtor(&EditorDeadClothCacheExtraData_ExtraDataStr); }
}   // namespace ns_atexit_EditorDeadClothCacheExtraData_ExtraDataStr

// @f4 0x142bdfa00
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

// @f4 0x142bdfac0
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_AIProcess_MiddleHigh {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_AIProcess_MiddleHigh() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_AIProcess_MiddleHigh

// @f4 0x142bdfad0
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes_AIProcess_MiddleHigh {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes_AIProcess_MiddleHigh() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes_AIProcess_MiddleHigh

// @f4 0x142bdfae0
namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_AIProcess_MiddleHigh {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_AIProcess_MiddleHigh() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_AIProcess_MiddleHigh

// @f4 0x142bdfaf0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureSandboxExecState_AIProcess_MiddleHigh {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureSandboxExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureSandboxExecState_AIProcess_MiddleHigh() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureSandboxExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureSandboxExecState_AIProcess_MiddleHigh

// @f4 0x142bdfb00
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeProcedure;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_AIProcess_MiddleHigh() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeProcedure); }

// @f4 0x142bdfb10
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_AIProcess_MiddleHigh {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_AIProcess_MiddleHigh() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_AIProcess_MiddleHigh

// @f4 0x142bdfb20
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_AIProcess_MiddleHigh {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_AIProcess_MiddleHigh() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_AIProcess_MiddleHigh

// @f4 0x142bdfb30
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_AIProcess_MiddleHigh {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_AIProcess_MiddleHigh() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_AIProcess_MiddleHigh

// @f4 0x142bdfb40
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_AIProcess_MiddleHigh {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_AIProcess_MiddleHigh() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_AIProcess_MiddleHigh

// @f4 0x142bdfb50
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_AIProcess_MiddleHigh {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_AIProcess_MiddleHigh() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_AIProcess_MiddleHigh

// @f4 0x142bdfb60
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_AIProcess_MiddleHigh {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_AIProcess_MiddleHigh() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_AIProcess_MiddleHigh

// @f4 0x142bdfb70
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_AIProcess_MiddleHigh {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_AIProcess_MiddleHigh() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_AIProcess_MiddleHigh

// @f4 0x142bdfb80
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_AIProcess_MiddleHigh {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_AIProcess_MiddleHigh() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_AIProcess_MiddleHigh

// @f4 0x142bdfb90
namespace ns_atexit_bAllowShadowcasterNPCLights {


extern INIPrefSettingCollection* SettingT_INIPrefSettingCollection_pCollection;
extern void* bAllowShadowcasterNPCLights;
extern unsigned char SettingT_INIPrefSettingCollection_vftable[];
void SettingT_INIPrefSettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bAllowShadowcasterNPCLights:Display" (the key of the setting at bAllowShadowcasterNPCLights)
void DestroyINIPrefSetting_bAllowShadowcasterNPCLights_Display()
{
	bAllowShadowcasterNPCLights = SettingT_INIPrefSettingCollection_vftable;
	SettingT_INIPrefSettingCollection_InitCollection();
	SettingT_INIPrefSettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bAllowShadowcasterNPCLights));
	Setting_dtor(&bAllowShadowcasterNPCLights);
}
}   // namespace ns_atexit_bAllowShadowcasterNPCLights

// @f4 0x142bdfe50
namespace ns_atexit_spPoseBoundUnitBoxShape {
class hkReferencedObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void getClassType();
    virtual void DeleteThis();  // slot 3

    // Drops one reference (the low 16 bits at +8), deleting the object on the last one; nothing when its size is 0.
    void RemoveReference()
    {
        if (size != 0) {
            long* word = reinterpret_cast<long*>(&references);
            uint32_t old;
            uint32_t next;
            do {
                old = *word;
                next = (((old - 1) ^ old) & 0xFFFF) ^ old;
            } while (static_cast<uint32_t>(_InterlockedCompareExchange(word, next, old)) != old);
            if (!static_cast<uint16_t>(next)) {
                DeleteThis();
            }
        }
    }

    uint16_t references;  // 08
    uint16_t size;        // 0A
};
extern hkReferencedObject* spPoseBoundUnitBoxShape;

// Releases the reference held at 0x145ac79b8 and clears it.
void atexit_spPoseBoundUnitBoxShape()
{
    if (spPoseBoundUnitBoxShape) {
        spPoseBoundUnitBoxShape->RemoveReference();
    }
    spPoseBoundUnitBoxShape = 0;
}
}   // namespace ns_atexit_spPoseBoundUnitBoxShape
