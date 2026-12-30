#include "f4_common.h"
#include <xmmintrin.h>
#include "types/hkVector4f.h"

class hkPlacementNewArg;
inline void* operator new(size_t, hkPlacementNewArg* p) throw() { return p; }
inline void operator delete(void*, hkPlacementNewArg*) throw() {}

namespace hkTrait
{
    template<bool B>
    struct TraitBool
    {
    };
}


class hkgpConvexHull
{
public:
    struct Vertex
    {
    };
};

struct hkgpAbstractMeshDefinitions
{
    // List item: the links belong to the owning list and are not copied by assignment.
    template<typename T, typename BASE>
    struct Vertex : public BASE
    {
        Vertex() {}
        Vertex(const Vertex&) {}
        Vertex& operator=(const Vertex&) { return *this; }

        T* m_prev;
        T* m_next;
    };
};

class hkgpConvexHullImpl
{
public:
    struct Vertex : public hkgpAbstractMeshDefinitions::Vertex<Vertex, hkgpConvexHull::Vertex>
    {
        hkVector4f m_source;
        int m_x[3];
        float m_scratch;
        int m_refs;
        int m_index;
    };
};

class hkArrayUtil
{
public:
    // Copy-constructs n objects in place from tcopy[0..n).
    // src: PC_PDB_2019 0x141980b60
    template<typename T>
    static void constructWithArray(T* t, int n, const T* tcopy, hkTrait::TraitBool<false>)
    {
        for (int i = 0; i < n; ++i)
        {
            new (reinterpret_cast<hkPlacementNewArg*>(t + i)) T(tcopy[i]);
        }
    }
};

template void hkArrayUtil::constructWithArray<hkgpConvexHullImpl::Vertex>(hkgpConvexHullImpl::Vertex* t, int n, const hkgpConvexHullImpl::Vertex* tcopy,
                                                                         hkTrait::TraitBool<false>);
