// Functions of Havok/behavior/behavior/condition/expression/hkbExpressionCondition in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "shared/hkStringMapOperations.h"

// @f4 0x1419b0560  Havok/behavior/behavior/condition/expression/hkbExpressionCondition.cpp:18
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    void* m18; // +0x18
};

extern unsigned char hkbExpressionCondition_vftable[];
void hkStringPtr_ctor(void*);

void* hkbExpressionCondition_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = hkbExpressionCondition_vftable;
    hkStringPtr_ctor(&apArg1->m10);
    apArg1->m18 = 0;
    return apArg1;
}

// @f4 0x1419b0690  Havok/behavior/behavior/condition/expression/hkbExpressionCondition.cpp:27
namespace ns_hkbExpressionCondition_compile {
extern hkContainerTempAllocator::Allocator hkContainerTempAllocator_s_alloc;
inline hkMemoryAllocator &getTempAllocator() throw() { return hkContainerTempAllocator_s_alloc; }
extern const char str_empty[], str_empty_25[], str_empty_12[];

class StrBuf;
extern void hkStringBuf_ctor_hkStringPtr(StrBuf *self, const hkStringPtr &s) throw();
extern unsigned int hkStringBuf_replace_2(StrBuf *self, const char *from, const char *to, int rtype) throw();
class StrBuf {
public:
  StrBuf() throw() {
    m_data = m_inplace;
    m_capacityAndFlags = 0x80000080;
    m_size = 1;
    m_inplace[0] = 0;
  }
  explicit StrBuf(const hkStringPtr &s) throw() { hkStringBuf_ctor_hkStringPtr(this, s); }
  ~StrBuf() throw() {
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
      getTempAllocator().bufFree(m_data, m_capacityAndFlags & 0x3fffffff);
    }
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
  }
  const char *cString() const throw() { return m_data; }
  char *m_data;
  int m_size;
  int m_capacityAndFlags;
  char m_inplace[128];
};

template <class Ops, class A> class hkCachedHashMap {
public:
  hkCachedHashMap(Ops ops) throw();
  ~hkCachedHashMap() throw();
  void insert(hkUlong key, hkUlong val) throw();
  hkUlong m_pad[3];
};
template <class V, class A> class hkStringMap {
public:
  hkStringMap() throw() : m_map(hkStringMapOperations()) {}
  void insert(const char *key, V val) throw() { m_map.insert((hkUlong)key, (hkUlong)val); }
  hkCachedHashMap<hkStringMapOperations, A> m_map;
};

extern bool hkbCompiledExpressionSet_addExpression(void *self, const char *expression, void *varNameToIdMap, void *characterPropertyNameToIdMap,
                          StrBuf &errorStr) throw();

class hkbCompiledExpressionSet : public hkReferencedObject {
public:
  __forceinline void *operator new(hk_size_t nbytes) throw() {
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
  }
  hkbCompiledExpressionSet() throw();
  bool addExpression(const char *expression, hkStringMap<int, hkContainerHeapAllocator> *varNameToIdMap,
                     hkStringMap<int, hkContainerHeapAllocator> *characterPropertyNameToIdMap, StrBuf &errorStr) throw() {
    return hkbCompiledExpressionSet_addExpression(this, expression, varNameToIdMap, characterPropertyNameToIdMap, errorStr);
  }
  char m_pad[0x38 - 0x10];
};

struct hkbBehaviorGraphStringData {
  char m_pad[0x30];
  hkArray<hkStringPtr> m_variableNames;
  hkArray<hkStringPtr> m_characterPropertyNames;
};
struct hkbBehaviorGraphData {
  char m_pad[0x68];
  hkbBehaviorGraphStringData *m_stringData;
};
class hkbBehaviorGraph {
public:
  char m_pad[0xc8];
  hkbBehaviorGraphData *m_data;
};
class hkbContext {
public:
  char m_pad[0x10];
  hkbBehaviorGraph *m_behavior;
};

class hkbExpressionCondition : public hkReferencedObject {
public:
  void compile(const hkbContext &context) throw();
  hkStringPtr m_expression;
  hkRefPtr<hkbCompiledExpressionSet> m_compiledExpressionSet;
};

// src: PC_PDB_2019 0x1419b0690
void hkbExpressionCondition::compile(const hkbContext &context) throw() {
  if (m_compiledExpressionSet == 0) {
    m_compiledExpressionSet.setAndDontIncrementRefCount(new hkbCompiledExpressionSet());
    hkStringMap<int, hkContainerHeapAllocator> varNameToIdMap;
    hkStringMap<int, hkContainerHeapAllocator> characterPropertyNameToIdMap;
    const hkbBehaviorGraphData *data = context.m_behavior->m_data;
    if (data) {
      const hkbBehaviorGraphStringData *stringData = data->m_stringData;
      const int numVariables = stringData->m_variableNames.getSize();
      for (int i = 0; i < numVariables; i++)
        varNameToIdMap.insert(stringData->m_variableNames[i].cString(), i);
      const int numProperties = stringData->m_characterPropertyNames.getSize();
      for (int i = 0; i < numProperties; i++)
        characterPropertyNameToIdMap.insert(stringData->m_characterPropertyNames[i].cString(), i);
    }
    StrBuf expression(m_expression);
    hkStringBuf_replace_2(&expression, str_empty_25, str_empty, 1);
    hkStringBuf_replace_2(&expression, str_empty_12, str_empty, 1);
    StrBuf errorStr;
    m_compiledExpressionSet->addExpression(expression.cString(), &varNameToIdMap, &characterPropertyNameToIdMap,
                                           errorStr);
  }
}
}   // namespace ns_hkbExpressionCondition_compile

// @f4 0x1419b0970  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkbCompiledExpressionSet_dtor {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hkbCompiledExpressionSet_dtor

// @f4 0x1419b09e0  Havok/behavior/behavior/utils/hkbCompiledExpressionSet.h:32
namespace ns_hkbCompiledExpressionSet_operator_new_hkbExpressionCondition {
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

void hkbCompiledExpressionSet_operator_new_hkbExpressionCondition(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbCompiledExpressionSet_operator_new_hkbExpressionCondition

// @f4 0x1419b0a10  Havok/behavior/behavior/condition/hkbCondition.h:25
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbCondition_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x1419b0a60  Havok/behavior/behavior/condition/expression/hkbExpressionCondition.h:25
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbExpressionCondition_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x1419b0ad0
namespace ns_hkbCondition_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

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
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbCondition_scalar_deleting_dtor

// @f4 0x1419b0b30
namespace ns_hkbExpressionCondition_scalar_deleting_dtor {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;




extern void hkbExpressionCondition_dtor(hkReferencedObject* self);

void* hkbExpressionCondition_scalar_deleting_dtor(hkReferencedObject* self, unsigned int flags)
{
    hkbExpressionCondition_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x20);
    }
    return self;
}
}   // namespace ns_hkbExpressionCondition_scalar_deleting_dtor

// @f4 0x1419b0b90  Havok/behavior/behavior/condition/hkbCondition.h:37
struct hkbCondition
{
    bool hkbCondition_requiresLua();
};

bool hkbCondition::hkbCondition_requiresLua()
{
    return false;
}

// @f4 0x1419b0ba0  Havok/common/base/types/hkrefptr.inl:139
namespace ns_hkRefPtr_hkbCompiledExpressionSet_setAndDontIncrementRefCount {

struct Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x1419b0ba0
template <>
void hkRefPtr<Obj>::setAndDontIncrementRefCount(Obj* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkbCompiledExpressionSet_setAndDontIncrementRefCount
