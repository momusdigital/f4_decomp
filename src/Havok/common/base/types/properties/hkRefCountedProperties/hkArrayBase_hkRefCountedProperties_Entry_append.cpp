extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
#define s_alloc hkContainerHeapAllocator_s_alloc
#include "hkPlanarPrelude.h"

namespace hkRefCountedProperties
{
struct Entry
{
    hkRefPtr<hkReferencedObject> m_object;
    unsigned short m_key;
    unsigned short m_flags;
};
}

// src: PC_PDB_2019 0x1414d7e30
template void hkArrayBase<hkRefCountedProperties::Entry>::_append(hkMemoryAllocator &, hkRefCountedProperties::Entry const *, int);
