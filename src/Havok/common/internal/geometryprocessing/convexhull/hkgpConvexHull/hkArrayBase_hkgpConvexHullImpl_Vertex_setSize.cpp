#include "f4_common.h"
#include "hkPlanarPrelude.h"
class hkgpConvexHullImpl { public: struct Vertex; };
struct hkgpConvexHullImpl::Vertex {
    Vertex* m_next;
    Vertex* m_prev;
    hkVector4f m_source;
    int m_x[3];
    float m_scratch;
    int m_refs, m_index;
    Vertex() : m_scratch(0), m_index(-1) {}
};
// src: PC_PDB_2019 0x141826260
template void hkArrayBase<hkgpConvexHullImpl::Vertex>::_setSize(hkMemoryAllocator& alloc, int n);


