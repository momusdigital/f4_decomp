// Functions of Havok/common/scenedata/classes/reflections/hkxSparselyAnimatedEnumReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141ab8c40
#pragma push_macro("HKBASE")
namespace ns_hkxEnum_dtor {
// src: PC_PDB_2019 0x141ab8c40
#define HKBASE
struct Allocator
{
    struct VTable
    {
        void* slots[4];
        void (*bufFree)(Allocator* self, void* p, int numBytes); // +0x20
    };
    VTable* vtbl;
};
extern Allocator hkContainerHeapAllocator_s_alloc; // hkContainerHeapAllocator::s_alloc


class HKBASE hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class HKBASE hkReferencedObject : public hkBaseObject
{
public:
    virtual ~hkReferencedObject() {}
    virtual void V1();
    virtual void V2();
    virtual void deleteThisReferencedObject() const; // slot 3
    void removeReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            long updated;
            for (;;)
            {
                long old = m_countAndSize;
                updated = ((old - 1) ^ old) & 0xFFFF ^ old;
                if (_InterlockedCompareExchange(&m_countAndSize, updated, old) == old)
                    break;
            }
            if ((unsigned short)updated == 0)
                deleteThisReferencedObject();
        }
    }
    union
    {
        mutable long m_countAndSize;
        struct
        {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};



class __declspec(novtable) hkxEnum : public hkReferencedObject
{
public:
    struct Item
    {
        int m_value;
        hkStringPtr m_name;
    };
    virtual ~hkxEnum();
    hkArray<Item> m_items; // +0x10
};

hkxEnum::~hkxEnum()
{
}
}   // namespace ns_hkxEnum_dtor
#pragma pop_macro("HKBASE")
