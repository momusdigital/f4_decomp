#include "f4_common.h"
#include "hkPlanarPrelude.h"

namespace hkcdDynamicTree
{
    struct DynamicStoragePtr;

    template <typename Storage>
    struct Tree
    {
        struct SAHBin
        {
            hkArray<void*> m_nodes;
            hkVector4f m_centre;
            hkVector4f m_extent;
            hkVector4f m_spare;
        };
    };
}

// src: PC_PDB_2019 0x141571bf0
template hkResult hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHBin>::_trySetSize(hkMemoryAllocator& alloc, int n);
