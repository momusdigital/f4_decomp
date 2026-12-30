#include "f4_common.h"
#include "hkPlanarPrelude.h"

namespace hkcdDynamicTree
{
    struct DynamicStorage32;

    template <typename Storage>
    struct Tree
    {
        struct SAHBin
        {
            hkArray<unsigned int> m_nodes;
            hkVector4f m_centre;
            hkVector4f m_extent;
            hkVector4f m_spare;
        };
    };
}

// src: PC_PDB_2019 0x14168e930
template hkResult hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHBin>::_trySetSize(hkMemoryAllocator& alloc, int n);
