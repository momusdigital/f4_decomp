// Functions of Havok/behavior/behavior/modifier/list/hkbModifierList in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <cstdint>
#include <stdint.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/ValueBuffer.h"
#include "shared/hkObj.h"
#include "shared/HeapAllocator.h"
#include "fields/hkbModifierList.h"
#include "types/hkbNodeInfo.h"

// @f4 0x141ef0470  Havok/behavior/behavior/modifier/list/hkbModifierList.cpp:45
namespace ns_hkbModifierList_dtor {
extern const unsigned char hkbModifierList_vftable[];
extern "C" void hkbNode_dtor(void* self);

struct AllocatorVTable
{
    void (*unknown00)();
    void (*unknown08)();
    void (*unknown10)();
    void (*unknown18)();
    void (*bufFree)(void* allocator, void* block, uint32_t byteCount);
};

struct HeapAllocator
{
    AllocatorVTable* vtable;
};

extern HeapAllocator hkContainerHeapAllocator_s_alloc;

struct hkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void DeleteThisReferencedObject();
    uint16_t m_refCount;
    uint16_t m_memSize;
};

struct ModifierArray
{
    hkReferencedObject** m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkbModifierList
{
    virtual ~hkbModifierList();
    uint8_t pad08[0x50];
    ModifierArray m_modifiers;
};

// src: PC_PDB_2019 0x141ef0470
hkbModifierList::~hkbModifierList()
{
    int count = m_modifiers.m_size;
    *(const unsigned char**)this = hkbModifierList_vftable;
    for (int index = 0; index < count; ++index)
    {
        hkReferencedObject* modifier = m_modifiers.m_data[index];
        if (modifier != nullptr && modifier->m_memSize != 0)
        {
            long* word = (long*)&modifier->m_refCount;
            long oldVal, newVal;
            do
            {
                oldVal = *word;
                newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if ((uint16_t)newVal == 0)
            {
                modifier->DeleteThisReferencedObject();
            }
        }
    }

    int capacity = m_modifiers.m_capacityAndFlags;
    m_modifiers.m_size = 0;
    if (capacity >= 0)
    {
        uint32_t byteCount = (uint32_t)capacity & 0x3fffffff;
        hkContainerHeapAllocator_s_alloc.vtable->bufFree(&hkContainerHeapAllocator_s_alloc, m_modifiers.m_data, byteCount * 8);
    }
    m_modifiers.m_data = nullptr;
    m_modifiers.m_capacityAndFlags = 0x80000000;
    hkbNode_dtor(this);
}
}   // namespace ns_hkbModifierList_dtor

// @f4 0x141ef0550  Havok/behavior/behavior/modifier/list/hkbModifierList.cpp:59
uint32_t hkbModifierList_getMaxNumChildren(int64_t self,uint8_t flags)
{
  if (((flags & 4) == 0) && (((fields::hkbModifierList *)self)->m_enable_m_bool != '\0')) {
    return *(uint32_t *)&((fields::hkbModifierList *)self)->m_modifiers_m_size;
  }
  return 0;
}

// @f4 0x141ef0570  Havok/behavior/behavior/modifier/list/hkbModifierList.cpp:71
namespace ns_hkbModifierList_getChildren {
class hkbNode;
struct hkbNodeChildInfo {
  hkbNode *m_node;
  hkbNode *m_nodeClone;
  hkBool m_ignoreEvents, m_reset, m_syncToParent, m_stopped;
  hkbNodeChildInfo()
      : m_node(0), m_nodeClone(0), m_ignoreEvents(false), m_reset(false), m_syncToParent(false),
        m_stopped(false) {}
};
class hkbNode : public hkReferencedObject {
public:
  struct ChildrenInfo {
    hkArray<hkbNodeChildInfo> &m_childInfos;
  };
  char m_nodePad[0x40];
};
class hkbModifier : public hkbNode {
public:
  hkBool m_enable;
};
class hkbModifierList : public hkbModifier {
public:
  hkArray<hkbModifier *> m_modifiers;
  virtual void getChildren(int flags, ChildrenInfo &childrenInfo);
};

// src: PC_PDB_2019 0x141ef0570
void hkbModifierList::getChildren(int flags, ChildrenInfo &childrenInfo) {
  if (flags & 4) {
    return;
  }
  if (!m_enable && (flags & 1)) {
    return;
  }
  int count = 0;
  for (int i = 0, n = m_modifiers.getSize(); i < n; ++i) {
    if (m_modifiers[i]) {
      childrenInfo.m_childInfos.setSize(count + 1);
      childrenInfo.m_childInfos[count++].m_node = m_modifiers[i];
    }
  }
}
}   // namespace ns_hkbModifierList_getChildren

// @f4 0x141ef06b0  Havok/behavior/behavior/modifier/list/hkbModifierList.cpp:90
struct ModifierList {
    uint8_t unk00[0x58];
    void** modifiers;
    int count;
};

void hkStringPtr_operator_assign_char(void* log, const char* message);

bool hkbModifierList_isValid(ModifierList* list, void* unused, void* log)
{
    int64_t count = list->count;
    int64_t i = 0;
    if (count > 0) {
        void** modifier = list->modifiers;
        do {
            if (*modifier == 0) {
                hkStringPtr_operator_assign_char(log, "There is a null modifier in a modifier list.");
                return false;
            }
            ++i;
            modifier = modifier + 1;
        } while (i < count);
    }
    return true;
}

// @f4 0x141ef0700  Havok/behavior/behavior/modifier/list/hkbModifierList.cpp:106
namespace ns_hkbModifierList_cloneNode {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbModifierList_ctor(uint64_t, uint64_t);

void hkbModifierList_cloneNode(uint64_t self)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x68));
  if (value1 == 0) {
    return;
  }
  hkbModifierList_ctor((uint64_t)(value1), (uint64_t)(self));
  return;
}
}   // namespace ns_hkbModifierList_cloneNode

// @f4 0x141ef0750  Havok/behavior/behavior/modifier/list/hkbModifierList.cpp:121
namespace ns_hkbModifierList_modify {
struct hkbModifierList {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_variableBindingSet;
    uint64_t m_cachedBindables_m_data;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t m_userData;
    uint64_t m_name;
    uint64_t unk40;
    uint64_t m_nodeInfo;
    uint64_t unk50;
    void** m_modifiers_m_data;
    int m_modifiers_m_size;
};

void hkbModifierUtils_modify(void* target, void* item, void* arg, float zero);

void hkbModifierList_modify(hkbModifierList* container, void* context, void* inOut)
{
    int count = container->m_modifiers_m_size;
    for (int i = 0; i < count; ++i) {
        void* item = container->m_modifiers_m_data[i];
        hkbModifierUtils_modify(context, item, inOut, 0.0f);
    }
}
}   // namespace ns_hkbModifierList_modify

// @f4 0x141ef07c0  Havok/behavior/behavior/modifier/list/hkbModifierList.cpp:111
namespace ns_hkbModifierList_predictiveModify {
struct hkbModifier {
    uint64_t unk00;
};

struct hkbModifierList {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_variableBindingSet;
    uint64_t m_cachedBindables_m_data;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t m_userData;
    uint64_t m_name;
    uint64_t unk40;
    uint64_t m_nodeInfo;
    uint64_t unk50;
    hkbModifier** m_modifiers_m_data;
    int32_t m_modifiers_m_size;
};
void hkbModifierUtils_modify(void*,void*,void*,float);

void hkbModifierList_predictiveModify(hkbModifierList* container, void* context, void* inOut, float timeOffset)
{
    int64_t count = container->m_modifiers_m_size;
    for (int64_t i = 0; i < count; ++i) {
        hkbModifierUtils_modify(context, (void*)(container->m_modifiers_m_data[i]), inOut, timeOffset);
    }
}
}   // namespace ns_hkbModifierList_predictiveModify

// @f4 0x141ef0850  Havok/behavior/behavior/modifier/list/hkbModifierList.cpp:131
namespace ns_hkbModifierList_modifySyncInfo {
struct Local
{
    uint64_t unk00;
};

struct hkbBehaviorGraph
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t m_variableBindingSet;
    uint64_t m_cachedBindables_m_data;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t m_userData;
    uint64_t m_name;
    uint64_t unk040;
    uint64_t m_nodeInfo;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t m_syncInfo;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t m_uniqueIdPool_m_data;
    uint64_t unk098;
    uint64_t m_idToStateMachineTemplateMap;
    uint64_t m_mirroredExternalIdMap_m_data;
    uint64_t unk0b0;
    uint64_t m_pseudoRandomGenerator;
    uint64_t m_rootGenerator;
    uint64_t m_data;
    uint64_t m_template;
    uint64_t m_rootGeneratorClone;
    uint64_t m_activeNodes;
    uint64_t m_globalTransitionData;
    uint64_t m_eventIdMap;
    uint64_t m_attributeIdMap;
    uint64_t m_variableIdMap;
    uint64_t m_characterPropertyIdMap;
    uint64_t m_variableValueSet;
    uint64_t m_nodeTemplateToCloneMap;
    uint64_t m_stateListenerTemplateToCloneMap;
    uint64_t m_recentlyCreatedClones_m_data;
    uint64_t unk130;
    uint64_t m_nodePartitionInfo;
    uint64_t unk140;
    uint64_t m_intermediateOutputSizes_m_data;
    uint64_t unk150;
    uint64_t m_jobs_m_data;
    uint64_t unk160;
    uint64_t m_allPartitionMemory_m_data;
    uint64_t unk170;
    uint64_t m_internalToRootVariableIdMap_m_data;
    uint64_t unk180;
    uint64_t m_internalToCharacterCharacterPropertyIdMap_m_data;
    uint64_t unk190;
    uint64_t m_internalToRootAttributeIdMap_m_data;
    uint64_t unk1a0;
    uint16_t m_nextUniqueId;
    uint8_t m_isActive;
    uint8_t m_isLinked;
    uint16_t unk1ac;
    uint8_t flag1ae;
};

struct hkbCharacter
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_nearbyCharacters_m_data;
    uint64_t unk18;
    uint64_t m_userData;
    uint64_t unk28;
    uint64_t m_generatorOutput;
    uint64_t m_name;
    uint64_t m_ragdollDriver;
    uint64_t m_ragdollInterface;
    uint64_t m_characterControllerDriver;
    uint64_t m_footIkDriver;
    uint64_t m_handIkDriver;
    uint64_t m_dockingDriver_m_pntr;
    uint64_t m_aiControlDriver;
    uint64_t m_setup;
    hkbBehaviorGraph* m_behaviorGraph;
};

struct hkbContext
{
    hkbCharacter* inner;
    hkbBehaviorGraph* m_rootBehavior;
};

struct hkbModifierList
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_variableBindingSet;
    uint64_t m_cachedBindables_m_data;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t m_userData;
    uint64_t m_name;
    uint64_t unk40;
    uint64_t m_nodeInfo;
    uint64_t unk50;
    void** m_modifiers_m_data;
    int m_modifiers_m_size;
};

struct hkbModifier
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void getClassType() = 0;
    virtual void deleteThisReferencedObject() = 0;
    virtual void collectBindables() = 0;
    virtual void copyVariablesToMembers() = 0;
    virtual void copyVariableToEnable() = 0;
    virtual void activate() = 0;
    virtual void update() = 0;
    virtual void handleEvent() = 0;
    virtual void deactivate() = 0;
    virtual void getMaxNumChildren() = 0;
    virtual void getChildren() = 0;
    virtual bool isValid(hkbCharacter* inner, Local* local) = 0;
    virtual void precompute() = 0;
    virtual void cloneNode() = 0;
    virtual void createInternalState() = 0;
    virtual void getInternalState() = 0;
    virtual void getInternalStateUser() = 0;
    virtual void setInternalState() = 0;
    virtual void setInternalStateUser() = 0;
    virtual void getActiveEvents() = 0;
    virtual void getActiveVariablesSpecial() = 0;
    virtual void modify() = 0;
    virtual void predictiveModify() = 0;
    virtual void modifySyncInfo(hkbContext* arg2, void* third) = 0;

    uint64_t field08;
    uint64_t m_variableBindingSet;
    uint64_t m_cachedBindables_m_data;
    uint64_t field20;
    uint64_t field28;
    uint64_t m_userData;
    uint64_t m_name;
    uint64_t field40;
    uint64_t m_nodeInfo;
    uint8_t m_enable;
};

hkbModifier* hkbBehaviorGraph_getNodeClone(hkbBehaviorGraph* context, void* element);
void hkStringPtr_ctor(void*);
void hkStringPtr_dtor(void*);

void hkbModifierList_modifySyncInfo(hkbModifierList* self, hkbContext* arg2, void* syncInfo)
{
    int count = self->m_modifiers_m_size;
    for (int index = 0; index < count; ++index)
    {
        void** slot = &self->m_modifiers_m_data[index];

        hkbBehaviorGraph* context = arg2->m_rootBehavior;
        if (!context)
            context = arg2->inner->m_behaviorGraph;
        hkbModifier* object = hkbBehaviorGraph_getNodeClone(context, *slot);

        if (object->m_enable == 0)
            continue;

        Local local;
        hkStringPtr_ctor((void*)&local);

        hkbBehaviorGraph* checkContext = arg2->m_rootBehavior ? arg2->m_rootBehavior : arg2->inner->m_behaviorGraph;
        if (checkContext->flag1ae == 0 || object->isValid(arg2->inner, &local))
            object->modifySyncInfo(arg2, syncInfo);

        hkStringPtr_dtor((void*)&local);
    }
}
}   // namespace ns_hkbModifierList_modifySyncInfo

// @f4 0x141ef0930  Havok/behavior/behavior/modifier/list/hkbModifierList.cpp:154
namespace ns_hkbModifierList_addModifier {
class hkMemoryAllocator;
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;






class hkbModifier : public hkReferencedObject {
public:
    char m_padModifier[88 - sizeof(hkReferencedObject)];
};

class hkbModifierList : public hkbModifier {
public:
    hkArray<hkbModifier*, hkContainerHeapAllocator> m_modifiers;

    void addModifier(hkbModifier* modifier);
};

// src: PC_PDB_2019 0x141ef0930
void hkbModifierList::addModifier(hkbModifier* modifier)
{
    m_modifiers.pushBack(modifier);
    modifier->addReference();
}
}   // namespace ns_hkbModifierList_addModifier

// @f4 0x141ef09b0  Havok/behavior/behavior/modifier/list/hkbModifierList.cpp:37
namespace ns_hkbModifierList_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 0x141ef09b0


// Tells the behavior graph which kind of node this is.
enum hkbNodeType : unsigned char
{
    HKB_NODE_TYPE_MODIFIER_LIST = 0x52
};



class hkbVariableBindingSet;
class hkbBindable : public hkReferencedObject
{
public:
    hkbVariableBindingSet* m_variableBindingSet;        // 0x10
    void* m_bindingData;               // 0x18
    int m_numBindings;                 // 0x20
    int m_bindingCapacityAndFlags;     // 0x24
    bool m_areBindingsFinalized;       // 0x28
};

class hkbNode : public hkbBindable
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag);

    unsigned __int64 m_userData;       // 0x30
    hkStringPtr m_name;                // 0x38
    unsigned short m_id;               // 0x40
    signed char m_cloneState;          // 0x42
    hkbNodeType m_type;                // 0x43
    hkbNodeInfo* m_nodeInfo;                  // 0x48
};

class hkbModifier : public hkbNode
{
public:
    hkbModifier(hkFinishLoadedObjectFlag flag) : hkbNode(flag) {}
};

class hkbModifierList : public hkbModifier
{
public:
    hkbModifierList(hkFinishLoadedObjectFlag flag);

    void* m_modifiers;                 // 0x58
    int m_numModifiers;                // 0x60
    int m_modifiersCapacityAndFlags;   // 0x64
};

hkbModifierList::hkbModifierList(hkFinishLoadedObjectFlag flag)
    : hkbModifier(flag)
{
    // A loaded modifier has to be tagged with its type again.
    if (flag.m_finishing)
        m_type = HKB_NODE_TYPE_MODIFIER_LIST;
}
}   // namespace ns_hkbModifierList_ctor_hkFinishLoadedObjectFlag

// @f4 0x141ef09e0  Havok/common/base/memory/allocator/hkMemoryAllocator.h:187
namespace ns_hkMemoryAllocator_bufAlloc_hkbModifier {
struct hkMemoryAllocator {
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* allocate(uint32_t* size);
};

void* hkMemoryAllocator_bufAlloc_hkbModifier(hkMemoryAllocator* allocator, uint32_t* reqNumInOut)
{
    uint32_t bytes = *reqNumInOut << 3;
    void* result = allocator->allocate(&bytes);
    *reqNumInOut = (int)bytes / 8;
    return result;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkbModifier

// @f4 0x141ef0ad0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkbModifier_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141ef0ad0)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkbModifier_hkContainerHeapAllocator_dtor

// @f4 0x141ef0b40  Havok/behavior/behavior/modifier/list/hkbModifierList.h:26
namespace ns_hkbModifierList_operator_new {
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

void hkbModifierList_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbModifierList_operator_new

// @f4 0x141ef0b70  Havok/behavior/behavior/modifier/list/hkbModifierList.h:26
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbModifierList_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141ef0bc0  Havok/common/base/container/array/hkarray.inl:583
namespace ns_hkArray_hkbModifier_hkContainerHeapAllocator_operator_assign {

extern "C" {
    extern char hkContainerHeapAllocator_s_alloc[];
}

struct hkArray {
    void** m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray& operator=(const hkArray& a);
};

// src: PC_PDB_2019 0x141ef0bc0
hkArray& hkArray::operator=(const hkArray& a) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < a.m_size) {
        if (m_capacityAndFlags >= 0) {
            ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(m_data, cap * (int)sizeof(void*));
        }
        int req = a.m_size * (int)sizeof(void*);
        m_data = (void**)((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufAlloc(req);
        m_capacityAndFlags = req / (int)sizeof(void*);
    }
    int n = a.m_size;
    m_size = n;
    void** dst = m_data;
    void** src = a.m_data;
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return *this;
}
}   // namespace ns_hkArray_hkbModifier_hkContainerHeapAllocator_operator_assign

// @f4 0x141ef0c90
namespace ns_hkbModifierList_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbModifierList_dtor(void* self);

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
    hkbModifierList_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x68 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbModifierList_scalar_deleting_dtor

// @f4 0x141ef0cf0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkbModifier_clearAndDeallocate {
// addr: 0x141505ed0
// src: reasoned name

class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

void hkArrayBase_hkbModifier_clearAndDeallocate(ValueBuffer* buffer, hkMemoryAllocator* alloc)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        alloc->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_hkbModifier_clearAndDeallocate

// @f4 0x141ef0d50  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkbModifier_pushBack {

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

class hkbModifier;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141ef0d50
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkbModifier*>::_pushBack(hkMemoryAllocator& alloc, hkbModifier* const& t);
}   // namespace ns_hkArrayBase_hkbModifier_pushBack

// @f4 0x141ef0db0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkbModifier_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x141ef0db0

extern char hkContainerHeapAllocator_s_alloc[];


class ModifierArray {
public:
    void** m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArray_hkbModifier_hkContainerHeapAllocator_clearAndDeallocate(ModifierArray* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        HeapAllocator* allocator = reinterpret_cast<HeapAllocator*>(hkContainerHeapAllocator_s_alloc);
        allocator->Free(self->m_data,
            (self->m_capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(void*)));
        self->m_data = 0;
        self->m_capacityAndFlags = 0x80000000;
        return;
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_hkbModifier_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141ef0e40  Havok/common/base/container/array/hkarray.inl:119
namespace ns_hkArrayBase_hkbModifier_copyFromArray {
// src: PC_PDB_2019 0x141ef0e40

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void v2();
    virtual void* bufAlloc(int32_t& reqNumBytesInOut);
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase {
    void** m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

hkArrayBase* target(hkArrayBase* self, hkMemoryAllocator& alloc, const hkArrayBase& a) {
    uint32_t capFlags = self->m_capacityAndFlags;
    int32_t cap = static_cast<int32_t>(capFlags & 0x3FFFFFFFu);
    if (cap < a.m_size) {
        if (static_cast<int32_t>(capFlags) >= 0) {
            alloc.blockFree(self->m_data, cap * 8);
        }
        int32_t req = a.m_size * 8;
        self->m_data = static_cast<void**>(alloc.bufAlloc(req));
        self->m_capacityAndFlags = static_cast<uint32_t>(req / 8);
    }
    int32_t n = a.m_size;
    self->m_size = n;
    void** dst = self->m_data;
    void* const* src = a.m_data;
    for (int32_t i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return self;
}
}   // namespace ns_hkArrayBase_hkbModifier_copyFromArray

// @f4 0x141ef0f20  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkbModifier_hkContainerHeapAllocator_pushBack {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& e)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, e);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_hkbModifier_hkContainerHeapAllocator_pushBack
