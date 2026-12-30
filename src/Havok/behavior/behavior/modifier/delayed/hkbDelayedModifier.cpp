// Functions of Havok/behavior/behavior/modifier/delayed/hkbDelayedModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include "shared/ChildInfo.h"
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "fields/hkbDelayedModifier.h"
#include "enums/hkbNodeType.h"

// @f4 0x141ececd0  Havok/behavior/behavior/modifier/delayed/hkbDelayedModifier.cpp:21
namespace ns_hkbDelayedModifier_ctor {
struct hkbDelayedModifier;

struct hkbDelayedModifier
{
    void* m0; // +0x0
    uint8_t pad8[0x58];
    void* m60; // +0x60
    int m_secondsElapsed; // +0x68
    unsigned char m_isActive; // +0x6c
};

extern unsigned char hkbDelayedModifier_vftable[];
void hkbModifierWrapper_ctor_hkbNodeType(void*, int);

void* hkbDelayedModifier_ctor(hkbDelayedModifier* apArg1)
{
    hkbModifierWrapper_ctor_hkbNodeType(apArg1, HKB_NODE_TYPE_DELAYED_MODIFIER);
    apArg1->m0 = hkbDelayedModifier_vftable;
    apArg1->m60 = 0;
    apArg1->m_secondsElapsed = 0;
    apArg1->m_isActive = 0;
    return apArg1;
}
}   // namespace ns_hkbDelayedModifier_ctor

// @f4 0x141eced10  Havok/behavior/behavior/modifier/delayed/hkbDelayedModifier.cpp:30
namespace ns_hkbDelayedModifier_ctor_2 {
struct hkbDelayedModifier;
struct Object2;

struct hkbDelayedModifier
{
    void* m0; // +0x0
    uint8_t pad8[0x58];
    int m60; // +0x60
    int m64; // +0x64
    int m_secondsElapsed; // +0x68
    unsigned char m_isActive; // +0x6c
};

struct Object2
{
    uint8_t pad0[0x60];
    int m60; // +0x60
    int m64; // +0x64
};

extern unsigned char hkbDelayedModifier_vftable[];
void hkbModifierWrapper_ctor(void*, void*);

void* hkbDelayedModifier_ctor_2(hkbDelayedModifier* apArg1, Object2* mod)
{
    hkbModifierWrapper_ctor(apArg1, mod);
    apArg1->m0 = hkbDelayedModifier_vftable;
    apArg1->m60 = mod->m60;
    apArg1->m64 = mod->m64;
    apArg1->m_secondsElapsed = 0;
    apArg1->m_isActive = 0;
    return apArg1;
}
}   // namespace ns_hkbDelayedModifier_ctor_2

// @f4 0x141eced60  Havok/behavior/behavior/modifier/delayed/hkbDelayedModifier.cpp:43
namespace ns_hkbDelayedModifier_activate {
struct hkbDelayedModifier;

struct hkbDelayedModifier
{
    uint8_t pad0[0x68];
    int m68; // +0x68
    unsigned char m6c; // +0x6c
};

unsigned char hkbDelayedModifier_isChildActive(hkbDelayedModifier*);

void hkbDelayedModifier_activate(hkbDelayedModifier* apArg1)
{
    apArg1->m68 = 0;
    apArg1->m6c = hkbDelayedModifier_isChildActive(apArg1);
}
}   // namespace ns_hkbDelayedModifier_activate

// @f4 0x141eced90  Havok/behavior/behavior/modifier/delayed/hkbDelayedModifier.cpp:52
namespace ns_hkbDelayedModifier_update {

typedef float hkReal;

class hkbNode;
class hkbBehaviorGraph;

class hkbCharacter
{
public:
	unsigned char pad00[0x80];
	hkbBehaviorGraph* m_behaviorGraph;
};

class hkbContext
{
public:
	hkbBehaviorGraph* getRootBehavior() const { return m_rootBehavior ? m_rootBehavior : m_character->m_behaviorGraph; }

	hkbCharacter* m_character;
	hkbBehaviorGraph* m_rootBehavior;
	hkbBehaviorGraph* m_behavior;
};

class hkbBehaviorGraph
{
public:
	void requestUpdateActiveNodes(const hkbContext& context, hkbNode* node, bool forceUpdate);
};

class __declspec(novtable) hkbNode
{
public:
	virtual ~hkbNode();
	virtual void update(const hkbContext& context, hkReal timestep);

	unsigned char pad08[0x50 - 8];
};

class __declspec(novtable) hkbModifier : public hkbNode
{
public:
	hkBool m_enable;
	unsigned char pad51[0x58 - 0x51];
};

class __declspec(novtable) hkbModifierWrapper : public hkbModifier
{
public:
	hkbModifier* m_modifier;
};

class hkbDelayedModifier : public hkbModifierWrapper
{
public:
	virtual void update(const hkbContext& context, hkReal timestep);

protected:
	bool isChildActive() const;

public:
	hkReal m_delaySeconds;
	hkReal m_durationSeconds;
	hkReal m_secondsElapsed;
	hkBool m_isActive;
};

// src: PC_PDB_2019 0x141eced90
void hkbDelayedModifier::update(const hkbContext& context, hkReal timestep)
{
	m_secondsElapsed += timestep;
	const bool wasActive = m_isActive;
	m_isActive = isChildActive();
	context.getRootBehavior()->requestUpdateActiveNodes(context, this, wasActive != m_isActive);
}
}   // namespace ns_hkbDelayedModifier_update

// @f4 0x141ecee10  Havok/behavior/behavior/modifier/delayed/hkbDelayedModifier.cpp:63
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
    uint8_t pad51[7];
    void* m_modifier;
    uint8_t pad60[0xc];
    uint8_t m_isActive;

    void getChildren(int flags, ChildrenInfo& childrenInfo);
};

// Populates the child info list with the delayed modifier's wrapped modifier when active.
// src: PC_PDB_2019 0x141ecee10
void Node::getChildren(int flags, ChildrenInfo& childrenInfo) {
    if ((flags & 4) == 0) {
        if ((flags & 1) != 0) {
            if (m_isActive == 0 || m_enable == 0) {
                return;
            }
        }
        if (m_modifier != 0) {
            childrenInfo.m_childInfos->setSize(1);
            childrenInfo.m_childInfos->m_data[0].m_node = m_modifier;
        }
    }
}

// @f4 0x141ecef00  Havok/behavior/behavior/modifier/delayed/hkbDelayedModifier.cpp:76
namespace ns_hkbDelayedModifier_cloneNode {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbDelayedModifier_ctor_2(uint64_t, uint64_t);

void hkbDelayedModifier_cloneNode(uint64_t self)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x70));
  if (value1 == 0) {
    return;
  }
  hkbDelayedModifier_ctor_2((uint64_t)(value1), (uint64_t)(self));
  return;
}
}   // namespace ns_hkbDelayedModifier_cloneNode

// @f4 0x141ecef50  Havok/behavior/behavior/modifier/delayed/hkbDelayedModifier.cpp:89
namespace ns_hkbDelayedModifier_modify {
// src: PC_PDB_2019 0x141ecef50

class hkbContext;
class hkbModifier;
class hkbGeneratorOutput;

struct hkbModifierUtils
{
    static void modify(const hkbContext& context, hkbModifier& modifier, hkbGeneratorOutput& output,
                       float timeOffset);
};

class hkbDelayedModifier
{
public:
    virtual void modify(const hkbContext& context, hkbGeneratorOutput& output);

    unsigned char m_reserved00[0x50];
    hkbModifier*  m_pModifier;                        // +0x58
    unsigned char m_reserved60[0x6c - 0x60];
    bool          m_bEnabled;                         // +0x6c
};

void hkbDelayedModifier::modify(const hkbContext& context, hkbGeneratorOutput& inOut)
{
    if (m_bEnabled)
        hkbModifierUtils::modify(context, *m_pModifier, inOut, 0.0f);
}
}   // namespace ns_hkbDelayedModifier_modify

// @f4 0x141ecef70  Havok/behavior/behavior/modifier/delayed/hkbDelayedModifier.cpp:81
extern void hkbModifierUtils_modify(uint64_t, uint64_t);

void hkbDelayedModifier_predictiveModify(int64_t self,uint64_t context)
{
  if (((fields::hkbDelayedModifier *)self)->m_isActive_m_bool == '\0') {
    return;
  }
  hkbModifierUtils_modify((uint64_t)(context), (uint64_t)(*(uint64_t *)&((fields::hkbDelayedModifier *)self)->m_modifier_m_pntr));
  return;
}

// @f4 0x141ecef90  Havok/behavior/behavior/modifier/delayed/hkbDelayedModifier.cpp:97
namespace ns_hkbDelayedModifier_modifySyncInfo {
struct hkbDelayedModifier;
struct hkbModifier;
struct hkbContext;
struct hkbCharacter;
struct hkbBehaviorGraph;
struct Object6;

struct hkbDelayedModifier
{
    bool pad0[0x58];
    hkbModifier* m58;
    uint8_t pad60[0xc];
    unsigned char m6c;
};

struct hkbModifier
{
    bool pad0[0x50];
    unsigned char m_enable;
};

struct hkbContext
{
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;
};

struct hkbCharacter
{
    uint8_t pad0[0x80];
    hkbBehaviorGraph* m_behaviorGraph;
};

struct hkbBehaviorGraph
{
    bool pad0[0x1ae];
    unsigned char m_checkNodeValidity;
};

struct Object6
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void collectBindables();
    virtual void copyVariablesToMembers();
    virtual void copyVariableToEnable();
    virtual void activate();
    virtual void update();
    virtual void handleEvent();
    virtual void deactivate();
    virtual void getMaxNumChildren();
    virtual void getChildren();
    virtual unsigned char isValid(void*, void*);
    virtual void precompute();
    virtual void cloneNode();
    virtual void createInternalState();
    virtual void getInternalState();
    virtual void getInternalStateUser();
    virtual void setInternalState();
    virtual void setInternalStateUser();
    virtual void getActiveEvents();
    virtual void getActiveVariablesSpecial();
    virtual void modify();
    virtual void predictiveModify();
    virtual void* modifySyncInfo(void*, void*);
};

void* hkStringPtr_ctor(void*);
void* hkStringPtr_dtor(void*);
Object6* hkbBehaviorGraph_getNodeClone(void*, void*, void*);

void hkbDelayedModifier_modifySyncInfo(hkbDelayedModifier* apArg1, hkbContext* __restrict context, void* syncInfo)
{
    __int64 tmp;
    void* result2;
    Object6* result;
    hkbBehaviorGraph* value4;
    unsigned char result3;
    void* __restrict result4;
    void* result5;
    if (apArg1->m6c != 0 && apArg1->m58->m_enable != 0)
    {
        auto t2 = apArg1->m58;
        result = (Object6*)(hkbBehaviorGraph_getNodeClone(0 != context->m_rootBehavior ? (context->m_rootBehavior) : (context->m_character->m_behaviorGraph), t2, syncInfo));
        result2 = hkStringPtr_ctor(&tmp);
        auto t3 = context->m_character->m_behaviorGraph;
        value4 = context->m_rootBehavior != 0 ? context->m_rootBehavior : t3;
        if (value4->m_checkNodeValidity != 0)
        {
            auto t1 = context->m_character;
            result3 = result->isValid(t1, &tmp);
            if (result3 == 0)
            {
                result5 = hkStringPtr_dtor(&tmp);
                return;
            }
        }
        result4 = result->modifySyncInfo(context, syncInfo);
        result5 = hkStringPtr_dtor(&tmp);
    }
}
}   // namespace ns_hkbDelayedModifier_modifySyncInfo

// @f4 0x141ecf090  Havok/behavior/behavior/modifier/delayed/hkbDelayedModifier.cpp:35
// src: PC_PDB_2019 0x141ecf090


class hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag);
    virtual void nodeUpdate();

protected:
    char m_reserved[0x3B];
    unsigned char m_nodeType;   // +0x43
};

class hkbDelayedModifier : public hkbNode
{
public:
    hkbDelayedModifier(hkFinishLoadedObjectFlag flag);
    virtual void nodeUpdate();

private:
    char m_body[0x2C];
};

hkbDelayedModifier::hkbDelayedModifier(hkFinishLoadedObjectFlag flag) : hkbNode(flag)
{
    if (flag.m_finishing)
    {
        m_nodeType = 0x48;
    }
}

// @f4 0x141ecf0d0  Havok/behavior/behavior/modifier/delayed/hkbDelayedModifier.h:22
namespace ns_hkbDelayedModifier_operator_new {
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

void hkbDelayedModifier_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbDelayedModifier_operator_new

// @f4 0x141ecf100  Havok/behavior/behavior/modifier/delayed/hkbDelayedModifier.h:22
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbDelayedModifier_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141ecf160
namespace ns_hkbDelayedModifier_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbModifierWrapper_dtor(void* self);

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
    hkbModifierWrapper_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x70 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbDelayedModifier_scalar_deleting_dtor
