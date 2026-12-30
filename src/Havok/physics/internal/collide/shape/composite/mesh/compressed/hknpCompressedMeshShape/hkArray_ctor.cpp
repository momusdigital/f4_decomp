#include "f4_common.h"
#include "hkPlanarPrelude.h"

struct hknpCompressedMeshShapeTreeDataRun;
template <typename Index, typename Offset, int A, int B>
struct hkcdStaticMeshTreeCommonConfig {};

template <typename Config, typename Run>
struct hkcdStaticMeshTree
{
    struct VertexMap
    {
        unsigned __int64 data;
    };
};

typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>,
                           hknpCompressedMeshShapeTreeDataRun>::VertexMap VertexMap;

// src: PC_PDB_2019 0x1415d56c0
template <>
hkArray<VertexMap, hkContainerHeapAllocator>::hkArray(int n, const VertexMap& t)
    : hkArrayBase<VertexMap>()
{
    hkMemoryAllocator& a = hkContainerHeapAllocator().get(this);
    const int size = n;
    VertexMap* p = n ? a._bufAlloc<VertexMap>(n) : 0;
    int cap = n ? n : hkArrayBase<VertexMap>::DONT_DEALLOCATE_FLAG;
    hkArrayBase<VertexMap>::_setDataUnchecked(p, size, cap);
    hkArrayUtil::constructWithCopy(p, size, t, hkTrait::IsPodType<VertexMap>::type());
}

template class hkArray<VertexMap, hkContainerHeapAllocator>;
