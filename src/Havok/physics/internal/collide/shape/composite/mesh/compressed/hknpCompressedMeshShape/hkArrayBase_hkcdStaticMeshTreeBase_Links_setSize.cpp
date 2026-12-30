#include "hkPlanarPrelude.h"
class hkcdStaticMeshTreeBase {
public:
    struct Edge {unsigned int m_key:30;unsigned int m_idx:2;Edge():m_key(0x3fffffff),m_idx(3){}};
    struct Links {Edge m_links[3];};
};
// src: PC_PDB_2019 0x1415db610
template void hkArrayBase<hkcdStaticMeshTreeBase::Links>::_setSize(hkMemoryAllocator& alloc,int n);
