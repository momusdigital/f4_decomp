// Functions of Havok/behavior/behavior/node/hkbNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkbBindableCollector.h"
#include "types/hkbNodeInfo.h"

// @f4 0x1418bb520  Havok/behavior/behavior/node/hkbNode.cpp:21
namespace ns_hkbNode_ctor_hkbNodeType {
// addr: 0x1418bb520
// src: reasoned constructor sequence

extern void* hkbNode_vftable[];

void* hkStringPtr_ctor(void* self);

struct hkReferencedObject
{
    hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}
    uint32_t m_memSizeAndRefCount;   // 08
};

struct hkArray
{
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    void* m_data;                // 00
    int32_t m_size;              // 08
    uint32_t m_capacityAndFlags; // 0C
};

struct hkbBindable : public hkReferencedObject
{
    hkbBindable() : m_variableBindingSet(0), m_areBindablesCached(false), m_hasEnableChanges(false) {}
    void* m_variableBindingSet;          // 10
    hkArray m_cachedBindables; // 18
    bool m_areBindablesCached;           // 28
    bool m_hasEnableChanges;             // 29
};


struct hkbNodeVtbl
{
    void* vtable;                    // 00
};

class hkbNodeInfo;
struct hkbNode
{
    hkbNode(int nodeType);
    void* vtable;                    // 00
    hkbBindable m_base;    // 08
    uint64_t m_userData;             // 30
    const char* m_name;              // 38
    uint16_t m_id;                   // 40
    uint8_t m_cloneState;            // 42
    uint8_t m_type;                  // 43
    hkbNodeInfo* m_nodeInfo;                // 48
};

hkbNode::hkbNode(int nodeType)
{
    vtable = hkbNode_vftable;
    m_userData = 0;
    hkStringPtr_ctor(&m_name);
    m_id = 0;
    m_cloneState = 0;
    m_type = (uint8_t)nodeType;
    m_nodeInfo = 0;
}
}   // namespace ns_hkbNode_ctor_hkbNodeType

// @f4 0x1418bb680  Havok/behavior/behavior/node/hkbNode.cpp:52
struct Object;

struct Object
{
    uint8_t pad0[0x43];
    unsigned char m43; // +0x43
};


bool hkbNode_isValid(Object* apArg1)
{
    return (apArg1->m43 != 0);
}

// @f4 0x1418bb690  Havok/behavior/behavior/node/hkbNode.cpp:57
class hkbBehaviorGraph;

struct hkTypeInfoRegistryLike {
  virtual void slot0();
  virtual void slot1();
  virtual void slot2();
  virtual void slot3();
  virtual void slot4();
  virtual void finishLoadedObjectWithName(void *object, const char *name);
};
struct hkVtableClassRegistryLike {
  virtual void slot0();
  virtual void slot1();
  virtual void slot2();
  virtual void slot3();
  virtual void slot4();
  virtual void slot5();
  virtual const hkClass *getClassFromVirtualInstance(const void *object) const;
};
struct hkBuiltinTypeRegistryLike {
  virtual void slot0();
  virtual void slot1();
  virtual void slot2();
  virtual void slot3();
  virtual hkTypeInfoRegistryLike *getTypeInfoRegistry();
  virtual void slot5();
  virtual hkVtableClassRegistryLike *getVtableClassRegistry();
};
extern hkBuiltinTypeRegistryLike *hkSingleton_hkBuiltinTypeRegistry_s_instance;

extern int hkClass_getObjectSize(const hkClass *self);
extern const char *hkClass_getName(const hkClass *self);
extern hkStringPtr &hkStringPtr_operator_assign(hkStringPtr *self, const hkStringPtr &string);
extern void hkString_memCpy(void *dst, const void *src, int n);

class hkbBindable : public hkReferencedObject {
public:
  hkReferencedObject *m_variableBindingSet;
  char m_bindablePad[0x18];
};

class hkbNode : public hkbBindable {
public:
  virtual hkbNode *cloneNode(hkbBehaviorGraph &rootBehavior) const;
  hkUlong m_userData;
  hkStringPtr m_name;
  hkUint16 m_id;
  mutable char m_cloneState;
  unsigned char m_type;
};

// src: PC_PDB_2019 0x1418bb690
hkbNode *hkbNode::cloneNode(hkbBehaviorGraph &rootBehavior) const
{
  const hkClass *klass = hkSingleton_hkBuiltinTypeRegistry_s_instance->getVtableClassRegistry()->getClassFromVirtualInstance(this);
  const int size = hkClass_getObjectSize(klass);
  hkbNode *clone = reinterpret_cast<hkbNode *>(hkMemHeapBlockAlloc<char>(size));
  hkString_memCpy(clone, this, size);
  hkSingleton_hkBuiltinTypeRegistry_s_instance->getTypeInfoRegistry()->finishLoadedObjectWithName(clone, hkClass_getName(klass));
  clone->setMemorySizeFlagsAndReferenceCount((short)size, 1);
  clone->m_cloneState = 2;
  m_cloneState = 1;
  if (m_variableBindingSet)
    m_variableBindingSet->addReference();
  *reinterpret_cast<void **>(&clone->m_name) = 0;
  hkStringPtr_operator_assign(&clone->m_name, m_name);
  return clone;
}

// @f4 0x1418bb7b0  Havok/behavior/behavior/node/hkbNode.cpp:145
struct Obj
{
    void* hkbNode_createInternalState();
};

void* Obj::hkbNode_createInternalState()
{
    return 0;
}

// @f4 0x1418bb7c0  Havok/behavior/behavior/node/hkbNode.cpp:150
extern void *hkbNode_BoundVariablesCollector_vftable;

struct CollectorContext
{
    void *vtable;
    void *target;
};

struct BehaviorNode
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(CollectorContext *context);
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0(void *target);
};

void hkbNode_getActiveVariables(BehaviorNode *node, void *target)
{
    CollectorContext context;
    context.vtable = &hkbNode_BoundVariablesCollector_vftable;
    context.target = target;

    node->unk20(&context);
    node->unkb0(target);
}

// @f4 0x1418bb810  Havok/behavior/behavior/node/hkbNode.cpp:161
namespace ns_hkbNode_BoundVariablesCollector_collectBindable {
// The interface of a Havok memory allocator.
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;







// The bindings of a node's members to behavior variables.
class hkbVariableBindingSet : public hkReferencedObject {
public:
    struct Binding {
        enum BindingType { BINDING_TYPE_VARIABLE = 0, BINDING_TYPE_CHARACTER_PROPERTY = 1 };

        const char* m_memberPath;
        const void* m_memberClass;
        int m_offsetInObjectPlusOne;
        int m_arrayIndexPlusOne;
        int m_rootVariableIndex;
        int m_variableIndex;
        signed char m_bitIndex;
        signed char m_bindingType;
        unsigned char m_memberType;
        signed char m_variableType;
        signed char m_flags;
    };

    hkArray<Binding, hkContainerHeapAllocator> m_bindings;
};

// An object whose members can be bound to behavior variables.
class hkbBindable : public hkReferencedObject {
public:
    hkbVariableBindingSet* m_variableBindingSet;
};


class hkbNode {
public:
    // Collects the indices of the variables bound by the bindables it is shown.
    class BoundVariablesCollector : public hkbBindableCollector {
    public:
        virtual void collectBindable(hkbBindable* bindable);

        hkPointerMap<int, bool, hkContainerHeapAllocator>* m_variablesMap;
    };
};

// Adds the index of every variable that a bindable's variable bindings read to the map.
// src: PC_PDB_2019 0x1418bb810
void hkbNode::BoundVariablesCollector::collectBindable(hkbBindable* bindable)
{
    hkbVariableBindingSet* variableBindingSet = bindable->m_variableBindingSet;
    if (variableBindingSet) {
        const int numBindings = variableBindingSet->m_bindings.getSize();
        for (int i = 0; i < numBindings; i++) {
            hkbVariableBindingSet::Binding& binding = variableBindingSet->m_bindings[i];
            if (binding.m_bindingType == hkbVariableBindingSet::Binding::BINDING_TYPE_VARIABLE) {
                m_variablesMap->insert(binding.m_variableIndex, true);
            }
        }
    }
}
}   // namespace ns_hkbNode_BoundVariablesCollector_collectBindable

// @f4 0x1418bb890  Havok/behavior/behavior/node/hkbNode.cpp:44
namespace ns_hkbNode_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 0x1418bb890 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkFinishLoadedObjectFlag { public: int unk00; };

extern char hkbNode_vftable[];

void* hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* self, hkFinishLoadedObjectFlag);

class hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag);

    void* vtable00;
    uint8_t pad08[0x10];
    uint64_t m_cachedBindables_m_data;   // 18
    uint32_t m_cachedBindables_m_size;   // 20
    uint32_t m_cachedBindables_m_capacityAndFlags;   // 24
    uint8_t pad28[0x8];
    unsigned __int64 m_userData;   // 30
    uint8_t m_name[0x8];   // 38 hkStringPtr
    unsigned short m_id;   // 40
    uint8_t m_cloneState[0x1];   // 42 hkEnum<enum hkbNode::CloneState,signed char>
    uint8_t m_type[0x5];   // 43 hkEnum<enum hkbNodeType,unsigned char>
    hkbNodeInfo* m_nodeInfo;   // 48
};

hkbNode::hkbNode(hkFinishLoadedObjectFlag flag)
{
    m_cachedBindables_m_capacityAndFlags = (uint32_t)0x80000000;
    m_cachedBindables_m_data = 0;
    m_cachedBindables_m_size = 0;
    ((void**)this)[0] = hkbNode_vftable;
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(&m_name, flag);
    if (flag.unk00) {
        *(uint8_t*)((uint8_t*)this + 0x43) = 0;
    }
}
}   // namespace ns_hkbNode_ctor_hkFinishLoadedObjectFlag

// @f4 0x1418bb8e0  Havok/common/base/memory/router/hkMemoryRouter.h:320
namespace ns_hkAllocateChunk_void {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkAllocateChunk_void(uint32_t numberOfObjects)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(numberOfObjects));
  return;
}
}   // namespace ns_hkAllocateChunk_void

// @f4 0x1418bb9a0  Havok/behavior/behavior/node/hkbNode.h:423
namespace ns_hkbNode_BoundVariablesCollector_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);



extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;



class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkbNode_BoundVariablesCollector_operator_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkbNode_BoundVariablesCollector_operator_delete

// @f4 0x1418bba00
namespace ns_hkbNode_BoundVariablesCollector_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkbBindableCollector_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hkbNode_BoundVariablesCollector_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hkbBindableCollector_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x10));
  }
  return argument1;
}
}   // namespace ns_hkbNode_BoundVariablesCollector_scalar_deleting_dtor
