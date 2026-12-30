#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <string.h>
namespace hkcdStaticTree {
class DynamicStorage6;
struct Codec3Axis6;
template<class Storage> class Tree {
public:
    struct Slot {
        hkAabb m_aabb;
        hkPadSpu<int> m_index;
        Slot& operator=(const Slot& other) {
            m_aabb=other.m_aabb;
            m_index=other.m_index;
            return *this;
        }
    };
    struct NodeContext : public Slot {
        const Codec3Axis6* m_node;
        NodeContext(const NodeContext& other) {
            hkString::memCpy16(this,&other,sizeof(NodeContext)/16);
        }
        NodeContext& operator=(const NodeContext& other) {
            m_aabb=other.m_aabb;
            m_index=other.m_index;
            m_node=other.m_node;
            return *this;
        }
    };
};
}
namespace hkMath {

// src: PC_PDB_2019 0x141684c10
template<> void swap<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext>(
    hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& x,
    hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& y) {
    hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext t(x);
    x=y; y=t;
}
}
