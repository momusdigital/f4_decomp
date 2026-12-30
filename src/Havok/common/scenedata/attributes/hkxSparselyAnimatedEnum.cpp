// Functions of Havok/common/scenedata/attributes/hkxSparselyAnimatedEnum in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <new>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141ab84f0  Havok/common/scenedata/attributes/hkxSparselyAnimatedEnum.cpp:12
namespace ns_hkxEnum_getNameOfValue {


struct hkResult
{
    hkResult() : m_enum(HK_SUCCESS) {}
    hkResult(hkResultEnum value) : m_enum(value) {}
    hkResult(const hkResult& other) : m_enum(other.m_enum) {}

    hkResultEnum m_enum;
};


class hkStringPtr
{
public:
    const char* cString() const { return (const char*)(m_stringAndFlag & ~(unsigned __int64)1); }
private:
    unsigned __int64 m_stringAndFlag;
};

struct hkxEnumItem
{
    int m_value;          // 0x00
    int m_unknown04;      // 0x04
    hkStringPtr m_name;   // 0x08
};

template <typename T, typename A>
class hkArray
{
public:
    T* m_data;    // 0x00
    int m_size;   // 0x08
    int m_capacity; // 0x0c
};

class hkxEnum : public hkReferencedObject
{
public:
    // src: PC_PDB_2019 0x141ab84f0
    hkResult getNameOfValue(int val, const char** name) const;
private:
    hkArray<hkxEnumItem, hkContainerHeapAllocator> m_items; // 0x10
};

hkResult hkxEnum::getNameOfValue(int val, const char** name) const
{
    for (int i = 0; i < m_items.m_size; ++i)
    {
        if (m_items.m_data[i].m_value == val)
        {
            *name = m_items.m_data[i].m_name.cString();
            return HK_SUCCESS;
        }
    }
    return HK_FAILURE;
}
}   // namespace ns_hkxEnum_getNameOfValue

// @f4 0x141ab8560  Havok/common/scenedata/attributes/hkxSparselyAnimatedEnum.cpp:25


namespace hkString
{
    int strCasecmp(const char* string1, const char* string2);
}





class hkxEnum : public hkReferencedObject
{
public:
    struct Item
    {
        int         m_value;
        hkStringPtr m_name;
    };

    hkResult getValueOfName(const char* name, int* val) const;

    hkArray<Item, hkContainerHeapAllocator> m_items;
};

// src: PC_PDB_2019 0x141ab8560
hkResult hkxEnum::getValueOfName(const char* name, int* val) const
{
    for (int i = 0; i < m_items.getSize(); i++)
    {
        if (hkString::strCasecmp(name, m_items[i].m_name) == 0)
        {
            *val = m_items[i].m_value;
            return HK_SUCCESS;
        }
    }
    return HK_FAILURE;
}
