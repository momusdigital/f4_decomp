// Functions of Havok/behavior/behavior/variables/hkbVariableValueSet in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418deae0  Havok/behavior/behavior/variables/hkbVariableValueSet.cpp:29
namespace ns_hkbVariableValueSet_addObject {
// Adding an object variable to a behavior variable value set: its word value holds the index of the new entry in the
// variant list, and the object is appended (referenced) there. Returns the index of the word value.

// The container heap allocator's static instance (hkContainerHeapAllocator::s_alloc) is not in the symbol map, so the
// arrays reach it through its placeholder. The allocator only decides where memory comes from; the arrays are the
// SDK's hkArray.
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct ContainerHeap
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

struct hkbVariableValue
{
    hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

    hkInt32 m_value;
};

class hkbVariableValueSet : public hkReferencedObject
{
public:
    int addObject(hkReferencedObject* obj);

    hkArray<hkbVariableValue, ContainerHeap> m_wordVariableValues;
    hkArray<hkVector4f, ContainerHeap> m_quadVariableValues;
    hkArray<hkRefVariant, ContainerHeap> m_variantVariableValues;
};

// src: PC_PDB_2019 0x1418deae0
int hkbVariableValueSet::addObject(hkReferencedObject* obj)
{
    const int index = m_wordVariableValues.getSize();
    hkbVariableValue value;
    value.m_value = m_variantVariableValues.getSize();
    m_wordVariableValues.pushBack(value);
    m_variantVariableValues.pushBack(obj);
    return index;
}
}   // namespace ns_hkbVariableValueSet_addObject

// @f4 0x1418dec30  Havok/behavior/behavior/variables/hkbVariableValueSet.cpp:44
namespace ns_hkbVariableValueSet_operator_assign {
// Assigning a behavior variable value set: the word and quad values are copied; the variant values are not shared,
// so the variant array only takes the source's size and every entry is reset to an empty variant.

// The container heap allocator's static instance (hkContainerHeapAllocator::s_alloc) is not in the symbol map, so the
// arrays reach it through its placeholder. The allocator only decides where memory comes from; the arrays are the
// SDK's hkArray.
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct ContainerHeap
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

struct hkbVariableValue
{
    hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

    hkInt32 m_value;
};

class hkbVariableValueSet : public hkReferencedObject
{
public:
    void operator=(const hkbVariableValueSet& valueSet);

    hkArray<hkbVariableValue, ContainerHeap> m_wordVariableValues;
    hkArray<hkVector4f, ContainerHeap> m_quadVariableValues;
    hkArray<hkRefVariant, ContainerHeap> m_variantVariableValues;
};

// src: PC_PDB_2019 0x1418dec30
void hkbVariableValueSet::operator=(const hkbVariableValueSet& valueSet)
{
    m_wordVariableValues = valueSet.m_wordVariableValues;
    m_quadVariableValues = valueSet.m_quadVariableValues;

    hkVariant v;
    v.m_class = 0;
    v.m_object = 0;
    m_variantVariableValues.setSize(valueSet.m_variantVariableValues.getSize(), v);
}
}   // namespace ns_hkbVariableValueSet_operator_assign
