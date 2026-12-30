#include "f4_common.h"
#include <xmmintrin.h>

namespace hkcdStaticTree
{
    class DynamicStorage5 { };
    template <class S> class Tree;
}


namespace hkcdStaticTree
{
    template <class S>
    class Tree
    {
    public:
        struct NodeContext
        {
            __m128 unk00;
            __m128 unk10;
            int unk20;
            void* unk28;
            void* pNode;
        };
        void* m_nodes;
        int m_numNodes;
        char unk0c[4];
        __m128 m_domain0;
        __m128 m_domain1;
    };

}

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
    char unk40[0x30];
};

namespace hkcdStaticTree
{
    template <int N>
    struct Filtering
    {
        template <class T>
        static bool computeFilter(const T& tree, const Tree<DynamicStorage5>::NodeContext& root, unsigned int* clusters);
        template <class T>
        static bool computeFilter(const T& tree, unsigned int* clusters);
        static bool computeFilter(const ::hkcdStaticMeshTreeBase& tree, unsigned int* clusters);
    };

    bool Filtering<1>::computeFilter(const ::hkcdStaticMeshTreeBase& tree, unsigned int* clusters)
    {
        if (tree.m_numNodes != 0)
        {
            Tree<DynamicStorage5>::NodeContext root;
            root.unk00 = tree.m_domain0;
            root.unk10 = tree.m_domain1;
            root.unk20 = 0;
            root.pNode = tree.m_nodes;
            return computeFilter<hkcdStaticMeshTreeBase>(tree, root, clusters);
        }
        return false;
    }
}
