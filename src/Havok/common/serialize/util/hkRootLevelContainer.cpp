// Functions of Havok/common/serialize/util/hkRootLevelContainer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "shared/HkReferencedObject.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkClass.h"

// @f4 0x141748c50  Havok/common/serialize/util/hkRootLevelContainer.cpp:28
namespace ns_hkRootLevelContainer_ctor {
// Same code as 0x1400d9fc0 (matched). Original name unknown.
void* hkRootLevelContainer_ctor(void* value)
{
    return value;
}
}   // namespace ns_hkRootLevelContainer_ctor

// @f4 0x141748c60  Havok/common/serialize/util/hkRootLevelContainer.cpp:13
namespace ns_hkRootLevelContainer_NamedVariant_ctor_hkClass {
class hkClass;
struct NamedVariant
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

void hkStringPtr_ctor(void* node);
void hkStringPtr_operator_assign_char(void* node, void* value);
void hkRefVariant_set(void* node, void* text, void* context);
void* hkRefVariant_getClass(void* node);
void* hkClass_getName(void* value);

NamedVariant* hkRootLevelContainer_NamedVariant_ctor_char(NamedVariant* node, void* name, void* object, void* klass)
{
    hkStringPtr_ctor(node);
    hkStringPtr_ctor(&node->unk08);
    node->unk10 = 0;
    hkStringPtr_operator_assign_char(node, name);
    hkRefVariant_set(&node->unk10, object, klass);
    void* parsed = hkRefVariant_getClass(&node->unk10);
    void* converted = 0;
    if (parsed != 0) {
        converted = hkClass_getName(hkRefVariant_getClass(&node->unk10));
    }
    hkStringPtr_operator_assign_char(&node->unk08, converted);
    return node;
}
}   // namespace ns_hkRootLevelContainer_NamedVariant_ctor_hkClass

// @f4 0x141748eb0  Havok/common/serialize/util/hkRootLevelContainer.cpp:32
class hkRootLevelContainer;
namespace hkString { int strCmp(char const *, char const *); }
class hkRootLevelContainer {
public:
    void * findObjectByType(char const * typeName, void const * prevObject) const;
};

uint8_t * hkRefVariant_getClass(uint8_t *);

// src: PC_PDB_2019 0x141748eb0
void * hkRootLevelContainer::findObjectByType(char const * typeName, void const * prevObject) const
{
    uint8_t *self = (uint8_t *)this;
    char * a1 = (char *)typeName;
    uint8_t * a2 = (uint8_t *)prevObject;
    int v1;
    uint8_t *v2;
    char *v3;
    int64_t v4;
    int v5;
    int64_t index;

    v5 = 0;
    index = 0;
    do {
        if ((a2 == (uint8_t *)0x0) || (v5 >= *(int *)(self + 8))) break;
        v5 = v5 + 1;
        v4 = *(int64_t *)self + index;
        index = index + 0x18;
    } while (*(uint8_t **)(v4 + 0x10) != a2);
    for (; v5 < *(int *)(self + 8); v5 = v5 + 1) {
        index = (int64_t)v5 * 0x18;
        v4 = *(int64_t *)self;
        v2 = hkRefVariant_getClass((uint8_t *)(v4 + 0x10 + index));
        if (v2 != (uint8_t *)0x0) {
            v2 = hkRefVariant_getClass((uint8_t *)(v4 + 0x10 + index));
            v3 = ((char *)(((hkClass *)(v2))->getName()));
        }
        else {
            v3 = (char *)(*(uint64_t *)(v4 + 8 + index) & 0xfffffffffffffffe);
        }
        if (v3 != (char *)0x0) {
            v4 = *(int64_t *)self;
            v2 = hkRefVariant_getClass((uint8_t *)(v4 + 0x10 + index));
            if (v2 != (uint8_t *)0x0) {
                v2 = hkRefVariant_getClass((uint8_t *)(v4 + 0x10 + index));
                v3 = ((char *)(((hkClass *)(v2))->getName()));
            }
            else {
                v3 = (char *)(*(uint64_t *)(v4 + 8 + index) & 0xfffffffffffffffe);
            }
            v1 = hkString::strCmp((char const *)(a1), (char const *)(v3));
            if (v1 == 0) {
                return (void *)(*(uint8_t **)(*(int64_t *)self + 0x10 + (int64_t)v5 * 0x18));
            }
        }
    }
    return (void *)((uint8_t *)0x0);
}

// @f4 0x141748fd0  Havok/common/serialize/util/hkRootLevelContainer.cpp:48
namespace ns_hkRootLevelContainer_findObjectByName {
namespace hkString { int strCmp(const char* a, const char* b); }


template <typename T, typename A>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkStringPtr
{
    const char* getCString() const { return (const char*)((uintptr_t)m_stringAndFlag & ~(uintptr_t)1); }
    const char* m_stringAndFlag;
};

class hkRootLevelContainer
{
public:
    struct NamedVariant
    {
        hkStringPtr m_name;         // 0x00
        hkStringPtr m_className;    // 0x08
        void* m_variant;            // 0x10
    };

    void* findObjectByName(const char* objectName, const void* prevObject) const;

    hkArray<NamedVariant, hkContainerHeapAllocator> m_namedVariants;
};

// src: PC_PDB_2019 0x141748fd0
void* hkRootLevelContainer::findObjectByName(const char* objectName, const void* prevObject) const
{
    int i = 0;
    bool done = false;
    while (!done)
    {
        if (!prevObject || i >= m_namedVariants.m_size)
            done = true;
        else
        {
            const NamedVariant& nv = m_namedVariants.m_data[i];
            i++;
            if (nv.m_variant == prevObject)
                done = true;
        }
    }
    for (; i < m_namedVariants.m_size; i++)
    {
        const char* name = m_namedVariants.m_data[i].m_name.getCString();
        if (name && hkString::strCmp(objectName, name) == 0)
            return m_namedVariants.m_data[i].m_variant;
    }
    return 0;
}
}   // namespace ns_hkRootLevelContainer_findObjectByName

// @f4 0x141749080  Havok/common/serialize/util/hkRootLevelContainer.cpp:68
extern uint64_t hkClass_getName(uint64_t);
extern uint64_t hkString_strCmp(uint64_t, uint64_t);

bool hasRootLevelContainer(int64_t top)
{
  uint64_t name;
  int strCmp;

  name = hkClass_getName((uint64_t)(*(uint64_t *)(top + 8)));
  strCmp = (int)hkString_strCmp((uint64_t)(name), (uint64_t)("hkRootLevelContainer"));
  return strCmp == 0;
}

// @f4 0x1417492a0
namespace ns_hkRootLevelContainer_NamedVariant_dtor {
struct NamedVariant;

struct NamedVariant
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    void* m_variant; // +0x10
};

void hkStringPtr_dtor(void*);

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

void hkRootLevelContainer_NamedVariant_dtor(NamedVariant* apArg1)
{
    if (apArg1->m_variant != 0)
    {
        HkRemoveReference(apArg1->m_variant);
    }
    apArg1->m_variant = 0;
    hkStringPtr_dtor(&apArg1->m8);
    hkStringPtr_dtor(apArg1);
}
}   // namespace ns_hkRootLevelContainer_NamedVariant_dtor

// @f4 0x141749310  Havok/common/serialize/util/hkRootLevelContainer.h:47
namespace ns_hkRootLevelContainer_NamedVariant_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);



extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;


void hkRootLevelContainer_NamedVariant_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkRootLevelContainer_NamedVariant_operator_delete

// @f4 0x141749350  Havok/common/base/types/hkRefVariant.inl:29
namespace ns_hkRefVariant_operator_assign_hkRootLevelContainer {
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Slot1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();   // 0x18

    void addReference()
    {
        if (m_memSizeAndFlags)
        {
            long expected;
            long updated;
            do
            {
                expected = *(long*)&m_referenceCount;
                updated = (((expected + 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange((long*)&m_referenceCount, updated, expected) != expected);
        }
    }

    void removeReference()
    {
        if (m_memSizeAndFlags)
        {
            long expected;
            long updated;
            do
            {
                expected = *(long*)&m_referenceCount;
                updated = (((expected - 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange((long*)&m_referenceCount, updated, expected) != expected);
            if ((updated & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    uint16_t m_referenceCount;      // 0x08
    uint16_t m_memSizeAndFlags;     // 0x0a
};

template <class T>
class hkRefPtr
{
public:
    T* m_pntr;
};

class hkRefVariant : public hkRefPtr<hkReferencedObject>
{
public:
    void operator=(const hkRefVariant& other);
};

// src: PC_PDB_2019 0x141749350
void hkRefVariant::operator=(const hkRefVariant& other)
{
    if (this != &other)
    {
        hkReferencedObject* newObject = other.m_pntr;
        if (newObject)
            newObject->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = newObject;
    }
}
}   // namespace ns_hkRefVariant_operator_assign_hkRootLevelContainer

// @f4 0x141749400
namespace ns_hkRootLevelContainer_NamedVariant_scalar_deleting_dtor {
struct NamedVariant;
struct Object2;
struct hkMemoryAllocator;

struct NamedVariant
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    void* m_variant; // +0x10
};

struct Object2
{
    uint8_t pad0[0x58];
    hkMemoryAllocator* m58; // +0x58
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree(NamedVariant*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
void hkStringPtr_dtor(void*);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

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

NamedVariant* hkRootLevelContainer_NamedVariant_scalar_deleting_dtor(NamedVariant* apArg1, int apArg2)
{
    if (apArg1->m_variant != 0)
    {
        HkRemoveReference(apArg1->m_variant);
    }
    apArg1->m_variant = 0;
    hkStringPtr_dtor(&apArg1->m8);
    hkStringPtr_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Object2* result3 = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result3->m58->blockFree(apArg1, 0x18);
    }
    return apArg1;
}
}   // namespace ns_hkRootLevelContainer_NamedVariant_scalar_deleting_dtor

// @f4 0x141749780  Havok/common/serialize/util/hkRootLevelContainer.inl:51
namespace ns_hkRootLevelContainer_NamedVariant_getTypeName {
void* hkRefVariant_getClass(void* arg);
void* hkClass_getName(void* arg);

struct NamedVariant {
    uint64_t m_name;
    uint64_t m_className;
    uint64_t m_variant;
    void* getTypeName();
};

void* NamedVariant::getTypeName()
{
    if (hkRefVariant_getClass(&m_variant) != 0) {
        void* result = hkRefVariant_getClass(&m_variant);
        return hkClass_getName(result);
    }
    return (void*)(m_className & 0xfffffffffffffffeULL);
}
}   // namespace ns_hkRootLevelContainer_NamedVariant_getTypeName

// @f4 0x141749900  Havok/common/serialize/util/hkRootLevelContainer.inl:37
namespace ns_hkRootLevelContainer_NamedVariant_set_hkClass {
class hkClass;
void hkStringPtr_operator_assign_char(void* self, void* arg);
void hkRefVariant_set(void* self, void* a, void* b);
void* hkRefVariant_getClass(void* self);
void* hkClass_getName(void* self);

struct NamedVariant {
    void* m_name;
    void* m_className;
    char unk10[0x10];
    void set(void* a, void* b, void* c);
};

void NamedVariant::set(void* name, void* object, void* klass)
{
    hkStringPtr_operator_assign_char(this, name);
    hkRefVariant_set(&unk10, object, klass);
    void* result = hkRefVariant_getClass(&unk10);
    if (result != 0) {
        result = hkClass_getName(hkRefVariant_getClass(&unk10));
    }
    hkStringPtr_operator_assign_char(&m_className, result);
}
}   // namespace ns_hkRootLevelContainer_NamedVariant_set_hkClass

// @f4 0x142ae17f0  Havok/common/serialize/util/hkRootLevelContainer.cpp:73
extern unsigned char register_hasRootLevelContainer[];
void hasRootLevelContainer();
void hkContentPredicate_ctor(void*, int, const char*, void (*)());

void init_register_hasRootLevelContainer()
{
    hkContentPredicate_ctor(register_hasRootLevelContainer, 0x14, "hasRootLevelContainer", hasRootLevelContainer);
}
