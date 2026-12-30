// Functions of Havok/behavior/custom/modifier/bseventeverynevents/BSEventEveryNEventsModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <atomic>
#include <type_traits>
#include "shared/RefCounted.h"
#include "fields/BSEventEveryNEventsModifier.h"
#include "types/hkbEventQueue.h"

// @f4 0x141f66970  Havok/behavior/custom/modifier/bseventeverynevents/BSEventEveryNEventsModifier.cpp:32
namespace ns_BSEventEveryNEventsModifier_ctor {
class hkbNode;
class hkbEventPayload;
void hkbNode_ctor_hkbNodeType(hkbNode* node, int nodeType) throw();   // hkbNode::hkbNode(hkbNodeType)

// src: Havok (hkbNode), the fields used here
class __declspec(novtable) hkbNode
{
public:
    hkbNode(int nodeType) { hkbNode_ctor_hkbNodeType(this, nodeType); }
    virtual ~hkbNode();

    char m_bindingData[0x30 - 0x08];
    unsigned __int64 m_userData;       // 30
    char m_nodeInfo[0x50 - 0x38];
};

// src: Havok (hkbModifier)
class __declspec(novtable) hkbModifier : public hkbNode
{
public:
    hkbModifier(int nodeType) : hkbNode(nodeType) { m_enable = true; }

    bool m_enable;   // 50
};

// src: Havok (hkbEventProperty : hkbEventBase)
struct hkbEventProperty
{
    hkbEventProperty() : m_id(-1), m_payload(0) {}

    int m_id;                      // 00
    hkbEventPayload* m_payload;    // 08
};

// src: PC_PDB_2019 (BSEventEveryNEventsModifier)
class BSEventEveryNEventsModifier : public hkbModifier
{
public:
    BSEventEveryNEventsModifier();
    virtual ~BSEventEveryNEventsModifier();

    hkbEventProperty m_eventToCheckFor;              // 58
    hkbEventProperty m_eventToSend;                  // 68
    char m_numberOfEventsBeforeSend;                 // 78
    char m_minimumNumberOfEventsBeforeSend;          // 79
    hkBool m_randomizeNumberOfEvents;                // 7a
    int m_numberOfEventsSeen;                        // 7c
    char m_calculatedNumberOfEventsBeforeSend;       // 80
};

// src: PC_PDB_2019 0x141f66970
BSEventEveryNEventsModifier::BSEventEveryNEventsModifier()
    : hkbModifier(0x6c), m_numberOfEventsBeforeSend(1), m_minimumNumberOfEventsBeforeSend(1), m_randomizeNumberOfEvents(false)
{
    m_userData |= 3;
    m_numberOfEventsSeen = 0;
    m_calculatedNumberOfEventsBeforeSend = 1;
}
}   // namespace ns_BSEventEveryNEventsModifier_ctor

// @f4 0x141f669d0  Havok/behavior/custom/modifier/bseventeverynevents/BSEventEveryNEventsModifier.cpp:42
namespace ns_BSEventEveryNEventsModifier_ctor_hkFinishLoadedObjectFlag {
extern const void* const BSEventEveryNEventsModifier_vftable[];


class hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag);
    char pad08[0x28];
    char pad30[8];
};

class hkbModifier : public hkbNode
{
public:
    hkbModifier(hkFinishLoadedObjectFlag flag) : hkbNode(flag) {}
};

class BSEventEveryNEventsModifier : public hkbModifier
{
public:
    BSEventEveryNEventsModifier(hkFinishLoadedObjectFlag flag);
    char pad38[0x28];
    char m_eventToCheckFor[16];
    char m_eventToSend[16];
    char m_numberOfEventsBeforeSend;
    char m_minimumNumberOfEventsBeforeSend;
    char m_randomizeNumberOfEvents;
    char pad7D;
    int m_numberOfEventsSeen;
    char m_calculatedNumberOfEventsBeforeSend;
    char pad81[7];
};

// src: PC_PDB_2019 0x141f669d0
BSEventEveryNEventsModifier::BSEventEveryNEventsModifier(hkFinishLoadedObjectFlag flag)
    : hkbModifier(flag)
{
    *reinterpret_cast<unsigned __int64*>(reinterpret_cast<uint8_t*>(this) + 0x30) |= 3;
    bool finishing = flag.m_finishing != 0;
    *reinterpret_cast<const void**>(this) = BSEventEveryNEventsModifier_vftable;
    m_calculatedNumberOfEventsBeforeSend = m_numberOfEventsBeforeSend;
    if (finishing) {
        *(reinterpret_cast<uint8_t*>(this) + 0x43) = 0x6c;
    }
}
}   // namespace ns_BSEventEveryNEventsModifier_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f66a20  Havok/behavior/custom/modifier/bseventeverynevents/BSEventEveryNEventsModifier.cpp:69
class BSEventEveryNEventsModifier;

void BSEventEveryNEventsModifier_ChooseNewRandomNumber(BSEventEveryNEventsModifier* object);

// src: RTTI (slot 7 of BSEventEveryNEventsModifier's vtable); the function's name is not known. Restarts the modifier:
// the period (+0x80) is at least 1, the event count (+0x7C) is cleared, and BSEventEveryNEventsModifier_ChooseNewRandomNumber runs when +0x7A is set.
void BSEventEveryNEventsModifier_activate(BSEventEveryNEventsModifier* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    if (static_cast<signed char>(bytes[0x80]) <= 0) {
        bytes[0x80] = 1;
    }
    *reinterpret_cast<uint32_t*>(bytes + 0x7C) = 0;
    if (bytes[0x7A]) {
        BSEventEveryNEventsModifier_ChooseNewRandomNumber(object);
    }
}

// @f4 0x141f66a50  Havok/behavior/custom/modifier/bseventeverynevents/BSEventEveryNEventsModifier.cpp:82
namespace ns_BSEventEveryNEventsModifier_handleEvent {
struct hkbSymbolIdMap {
    virtual void v00(); virtual void v01(); virtual void getClassType(); virtual void deleteThisReferencedObject();
    virtual int MapEventId(int id);     // 0x20
};

struct hkbBehaviorGraph {
    uint8_t pad00[0xf0];
    hkbSymbolIdMap* m_eventIdMap;     // 0xf0
};

struct Message;

struct hkbCharacter {
    uint8_t pad00[0xb8];
    hkbEventQueue* m_eventQueue;        // 0xb8
};

struct hkbContext {
    hkbCharacter* m_character;           // 0x00
    uint8_t pad08[8];
    hkbBehaviorGraph* m_behavior;           // 0x10
    uint8_t pad18[8];
    hkbEventQueue* m_eventQueue;                       // 0x20
};

struct Message {
    int value;                  // 0x00
    uint32_t pad04;
    uint64_t data;              // 0x08
    void* sequence;             // 0x10
};

struct BSEventEveryNEventsModifier {
    uint8_t pad00[0x58];
    int m_eventToCheckFor_m_id;                // 0x58
    uint8_t pad5c[0xc];
    int m_eventToSend_m_id;                  // 0x68
    uint8_t pad6c[4];
    uint64_t data;              // 0x70
    uint8_t pad78[2];
    uint8_t m_randomizeNumberOfEvents;             // 0x7a
    uint8_t pad7b;
    int m_numberOfEventsSeen;                // 0x7c
    int8_t m_calculatedNumberOfEventsBeforeSend;            // 0x80

    void BSEventEveryNEventsModifier_handleEvent(hkbContext* ctx, const int* event);
};

void hkQueue_hkbEvent_enqueue(void* target, void* message);
void BSEventEveryNEventsModifier_ChooseNewRandomNumber(BSEventEveryNEventsModifier* self, hkbContext* ctx);

void BSEventEveryNEventsModifier::BSEventEveryNEventsModifier_handleEvent(hkbContext* arContext, const int* aEvent)
{
    if (*aEvent != m_eventToCheckFor_m_id)
        return;
    m_numberOfEventsSeen = (m_numberOfEventsSeen + 1) % m_calculatedNumberOfEventsBeforeSend;
    if (m_numberOfEventsSeen != 0)
        return;
    void* target = arContext->m_eventQueue;
    void* resolved = target ? target : arContext->m_character->m_eventQueue;
    if (resolved) {
        hkbSymbolIdMap* owner = arContext->m_behavior->m_eventIdMap;
        if (!target)
            target = arContext->m_character->m_eventQueue;
        int v = m_eventToSend_m_id;
        Message msg;
        msg.sequence = this;
        msg.value = v;
        msg.data = data;
        if (owner)
            msg.value = owner->MapEventId(v);
        hkQueue_hkbEvent_enqueue(target, &msg);
    }
    if (m_randomizeNumberOfEvents)
        BSEventEveryNEventsModifier_ChooseNewRandomNumber(this, arContext);
}
}   // namespace ns_BSEventEveryNEventsModifier_handleEvent

// @f4 0x141f66b20  Havok/behavior/custom/modifier/bseventeverynevents/BSEventEveryNEventsModifier.cpp:101
namespace ns_BSEventEveryNEventsModifier_cloneNode {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* BSEventEveryNEventsModifier_ctor(void* mem, void* arg);


struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

// src: Havok SDK (hkMemoryRouter heap alloc + construct)
void* AllocAndConstruct(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* mem = router->m_heap->blockAlloc(0x88);
    return mem ? BSEventEveryNEventsModifier_ctor(mem, arg) : 0;
}
}   // namespace ns_BSEventEveryNEventsModifier_cloneNode

// @f4 0x141f66b70  Havok/behavior/custom/modifier/bseventeverynevents/BSEventEveryNEventsModifier.cpp:109
struct Object;

struct Object
{
	char pad00[0x58];
	unsigned int u58;
	char pad5c[0xc];
	unsigned int u68;
	char pad6c[0xc];
	unsigned char u78;
	unsigned char u79;
};

extern char str_m_numberOfEventsBeforeSend_has_to_be_gre[];
extern char str_m_minimumNumberOfEventsBeforeSend_has_to[];
extern char str_m_minimumNumberOfEventsBeforeSend_has_to_2[];
extern char str_Event_to_check_for_has_to_be_valid[];
extern char str_Event_to_send_has_to_be_valid[];
void hkStringPtr_operator_assign_char(unsigned __int64, void*);

unsigned char BSEventEveryNEventsModifier_isValid(Object* apThis, void*, unsigned __int64 auiArg2)
{
	if ((signed char)((unsigned char)apThis->u78) <= 0)
	{
	hkStringPtr_operator_assign_char(auiArg2, str_m_numberOfEventsBeforeSend_has_to_be_gre);
	return 0;
	}
	if ((signed char)((unsigned char)apThis->u79) <= 0)
	{
	hkStringPtr_operator_assign_char(auiArg2, str_m_minimumNumberOfEventsBeforeSend_has_to);
	return 0;
	}
	if ((signed char)((unsigned char)apThis->u79) > (signed char)((unsigned char)apThis->u78))
	{
	hkStringPtr_operator_assign_char(auiArg2, str_m_minimumNumberOfEventsBeforeSend_has_to_2);
	return 0;
	}
	if (apThis->u58 == 0xffffffff)
	{
	hkStringPtr_operator_assign_char(auiArg2, str_Event_to_check_for_has_to_be_valid);
	return 0;
	}
	if (apThis->u68 == 0xffffffff)
	{
	hkStringPtr_operator_assign_char(auiArg2, str_Event_to_send_has_to_be_valid);
	return 0;
	}
	return 1;
}

// @f4 0x141f66c10  Havok/behavior/custom/modifier/bseventeverynevents/BSEventEveryNEventsModifier.cpp:129
namespace ns_BSEventEveryNEventsModifier_ChooseNewRandomNumber {
typedef int32_t code_t(...);

struct ContextNode
{
    uint8_t pad[0xb8];
    uint64_t contextData; // +0xb8

    uint64_t* getContextData() const { return *(uint64_t * *)((uint8_t*)this + 0xb8); }
};

void BSEventEveryNEventsModifier_ChooseNewRandomNumber(uint64_t self, uint64_t * arContext)
{
  uint64_t* context;
  uint64_t* data;
  int8_t count;
  uint32_t span;
  uint64_t scratch;

  context = arContext[1] ? (uint64_t*)arContext[1] : *(uint64_t * *)((uint8_t*)*arContext + 0x80);
  data = context ? ((ContextNode*)context)->getContextData() : 0;

  if ((data != 0) && (count = *(char *)&((fields::BSEventEveryNEventsModifier *)self)->m_numberOfEventsBeforeSend, '\0' < count)) {
    scratch = (uint64_t)(*(uint8_t *)&((fields::BSEventEveryNEventsModifier *)self)->m_minimumNumberOfEventsBeforeSend);
    if (('\0' < (char)(*(uint8_t *)&((fields::BSEventEveryNEventsModifier *)self)->m_minimumNumberOfEventsBeforeSend)) && ((char)(*(uint8_t *)(0x79 + self)) <= count)) {
      uint32_t seed;
      span = ((int32_t)count - (int)(char)(*(uint8_t *)&((fields::BSEventEveryNEventsModifier *)self)->m_minimumNumberOfEventsBeforeSend)) + 1;
      seed = (uint32_t)(*(int *)((uint8_t*)data + 4) * 0x19660d + 0x3c6ef35f);
      *(uint32_t *)((uint8_t*)data + 4) = seed;
      seed = (uint32_t)(seed >> 0xd);
      *(char *)&((fields::BSEventEveryNEventsModifier *)self)->m_calculatedNumberOfEventsBeforeSend = (char)(seed % span) + *(int8_t *)&((fields::BSEventEveryNEventsModifier *)self)->m_minimumNumberOfEventsBeforeSend;
      return;
    }
  }
  *(uint8_t *)&((fields::BSEventEveryNEventsModifier *)self)->m_calculatedNumberOfEventsBeforeSend = 1;
}
}   // namespace ns_BSEventEveryNEventsModifier_ChooseNewRandomNumber

// @f4 0x141f66e10
namespace ns_BSEventEveryNEventsModifier_dtor {
extern "C" void hkbNode_dtor(void* self);

class hkbEventPayload;
struct BSEventEveryNEventsModifier {
    uint8_t unk00[0x60];
    hkbEventPayload* m_eventToCheckFor_m_payload;
    uint8_t unk68[8];
    hkbEventPayload* m_eventToSend_m_payload;
};

static inline void DecRef(void* ptr)
{
    if (ptr == nullptr) {
        return;
    }
    if (*reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(ptr) + 0xa) == 0) {
        return;
    }
    RefCounted* rc = reinterpret_cast<RefCounted*>(ptr);
    long old;
    long next;
    do {
        old = rc->refCount;
        next = (old - 1) ^ old;
        next = (next & 0xffffL) ^ old;
    } while (_InterlockedCompareExchange(&rc->refCount, next, old) != old);
    if ((next & 0xffffL) == 0) {
        void** vtbl = *reinterpret_cast<void***>(ptr);
        reinterpret_cast<void(*)(void*)>(vtbl[3])(ptr);
    }
}

extern "C" void BSEventEveryNEventsModifier_dtor(BSEventEveryNEventsModifier* self)
{
    void* p70 = self->m_eventToSend_m_payload;
    DecRef(p70);
    self->m_eventToSend_m_payload = nullptr;
    void* p60 = self->m_eventToCheckFor_m_payload;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    DecRef(p60);
    self->m_eventToCheckFor_m_payload = nullptr;
    hkbNode_dtor(self);
}
}   // namespace ns_BSEventEveryNEventsModifier_dtor

// @f4 0x141f66ec0  Havok/behavior/custom/modifier/bseventeverynevents/BSEventEveryNEventsModifier.h:33
namespace ns_BSEventEveryNEventsModifier_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* BSEventEveryNEventsModifier_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_BSEventEveryNEventsModifier_operator_new

// @f4 0x141f66ef0  Havok/behavior/custom/modifier/bseventeverynevents/BSEventEveryNEventsModifier.h:33
namespace ns_BSEventEveryNEventsModifier_operator_delete {
struct AllocationBlock
{
    void* nextBlock;
    uint16_t flags;
    uint16_t storedSize;

    void BSEventEveryNEventsModifier_operator_delete(size_t size);
};

struct hkMemoryAllocator
{
    virtual void* Allocate(uint32_t size);
    virtual void* Resize(void* block, uint32_t size);
    virtual void Free(void* block, uint32_t size);
};

struct ThreadMemoryContext
{
    std::aligned_storage<0x58, 8>::type allocatorState;
    hkMemoryAllocator* allocator;
};

extern unsigned long hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

void AllocationBlock::BSEventEveryNEventsModifier_operator_delete(size_t nbytes)
{
    const uint16_t blockSize = storedSize;
    if (blockSize != 0xffff)
        nbytes = blockSize;

    ThreadMemoryContext* context = static_cast<ThreadMemoryContext*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    return context->allocator->Free(this, static_cast<uint32_t>(nbytes));
}
}   // namespace ns_BSEventEveryNEventsModifier_operator_delete

// @f4 0x141f66f40
namespace ns_BSEventEveryNEventsModifier_scalar_deleting_dtor {
void BSEventEveryNEventsModifier_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSEventEveryNEventsModifier; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSEventEveryNEventsModifier(void* object, uint32_t flags) {
    BSEventEveryNEventsModifier_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 136 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_BSEventEveryNEventsModifier_scalar_deleting_dtor
