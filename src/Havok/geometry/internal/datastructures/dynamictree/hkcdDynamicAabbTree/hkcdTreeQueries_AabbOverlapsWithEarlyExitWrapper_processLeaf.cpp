#include "f4_common.h"
#include "hkPlanarPrelude.h"

namespace hkcdDynamicTree {

struct DynamicStorage32
{
    struct Node
    {
        hkAabb m_aabb;
        hkUint32 m_parent;
        hkUint32 m_left;
        hkUint32 m_leafData;
    };
};

template <class Storage>
struct Tree
{
    struct NodeContext
    {
        hkAabb m_aabb;
        const typename Storage::Node* m_node;
    };
};

class DefaultTree48Storage
{
public:
    typedef Tree<DynamicStorage32>::NodeContext NodeContext;
};

} // namespace hkcdDynamicTree

template <class Tree>
struct WrappedAabbQuery
{
    struct Collector
    {
        virtual ~Collector();
        virtual hkBool32 processLeaf(hkUint32 leafData, const typename Tree::NodeContext& context) = 0;
    };

    Collector* m_collector;

    template <class Context>
    hkBool32 processLeaf(const Context& context)
    {
        const hkUint32 leafData = context.m_node->m_leafData;
        return m_collector->processLeaf(leafData, context);
    }
};

namespace hkcdTreeQueriesStacks {
struct Dynamic;
}

template <class Stack, int StackSize, int Flags>
struct hkcdTreeQueries
{
    template <class Query>
    struct AabbOverlapsWithEarlyExitWrapper
    {
        Query& m_query;
        hkBool32 m_continue;

        template <class Context>
        void processLeaf(const Context& context);
    };
};

// src: PC_PDB_2019 0x141f389e0
template <>
template <>
template <>
void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsWithEarlyExitWrapper<
    WrappedAabbQuery<hkcdDynamicTree::DefaultTree48Storage> >::processLeaf(
    const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext& context)
{
    m_continue = m_continue && m_query.processLeaf(context);
}
