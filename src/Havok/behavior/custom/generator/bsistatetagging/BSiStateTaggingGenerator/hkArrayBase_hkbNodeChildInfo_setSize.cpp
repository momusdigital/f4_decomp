#include "f4_common.h"
#include "hkPlanarPrelude.h"
class hkbNode;
struct hkbNodeChildInfo {
    hkbNode* m_node;
    hkbNode* m_nodeClone;
    hkBool m_ignoreEvents, m_reset, m_syncToParent, m_stopped;
    hkbNodeChildInfo() : m_node(0), m_nodeClone(0), m_ignoreEvents(false), m_reset(false), m_syncToParent(false), m_stopped(false) {}
};
// src: PC_PDB_2019 0x14171d380
template void hkArrayBase<hkbNodeChildInfo>::_setSize(hkMemoryAllocator& alloc, int n);
