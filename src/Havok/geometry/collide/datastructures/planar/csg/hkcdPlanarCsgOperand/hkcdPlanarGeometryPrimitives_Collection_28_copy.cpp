#include "hkPlanarPrelude.h"

namespace hkcdPlanarGeometryPrimitives
{
template <int N> class Collection : public hkReferencedObject
{
public:
    hkArray<int> m_storage;
    unsigned int m_primaryBitmap;
    unsigned int m_secondaryBitmaps[26];
    unsigned int m_freeBlocks[26][32];
    void copy(const Collection& other);
};

// src: PC_PDB_2019 0x141f03fc0
template <> void Collection<28>::copy(const Collection& other)
{
    m_storage.setSize(0);
    m_storage.append(other.m_storage.begin(), other.m_storage.getSize());
    m_primaryBitmap = other.m_primaryBitmap;
    for (int i = 0; i < 26; ++i)
    {
        m_secondaryBitmaps[i] = other.m_secondaryBitmaps[i];
        for (int j = 0; j < 32; ++j)
            m_freeBlocks[i][j] = other.m_freeBlocks[i][j];
    }
}
}
