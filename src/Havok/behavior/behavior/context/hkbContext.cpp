// Functions of Havok/behavior/behavior/context/hkbContext in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "BSTArray.h"
#include "shared/SharedObject.h"
#include "shared/hkbVariableBindingSet.h"
#include "havok_base.h"
#include "types/hkbAttachmentManager.h"

// @f4 0x141720420  Havok/behavior/behavior/context/hkbContext.cpp:41
namespace ns_hkbContext_ctor {
// Shared object with a 16-bit use count in the low half of its counter word; the high half
// is nonzero while the object takes part in counting.
struct hkbPhysicsInterface
{
    virtual void Unk00();
    virtual void Unk01();
    virtual void getClassType();
    virtual void DeleteThis();  // 18

    uint16_t useCount;  // 08
    uint16_t counted;   // 0A
};

// Adds one to the low 16 bits of the counter word, leaving the high half alone.
__forceinline void AddUse(hkbPhysicsInterface* object)
{
    if (object && object->counted) {
        long* word = (long*)&object->useCount;
        long old;
        do {
            old = *word;
        } while (_InterlockedCompareExchange(word, ((old + 1) ^ old) & 0xFFFF ^ old, old) != old);
    }
}

// Removes one from the low 16 bits; deletes the object when they reach zero.
__forceinline void ReleaseUse(hkbPhysicsInterface* object)
{
    if (object && object->counted) {
        long* word = (long*)&object->useCount;
        long old;
        long updated;
        do {
            old = *word;
            updated = ((old - 1) ^ old) & 0xFFFF ^ old;
        } while (_InterlockedCompareExchange(word, updated, old) != old);
        if ((uint16_t)updated == 0) {
            object->DeleteThis();
        }
    }
}

// Pointer that holds a use on a CountedShared.
struct CountedSharedPtr
{
    CountedSharedPtr() : object(0) {}
    __forceinline CountedSharedPtr& operator=(const CountedSharedPtr& other)
    {
        AddUse(other.object);
        ReleaseUse(object);
        object = other.object;
        return *this;
    }

    hkbPhysicsInterface* object;
};

struct Owner;
void hkbAttachmentManager_setPhysicsInterface(Owner* owner, hkbPhysicsInterface* object);

// Record with a counted shared object and an owner that is told about it.
struct hkbContext
{
    hkbContext* hkbContext_ctor(const hkbContext& other);

    uint64_t m_character;
    uint64_t m_rootBehavior;
    uint64_t m_behavior;
    uint64_t m_nodeToIndexMap;
    uint64_t m_eventQueue;
    uint64_t m_sharedEventQueue;
    uint64_t m_generatorOutputListener;
    uint64_t m_syncVariableSetup;
    bool m_eventTriggeredTransition;
    uint64_t m_nodeIdToInternalState;
    CountedSharedPtr shared;  // 50
    Owner* owner;    // 58
};

// Copy-constructs this record from another: copies the plain fields, takes a use on the
// shared object and registers it with the owner when there is one.
hkbContext* hkbContext::hkbContext_ctor(const hkbContext& other)
{
    shared.object = 0;
    m_character = other.m_character;
    m_rootBehavior = other.m_rootBehavior;
    m_behavior = other.m_behavior;
    m_nodeToIndexMap = other.m_nodeToIndexMap;
    m_eventQueue = other.m_eventQueue;
    m_sharedEventQueue = other.m_sharedEventQueue;
    m_generatorOutputListener = other.m_generatorOutputListener;
    m_syncVariableSetup = other.m_syncVariableSetup;
    m_eventTriggeredTransition = other.m_eventTriggeredTransition;
    m_nodeIdToInternalState = other.m_nodeIdToInternalState;
    shared = other.shared;
    owner = other.owner;
    if (owner) {
        hkbAttachmentManager_setPhysicsInterface(owner, shared.object);
    }
    return this;
}
}   // namespace ns_hkbContext_ctor

// @f4 0x141720530  Havok/behavior/behavior/context/hkbContext.cpp:75
namespace ns_hkbContext_ctor_hkbCharacter {
class hkbCharacter;
class hkbBehaviorGraph;

class hkReferencedObject {
public:
    void* pVtable;
    union {
        volatile long iReferences;
        struct {
            uint16_t usCount;
            uint16_t usAllocatedSize;
        };
    };

    void AddReference() const {
        if (!usAllocatedSize) {
            return;
        }
        long iBefore;
        long iAfter;
        do {
            iBefore = iReferences;
            union PackedCount {
                long iWord;
                struct {
                    unsigned uiCount : 16;
                    unsigned uiAlloc : 16;
                };
            } kNext;
            kNext.iWord = iBefore;
            ++kNext.uiCount;
            iAfter = kNext.iWord;
        } while (_InterlockedCompareExchange(
                     &const_cast<hkReferencedObject*>(this)->iReferences,
                     iAfter,
                     iBefore) != iBefore);
    }
};

class hkbPhysicsInterface : public hkReferencedObject {};

void hkbAttachmentManager_setPhysicsInterface(hkbAttachmentManager* apManager, hkbPhysicsInterface* apPhysics);


struct PhysicsRefPtr {
    hkbPhysicsInterface* pPtr;

    explicit PhysicsRefPtr(hkbPhysicsInterface* apPtr) {
        if (apPtr) {
            apPtr->AddReference();
        }
        pPtr = apPtr;
    }
};

// src: PC_PDB_2019 0x141720530
class hkbEventQueue;
class hkbSharedEventQueue;
class hkbGeneratorOutputListener;
class hkbSyncVariableSetup;
class hkbContext {
public:
    hkbCharacter* m_character;
    hkbBehaviorGraph* pRootBehavior;
    hkbBehaviorGraph* pBehavior;
    const void* pNodeToIndexMap;
    hkbEventQueue* pEventQueue;
    hkbSharedEventQueue* pSharedEventQueue;
    hkbGeneratorOutputListener* pGeneratorOutputListener;
    hkbSyncVariableSetup* pSyncVariableSetup;
    hkBool m_eventTriggeredTransition;
    void* pNodeIdToInternalState;
    PhysicsRefPtr spPhysicsInterface;
    hkbAttachmentManager* pAttachmentManager;

    hkbContext(hkbCharacter* character, hkbPhysicsInterface* physicsInterface, hkbAttachmentManager* attachmentManager);
};

hkbContext::hkbContext(
    hkbCharacter* character,
    hkbPhysicsInterface* physicsInterface,
    hkbAttachmentManager* attachmentManager)
    : m_character(character),
      pRootBehavior(0),
      pBehavior(0),
      pNodeToIndexMap(0),
      pEventQueue(0),
      pSharedEventQueue(0),
      pGeneratorOutputListener(0),
      pSyncVariableSetup(0),
      m_eventTriggeredTransition(false),
      pNodeIdToInternalState(0),
      spPhysicsInterface(physicsInterface),
      pAttachmentManager(attachmentManager) {
    if (pAttachmentManager) {
        hkbAttachmentManager_setPhysicsInterface(pAttachmentManager, spPhysicsInterface.pPtr);
    }
}
}   // namespace ns_hkbContext_ctor_hkbCharacter

// @f4 0x1417205b0  Havok/behavior/behavior/context/hkbContext.cpp:85
namespace ns_hkbContext_dtor {
struct hkbPhysicsInterface {
    void** vtable;
    uint16_t refCount;
    uint16_t unk0a;
};

struct hkbContext {
    uint64_t unk00[10];
    hkbPhysicsInterface* m_physicsInterface;
};

extern "C" void hkbContext_dtor(hkbContext* self)
{
    hkbPhysicsInterface* p = self->m_physicsInterface;
    if (p != nullptr && p->unk0a != 0) {
        uint32_t oldVal;
        uint32_t newVal;
        do {
            oldVal = *(uint32_t*)&p->refCount;
            newVal = (oldVal - 1) ^ oldVal;
            newVal = (newVal & 0xFFFF) ^ oldVal;
        } while (_InterlockedCompareExchange((long*)&p->refCount, (long)newVal, (long)oldVal) != (long)oldVal);
        if ((uint16_t)newVal == 0) {
            void** vt = p->vtable;
            typedef void (*Dtor)(hkbPhysicsInterface*);
            ((Dtor)vt[3])(p);
        }
    }
    self->m_physicsInterface = nullptr;
}
}   // namespace ns_hkbContext_dtor

// @f4 0x141720620  Havok/behavior/behavior/context/hkbContext.cpp:98
uint64_t hkbContext_getPhysicsInterface(uint64_t self)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x50);
    if (!(value1 != 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self);
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + 0xa0);
        if (!(value3 == 0)) {
            const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3 + 0xf8);
            return value4;
        }
        return value3;
    }
    return value1;
}

// @f4 0x141720650  Havok/behavior/behavior/context/hkbContext.cpp:114
// src: reasoned layout: the fallback record keeps its value at +0x10
struct hkbProjectData {
    void* unk00;  // 00
    void* unk08;  // 08
    char value[8];  // 10
};

class hkbWorld;
struct hkbCharacter {
    char unk00[0x88];
    hkbProjectData* m_projectData;  // 88
    char unk90[0x10];
    hkbWorld* m_world;               // a0
};

struct hkbContext {
    hkbCharacter* m_character;  // 00
    void* getWorldUpWS() const;
};

void* hkbWorld_getUp(void* primary);

// src: reasoned; hkbWorld_getUp on the primary object, or the fallback record's +0x10 value. Name unknown.
void* hkbContext::getWorldUpWS() const
{
    hkbCharacter* inner = m_character;
    void* primary = inner->m_world;
    if (primary) {
        return hkbWorld_getUp(primary);
    }
    return inner->m_projectData->value;
}

// @f4 0x141720680  Havok/behavior/behavior/context/hkbContext.cpp:136
uint64_t hkbContext_getAttachmentManager(uint64_t self)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x58);
    if (!(value1 != 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self);
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + 0xa0);
        if (!(value3 == 0)) {
            const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3 + 0xf0);
            return value4;
        }
        return value3;
    }
    return value1;
}

// @f4 0x1417206b0  Havok/behavior/behavior/context/hkbContext.cpp:89
namespace ns_hkbContext_setPhysicsInterface {
struct hkbContext;

class hkbPhysicsInterface;
struct hkbContext
{
    uint8_t pad0[0x50];
    void* m_physicsInterface; // +0x50
    hkbAttachmentManager* m_attachmentManager; // +0x58
    void setPhysicsInterface(hkbPhysicsInterface* apArg2);
};


void hkbAttachmentManager_setPhysicsInterface(void*, void*);

struct hkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    int m_memSizeAndRefCount; // +0x8
};

static inline void HkAddReference(void* p)
{
    hkReferencedObject* o = (hkReferencedObject*)p;
    if (((o->m_memSizeAndRefCount >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m_memSizeAndRefCount;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    hkReferencedObject* o = (hkReferencedObject*)p;
    if (((o->m_memSizeAndRefCount >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m_memSizeAndRefCount;
        unsigned long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (0xffff0000 & oldVal) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->deleteThisReferencedObject();
        }
    }
}

void hkbContext::setPhysicsInterface(hkbPhysicsInterface* physicsInterface)
{
    if (physicsInterface != 0)
    {
        HkAddReference(physicsInterface);
    }
    if (m_physicsInterface != 0)
    {
        HkRemoveReference(m_physicsInterface);
    }
    (&m_physicsInterface)[0] = physicsInterface;
    if (m_attachmentManager != 0)
    {
        hkbAttachmentManager_setPhysicsInterface(m_attachmentManager, physicsInterface);
    }
}
}   // namespace ns_hkbContext_setPhysicsInterface

// @f4 0x141720750  Havok/behavior/behavior/context/hkbContext.cpp:157
namespace ns_hkbContext_isActive {
class hkbEventQueue;

class hkbBindable : public hkReferencedObject
{
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

struct hkbNodeInfo
{
    hkUint8 precedingMembers[0x3c];
    hkInt8 m_flags;

    bool isActive() const { return ((static_cast<unsigned int>(m_flags) >> 4) & 1) != 0; }
};

class hkbNode : public hkbBindable
{
public:
    hkUlong m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkInt8 m_cloneState;
    hkUint8 m_type;
    hkbNodeInfo* m_nodeInfo;
};

class hkbBehaviorGraph
{
public:
    hkbNode* getNodeClone(hkbNode* node) const;

    bool isActive(const hkbNode* node) const
    {
        const hkbNode* clone = getNodeClone(const_cast<hkbNode*>(node));
        return clone && clone->m_nodeInfo && clone->m_nodeInfo->isActive();
    }
};

class hkbCharacter
{
public:
    hkUint8 precedingMembers[0x80];
    hkbBehaviorGraph* m_behavior;
};

class hkbContext
{
public:
    bool isActive(hkbNode* node) const;

private:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_behavior;
    hkbEventQueue* m_eventQueue;
    hkPointerMap<hkbNode*, hkbNode*>* m_nodeToCloneMap;
};

// src: PC_PDB_2019 0x141720750
bool hkbContext::isActive(hkbNode* node) const
{
    if (m_nodeToCloneMap)
        return m_nodeToCloneMap->hasKey(node);

    const hkbBehaviorGraph* behavior = m_behavior ? m_behavior : m_character->m_behavior;
    return behavior->isActive(node);
}
}   // namespace ns_hkbContext_isActive

// @f4 0x141720800  Havok/behavior/behavior/context/hkbContext.cpp:169
namespace ns_hkbContext_sendEventToCharacter {
// src: PC_PDB_2019 0x141720800
// Havok behavior types (src: PC_PDB_2019, layouts from the claim's type table).
extern "C" {
void __declspec(dllimport) EnterCriticalSection(void* lock);
void __declspec(dllimport) LeaveCriticalSection(void* lock);
}

class hkMemoryAllocator {};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkArrayUtil {
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

class hkbNode {};

class hkbEventBase {
public:
    int m_id;
    char pad0[4];
    uint64_t m_payload;
};

class hkbEvent : public hkbEventBase {
public:
    hkbEvent() {}
    hkbEvent(const hkbEvent&) {}
    hkbNode* m_sender;
};

class hkbCharacter;

class hkbSymbolIdMap {
public:
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void getClassType() = 0;
    virtual void deleteThisReferencedObject() = 0;
    virtual int convertEventId(int id) const = 0;
};

template <class T> class hkQueue {
public:
    void enqueue(const T& event);
};

class hkbQueuedEvent {
public:
    int m_id;
    char pad0[4];
    uint64_t m_payload;
    hkbNode* m_sender;
    hkbCharacter* m_character;
    int m_queueIndex;
    char pad1[4];
};

class hkbEventQueue {
public:
    hkbQueuedEvent* m_data;
    int m_size;
    int m_capacity;
    char m_lock[0x28];
};

class hkbCharacter {
public:
    char reserved[0xb8];
    hkQueue<hkbEvent>* m_eventQueue;
};

class hkbContext {
public:
    char reserved[0x28];
    hkbEventQueue* m_eventQueue;

    void sendEventToCharacter(hkbEvent e, hkbCharacter* character, hkbSymbolIdMap* eventIdMap) const;
};

// src: PC_PDB_2019 0x141720800
void hkbContext::sendEventToCharacter(hkbEvent e, hkbCharacter* character, hkbSymbolIdMap* eventIdMap) const
{
    if (m_eventQueue)
    {
        const int id = eventIdMap->convertEventId(e.m_id);
        e.m_id = id;
        const uint64_t payload = e.m_payload;
        hkbNode* const sender = e.m_sender;
        hkbEventQueue* const queue = m_eventQueue;
        EnterCriticalSection(queue->m_lock);
        if (queue->m_size == (queue->m_capacity & 0x3fffffff))
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, queue, 0x28);
        hkbQueuedEvent* elem = queue->m_data + queue->m_size;
        if (elem)
        {
            elem->m_id = id;
            elem->m_payload = payload;
            elem->m_sender = sender;
            elem->m_character = character;
            elem->m_queueIndex = -1;
        }
        ++queue->m_size;
        LeaveCriticalSection(queue->m_lock);
    }
    else
    {
        hkbEvent copy;
        copy.m_id = e.m_id;
        copy.m_payload = e.m_payload;
        copy.m_sender = e.m_sender;
        hkQueue<hkbEvent>* const dest = character->m_eventQueue;
        if (eventIdMap)
            copy.m_id = eventIdMap->convertEventId(copy.m_id);
        dest->enqueue(copy);
    }
}
}   // namespace ns_hkbContext_sendEventToCharacter

// @f4 0x141720910  Havok/behavior/behavior/context/hkbContext.cpp:187
// Does nothing (an empty override or callback).
void hkbContext_markPhysicsForWrite()
{
}

// @f4 0x141720920  Havok/behavior/behavior/context/hkbContext.cpp:198
// Does nothing (an empty override or callback).
void hkbContext_unmarkPhysicsForWrite()
{
}

// @f4 0x141720930  Havok/behavior/behavior/context/hkbContext.cpp:209
// Does nothing (an empty override or callback).
void hkbContext_assertNotMultithreading()
{
}

// @f4 0x141720940  Havok/common/base/container/pointermap/hkpointermap.h:91
void* hkPointerMap_hkbNode_int_hkContainerHeapAllocator_StoreCast_hkbNode(void* value)
{
    return value;
}

// @f4 0x141720950  Havok/common/base/container/array/hkArrayUtil.inl:33
namespace ns_hkArrayUtil_constructWithCopy_hkbSharedEventQueue_QueueEntry {
struct QueueEntry
{
    uint32_t m_event_m_id;
    uint8_t unknown004[4];
    uint64_t m_event_m_payload;
    uint64_t m_event_m_sender;
    uint64_t m_character;
    uint32_t m_characterId;
};

void hkArrayUtil_constructWithCopy_hkbSharedEventQueue_QueueEntry(QueueEntry* t, int n, const QueueEntry* tcopy)
{
    int64_t index = n;
    if (n > 0)
    {
        QueueEntry* current = t;
        for (; index != 0; --index)
        {
            if (current != nullptr)
            {
                current->m_event_m_id = tcopy->m_event_m_id;
                current->m_event_m_payload = tcopy->m_event_m_payload;
                current->m_event_m_sender = tcopy->m_event_m_sender;
                current->m_character = tcopy->m_character;
                current->m_characterId = tcopy->m_characterId;
            }
            ++current;
        }
    }
}
}   // namespace ns_hkArrayUtil_constructWithCopy_hkbSharedEventQueue_QueueEntry

// @f4 0x1417209a0  Havok/common/base/types/hkBaseTypes.h:57
// hkAddByteOffsetConst_hkbSharedEventQueue_QueueEntry: adds a byte offset to a buffer pointer.
char* hkAddByteOffsetConst_hkbSharedEventQueue_QueueEntry(char* a, size_t b) {
    return a + b;
}

// @f4 0x1417209b0  Havok/common/base/types/hkrefptr.inl:49

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct LocalHkRefPtr {
    LocalHkRefPtr(hkReferencedObject* pointer);

    hkReferencedObject* object;
};

// src: reasoned (hkRefPtr constructor from a pointer: takes a reference)
LocalHkRefPtr::LocalHkRefPtr(hkReferencedObject* pointer)
{
    if (pointer)
        pointer->addReference();
    object = pointer;
}

// @f4 0x141720a00  Havok/common/base/types/hkrefptr.inl:11
struct LocalC {
    char* vptr;               // 0x00
};

// src: reasoned - constructor step that clears the vtable and returns the object
LocalC* hkRefPtr_hkbPhysicsInterface_ctor(LocalC* self)
{
    self->vptr = 0;
    return self;
}

// @f4 0x141720a10
// Record of a 32-bit key, three pointer-sized values and a trailing 32-bit value.
struct KeyedRecord {
    uint32_t key;
    void* first;
    void* second;
    void* third;
    uint32_t extra;

    KeyedRecord& hkbSharedEventQueue_QueueEntry_ctor_hkbContext(const KeyedRecord& other);
};

// Copies every field from the other record and returns this one.
KeyedRecord& KeyedRecord::hkbSharedEventQueue_QueueEntry_ctor_hkbContext(const KeyedRecord& other)
{
    key = other.key;
    first = other.first;
    second = other.second;
    third = other.third;
    extra = other.extra;
    return *this;
}

// @f4 0x141720a40
struct TargetStruct
{
    int32_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" TargetStruct* hkbSharedEventQueue_QueueEntry_ctor_hkbContext_2(TargetStruct* self)
{
    self->unk00 = -1;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}

// @f4 0x141720a60  Havok/common/base/types/hkrefptr.inl:61
// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void hkRefPtr_hkbPhysicsInterface_dtor(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}

// @f4 0x141720ac0  Havok/common/base/types/hkrefptr.inl:73
struct RefCountedObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void DeleteThis();

    uint16_t refCount;
    uint16_t flags;
};

static inline void IncRef(RefCountedObject* obj)
{
    long* word = (long*)&obj->refCount;
    long oldValue;
    long newValue;
    do {
        oldValue = *word;
        newValue = (oldValue & 0xFFFF0000) | ((oldValue + 1) & 0xFFFF);
    } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
}

static inline uint16_t DecRef(RefCountedObject* obj)
{
    long* word = (long*)&obj->refCount;
    long oldValue;
    long newValue;
    do {
        oldValue = *word;
        newValue = (oldValue & 0xFFFF0000) | ((oldValue - 1) & 0xFFFF);
    } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
    return (uint16_t)newValue;
}

struct RefPtr {
    RefCountedObject* object;
};

void hkRefPtr_hkbPhysicsInterface_operator_assign_hkbContext(RefPtr* self, RefPtr* other)
{
    RefCountedObject* incoming = other->object;
    if (incoming && incoming->flags) {
        IncRef(incoming);
    }
    RefCountedObject* old = self->object;
    if (old && old->flags) {
        if (DecRef(old) == 0) {
            old->DeleteThis();
        }
    }
    self->object = other->object;
}

// @f4 0x141720b60  Havok/common/base/types/hkrefptr.inl:109
void hkRefPtr_hkbPhysicsInterface_operator_assign_hkbContext_2(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}

// @f4 0x141720c10  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkbSharedEventQueue_QueueEntry_pushBack {
extern "C" void hkArrayUtil_reserveMore(void* self, void* a, uint32_t size);

struct Cls {
    void* data;
    int32_t size;
    uint32_t flags;
};

struct QueueEntry {
    uint32_t m_event_m_id;
    uint32_t pad04;
    uint64_t m_event_m_payload;
    uint64_t m_event_m_sender;
    uint64_t m_character;
    uint32_t m_characterId;
};

extern "C" void hkArrayBase_hkbSharedEventQueue_QueueEntry_pushBack(Cls* self, void* alloc, QueueEntry* t)
{
    uint32_t cap = self->flags & 0x3fffffff;
    if (static_cast<uint32_t>(self->size) == cap) {
        hkArrayUtil_reserveMore(alloc, self, 0x28);
    }
    int64_t idx = self->size;
    QueueEntry* dst = reinterpret_cast<QueueEntry*>(
        static_cast<uint8_t*>(self->data) + (idx + idx * 4) * 8);
    if (dst != nullptr) {
        dst->m_event_m_id = t->m_event_m_id;
        dst->m_event_m_payload = t->m_event_m_payload;
        dst->m_event_m_sender = t->m_event_m_sender;
        dst->m_character = t->m_character;
        dst->m_characterId = t->m_characterId;
    }
    ++self->size;
}
}   // namespace ns_hkArrayBase_hkbSharedEventQueue_QueueEntry_pushBack

// @f4 0x141720ca0  Havok/behavior/behavior/event/hkbSharedEventQueue.inl:10
namespace ns_hkbSharedEventQueue_enqueue {
class hkbCharacter;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);
extern "C" void hkArrayUtil_reserveMore(void* a, void* b, uint32_t c);
extern "C" float hkContainerHeapAllocator_s_alloc;

struct hkbSharedEventQueue {
    void* m_queue_m_data;
    int32_t m_queue_m_size;
    uint32_t m_queue_m_capacityAndFlags;
    uint8_t cs[0x28];
};

struct Entry {
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
    void* unk18;
    uint32_t unk20;
};

extern "C" void hkbSharedEventQueue_enqueue(hkbSharedEventQueue* self, const uint64_t* event, hkbCharacter* character)
{
    uint64_t rbp = event[0];
    void* r14 = *reinterpret_cast<void* const*>(reinterpret_cast<const uint8_t*>(event) + 8);
    void* r15 = *reinterpret_cast<void* const*>(reinterpret_cast<const uint8_t*>(event) + 0x10);
    EnterCriticalSection(self->cs);
    uint32_t eax = self->m_queue_m_capacityAndFlags & 0x3fffffffU;
    if (static_cast<uint32_t>(self->m_queue_m_size) == eax) {
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, self, 0x28);
    }
    int64_t idx = self->m_queue_m_size;
    Entry* entry = reinterpret_cast<Entry*>(
        reinterpret_cast<uint8_t*>(self->m_queue_m_data) + idx * 0x28);
    if (entry != nullptr) {
        entry->unk00 = static_cast<uint32_t>(rbp);
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(entry) + 8) = r14;
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(entry) + 0x10) = r15;
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(entry) + 0x18) = character;
        entry->unk20 = 0xffffffffU;
    }
    ++self->m_queue_m_size;
    LeaveCriticalSection(self->cs);
}
}   // namespace ns_hkbSharedEventQueue_enqueue

// @f4 0x141720d50  Havok/behavior/behavior/event/hkbEventQueue.inl:29
namespace ns_hkbEventQueue_enqueueWithInternalId_hkbEvent {
class hkbEventQueue;
extern "C" void hkQueue_hkbEvent_enqueue(void* self, void* value);

struct VTable {
    uint64_t unk_field_1[4];
    uint32_t (*func20)(void* self, uint32_t value);
};

struct hkbSymbolIdMap {
    VTable* vtable;
};

extern "C" void hkbEventQueue_enqueueWithInternalId_hkbEvent(void* self, uint32_t* event, hkbSymbolIdMap* eventIdMap)
{
    if (eventIdMap != nullptr) {
        uint32_t result = eventIdMap->vtable->func20(eventIdMap, *event);
        *event = result;
    }
    hkQueue_hkbEvent_enqueue(self, event);
}
}   // namespace ns_hkbEventQueue_enqueueWithInternalId_hkbEvent

// @f4 0x141720df0  Havok/common/base/container/pointermap/hkpointermap.h:179
int hkMapBase_findKey_uint64(void* object, long long key);

struct Object {
    char unk00[0xc];
    int limit;  // 0c
};

// src: reasoned; writes whether hkMapBase_findKey_uint64's value stays within the limit to *result and returns result. Name unknown.
bool* hkPointerMap_hkbNode_int_hkContainerHeapAllocator_hasKey(Object* object, bool* result, long long key)
{
    *result = hkMapBase_findKey_uint64(object, key) <= object->limit;
    return result;
}

// @f4 0x141720e60  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkbSharedEventQueue_QueueEntry_hkContainerHeapAllocator_pushBack {
struct QueueEntry {
    uint32_t m_event_m_id;
    uint64_t m_event_m_payload;
    uint64_t m_event_m_sender;
    uint64_t m_character;
    uint32_t m_characterId;
};

struct EntryArray {
    QueueEntry* items;
    int32_t size;
    uint32_t sizeAndFlags;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lock, EntryArray* array, int32_t itemSize);

void hkArray_hkbSharedEventQueue_QueueEntry_hkContainerHeapAllocator_pushBack(EntryArray* array, const QueueEntry* e)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x28);

    QueueEntry* slot = &array->items[array->size];
    if (slot != 0)
    {
        slot->m_event_m_id = e->m_event_m_id;
        slot->m_event_m_payload = e->m_event_m_payload;
        slot->m_event_m_sender = e->m_event_m_sender;
        slot->m_character = e->m_character;
        slot->m_characterId = e->m_characterId;
    }
    ++array->size;
}
}   // namespace ns_hkArray_hkbSharedEventQueue_QueueEntry_hkContainerHeapAllocator_pushBack
