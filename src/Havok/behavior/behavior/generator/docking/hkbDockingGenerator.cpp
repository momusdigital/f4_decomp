// Functions of Havok/behavior/behavior/generator/docking/hkbDockingGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <new>
#include "havok_base.h"
#include "shared/ChildInfo.h"
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/HkReferencedObject.h"
#include "shared/ThreadData.h"
#include "shared/hkbGeneratorPartitionInfo.h"

// @f4 0x141ecfa20  Havok/behavior/behavior/generator/docking/hkbDockingGenerator.cpp:76
namespace ns_hkbDockingGenerator_activate {
extern float HK_INTERVAL_UNINITALIZED;     // HK_INTERVAL_UNINITALIZED

class hkbContext;

class hkbGenerator_Base
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    char pad08[0xc0 - 0x8];
};

// src: RTTI
class hkbDockingGenerator : public hkbGenerator_Base
{
public:
    virtual void activate(const hkbContext& context);

    int m_intervalStart;                // 0xc0
    int m_intervalEnd;                  // 0xc4
    float m_localTime;                  // 0xc8
    float m_previousLocalTime;          // 0xcc
    float m_intervalStartLocalTime;     // 0xd0
    float m_intervalEndLocalTime;       // 0xd4
};

// src: PC_PDB_2019 0x141ecfa20
void hkbDockingGenerator::activate(const hkbContext& context)
{
    m_localTime = 0.0f;
    m_previousLocalTime = 0.0f;
    m_intervalStartLocalTime = HK_INTERVAL_UNINITALIZED;
    m_intervalEndLocalTime = HK_INTERVAL_UNINITALIZED;
}
}   // namespace ns_hkbDockingGenerator_activate

// @f4 0x141ecfac0  Havok/behavior/behavior/generator/docking/hkbDockingGenerator.cpp:97
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int hkbDockingGenerator_getMaxNumChildren()
{
    return 1;
}

// @f4 0x141ecfad0  Havok/behavior/behavior/generator/docking/hkbDockingGenerator.cpp:102
namespace ns_hkbDockingGenerator_getChildren {
extern "C" {
extern void* hkContainerHeapAllocator_s_alloc;
void __fastcall hkArrayUtil_reserve(void* result, void* alloc, void* arr, int reqCap, int elemSize);
}

__forceinline void construct(ChildInfo* p, int n) {
    for (int i = 0; i < n; ++i) {
        new (&p[i]) ChildInfo();
    }
}

struct ChildInfoArray {
    ChildInfo* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline void setSize(int n) {
        int cap = m_capacityAndFlags & 0x3fffffff;
        if (cap < n) {
            int cap2 = cap + cap;
            int newCap = (cap2 > n) ? cap2 : n;
            int res;
            hkArrayUtil_reserve(&res, &hkContainerHeapAllocator_s_alloc, this, newCap, (int)sizeof(ChildInfo));
        }
        construct(m_data + m_size, n - m_size);
        m_size = n;
    }
};

struct ChildrenInfo {
    ChildInfoArray* m_childInfos;
};

class hkbGenerator;
struct hkbDockingGenerator {
    uint8_t pad00[0xb8];
    hkbGenerator* m_child;

    void getChildren(int flags, ChildrenInfo& childrenInfo);
};

// Populates the child info list with the node's single child generator.
// src: PC_PDB_2019 0x141ecfad0
void hkbDockingGenerator::getChildren(int flags, ChildrenInfo& childrenInfo) {
    if (m_child != 0) {
        childrenInfo.m_childInfos->setSize(1);
        childrenInfo.m_childInfos->m_data[0].m_node = m_child;
        if (flags & 1) {
            childrenInfo.m_childInfos->m_data[0].m_syncToParent = 1;
        }
    }
}
}   // namespace ns_hkbDockingGenerator_getChildren

// @f4 0x141ecfbc0  Havok/behavior/behavior/generator/docking/hkbDockingGenerator.cpp:118
extern float real_3a83126f;
extern const char str_The_model_space_offset_position_is_inval[];
extern const char str_The_model_space_offset_rotation_is_inval[];
extern const char str_There_needs_to_be_a_child_generator[];

struct GeneratorData
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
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
    float position[3];
    float unk9c;
    float rotation[4];
    uint64_t unkB0;
    void* childGenerator;
};

void hkStringPtr_operator_assign_char(void* context, const char* message);
int hkQuaternionf_isOk(float* rotation, float tolerance);

bool hkbDockingGenerator_isValid(GeneratorData* data, void* unused, void* context)
{
    __m128 position = _mm_load_ps(data->position);
    if ((_mm_movemask_ps(_mm_cmpord_ps(position, position)) & 7) != 7) {
        hkStringPtr_operator_assign_char(context, str_The_model_space_offset_position_is_inval);
        return false;
    }

    if (!hkQuaternionf_isOk(data->rotation, real_3a83126f)) {
        hkStringPtr_operator_assign_char(context, str_The_model_space_offset_rotation_is_inval);
        return false;
    }

    if (data->childGenerator == 0) {
        hkStringPtr_operator_assign_char(context, str_There_needs_to_be_a_child_generator);
        return false;
    }

    return true;
}

// @f4 0x141ecfc70  Havok/behavior/behavior/generator/docking/hkbDockingGenerator.cpp:141
namespace ns_hkbDockingGenerator_cloneNode {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbDockingGenerator_ctor(uint64_t, uint64_t);

void hkbDockingGenerator_cloneNode(uint64_t self)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0xe0));
  if (value1 == 0) {
    return;
  }
  hkbDockingGenerator_ctor((uint64_t)(value1), (uint64_t)(self));
  return;
}
}   // namespace ns_hkbDockingGenerator_cloneNode

// @f4 0x141ed00b0  Havok/behavior/behavior/generator/docking/hkbDockingGenerator.cpp:146
namespace ns_hkbDockingGenerator_updateSync {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter TLS index



class hkbGeneratorSyncInfo
{
public:
    hkbGeneratorSyncInfo() throw();
    static void* operator new(size_t nbytes) throw()
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc((int)nbytes);
    }
    static void operator delete(void*, size_t) {}

    char pad00[0x8e];
    bool m_isSyncing;       // 0x8e
    char pad8f[0x19];
};

void hkString_memCpy(void* dst, const void* src, int size) throw();

class hkbNode
{
public:
    virtual ~hkbNode();
    virtual void vf1(); virtual void getClassType(); virtual void deleteThisReferencedObject(); virtual void collectBindables();
    virtual void copyVariablesToMembers(); virtual void copyVariableToEnable(); virtual void activate(); virtual void update();
    virtual void handleEvent(); virtual void deactivate(); virtual void getMaxNumChildren(); virtual void getChildren();
    virtual void isValid(); virtual void precompute(); virtual void cloneNode(); virtual void createInternalState();
    virtual void getInternalState(); virtual void getInternalStateUser(); virtual void setInternalState(); virtual void setInternalStateUser();
    virtual void getActiveEvents(); virtual void getActiveVariablesSpecial(); virtual void vf23(); virtual void vf24();

    char pad08[0x70];
    hkbGeneratorSyncInfo* m_syncInfo;   // 0x78
};

class hkbBehaviorGraph
{
public:
    hkbNode* getNodeClone(hkbNode* node) const throw();
};

struct hkbCharacter
{
    char pad00[0x80];
    hkbBehaviorGraph* m_behaviorGraph;      // 0x80
};

struct hkbContext
{
    hkbCharacter* m_character;              // 0x00
    hkbBehaviorGraph* m_rootBehavior;       // 0x08
};

struct ActiveTransitionInfo
{
    hkbNode* m_transitionEffect;            // 0x00
    char pad08[0x20];
};


class hkbDockingGenerator : public hkbNode
{
public:
    virtual void updateSync(const hkbContext& context);

    char pad80[0x38];
    hkbNode* m_child;               // 0xb8
};

// src: PC_PDB_2019 0x141ed00b0
void hkbDockingGenerator::updateSync(const hkbContext& context)
{
    hkbBehaviorGraph* graph = context.m_rootBehavior;
    if (!graph)
        graph = context.m_character->m_behaviorGraph;
    hkbNode* node = graph->getNodeClone(m_child);
    hkbGeneratorSyncInfo* source = node->m_syncInfo;
    if (!m_syncInfo)
        m_syncInfo = new hkbGeneratorSyncInfo();
    hkbGeneratorSyncInfo* dest = m_syncInfo;
    hkString_memCpy(dest, source, 0xa8);
    dest->m_isSyncing = false;
}
}   // namespace ns_hkbDockingGenerator_updateSync

// @f4 0x141ed0140  Havok/behavior/behavior/generator/docking/hkbDockingGenerator.cpp:154
// Constant affirmative answer for the interior-cell world location query.
bool hkbDockingGenerator_canRecycleOutput()
{
    return true;
}

// @f4 0x141ed0540  Havok/behavior/behavior/generator/docking/hkbDockingGenerator.cpp:68
namespace ns_hkbDockingGenerator_ctor_hkFinishLoadedObjectFlag {

class hkbNode_ctor_hkFinishLoadedObjectFlag_
{
public:
    hkbNode_ctor_hkFinishLoadedObjectFlag_(hkFinishLoadedObjectFlag flag) throw();
    virtual void Update();
protected:
    unsigned char nodeState[0x50 - 8];
};


// src: RTTI.
class hkbGenerator : public hkbNode_ctor_hkFinishLoadedObjectFlag_
{
public:
    hkbGenerator(hkFinishLoadedObjectFlag flag) throw() : hkbNode_ctor_hkFinishLoadedObjectFlag_(flag) {}
    virtual void Update();
protected:
    hkbGeneratorPartitionInfo m_partitionInfo;    // 0x50
};

// src: RTTI.
class hkbDockingGenerator : public hkbGenerator
{
public:
    hkbDockingGenerator(hkFinishLoadedObjectFlag flag) throw();
    virtual void Update();
    char pad88[0xe0 - 0x88];
};

// src: PC_PDB_2019 0x141ed0540
hkbDockingGenerator::hkbDockingGenerator(hkFinishLoadedObjectFlag flag) throw()
    : hkbGenerator(flag)
{
    if (flag.m_finishing)
        nodeState[0x3b] = 0xb;
}
}   // namespace ns_hkbDockingGenerator_ctor_hkFinishLoadedObjectFlag

// @f4 0x141ed0600
struct Object;

struct Object
{
    uint8_t pad0[0xb8];
    void* mb8; // +0xb8
};

void hkbGenerator_dtor(void*);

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

void hkbDockingGenerator_dtor(Object* apArg1)
{
    if (apArg1->mb8 != 0)
    {
        HkRemoveReference(apArg1->mb8);
    }
    apArg1->mb8 = 0;
    hkbGenerator_dtor(apArg1);
}

// @f4 0x141ed0660  Havok/behavior/behavior/generator/docking/hkbDockingGenerator.h:21
namespace ns_hkbDockingGenerator_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkbDockingGenerator_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbDockingGenerator_operator_new

// @f4 0x141ed0690  Havok/behavior/behavior/generator/docking/hkbDockingGenerator.h:21
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbDockingGenerator_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
