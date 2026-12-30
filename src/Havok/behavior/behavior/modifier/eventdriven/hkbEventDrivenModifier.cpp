// Functions of Havok/behavior/behavior/modifier/eventdriven/hkbEventDrivenModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "hkPlanarPrelude.h"
#include "fields/hkbEventDrivenModifier.h"
#include "hkbContext.h"
#include "hkbGeneratorOutput.h"
#include "types/hkbModifierUtils.h"
#include "enums/hkbNodeType.h"

// @f4 0x141ed36e0  Havok/behavior/behavior/modifier/eventdriven/hkbEventDrivenModifier.cpp:21
namespace ns_hkbEventDrivenModifier_ctor {
struct hkbEventDrivenModifier;

struct hkbEventDrivenModifier
{
    void* m0;
    uint8_t pad8[0x28];
    __int64 m_userData;
    uint8_t pad38[0x28];
    __int64 m60;
    uint8_t m_activeByDefault;
    uint8_t m_isActive;
};

extern unsigned char hkbEventDrivenModifier_vftable[];
void hkbModifierWrapper_ctor_hkbNodeType(void*, int);

void* hkbEventDrivenModifier_ctor(hkbEventDrivenModifier* apArg1)
{
    hkbModifierWrapper_ctor_hkbNodeType(apArg1, HKB_NODE_TYPE_EVENT_DRIVEN_MODIFIER);
    apArg1->m60 = -1;
    apArg1->m0 = hkbEventDrivenModifier_vftable;
    (&apArg1->m_activeByDefault)[0] = 0x0;
    apArg1->m_isActive = 0x0;
    apArg1->m_userData |= 1;
    return apArg1;
}
}   // namespace ns_hkbEventDrivenModifier_ctor

// @f4 0x141ed3720  Havok/behavior/behavior/modifier/eventdriven/hkbEventDrivenModifier.cpp:33
extern uint8_t hkbEventDrivenModifier_vftable[];
extern void hkbModifierWrapper_ctor(void);

uint64_t * hkbEventDrivenModifier_ctor_2(uint64_t *self,int64_t mod)
{
  hkbModifierWrapper_ctor();
  *self = reinterpret_cast<uint64_t>(hkbEventDrivenModifier_vftable);
  *(uint32_t *)(self + 0xc) = *(uint32_t *)(mod + 0x60);
  *(uint32_t *)&((fields::hkbEventDrivenModifier *)self)->m_deactivateEventId = *(uint32_t *)(mod + 100);
  *(uint8_t *)(self + 0xd) = *(uint8_t *)(mod + 0x68);
  *(uint8_t *)&((fields::hkbEventDrivenModifier *)self)->m_isActive_m_bool = 0;
  self[6] = self[6] | 1;
  return self;
}

// @f4 0x141ed3770  Havok/behavior/behavior/modifier/eventdriven/hkbEventDrivenModifier.cpp:53
namespace ns_hkbEventDrivenModifier_activate {
struct hkbEventDrivenModifier;

struct hkbEventDrivenModifier
{
    uint8_t pad0[0x68];
    unsigned char m_activeByDefault; // +0x68
    unsigned char m_isActive; // +0x69
};


int hkbEventDrivenModifier_activate(hkbEventDrivenModifier* apArg1)
{
    apArg1->m_isActive = apArg1->m_activeByDefault;
    return apArg1->m_activeByDefault;
}
}   // namespace ns_hkbEventDrivenModifier_activate

// @f4 0x141ed3780  Havok/behavior/behavior/modifier/eventdriven/hkbEventDrivenModifier.cpp:58
namespace ns_hkbEventDrivenModifier_getChildren {

class hkMemoryAllocator { public: virtual ~hkMemoryAllocator(); };
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkArrayUtil {
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* arr, int capacity, int elemSize);
};

class hkbNode;

struct hkbNodeChildInfo
{
    hkbNodeChildInfo() throw() : m_node(0), m_nodeInfo(0), m_word(0), m_flag(0), m_pad(0) {}
    hkbNode* m_node;
    hkbNode* m_nodeInfo;
    uint16_t m_word;
    uint8_t m_flag;
    uint8_t m_pad;
};

template <class T>
struct hkArray
{
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkbNode
{
public:
    struct ChildrenInfo
    {
        hkArray<hkbNodeChildInfo>& m_childInfos;
    };
    virtual void v0();  virtual void v1();  virtual void getClassType();  virtual void deleteThisReferencedObject();
    virtual void collectBindables();  virtual void copyVariablesToMembers();  virtual void copyVariableToEnable();  virtual void activate();
    virtual void update();  virtual void handleEvent();  virtual void deactivate(); virtual void getMaxNumChildren();
    virtual void getChildren(int, ChildrenInfo& arChildrenInfo);
};

class hkbEventDrivenModifier : public hkbNode
{
public:
    virtual void getChildren(int flags, ChildrenInfo& childrenInfo);

    char pad08[0x50 - 0x08];
    bool m_enable;                  // 0x50
    char pad51[0x58 - 0x51];
    hkbNode* m_modifier;            // 0x58
    char pad60[0x69 - 0x60];
    bool m_isActive;                // 0x69
};

// src: PC_PDB_2019 0x141ed3780
void hkbEventDrivenModifier::getChildren(int flags, ChildrenInfo& childrenInfo)
{
    if (!(flags & 4))
    {
        if ((flags & 1) && (!m_isActive || !m_enable))
            return;
        if (m_modifier)
        {
            hkArray<hkbNodeChildInfo>& infos = childrenInfo.m_childInfos;
            if (infos.getCapacity() < 1)
            {
                int cap2 = infos.getCapacity() * 2;
                hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, &infos, cap2 > 1 ? cap2 : 1, sizeof(hkbNodeChildInfo));
            }
            int oldSize = infos.m_size;
            int numNew = 1 - oldSize;
            hkbNodeChildInfo* p = infos.m_data + oldSize;
            for (int i = 0; i < numNew; ++i)
                new (p + i) hkbNodeChildInfo();
            infos.m_size = 1;
            childrenInfo.m_childInfos.m_data[0].m_node = m_modifier;
        }
    }
}
}   // namespace ns_hkbEventDrivenModifier_getChildren

// @f4 0x141ed3870  Havok/behavior/behavior/modifier/eventdriven/hkbEventDrivenModifier.cpp:102
extern uint8_t hkbContextConstants_cEventChangedNodeStateFlagC;
extern void hkbBehaviorGraph_requestUpdateActiveNodes(uint64_t, uint64_t, uint64_t, uint8_t);

void hkbEventDrivenModifier_handleEvent(int64_t self,int64_t *context,int *e)
{
  int64_t value1;

  if ((((fields::hkbEventDrivenModifier *)self)->m_isActive_m_bool == '\0') || (*(int64_t *)&((fields::hkbEventDrivenModifier *)self)->m_modifier_m_pntr == 0)) {
    if (((fields::hkbEventDrivenModifier *)self)->m_activateEventId == -1) {
      return;
    }
    if (((fields::hkbEventDrivenModifier *)self)->m_activateEventId != *e) {
      return;
    }
    *(uint8_t *)&((fields::hkbEventDrivenModifier *)self)->m_isActive_m_bool = 1;
  }
  else {
    if (((fields::hkbEventDrivenModifier *)self)->m_deactivateEventId == -1) {
      return;
    }
    if (((fields::hkbEventDrivenModifier *)self)->m_deactivateEventId != *e) {
      return;
    }
    *(uint8_t *)&((fields::hkbEventDrivenModifier *)self)->m_isActive_m_bool = 0;
  }
  value1 = context[1];
  if (value1 == 0) {
    value1 = *(int64_t *)(*context + 0x80);
  }
  hkbBehaviorGraph_requestUpdateActiveNodes((uint64_t)(value1), (uint64_t)(context), (uint64_t)(self), (uint8_t)(1));
  *(uint8_t *)(context + 8) = *(uint8_t *)(context + 8) | hkbContextConstants_cEventChangedNodeStateFlagC;
  return;
}

// @f4 0x141ed38f0  Havok/behavior/behavior/modifier/eventdriven/hkbEventDrivenModifier.cpp:132
namespace ns_hkbEventDrivenModifier_cloneNode {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbEventDrivenModifier_ctor_2(uint64_t, uint64_t);

void hkbEventDrivenModifier_cloneNode(uint64_t self)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x70));
  if (value1 == 0) {
    return;
  }
  hkbEventDrivenModifier_ctor_2((uint64_t)(value1), (uint64_t)(self));
  return;
}
}   // namespace ns_hkbEventDrivenModifier_cloneNode

// @f4 0x141ed3940  Havok/behavior/behavior/modifier/eventdriven/hkbEventDrivenModifier.cpp:137
namespace ns_hkbEventDrivenModifier_getActiveEvents {
struct hkbEventDrivenModifier;

struct hkbEventDrivenModifier
{
    uint8_t pad0[0x60];
    int m_activateEventId; // +0x60
    int m_deactivateEventId; // +0x64
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_insert_uint64(void*, void*, __int64, int);

void hkbEventDrivenModifier_getActiveEvents(const hkbEventDrivenModifier* apArg1, void* activeEvents)
{
    if (apArg1->m_activateEventId >= 0)
    {
        hkMapBase_insert_uint64(activeEvents, hkContainerHeapAllocator_s_alloc, (__int64)apArg1->m_activateEventId, 1);
    }
    if (apArg1->m_deactivateEventId >= 0)
    {
        hkMapBase_insert_uint64(activeEvents, hkContainerHeapAllocator_s_alloc, (__int64)apArg1->m_deactivateEventId, 1);
    }
}
}   // namespace ns_hkbEventDrivenModifier_getActiveEvents

// @f4 0x141ed39b0  Havok/behavior/behavior/modifier/eventdriven/hkbEventDrivenModifier.cpp:79
// src: PC_PDB_2019 0x141ed39b0

class hkbModifier;


class hkbEventDrivenModifier
{
public:
    virtual void modify(const hkbContext& context, hkbGeneratorOutput& output);

    unsigned char m_reserved00[0x50];
    hkbModifier*  m_pModifier;                        // +0x58
    unsigned char m_reserved60[0x69 - 0x60];
    bool          m_bEnabled;                         // +0x69
};

void hkbEventDrivenModifier::modify(const hkbContext& context, hkbGeneratorOutput& output)
{
    if (m_bEnabled)
        hkbModifierUtils::modify(context, *m_pModifier, output, 0.0f);
}

// @f4 0x141ed39d0  Havok/behavior/behavior/modifier/eventdriven/hkbEventDrivenModifier.cpp:71
extern void hkbModifierUtils_modify(uint64_t, uint64_t);

void hkbEventDrivenModifier_predictiveModify(int64_t self,uint64_t context)
{
  if (((fields::hkbEventDrivenModifier *)self)->m_isActive_m_bool == '\0') {
    return;
  }
  hkbModifierUtils_modify((uint64_t)(context), (uint64_t)(*(uint64_t *)&((fields::hkbEventDrivenModifier *)self)->m_modifier_m_pntr));
  return;
}

// @f4 0x141ed3ab0  Havok/behavior/behavior/modifier/eventdriven/hkbEventDrivenModifier.cpp:41
namespace ns_hkbEventDrivenModifier_ctor_hkFinishLoadedObjectFlag {
// addr: 0x141ed3ab0
// src: RTTI (hkbEventDrivenModifier constructor)

struct hkFinishLoadedObjectFlag
{
    int flag;
};

extern "C" {
    void hkbNode_ctor_hkFinishLoadedObjectFlag(void* self, hkFinishLoadedObjectFlag flag);
    extern const void* const hkbEventDrivenModifier_vftable[];
}

struct hkbEventDrivenModifier
{
    const void* vtable;
    char unk08[0x28];
    uint64_t m_userData;
    char unk38[0x0b];
    uint8_t m_type;
};

hkbEventDrivenModifier* hkbEventDrivenModifier_ctor_hkFinishLoadedObjectFlag(hkbEventDrivenModifier* self, hkFinishLoadedObjectFlag flag)
{
    hkbNode_ctor_hkFinishLoadedObjectFlag(self, flag);
    self->vtable = hkbEventDrivenModifier_vftable;
    if (flag.flag != 0)
        self->m_type = 0x4b;
    self->m_userData |= 1;
    return self;
}
}   // namespace ns_hkbEventDrivenModifier_ctor_hkFinishLoadedObjectFlag

// @f4 0x141ed3b00  Havok/behavior/behavior/modifier/eventdriven/hkbEventDrivenModifier.h:22
namespace ns_hkbEventDrivenModifier_operator_new {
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

void hkbEventDrivenModifier_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbEventDrivenModifier_operator_new

// @f4 0x141ed3b30  Havok/behavior/behavior/modifier/eventdriven/hkbEventDrivenModifier.h:22
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbEventDrivenModifier_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141ed3b80
namespace ns_hkbEventDrivenModifier_scalar_deleting_dtor {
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
}   // namespace ns_hkbEventDrivenModifier_scalar_deleting_dtor
