// Functions of Havok/common/scenedata/attributes/hkxAttributeHolder in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "fields/hkxAttributeHolder.h"

// @f4 0x141a87980  Havok/common/scenedata/attributes/hkxAttributeHolder.cpp:25
extern uint64_t hkString_strCasecmp(uint64_t, uint64_t);

uint64_t * hkxAttributeHolder_findAttributeGroupByName(int64_t self,int64_t name)
{
  int value1;
  uint64_t value2;
  int index;
  int64_t index2;
  uint64_t *value5;

  if (name == 0) {
    return (uint64_t *)0x0;
  }
  index = 0;
  if (0 < ((fields::hkxAttributeHolder *)self)->m_attributeGroups_m_size) {
    index2 = 0;
    do {
      value5 = (uint64_t *)(*(int64_t *)&((fields::hkxAttributeHolder *)self)->m_attributeGroups_m_data + index2);
      value2 = *value5 & 0xfffffffffffffffe;
      if ((value2 != 0) && (value1 = (int)hkString_strCasecmp((uint64_t)(value2), (uint64_t)(name)), value1 == 0)) {
        return value5;
      }
      index = index + 1;
      index2 = index2 + 0x18;
    } while (index < ((fields::hkxAttributeHolder *)self)->m_attributeGroups_m_size);
  }
  return (uint64_t *)0x0;
}

// @f4 0x141a87cc0  Havok/common/scenedata/attributes/hkxAttributeGroup.h:35
namespace ns_hkxAttributeGroup_ctor_hkxAttributeHolder {
struct hkxAttributeGroup;

struct hkxAttributeGroup
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    int m10; // +0x10
    unsigned int m14; // +0x14
};

void hkStringPtr_ctor(void*, void*);
void hkxAttributeGroup_operator_assign(void*, void*);

void* hkxAttributeGroup_ctor_hkxAttributeHolder(hkxAttributeGroup* apArg1, void* other)
{
    hkStringPtr_ctor(apArg1, other);
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    apArg1->m14 = 0x80000000;
    hkxAttributeGroup_operator_assign(apArg1, other);
    return apArg1;
}
}   // namespace ns_hkxAttributeGroup_ctor_hkxAttributeHolder

// @f4 0x141a87d00  Havok/common/base/container/array/hkarray.inl:583
// src: PC_PDB_2019 0x141a87d00
// Havok array copy assignment for one attribute group per element.

extern "C" {
void hkStringPtr_ctor(void* apStringPtr);
void hkxAttributeGroup_dtor(void* apGroup);
void hkxAttributeGroup_operator_assign(void* apDest, const void* apSource);
}

class hkxAttribute;
class hkxAttributeGroup
{
public:
    void* mName;                        // 0x00 (a string pointer)
    hkxAttribute* mAttributes;                  // 0x08
    int mCount;                         // 0x10
    int mFlags;                         // 0x14

    hkxAttributeGroup(const hkxAttributeGroup& a)
    {
        hkStringPtr_ctor(this);
        mAttributes = 0;
        mCount = 0;
        mFlags = 0x80000000u;
        hkxAttributeGroup_operator_assign(this, &a);
    }

    hkxAttributeGroup& operator=(const hkxAttributeGroup& a)
    {
        hkxAttributeGroup_operator_assign(this, &a);
        return *this;
    }

    ~hkxAttributeGroup()
    {
        hkxAttributeGroup_dtor(this);
    }
};

typedef hkArray<hkxAttributeGroup, hkContainerHeapAllocator> AttributeArray;

AttributeArray* hkArray_hkxAttributeGroup_hkContainerHeapAllocator_operator_assign(AttributeArray* pThis, const AttributeArray& a)
{
    *pThis = a;
    return pThis;
}

// @f4 0x141a87e50  Havok/common/base/container/array/hkarray.inl:76
struct HashSlot;
struct HashTable;

struct LocalHashSlot
{
    uint32_t value;
};

struct LocalHashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot*, void*, HashTable*, int, int);

LocalHashSlot* hkArrayBase_hkxAttributeGroup_reserve(LocalHashTable* table, LocalHashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(reinterpret_cast<HashSlot*>(slot), key, reinterpret_cast<HashTable*>(table), capacity, 0x18);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}

// @f4 0x141a87ea0  Havok/common/base/container/array/hkarray.inl:99
void hkxAttributeGroup_operator_assign(unsigned __int64, unsigned __int64);

void hkArrayBase_hkxAttributeGroup_copy(unsigned __int64 apArg1, unsigned __int64 apArg2, int apArg3)
{
    if (apArg3 > 0)
    {
        unsigned __int64 cur = apArg1;
        unsigned __int64 cur2 = (unsigned int)apArg3;
        do
        {
            hkxAttributeGroup_operator_assign(cur, (apArg2 - apArg1) + cur);
            cur = cur + 0x18;
            cur2 = cur2 - 1;
        } while ((cur2) != 0);
    }
}
