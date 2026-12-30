// Functions of Havok/behavior/utilities/modifier/statedependent/hkbStateDependentModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <Windows.h>
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <new>
#include <intrin.h>
#include "shared/ChildInfo.h"
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "havok_base.h"
#include "hkbContext.h"
#include "hkbGeneratorOutput.h"

// @f4 0x141f54770  Havok/behavior/utilities/modifier/statedependent/hkbStateDependentModifier.cpp:21
namespace ns_hkbStateDependentModifier_ctor {
// src: PC_PDB_2019 0x141f54770 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

enum hkbNodeType {};
class hkbStateMachine;

class hkbNode
{
public:
    hkbNode(hkbNodeType);
    virtual ~hkbNode();
    uint8_t pad08[0x48];
};

class hkbModifier : public hkbNode
{
public:
    hkbModifier(hkbNodeType c0) : hkbNode(c0), m_enable_m_bool((uint8_t)0x1) {}

    uint8_t m_enable_m_bool;   // 50
    uint8_t pad51[0x7];
};

struct hkBool
{
    hkBool() : unk00((uint8_t)0x1) {}

    uint8_t unk00;   // 00
    uint8_t pad01[0x7];
};

struct hkArray_int_hkContainerHeapAllocator
{
    hkArray_int_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkRefPtr_hkbModifier
{
    hkRefPtr_hkbModifier() : unk00(0) {}

    uint64_t unk00;   // 00
};

struct hkBool_78
{
    hkBool_78() : unk00(0) {}

    uint8_t unk00;   // 00
    uint8_t pad01[0x7];
};

class hkbStateDependentModifier : public hkbModifier
{
public:
    hkbStateDependentModifier();

    hkBool m_applyModifierDuringTransition;   // 58 hkBool
    hkArray_int_hkContainerHeapAllocator m_stateIds;   // 60 hkArray<int,hkContainerHeapAllocator>
    hkRefPtr_hkbModifier m_modifier;   // 70 hkRefPtr<hkbModifier>
    hkBool_78 m_isActive;   // 78 hkBool
    hkbStateMachine* m_stateMachine;   // 80
};

hkbStateDependentModifier::hkbStateDependentModifier()
    : hkbModifier((hkbNodeType)0x67), m_applyModifierDuringTransition(), m_stateIds(), m_modifier(), m_isActive(), m_stateMachine(0)
{
}
}   // namespace ns_hkbStateDependentModifier_ctor

// @f4 0x141f54920  Havok/behavior/utilities/modifier/statedependent/hkbStateDependentModifier.cpp:57
namespace ns_hkbStateDependentModifier_getMaxNumChildren {
// src: PC_PDB_2019 0x141f54920 (Havok/Behavior/Utilities/Modifier/StateDependent/hkbStateDependentModifier.cpp)



// src: PC_PDB_2019 (hkbStateMachine, reduced to what the modifier reads)
class hkbStateMachine
{
public:
    // A transition being played (40 bytes).
    struct ActiveTransitionInfo
    {
        void* m_transitionEffect;                    // 00
        void* m_transitionEffectInternalStateInfo;   // 08
        char m_transitionInfoReference[0xC];         // 10
        int m_fromStateId;                           // 1C
        int m_toStateId;                             // 20
        hkBool m_isReturnToPreviousState;            // 24
    };

    // The state being left, or the current state when no transition plays.
    int getFromStateId() const
    {
        int numTransitions = m_activeTransitions.getSize();
        if (numTransitions > 0)
            return m_activeTransitions[(int)((unsigned)numTransitions - 1)].m_fromStateId;
        return m_currentStateId;
    }

    // The state being entered, or the current state when no transition plays.
    int getToStateId() const
    {
        int numTransitions = m_activeTransitions.getSize();
        if (numTransitions > 0)
            return m_activeTransitions[(int)((unsigned)numTransitions - 1)].m_toStateId;
        return m_currentStateId;
    }

    char m_base[0xC0];                                  // 000 hkbGenerator
    int m_currentStateId;                               // 0C0
    char m_pad0C4[0xF0 - 0xC4];
    hkArray<ActiveTransitionInfo> m_activeTransitions;  // 0F0
};

// src: PC_PDB_2019 (hkbNode::GetChildrenFlagBits)
enum GetChildrenFlagBits
{
    FLAG_ACTIVE_ONLY = 1,
    FLAG_GENERATORS_ONLY = 4
};

// src: PC_PDB_2019 (hkbStateDependentModifier)
class hkbModifier;
class hkbStateDependentModifier
{
public:
    virtual int getMaxNumChildren(int flags);

    char m_base08[0x50 - 0x08];                 // 08 hkbModifier
    hkBool m_enable;                            // 50 hkbModifier
    char m_pad51[0x58 - 0x51];
    hkBool m_applyModifierDuringTransition;     // 58
    hkArray<int> m_stateIds;                    // 60
    hkbModifier* m_modifier;                           // 70 hkRefPtr<hkbModifier>
    hkBool m_isActive;                          // 78
    hkbStateMachine* m_stateMachine;            // 80
};

int hkbStateDependentModifier::getMaxNumChildren(int flags)
{
    m_isActive = false;

    if (m_applyModifierDuringTransition || m_stateMachine->m_activeTransitions.getSize() <= 0)
    {
        for (int i = 0; i < m_stateIds.getSize(); i++)
        {
            if (m_stateMachine->getFromStateId() == m_stateIds[i] || m_stateMachine->getToStateId() == m_stateIds[i])
            {
                m_isActive = true;
                break;
            }
        }
    }

    if (!(flags & FLAG_GENERATORS_ONLY) && (!(flags & FLAG_ACTIVE_ONLY) || m_isActive) && m_enable)
        return 1;
    return 0;
}
}   // namespace ns_hkbStateDependentModifier_getMaxNumChildren

// @f4 0x141f54a10  Havok/behavior/utilities/modifier/statedependent/hkbStateDependentModifier.cpp:91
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

struct Node {
    uint8_t pad00[0x50];
    uint8_t m_enable;
    uint8_t pad51[0x1f];
    void* m_modifier;
    uint8_t m_isActive;

    void getChildren(int flags, ChildrenInfo& childrenInfo);
};

// Populates the child info list with the state-dependent modifier's wrapped modifier.
// src: PC_PDB_2019 0x141f54a10
void Node::getChildren(int flags, ChildrenInfo& childrenInfo) {
    if ((flags & 4) == 0) {
        if (((flags & 1) == 0 || m_isActive != 0) && m_enable != 0) {
            childrenInfo.m_childInfos->setSize(1);
            childrenInfo.m_childInfos->m_data[0].m_node = m_modifier;
        }
    }
}

// @f4 0x141f54af0  Havok/behavior/utilities/modifier/statedependent/hkbStateDependentModifier.cpp:102
namespace ns_hkbStateDependentModifier_cloneNode {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbStateDependentModifier_ctor(uint64_t, uint64_t);

void hkbStateDependentModifier_cloneNode(uint64_t self)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x88));
  if (value1 == 0) {
    return;
  }
  hkbStateDependentModifier_ctor((uint64_t)(value1), (uint64_t)(self));
  return;
}
}   // namespace ns_hkbStateDependentModifier_cloneNode

// @f4 0x141f54b40  Havok/behavior/utilities/modifier/statedependent/hkbStateDependentModifier.cpp:115
namespace ns_hkbStateDependentModifier_modify {
// src: PC_PDB_2019 0x141f54b40

class hkbModifier;

struct hkbModifierUtils
{
    static void modify(const hkbContext& context, hkbModifier& modifier, hkbGeneratorOutput& output,
                       float timeOffset);
};

class hkbStateDependentModifier
{
public:
    virtual void modify(const hkbContext& context, hkbGeneratorOutput& output);

    unsigned char m_reserved00[0x68];
    hkbModifier*  m_pModifier;                        // +0x70
    bool          m_bEnabled;                         // +0x78
};

void hkbStateDependentModifier::modify(const hkbContext& context, hkbGeneratorOutput& inOut)
{
    if (m_bEnabled && m_pModifier)
        hkbModifierUtils::modify(context, *m_pModifier, inOut, 0.0f);
}
}   // namespace ns_hkbStateDependentModifier_modify

// @f4 0x141f54b70  Havok/behavior/utilities/modifier/statedependent/hkbStateDependentModifier.cpp:107
struct Holder {
    uint8_t unk00[0x70];
    void* ptr;
    uint8_t flag;
};

void hkbModifierUtils_modify(void* dest, void* src);

void hkbStateDependentModifier_predictiveModify(Holder* holder, void* dest) {
    if (holder->flag != 0 && holder->ptr != 0)
        hkbModifierUtils_modify(dest, holder->ptr);
}

// @f4 0x141f54ba0  Havok/behavior/utilities/modifier/statedependent/hkbStateDependentModifier.cpp:46
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;



class hkbModifier : public hkReferencedObject
{
};

class hkbStateDependentModifier : public hkReferencedObject
{
public:
    void setModifier(hkbModifier* modifier);

    uint64_t m_variableBindingSet_m_pntr;
    uint64_t m_cachedBindables_m_data;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t m_userData;
    uint64_t m_name_m_stringAndFlag;
    uint64_t unk040;
    uint64_t m_nodeInfo;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t m_stateIds_m_data;
    uint64_t unk068;
    hkRefPtr<hkbModifier> m_modifier;
};

// src: PC_PDB_2019 0x141f54ba0
void hkbStateDependentModifier::setModifier(hkbModifier* modifier)
{
    m_modifier = modifier;
}

// @f4 0x141f54c40  Havok/behavior/utilities/modifier/statedependent/hkbStateDependentModifier.cpp:123
namespace ns_hkbStateDependentModifier_addStateId {
struct LocalIntArray;

struct IntArray {
    int32_t* data;
    uint32_t unk08;
    uint32_t unk0c;
};

struct hkbStateDependentModifier {
    uint8_t unk00[0x60];
    IntArray m_stateIds;
    void addStateId(int32_t value);
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,LocalIntArray*,uint32_t);

void hkbStateDependentModifier::addStateId(int32_t stateId)
{
    IntArray* array = &m_stateIds;

    if (array->unk08 == (array->unk0c & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (LocalIntArray*)array, 4);

    array->data[(int64_t)(int32_t)array->unk08] = stateId;
    array->unk08++;
}
}   // namespace ns_hkbStateDependentModifier_addStateId

// @f4 0x141f54c90  Havok/behavior/utilities/modifier/statedependent/hkbStateDependentModifier.cpp:38
namespace ns_hkbStateDependentModifier_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 0x141f54c90


// Tells the behavior graph which kind of node this is.
enum hkbNodeType : unsigned char
{
    HKB_NODE_TYPE_STATE_DEPENDENT_MODIFIER = 0x67
};

class hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag);
    virtual void nodeUpdate();

protected:
    char m_reserved[0x3B];
    hkbNodeType m_nodeType;   // +0x43
};

class hkbStateDependentModifier : public hkbNode
{
public:
    hkbStateDependentModifier(hkFinishLoadedObjectFlag flag);
    virtual void nodeUpdate();

private:
    char m_body[0x44];
};

hkbStateDependentModifier::hkbStateDependentModifier(hkFinishLoadedObjectFlag flag) : hkbNode(flag)
{
    if (flag.m_finishing)
    {
        m_nodeType = HKB_NODE_TYPE_STATE_DEPENDENT_MODIFIER;
    }
}
}   // namespace ns_hkbStateDependentModifier_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f54d60  Havok/behavior/utilities/modifier/statedependent/hkbStateDependentModifier.h:23
namespace ns_hkbStateDependentModifier_operator_new {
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

void hkbStateDependentModifier_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbStateDependentModifier_operator_new

// @f4 0x141f54d90  Havok/behavior/utilities/modifier/statedependent/hkbStateDependentModifier.h:23
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbStateDependentModifier_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141f54de0
namespace ns_hkbStateDependentModifier_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbStateDependentModifier_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkbStateDependentModifier_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x88 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbStateDependentModifier_scalar_deleting_dtor
