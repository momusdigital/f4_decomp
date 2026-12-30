// Functions of Havok/behavior/custom/modifier/bstimer/BSTimerModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <atomic>
#include <emmintrin.h>
#include "shared/HkReferencedObject.h"
#include "shared/hkbEventProperty.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkbEventPayload.h"

// @f4 0x141f75e70  Havok/behavior/custom/modifier/bstimer/BSTimerModifier.cpp:24
namespace ns_BSTimerModifier_ctor {
// src: PC_PDB_2019 0x141f75e70
// Stand-ins for Havok behavior types (not present in the shared headers).

enum hkbNodeType {
    HKB_NODE_TYPE_TIMER_MODIFIER = 0x7b
};

class hkbNode {
public:
    hkbNode(hkbNodeType type);
    virtual void getChildren();

    char m_nodeReserved0[0x28];       // 0x08
    unsigned long long m_flags;       // 0x30
    char m_nodeReserved1[0x18];       // 0x38
    bool m_enabled;                   // 0x50
    char m_nodeReserved2[7];          // 0x51
};


inline void setFlags(unsigned long long& flags)
{
    flags |= 2;
}

inline void initEvent(hkbEventProperty& event)
{
    event.m_id = -1;
    event.m_payload = nullptr;
}

class BSTimerModifier : public hkbNode {
public:
    BSTimerModifier();                // src: PC_PDB_2019 0x141f75e70
    virtual void getChildren();

    float m_alarmTimeSeconds;         // 0x58
    hkbEventProperty m_alarmEvent;    // 0x60
    bool m_resetAlarm;                // 0x70
    char m_reserved[3];               // 0x71
    float m_secondsElapsed;           // 0x74
};

BSTimerModifier::BSTimerModifier()
    : hkbNode(HKB_NODE_TYPE_TIMER_MODIFIER)
{
    m_enabled = true;
    m_alarmTimeSeconds = 0.0f;
    initEvent(m_alarmEvent);
    m_resetAlarm = false;
    setFlags(m_flags);
    m_secondsElapsed = 0.0f;
}
}   // namespace ns_BSTimerModifier_ctor

// @f4 0x141f75ec0  Havok/behavior/custom/modifier/bstimer/BSTimerModifier.cpp:33

class hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag);
    virtual ~hkbNode();

    unsigned char m_padding08_30[0x30 - 0x08];
    unsigned __int64 m_flags;
    unsigned char m_padding38_43[0x43 - 0x38];
    unsigned char m_flagsByte;
    unsigned char m_padding44_50[0x50 - 0x44];
};

class hkbModifier : public hkbNode
{
public:
    hkbModifier(hkFinishLoadedObjectFlag flag);
    unsigned char m_padding50_60[0x60 - 0x50];
};

inline hkbModifier::hkbModifier(hkFinishLoadedObjectFlag flag)
    : hkbNode(flag)
{
}

class BSTimerModifier : public hkbModifier
{
public:
    BSTimerModifier(hkFinishLoadedObjectFlag flag);
};

// src: PC_PDB_2019 0x141f75ec0
BSTimerModifier::BSTimerModifier(hkFinishLoadedObjectFlag flag)
    : hkbModifier(flag)
{
    m_flags |= 2;
    if (flag.m_finishing)
    {
        m_flagsByte = 0x7b;
    }
}

// @f4 0x141f75f00  Havok/behavior/custom/modifier/bstimer/BSTimerModifier.cpp:58
namespace ns_BSTimerModifier_cloneNode {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* BSTimerModifier_ctor(void* mem, void* arg);


struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

// src: Havok SDK (hkMemoryRouter heap alloc + construct)
void* AllocAndConstruct(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* mem = router->m_heap->blockAlloc(0x78);
    return mem ? BSTimerModifier_ctor(mem, arg) : 0;
}
}   // namespace ns_BSTimerModifier_cloneNode

// @f4 0x141f75f50  Havok/behavior/custom/modifier/bstimer/BSTimerModifier.cpp:65
struct Obj {
    char m_pad_0x0[0x74];
    int m_value;
};

void BSTimerModifier_activate(Obj* self) { self->m_value = 0; }

// @f4 0x141f75f60  Havok/behavior/custom/modifier/bstimer/BSTimerModifier.cpp:74
namespace ns_BSTimerModifier_update {
struct hkbSymbolIdMap
{
    virtual void S0();
    virtual void S1();
    virtual void S2();
    virtual void S3();
    virtual uint32_t GetId();
};

struct hkbBehaviorGraph
{
    char pad00[0xf0];
    hkbSymbolIdMap* m_eventIdMap;     // 0xf0
};

template <class T>
class hkQueue
{
public:
    void enqueue(const T& element);
};

class hkbEvent;

class hkbEventQueue : public hkQueue<hkbEvent>
{
};

struct hkbCharacter
{
    char pad00[0xb8];
    hkbEventQueue* m_eventQueue;      // 0xb8
};

class hkbBehaviorGraph;
class hkbContext
{
public:
    hkbCharacter* m_character;     // 0x00
    hkbBehaviorGraph* m_rootBehavior;                 // 0x08
    hkbBehaviorGraph* m_behavior;       // 0x10
    void* m_nodeToIndexMap;               // 0x18
    hkbEventQueue* m_eventQueue;        // 0x20
};

class hkbNode;
class hkbEvent
{
public:
    uint32_t id;                      // 0x00
    char pad04[4];
    hkbEventPayload* payload;                    // 0x08
    void* sender;                     // 0x10
};

class hkbModifier
{
public:
    virtual void S0();
    virtual void S1();
    virtual void S2();
    virtual void S3();
    virtual void S4();
    virtual void S5();
    virtual void S6();
    virtual void S7();
    virtual void update(const hkbContext& context, float timestep);

    char pad08[0x50];
};

class BSTimerModifier : public hkbModifier
{
public:
    virtual void update(const hkbContext& context, float timestep);

    float m_alarmTimeSeconds;             // 0x58
    char pad5c[4];
    uint32_t m_alarmEventId;              // 0x60
    char pad64[4];
    hkbEventPayload* m_alarmEventPayload;            // 0x68
    uint8_t m_resetAlarm;                 // 0x70
    char pad71[3];
    float m_secondsElapsed;               // 0x74
};

// src: PC_PDB_2019 0x141f75f60
void BSTimerModifier::update(const hkbContext& context, float timestep)
{
    float newTime = m_secondsElapsed + timestep;
    if (m_secondsElapsed <= m_alarmTimeSeconds && !(m_alarmTimeSeconds >= newTime))
    {
        if (m_alarmEventId != 0xffffffff)
        {
            hkbSymbolIdMap* listener = context.m_behavior->m_eventIdMap;
            hkbEventQueue* queue = context.m_eventQueue;
            if (!queue)
                queue = context.m_character->m_eventQueue;
            hkbEvent event;
            event.id = m_alarmEventId;
            event.payload = m_alarmEventPayload;
            event.sender = this;
            if (listener)
                event.id = listener->GetId();
            queue->enqueue(event);
        }
        if (m_resetAlarm)
            newTime = 0.0f;
    }
    m_secondsElapsed = newTime;
}
}   // namespace ns_BSTimerModifier_update

// @f4 0x141f76040  Havok/behavior/custom/modifier/bstimer/BSTimerModifier.cpp:50
namespace ns_BSTimerModifier_ctor_2 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
struct BSTimerModifier;
struct Object2;

class hkbEventPayload;
struct BSTimerModifier
{
    BSTimerModifier(Object2* mod);
    void* m0; // +0x0
    uint8_t pad8[0x28];
    __int64 m_userData; // +0x30
    uint8_t pad38[0x18];
    unsigned char m_enable_m_bool; // +0x50
    uint8_t pad51[0x7];
    int m_alarmTimeSeconds; // +0x58
    uint8_t pad5c[0x4];
    int m_alarmEvent_m_id; // +0x60
    uint8_t pad64[0x4];
    void* m_alarmEvent_m_payload; // +0x68
    unsigned char m_resetAlarm_m_bool; // +0x70
    uint8_t pad71[0x3];
    int m_secondsElapsed; // +0x74
};

struct Object2
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    int m58; // +0x58
    uint8_t pad5c[0x4];
    int m60; // +0x60
    uint8_t pad64[0x4];
    void* m68; // +0x68
    unsigned char m70; // +0x70
    uint8_t pad71[0x3];
    int m74; // +0x74
};

extern unsigned char hkbModifier_vftable[];
extern unsigned char BSTimerModifier_vftable[];
void hkbNode_ctor(void*, void*);

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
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
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

// src: PC_PDB_2019 0x141f76040
BSTimerModifier::BSTimerModifier(Object2* mod)
{
    hkbNode_ctor(this, mod);
    this->m0 = hkbModifier_vftable;
    this->m_enable_m_bool = mod->m50;
    this->m0 = BSTimerModifier_vftable;
    this->m_alarmTimeSeconds = mod->m58;
    int value = mod->m60;
    this->m_alarmEvent_m_payload = 0;
    this->m_alarmEvent_m_id = value;
    void* value3 = mod->m68;
    if (mod->m68 != 0)
    {
        void* value2 = mod->m68;
        HkAddReference(mod->m68);
        value3 = value2;
    }
    if (this->m_alarmEvent_m_payload != 0)
    {
        HkRemoveReference(this->m_alarmEvent_m_payload);
    }
    this->m_alarmEvent_m_payload = value3;
    this->m_resetAlarm_m_bool = mod->m70;
    int value4 = mod->m74;
    this->m_userData |= 2;
    this->m_secondsElapsed = value4;
}
}   // namespace ns_BSTimerModifier_ctor_2

// @f4 0x141f76180  Havok/behavior/custom/modifier/bstimer/BSTimerModifier.h:25
namespace ns_BSTimerModifier_operator_new {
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
void* BSTimerModifier_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_BSTimerModifier_operator_new

// @f4 0x141f761b0  Havok/behavior/custom/modifier/bstimer/BSTimerModifier.h:25
namespace ns_BSTimerModifier_operator_delete {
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




// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void BSTimerModifier_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_BSTimerModifier_operator_delete
