// Functions of Scaleform/render/Render_Tessellator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <emmintrin.h>
#include <windows.h>
#include <atomic>
#include <string.h>
#include <math.h>
#include <cstdint>
#include <cstring>
#include <stddef.h>
#include <cstddef>

// @f4 0x14236eef0  Scaleform/render/Render_Tessellator.cpp:1061
int64_t * Scaleform_Render_TessBaseLineIterator_ctor_PendingEndType(int64_t *self,int64_t e,int64_t bl,int64_t scanLeft)

{

  uint32_t value1;

  *self = e;

  *(uint32_t *)(self + 1) = *(uint32_t *)(bl + 0x10);

  *(uint32_t *)((int64_t)self + 0xc) = *(uint32_t *)(bl + 0x14);

  value1 = *(uint32_t *)(bl + 0xc);

  self[3] = scanLeft;

  *(uint32_t *)(self + 2) = value1;

  *(uint32_t *)(self + 4) = *(uint32_t *)(bl + 8);

  *(uint32_t *)((int64_t)self + 0x24) =

       *(uint32_t *)

        (*(int64_t *)

          (*(int64_t *)(e + 0x20) + (uint64_t)(*(uint32_t *)(bl + 0x10) >> 4) * 8) +

        (uint64_t)(*(uint32_t *)(bl + 0x10) & 0xf) * 0x10);

  value1 = *(uint32_t *)(bl + 4);

  *(uint8_t *)((int64_t)self + 0x2c) = 1;

  *(uint32_t *)(self + 5) = value1;

  return self;

}

// @f4 0x14236ef60  Scaleform/render/Render_Tessellator.cpp:1061
int64_t * Scaleform_Render_TessBaseLineIterator_ctor_ScanChainType(int64_t *self,int64_t e,int64_t bl,int64_t scanLeft)

{

  uint32_t value1;

  *self = e;

  *(uint32_t *)(self + 1) = *(uint32_t *)(bl + 0x10);

  *(uint32_t *)((int64_t)self + 0xc) = *(uint32_t *)(bl + 0x14);

  value1 = *(uint32_t *)(bl + 0xc);

  self[3] = scanLeft;

  *(uint32_t *)(self + 2) = value1;

  *(uint32_t *)(self + 4) = *(uint32_t *)(bl + 8);

  *(uint32_t *)((int64_t)self + 0x24) =

       *(uint32_t *)

        (*(int64_t *)

          (*(int64_t *)(e + 0x20) + (uint64_t)(*(uint32_t *)(bl + 0x10) >> 4) * 8) + 0x10 +

        (uint64_t)(*(uint32_t *)(bl + 0x10) & 0xf) * 0x18);

  value1 = *(uint32_t *)(bl + 4);

  *(uint8_t *)((int64_t)self + 0x2c) = 1;

  *(uint32_t *)(self + 5) = value1;

  return self;

}

// @f4 0x14236f050  Scaleform/kernel/sf_alg.h:446
namespace ns_Scaleform_Alg_InsertionSortSliced {
// src: PC_PDB_2019 0x14236f050 (function name)
// src: PDB 1.10.155 (class, member, method, enumerator and parameter names, layouts, template arguments)
namespace Scaleform
{
    namespace Render
    {
        class LinearHeap;

        // src: PDB 1.10.155 (class)
        class Tessellator
        {
        public:
            // src: PDB 1.10.155 (members)
            struct IntersectionType
            {
                unsigned pos1;
                unsigned pos2;
                float y;
            };
        };

        // src: PDB 1.10.155 (members, the page enumerators, operator[] and its parameter): an array kept in pages of
        // 1 << PageShift elements
        template <class Element, unsigned PageBits, unsigned PoolStep>
        class ArrayPaged
        {
        public:
            enum PageScale_e
            {
                PageShift = PageBits,
                PageSize = 1 << PageShift,
                PageMask = PageSize - 1
            };

            Element& operator[](unsigned __int64 i) { return Pages[i >> PageShift][i & PageMask]; }
            const Element& operator[](unsigned __int64 i) const { return Pages[i >> PageShift][i & PageMask]; }

        private:
            LinearHeap* pHeap;
            unsigned __int64 Size;
            unsigned __int64 NumPages;
            unsigned __int64 MaxPages;
            Element** Pages;
        };
    }

    namespace Alg
    {
        // src: PDB 1.10.155 (function name and parameters)
        template <class Element>
        inline void Swap(Element& a, Element& b)
        {
            Element held(a);
            a = b;
            b = held;
        }

        template <class Sequence, class Ordering>
        void InsertionSortSliced(Sequence& arr, unsigned __int64 start, unsigned __int64 end, Ordering less);

        // Sorts the elements start .. end - 1 of arr (end is exclusive) by insertion: each element in turn is swapped
        // down while less says it goes before its neighbour.
        template <>
        void InsertionSortSliced<Render::ArrayPaged<Render::Tessellator::IntersectionType, 4, 4>,
                                 bool (*)(const Render::Tessellator::IntersectionType&,
                                          const Render::Tessellator::IntersectionType&)>(
            Render::ArrayPaged<Render::Tessellator::IntersectionType, 4, 4>& arr, unsigned __int64 start,
            unsigned __int64 end,
            bool (*less)(const Render::Tessellator::IntersectionType&, const Render::Tessellator::IntersectionType&))
        {
            unsigned __int64 compared = start;
            unsigned __int64 inserted = compared + 1;

            for (; inserted < end; compared = inserted, inserted++)
            {
                for (; less(arr[compared + 1], arr[compared]); compared--)
                {
                    Swap(arr[compared + 1], arr[compared]);
                    if (compared <= start)
                    {
                        break;
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_Alg_InsertionSortSliced

// @f4 0x14236f1f0  Scaleform/render/render_math2d.h:136
namespace ns_Scaleform_Render_Math2D_LinePointDistance_TessVertex {
uint64_t Scaleform_Render_Math2D_LinePointDistance_float(float, float, float, float, float, float);

void Scaleform_Render_Math2D_LinePointDistance_TessVertex(uint64_t v1, uint64_t v2, uint64_t v)
{
    const float value1 = *reinterpret_cast<const float*>(v + 0x4);
    const float value2 = *reinterpret_cast<const float*>(v);
    const float value3 = *reinterpret_cast<const float*>(v2 + 0x4);
    const float value4 = *reinterpret_cast<const float*>(v2);
    const float value5 = *reinterpret_cast<const float*>(v1);
    const float value6 = *reinterpret_cast<const float*>(v1 + 0x4);
    Scaleform_Render_Math2D_LinePointDistance_float(value5, value6, value4, value3, value2, value1);
    return;
}
}   // namespace ns_Scaleform_Render_Math2D_LinePointDistance_TessVertex

// @f4 0x14236f230  Scaleform/kernel/sf_alg.h:564
namespace ns_Scaleform_Alg_LowerBound_OuterEdgeType {
void Scaleform_Alg_LowerBoundSliced_OuterEdgeType(void* apThis, int aiA, void* apB, void* apC, void* apD);

void Scaleform_Alg_LowerBound_OuterEdgeType(void** arr, void* val, void* less)
{
	Scaleform_Alg_LowerBoundSliced_OuterEdgeType(arr, 0, arr[1], val, less);
}
}   // namespace ns_Scaleform_Alg_LowerBound_OuterEdgeType

// @f4 0x14236f250  Scaleform/kernel/sf_alg.h:564
namespace ns_Scaleform_Alg_LowerBound_Render_ArrayPaged_Tessellator_StrokerEdgeType_4_16_uint {
void Scaleform_Alg_LowerBoundSliced_Render_ArrayPaged_Tessellator_StrokerEdgeType_4_16_uint(void* apThis, int aiA, void* apB, void* apC, void* apD);

void Scaleform_Alg_LowerBound_Render_ArrayPaged_Tessellator_StrokerEdgeType_4_16_uint(void** arr, void* val, void* less)
{
	Scaleform_Alg_LowerBoundSliced_Render_ArrayPaged_Tessellator_StrokerEdgeType_4_16_uint(arr, 0, arr[1], val, less);
}
}   // namespace ns_Scaleform_Alg_LowerBound_Render_ArrayPaged_Tessellator_StrokerEdgeType_4_16_uint

// @f4 0x14236f270  Scaleform/kernel/sf_alg.h:564
namespace ns_Scaleform_Alg_LowerBound_Render_ArrayPaged_Tessellator_StrokerEdgeType_4_16_bool {
void Scaleform_Alg_LowerBoundSliced_Render_ArrayPaged_Tessellator_StrokerEdgeType_4_16_bool(void* apThis, int aiA, void* apB, void* apC, void* apD);

void Scaleform_Alg_LowerBound_Render_ArrayPaged_Tessellator_StrokerEdgeType_4_16_bool(void** arr, void* val, void* less)
{
	Scaleform_Alg_LowerBoundSliced_Render_ArrayPaged_Tessellator_StrokerEdgeType_4_16_bool(arr, 0, arr[1], val, less);
}
}   // namespace ns_Scaleform_Alg_LowerBound_Render_ArrayPaged_Tessellator_StrokerEdgeType_4_16_bool

// @f4 0x14236f290  Scaleform/kernel/sf_alg.h:515
namespace ns_Scaleform_Alg_LowerBoundSliced_OuterEdgeType {
struct OuterEdgeType {
    uint64_t a;
    uint64_t b;
};

struct Deque16 {
    char pad[0x20];
    OuterEdgeType** map;

    OuterEdgeType* At(int64_t i) { return &map[(uint64_t)i >> 4][i & 0xf]; }
};

typedef bool (*Pred16)(const OuterEdgeType*, const void*);

int64_t Scaleform_Alg_LowerBoundSliced_OuterEdgeType(Deque16* arr, int64_t start, int64_t end, const void* val, Pred16 less)
{
    int64_t count = end - start;
    while (count > 0) {
        int64_t half = count >> 1;
        int64_t mid = start + half;
        if (less(arr->At(mid), val)) {
            start = mid + 1;
            count -= half + 1;
        } else {
            count = half;
        }
    }
    return start;
}
}   // namespace ns_Scaleform_Alg_LowerBoundSliced_OuterEdgeType

// @f4 0x14236f340  Scaleform/kernel/sf_alg.h:515
namespace ns_Scaleform_Alg_LowerBoundSliced_Render_ArrayPaged_Tessellator_StrokerEdgeType_4_16_uint {
typedef bool (*CompareFn)(void* item, int key);

struct Container
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void*** buckets;
};

int64_t Scaleform_Alg_LowerBoundSliced_Render_ArrayPaged_Tessellator_StrokerEdgeType_4_16_uint(Container* arr, int64_t start, int64_t end, int* val, CompareFn less)
{
    int64_t count = end - start;
    int64_t index = start;

    while (count > 0)
    {
        int64_t half = count >> 1;
        int64_t mid = half + index;

        void*** bucket = arr->buckets;
        void* item = &bucket[(uint64_t)mid >> 4][mid & 0xf];

        if (less(item, *val))
        {
            index = mid + 1;
            count = count - half - 1;
        }
        else
        {
            count = half;
        }
    }

    return index;
}
}   // namespace ns_Scaleform_Alg_LowerBoundSliced_Render_ArrayPaged_Tessellator_StrokerEdgeType_4_16_uint

// @f4 0x14236f3f0  Scaleform/kernel/sf_alg.h:515
namespace ns_Scaleform_Alg_LowerBoundSliced_Render_ArrayPaged_Tessellator_StrokerEdgeType_4_16_bool {
struct SearchContainer
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void*** blocks;
};

typedef bool (*SearchPredicate)(void* element, void* context);

int64_t Scaleform_Alg_LowerBoundSliced_Render_ArrayPaged_Tessellator_StrokerEdgeType_4_16_bool(SearchContainer* arr, int64_t start, int64_t end, void* val, SearchPredicate less)
{
    int64_t count = end - start;
    while (count > 0)
    {
        int64_t half = count >> 1;
        int64_t mid = half + start;
        void** block = arr->blocks[(uint64_t)mid >> 4];
        void* element = &block[mid & 0xf];
        if (less(element, val))
        {
            start = mid + 1;
            count = count - half - 1;
        }
        else
        {
            count = half;
        }
    }
    return start;
}
}   // namespace ns_Scaleform_Alg_LowerBoundSliced_Render_ArrayPaged_Tessellator_StrokerEdgeType_4_16_bool

// @f4 0x14236f4a0  Scaleform/render/Render_Tessellator.cpp:1063
namespace ns_Scaleform_Render_TessBaseLineIterator_Next_PendingEndType {
namespace Scaleform {
namespace Render {
namespace Tessellator {

// One end of a pending tessellation edge.
struct PendingEndType {
    unsigned int vertex;
    void* monotone;
};

} // namespace Tessellator

namespace LineIteratorDetail {

struct PendingArray {
    unsigned char padding[0x20];
    Tessellator::PendingEndType** pages;

    Tessellator::PendingEndType& operator[](unsigned __int64 i)
    {
        Tessellator::PendingEndType* page = pages[i >> 4];
        return page[i & 0xf];
    }
};

struct LineIterator {
    PendingArray& elements;
    unsigned int index;
    unsigned int num;
    unsigned int vertexRightmost;
    unsigned char padding[4];
    Tessellator::PendingEndType* chain;
    unsigned int vertexLeft;
    unsigned int vertexRight;
    unsigned int style;
    bool flagFirst;
};

} // namespace LineIteratorDetail
} // namespace Render
} // namespace Scaleform

// Scaleform_Render_TessBaseLineIterator_Next
bool Scaleform_Render_TessBaseLineIterator_Next(Scaleform::Render::LineIteratorDetail::LineIterator* self,
                   int (*style)(const Scaleform::Render::Tessellator::PendingEndType*))
{
    using namespace Scaleform::Render;

    self->flagFirst = false;
    if (self->num) {
        --self->num;
        self->vertexLeft = self->vertexRight;
        self->chain = &self->elements[self->index++];
        self->vertexRight = self->num ? self->elements[self->index].vertex : self->vertexRightmost;
        self->style = style(self->chain);
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_TessBaseLineIterator_Next_PendingEndType

// @f4 0x14236f550  Scaleform/render/Render_Tessellator.cpp:1063
namespace ns_Scaleform_Render_TessBaseLineIterator_Next_ScanChainType {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    namespace Render
    {
        class LinearHeap;

        template <class T, unsigned PageSh, unsigned PtrPoolInc>
        class ArrayPaged
        {
        public:
            enum
            {
                PageShift = PageSh,
                PageSize = 1 << PageShift,
                PageMask = PageSize - 1
            };

            T& operator[](UPInt i) { return Pages[i >> PageShift][i & PageMask]; }
            const T& operator[](UPInt i) const { return Pages[i >> PageShift][i & PageMask]; }

            LinearHeap* pHeap;
            UPInt Size;
            UPInt NumPages;
            UPInt MaxPages;
            T** Pages;
        };

        class Tessellator
        {
        public:
            struct MonoChainType;
            struct MonotoneType;

            struct ScanChainType
            {
                MonoChainType* chain;
                MonotoneType* monotone;
                unsigned vertex;
            };
        };

        template <class ArrayType>
        struct TessBaseLineIterator
        {
            template <class GetStyleFunc>
            bool Next(GetStyleFunc getStyle);

            ArrayType& Elements;
            unsigned Index;
            unsigned Num;
            unsigned VertexRightmost;
            Tessellator::ScanChainType* Chain;
            unsigned VertexLeft;
            unsigned VertexRight;
            unsigned Style;
            bool FlagFirst;
        };

        // src: PC_PDB_2019 0x14236f550
        template <class ArrayType>
        template <class GetStyleFunc>
        bool TessBaseLineIterator<ArrayType>::Next(GetStyleFunc style)
        {
            FlagFirst = false;
            if (Num)
            {
                --Num;
                VertexLeft = VertexRight;
                Chain = &Elements[Index++];
                VertexRight = Num ? Elements[Index].vertex : VertexRightmost;
                Style = style(Chain);
                return true;
            }
            return false;
        }

        typedef int (*ScanChainStyleFunc)(const Tessellator::ScanChainType*);
        template bool TessBaseLineIterator<ArrayPaged<Tessellator::ScanChainType, 4, 8> >::Next<ScanChainStyleFunc>(ScanChainStyleFunc);
    }
}
}   // namespace ns_Scaleform_Render_TessBaseLineIterator_Next_ScanChainType

// @f4 0x14236f600  Scaleform/kernel/sf_alg.h:401
namespace ns_Scaleform_Alg_QuickSort_uint_Tessellator {
// Sorts a paged array of unsigned indices by handing the full range to the sliced quicksort.
// Scaleform::Alg::QuickSort<Scaleform::Render::ArrayPaged<unsigned int,4,16>,Scaleform::Render::Tessellator::CmpScanbeams>  // src: PDB 1.10.155

// Scaleform::Render::ArrayPaged<unsigned int,4,16>  // src: PDB 1.10.155
struct ArrayPaged
{
    void* data;
    uint64_t Size;   // 0x08
};

// Scaleform::Render::Tessellator::CmpScanbeams  // src: PDB 1.10.155
struct CmpScanbeams
{
    uint64_t context;   // 0x00
};

void Scaleform_Alg_QuickSortSliced_uint_CmpScanbeams(ArrayPaged* arr, int32_t first, uint64_t count, CmpScanbeams less);

void Scaleform_Alg_QuickSort_uint_Tessellator(ArrayPaged* arr, CmpScanbeams less)
{
    Scaleform_Alg_QuickSortSliced_uint_CmpScanbeams(arr, 0, arr->Size, less);
}
}   // namespace ns_Scaleform_Alg_QuickSort_uint_Tessellator

// @f4 0x14236f660  Scaleform/kernel/sf_alg.h:401
namespace ns_Scaleform_Alg_QuickSort_ArrayJagged {
// The value forwarded to the callee; passed by value.
struct CmpVer1
{
    void* value;
};

extern "C" void Scaleform_Alg_QuickSortSliced_ArrayJagged(void* self, int32_t mode, void* value, CmpVer1 arg);

// Forwards the stored value with a zero mode selector.
extern "C" void Scaleform_Alg_QuickSort_ArrayJagged(void* arr, CmpVer1 less)
{
    Scaleform_Alg_QuickSortSliced_ArrayJagged(arr, 0, *(void**)arr, less);
}
}   // namespace ns_Scaleform_Alg_QuickSort_ArrayJagged

// @f4 0x1423714d0  Scaleform/render/Render_Tessellator.cpp:3031
namespace ns_Scaleform_Render_TessIntersection {
extern "C" double fabs(double);

extern float real_3f800000;

struct TessVertex {
    float x;
    float y;
};

bool Scaleform_Render_TessIntersection(const TessVertex* v1, const TessVertex* v2,
                   const TessVertex* v3, const TessVertex* v4,
                   float* outX, float* outY, float epsilon)
{
    float cross = (v2->x - v1->x) * (v4->y - v3->y) - (v2->y - v1->y) * (v4->x - v3->x);
    float absCross = (float)fabs((double)cross);
    if (epsilon > absCross)
        return false;

    float t = ((v1->y - v3->y) * (v4->x - v3->x) - (v1->x - v3->x) * (v4->y - v3->y)) / cross;
    if (t <= 0.0f || t >= real_3f800000)
        return false;

    *outX = v1->x + (v2->x - v1->x) * t;
    *outY = v1->y + (v2->y - v1->y) * t;
    return true;
}
}   // namespace ns_Scaleform_Render_TessIntersection

// @f4 0x1423715c0  Scaleform/render/render_math2d.h:219
namespace ns_Scaleform_Render_Math2D_TurnRatio_TessVertex {
// Scaleform's tessellator: how sharply a path turns at the middle of three vertices. The cosine of the angle between
// the two edges (their lengths are given) is mirrored for a turn to the other side, then centred on zero.
// Function name, in the comment because the target keeps its placeholder: Scaleform::Render::Math2D::TurnRatio
// (instantiated for TessVertex) (src: PDB 1.10.155)

namespace Scaleform { namespace Render {

// src: PDB 1.10.155 (type and member layout)
struct TessVertex
{
    float          x;
    float          y;
    unsigned int   Idx;
    unsigned short Styles[2];
    unsigned short Flags;
    unsigned short Mesh;
};

}}

float Scaleform_Render_Math2D_TurnRatio_TessVertex(const Scaleform::Render::TessVertex& v1, const Scaleform::Render::TessVertex& v2,
                    const Scaleform::Render::TessVertex& v3, float len1, float len2)
{
    float inX = v2.x - v1.x;
    float inY = v2.y - v1.y;
    float outX = v3.x - v2.x;
    float outY = v3.y - v2.y;
    float ratio = (inX * outX + inY * outY) / (len1 * len2 * 2);
    if (outX * inY > outY * inX)
        ratio = 1 - ratio;
    return ratio - 0.5f;
}
}   // namespace ns_Scaleform_Render_Math2D_TurnRatio_TessVertex

// @f4 0x142371a20  Scaleform/render/Render_Tessellator.cpp:86
namespace ns_Scaleform_Render_Tessellator_ctor {
struct LinearHeap;
extern const void* const Scaleform_Render_Tessellator_vftable[];

struct HeapArray {
    LinearHeap* heap;
    void* data;
    size_t size;
    void Init(LinearHeap* allocator) { heap = allocator; data = 0; size = 0; }
};

struct PagedArray {
    LinearHeap* heap;
    size_t size, pageCount, pageCapacity;
    void** pages;
    void Init(LinearHeap* allocator) {
        heap = allocator; size = 0; pageCount = 0; pageCapacity = 0; pages = 0;
    }
};

struct Tessellator {
    const void* dispatch;
    LinearHeap* workingStorage;
    LinearHeap* meshStorage;
    size_t pathCount;
    unsigned pageSize, vertexLimit;
    HeapArray meshVertices;
    unsigned meshVertexCount;
    PagedArray sourcePaths;
    PagedArray sourceVertices;
    unsigned currentPath;
    PagedArray sortedPaths;
    PagedArray edges;
    HeapArray scanLevels;
    PagedArray chains;
    PagedArray sortedChains;
    PagedArray activeChains;
    PagedArray intersections;
    PagedArray interiorChains;
    PagedArray exteriorChains;
    HeapArray styles;
    float lastY;
    float minX;
    float minY;
    float maxX;
    float maxY;
    PagedArray monotones;
    PagedArray monotoneVertices;
    PagedArray pendingEnds;
    PagedArray baselines;
    PagedArray outputVertices;
    PagedArray outputTriangles;
    PagedArray outputMeshes;
    HeapArray meshIndices;
    PagedArray meshStyles;
    HeapArray styleTable;
    size_t styleMask;
    unsigned styleCount;
    int lastStyle;
    unsigned flags;
    float edgeWidth;
    bool edgeAA;
    float tolerance;
    PagedArray fanEdges;
    PagedArray fanVertices;
    PagedArray outerEdges;
    HeapArray vertexMap;
    PagedArray edgeFans;
    PagedArray starVertices;
    PagedArray innerEdges;
    PagedArray strokerEdges;
    PagedArray edgePairs;
    PagedArray edgeVertices;
    PagedArray joins;
    unsigned joinCount;
    Tessellator* Scaleform_Render_Tessellator_ctor(LinearHeap* workHeap, LinearHeap* meshHeap);
};

Tessellator* Tessellator::Scaleform_Render_Tessellator_ctor(LinearHeap* heap1, LinearHeap* heap2) {
    dispatch = Scaleform_Render_Tessellator_vftable;
    workingStorage = heap1;
    meshStorage = heap2;
    pathCount = 0;
    pageSize = 65536;
    vertexLimit = 65534;
    meshVertices.Init(heap2);
    meshVertexCount = 0;
    sourcePaths.Init(heap1);
    sourceVertices.Init(heap1);
    currentPath = 0;
    sortedPaths.Init(heap1);
    edges.Init(heap1);
    scanLevels.Init(heap1);
    chains.Init(heap1);
    sortedChains.Init(heap1);
    activeChains.Init(heap1);
    intersections.Init(heap1);
    interiorChains.Init(heap1);
    exteriorChains.Init(heap1);
    styles.Init(heap1);
    lastY = -1e30f;
    minX = 1e30f;
    minY = 1e30f;
    maxX = -1e30f;
    maxY = -1e30f;
    monotones.Init(heap1);
    monotoneVertices.Init(heap1);
    pendingEnds.Init(heap1);
    baselines.Init(heap1);
    outputVertices.Init(heap2);
    outputTriangles.Init(heap2);
    outputMeshes.Init(heap2);
    meshIndices.Init(heap2);
    meshStyles.Init(heap2);
    styleTable.Init(heap1);
    styleMask = 0;
    styleCount = 0;
    lastStyle = -1;
    flags = 0;
    edgeWidth = 0.5f;
    edgeAA = true;
    tolerance = 0.01f;
    fanEdges.Init(heap1);
    fanVertices.Init(heap1);
    outerEdges.Init(heap1);
    vertexMap.Init(heap1);
    edgeFans.Init(heap1);
    starVertices.Init(heap1);
    innerEdges.Init(heap1);
    strokerEdges.Init(heap1);
    edgePairs.Init(heap1);
    edgeVertices.Init(heap1);
    joins.Init(heap1);
    joinCount = 0;
    return this;
}
}   // namespace ns_Scaleform_Render_Tessellator_ctor

// @f4 0x142371f00  Scaleform/render/render_containers.h:230
namespace ns_Scaleform_Render_ArrayPaged_unsigned_int_3_4_operator_index {
// Scaleform::Render::ArrayPaged<unsigned int,3,4>::operator[]  // src: PDB 1.10.155
struct LinearHeap;

struct ArrayPagedUInt
{
    LinearHeap* pHeap;           // src: PDB 1.10.155
    unsigned __int64 Size;       // src: PDB 1.10.155
    unsigned __int64 NumPages;   // src: PDB 1.10.155
    unsigned __int64 MaxPages;   // src: PDB 1.10.155
    unsigned int** Pages;        // src: PDB 1.10.155
};

unsigned int* Scaleform_Render_ArrayPaged_unsigned_int_3_4_operator_index(ArrayPagedUInt* self, unsigned __int64 i)
{
    return &self->Pages[i >> 3][i & 7];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_unsigned_int_3_4_operator_index

// @f4 0x142371f20  Scaleform/render/render_containers.h:230
namespace ns_Scaleform_Render_ArrayPaged_unsigned_int_4_16_operator_index {
// One 4-byte entry.  src: reasoned name
struct Entry {
    char unknown000[0x4];
};

// Entries stored in pages of 16, the page table at +0x20.  src: reasoned name
struct PagedArray {
    char unknown000[0x20];
    Entry** pages;

    Entry* Scaleform_Render_ArrayPaged_unsigned_int_4_16_operator_index(uint64_t index) const;
};

// The entry at the index.
Entry* PagedArray::Scaleform_Render_ArrayPaged_unsigned_int_4_16_operator_index(uint64_t i) const
{
    return &pages[i >> 4][i & 15];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_unsigned_int_4_16_operator_index

// @f4 0x142371f40  Scaleform/render/render_containers.h:230
namespace ns_Scaleform_Render_ArrayPaged_operator_index_Tessellator_MonoChainType_8_Render_Tessellator {
struct Object
{
    uint8_t unknown000[0x20];
    uint64_t** unknown020;
};

uint64_t* Scaleform_Render_ArrayPaged_operator_index_Tessellator_MonoChainType_8_Render_Tessellator(Object* object, uint64_t i)
{
    return &object->unknown020[i >> 4][i & 0xf];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_operator_index_Tessellator_MonoChainType_8_Render_Tessellator

// @f4 0x142371f60  Scaleform/render/render_containers.h:225
namespace ns_Scaleform_Render_ArrayPaged_operator_index_Tessellator_MonoChainType_8_Render_Tessellator_2 {
// One 8-byte entry.  src: reasoned name
struct Entry {
    char unknown000[0x8];
};

// Entries stored in pages of 16, the page table at +0x20.  src: reasoned name
struct PagedArray {
    char unknown000[0x20];
    Entry** pages;

    Entry* Scaleform_Render_ArrayPaged_operator_index_Tessellator_MonoChainType_8_Render_Tessellator_2(uint64_t index) const;
};

// The entry at the index.
Entry* PagedArray::Scaleform_Render_ArrayPaged_operator_index_Tessellator_MonoChainType_8_Render_Tessellator_2(uint64_t i) const
{
    return &pages[i >> 4][i & 15];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_operator_index_Tessellator_MonoChainType_8_Render_Tessellator_2

// @f4 0x142371f80  Scaleform/render/render_containers.h:230
namespace ns_Scaleform_Render_ArrayPaged_operator_index_MonoVertexType_2 {
// One 8-byte entry.  src: reasoned name
struct Entry {
    char unknown000[0x8];
};

// Entries stored in pages of 16, the page table at +0x20.  src: reasoned name
struct PagedArray {
    char unknown000[0x20];
    Entry** pages;

    Entry* Scaleform_Render_ArrayPaged_operator_index_MonoVertexType_2(uint64_t index) const;
};

// The entry at the index.
Entry* PagedArray::Scaleform_Render_ArrayPaged_operator_index_MonoVertexType_2(uint64_t i) const
{
    return &pages[i >> 4][i & 15];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_operator_index_MonoVertexType_2

// @f4 0x142371fa0  Scaleform/render/render_containers.h:225
namespace ns_Scaleform_Render_ArrayPaged_operator_index_MonoVertexType_8 {
// One 8-byte entry.  src: reasoned name
struct Entry {
    char unknown000[0x8];
};

// Entries stored in pages of 16, the page table at +0x20.  src: reasoned name
struct PagedArray {
    char unknown000[0x20];
    Entry** pages;

    Entry* Scaleform_Render_ArrayPaged_operator_index_MonoVertexType_8(uint64_t index) const;
};

// The entry at the index.
Entry* PagedArray::Scaleform_Render_ArrayPaged_operator_index_MonoVertexType_8(uint64_t i) const
{
    return &pages[i >> 4][i & 15];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_operator_index_MonoVertexType_8

// @f4 0x142371fc0  Scaleform/render/render_containers.h:230
extern "C" uint64_t Scaleform_Render_ArrayPaged_operator_index_BaseLineType(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint64_t* array = *reinterpret_cast<uint64_t**>(reinterpret_cast<uint8_t*>(rcx) + 0x20);

    uint64_t array_idx = rdx >> 4;
    uint32_t element_offset = static_cast<uint32_t>(rdx & 0xF);

    uint64_t base_val = array[array_idx];

    return base_val + (static_cast<uint64_t>(element_offset) * 0x1C);
}

// @f4 0x142371fe0  Scaleform/render/render_containers.h:230
namespace ns_Scaleform_Render_ArrayPaged_operator_index_EdgeType {
struct PagedArray
{
    char pad00[0x20];
    void*** pages;              // 0x20: 16 slots per page
};

// Address of the slot at the index (16 slots per page).
void** Scaleform_Render_ArrayPaged_operator_index_EdgeType(PagedArray* array, uint64_t i)
{
    return &array->pages[i >> 4][i & 15];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_operator_index_EdgeType

// @f4 0x142372000  Scaleform/render/render_containers.h:230
namespace ns_Scaleform_Render_ArrayPaged_operator_index_InnerQuadType {
struct Entry
{
    uint8_t unknown000[0x10];
};

struct Object
{
    uint8_t unknown000[0x20];
    Entry** blocks;
};

Entry* Scaleform_Render_ArrayPaged_operator_index_InnerQuadType(Object* object, uint64_t i)
{
    Entry* block = object->blocks[i >> 4];
    return &block[i & 0xf];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_operator_index_InnerQuadType

// @f4 0x142372020  Scaleform/render/render_containers.h:230
namespace ns_Scaleform_Render_ArrayPaged_operator_index_Tessellator_IntersectionType {
// One 12-byte entry.  src: reasoned name
struct Entry {
    char unknown000[0xc];
};

// Entries stored in pages of 16, the page table at +0x20.  src: reasoned name
struct PagedArray {
    char unknown000[0x20];
    Entry** pages;

    Entry* Scaleform_Render_ArrayPaged_operator_index_Tessellator_IntersectionType(uint64_t index) const;
};

// The entry at the index.
Entry* PagedArray::Scaleform_Render_ArrayPaged_operator_index_Tessellator_IntersectionType(uint64_t i) const
{
    return &pages[i >> 4][i & 15];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_operator_index_Tessellator_IntersectionType

// @f4 0x142372040  Scaleform/render/render_containers.h:230
extern "C" uint64_t Scaleform_Render_ArrayPaged_operator_index_Tessellator_MonoChainType(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint64_t* array = *reinterpret_cast<uint64_t**>(reinterpret_cast<uint8_t*>(rcx) + 0x20);

    uint64_t array_idx = rdx >> 4;
    uint32_t offset_bits = static_cast<uint32_t>(rdx & 0xF);
    uint64_t base_val = array[array_idx];

    return base_val + (static_cast<uint64_t>(offset_bits) * 0x2C);
}

// @f4 0x142372060  Scaleform/render/render_containers.h:230
namespace ns_Scaleform_Render_ArrayPaged_operator_index_Tessellator_MonoVertexType_16_Render_Tessellator {
// src: PDB 1.10.155
struct MonoVertexType {};

// src: PDB 1.10.155
class ArrayPaged_MonoVertexType_4_16
{
public:
    char pad[0x20];
    uint64_t* Pages;
};

MonoVertexType* Scaleform_Render_ArrayPaged_operator_index_Tessellator_MonoVertexType_16_Render_Tessellator(ArrayPaged_MonoVertexType_4_16* thisPtr, uint64_t i)
{
    uint64_t* pages = thisPtr->Pages;
    uint64_t pageIdx = i >> 4;
    uint64_t off = i & 0xF;
    uint64_t pageBase = pages[pageIdx];
    return (MonoVertexType*)(pageBase + (off << 4));
}
}   // namespace ns_Scaleform_Render_ArrayPaged_operator_index_Tessellator_MonoVertexType_16_Render_Tessellator

// @f4 0x142372080  Scaleform/render/render_containers.h:225
extern "C" uint64_t Scaleform_Render_ArrayPaged_operator_index_Tessellator_MonoVertexType_16_Render_Tessellator_2(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint64_t* array = *reinterpret_cast<uint64_t**>(reinterpret_cast<uint8_t*>(rcx) + 0x20);

    uint64_t array_idx = rdx >> 4;
    uint32_t offset_bits = static_cast<uint32_t>(rdx & 0xF);
    uint64_t base_val = array[array_idx];

    return base_val + (static_cast<uint64_t>(offset_bits) << 4);
}

// @f4 0x1423720a0  Scaleform/render/render_containers.h:230
extern "C" uint64_t Scaleform_Render_ArrayPaged_operator_index_MonotoneType(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint64_t* array = *reinterpret_cast<uint64_t**>(reinterpret_cast<uint8_t*>(rcx) + 0x20);

    uint64_t array_idx = rdx >> 4;
    uint32_t offset_bits = static_cast<uint32_t>(rdx & 0xF);

    uint64_t base_val = array[array_idx];

    return base_val + (static_cast<uint64_t>(offset_bits) << 5);
}

// @f4 0x1423720c0  Scaleform/render/render_containers.h:230
extern "C" uint64_t Scaleform_Render_ArrayPaged_operator_index_Tessellator_OuterEdgeType_16_Render_Tessellator(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint64_t* array = *reinterpret_cast<uint64_t**>(reinterpret_cast<uint8_t*>(rcx) + 0x20);

    uint64_t array_idx = rdx >> 4;
    uint32_t offset_bits = static_cast<uint32_t>(rdx & 0xF);
    uint64_t base_val = array[array_idx];

    return base_val + (static_cast<uint64_t>(offset_bits) << 4);
}

// @f4 0x1423720e0  Scaleform/render/render_containers.h:225
extern "C" uint64_t Scaleform_Render_ArrayPaged_operator_index_Tessellator_OuterEdgeType_16_Render_Tessellator_2(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint64_t* array = *reinterpret_cast<uint64_t**>(reinterpret_cast<uint8_t*>(rcx) + 0x20);

    uint64_t array_idx = rdx >> 4;
    uint32_t offset_bits = static_cast<uint32_t>(rdx & 0xF);
    uint64_t base_val = array[array_idx];

    return base_val + (static_cast<uint64_t>(offset_bits) << 4);
}

// @f4 0x142372100  Scaleform/render/render_containers.h:230
extern "C" uint64_t Scaleform_Render_ArrayPaged_operator_index_Tessellator_PathType(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint64_t* array = *reinterpret_cast<uint64_t**>(reinterpret_cast<uint8_t*>(rcx) + 0x20);

    uint64_t array_idx = rdx >> 4;
    uint32_t offset_bits = static_cast<uint32_t>(rdx & 0xF);
    uint64_t base_val = array[array_idx];

    return base_val + (static_cast<uint64_t>(offset_bits) << 4);
}

// @f4 0x142372120  Scaleform/render/render_containers.h:230
extern "C" uint64_t Scaleform_Render_ArrayPaged_operator_index_PendingEndType(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint64_t* array = *reinterpret_cast<uint64_t**>(reinterpret_cast<uint8_t*>(rcx) + 0x20);

    uint64_t array_idx = rdx >> 4;
    uint32_t offset_bits = static_cast<uint32_t>(rdx & 0xF);
    uint64_t base_val = array[array_idx];

    return base_val + (static_cast<uint64_t>(offset_bits) << 4);
}

// @f4 0x142372140  Scaleform/render/render_containers.h:230
namespace ns_Scaleform_Render_ArrayPaged_operator_index_Tessellator_ScanChainType_8_Render_Tessellator {
// One 24-byte entry.  src: reasoned name
struct Entry {
    char unknown000[0x18];
};

// Entries stored in pages of 16, the page table at +0x20.  src: reasoned name
struct PagedArray {
    char unknown000[0x20];
    Entry** pages;

    Entry* Scaleform_Render_ArrayPaged_operator_index_Tessellator_ScanChainType_8_Render_Tessellator(uint64_t index) const;
};

// The entry at the index.
Entry* PagedArray::Scaleform_Render_ArrayPaged_operator_index_Tessellator_ScanChainType_8_Render_Tessellator(uint64_t i) const
{
    return &pages[i >> 4][i & 15];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_operator_index_Tessellator_ScanChainType_8_Render_Tessellator

// @f4 0x142372160  Scaleform/render/render_containers.h:225
namespace ns_Scaleform_Render_ArrayPaged_operator_index_Tessellator_ScanChainType_8_Render_Tessellator_2 {
// One 24-byte entry.  src: reasoned name
struct Entry {
    char unknown000[0x18];
};

// Entries stored in pages of 16, the page table at +0x20.  src: reasoned name
struct PagedArray {
    char unknown000[0x20];
    Entry** pages;

    Entry* Scaleform_Render_ArrayPaged_operator_index_Tessellator_ScanChainType_8_Render_Tessellator_2(uint64_t index) const;
};

// The entry at the index.
Entry* PagedArray::Scaleform_Render_ArrayPaged_operator_index_Tessellator_ScanChainType_8_Render_Tessellator_2(uint64_t i) const
{
    return &pages[i >> 4][i & 15];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_operator_index_Tessellator_ScanChainType_8_Render_Tessellator_2

// @f4 0x142372180  Scaleform/render/render_containers.h:230
namespace ns_Scaleform_Render_ArrayPaged_operator_index_Tessellator_SrcVertexType_16_Render_Tessellator {
// One 8-byte entry.  src: reasoned name
struct Entry {
    char unknown000[0x8];
};

// Entries stored in pages of 16, the page table at +0x20.  src: reasoned name
struct PagedArray {
    char unknown000[0x20];
    Entry** pages;

    Entry* Scaleform_Render_ArrayPaged_operator_index_Tessellator_SrcVertexType_16_Render_Tessellator(uint64_t index) const;
};

// The entry at the index.
Entry* PagedArray::Scaleform_Render_ArrayPaged_operator_index_Tessellator_SrcVertexType_16_Render_Tessellator(uint64_t i) const
{
    return &pages[i >> 4][i & 15];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_operator_index_Tessellator_SrcVertexType_16_Render_Tessellator

// @f4 0x1423721a0  Scaleform/render/render_containers.h:225
namespace ns_Scaleform_Render_ArrayPaged_operator_index_Tessellator_SrcVertexType_16_Render_Tessellator_2 {
// One 8-byte entry.  src: reasoned name
struct Entry {
    char unknown000[0x8];
};

// Entries stored in pages of 16, the page table at +0x20.  src: reasoned name
struct PagedArray {
    char unknown000[0x20];
    Entry** pages;

    Entry* Scaleform_Render_ArrayPaged_operator_index_Tessellator_SrcVertexType_16_Render_Tessellator_2(uint64_t index) const;
};

// The entry at the index.
Entry* PagedArray::Scaleform_Render_ArrayPaged_operator_index_Tessellator_SrcVertexType_16_Render_Tessellator_2(uint64_t i) const
{
    return &pages[i >> 4][i & 15];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_operator_index_Tessellator_SrcVertexType_16_Render_Tessellator_2

// @f4 0x1423721c0  Scaleform/render/render_containers.h:230
namespace ns_Scaleform_Render_ArrayPaged_operator_index_StarVertexType {
// One 8-byte entry.  src: reasoned name
struct Entry {
    char unknown000[0x8];
};

// Entries stored in pages of 16, the page table at +0x20.  src: reasoned name
struct PagedArray {
    char unknown000[0x20];
    Entry** pages;

    Entry* Scaleform_Render_ArrayPaged_operator_index_StarVertexType(uint64_t index) const;
};

// The entry at the index.
Entry* PagedArray::Scaleform_Render_ArrayPaged_operator_index_StarVertexType(uint64_t i) const
{
    return &pages[i >> 4][i & 15];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_operator_index_StarVertexType

// @f4 0x1423721e0  Scaleform/render/render_containers.h:230
namespace ns_Scaleform_Render_ArrayPaged_operator_index_Tessellator_StrokerEdgeType_16_Render_Tessellator {
// One 8-byte entry.  src: reasoned name
struct Entry {
    char unknown000[0x8];
};

// Entries stored in pages of 16, the page table at +0x20.  src: reasoned name
struct PagedArray {
    char unknown000[0x20];
    Entry** pages;

    Entry* Scaleform_Render_ArrayPaged_operator_index_Tessellator_StrokerEdgeType_16_Render_Tessellator(uint64_t index) const;
};

// The entry at the index.
Entry* PagedArray::Scaleform_Render_ArrayPaged_operator_index_Tessellator_StrokerEdgeType_16_Render_Tessellator(uint64_t i) const
{
    return &pages[i >> 4][i & 15];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_operator_index_Tessellator_StrokerEdgeType_16_Render_Tessellator

// @f4 0x142372200  Scaleform/render/render_containers.h:225
namespace ns_Scaleform_Render_ArrayPaged_operator_index_Tessellator_StrokerEdgeType_16_Render_Tessellator_2 {
// One 8-byte entry.  src: reasoned name
struct Entry {
    char unknown000[0x8];
};

// Entries stored in pages of 16, the page table at +0x20.  src: reasoned name
struct PagedArray {
    char unknown000[0x20];
    Entry** pages;

    Entry* Scaleform_Render_ArrayPaged_operator_index_Tessellator_StrokerEdgeType_16_Render_Tessellator_2(uint64_t index) const;
};

// The entry at the index.
Entry* PagedArray::Scaleform_Render_ArrayPaged_operator_index_Tessellator_StrokerEdgeType_16_Render_Tessellator_2(uint64_t i) const
{
    return &pages[i >> 4][i & 15];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_operator_index_Tessellator_StrokerEdgeType_16_Render_Tessellator_2

// @f4 0x142372220  Scaleform/render/render_containers.h:230
extern "C" uint64_t Scaleform_Render_ArrayPaged_Scaleform_Render_TessMesh_4_4_operator_index_Render_Tessellator(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint64_t* array = *reinterpret_cast<uint64_t**>(reinterpret_cast<uint8_t*>(rcx) + 0x20);

    uint64_t array_idx = rdx >> 4;
    uint32_t element_offset = static_cast<uint32_t>(rdx & 0xF);

    uint64_t base_val = array[array_idx];

    return base_val + (static_cast<uint64_t>(element_offset) * 0x1C);
}

// @f4 0x142372240  Scaleform/render/render_containers.h:225
extern "C" uint64_t Scaleform_Render_ArrayPaged_Scaleform_Render_TessMesh_4_4_operator_index_Render_Tessellator_2(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint64_t* array = *reinterpret_cast<uint64_t**>(reinterpret_cast<uint8_t*>(rcx) + 0x20);

    uint64_t array_idx = rdx >> 4;
    uint32_t element_offset = static_cast<uint32_t>(rdx & 0xF);

    uint64_t base_val = array[array_idx];

    return base_val + (static_cast<uint64_t>(element_offset) * 0x1C);
}

// @f4 0x142372260  Scaleform/render/render_containers.h:230
namespace ns_Scaleform_Render_ArrayPaged_operator_index_TessVertex_16_Render_Tessellator {
// src: REASONED splits the index into a block number and the entry within that block.
const uint32_t* GetPagedDwordEntryAt20Shift4Stride14(const uint32_t* const* const* fields, size_t i) {
    return fields[4][i >> 4] + (i & 0xf) * 5;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_operator_index_TessVertex_16_Render_Tessellator

// @f4 0x142372280  Scaleform/render/render_containers.h:225
namespace ns_Scaleform_Render_ArrayPaged_operator_index_TessVertex_16_Render_Tessellator_2 {
// src: REASONED splits the index into a block number and the entry within that block.
const uint32_t* GetPagedDwordEntryAt20Shift4Stride14(const uint32_t* const* const* fields, size_t i) {
    return fields[4][i >> 4] + (i & 0xf) * 5;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_operator_index_TessVertex_16_Render_Tessellator_2

// @f4 0x1423722a0  Scaleform/render/render_containers.h:230
namespace ns_Scaleform_Render_ArrayPaged_operator_index_TmpEdgeAAType {
// One 24-byte entry.  src: reasoned name
struct Entry {
    char unknown000[0x18];
};

// Entries stored in pages of 8, the page table at +0x20.  src: reasoned name
struct PagedArray {
    char unknown000[0x20];
    Entry** pages;

    Entry* Scaleform_Render_ArrayPaged_operator_index_TmpEdgeAAType(uint64_t index) const;
};

// The entry at the index.
Entry* PagedArray::Scaleform_Render_ArrayPaged_operator_index_TmpEdgeAAType(uint64_t i) const
{
    return &pages[i >> 3][i & 7];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_operator_index_TmpEdgeAAType

// @f4 0x1423722c0  Scaleform/render/render_containers.h:536
namespace ns_Scaleform_Render_ArrayUnsafe_int_operator_index_Render_Tessellator {
// Four runs in this unit, each with its data pointer at +0x10, indexed by a pointer-sized element number.
struct IntRun
{
	void* unk00;
	void* unk08;
	int* m_data;  // 10

	int* Scaleform_Render_ArrayUnsafe_int_operator_index_Render_Tessellator(unsigned __int64 a_index);
};

struct UIntRun
{
	void* unk00;
	void* unk08;
	unsigned int* m_data;  // 10

	unsigned int* Scaleform_Render_ArrayUnsafe_int_operator_index_Render_Tessellator_2(unsigned __int64 a_index);
};

struct FloatRun
{
	void* unk00;
	void* unk08;
	float* m_data;  // 10

	float* Scaleform_Render_ArrayUnsafe_unsigned_long_operator_index(unsigned __int64 a_index);
};

struct PointerRun
{
	void* unk00;
	void* unk08;
	void** m_data;  // 10

	void** Scaleform_Render_ArrayUnsafe_operator_index_MonoChainType(unsigned __int64 a_index);
};

// Address of element a_index.
int* IntRun::Scaleform_Render_ArrayUnsafe_int_operator_index_Render_Tessellator(unsigned __int64 i)
{
	return &m_data[i];
}
}   // namespace ns_Scaleform_Render_ArrayUnsafe_int_operator_index_Render_Tessellator

// @f4 0x1423722d0  Scaleform/render/render_containers.h:535
namespace ns_Scaleform_Render_ArrayUnsafe_int_operator_index_Render_Tessellator_2 {
// Four runs in this unit, each with its data pointer at +0x10, indexed by a pointer-sized element number.
struct IntRun
{
	void* unk00;
	void* unk08;
	int* m_data;  // 10

	int* Scaleform_Render_ArrayUnsafe_int_operator_index_Render_Tessellator(unsigned __int64 a_index);
};

struct UIntRun
{
	void* unk00;
	void* unk08;
	unsigned int* m_data;  // 10

	unsigned int* Scaleform_Render_ArrayUnsafe_int_operator_index_Render_Tessellator_2(unsigned __int64 a_index);
};

struct FloatRun
{
	void* unk00;
	void* unk08;
	float* m_data;  // 10

	float* Scaleform_Render_ArrayUnsafe_unsigned_long_operator_index(unsigned __int64 a_index);
};

struct PointerRun
{
	void* unk00;
	void* unk08;
	void** m_data;  // 10

	void** Scaleform_Render_ArrayUnsafe_operator_index_MonoChainType(unsigned __int64 a_index);
};

// Address of element a_index.
unsigned int* UIntRun::Scaleform_Render_ArrayUnsafe_int_operator_index_Render_Tessellator_2(unsigned __int64 i)
{
	return &m_data[i];
}
}   // namespace ns_Scaleform_Render_ArrayUnsafe_int_operator_index_Render_Tessellator_2

// @f4 0x1423722e0  Scaleform/render/render_containers.h:536
namespace ns_Scaleform_Render_ArrayUnsafe_unsigned_long_operator_index {
// Four runs in this unit, each with its data pointer at +0x10, indexed by a pointer-sized element number.
struct IntRun
{
	void* unk00;
	void* unk08;
	int* m_data;  // 10

	int* Scaleform_Render_ArrayUnsafe_int_operator_index_Render_Tessellator(unsigned __int64 a_index);
};

struct UIntRun
{
	void* unk00;
	void* unk08;
	unsigned int* m_data;  // 10

	unsigned int* Scaleform_Render_ArrayUnsafe_int_operator_index_Render_Tessellator_2(unsigned __int64 a_index);
};

struct FloatRun
{
	void* unk00;
	void* unk08;
	float* m_data;  // 10

	float* Scaleform_Render_ArrayUnsafe_unsigned_long_operator_index(unsigned __int64 a_index);
};

struct PointerRun
{
	void* unk00;
	void* unk08;
	void** m_data;  // 10

	void** Scaleform_Render_ArrayUnsafe_operator_index_MonoChainType(unsigned __int64 a_index);
};

// Address of element a_index.
float* FloatRun::Scaleform_Render_ArrayUnsafe_unsigned_long_operator_index(unsigned __int64 i)
{
	return &m_data[i];
}
}   // namespace ns_Scaleform_Render_ArrayUnsafe_unsigned_long_operator_index

// @f4 0x1423722f0  Scaleform/render/render_containers.h:536
namespace ns_Scaleform_Render_ArrayUnsafe_operator_index_MonoChainType {
// Four runs in this unit, each with its data pointer at +0x10, indexed by a pointer-sized element number.
struct IntRun
{
	void* unk00;
	void* unk08;
	int* m_data;  // 10

	int* Scaleform_Render_ArrayUnsafe_int_operator_index_Render_Tessellator(unsigned __int64 a_index);
};

struct UIntRun
{
	void* unk00;
	void* unk08;
	unsigned int* m_data;  // 10

	unsigned int* Scaleform_Render_ArrayUnsafe_int_operator_index_Render_Tessellator_2(unsigned __int64 a_index);
};

struct FloatRun
{
	void* unk00;
	void* unk08;
	float* m_data;  // 10

	float* Scaleform_Render_ArrayUnsafe_unsigned_long_operator_index(unsigned __int64 a_index);
};

struct PointerRun
{
	void* unk00;
	void* unk08;
	void** m_data;  // 10

	void** Scaleform_Render_ArrayUnsafe_operator_index_MonoChainType(unsigned __int64 a_index);
};

// Address of element a_index.
void** PointerRun::Scaleform_Render_ArrayUnsafe_operator_index_MonoChainType(unsigned __int64 i)
{
	return &m_data[i];
}
}   // namespace ns_Scaleform_Render_ArrayUnsafe_operator_index_MonoChainType

// @f4 0x142372300  Scaleform/render/render_containers.h:536
// A 24-byte element.
struct Element24
{
	void* unk00;
	void* unk08;
	void* unk10;
};

// An object whose array of 24-byte elements starts at the pointer held at +0x10.
struct ElementArrayOwner
{
	void* unk00;
	void* unk08;
	Element24* m_elements;  // 10

	Element24* Scaleform_Render_ArrayUnsafe_operator_index_EdgeAAType(unsigned __int64 a_index);
};

// Returns the address of element a_index.
Element24* ElementArrayOwner::Scaleform_Render_ArrayUnsafe_operator_index_EdgeAAType(unsigned __int64 a_index)
{
	return &m_elements[a_index];
}

// @f4 0x142372310  Scaleform/render/render_containers.h:325
namespace ns_Scaleform_Render_ArrayJagged_ArrayAdaptor_operator_index {
// One 24-byte entry.  src: reasoned name
struct Entry {
    char unknown000[0x18];
};

// Entries stored in pages of 16, the page table at +0x8.  src: reasoned name
struct PagedArray {
    char unknown000[0x8];
    Entry** pages;

    Entry* Scaleform_Render_ArrayJagged_ArrayAdaptor_operator_index(uint64_t index) const;
};

// The entry at the index.
Entry* PagedArray::Scaleform_Render_ArrayJagged_ArrayAdaptor_operator_index(uint64_t i) const
{
    return &pages[i >> 4][i & 15];
}
}   // namespace ns_Scaleform_Render_ArrayJagged_ArrayAdaptor_operator_index

// @f4 0x142372330  Scaleform/render/Render_Tessellator.h:321
namespace ns_Scaleform_Render_Tessellator_CmpScanbeams_operator_call {
namespace Scaleform {
namespace Render {
namespace Tessellator {

struct SrcVertexType // src: PC_PDB_2019 0x142372330
{
    float unk0;
    float y;
};

struct ArrayPagedVer // src: PC_PDB_2019 0x142372330
{
    char pad[0x20];
    SrcVertexType** Pages;
};

struct CmpScanbeams // src: PC_PDB_2019 0x142372330
{
    const ArrayPagedVer& Ver;

    bool Scaleform_Render_Tessellator_CmpScanbeams_operator_call(unsigned int a, unsigned int b) const;
};

// Scaleform::Render::Tessellator::CmpScanbeams::operator()  // src: PC_PDB_2019 0x142372330
bool CmpScanbeams::Scaleform_Render_Tessellator_CmpScanbeams_operator_call(unsigned int a, unsigned int b) const
{
    unsigned __int64 bFull = b;
    return Ver.Pages[(unsigned __int64)a >> 4][a & 0xF].y <
           Ver.Pages[bFull >> 4][bFull & 0xF].y;
}

} // namespace Tessellator
} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_Tessellator_CmpScanbeams_operator_call

// @f4 0x142372370  Scaleform/render/Render_Tessellator.h:335
namespace ns_Scaleform_Render_Tessellator_CmpVer1_operator_call {
struct Entry
{
    float unknown000;
    float unknown004;
    uint8_t unknown008[0xc];
};

struct TableHolder
{
    uint8_t unknown000[0x20];
    Entry** entries;
};

struct Object
{
    TableHolder* holder;
};

bool Scaleform_Render_Tessellator_CmpVer1_operator_call(Object* object, const uint32_t& a, const uint32_t& b)
{
    uint64_t firstIndex = a;
    TableHolder* holder = object->holder;
    Entry** entries = holder->entries;
    uint64_t firstSlot = firstIndex & 0xf;
    uint64_t firstBucket = firstIndex >> 4;
    Entry* firstEntry = entries[firstBucket] + firstSlot;
    uint64_t secondIndex = b;
    uint64_t secondSlot = secondIndex & 0xf;
    uint64_t secondBucket = secondIndex >> 4;
    Entry* secondEntry = entries[secondBucket] + secondSlot;
    if (firstEntry->unknown004 == secondEntry->unknown004)
        return secondEntry->unknown000 > firstEntry->unknown000;
    return secondEntry->unknown004 > firstEntry->unknown004;
}
}   // namespace ns_Scaleform_Render_Tessellator_CmpVer1_operator_call

// @f4 0x1423723d0
namespace ns_Scaleform_Render_Tessellator_scalar_deleting_dtor {
void operator_delete_BGSAIWorldLocation(void *object);

extern void *Scaleform_Render_TessBase_vftable;

struct Tessellator {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
Tessellator *Scaleform_Render_Tessellator_scalar_deleting_dtor(Tessellator *object, unsigned char flags)
{
    object->vftable = &Scaleform_Render_TessBase_vftable;
    if (flags & 1)
        operator_delete_BGSAIWorldLocation(object);
    return object;
}
}   // namespace ns_Scaleform_Render_Tessellator_scalar_deleting_dtor

// @f4 0x142372400  Scaleform/render/render_containers.h:346
namespace ns_Scaleform_Render_ArrayJagged_AddArray {
// Scaleform_Render_ArrayJagged_AddArray: appends a zeroed 32-byte element to an arena-backed vector, doubling its
// capacity (starting at 16) when full, and returns the new element.

struct ArenaElement
{
    void* a;
    void* b;
    void* c;
    void* d;
};

struct Arena;

void* Scaleform_Render_LinearHeap_Alloc(Arena* a_arena, unsigned long long a_bytes);

struct ArenaVector
{
    ArenaElement* Scaleform_Render_ArrayJagged_AddArray();

    Arena* arena;
    ArenaElement* data;
    unsigned long long size;
    unsigned long long capacity;
};

ArenaElement* ArenaVector::Scaleform_Render_ArrayJagged_AddArray()
{
    if (size >= capacity) {
        if (size) {
            ArenaElement* grown = static_cast<ArenaElement*>(Scaleform_Render_LinearHeap_Alloc(arena, capacity * 64));
            memcpy(grown, data, size * 32);
            data = grown;
            capacity = capacity * 2;
        } else {
            capacity = 16;
            data = static_cast<ArenaElement*>(Scaleform_Render_LinearHeap_Alloc(arena, 0x200));
        }
    }
    ArenaElement* e = data + size;
    e->a = 0;
    e->b = 0;
    e->c = 0;
    e->d = 0;
    ++size;
    return e;
}
}   // namespace ns_Scaleform_Render_ArrayJagged_AddArray

// @f4 0x1423724a0  Scaleform/render/Render_Tessellator.h:542
namespace ns_Scaleform_Render_Tessellator_AddVertex {
extern "C" void Scaleform_Render_ArrayPaged_allocPage_Tessellator_SrcVertexType(void* self, uint64_t index);

struct Tessellator {
    uint8_t unk00[0x70];
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    void* unk90;
};

extern "C" void Scaleform_Render_Tessellator_AddVertex(Tessellator* self, float x, float y)
{
    uint64_t idx = self->unk78 >> 4;
    uint8_t* base = reinterpret_cast<uint8_t*>(self) + 0x70;
    float pair[2];
    pair[0] = x;
    pair[1] = y;
    if (idx >= *reinterpret_cast<uint64_t*>(base + 0x10)) {
        Scaleform_Render_ArrayPaged_allocPage_Tessellator_SrcVertexType(base, idx);
    }
    uint32_t edx = *reinterpret_cast<uint32_t*>(base + 8);
    void** table = *reinterpret_cast<void***>(base + 0x20);
    uint64_t value = *reinterpret_cast<uint64_t*>(pair);
    uint64_t* slot = reinterpret_cast<uint64_t*>(table[idx]);
    slot[edx & 0xF] = value;
    ++*reinterpret_cast<uint64_t*>(base + 8);
}
}   // namespace ns_Scaleform_Render_Tessellator_AddVertex

// @f4 0x142372770  Scaleform/render/Render_Tessellator.cpp:90
namespace ns_Scaleform_Render_Tessellator_Clear {
extern "C" void Scaleform_Render_LinearHeap_ClearAndRelease(void* buffer);

struct BindingSlot {
    uint64_t f00;
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;

    void Clear() {
        f10 = 0;
        f08 = 0;
        f00 = 0;
        f18 = 0;
    }
};

struct BindingSlotPadded : BindingSlot {
    uint64_t pad20;
};

struct RenderContext {
    uint64_t pad00;
    void* resourceA;
    void* resourceB;
    uint8_t pad18[0x23 - 0x18];
    uint8_t dirtyFlag;
    uint8_t pad24[0x30 - 0x24];
    uint64_t q30;
    uint64_t q38;
    uint32_t d40;
    uint8_t pad44[0x50 - 0x44];
    BindingSlotPadded slot50;
    BindingSlot slot78;
    uint32_t d98;
    uint8_t pad9c[0xa8 - 0x9c];
    BindingSlotPadded slota8;
    BindingSlotPadded slotd0;
    uint64_t qf8;
    uint64_t q100;
    uint64_t pad108;
    BindingSlotPadded slots110[6];
    uint64_t q200;
    uint64_t q208;
    float minX;
    float maxX;
    float maxY;
    float minY;
    float minZ;
    uint8_t pad224[0x230 - 0x224];
    BindingSlotPadded slots230[7];
    uint64_t q348;
    uint64_t q350;
    uint64_t pad358;
    BindingSlotPadded slot360;
    uint64_t q388;
    uint64_t q390;
    uint64_t q398;
    uint8_t pad3a0[0x3c0 - 0x3a0];
    BindingSlotPadded slots3c0[3];
    uint64_t q438;
    uint64_t q440;
    uint64_t pad448;
    BindingSlotPadded slots450[7];

    void Reset();
};

// Resets cached resource bindings, bounds, and state slots, then frees backing arrays.
// src: reasoned name
void RenderContext::Reset() {
    minX = -1e30f;
    maxX = 1e30f;
    maxY = 1e30f;
    minY = -1e30f;
    minZ = -1e30f;
    d98 = 0;
    dirtyFlag = 0;
    d40 = 0;
    q30 = 0;
    q38 = 0;
    slot50.Clear();
    slot78.Clear();
    slota8.Clear();
    slotd0.Clear();
    qf8 = 0;
    q100 = 0;
    slots110[0].Clear();
    slots110[1].Clear();
    slots110[2].Clear();
    slots110[3].Clear();
    slots110[4].Clear();
    slots110[5].Clear();
    q200 = 0;
    q208 = 0;
    slots230[0].Clear();
    slots230[1].Clear();
    slots230[2].Clear();
    slots230[3].Clear();
    slots230[4].Clear();
    slots230[5].Clear();
    slots230[6].Clear();
    q348 = 0;
    q350 = 0;
    slot360.Clear();
    q388 = 0;
    q398 = 0;
    q390 = 0;
    slots3c0[0].Clear();
    slots3c0[1].Clear();
    slots3c0[2].Clear();
    q438 = 0;
    q440 = 0;
    slots450[0].Clear();
    slots450[1].Clear();
    slots450[2].Clear();
    slots450[3].Clear();
    slots450[4].Clear();
    slots450[5].Clear();
    slots450[6].Clear();
    Scaleform_Render_LinearHeap_ClearAndRelease(resourceA);
    Scaleform_Render_LinearHeap_ClearAndRelease(resourceB);
}
}   // namespace ns_Scaleform_Render_Tessellator_Clear

// @f4 0x142372e50  Scaleform/render/Render_Tessellator.cpp:367
namespace ns_Scaleform_Render_Tessellator_ClosePath {
namespace Scaleform {
namespace Render {

template<class T, int N1, int N2>
class ArrayPaged {
public:
    void* pHeap;                   // +0x00
    unsigned __int64 Size;         // +0x08
    unsigned __int64 NumPages;     // +0x10
    unsigned __int64 MaxPages;     // +0x18
    T** Pages;                     // +0x20

private:
    void allocPage(unsigned __int64 nb) throw();

public:

    const T& operator[](unsigned __int64 i) const {
        return Pages[i >> N1][i & ((1 << N1) - 1)];
    }

    const T& Back() const {
        return (*this)[Size - 1];
    }

    void PushBack(const T& val) {
        unsigned __int64 nb = Size >> N1;
        if (nb >= NumPages) {
            allocPage(nb);
        }
        Pages[nb][Size & ((1 << N1) - 1)] = val;
        ++Size;
    }
};

class Tessellator {
public:
    struct SrcVertexType {
        float x, y;
    };

    char pad00[0x70];
    ArrayPaged<SrcVertexType, 4, 16> Vertices; // +0x70
    unsigned int LastVertex;                   // +0x98

    void ClosePath();
};

void Tessellator::ClosePath() {
    if (Vertices.Size > static_cast<unsigned __int64>(LastVertex + 2)) {
        if (Vertices[LastVertex].x != Vertices.Back().x ||
            Vertices[LastVertex].y != Vertices.Back().y) {
            Vertices.PushBack(Vertices[LastVertex]);
        }
    }
}

}
}
}   // namespace ns_Scaleform_Render_Tessellator_ClosePath

// @f4 0x142372fa0  Scaleform/render/Render_Tessellator.cpp:381
namespace ns_Scaleform_Render_Tessellator_FinalizePath {
// src: PC_PDB_2019 0x142372fa0 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, virtual slots, template arguments)
namespace Scaleform
{
    namespace Render
    {
        class LinearHeap;

        // src: PDB 1.10.155 (members, PushBack, CutAt, GetSize, allocPage)
        template <class T, int Bits, int Grow>
        class ArrayPaged
        {
        public:
            void PushBack(const T& value)
            {
                unsigned __int64 page = Size >> Bits;
                if (page >= NumPages)
                {
                    allocPage(page);
                }
                Pages[page][Size & ((1 << Bits) - 1)] = value;
                Size++;
            }

            void CutAt(unsigned __int64 newSize)
            {
                if (newSize < Size)
                {
                    Size = newSize;
                }
            }

            unsigned __int64 GetSize() const { return Size; }

            LinearHeap* pHeap;
            unsigned __int64 Size;
            unsigned __int64 NumPages;
            unsigned __int64 MaxPages;
            T** Pages;

        private:
            void allocPage(unsigned __int64 page);
        };

        // src: PDB 1.10.155 (slots)
        class TessBase
        {
        public:
            virtual ~TessBase();
            virtual void unknownVirtual008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void FinalizePath(unsigned int leftStyle, unsigned int rightStyle, bool leftComplex,
                                      bool rightComplex) = 0;
        };

        // src: PDB 1.10.155 (base, members, PathType, SrcVertexType, FinalizePath, addStyle)
        class Tessellator : public TessBase
        {
        public:
            struct PathType
            {
                unsigned int start;
                unsigned int end;
                unsigned int leftStyle;
                unsigned int rightStyle;
            };

            struct SrcVertexType;

            virtual void FinalizePath(unsigned int leftStyle, unsigned int rightStyle, bool leftComplex,
                                      bool rightComplex);

            uint8_t unknown008[0x19];
            bool StrokerMode;
            uint8_t unknown022[0x26];
            ArrayPaged<PathType, 4, 4> Paths;
            ArrayPaged<SrcVertexType, 4, 16> SrcVertices;
            unsigned int LastVertex;

        private:
            void addStyle(unsigned int style, bool complex);
        };

        void Tessellator::FinalizePath(unsigned int leftStyle, unsigned int rightStyle, bool leftComplex,
                                       bool rightComplex)
        {
            if (SrcVertices.GetSize() < LastVertex + 2 || leftStyle == rightStyle)
            {
                SrcVertices.CutAt(LastVertex);
                return;
            }

            if (StrokerMode)
            {
                // a stroker keeps only the paths with exactly one filled side
                if ((leftStyle == 0) == (rightStyle == 0))
                {
                    SrcVertices.CutAt(LastVertex);
                    return;
                }
                if (leftStyle)
                {
                    leftStyle = 1;
                }
                if (rightStyle)
                {
                    rightStyle = 1;
                }
                leftComplex = rightComplex = false;
            }

            addStyle(leftStyle, leftComplex);
            addStyle(rightStyle, rightComplex);
            PathType path;
            path.start = LastVertex;
            path.end = (unsigned int)SrcVertices.GetSize() - 1;
            path.leftStyle = leftStyle;
            path.rightStyle = rightStyle;
            Paths.PushBack(path);
            LastVertex = (unsigned int)SrcVertices.GetSize();
        }
    }
}
}   // namespace ns_Scaleform_Render_Tessellator_FinalizePath

// @f4 0x142373100  Scaleform/render/Render_Tessellator.h:268
struct Scaleform_Render_Tessellator_GetLastX_Entry
{
    float    value;
    uint32_t unk04;
};

// Reasoned: a deque of 16-entry blocks; the value of the last entry.
struct Scaleform_Render_Tessellator_GetLastX_Deque
{
    float Scaleform_Render_Tessellator_GetLastX() const;

    uint8_t          unk00[0x78];
    uint64_t         count; // 0x78
    uint8_t          unkPad[0x10];
    Scaleform_Render_Tessellator_GetLastX_Entry**   map;   // 0x90
};

float Scaleform_Render_Tessellator_GetLastX_Deque::Scaleform_Render_Tessellator_GetLastX() const
{
    uint64_t i = count - 1;
    return map[i >> 4][i & 0xf].value;
}

// @f4 0x142373130  Scaleform/render/Render_Tessellator.h:269
struct Scaleform_Render_Tessellator_GetLastY_Entry
{
    float    first;
    float    value; // 0x04

};

// Reasoned: a deque of 16-entry blocks; the value (+4) of the last entry.
struct Scaleform_Render_Tessellator_GetLastY_Deque
{
    float Scaleform_Render_Tessellator_GetLastY() const;

    uint8_t          unk00[0x78];
    uint64_t         count; // 0x78
    uint8_t          unkPad[0x10];
    Scaleform_Render_Tessellator_GetLastY_Entry**  map;   // 0x90
};

float Scaleform_Render_Tessellator_GetLastY_Deque::Scaleform_Render_Tessellator_GetLastY() const
{
    uint64_t i = count - 1;
    return map[i >> 4][i & 0xf].value;
}

// @f4 0x142373160  Scaleform/render/Render_Tessellator.cpp:2099
namespace ns_Scaleform_Render_Tessellator_GetMesh {
namespace Scaleform { namespace Render {

struct TessMesh
{
    uint32_t MeshIdx;
    uint32_t Style1;
    uint32_t Style2;
    uint32_t Flags1;
    uint32_t Flags2;
    uint32_t StartVertex;
    uint32_t VertexCount;
};

class Tessellator
{
public:
    void GetMesh(unsigned meshIdx, TessMesh* mesh) const;

    char pad0[0x378];
    TessMesh** MeshPages;
};

// src: PC_PDB_2019 0x142373160
void Tessellator::GetMesh(unsigned meshIdx, TessMesh* mesh) const
{
    *mesh = MeshPages[meshIdx >> 4][meshIdx & 15];
    mesh->StartVertex = 0;
}

}}
}   // namespace ns_Scaleform_Render_Tessellator_GetMesh

// @f4 0x1423731c0  Scaleform/render/Render_Tessellator.h:284
namespace ns_Scaleform_Render_Tessellator_GetMeshCount {
struct Tessellator {
    char m_pad[0x360];
    int m_value;
};

int Scaleform_Render_Tessellator_GetMeshCount(Tessellator* self) { return self->m_value; }
}   // namespace ns_Scaleform_Render_Tessellator_GetMeshCount

// @f4 0x1423731d0  Scaleform/render/Render_Tessellator.h:286
struct Scaleform_Render_Tessellator_GetMeshTriangleCount_Entry
{
    uint32_t value;
    uint8_t  unk04[0x1c];
};

// Reasoned: the value of entry i (32-byte entries at 0x388).
struct Scaleform_Render_Tessellator_GetMeshTriangleCount_Table
{
    uint32_t Scaleform_Render_Tessellator_GetMeshTriangleCount(uint32_t index) const;

    uint8_t              unk000[0x388];
    Scaleform_Render_Tessellator_GetMeshTriangleCount_Entry* entries; // 0x388
};

uint32_t Scaleform_Render_Tessellator_GetMeshTriangleCount_Table::Scaleform_Render_Tessellator_GetMeshTriangleCount(uint32_t index) const
{
    return entries[index].value;
}

// @f4 0x1423731f0  Scaleform/render/Render_Tessellator.h:285
uint32_t Scaleform_Render_Tessellator_GetMeshVertexCount(uint64_t self, uint64_t meshIdx)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x378);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + ((static_cast<uint64_t>(static_cast<uint32_t>(meshIdx)) >> 4) * 8));
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(value2 + (static_cast<uint64_t>((static_cast<uint32_t>(meshIdx) & 15)) * 0x1c) + 0x18);
    return value3;
}

// @f4 0x142373220  Scaleform/render/render_containers.h:376
// A 32-byte element whose first member is a pointer.
struct Element32
{
	void* m_value;  // 00
	void* unk08;
	void* unk10;
	void* unk18;
};

// An object whose array of 32-byte elements starts at the pointer held at +8.
struct Element32Owner
{
	void* unk00;
	Element32* m_elements;  // 08

	void* Scaleform_Render_ArrayJagged_GetSize(unsigned __int64 a_index);
};

// Returns the first member of element a_index.
void* Element32Owner::Scaleform_Render_ArrayJagged_GetSize(unsigned __int64 a_index)
{
	return m_elements[a_index].m_value;
}

// @f4 0x142373230  Scaleform/render/render_containers.h:220
namespace ns_Scaleform_Render_ArrayPaged_unsigned_int_3_4_GetSize {
struct Getter {
    void* f00;
    void* value08;
};

void* Scaleform_Render_ArrayPaged_unsigned_int_3_4_GetSize(Getter* self) {
    return self->value08;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_unsigned_int_3_4_GetSize

// @f4 0x142373240  Scaleform/render/render_containers.h:220
// Object accessor: returns the pointer held at offset 8.
class Unk {
public:
    void* unk00;
    void* unk08;
    void* Scaleform_Render_ArrayPaged_unsigned_int_4_16_GetSize();
};

void* Unk::Scaleform_Render_ArrayPaged_unsigned_int_4_16_GetSize() {
    return unk08;
}

// @f4 0x142373250  Scaleform/render/render_containers.h:220
// Scaleform_Render_ArrayPaged_GetSize_Tessellator_MonoChainType_8 (0x142373250): returns the 8-byte member at offset 0x8.
// The class is not yet in include/ (owner unknown), so a stand-in class carries the
// layout; only the member's offset matters for this getter.  src: reasoned name
struct F4Block {
    void* unk00;  // offset 0x0
    void* unk08;  // offset 0x8

    void* Scaleform_Render_ArrayPaged_GetSize_Tessellator_MonoChainType_8();
};

void* F4Block::Scaleform_Render_ArrayPaged_GetSize_Tessellator_MonoChainType_8() {
    return unk08;
}

// @f4 0x142373260  Scaleform/render/render_containers.h:220
namespace ns_Scaleform_Render_ArrayPaged_GetSize_MonoVertexType_2 {
struct Getter {
    void* f00;
    void* value08;
};

void* Scaleform_Render_ArrayPaged_GetSize_MonoVertexType_2(Getter* self) {
    return self->value08;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_GetSize_MonoVertexType_2

// @f4 0x142373270  Scaleform/render/render_containers.h:220
struct ObjectWithPointer8 {
  void *unk00;
  void *pointer8;
};

void *Scaleform_Render_ArrayPaged_GetSize_MonoVertexType_8(ObjectWithPointer8 *object) { return object->pointer8; }

// @f4 0x142373280  Scaleform/render/render_containers.h:220
namespace ns_Scaleform_Render_ArrayPaged_GetSize_EdgeType {
struct Getter {
    void* f00;
    void* value08;
};

void* Scaleform_Render_ArrayPaged_GetSize_EdgeType(Getter* self) {
    return self->value08;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_GetSize_EdgeType

// @f4 0x142373290  Scaleform/render/render_containers.h:220
namespace ns_Scaleform_Render_ArrayPaged_GetSize_InnerQuadType {
struct Getter {
    void* f00;
    void* value08;
};

void* Scaleform_Render_ArrayPaged_GetSize_InnerQuadType(Getter* self) {
    return self->value08;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_GetSize_InnerQuadType

// @f4 0x1423732a0  Scaleform/render/render_containers.h:220
namespace ns_Scaleform_Render_ArrayPaged_GetSize_Tessellator_IntersectionType {
struct Getter {
    void* f00;
    void* value08;
};

void* Scaleform_Render_ArrayPaged_GetSize_Tessellator_IntersectionType(Getter* self) {
    return self->value08;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_GetSize_Tessellator_IntersectionType

// @f4 0x1423732b0  Scaleform/render/render_containers.h:220
namespace ns_Scaleform_Render_ArrayPaged_GetSize_Tessellator_MonoChainType {
struct Getter {
    void* f00;
    void* value08;
};

void* Scaleform_Render_ArrayPaged_GetSize_Tessellator_MonoChainType(Getter* self) {
    return self->value08;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_GetSize_Tessellator_MonoChainType

// @f4 0x1423732c0  Scaleform/render/render_containers.h:220
namespace ns_Scaleform_Render_ArrayPaged_GetSize_Tessellator_MonoVertexType {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* Scaleform_Render_ArrayPaged_GetSize_Tessellator_MonoVertexType(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_GetSize_Tessellator_MonoVertexType

// @f4 0x1423732d0  Scaleform/render/render_containers.h:220
namespace ns_Scaleform_Render_ArrayPaged_GetSize_MonotoneType {
struct Getter {
    void* f00;
    void* value08;
};

void* Scaleform_Render_ArrayPaged_GetSize_MonotoneType(Getter* self) {
    return self->value08;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_GetSize_MonotoneType

// @f4 0x1423732e0  Scaleform/render/render_containers.h:220
// The holder whose second pointer field this accessor returns.
struct Holder {
    void* unk00;
    void* unk08;
};

// Return the pointer stored at offset 8 of the holder.
void* Scaleform_Render_ArrayPaged_GetSize_OuterEdgeType(Holder* self)
{
    return self->unk08;
}

// @f4 0x1423732f0  Scaleform/render/render_containers.h:220
namespace ns_Scaleform_Render_ArrayPaged_GetSize_Tessellator_PathType {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* Scaleform_Render_ArrayPaged_GetSize_Tessellator_PathType(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_GetSize_Tessellator_PathType

// @f4 0x142373300  Scaleform/render/render_containers.h:220
namespace ns_Scaleform_Render_ArrayPaged_GetSize_PendingEndType {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* Scaleform_Render_ArrayPaged_GetSize_PendingEndType(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_GetSize_PendingEndType

// @f4 0x142373310  Scaleform/render/render_containers.h:220
namespace ns_Scaleform_Render_ArrayPaged_GetSize_ScanChainType {
struct Object
{
    void *field00;
    void *value;
};

void *Scaleform_Render_ArrayPaged_GetSize_ScanChainType(const Object *object)
{
    return object->value;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_GetSize_ScanChainType

// @f4 0x142373320  Scaleform/render/render_containers.h:220
namespace ns_Scaleform_Render_ArrayPaged_GetSize_StarVertexType {
struct Getter {
    void* f00;
    void* value08;
};

void* Scaleform_Render_ArrayPaged_GetSize_StarVertexType(Getter* self) {
    return self->value08;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_GetSize_StarVertexType

// @f4 0x142373330  Scaleform/render/render_containers.h:220
namespace ns_Scaleform_Render_ArrayPaged_GetSize_StrokerEdgeType {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* Scaleform_Render_ArrayPaged_GetSize_StrokerEdgeType(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_GetSize_StrokerEdgeType

// @f4 0x142373340  Scaleform/render/render_containers.h:220
namespace ns_Scaleform_Render_ArrayPaged_Scaleform_Render_TessMesh_4_4_GetSize {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* Scaleform_Render_ArrayPaged_Scaleform_Render_TessMesh_4_4_GetSize(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_Scaleform_Render_TessMesh_4_4_GetSize

// @f4 0x142373350  Scaleform/render/render_containers.h:220
namespace ns_Scaleform_Render_ArrayPaged_Scaleform_Render_TessVertex_4_16_GetSize {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* Scaleform_Render_ArrayPaged_Scaleform_Render_TessVertex_4_16_GetSize(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_Scaleform_Render_TessVertex_4_16_GetSize

// @f4 0x142373360  Scaleform/render/render_containers.h:220
namespace ns_Scaleform_Render_ArrayPaged_GetSize_TmpEdgeAAType {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* Scaleform_Render_ArrayPaged_GetSize_TmpEdgeAAType(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_GetSize_TmpEdgeAAType

// @f4 0x142373370  Scaleform/render/render_containers.h:531
namespace ns_Scaleform_Render_ArrayUnsafe_int_GetSize {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* Scaleform_Render_ArrayUnsafe_int_GetSize(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_Scaleform_Render_ArrayUnsafe_int_GetSize

// @f4 0x142373380  Scaleform/render/render_containers.h:531
namespace ns_Scaleform_Render_ArrayUnsafe_unsigned_long_GetSize {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* Scaleform_Render_ArrayUnsafe_unsigned_long_GetSize(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_Scaleform_Render_ArrayUnsafe_unsigned_long_GetSize

// @f4 0x142373390  Scaleform/render/render_containers.h:531
namespace ns_Scaleform_Render_ArrayUnsafe_GetSize_Tessellator {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* Scaleform_Render_ArrayUnsafe_GetSize_Tessellator(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_Scaleform_Render_ArrayUnsafe_GetSize_Tessellator

// @f4 0x1423733a0  Scaleform/render/render_containers.h:319
namespace ns_Scaleform_Render_ArrayJagged_ArrayAdaptor_GetSize {
struct Object
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t Scaleform_Render_ArrayJagged_ArrayAdaptor_GetSize(const Object* object)
{
    return object->value;
}
}   // namespace ns_Scaleform_Render_ArrayJagged_ArrayAdaptor_GetSize

// @f4 0x1423733b0  Scaleform/render/Render_Tessellator.cpp:417
namespace ns_Scaleform_Render_Tessellator_GetSrcBounds {
// src: PC_PDB_2019 0x1423733b0 (function name, class names)
// src: PDB 1.10.155 (member, parameter and local names, layouts, template arguments, helper names)
namespace Scaleform
{
    namespace Render
    {
        class LinearHeap;

        // src: PDB 1.10.155 (members, GetSize, operator[])
        template <class T, int Bits, int Grow>
        class ArrayPaged
        {
        public:
            unsigned __int64 GetSize() const { return Size; }

            const T& operator[](unsigned __int64 index) const
            {
                return Pages[index >> Bits][index & ((1 << Bits) - 1)];
            }

            LinearHeap* pHeap;
            unsigned __int64 Size;
            unsigned __int64 NumPages;
            unsigned __int64 MaxPages;
            T** Pages;
        };

        // src: PDB 1.10.155 (slot 0)
        class TessBase
        {
        public:
            virtual ~TessBase();
        };

        // src: PDB 1.10.155 (base, members, nested type, GetSrcBounds)
        class Tessellator : public TessBase
        {
        public:
            struct SrcVertexType
            {
                float x;
                float y;
            };

            void GetSrcBounds(float* x1, float* y1, float* x2, float* y2) const;

            uint8_t unknown008[0x68];
            ArrayPaged<SrcVertexType, 4, 16> SrcVertices;
        };

        void Tessellator::GetSrcBounds(float* x1, float* y1, float* x2, float* y2) const
        {
            // start from an empty box and grow it around every source vertex
            float lowX = 1e30f;
            float lowY = 1e30f;
            float highX = -1e30f;
            float highY = -1e30f;
            for (unsigned __int64 index = 0; index < SrcVertices.GetSize(); ++index)
            {
                SrcVertexType v = SrcVertices[index];
                if (v.x < lowX)
                    lowX = v.x;
                if (v.y < lowY)
                    lowY = v.y;
                if (v.x > highX)
                    highX = v.x;
                if (v.y > highY)
                    highY = v.y;
            }
            *x1 = lowX;
            *y1 = lowY;
            *x2 = highX;
            *y2 = highY;
        }
    }
}
}   // namespace ns_Scaleform_Render_Tessellator_GetSrcBounds

// @f4 0x1423735b0  Scaleform/render/Render_Tessellator.cpp:2122
namespace ns_Scaleform_Render_Tessellator_GetTrianglesI16 {
namespace Scaleform
{
namespace Render
{
struct TessVertex
{
    float x;
    float y;
    uint16_t Idx;
    uint16_t Styles[2];
    uint16_t Flags;
    uint32_t unk10;
};

struct TessMesh;

class TessBase
{
public:
    virtual ~TessBase() {}
};

class Tessellator : public TessBase
{
public:
    struct TriangleType
    {
        uint32_t V[3];
        uint32_t E[3];
    };

    template <class T, int PageSh>
    struct ArrayPaged
    {
        uint64_t unk00[4];
        T** Pages;

        const T& operator[](size_t i) const
        {
            return Pages[i >> PageSh][i & ((1 << PageSh) - 1)];
        }
    };

    struct TrianglePageArray
    {
        uint64_t unk00[3];
        TriangleType** Pages;

        const TriangleType& operator[](size_t i) const
        {
            return Pages[i >> 4][i & 0xf];
        }
    };

    struct ArrayJaggedTriangles
    {
        uint64_t unk00;
        TrianglePageArray* Meshes;
    };

    virtual void GetTrianglesI16(unsigned int meshIdx, unsigned short* idx, unsigned int start, unsigned int num) const;

    uint8_t unk08[0x310];
    ArrayPaged<TessVertex, 4> MeshVertices;
    uint8_t unk340[0x40];
    ArrayJaggedTriangles MeshTriangles;
};

// src: PC_PDB_2019 0x1423735b0
void Tessellator::GetTrianglesI16(unsigned int meshIdx, unsigned short* idx, unsigned int start, unsigned int num) const
{
    for (unsigned int i = 0; i < num; ++i)
    {
        const TriangleType& tri = MeshTriangles.Meshes[meshIdx][start + i];
        *idx++ = MeshVertices[tri.V[0]].Idx;
        *idx++ = MeshVertices[tri.V[1]].Idx;
        *idx++ = MeshVertices[tri.V[2]].Idx;
    }
}
}
}
}   // namespace ns_Scaleform_Render_Tessellator_GetTrianglesI16

// @f4 0x1423736a0  Scaleform/render/Render_Tessellator.h:293
namespace ns_Scaleform_Render_Tessellator_GetVertexCount {
struct Tessellator {
    char m_pad[0x320];
    int m_value;
};

int Scaleform_Render_Tessellator_GetVertexCount(Tessellator* self) { return self->m_value; }
}   // namespace ns_Scaleform_Render_Tessellator_GetVertexCount

// @f4 0x1423736b0  Scaleform/render/Render_Tessellator.cpp:2106
namespace ns_Scaleform_Render_Tessellator_GetVertices {
// Tessellated vertex: position, index, two style words, flags and owning mesh.
struct TessVertex {
    float x;
    float y;
    uint32_t idx;
    uint16_t styles[2];
    uint16_t flags;
    uint16_t mesh;
};

// Output mesh state: its index and the next vertex to scan.
struct TessMesh {
    uint32_t meshIdx;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t startVertex;
};

// Paged array of vertices, 16 per page.
struct TessVertexPages {
    uint64_t size;
    uint64_t unk08;
    uint64_t unk10;
    TessVertex** pages;
    const TessVertex& operator[](uint64_t index) const { return pages[index >> 4][index & 15]; }
    uint64_t GetSize() const { return size; }
};

struct Tessellator {
    // The vertex pages sit at +0x320 of the tessellator.
    const TessVertexPages& GetMeshVertices() const {
        return *reinterpret_cast<const TessVertexPages*>(reinterpret_cast<const uint8_t*>(this) + 0x320);
    }
    uint32_t GetVertices(TessMesh* mesh, TessVertex* vertices, uint32_t count);
};

// Copies up to count vertices that belong to the mesh, advancing its scan position.
uint32_t Tessellator::GetVertices(TessMesh* mesh, TessVertex* vertices, uint32_t num) {
    uint32_t i = 0;
    while (i < num && mesh->startVertex < GetMeshVertices().GetSize()) {
        const TessVertex& vertex = GetMeshVertices()[mesh->startVertex];
        if (vertex.mesh == mesh->meshIdx)
            vertices[i++] = GetMeshVertices()[mesh->startVertex];
        ++mesh->startVertex;
    }
    return i;
}
}   // namespace ns_Scaleform_Render_Tessellator_GetVertices

// @f4 0x142373780  Scaleform/render/render_math2d.h:277
namespace ns_Scaleform_Render_Math2D_Intersection {
namespace Scaleform
{
    namespace Render
    {
        namespace Math2D
        {
            bool Intersection(float ax, float ay, float bx, float by, float cx, float cy, float dx, float dy, float* x, float* y, float epsilon);
        }
    }
}

// Intersection point of lines AB and CD; false when they are (nearly) parallel.
// src: PC_PDB_2019 0x142373780
bool Scaleform::Render::Math2D::Intersection(float ax, float ay, float bx, float by, float cx, float cy, float dx, float dy, float* x, float* y, float epsilon)
{
    float na = (ay - cy) * (dx - cx) - (ax - cx) * (dy - cy);
    float den = (dy - cy) * (bx - ax) - (dx - cx) * (by - ay);

    if (float(fabs(den)) < epsilon)
        return false;

    float u = na / den;
    *x = ax + u * (bx - ax);
    *y = ay + u * (by - ay);
    return true;
}
}   // namespace ns_Scaleform_Render_Math2D_Intersection

// @f4 0x1423738b0  Scaleform/render/render_math2d.h:122
namespace ns_Scaleform_Render_Math2D_LinePointDistance_float {
extern "C" float sqrtf_2(float x);

extern "C" float Scaleform_Render_Math2D_LinePointDistance_float(float x1, float y1, float x2, float y2, float x, float y)
{
    float dx = x2 - x1;
    float dy = y2 - y1;
    float len = sqrtf_2(dy * dy + dx * dx);
    if (len == 0.0f) {
        float ex = x - x1;
        float ey = y - y1;
        return sqrtf_2(ey * ey + ex * ex);
    }
    float nx = x - x2;
    float ny = y - y2;
    return (nx * dy - ny * dx) / len;
}
}   // namespace ns_Scaleform_Render_Math2D_LinePointDistance_float

// @f4 0x1423739f0  Scaleform/render/render_containers.h:381
namespace ns_Scaleform_Render_ArrayJagged_PushBack {
struct TriangleType
{
    uint64_t a;
    uint64_t b;
    uint64_t c;
};

struct Arena
{
    uint64_t count;                 // 0x00: low 4 bits = slot, rest = block
    uint64_t blocks;                // 0x08
    uint64_t pad10;
    TriangleType** table;        // 0x18
};

void InsertSplitArenaPointerTableBlock(void* const* self, uint64_t* arena, uint64_t block);

struct ArenaSet
{
    void* first;                    // 0x00
    Arena* arenas;        // 0x08

    void Scaleform_Render_ArrayJagged_PushBack(uint64_t index, const TriangleType* value);
};

void ArenaSet::Scaleform_Render_ArrayJagged_PushBack(uint64_t i, const TriangleType* val)
{
    Arena* arena = &arenas[i];
    uint64_t block = arena->count >> 4;
    if (block >= arena->blocks)
        InsertSplitArenaPointerTableBlock(&first, &arena->count, block);
    TriangleType* slot = &arena->table[block][arena->count & 0xf];
    *slot = *val;
    ++arenas[i].count;
}
}   // namespace ns_Scaleform_Render_ArrayJagged_PushBack

// @f4 0x142373a90  Scaleform/render/render_containers.h:204
namespace ns_Scaleform_Render_ArrayPaged_unsigned_int_3_4_PushBack {
struct IntegerBlockStorage
{
    void* owner;
    unsigned __int64 size;
    unsigned __int64 blockCount;
    void* allocator;
    int** blocks;
};

extern void Scaleform_Render_ArrayPaged_unsigned_int_3_4_allocPage(IntegerBlockStorage* storage, unsigned __int64 blockIndex);

// src: reasoned name; appends an integer to segmented storage with eight integers per block.
void AppendIntegerToBlockStorage(IntegerBlockStorage* storage, const int* val)
{
    unsigned __int64 blockIndex = storage->size >> 3;
    if (blockIndex >= storage->blockCount)
        Scaleform_Render_ArrayPaged_unsigned_int_3_4_allocPage(storage, blockIndex);
    unsigned int offset = static_cast<unsigned int>(storage->size) & 7;
    storage->blocks[blockIndex][offset] = *val;
    ++storage->size;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_unsigned_int_3_4_PushBack

// @f4 0x142373af0  Scaleform/render/render_containers.h:204
namespace ns_Scaleform_Render_ArrayPaged_unsigned_int_4_16_PushBack {
extern "C" void Scaleform_Render_ArrayPaged_unsigned_int_4_16_allocPage(void* self, uint64_t count);

struct Cls {
    uint8_t unk00[8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unk18[8];
    uint32_t** blocks;
};

extern "C" void Scaleform_Render_ArrayPaged_unsigned_int_4_16_PushBack(Cls* self, uint32_t* val)
{
    uint64_t index = self->count >> 4;
    if (index >= self->capacity) {
        Scaleform_Render_ArrayPaged_unsigned_int_4_16_allocPage(self, index);
    }
    uint32_t offset = static_cast<uint32_t>(self->count) & 0xF;
    uint32_t* block = self->blocks[index];
    block[offset] = *val;
    ++self->count;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_unsigned_int_4_16_PushBack

// @f4 0x142373b50  Scaleform/render/render_containers.h:204
namespace ns_Scaleform_Render_ArrayPaged_PushBack_Tessellator_MonoChainType_8 {
// A segmented array of pointers: 16 items per block.
struct BlockList {
    void* vftable;       // 00
    uint64_t count;      // 08
    uint64_t blockCount; // 10
    char pad18[8];
    void*** blocks;      // 20

    void Scaleform_Render_ArrayPaged_PushBack_Tessellator_MonoChainType_8(void* const& item);
};
// Make room for block `block`.
void Scaleform_Render_ArrayPaged_allocPage_Tessellator_MonoChainType_8(BlockList* list, uint64_t block);

// Append `item`, adding a block when the last one is full.
void BlockList::Scaleform_Render_ArrayPaged_PushBack_Tessellator_MonoChainType_8(void* const& val)
{
    uint64_t block = count >> 4;
    if (block >= blockCount)
    {
        Scaleform_Render_ArrayPaged_allocPage_Tessellator_MonoChainType_8(this, block);
    }
    blocks[block][count & 0xf] = val;
    ++count;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_PushBack_Tessellator_MonoChainType_8

// @f4 0x142373bb0  Scaleform/render/render_containers.h:204
namespace ns_Scaleform_Render_ArrayPaged_PushBack_MonoVertexType_2 {
struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t blockCount;
    uint8_t unknown018[0x8];
    uint64_t** blocks;
};

void Scaleform_Render_ArrayPaged_allocPage_MonoVertexType_2(Object* object, uint64_t blockIndex);

void Scaleform_Render_ArrayPaged_PushBack_MonoVertexType_2(Object* object, uint64_t* val)
{
    uint64_t blockIndex = object->count >> 4;
    if (blockIndex >= object->blockCount)
        Scaleform_Render_ArrayPaged_allocPage_MonoVertexType_2(object, blockIndex);
    object->blocks[blockIndex][(uint32_t)object->count & 0xf] = *val;
    object->count++;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_PushBack_MonoVertexType_2

// @f4 0x142373c10  Scaleform/render/render_containers.h:204
struct QueuedItem;

// Queue of pointers stored in pages of 16.
struct PagedQueue
{
    void* header;
    size_t count;          // 0x08
    size_t pageCount;      // 0x10
    void* unk18;
    QueuedItem*** pages;   // 0x20

    void Scaleform_Render_ArrayPaged_allocPage_MonoVertexType_8(size_t page);
    void Scaleform_Render_ArrayPaged_PushBack_MonoVertexType_8(QueuedItem* const* item);
};

// Appends the item, adding a page when the last one is full.
void PagedQueue::Scaleform_Render_ArrayPaged_PushBack_MonoVertexType_8(QueuedItem* const* item)
{
    size_t page = count >> 4;
    if (page >= pageCount)
        Scaleform_Render_ArrayPaged_allocPage_MonoVertexType_8(page);
    pages[page][count & 15] = *item;
    ++count;
}

// @f4 0x142373c70  Scaleform/render/render_containers.h:204
namespace ns_Scaleform_Render_ArrayPaged_PushBack_BaseLineType {
struct BaseLineType
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
    uint32_t unknown00c;
    uint32_t unknown010;
    uint32_t unknown014;
    uint32_t unknown018;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t blockCount;
    uint8_t unknown018[0x8];
    BaseLineType** blocks;
};

void Scaleform_Render_ArrayPaged_allocPage_BaseLineType(Object* object, uint64_t blockIndex);

void Scaleform_Render_ArrayPaged_PushBack_BaseLineType(Object* object, const BaseLineType* val)
{
    uint64_t blockIndex = object->count >> 4;
    if (blockIndex >= object->blockCount)
        Scaleform_Render_ArrayPaged_allocPage_BaseLineType(object, blockIndex);
    uint32_t slot = (uint32_t)object->count & 0xf;
    object->blocks[blockIndex][slot] = *val;
    ++object->count;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_PushBack_BaseLineType

// @f4 0x142373cf0  Scaleform/render/render_containers.h:204
namespace ns_Scaleform_Render_ArrayPaged_PushBack_EdgeType {
// A segmented array of pointers: 16 items per block.
struct BlockList {
    void* vftable;       // 00
    uint64_t count;      // 08
    uint64_t blockCount; // 10
    char pad18[8];
    void*** blocks;      // 20

    void Scaleform_Render_ArrayPaged_PushBack_EdgeType(void* const& item);
};
// Make room for block `block`.
void Scaleform_Render_ArrayPaged_allocPage_EdgeType(BlockList* list, uint64_t block);

// Append `item`, adding a block when the last one is full.
void BlockList::Scaleform_Render_ArrayPaged_PushBack_EdgeType(void* const& val)
{
    uint64_t block = count >> 4;
    if (block >= blockCount)
    {
        Scaleform_Render_ArrayPaged_allocPage_EdgeType(this, block);
    }
    blocks[block][count & 0xf] = val;
    ++count;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_PushBack_EdgeType

// @f4 0x142373d50  Scaleform/render/render_containers.h:204
namespace ns_Scaleform_Render_ArrayPaged_PushBack_InnerQuadType {
extern "C" void Scaleform_Render_ArrayPaged_allocPage_InnerQuadType(void* aOwner, size_t aIndex);

struct Elem {
    uint64_t first;
    uint64_t second;
};

struct InnerQuadType {
    Elem items[16];
};

struct SegArray {
    void*   allocator;     // 0x00
    size_t  count;         // 0x08
    size_t  chunkCount;    // 0x10
    size_t  mapCapacity;   // 0x18
    InnerQuadType** chunks;        // 0x20
};

void Scaleform_Render_ArrayPaged_PushBack_InnerQuadType(SegArray* aThis, const Elem* val)
{
    size_t idx = aThis->count >> 4;
    if (idx >= aThis->chunkCount)
        Scaleform_Render_ArrayPaged_allocPage_InnerQuadType(aThis, idx);

    InnerQuadType* chunk = aThis->chunks[idx];
    size_t slot = aThis->count & 0xf;
    chunk->items[slot].first = val->first;
    chunk->items[slot].second = val->second;
    ++aThis->count;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_PushBack_InnerQuadType

// @f4 0x142373db0  Scaleform/render/render_containers.h:204
namespace ns_Scaleform_Render_ArrayPaged_PushBack_Tessellator_IntersectionType {
struct IntersectionType
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
};

struct Container
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    IntersectionType** blocks;
};

void Scaleform_Render_ArrayPaged_allocPage_Tessellator_IntersectionType(Container* container, uint64_t index);

void Scaleform_Render_ArrayPaged_PushBack_Tessellator_IntersectionType(Container* container, IntersectionType* val)
{
    uint64_t index = container->count >> 4;
    if (index >= container->capacity)
    {
        Scaleform_Render_ArrayPaged_allocPage_Tessellator_IntersectionType(container, index);
    }
    uint32_t slot = (uint32_t)container->count & 0xf;
    IntersectionType* block = container->blocks[index];
    IntersectionType* dest = &block[slot];
    dest->unknown000 = val->unknown000;
    dest->unknown004 = val->unknown004;
    dest->unknown008 = val->unknown008;
    ++container->count;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_PushBack_Tessellator_IntersectionType

// @f4 0x142373e20  Scaleform/render/render_containers.h:204
namespace ns_Scaleform_Render_ArrayPaged_PushBack_Tessellator_MonoChainType {
struct MonoChainType {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
};

struct RecordBlock {
    MonoChainType* records;
};

struct RecordPool {
    uint64_t unk00;
    uint64_t count;
    uint64_t blockCapacity;
    uint64_t unk18;
    RecordBlock** blocks;
};

void Scaleform_Render_ArrayPaged_allocPage_Tessellator_MonoChainType(void* pool, uint64_t blockIndex);

void Scaleform_Render_ArrayPaged_PushBack_Tessellator_MonoChainType(RecordPool* pool, const MonoChainType* val)
{
    uint64_t blockIndex = pool->count >> 4;
    if (blockIndex >= pool->blockCapacity)
        Scaleform_Render_ArrayPaged_allocPage_Tessellator_MonoChainType(pool, blockIndex);

    uint32_t slot = (uint32_t)pool->count & 0xf;
    MonoChainType* block = (MonoChainType*)pool->blocks[blockIndex];
    MonoChainType* dest = block + slot;

    *dest = *val;
    pool->count++;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_PushBack_Tessellator_MonoChainType

// @f4 0x142373ec0  Scaleform/render/render_containers.h:204
namespace ns_Scaleform_Render_ArrayPaged_PushBack_Tessellator_MonoVertexType {
struct MonoVertexType
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    MonoVertexType** blocks;
};

void Scaleform_Render_ArrayPaged_allocPage_Tessellator_MonoVertexType(Object* object, uint64_t blockIndex);

void Scaleform_Render_ArrayPaged_PushBack_Tessellator_MonoVertexType(Object* object, const MonoVertexType* val)
{
    uint64_t blockIndex = object->count >> 4;
    if (blockIndex >= object->capacity)
    {
        Scaleform_Render_ArrayPaged_allocPage_Tessellator_MonoVertexType(object, blockIndex);
    }
    uint32_t slot = (uint32_t)object->count & 0xf;
    MonoVertexType* block = object->blocks[blockIndex];
    block[slot] = *val;
    ++object->count;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_PushBack_Tessellator_MonoVertexType

// @f4 0x142373f20  Scaleform/render/render_containers.h:204
namespace ns_Scaleform_Render_ArrayPaged_PushBack_MonotoneType {
// A 32-byte queued record.
struct MonotoneType
{
    uint64_t data[4];
};

// Growable sequence stored in fixed blocks of 16 records.
struct BlockList
{
    uint64_t unk00;
    size_t count;        // 0x08
    size_t blockCount;   // 0x10
    uint64_t unk18;
    MonotoneType** blocks;     // 0x20

    void Scaleform_Render_ArrayPaged_PushBack_MonotoneType(const MonotoneType& record);
};

void Scaleform_Render_ArrayPaged_allocPage_MonotoneType(BlockList* list, size_t blockIndex);

// Appends a record, adding a block first when the last one is full.
void BlockList::Scaleform_Render_ArrayPaged_PushBack_MonotoneType(const MonotoneType& val)
{
    size_t block = count / 16;
    if (block >= blockCount)
        Scaleform_Render_ArrayPaged_allocPage_MonotoneType(this, block);
    blocks[block][count % 16] = val;
    ++count;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_PushBack_MonotoneType

// @f4 0x142373fa0  Scaleform/render/render_containers.h:204
namespace ns_Scaleform_Render_ArrayPaged_PushBack_OuterEdgeType {
struct OuterEdgeType
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    OuterEdgeType** blocks;
};

void Scaleform_Render_ArrayPaged_allocPage_OuterEdgeType(Object* object, uint64_t blockIndex);

void Scaleform_Render_ArrayPaged_PushBack_OuterEdgeType(Object* object, const OuterEdgeType* val)
{
    uint64_t blockIndex = object->count >> 4;
    if (blockIndex >= object->capacity)
    {
        Scaleform_Render_ArrayPaged_allocPage_OuterEdgeType(object, blockIndex);
    }
    uint32_t slot = (uint32_t)object->count & 0xf;
    OuterEdgeType* block = object->blocks[blockIndex];
    block[slot] = *val;
    ++object->count;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_PushBack_OuterEdgeType

// @f4 0x142374000  Scaleform/render/render_containers.h:204
namespace ns_Scaleform_Render_ArrayPaged_PushBack_Tessellator_PathType {
struct PathType
{
    uint32_t fields[4];
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    PathType** blocks;
};

void Scaleform_Render_ArrayPaged_allocPage_Tessellator_PathType(Object* object, uint64_t blockIndex);

void Scaleform_Render_ArrayPaged_PushBack_Tessellator_PathType(Object* object, const PathType* val)
{
    uint64_t blockIndex = object->count >> 4;
    if (blockIndex >= object->capacity)
    {
        Scaleform_Render_ArrayPaged_allocPage_Tessellator_PathType(object, blockIndex);
    }
    uint32_t slot = (uint32_t)object->count & 0xf;
    PathType* block = object->blocks[blockIndex];
    block[slot] = *val;
    ++object->count;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_PushBack_Tessellator_PathType

// @f4 0x142374070  Scaleform/render/render_containers.h:204
struct ScriptStackEntry {
    uint64_t value;
    uint64_t type;
};

struct ScriptStack {
    uint64_t allocatorState;
    size_t size;
    size_t blockCapacity;
    size_t blockCount;
    ScriptStackEntry** blocks;

    void Scaleform_Render_ArrayPaged_allocPage_PendingEndType(size_t blockIndex);
    void Scaleform_Render_ArrayPaged_PushBack_PendingEndType(const ScriptStackEntry& entry);
};

void ScriptStack::Scaleform_Render_ArrayPaged_PushBack_PendingEndType(const ScriptStackEntry& entry)
{
    const size_t blockIndex = size / 16;
    if (blockIndex >= blockCapacity) {
        Scaleform_Render_ArrayPaged_allocPage_PendingEndType(blockIndex);
    }

    ScriptStackEntry* block = blocks[blockIndex];
    const size_t slot = size % 16;
    block[slot] = entry;
    ++size;
}

// @f4 0x1423740d0  Scaleform/render/render_containers.h:204
namespace ns_Scaleform_Render_ArrayPaged_PushBack_ScanChainType {
struct BlockPool;

struct ScanChainType
{
    uint64_t payload[3];
};

struct RecordPage
{
    enum { Capacity = 16 };
    ScanChainType records[Capacity];
};

struct PagedRecords
{
    BlockPool* pool;
    size_t size;
    size_t pageCount;
    size_t pageCapacity;
    RecordPage** pages;

    void Scaleform_Render_ArrayPaged_allocPage_ScanChainType(size_t pageIndex);
    void Scaleform_Render_ArrayPaged_PushBack_ScanChainType(const ScanChainType& record);
};

void PagedRecords::Scaleform_Render_ArrayPaged_PushBack_ScanChainType(const ScanChainType& val)
{
    const size_t pageIndex = size / RecordPage::Capacity;
    if (pageIndex >= pageCount)
    {
        Scaleform_Render_ArrayPaged_allocPage_ScanChainType(pageIndex);
    }
    pages[pageIndex]->records[size % RecordPage::Capacity] = val;
    ++size;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_PushBack_ScanChainType

// @f4 0x142374140  Scaleform/render/render_containers.h:204
namespace ns_Scaleform_Render_ArrayPaged_PushBack_Tessellator_SrcVertexType {
struct AllocationPool;
struct Entry;

struct PagedArray
{
    AllocationPool* pool;
    size_t size;
    size_t blockCount;
    size_t blockCapacity;
    Entry*** blocks;

    void Scaleform_Render_ArrayPaged_allocPage_Tessellator_SrcVertexType(size_t block);
    void Scaleform_Render_ArrayPaged_PushBack_Tessellator_SrcVertexType(Entry* const& value);
};

void PagedArray::Scaleform_Render_ArrayPaged_PushBack_Tessellator_SrcVertexType(Entry* const& val)
{
    const size_t block = size / 16;
    if (block >= blockCount)
        Scaleform_Render_ArrayPaged_allocPage_Tessellator_SrcVertexType(block);

    blocks[block][size % 16] = val;
    ++size;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_PushBack_Tessellator_SrcVertexType

// @f4 0x1423741a0  Scaleform/render/render_containers.h:204
namespace ns_Scaleform_Render_ArrayPaged_PushBack_StarVertexType {
// A segmented array of pointers: 16 items per block.
struct BlockList {
    void* vftable;       // 00
    uint64_t count;      // 08
    uint64_t blockCount; // 10
    char pad18[8];
    void*** blocks;      // 20

    void Scaleform_Render_ArrayPaged_PushBack_StarVertexType(void* const& item);
};
// Make room for block `block`.
void Scaleform_Render_ArrayPaged_allocPage_StarVertexType(BlockList* list, uint64_t block);

// Append `item`, adding a block when the last one is full.
void BlockList::Scaleform_Render_ArrayPaged_PushBack_StarVertexType(void* const& val)
{
    uint64_t block = count >> 4;
    if (block >= blockCount)
    {
        Scaleform_Render_ArrayPaged_allocPage_StarVertexType(this, block);
    }
    blocks[block][count & 0xf] = val;
    ++count;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_PushBack_StarVertexType

// @f4 0x142374200  Scaleform/render/render_containers.h:204
namespace ns_Scaleform_Render_ArrayPaged_PushBack_StrokerEdgeType {
// A segmented array of pointers: 16 items per block.
struct BlockList {
    void* vftable;       // 00
    uint64_t count;      // 08
    uint64_t blockCount; // 10
    char pad18[8];
    void*** blocks;      // 20

    void Scaleform_Render_ArrayPaged_PushBack_StrokerEdgeType(void* const& item);
};
// Make room for block `block`.
void Scaleform_Render_ArrayPaged_allocPage_StrokerEdgeType(BlockList* list, uint64_t block);

// Append `item`, adding a block when the last one is full.
void BlockList::Scaleform_Render_ArrayPaged_PushBack_StrokerEdgeType(void* const& val)
{
    uint64_t block = count >> 4;
    if (block >= blockCount)
    {
        Scaleform_Render_ArrayPaged_allocPage_StrokerEdgeType(this, block);
    }
    blocks[block][count & 0xf] = val;
    ++count;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_PushBack_StrokerEdgeType

// @f4 0x142374260  Scaleform/render/render_containers.h:204
namespace ns_Scaleform_Render_ArrayPaged_Scaleform_Render_TessMesh_4_4_PushBack {
struct TessMesh
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
    uint32_t unknown00c;
    uint32_t unknown010;
    uint32_t unknown014;
    uint32_t unknown018;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t blockCount;
    uint8_t unknown018[0x8];
    TessMesh** blocks;
};

void Scaleform_Render_ArrayPaged_Scaleform_Render_TessMesh_4_4_allocPage(Object* object, uint64_t blockIndex);

void Scaleform_Render_ArrayPaged_Scaleform_Render_TessMesh_4_4_PushBack(Object* object, const TessMesh* val)
{
    uint64_t blockIndex = object->count >> 4;
    if (blockIndex >= object->blockCount)
        Scaleform_Render_ArrayPaged_Scaleform_Render_TessMesh_4_4_allocPage(object, blockIndex);
    uint32_t slot = (uint32_t)object->count & 0xf;
    object->blocks[blockIndex][slot] = *val;
    ++object->count;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_Scaleform_Render_TessMesh_4_4_PushBack

// @f4 0x1423742e0  Scaleform/render/render_containers.h:204
namespace ns_Scaleform_Render_ArrayPaged_Scaleform_Render_TessVertex_4_16_PushBack {
struct Elem20 {
    uint32_t d[5];
};

void InsertArenaPointerTableBlockOfSize140(uint64_t* p, uint64_t blockIdx);

struct Table {
    uint64_t unk00;
    uint64_t count;
    uint64_t blockCap;
    uint64_t unk18;
    Elem20** pages;
};

void target(Table* self, const Elem20& val) {
    uint64_t block = self->count >> 4;
    if (block >= self->blockCap) {
        InsertArenaPointerTableBlockOfSize140(&self->unk00, block);
    }
    self->pages[block][self->count & 0xF] = val;
    ++self->count;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_Scaleform_Render_TessVertex_4_16_PushBack

// @f4 0x142374360  Scaleform/render/render_containers.h:204
namespace ns_Scaleform_Render_ArrayPaged_PushBack_TmpEdgeAAType {
extern "C" void Scaleform_Render_ArrayPaged_allocPage_TmpEdgeAAType(void* self, uint64_t count);

struct Cls {
    uint8_t unk00[8];
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18[8];
    void** unk20;
};

struct TmpEdgeAAType {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void Scaleform_Render_ArrayPaged_PushBack_TmpEdgeAAType(Cls* self, TmpEdgeAAType* val)
{
    uint64_t idx = self->unk08 >> 3;
    if (idx >= self->unk10) {
        Scaleform_Render_ArrayPaged_allocPage_TmpEdgeAAType(self, idx);
    }
    uint32_t slot = static_cast<uint32_t>(self->unk08) & 7;
    uint64_t offset = static_cast<uint64_t>(slot) * 3;
    TmpEdgeAAType* dst = reinterpret_cast<TmpEdgeAAType*>(
        reinterpret_cast<uint8_t*>(self->unk20[idx]) + offset * 8);
    dst->unk00 = val->unk00;
    dst->unk08 = val->unk08;
    dst->unk10 = val->unk10;
    ++self->unk08;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_PushBack_TmpEdgeAAType

// @f4 0x1423743d0  Scaleform/render/render_containers.h:565
namespace ns_Scaleform_Render_ArrayMatrix_unsigned_short_Resize {
extern "C" void* Scaleform_Render_LinearHeap_Alloc(void* ptr, uint64_t size);
extern "C" void* memset_2(void* dest, int value, uint64_t count);

struct Scaleform_Render_ArrayMatrix_unsigned_short_Resize_Struct {
    void* unk00;
    uint64_t unk08;
    void* unk10;
};

extern "C" void* Scaleform_Render_ArrayMatrix_unsigned_short_Resize(Scaleform_Render_ArrayMatrix_unsigned_short_Resize_Struct* self, uint64_t count)
{
    self->unk08 = count;
    uint64_t size = count * count * 2;
    void* ptr = Scaleform_Render_LinearHeap_Alloc(self->unk00, size);
    self->unk10 = ptr;
    return memset_2(ptr, 0xFF, size);
}
}   // namespace ns_Scaleform_Render_ArrayMatrix_unsigned_short_Resize

// @f4 0x142374420  Scaleform/render/render_containers.h:511
namespace ns_Scaleform_Render_ArrayUnsafe_int_Resize {
extern "C" void* Scaleform_Render_LinearHeap_Alloc(void* ptr, uint64_t size);
extern "C" void* memset_2(void* dest, int value, uint64_t size);
extern "C" void* memcpy_2(void* dest, const void* src, uint64_t size);

struct Container {
    void* unk00;
    uint64_t count;
    void* data;
};

extern "C" void Scaleform_Render_ArrayUnsafe_int_Resize(Container* self, uint64_t size)
{
    if (size > self->count) {
        uint64_t bytes = size * 4;
        void* block = Scaleform_Render_LinearHeap_Alloc(self->unk00, bytes);
        memset_2(block, 0, bytes);
        if (self->data != nullptr && self->count != 0) {
            memcpy_2(block, self->data, self->count * 4);
        }
        self->data = block;
        self->count = size;
    } else {
        self->count = size;
    }
}
}   // namespace ns_Scaleform_Render_ArrayUnsafe_int_Resize

// @f4 0x1423744c0  Scaleform/render/render_containers.h:511
namespace ns_Scaleform_Render_ArrayUnsafe_unsigned_long_Resize {
// Scaleform::Render::ArrayUnsafe<unsigned long>  // src: PDB 1.10.155
struct ArrayUnsafe_ulong {
    void* pHeap;        // +0
    uint64_t Size;      // +8
    void* Array;        // +0x10
};

void* Scaleform_Render_LinearHeap_Alloc(void* pHeap, uint64_t size);
void memset_2(void* dst, int val, uint64_t count);
void memcpy_2(void* dst, void* src, uint64_t count);

void Scaleform_Render_ArrayUnsafe_unsigned_long_Resize(ArrayUnsafe_ulong* pArr, uint64_t size) {
    if (size > pArr->Size) {
        uint64_t byteSize = size * 4;
        void* pNew = Scaleform_Render_LinearHeap_Alloc(pArr->pHeap, byteSize);
        memset_2(pNew, 0, byteSize);
        void* pOld = pArr->Array;
        if (pOld != nullptr && pArr->Size != 0) {
            memcpy_2(pNew, pOld, pArr->Size * 4);
        }
        pArr->Array = pNew;
    }
    pArr->Size = size;
}
}   // namespace ns_Scaleform_Render_ArrayUnsafe_unsigned_long_Resize

// @f4 0x142374560  Scaleform/render/render_containers.h:511
namespace ns_Scaleform_Render_ArrayUnsafe_Resize_MonoChainType {
// An arena that hands out blocks it frees all at once.
struct LinearHeap {
    void* Scaleform_Render_LinearHeap_Alloc(size_t bytes);
};

// A pointer array whose storage comes from an arena.
struct ArenaPointerArray {
    void Scaleform_Render_ArrayUnsafe_Resize_MonoChainType(size_t count);

    LinearHeap* arena;
    size_t capacity;
    void** data;
};

// Sets the capacity, moving the pointers into a larger zero-filled block from the arena when it grows.
void ArenaPointerArray::Scaleform_Render_ArrayUnsafe_Resize_MonoChainType(size_t size)
{
    if (size > capacity) {
        void** block = static_cast<void**>(arena->Scaleform_Render_LinearHeap_Alloc(size * sizeof(void*)));
        memset(block, 0, size * sizeof(void*));
        if (data && capacity) {
            memcpy(block, data, capacity * sizeof(void*));
        }
        data = block;
    }
    capacity = size;
}
}   // namespace ns_Scaleform_Render_ArrayUnsafe_Resize_MonoChainType

// @f4 0x142374600  Scaleform/render/render_containers.h:511
namespace ns_Scaleform_Render_ArrayUnsafe_Resize_EdgeAAType {
extern "C" void* Scaleform_Render_LinearHeap_Alloc(void* ptr, uint64_t size);
extern "C" void* memset_2(void* dst, int val, uint64_t size);
extern "C" void* memcpy_2(void* dst, const void* src, uint64_t size);

struct Cls {
    void* unk00;
    uint64_t unk08;
    void* unk10;
};

extern "C" void Scaleform_Render_ArrayUnsafe_Resize_EdgeAAType(Cls* self, uint64_t size)
{
    if (size > self->unk08) {
        void* old = self->unk00;
        uint64_t bytes = size * 0x18;
        void* mem = Scaleform_Render_LinearHeap_Alloc(old, bytes);
        memset_2(mem, 0, bytes);
        void* src = self->unk10;
        if (src != nullptr) {
            uint64_t oldCount = self->unk08;
            if (oldCount != 0) {
                memcpy_2(mem, src, oldCount * 0x18);
            }
        }
        self->unk10 = mem;
        self->unk08 = size;
        return;
    }
    self->unk08 = size;
}
}   // namespace ns_Scaleform_Render_ArrayUnsafe_Resize_EdgeAAType

// @f4 0x1423746a0  Scaleform/render/Render_Tessellator.cpp:197
namespace ns_Scaleform_Render_Tessellator_SetEdgeAAWidth {
struct Tessellator
{
    uint8_t unk00[0x3ac];
    float value;
    uint8_t unk3b4[0x1c];
};

extern "C" void Scaleform_Render_Tessellator_SetEdgeAAWidth(Tessellator* self, float w)
{
    self->value = w;
    if (w > 0.0f)
    {
        *(uint8_t*)&self->unk3b4[0] = 1;
    }
    else
    {
        *(uint8_t*)&self->unk3b4[0] = 0;
    }
}
}   // namespace ns_Scaleform_Render_Tessellator_SetEdgeAAWidth

// @f4 0x1423746c0  Scaleform/render/Render_Tessellator.cpp:206
// Reasoned: sets the mode (0x18); mode 2 is stored as 0 with the special flag (0x21) set.
struct Scaleform_Render_Tessellator_SetFillRule_Object
{
    void Scaleform_Render_Tessellator_SetFillRule(int32_t mode);

    uint8_t unk00[0x18];
    int32_t mode;    // 0x18
    uint8_t unk1C[5];
    bool    special; // 0x21
};

void Scaleform_Render_Tessellator_SetFillRule_Object::Scaleform_Render_Tessellator_SetFillRule(int32_t m)
{
    if (m == 2)
    {
        mode = 0;
        special = true;
    }
    else
    {
        mode = m;
        special = false;
    }
}

// @f4 0x1423746e0  Scaleform/render/Render_Matrix2x4.h:1141
namespace ns_Scaleform_Render_Matrix2x4_float_SetRectToRect {
namespace Scaleform
{
namespace Render
{
class Matrix2x4DataFloat
{
public:
    float m[8];
};

class Matrix2x4Float : public Matrix2x4DataFloat
{
public:
    Matrix2x4Float& SetRectToRect(float srcX1, float srcY1, float srcX2, float srcY2,
                                  float dstX1, float dstY1, float dstX2, float dstY2);
    Matrix2x4Float& SetParlToParl(const float* src, const float* dst);
};
}
}

extern "C" Scaleform::Render::Matrix2x4Float& Scaleform_Render_Matrix2x4_float_SetParlToParl(Scaleform::Render::Matrix2x4Float* obj,
                                                            const float* src, const float* dst);

// src: PC_PDB_2019 0x1423746e0
Scaleform::Render::Matrix2x4Float& Scaleform::Render::Matrix2x4Float::SetRectToRect(
    float srcX1, float srcY1, float srcX2, float srcY2,
    float dstX1, float dstY1, float dstX2, float dstY2)
{
    float src[6] = {srcX1, srcY1, srcX2, srcY1, srcX2, srcY2};
    float dst[6] = {dstX1, dstY1, dstX2, dstY1, dstX2, dstY2};

    return Scaleform_Render_Matrix2x4_float_SetParlToParl(this, src, dst);
}
}   // namespace ns_Scaleform_Render_Matrix2x4_float_SetRectToRect

// @f4 0x142374770  Scaleform/render/Render_Tessellator.cpp:186
// name: copy record

// src: reasoned name (copies a float, its >0 flag and a dword from a source record into a target object)
void CopyFloatAndPositiveFlag(void* target, const void* source)
{
    float value = *(const float*)source;
    *(float*)((char*)target + 0x1c) = value;
    *(uint8_t*)((char*)target + 0x20) = value > 0.0f;
    *(uint32_t*)((char*)target + 0x3b4) = *(const uint32_t*)((const char*)source + 0xc);
}

// @f4 0x142374790  Scaleform/render/Render_Tessellator.cpp:2180
namespace ns_Scaleform_Render_Tessellator_SortTrianglesByVertex1 {
// Two pointers taken from a table entry and looked up together.
struct NamePair {
    void* name;
    void* scope;
};

// One entry of the name table.
struct NameEntry {
    void* name;
    uint64_t unk08;
    uint64_t unk10;
    void* scope;
};

struct LookupTable;
void* Scaleform_Alg_QuickSortSliced_ArrayJagged(NamePair* pair, uint32_t flags, void* name, LookupTable* table);

struct Tessellator {
    void* Scaleform_Render_Tessellator_SortTrianglesByVertex1(uint32_t index);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t table[14];
    NameEntry* entries;
};

// Looks up the name and scope of the indexed entry in the resolver's table.
void* Tessellator::Scaleform_Render_Tessellator_SortTrianglesByVertex1(uint32_t meshIdx)
{
    uint64_t slot = meshIdx;
    void* name = entries[slot].name;
    NamePair adaptor;
    adaptor.scope = entries[slot].scope;
    adaptor.name = name;
    return Scaleform_Alg_QuickSortSliced_ArrayJagged(&adaptor, 0, name, reinterpret_cast<LookupTable*>(table));
}
}   // namespace ns_Scaleform_Render_Tessellator_SortTrianglesByVertex1

// @f4 0x1423747d0  Scaleform/render/render_containers.h:427
namespace ns_Scaleform_Render_ArrayJagged_Split {
struct BufferSegment
{
    size_t byteSize;
    size_t usedWords;
    size_t wordCapacity;
    uint64_t* words;
};

struct BufferSegments
{
    void* allocator;
    BufferSegment* entries;
    size_t count;
    size_t capacity;

    BufferSegment& At(size_t index) { return entries[index]; }
};

void Scaleform_Render_ArrayJagged_AddArray(BufferSegments*);

bool Scaleform_Render_ArrayJagged_Split(BufferSegments* segments, size_t i, size_t at)
{
    BufferSegment& segment = segments->At(i);
    size_t originalSize = segment.byteSize;
    if (at >= originalSize)
        return false;

    size_t firstSize = at & ~size_t(15);
    at /= 16;
    size_t remainingUsed = segment.usedWords - at;
    size_t remainingCapacity = segment.wordCapacity - at;
    uint64_t* remainingWords = segment.words + at;

    Scaleform_Render_ArrayJagged_AddArray(segments);

    segments->At(i).usedWords = at;
    segments->At(i).wordCapacity = at;
    segments->At(i).byteSize = firstSize;

    size_t last = segments->count - 1;
    segments->At(last).usedWords = remainingUsed;
    segments->At(last).wordCapacity = remainingCapacity;
    segments->At(last).byteSize = originalSize - firstSize;
    segments->At(last).words = remainingWords;
    return true;
}
}   // namespace ns_Scaleform_Render_ArrayJagged_Split

// @f4 0x1423748b0  Scaleform/render/Render_Tessellator.cpp:2260
namespace ns_Scaleform_Render_Tessellator_SplitMeshes {
// src: PC_PDB_2019 0x1423748b0 (function name, class names)
// src: PDB 1.10.155 (member names, layouts, template arguments, helper names)
namespace Scaleform
{
    namespace Render
    {
        class LinearHeap;

        // src: PDB 1.10.155 (members, GetSize, operator[])
        template <class T, int Bits, int Grow>
        class ArrayPaged
        {
        public:
            unsigned __int64 GetSize() const { return Size; }

            T& operator[](unsigned __int64 index)
            {
                return Pages[index >> Bits][index & ((1 << Bits) - 1)];
            }

            LinearHeap* pHeap;
            unsigned __int64 Size;
            unsigned __int64 NumPages;
            unsigned __int64 MaxPages;
            T** Pages;
        };

        // src: PDB 1.10.155 (members)
        struct TessVertex
        {
            float x;
            float y;
            unsigned int Idx;
            unsigned short Styles[2];
            unsigned short Flags;
            unsigned short Mesh;
        };

        // src: PDB 1.10.155 (members)
        struct TessMesh
        {
            unsigned int MeshIdx;
            unsigned int Style1;
            unsigned int Style2;
            unsigned int Flags1;
            unsigned int Flags2;
            unsigned int StartVertex;
            unsigned int VertexCount;
        };

        // src: PDB 1.10.155 (slot 0)
        class TessBase
        {
        public:
            virtual ~TessBase();
        };

        // src: PDB 1.10.155 (base, members, SplitMeshes, splitMesh)
        class Tessellator : public TessBase
        {
        public:
            void SplitMeshes();

        private:
            void splitMesh(TessMesh* mesh);

        public:
            uint8_t unknown008[0x1c];
            unsigned int VertexLimit;
            uint8_t unknown028[0x2f0];
            ArrayPaged<TessVertex, 4, 16> MeshVertices;
            uint8_t unknown340[0x18];
            ArrayPaged<TessMesh, 4, 4> Meshes;
        };

        void Tessellator::SplitMeshes()
        {
            // split every mesh over the vertex limit, then renumber the vertices; repeat until no mesh was split
            for (;;)
            {
                bool finished = true;
                unsigned __int64 count = Meshes.GetSize();
                for (unsigned __int64 m = 0; m < count; ++m)
                {
                    if (Meshes[m].VertexCount > VertexLimit)
                    {
                        splitMesh(&Meshes[m]);
                        finished = false;
                    }
                }
                if (finished)
                    break;

                for (unsigned __int64 m = 0; m < Meshes.GetSize(); ++m)
                    Meshes[m].VertexCount = 0;

                for (unsigned __int64 k = 0; k < MeshVertices.GetSize(); ++k)
                {
                    TessVertex& vertex = MeshVertices[k];
                    if (vertex.Mesh != 0xFFFF)
                        vertex.Idx = Meshes[vertex.Mesh].VertexCount++;
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_Tessellator_SplitMeshes

// @f4 0x142374a30  Scaleform/render/Render_Tessellator.cpp:4105
namespace ns_Scaleform_Render_Tessellator_StretchTo {
namespace Scaleform {
namespace Render {

class LinearHeap;

struct TessVertex {
    float x;
    float y;
    unsigned Index;
    uint16_t Styles[2];
    uint16_t Flags;
    uint16_t Mesh;
};

template <class T, unsigned PageShift, unsigned InitialPageCount>
class ArrayPaged {
public:
    size_t GetSize() const { return Size; }

    T& operator[](size_t index) { return Pages[index >> PageShift][index & ((1u << PageShift) - 1)]; }

private:
    LinearHeap* Heap;
    size_t Size;
    size_t NumPages;
    size_t MaxPages;
    T** Pages;
};

template <class T>
class __declspec(align(16)) Matrix2x4 {
public:
    Matrix2x4()
    {
        M[0][0] = T(1);
        M[1][1] = T(1);
        M[1][2] = T(0);
        M[0][1] = T(0);
        M[0][2] = T(0);
        M[0][3] = T(0);
        M[1][0] = T(0);
        M[1][3] = T(0);
    }

    Matrix2x4(const Matrix2x4& other)
    {
        M[0][0] = other.M[0][0];
        M[0][1] = other.M[0][1];
        M[0][2] = other.M[0][2];
        M[0][3] = other.M[0][3];
        M[1][0] = other.M[1][0];
        M[1][1] = other.M[1][1];
        M[1][2] = other.M[1][2];
        M[1][3] = other.M[1][3];
    }

    Matrix2x4& SetParlToParl(const T* source, const T* dest);
    void SetInverse(const Matrix2x4& other);

    Matrix2x4& SetRectToRect(T sx1, T sy1, T sx2, T sy2, T dx1, T dy1, T dx2, T dy2)
    {
        const T source[6] = {sx1, sy1, sx2, sy1, sx2, sy2};
        const T dest[6] = {dx1, dy1, dx2, dy1, dx2, dy2};
        return SetParlToParl(source, dest);
    }

    void Transform(T* x, T* y) const
    {
        const T oldX = *x;
        const T oldY = *y;
        *x = oldX * M[0][0] + oldY * M[0][1] + M[0][3];
        *y = oldX * M[1][0] + oldY * M[1][1] + M[1][3];
    }

    Matrix2x4& Invert()
    {
        const Matrix2x4 original(*this);
        SetInverse(original);
        return *this;
    }

private:
    T M[2][4];
};

class Tessellator {
public:
    virtual Matrix2x4<float> StretchTo(float x1, float y1, float x2, float y2);

private:
    uint8_t TessellationState[0x20c];
    float MinX;
    float MinY;
    float MaxX;
    float MaxY;
    uint8_t MeshState[0xf4];
    ArrayPaged<TessVertex, 4, 16> MeshVertices;
};

// src: PDB 1.10.155, shared symbol map
Matrix2x4<float> Tessellator::StretchTo(float x1, float y1, float x2, float y2)
{
    Matrix2x4<float> matrix;
    if (MinX >= MaxX || MinY >= MaxY) {
        MinX = 1e30f;
        MinY = 1e30f;
        MaxX = -1e30f;
        MaxY = -1e30f;
        for (size_t i = 0; i < MeshVertices.GetSize(); ++i) {
            const TessVertex v = MeshVertices[i];
            if (v.x < MinX)
                MinX = v.x;
            if (v.y < MinY)
                MinY = v.y;
            if (v.x > MaxX)
                MaxX = v.x;
            if (v.y > MaxY)
                MaxY = v.y;
        }
    }
    if (MinX < MaxX && MinY < MaxY) {
        matrix.SetRectToRect(MinX, MinY, MaxX, MaxY, x1, y1, x2, y2);
        for (size_t i = 0; i < MeshVertices.GetSize(); ++i) {
            TessVertex& v = MeshVertices[i];
            matrix.Transform(&v.x, &v.y);
        }
        matrix.Invert();
    }
    return matrix;
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_Tessellator_StretchTo

// @f4 0x142374d40  Scaleform/render/Render_Tessellator.cpp:3832
namespace ns_Scaleform_Render_Tessellator_Tessellate {
// src: PC_PDB_2019 0x142374d40
// Scaleform::Render::Tessellator::Tessellate(bool),
// from Scaleform/Render/Render_Tessellator.cpp.

namespace Scaleform {
namespace Render {

typedef float    CoordType;
typedef int16_t  SInt16;
typedef uint16_t UInt16;
typedef size_t   UPInt;

const CoordType MaxCoord =  1.0e30f;
const CoordType MinCoord = -1.0e30f;

class LinearHeap
{
public:
    void* Alloc(UPInt size);
};

// Page-based array used by the tessellator. Pages are fixed-size blocks of
// 1 << PageSh elements; a page is allocated on first use.
template<class T, unsigned PageSh, unsigned PtrPoolInc>
class ArrayPaged
{
public:
    enum PageScale_e
    {
        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };

    typedef T ValueType;

    void PushBack(const T& val)
    {
        *dataPtr() = val;
        ++Size;
    }

    UPInt GetSize() const
    {
        return Size;
    }

    const T& operator [] (UPInt i) const
    {
        return Pages[i >> PageShift][i & PageMask];
    }

    T& operator [] (UPInt i)
    {
        return Pages[i >> PageShift][i & PageMask];
    }

private:
    void allocPage(UPInt nb);

    T* dataPtr()
    {
        UPInt nb = Size >> PageShift;
        if(nb >= NumPages)
        {
            allocPage(nb);
        }
        return Pages[nb] + (Size & PageMask);
    }

    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};

template<class T>
class ArrayUnsafe
{
private:
    LinearHeap* pHeap;
    size_t      Size;
    T*          Array;
};

// Fixed n-by-n matrix of style flags kept in the linear heap.
template<class T>
class ArrayMatrix
{
public:
    typedef T ValueType;

    __forceinline void Resize(UPInt size)
    {
        Size = size;
        Array = (T*)pHeap->Alloc(size * size * sizeof(T));
        memset(Array, 0xFF, size * size * sizeof(T));
    }

private:
    LinearHeap* pHeap;
    UPInt       Size;
    T*          Array;
};

// Array of independently growing arrays, used for the per-mesh triangles.
template<class T, unsigned PageSh, unsigned PtrPoolInc>
class ArrayJagged
{
public:
    enum PageScale_e
    {
        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };

    typedef T ValueType;

    void AddArray();

private:
    struct ArrayType
    {
        UPInt   Size;
        UPInt   NumPages;
        UPInt   MaxPages;
        T**     Pages;
    };

    LinearHeap* pHeap;
    ArrayType*  Arrays;
    UPInt       NumArrays;
    UPInt       MaxArrays;
};

struct TessVertex
{
    CoordType x, y;
    unsigned  Idx;
    UInt16    Styles[2];
    UInt16    Flags;
    UInt16    Mesh;
};

struct TessMesh
{
    unsigned MeshIdx;
    unsigned Style1;
    unsigned Style2;
    unsigned Flags1;
    unsigned Flags2;
    unsigned StartVertex;
    unsigned VertexCount;
};

enum TessStyleFlags
{
    TessStyleTranslucent = 0x0001,
    TessStyleOpaque      = 0x0002,
    TessStyleFactorHalf  = 0x0004,
    TessStyleFactorOne   = 0x0008,
    TessStyleMixColors   = 0x0010,
    TessStyleUseColor2   = 0x0020,
    TessStyleComplex     = 0x8000
};

// The tessellator's polymorphic base; only the vfptr slot matters for layout.
class TessBase
{
protected:
    void* vfptr;
};

class Tessellator : public TessBase
{
public:
    enum FillRuleType
    {
        FillNonZero,
        FillEvenOdd,
        FillStroker
    };

    struct SrcVertexType
    {
        CoordType x, y;
    };

    struct MonoVertexType
    {
        unsigned        srcVer;
        unsigned        aaVer;
        MonoVertexType* next;
    };

    struct TriangleType
    {
        union
        {
            struct { MonoVertexType *v1, *v2, *v3; } m;
            struct { unsigned v1, v2, v3; } t;
        } d;
    };

private:
    struct PathType
    {
        unsigned start;
        unsigned end;
        unsigned leftStyle;
        unsigned rightStyle;
    };

    struct EdgeType
    {
        unsigned  lower;  // Edge lower point (global index)
        CoordType slope;  // Change in X for a unit Y increase
    };

    struct MonoChainType
    {
        unsigned    edge;
        unsigned    end;
        CoordType   ySort;
        CoordType   xb;
        CoordType   xt;

        SInt16      dir;
        UInt16      flags;

        UInt16      leftStyle;
        UInt16      rightStyle;
        UInt16      leftBelow;
        UInt16      leftAbove;
        UInt16      rightBelow;
        UInt16      rightAbove;

        unsigned    posIntr;
        unsigned    posScan;
    };

    struct IntersectionType;
    struct ScanChainType;
    struct BaseLineType;
    struct PendingEndType;
    struct TmpEdgeAAType;
    struct EdgeAAType;
    struct OuterEdgeType;
    struct StrokerEdgeType;
    struct InnerQuadType;
    struct StarVertexType;

    struct MonotoneType
    {
        MonoVertexType* start;
        union
        {
            struct
            {
                unsigned    lastIdx;
                unsigned    prevIdx1;
                unsigned    prevIdx2;
            } m;
            struct
            {
                unsigned    startTriangle;
                unsigned    numTriangles;
                unsigned    meshIdx;
            } t;
        }               d;
        unsigned        style;
        BaseLineType*   lowerBase;
    };

    void clearHeap1();
    void monotonize();

    unsigned setMesh(unsigned style);
    unsigned setMesh(unsigned style1, unsigned style2);

    void processStrokerEdges();
    void processEdgeAA();
    void triangulateMonotoneAA(MonotoneType* m);

    LinearHeap*                                 pHeap1;
    LinearHeap*                                 pHeap2;
    FillRuleType                                FillRule;
    CoordType                                   Epsilon;
    bool                                        HasEpsilon;
    bool                                        StrokerMode;
    bool                                        InvasiveMerge;
    bool                                        HasComplexFill;
    unsigned                                    VertexLimit;

    ArrayUnsafe<unsigned long>                  ComplexFlags;
    unsigned                                    MaxStyle;
    ArrayPaged<PathType, 4, 4>                  Paths;
    ArrayPaged<SrcVertexType, 4, 16>            SrcVertices;
    unsigned                                    LastVertex;
    ArrayPaged<EdgeType, 4, 16>                 Edges;
    ArrayPaged<MonoChainType, 4, 16>            MonoChains;
    ArrayUnsafe<MonoChainType*>                 MonoChainsSorted;
    ArrayPaged<unsigned, 4, 16>                 Scanbeams;

    ArrayPaged<MonoChainType*, 4, 8>            ActiveChains;
    ArrayPaged<MonoChainType*, 4, 8>            InteriorChains;
    ArrayPaged<unsigned, 4, 16>                 ValidChains;
    ArrayPaged<unsigned, 4, 16>                 InteriorOrder;
    ArrayPaged<IntersectionType, 4, 4>          Intersections;

    ArrayUnsafe<int>                            StyleCounts;

    CoordType                                   LastX;
    CoordType                                   MinX;
    CoordType                                   MinY;
    CoordType                                   MaxX;
    CoordType                                   MaxY;

    ArrayPaged<ScanChainType, 4, 8>             ChainsBelow;
    ArrayPaged<ScanChainType, 4, 8>             ChainsAbove;
    ArrayPaged<BaseLineType, 4, 4>              BaseLines;
    ArrayPaged<PendingEndType, 4, 4>            PendingEnds;

    ArrayPaged<MonotoneType, 4, 16>             Monotones;
    ArrayPaged<MonoVertexType, 4, 16>           MonoVertices;
    ArrayPaged<TessVertex, 4, 16>               MeshVertices;

    ArrayMatrix<UInt16>                         StyleMatrix;
    ArrayPaged<TessMesh, 4, 4>                  Meshes;
    ArrayJagged<TriangleType, 4, 16>            MeshTriangles;

    unsigned                                    MonoStyle;
    unsigned                                    MeshIdx;
    unsigned                                    FactorOneFlag;

    CoordType                                   EdgeAAWidth;
    bool                                        EdgeAAFlag;
    CoordType                                   IntersectionEpsilon;
    ArrayPaged<MonoVertexType*, 4, 8>           LeftChain;
    ArrayPaged<MonoVertexType*, 4, 8>           RightChain;
    ArrayPaged<TmpEdgeAAType, 3, 4>             TmpEdgeFan;
    ArrayUnsafe<EdgeAAType>                     EdgeFans;
    ArrayPaged<unsigned, 3, 4>                  StartFan;
    ArrayPaged<unsigned, 3, 4>                  EndFan;
    ArrayPaged<OuterEdgeType, 4, 16>            OuterEdges;
    ArrayPaged<StrokerEdgeType, 4, 16>          StrokerEdges;

    ArrayPaged<MonoVertexType*, 4, 2>           MonoStack;
    ArrayPaged<InnerQuadType, 4, 16>            InnerQuads;

    ArrayPaged<StarVertexType, 4, 16>           StarVertices;

public:
    void SplitMeshes();
    void Tessellate(bool autoSplitMeshes = false);

private:
    int                                         FakeVar;
};

//-----------------------------------------------------------------------
void Tessellator::Tessellate(bool autoSplitMeshes)
{
    UPInt i;

    MinX  = MaxCoord;
    MinY  = MaxCoord;
    MaxX  = MinCoord;
    MaxY  = MinCoord;
    monotonize();

    // Reserve Meshes[0] specifically for solid fills
    //-----------------
    TessMesh solidMesh;
    solidMesh.MeshIdx = 0;
    solidMesh.Style1 = solidMesh.Style2 = 0;
    solidMesh.Flags1 = solidMesh.Flags2 = 0;
    solidMesh.VertexCount = 0;
    solidMesh.StartVertex = 0;
    Meshes.PushBack(solidMesh);

    if (HasComplexFill)
    {
        StyleMatrix.Resize(MaxStyle + 1);
        for(i = 0; i < Paths.GetSize(); ++i)
        {
            const PathType& p = Paths[i];
            if (p.leftStyle && p.rightStyle)
                setMesh(p.leftStyle, p.rightStyle);
        }
        for(i = 0; i < Paths.GetSize(); ++i)
        {
            const PathType& p = Paths[i];
            if (p.leftStyle)  setMesh(p.leftStyle);
            if (p.rightStyle) setMesh(p.rightStyle);
        }
    }

    clearHeap1();

    for(i = 0; i < Meshes.GetSize(); ++i)
        MeshTriangles.AddArray();

    if (EdgeAAFlag)
    {
        if (StrokerMode)
        {
            setMesh(1);
            EdgeAAFlag = false;
            for(i = 0; i < Monotones.GetSize(); ++i)
            {
                triangulateMonotoneAA(&Monotones[i]);
            }
            EdgeAAFlag = true;
            processStrokerEdges();
        }
        else
        {
            processEdgeAA();
        }
    }
    else
    {
        for(i = 0; i < Monotones.GetSize(); ++i)
        {
            triangulateMonotoneAA(&Monotones[i]);
        }
    }

    // Re-numerate vertices to match mesh triangles
    //-----------------------
    for (i = 0; i < MeshVertices.GetSize(); ++i)
    {
        TessVertex& v = MeshVertices[i];
        if (v.Mesh != 0xFFFF) v.Idx = Meshes[v.Mesh].VertexCount++;
    }

    if (autoSplitMeshes && VertexLimit && MeshVertices.GetSize() > VertexLimit)
    {
        SplitMeshes();
    }
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_Tessellator_Tessellate

// @f4 0x142375060  Scaleform/render/Render_Tessellator.cpp:4085
namespace ns_Scaleform_Render_Tessellator_Transform {
// Scaleform tessellator: transforms the mesh vertices of the tessellation by a 2x4 matrix and
// keeps the bounding box of the result. Field names and layout come from the 1.10.155 PDB.

namespace Scaleform
{
namespace Render
{

class LinearHeap;

struct PathType;
struct SrcVertexType;
struct EdgeType;
struct MonoChainType;
struct IntersectionType;
struct ScanChainType;
struct BaseLineType;
struct PendingEndType;
struct MonotoneType;
struct MonoVertexType;

// src: PDB 1.10.155
struct TessVertex
{
    float x;
    float y;
    unsigned int Idx;
    unsigned short Styles[2];
    unsigned short Flags;
    unsigned short Mesh;
};

// src: PDB 1.10.155
template <class T, int PageShiftLog2, int MaxPagesCount>
class ArrayPaged
{
public:
    enum
    {
        PageSize = 1 << PageShiftLog2,
        PageMask = PageSize - 1
    };

    T& operator[](uint64_t i) const { return Pages[i >> PageShiftLog2][i & PageMask]; }

    LinearHeap* pHeap;
    uint64_t Size;
    uint64_t NumPages;
    uint64_t MaxPages;
    T** Pages;
};

// src: PDB 1.10.155
template <class T>
class ArrayUnsafe
{
public:
    LinearHeap* pHeap;
    uint64_t Size;
    T* Data;
};

// src: PDB 1.10.155
template <class T>
struct Matrix2x4Data
{
    T M[2][4];
};

// src: PDB 1.10.155
template <class T>
struct Matrix2x4 : public Matrix2x4Data<T>
{
    inline void Transform(T* x, T* y) const
    {
        T tx = *x;
        T ty = *y;
        *x = this->M[0][0] * tx + this->M[0][1] * ty + this->M[0][3];
        *y = this->M[1][0] * tx + this->M[1][1] * ty + this->M[1][3];
    }
};

// src: PDB 1.10.155
struct TessBase
{
    void** vftable;
};

// src: PDB 1.10.155
class Tessellator : public TessBase
{
public:
    void Transform(const Matrix2x4<float>& m);

    LinearHeap* pHeap1;
    LinearHeap* pHeap2;
    int FillRule;
    float Epsilon;
    bool HasEpsilon;
    bool StrokerMode;
    bool InvasiveMerge;
    bool HasComplexFill;
    unsigned int VertexLimit;
    ArrayUnsafe<unsigned long> ComplexFlags;
    unsigned int MaxStyle;
    unsigned int unusedA;
    ArrayPaged<PathType, 4, 4> Paths;
    ArrayPaged<SrcVertexType, 4, 16> SrcVertices;
    unsigned int LastVertex;
    unsigned int unusedB;
    ArrayPaged<EdgeType, 4, 16> Edges;
    ArrayPaged<MonoChainType, 4, 16> MonoChains;
    ArrayUnsafe<MonoChainType*> MonoChainsSorted;
    ArrayPaged<unsigned int, 4, 16> Scanbeams;
    ArrayPaged<MonoChainType*, 4, 8> ActiveChains;
    ArrayPaged<MonoChainType*, 4, 8> InteriorChains;
    ArrayPaged<unsigned int, 4, 16> ValidChains;
    ArrayPaged<unsigned int, 4, 16> InteriorOrder;
    ArrayPaged<IntersectionType, 4, 4> Intersections;
    ArrayUnsafe<int> StyleCounts;
    float LastX;
    float MinX;
    float MinY;
    float MaxX;
    float MaxY;
    unsigned int unusedC;
    ArrayPaged<ScanChainType, 4, 8> ChainsBelow;
    ArrayPaged<ScanChainType, 4, 8> ChainsAbove;
    ArrayPaged<BaseLineType, 4, 4> BaseLines;
    ArrayPaged<PendingEndType, 4, 4> PendingEnds;
    ArrayPaged<MonotoneType, 4, 16> Monotones;
    ArrayPaged<MonoVertexType, 4, 16> MonoVertices;
    ArrayPaged<TessVertex, 4, 16> MeshVertices;
};

// src: Scaleform GFx 4.3.28, Render_Tessellator.cpp, Tessellator::Transform
// src: PDB 1.10.155
void Tessellator::Transform(const Matrix2x4<float>& m)
{
    MinX = 1.0e30f;
    MinY = 1.0e30f;
    MaxX = -1.0e30f;
    MaxY = -1.0e30f;

    for (uint64_t i = 0; i < MeshVertices.Size; i++)
    {
        TessVertex& v = MeshVertices[i];
        m.Transform(&v.x, &v.y);
        if (v.x < MinX)
            MinX = v.x;
        if (v.y < MinY)
            MinY = v.y;
        if (v.x > MaxX)
            MaxX = v.x;
        if (v.y > MaxY)
            MaxY = v.y;
    }
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_Tessellator_Transform

// @f4 0x142375190  Scaleform/render/render_containers.h:573
// A matrix of 16-bit values allocated from a linear heap; elements are
// addressed row-major through Size. // src: PDB 1.10.155
struct ArrayMatrixUShort
{
    void* pHeap; // Scaleform::Render::LinearHeap*
    unsigned __int64 Size;
    unsigned short* Array;
};

// Returns the element at row i, column j of the matrix.
// Scaleform::Render::ArrayMatrix<unsigned short>::ValueAt // src: PDB 1.10.155
unsigned short Scaleform_Render_ArrayMatrix_unsigned_short_ValueAt(ArrayMatrixUShort* m, unsigned __int64 i, unsigned __int64 j)
{
    return m->Array[j + i * m->Size];
}

// @f4 0x1423751b0  Scaleform/render/render_containers.h:526
// Reasoned: clears an array of 32-bit values (count at 0x08, data at 0x10).
struct Scaleform_Render_ArrayUnsafe_int_Zero_Array
{
    void Scaleform_Render_ArrayUnsafe_int_Zero();

    uint64_t  unk00;
    uint64_t  count; // 0x08
    uint32_t* data;  // 0x10
};

void Scaleform_Render_ArrayUnsafe_int_Zero_Array::Scaleform_Render_ArrayUnsafe_int_Zero()
{
    memset(data, 0, count * sizeof(uint32_t));
}

// @f4 0x1423751d0  Scaleform/render/Render_Tessellator.cpp:745
namespace ns_Scaleform_Render_Tessellator_addEventVertex_SrcVertexType {
// src: PC_PDB_2019 0x1423751d0 (Scaleform/Render/Render_Tessellator.cpp)

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned short UInt16;

namespace Render {

class LinearHeap;

// src: Scaleform SDK (TessVertex)
struct TessVertex
{
    float x, y;
    UInt16 Idx[2];
    UInt16 Styles[2];
    UInt16 Flags;
    UInt16 Mesh;
};

// src: Scaleform SDK (ArrayPaged<T, PageSh, PtrPoolInc>)
template <class T, int PageSh, int PtrPoolInc>
class ArrayPaged
{
public:
    enum
    {
        PageSize = 1 << PageSh,
        PageMask = PageSize - 1
    };

    UPInt GetSize() const { return Size; }

    void PushBack(const T& val)
    {
        UPInt nb = Size >> PageSh;
        if (nb >= NumPages)
            allocPage(nb);
        Pages[nb][Size & PageMask] = val;
        ++Size;
    }

private:
    void allocPage(UPInt nb);

    LinearHeap* pHeap;      // 00
    UPInt Size;             // 08
    UPInt NumPages;         // 10
    UPInt MaxPages;         // 18
    T** Pages;              // 20
};

// src: Scaleform SDK (Tessellator, reduced)
class Tessellator
{
public:
    // src: Scaleform SDK (Tessellator::SrcVertexType)
    struct SrcVertexType
    {
        float x, y;
    };

    unsigned addEventVertex(const SrcVertexType& v1);

    char unk000[0x210];
    float LastX;                                    // 210
    char unk214[0x318 - 0x214];
    ArrayPaged<TessVertex, 4, 16> MeshVertices;     // 318
};

unsigned Tessellator::addEventVertex(const SrcVertexType& v1)
{
    float x = v1.x;
    if (x > LastX) {
        LastX = x;
        TessVertex v2;
        v2.x = x;
        v2.y = v1.y;
        v2.Idx[0] = v2.Idx[1] = 0xFFFF;
        v2.Styles[0] = v2.Styles[1] = 0xFFFF;
        v2.Flags = 2;
        v2.Mesh = 0;
        MeshVertices.PushBack(v2);
    }
    return (unsigned)MeshVertices.GetSize() - 1;
}

}
}
}   // namespace ns_Scaleform_Render_Tessellator_addEventVertex_SrcVertexType

// @f4 0x142375570  Scaleform/render/Render_Tessellator.cpp:1018
namespace ns_Scaleform_Render_Tessellator_addPendingEnd {
// src: PC_PDB_2019 0x142375570 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, template arguments, slot 0)
namespace Scaleform
{
    namespace Render
    {
        class LinearHeap;

        // src: PDB 1.10.155 (members, PushBack, Back, operator[], GetSize, dataPtr, allocPage)
        template <class T, int Shift, int PoolGrowth>
        class ArrayPaged
        {
        public:
            void PushBack(const T& val)
            {
                *dataPtr() = val;
                ++Size;
            }

            unsigned __int64 GetSize() const { return Size; }

            T& operator[](unsigned __int64 i) { return Pages[i >> Shift][i & ((1 << Shift) - 1)]; }
            T& Back() { return (*this)[Size - 1]; }

        private:
            // the slot for the next element, adding a page when the last one is full
            T* dataPtr()
            {
                unsigned __int64 nb = Size >> Shift;
                if (nb >= NumPages)
                {
                    allocPage(nb);
                }
                return Pages[nb] + (Size & ((1 << Shift) - 1));
            }

            void allocPage(unsigned __int64 nb);

            LinearHeap* pHeap;
            unsigned __int64 Size;
            unsigned __int64 NumPages;
            unsigned __int64 MaxPages;
            T** Pages;
        };

        // src: PDB 1.10.155 (slot 0)
        class TessBase
        {
        public:
            virtual ~TessBase();
        };

        // src: PDB 1.10.155 (base, members, nested types, addPendingEnd)
        class Tessellator : public TessBase
        {
        public:
            // src: PDB 1.10.155 (members)
            struct BaseLineType
            {
                float y;
                unsigned int styleLeft;
                unsigned int vertexLeft;
                unsigned int vertexRight;
                unsigned int firstChain;
                unsigned int numChains;
                unsigned int leftAbove;
            };

            // src: PDB 1.10.155 (members)
            struct MonotoneType
            {
                uint8_t unknown000[0x14];
                unsigned int style;
                BaseLineType* lowerBase;
            };

            // src: PDB 1.10.155 (member)
            struct MonoChainType
            {
                uint8_t unknown000[0x1c];
                unsigned short leftBelow;
                uint8_t unknown01e[0xe];
            };

            // src: PDB 1.10.155 (members)
            struct ScanChainType
            {
                MonoChainType* chain;
                MonotoneType* monotone;
                unsigned int vertex;
            };

            // src: PDB 1.10.155 (members)
            struct PendingEndType
            {
                unsigned int vertex;
                MonotoneType* monotone;
            };

            void addPendingEnd(ScanChainType* dst, ScanChainType* pending, float y);

            uint8_t unknown008[0x270];
            ArrayPaged<BaseLineType, 4, 4> BaseLines;
            ArrayPaged<PendingEndType, 4, 4> PendingEnds;
            uint8_t unknown2c8[0x2a0];
        };

        // a chain ending inside a styled monotone piece: the piece gets its lower base line (made on the first such end)
        // and the end is queued under it
        void Tessellator::addPendingEnd(ScanChainType* dst, ScanChainType* pending, float y)
        {
            if (dst && dst->monotone && dst->monotone->style)
            {
                MonotoneType* m = dst->monotone;
                if (m->lowerBase == 0)
                {
                    BaseLineType lowerBase;
                    lowerBase.y = y;
                    lowerBase.styleLeft = pending->chain->leftBelow;
                    lowerBase.vertexLeft = dst->vertex;
                    lowerBase.vertexRight = ~0U;
                    lowerBase.firstChain = (unsigned int)PendingEnds.GetSize();
                    lowerBase.numChains = 0;
                    lowerBase.leftAbove = ~0U;
                    BaseLines.PushBack(lowerBase);
                    m->lowerBase = &BaseLines.Back();
                }
                PendingEndType pe;
                pe.vertex = pending->vertex;
                pe.monotone = pending->monotone;
                PendingEnds.PushBack(pe);
                ++m->lowerBase->numChains;
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_Tessellator_addPendingEnd

// @f4 0x1423756a0  Scaleform/render/Render_Tessellator.cpp:3490
namespace ns_Scaleform_Render_Tessellator_addStrokerEdge {
// A pair of 28-bit IDs.  src: reasoned name
struct StrokerEdgeType {
    uint32_t from;
    uint32_t to;
};

// A block queue of links, 16 per block.  src: reasoned name
struct LinkQueue {
    void* unknown000;
    uint64_t size;
    uint64_t blockCount;
    void* unknown018;
    StrokerEdgeType** blocks;
};

void Scaleform_Render_ArrayPaged_allocPage_StrokerEdgeType(LinkQueue* queue, uint64_t block);

// src: reasoned name
struct Tessellator {
    char unknown000[0x4c0];
    LinkQueue links;
    void addStrokerEdge(uint32_t from, uint32_t to);
};

// Queues a link between two different IDs.  src: reasoned name
void Tessellator::addStrokerEdge(uint32_t ia, uint32_t ib)
{
    StrokerEdgeType e;
    e.from = ia & 0xfffffff;
    e.to = ib & 0xfffffff;
    if (e.from == e.to)
        return;
    LinkQueue* queue = &links;
    uint64_t block = queue->size >> 4;
    if (block >= queue->blockCount)
        Scaleform_Render_ArrayPaged_allocPage_StrokerEdgeType(queue, block);
    queue->blocks[block][(uint32_t)queue->size & 0xf] = e;
    ++queue->size;
}
}   // namespace ns_Scaleform_Render_Tessellator_addStrokerEdge

// @f4 0x142375720  Scaleform/render/Render_Tessellator.cpp:3532
namespace ns_Scaleform_Render_Tessellator_addStrokerJoin {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Tessellator.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142375720
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
}
namespace Scaleform { namespace Render {
typedef float CoordType;
namespace Math2D
{
inline CoordType Distance(CoordType x1, CoordType y1,
                          CoordType x2, CoordType y2)
{
    CoordType dx = x2 - x1;
    CoordType dy = y2 - y1;
    return sqrtf(dx * dx + dy * dy);
}
template<class V1, class V2>
inline CoordType Distance(const V1& v1, const V2& v2)
{
    CoordType dx = v2.x - v1.x;
    CoordType dy = v2.y - v1.y;
    return sqrtf(dx*dx + dy*dy);
}
template<class V1, class V2, class V3>
inline CoordType TurnRatio(const V1& v1, const V2& v2, const V3& v3,
                           CoordType len1, CoordType len2)
{
    CoordType ax = v2.x - v1.x;
    CoordType ay = v2.y - v1.y;
    CoordType bx = v3.x - v2.x;
    CoordType by = v3.y - v2.y;
    CoordType a = (ax*bx + ay*by) / (len1 * len2 * 2);
    if(bx*ay > by*ax) a = 1-a;
    return a - 0.5f;
}
inline bool Intersection(CoordType ax, CoordType ay,
                         CoordType bx, CoordType by,
                         CoordType cx, CoordType cy,
                         CoordType dx, CoordType dy,
                         CoordType* x, CoordType* y,
                         CoordType epsilon)
{
    CoordType na  = (ay-cy) * (dx-cx) - (ax-cx) * (dy-cy);
    CoordType den = (bx-ax) * (dy-cy) - (by-ay) * (dx-cx);
    if(fabsf(den) < epsilon)
    {
        return false;
    }
    CoordType u = na / den;
    *x = ax + u * (bx-ax);
    *y = ay + u * (by-ay);
    return true;
}
}}}
namespace Scaleform { namespace Render {
class LinearHeap
{
public:
private:
};
template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayPaged
{
public:
    enum PageScale_e
    {
        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };
    UPInt GetSize() const
    {
        return Size;
    }
    const T& operator [] (UPInt i) const
    {
        return Pages[i >> PageShift][i & PageMask];
    }
private:
    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};
template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayJagged
{
    struct ArrayType
    {
        UPInt   Size;
        UPInt   NumPages;
        T**     Pages;
    };
public:
    enum PageScale_e
    {
        ArrayInc  = 16,
        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };
    void PushBack(UPInt i, const T& val)
    {
        *dataPtr(i) = val;
        ++Arrays[i].Size;
    }
private:
    void allocPage(ArrayType* a, UPInt nb)
    ;
    T* dataPtr(UPInt i)
    {
        ArrayType* a = &Arrays[i];
        UPInt nb = a->Size >> PageShift;
        if(nb >= a->NumPages)
        {
            allocPage(a, nb);
        }
        return a->Pages[nb] + (a->Size & PageMask);
    }
    LinearHeap* pHeap;
    ArrayType*  Arrays;
    UPInt       NumArrays;
    UPInt       MaxArrays;
};
template<class T> class ArrayUnsafe
{
public:
private:
    LinearHeap* pHeap;
    UPInt       Size;
    T*          Array;
};
template<class T> class ArrayMatrix
{
public:
private:
    LinearHeap* pHeap;
    UPInt       Size;
    T*          Array;
};
}}
namespace Scaleform { namespace Render {
struct TessMesh
{
};
struct TessVertex
{
    CoordType x, y;
    unsigned  Idx;
    UInt16    Styles[2];
    UInt16    Flags;
};
class TessBase
{
public:
    virtual unsigned    GetVertices(TessMesh* mesh, TessVertex* vertices, unsigned num) const = 0;
};
}}
namespace Scaleform { namespace Render {
class Tessellator : public TessBase
{
public:
    enum FillRuleType
    {
        FillNonZero,
        FillEvenOdd,
        FillStroker
    };
    struct SrcVertexType
    {
    };
    struct MonoVertexType
    {
    };
    struct TriangleType
    {
        union
        {
            struct { unsigned v1, v2, v3; } t;
        } d;
    };
private:
    static inline unsigned verIdx(unsigned v)        { return v & 0x0FFFFFFF; }
    struct PathType
    {
    };
    struct EdgeType
    {
    };
    struct MonoChainType
    {
    };
    struct IntersectionType
    {
    };
    struct BaseLineType
    {
    };
    struct MonotoneType
    {
    };
    struct ScanChainType
    {
    };
    struct PendingEndType
    {
    };
    struct StrokerEdgeType
    {
        unsigned node1, node2;
    };
public:
private:
    typedef ArrayPaged<SrcVertexType, 4, 16>   SrcVertexArray;
    typedef ArrayPaged<TessVertex, 4, 16>      MeshVertexArray;
    typedef ArrayPaged<MonoChainType*, 4, 8>   ChainPtrArray;
    typedef ArrayPaged<ScanChainType, 4, 8>    ScanChainArray;
    typedef ArrayPaged<PendingEndType, 4, 4>   PendingEndArray;
    typedef ArrayJagged<TriangleType, 4, 16>   TriangleArray;
    unsigned addStrokerJoin(const StrokerEdgeType* e1, const StrokerEdgeType* e2);
    void     emitStrokerVertex(CoordType x, CoordType y);
    LinearHeap*                                 pHeap1;
    LinearHeap*                                 pHeap2;
    FillRuleType                                FillRule;
    CoordType                                   Epsilon;
    unsigned                                    VertexLimit;
    ArrayUnsafe<UInt32>                         ComplexFlags;
    unsigned                                    MaxStyle;
    ArrayPaged<PathType, 4, 4>                  Paths;
    SrcVertexArray                              SrcVertices;
    unsigned                                    LastVertex;
    ArrayPaged<EdgeType, 4, 16>                 Edges;
    ArrayPaged<MonoChainType, 4, 16>            MonoChains;
    ArrayUnsafe<MonoChainType*>                 MonoChainsSorted;
    ArrayPaged<unsigned, 4, 16>                 Scanbeams;
    ChainPtrArray                               ActiveChains;
    ChainPtrArray                               InteriorChains;
    ArrayPaged<unsigned, 4, 16>                 ValidChains;
    ArrayPaged<unsigned, 4, 16>                 InteriorOrder;
    ArrayPaged<IntersectionType, 4, 4>          Intersections;
    ArrayUnsafe<int>                            StyleCounts;
    CoordType                                   LastX;
    CoordType                                   MinX;
    CoordType                                   MinY;
    CoordType                                   MaxX;
    CoordType                                   MaxY;
    ScanChainArray                              ChainsBelow;
    ScanChainArray                              ChainsAbove;
    ArrayPaged<BaseLineType, 4, 4>              BaseLines;
    PendingEndArray                             PendingEnds;
    ArrayPaged<MonotoneType, 4, 16>             Monotones;
    ArrayPaged<MonoVertexType, 4, 16>           MonoVertices;
    MeshVertexArray                             MeshVertices;
    ArrayMatrix<UInt16>                         StyleMatrix;
    ArrayPaged<TessMesh, 4, 4>                  Meshes;
    TriangleArray                               MeshTriangles;
    unsigned                                    MonoStyle;
    unsigned                                    MeshIdx;
    unsigned                                    FactorOneFlag;
    CoordType                                   EdgeAAWidth;
    bool                                        EdgeAAFlag;
    CoordType                                   IntersectionEpsilon;
};
}}
namespace Scaleform { namespace Render {
unsigned Tessellator::addStrokerJoin(const StrokerEdgeType* e1, const StrokerEdgeType* e2)
{
    unsigned refVertex = verIdx(e1->node2);
    const TessVertex& v1 = MeshVertices[verIdx(e1->node1)];
    const TessVertex& v2 = MeshVertices[refVertex];
    const TessVertex& v3 = MeshVertices[verIdx(e2->node2)];
    CoordType width = -2*EdgeAAWidth;
    CoordType len1 = Math2D::Distance(v1, v2);
    CoordType len2 = Math2D::Distance(v2, v3);
    CoordType turn = Math2D::TurnRatio(v1, v2, v3, len1, len2);
    CoordType epsilon = (len1 + len2) * IntersectionEpsilon;
    CoordType dx1 = width * (v1.y - v2.y) / len1;
    CoordType dy1 = width * (v2.x - v1.x) / len1;
    CoordType dx2 = width * (v2.y - v3.y) / len2;
    CoordType dy2 = width * (v3.x - v2.x) / len2;
    CoordType xi = v2.x;
    CoordType yi = v2.y;
    unsigned nv = 1;
    if (fabsf(turn) < 0.125f)
    {
        if(len1 > len2) emitStrokerVertex(v2.x + dx1, v2.y + dy1);
        else            emitStrokerVertex(v2.x + dx2, v2.y + dy2);
    }
    else
    {
        if (Math2D::Intersection(v1.x + dx1, v1.y + dy1,
                                 v2.x + dx1, v2.y + dy1,
                                 v2.x + dx2, v2.y + dy2,
                                 v3.x + dx2, v3.y + dy2,
                                 &xi, &yi, epsilon))
        {
            CoordType d1 = Math2D::Distance(v2.x, v2.y, xi, yi);
            CoordType lim;
            if(turn > 0)
            {
                lim = ((len1 < len2) ? len1 : len2) / turn;
                if(d1 > lim)
                {
                    emitStrokerVertex(v2.x + dx1, v2.y + dy1);
                    emitStrokerVertex(v2.x + dx2, v2.y + dy2);
                    nv = 2;
                }
                else
                {
                    emitStrokerVertex(xi, yi);
                }
            }
            else
            {
                lim = -width * 4;
                if(d1 <= lim)
                {
                    emitStrokerVertex(xi, yi);
                }
                else
                {
                    emitStrokerVertex(v2.x + dx1 - 2*dy1, v2.y + dy1 + 2*dx1);
                    emitStrokerVertex(v2.x + dx2 + 2*dy2, v2.y + dy2 - 2*dx2);
                    TriangleType tri;
                    tri.d.t.v1 = refVertex;
                    tri.d.t.v2 = (unsigned)MeshVertices.GetSize() - 2;
                    tri.d.t.v3 = (unsigned)MeshVertices.GetSize() - 1;
                    MeshTriangles.PushBack(0, tri);
                    nv = 2;
                }
            }
        }
        else
        {
            emitStrokerVertex(v2.x + dx1, v2.y + dy1);
            emitStrokerVertex(v2.x + dx2, v2.y + dy2);
            nv = 2;
        }
    }
    return nv;
}
}}
}   // namespace ns_Scaleform_Render_Tessellator_addStrokerJoin

// @f4 0x142375bc0  Scaleform/render/Render_Tessellator.cpp:344
namespace ns_Scaleform_Render_Tessellator_addStyle {
struct LinearHeap;

// Allocates size bytes from the heap's current page.
void* Scaleform_Render_LinearHeap_Alloc(LinearHeap* heap, size_t size);

struct WordArray {
    LinearHeap* heap;
    size_t count;
    uint32_t* data;

    void Resize(size_t newCount)
    {
        if (newCount > count) {
            uint32_t* newData = static_cast<uint32_t*>(Scaleform_Render_LinearHeap_Alloc(heap, newCount * sizeof(uint32_t)));
            memset(newData, 0, newCount * sizeof(uint32_t));
            if (data && count)
                memcpy(newData, data, count * sizeof(uint32_t));
            data = newData;
        }
        count = newCount;
    }
};

struct Tessellator {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    uint8_t unk20;
    uint8_t unk21;
    uint8_t unk22;
    uint8_t modified;
    WordArray words;
    uint32_t maxIndex;

    void Scaleform_Render_Tessellator_addStyle(uint32_t index, bool set);
};

// Grows the word array until it covers the index, optionally sets the bit, and tracks the largest index seen.
void Tessellator::Scaleform_Render_Tessellator_addStyle(uint32_t style, bool complex)
{
    if (style == 0)
        return;
    size_t bit = style;
    while (words.count * 32 <= bit)
        words.Resize(words.count ? words.count * 2 : 8);
    if (complex) {
        words.data[bit >> 5] |= 1 << (style & 31);
        modified = 1;
    }
    if (maxIndex < style)
        maxIndex = style;
}
}   // namespace ns_Scaleform_Render_Tessellator_addStyle

// @f4 0x142375cd0  Scaleform/render/Render_Tessellator.cpp:3082
namespace ns_Scaleform_Render_Tessellator_addTriangleAA {
// src: PC_PDB_2019 0x142375cd0
// Scaleform::Render::Tessellator::addTriangleAA(MonoVertexType*, MonoVertexType*,
// MonoVertexType*, CoordType), from Scaleform/Render/Render_Tessellator.cpp.
// This build has SF_RENDER_ENABLE_EDGEAA and SF_RENDER_ENABLE_MOUNTAINS.

// Grows the page pointer table of one array in a jagged array.
void InsertSplitArenaPointerTableBlock(void* const* pArenaRef,
                                       size_t* pBlock, size_t page);

namespace Scaleform {
namespace Render {

typedef float    CoordType;
typedef int16_t  SInt16;
typedef uint16_t UInt16;
typedef size_t   UPInt;

const CoordType MaxCoord =  1.0e30f;
const CoordType MinCoord = -1.0e30f;

namespace Math2D
{

// Signed area of the triangle (v1, v2, v); positive means counterclockwise.
template<class V1, class V2, class V3>
inline CoordType CrossProduct(const V1& v1, const V2& v2, const V3& v)
{
    return (v.x - v2.x)*(v2.y - v1.y) - (v.y - v2.y)*(v2.x - v1.x);
}

} // namespace Math2D

class LinearHeap
{
public:
    void* Alloc(UPInt size);
};

// Page-based array used by the tessellator. Pages are fixed-size blocks of
// 1 << PageSh elements; a page is allocated on first use.
template<class T, unsigned PageSh, unsigned PtrPoolInc>
class ArrayPaged
{
public:
    enum PageScale_e
    {
        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };

    typedef T ValueType;

    void PushBack(const T& val)
    {
        *dataPtr() = val;
        ++Size;
    }

    UPInt GetSize() const
    {
        return Size;
    }

    const T& operator [] (UPInt i) const
    {
        return Pages[i >> PageShift][i & PageMask];
    }

    T& operator [] (UPInt i)
    {
        return Pages[i >> PageShift][i & PageMask];
    }

private:
    void allocPage(UPInt nb);

    T* dataPtr()
    {
        UPInt nb = Size >> PageShift;
        if(nb >= NumPages)
        {
            allocPage(nb);
        }
        return Pages[nb] + (Size & PageMask);
    }

    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};

template<class T>
class ArrayUnsafe
{
private:
    LinearHeap* pHeap;
    size_t      Size;
    T*          Array;
};

// Fixed n-by-n matrix of style flags kept in the linear heap.
template<class T>
class ArrayMatrix
{
public:
    typedef T ValueType;

    __forceinline void Resize(UPInt size)
    {
        Size = size;
        Array = pHeap->Alloc(size * size * sizeof(T));
        memset(Array, 0xFF, size * size * sizeof(T));
    }

private:
    LinearHeap* pHeap;
    UPInt       Size;
    T*          Array;
};

// Array of independently growing arrays, used for the per-mesh triangles.
template<class T, unsigned PageSh, unsigned PtrPoolInc>
class ArrayJagged
{
public:
    enum PageScale_e
    {
        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };

    typedef T ValueType;

    void AddArray();

    void PushBack(UPInt i, const T& val)
    {
        *dataPtr(i) = val;
        ++Arrays[i].Size;
    }

private:
    struct ArrayType
    {
        UPInt   Size;
        UPInt   NumPages;
        UPInt   MaxPages;
        T**     Pages;
    };

    void allocPage(ArrayType* a, UPInt nb)
    {
        InsertSplitArenaPointerTableBlock((void* const*)this, (UPInt*)a, nb);
    }

    T* dataPtr(UPInt i)
    {
        ArrayType* a = &Arrays[i];
        UPInt nb = a->Size >> PageShift;
        if(nb >= a->NumPages)
        {
            allocPage(a, nb);
        }
        return a->Pages[nb] + (a->Size & PageMask);
    }

    LinearHeap* pHeap;
    ArrayType*  Arrays;
    UPInt       NumArrays;
    UPInt       MaxArrays;
};

struct TessVertex
{
    CoordType x, y;
    unsigned  Idx;
    UInt16    Styles[2];
    UInt16    Flags;
    UInt16    Mesh;
};

struct TessMesh
{
    unsigned MeshIdx;
    unsigned Style1;
    unsigned Style2;
    unsigned Flags1;
    unsigned Flags2;
    unsigned StartVertex;
    unsigned VertexCount;
};

enum TessStyleFlags
{
    TessStyleTranslucent = 0x0001,
    TessStyleOpaque      = 0x0002,
    TessStyleFactorHalf  = 0x0004,
    TessStyleFactorOne   = 0x0008,
    TessStyleMixColors   = 0x0010,
    TessStyleUseColor2   = 0x0020,
    TessStyleComplex     = 0x8000
};

// The tessellator's polymorphic base; only the vfptr slot matters for layout.
class TessBase
{
protected:
    void* vfptr;
};

class Tessellator : public TessBase
{
public:
    enum FillRuleType
    {
        FillNonZero,
        FillEvenOdd,
        FillStroker
    };

    struct SrcVertexType
    {
        CoordType x, y;
    };

    struct MonoVertexType
    {
        unsigned        srcVer;
        unsigned        aaVer;
        MonoVertexType* next;
    };

    struct TriangleType
    {
        union
        {
            struct { MonoVertexType *v1, *v2, *v3; } m;
            struct { unsigned v1, v2, v3; } t;
        } d;
    };

private:
    struct PathType
    {
        unsigned start;
        unsigned end;
        unsigned leftStyle;
        unsigned rightStyle;
    };

    struct EdgeType
    {
        unsigned  lower;
        CoordType slope;
    };

    struct MonoChainType
    {
        unsigned    edge;
        unsigned    end;
        CoordType   ySort;
        CoordType   xb;
        CoordType   xt;

        SInt16      dir;
        UInt16      flags;

        UInt16      leftStyle;
        UInt16      rightStyle;
        UInt16      leftBelow;
        UInt16      leftAbove;
        UInt16      rightBelow;
        UInt16      rightAbove;

        unsigned    posIntr;
        unsigned    posScan;
    };

    struct IntersectionType;
    struct ScanChainType;
    struct BaseLineType;
    struct PendingEndType;
    struct TmpEdgeAAType;
    struct EdgeAAType;
    struct OuterEdgeType;
    struct StrokerEdgeType;
    struct InnerQuadType;
    struct StarVertexType;

    struct MonotoneType
    {
        MonoVertexType* start;
        union
        {
            struct
            {
                unsigned    lastIdx;
                unsigned    prevIdx1;
                unsigned    prevIdx2;
            } m;
            struct
            {
                unsigned    startTriangle;
                unsigned    numTriangles;
                unsigned    meshIdx;
            } t;
        }               d;
        unsigned        style;
        BaseLineType*   lowerBase;
    };

    static unsigned verIdx(unsigned v)
    {
        return v & 0x0FFFFFFF;
    }

    unsigned emitVertex(unsigned meshIdx, unsigned ver, unsigned style, unsigned flags);
    void     moveVertexAA(const TessVertex& refVer, TessVertex* aaVer,
                          const TessVertex& v2, const TessVertex& v3);
    void     addTriangleAA(MonoVertexType* v1, MonoVertexType* v2,
                           MonoVertexType* v3, CoordType cp);

    LinearHeap*                                 pHeap1;
    LinearHeap*                                 pHeap2;
    FillRuleType                                FillRule;
    CoordType                                   Epsilon;
    bool                                        HasEpsilon;
    bool                                        StrokerMode;
    bool                                        InvasiveMerge;
    bool                                        HasComplexFill;
    unsigned                                    VertexLimit;

    ArrayUnsafe<unsigned long>                  ComplexFlags;
    unsigned                                    MaxStyle;
    ArrayPaged<PathType, 4, 4>                  Paths;
    ArrayPaged<SrcVertexType, 4, 16>            SrcVertices;
    unsigned                                    LastVertex;
    ArrayPaged<EdgeType, 4, 16>                 Edges;
    ArrayPaged<MonoChainType, 4, 16>            MonoChains;
    ArrayUnsafe<MonoChainType*>                 MonoChainsSorted;
    ArrayPaged<unsigned, 4, 16>                 Scanbeams;

    ArrayPaged<MonoChainType*, 4, 8>            ActiveChains;
    ArrayPaged<MonoChainType*, 4, 8>            InteriorChains;
    ArrayPaged<unsigned, 4, 16>                 ValidChains;
    ArrayPaged<unsigned, 4, 16>                 InteriorOrder;
    ArrayPaged<IntersectionType, 4, 4>          Intersections;

    ArrayUnsafe<int>                            StyleCounts;

    CoordType                                   LastX;
    CoordType                                   MinX;
    CoordType                                   MinY;
    CoordType                                   MaxX;
    CoordType                                   MaxY;

    ArrayPaged<ScanChainType, 4, 8>             ChainsBelow;
    ArrayPaged<ScanChainType, 4, 8>             ChainsAbove;
    ArrayPaged<BaseLineType, 4, 4>              BaseLines;
    ArrayPaged<PendingEndType, 4, 4>            PendingEnds;

    ArrayPaged<MonotoneType, 4, 16>             Monotones;
    ArrayPaged<MonoVertexType, 4, 16>           MonoVertices;
    ArrayPaged<TessVertex, 4, 16>               MeshVertices;

    ArrayMatrix<UInt16>                         StyleMatrix;
    ArrayPaged<TessMesh, 4, 4>                  Meshes;
    ArrayJagged<TriangleType, 4, 16>            MeshTriangles;

    unsigned                                    MonoStyle;
    unsigned                                    MeshIdx;
    unsigned                                    FactorOneFlag;

    CoordType                                   EdgeAAWidth;
    bool                                        EdgeAAFlag;
    CoordType                                   IntersectionEpsilon;
    ArrayPaged<MonoVertexType*, 4, 8>           LeftChain;
    ArrayPaged<MonoVertexType*, 4, 8>           RightChain;
    ArrayPaged<TmpEdgeAAType, 3, 4>             TmpEdgeFan;
    ArrayUnsafe<EdgeAAType>                     EdgeFans;
    ArrayPaged<unsigned, 3, 4>                  StartFan;
    ArrayPaged<unsigned, 3, 4>                  EndFan;
    ArrayPaged<OuterEdgeType, 4, 16>            OuterEdges;
    ArrayPaged<StrokerEdgeType, 4, 16>          StrokerEdges;

    ArrayPaged<MonoVertexType*, 4, 2>           MonoStack;
    ArrayPaged<InnerQuadType, 4, 16>            InnerQuads;

    ArrayPaged<StarVertexType, 4, 16>           StarVertices;

    int                                         FakeVar;
};

//-----------------------------------------------------------------------
void Tessellator::addTriangleAA(MonoVertexType* self,
                                MonoVertexType* v2,
                                MonoVertexType* v3,
                                CoordType cp)
{
    // The new monotone-mountains triangulation passes a zero cross product.
    (void)cp;

    TriangleType tri;
    if (EdgeAAFlag)
    {
        const TessVertex& refV1 = MeshVertices[verIdx(self->srcVer)];
        const TessVertex& refV2 = MeshVertices[verIdx(v2->srcVer)];
        const TessVertex& refV3 = MeshVertices[verIdx(v3->srcVer)];
        TessVertex* aaV1 = &MeshVertices[verIdx(self->aaVer)];
        TessVertex* aaV2 = &MeshVertices[verIdx(v2->aaVer)];
        TessVertex* aaV3 = &MeshVertices[verIdx(v3->aaVer)];

        // Move the anti-aliasing vertices inward while they sit outside
        // the opposite edge of the triangle.
        //------------------
        if (Math2D::CrossProduct(refV2, refV3, *aaV1) >= 0)
            moveVertexAA(refV1, aaV1, refV2, refV3);

        if (Math2D::CrossProduct(refV3, refV1, *aaV2) >= 0)
            moveVertexAA(refV2, aaV2, refV3, refV1);

        if (Math2D::CrossProduct(refV1, refV2, *aaV3) >= 0)
            moveVertexAA(refV3, aaV3, refV1, refV2);

        tri.d.m.v1 = self;
        tri.d.m.v2 = v2;
        tri.d.m.v3 = v3;
    }
    else
    {
        tri.d.t.v1 = emitVertex(MeshIdx, verIdx(self->srcVer), MonoStyle, FactorOneFlag);
        tri.d.t.v2 = emitVertex(MeshIdx, verIdx(v2->srcVer), MonoStyle, FactorOneFlag);
        tri.d.t.v3 = emitVertex(MeshIdx, verIdx(v3->srcVer), MonoStyle, FactorOneFlag);
    }
    MeshTriangles.PushBack(MeshIdx, tri);
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_Tessellator_addTriangleAA

// @f4 0x142375fe0  Scaleform/render/render_containers.h:453
namespace ns_Scaleform_Render_ArrayJagged_allocPage {
extern void* Scaleform_Render_LinearHeap_Alloc(void*, size_t);
// src: REASONED from the split arena and table arguments, doubling growth, and installed pointer.
void InsertSplitArenaPointerTableBlock(void* const* arena, uintptr_t* a, size_t nb) {
    if(nb >= a[2]) {
        if(a[3]) {
            void* storage=Scaleform_Render_LinearHeap_Alloc(*arena, 16*a[2]);
            memcpy(storage,reinterpret_cast<const void*>(a[3]),8*a[1]);
            a[3]=reinterpret_cast<uintptr_t>(storage);
            a[2]*=2;
        } else {
            a[2]=16;
            a[3]=reinterpret_cast<uintptr_t>(Scaleform_Render_LinearHeap_Alloc(*arena,128));
        }
    }
    void* entry=Scaleform_Render_LinearHeap_Alloc(*arena,0x180);
    reinterpret_cast<void**>(a[3])[nb]=entry;
    ++a[1];
}
}   // namespace ns_Scaleform_Render_ArrayJagged_allocPage

// @f4 0x142376090  Scaleform/render/render_containers.h:250
namespace ns_Scaleform_Render_ArrayPaged_unsigned_int_3_4_allocPage {
extern void* Scaleform_Render_LinearHeap_Alloc(void*, size_t);

// src: REASONED allocates or grows the arena-backed pointer table and installs the allocated block at the requested index.
void InsertArenaPointerTableBlockOfSize20(uintptr_t* fields, size_t nb) {
    if (nb >= fields[3]) {
        if (fields[4]) {
            void* table = Scaleform_Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 16 * fields[3]);
            memcpy(table, reinterpret_cast<const void*>(fields[4]), 8 * fields[2]);
            fields[4] = reinterpret_cast<uintptr_t>(table);
            fields[3] *= 2;
        } else {
            fields[3] = 0x4;
            fields[4] = reinterpret_cast<uintptr_t>(Scaleform_Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0x20));
        }
    }
    void* entry = Scaleform_Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0x20);
    reinterpret_cast<void**>(fields[4])[nb] = entry;
    ++fields[2];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_unsigned_int_3_4_allocPage

// @f4 0x142376130  Scaleform/render/render_containers.h:250
extern void* Scaleform_Render_LinearHeap_Alloc(void*, size_t);

// src: REASONED allocates or grows the arena-backed pointer table and installs the allocated block at the requested index.
void InsertArenaPointerTableBlockOfSize40(uintptr_t* fields, size_t index) {
    if (index >= fields[3]) {
        if (fields[4]) {
            void* table = Scaleform_Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 16 * fields[3]);
            memcpy(table, reinterpret_cast<const void*>(fields[4]), 8 * fields[2]);
            fields[4] = reinterpret_cast<uintptr_t>(table);
            fields[3] *= 2;
        } else {
            fields[3] = 0x10;
            fields[4] = reinterpret_cast<uintptr_t>(Scaleform_Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0x80));
        }
    }
    void* entry = Scaleform_Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0x40);
    reinterpret_cast<void**>(fields[4])[index] = entry;
    ++fields[2];
}

// @f4 0x1423761d0  Scaleform/render/render_containers.h:250
namespace ns_Scaleform_Render_ArrayPaged_allocPage_Tessellator_MonoChainType_8 {
extern void* Scaleform_Render_LinearHeap_Alloc(void*, size_t);

// src: REASONED allocates or grows the arena-backed pointer table and installs the allocated block at the requested index.
void InsertArenaPointerTableBlockOfSize80(uintptr_t* fields, size_t nb) {
    if (nb >= fields[3]) {
        if (fields[4]) {
            void* table = Scaleform_Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 16 * fields[3]);
            memcpy(table, reinterpret_cast<const void*>(fields[4]), 8 * fields[2]);
            fields[4] = reinterpret_cast<uintptr_t>(table);
            fields[3] *= 2;
        } else {
            fields[3] = 0x8;
            fields[4] = reinterpret_cast<uintptr_t>(Scaleform_Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0x40));
        }
    }
    void* entry = Scaleform_Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0x80);
    reinterpret_cast<void**>(fields[4])[nb] = entry;
    ++fields[2];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_allocPage_Tessellator_MonoChainType_8

// @f4 0x142376270  Scaleform/render/render_containers.h:250
namespace ns_Scaleform_Render_ArrayPaged_allocPage_MonoVertexType_2 {
// A pointer table with a capacity that doubles when a slot beyond the end is requested.
struct PointerTable {
    void* allocator;      // +0x00
    uint64_t unk08;       // +0x08
    uint64_t count;       // +0x10
    uint64_t capacity;    // +0x18
    void** entries;       // +0x20
};

extern "C" void* Scaleform_Render_LinearHeap_Alloc(void* allocator, size_t bytes);

void Scaleform_Render_ArrayPaged_allocPage_MonoVertexType_2(PointerTable* self, uint64_t nb) {
    if (nb >= self->capacity) {
        if (self->entries) {
            void* grown = Scaleform_Render_LinearHeap_Alloc(self->allocator, self->capacity * 16);
            memcpy(grown, self->entries, self->count * 8);
            self->entries = (void**)grown;
            self->capacity = self->capacity * 2;
        } else {
            self->capacity = 2;
            self->entries = (void**)Scaleform_Render_LinearHeap_Alloc(self->allocator, 16);
        }
    }
    void* element = Scaleform_Render_LinearHeap_Alloc(self->allocator, 128);
    self->entries[nb] = element;
    ++self->count;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_allocPage_MonoVertexType_2

// @f4 0x142376310  Scaleform/render/render_containers.h:250
namespace ns_Scaleform_Render_ArrayPaged_allocPage_MonoVertexType_8 {
extern void* Scaleform_Render_LinearHeap_Alloc(void*, size_t);

// src: REASONED allocates or grows the arena-backed pointer table and installs the allocated block at the requested index.
void InsertArenaPointerTableBlockOfSize80(uintptr_t* fields, size_t nb) {
    if (nb >= fields[3]) {
        if (fields[4]) {
            void* table = Scaleform_Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 16 * fields[3]);
            memcpy(table, reinterpret_cast<const void*>(fields[4]), 8 * fields[2]);
            fields[4] = reinterpret_cast<uintptr_t>(table);
            fields[3] *= 2;
        } else {
            fields[3] = 0x8;
            fields[4] = reinterpret_cast<uintptr_t>(Scaleform_Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0x40));
        }
    }
    void* entry = Scaleform_Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0x80);
    reinterpret_cast<void**>(fields[4])[nb] = entry;
    ++fields[2];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_allocPage_MonoVertexType_8

// @f4 0x1423763b0  Scaleform/render/render_containers.h:250
namespace ns_Scaleform_Render_ArrayPaged_allocPage_BaseLineType {
extern void* Scaleform_Render_LinearHeap_Alloc(void*, size_t);

// src: REASONED allocates or grows the arena-backed pointer table and installs the allocated block at the requested index.
void InsertArenaPointerTableBlockOfSize1C0(uintptr_t* fields, size_t nb) {
    if (nb >= fields[3]) {
        if (fields[4]) {
            void* table = Scaleform_Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 16 * fields[3]);
            memcpy(table, reinterpret_cast<const void*>(fields[4]), 8 * fields[2]);
            fields[4] = reinterpret_cast<uintptr_t>(table);
            fields[3] *= 2;
        } else {
            fields[3] = 0x4;
            fields[4] = reinterpret_cast<uintptr_t>(Scaleform_Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0x20));
        }
    }
    void* entry = Scaleform_Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0x1c0);
    reinterpret_cast<void**>(fields[4])[nb] = entry;
    ++fields[2];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_allocPage_BaseLineType

// @f4 0x142376450  Scaleform/render/render_containers.h:250
namespace ns_Scaleform_Render_ArrayPaged_allocPage_EdgeType {
extern void* Scaleform_Render_LinearHeap_Alloc(void*, size_t);

// src: REASONED allocates or grows the arena-backed pointer table and installs the allocated block at the requested index.
void InsertArenaPointerTableBlockOfSize80(uintptr_t* fields, size_t nb) {
    if (nb >= fields[3]) {
        if (fields[4]) {
            void* table = Scaleform_Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 16 * fields[3]);
            memcpy(table, reinterpret_cast<const void*>(fields[4]), 8 * fields[2]);
            fields[4] = reinterpret_cast<uintptr_t>(table);
            fields[3] *= 2;
        } else {
            fields[3] = 0x10;
            fields[4] = reinterpret_cast<uintptr_t>(Scaleform_Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0x80));
        }
    }
    void* entry = Scaleform_Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0x80);
    reinterpret_cast<void**>(fields[4])[nb] = entry;
    ++fields[2];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_allocPage_EdgeType

// @f4 0x1423764f0  Scaleform/render/render_containers.h:250
namespace ns_Scaleform_Render_ArrayPaged_allocPage_InnerQuadType {
extern void* Scaleform_Render_LinearHeap_Alloc(void*, size_t);

// src: REASONED allocates or grows the arena-backed pointer table and installs the allocated block at the requested index.
void InsertArenaPointerTableBlockOfSize100(uintptr_t* fields, size_t nb) {
    if (nb >= fields[3]) {
        if (fields[4]) {
            void* table = Scaleform_Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 16 * fields[3]);
            memcpy(table, reinterpret_cast<const void*>(fields[4]), 8 * fields[2]);
            fields[4] = reinterpret_cast<uintptr_t>(table);
            fields[3] *= 2;
        } else {
            fields[3] = 0x10;
            fields[4] = reinterpret_cast<uintptr_t>(Scaleform_Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0x80));
        }
    }
    void* entry = Scaleform_Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0x100);
    reinterpret_cast<void**>(fields[4])[nb] = entry;
    ++fields[2];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_allocPage_InnerQuadType

// @f4 0x142376590  Scaleform/render/render_containers.h:250
namespace ns_Scaleform_Render_ArrayPaged_allocPage_Tessellator_IntersectionType {
extern void* Scaleform_Render_LinearHeap_Alloc(void*, size_t);

// src: REASONED allocates or grows the arena-backed pointer table and installs the allocated block at the requested index.
void InsertArenaPointerTableBlockOfSizeC0(uintptr_t* fields, size_t nb) {
    if (nb >= fields[3]) {
        if (fields[4]) {
            void* table = Scaleform_Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 16 * fields[3]);
            memcpy(table, reinterpret_cast<const void*>(fields[4]), 8 * fields[2]);
            fields[4] = reinterpret_cast<uintptr_t>(table);
            fields[3] *= 2;
        } else {
            fields[3] = 0x4;
            fields[4] = reinterpret_cast<uintptr_t>(Scaleform_Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0x20));
        }
    }
    void* entry = Scaleform_Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0xc0);
    reinterpret_cast<void**>(fields[4])[nb] = entry;
    ++fields[2];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_allocPage_Tessellator_IntersectionType

// @f4 0x142376630  Scaleform/render/render_containers.h:250
namespace ns_Scaleform_Render_ArrayPaged_allocPage_Tessellator_MonoChainType {
extern void* Scaleform_Render_LinearHeap_Alloc(void*, size_t);

// src: REASONED allocates or grows the arena-backed pointer table and installs the allocated block at the requested index.
void InsertArenaPointerTableBlockOfSize2C0(uintptr_t* fields, size_t nb) {
    if (nb >= fields[3]) {
        if (fields[4]) {
            void* table = Scaleform_Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 16 * fields[3]);
            memcpy(table, reinterpret_cast<const void*>(fields[4]), 8 * fields[2]);
            fields[4] = reinterpret_cast<uintptr_t>(table);
            fields[3] *= 2;
        } else {
            fields[3] = 0x10;
            fields[4] = reinterpret_cast<uintptr_t>(Scaleform_Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0x80));
        }
    }
    void* entry = Scaleform_Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0x2c0);
    reinterpret_cast<void**>(fields[4])[nb] = entry;
    ++fields[2];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_allocPage_Tessellator_MonoChainType

// @f4 0x1423766d0  Scaleform/render/render_containers.h:250
namespace ns_Scaleform_Render_ArrayPaged_allocPage_Tessellator_MonoVertexType {
// Scaleform_Render_ArrayPaged_allocPage_Tessellator_MonoVertexType: adds page a_page (256 bytes from the arena) to the page table, doubling the
// table (starting at 16 entries) when the page index is beyond its capacity.

struct Arena;

void* Scaleform_Render_LinearHeap_Alloc(Arena* a_arena, unsigned long long a_bytes);

struct PageTable
{
    void Scaleform_Render_ArrayPaged_allocPage_Tessellator_MonoVertexType(unsigned long long a_page);

    Arena* arena;
    void* unk08;
    unsigned long long pageCount;
    unsigned long long capacity;
    void** pages;
};

void PageTable::Scaleform_Render_ArrayPaged_allocPage_Tessellator_MonoVertexType(unsigned long long nb)
{
    if (nb >= capacity) {
        if (pages) {
            void** grown = static_cast<void**>(Scaleform_Render_LinearHeap_Alloc(arena, capacity * 16));
            memcpy(grown, pages, pageCount * 8);
            pages = grown;
            capacity = capacity * 2;
        } else {
            capacity = 16;
            pages = static_cast<void**>(Scaleform_Render_LinearHeap_Alloc(arena, 0x80));
        }
    }
    pages[nb] = Scaleform_Render_LinearHeap_Alloc(arena, 0x100);
    ++pageCount;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_allocPage_Tessellator_MonoVertexType

// @f4 0x142376770  Scaleform/render/render_containers.h:250
extern void* Scaleform_Render_LinearHeap_Alloc(void*, size_t);

// src: REASONED allocates or grows the arena-backed pointer table and installs the allocated block at the requested index.
void InsertArenaPointerTableBlockOfSize200(uintptr_t* fields, size_t index) {
    if (index >= fields[3]) {
        if (fields[4]) {
            void* table = Scaleform_Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 16 * fields[3]);
            memcpy(table, reinterpret_cast<const void*>(fields[4]), 8 * fields[2]);
            fields[4] = reinterpret_cast<uintptr_t>(table);
            fields[3] *= 2;
        } else {
            fields[3] = 0x10;
            fields[4] = reinterpret_cast<uintptr_t>(Scaleform_Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0x80));
        }
    }
    void* entry = Scaleform_Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0x200);
    reinterpret_cast<void**>(fields[4])[index] = entry;
    ++fields[2];
}

// @f4 0x142376810  Scaleform/render/render_containers.h:250
namespace ns_Scaleform_Render_ArrayPaged_allocPage_OuterEdgeType {
extern void* Scaleform_Render_LinearHeap_Alloc(void*, size_t);

// src: REASONED allocates or grows the arena-backed pointer table and installs the allocated block at the requested index.
void InsertArenaPointerTableBlockOfSize100(uintptr_t* fields, size_t nb) {
    if (nb >= fields[3]) {
        if (fields[4]) {
            void* table = Scaleform_Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 16 * fields[3]);
            memcpy(table, reinterpret_cast<const void*>(fields[4]), 8 * fields[2]);
            fields[4] = reinterpret_cast<uintptr_t>(table);
            fields[3] *= 2;
        } else {
            fields[3] = 0x10;
            fields[4] = reinterpret_cast<uintptr_t>(Scaleform_Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0x80));
        }
    }
    void* entry = Scaleform_Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0x100);
    reinterpret_cast<void**>(fields[4])[nb] = entry;
    ++fields[2];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_allocPage_OuterEdgeType

// @f4 0x1423768b0  Scaleform/render/render_containers.h:250
namespace ns_Scaleform_Render_ArrayPaged_allocPage_Tessellator_PathType {
extern void* Scaleform_Render_LinearHeap_Alloc(void*, size_t);

// src: REASONED allocates or grows the arena-backed pointer table and installs the allocated block at the requested index.
void InsertArenaPointerTableBlockOfSize100(uintptr_t* fields, size_t nb) {
    if (nb >= fields[3]) {
        if (fields[4]) {
            void* table = Scaleform_Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 16 * fields[3]);
            memcpy(table, reinterpret_cast<const void*>(fields[4]), 8 * fields[2]);
            fields[4] = reinterpret_cast<uintptr_t>(table);
            fields[3] *= 2;
        } else {
            fields[3] = 0x4;
            fields[4] = reinterpret_cast<uintptr_t>(Scaleform_Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0x20));
        }
    }
    void* entry = Scaleform_Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0x100);
    reinterpret_cast<void**>(fields[4])[nb] = entry;
    ++fields[2];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_allocPage_Tessellator_PathType

// @f4 0x142376950  Scaleform/render/render_containers.h:250
namespace ns_Scaleform_Render_ArrayPaged_allocPage_PendingEndType {
extern void* Scaleform_Render_LinearHeap_Alloc(void*, size_t);

// src: REASONED allocates or grows the arena-backed pointer table and installs the allocated block at the requested index.
void InsertArenaPointerTableBlockOfSize100(uintptr_t* fields, size_t nb) {
    if (nb >= fields[3]) {
        if (fields[4]) {
            void* table = Scaleform_Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 16 * fields[3]);
            memcpy(table, reinterpret_cast<const void*>(fields[4]), 8 * fields[2]);
            fields[4] = reinterpret_cast<uintptr_t>(table);
            fields[3] *= 2;
        } else {
            fields[3] = 0x4;
            fields[4] = reinterpret_cast<uintptr_t>(Scaleform_Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0x20));
        }
    }
    void* entry = Scaleform_Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0x100);
    reinterpret_cast<void**>(fields[4])[nb] = entry;
    ++fields[2];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_allocPage_PendingEndType

// @f4 0x1423769f0  Scaleform/render/render_containers.h:250
namespace ns_Scaleform_Render_ArrayPaged_allocPage_ScanChainType {
struct BlockPool;

void* Scaleform_Render_LinearHeap_Alloc(BlockPool* pool, size_t size);

struct BlockMap
{
    BlockPool* pool;
    uint64_t unk08;
    size_t blockCount;
    size_t capacity;
    void** blocks;

    void Scaleform_Render_ArrayPaged_allocPage_ScanChainType(size_t index);
};

// Stores a newly allocated block at the index, growing the block table first when it is full.
void BlockMap::Scaleform_Render_ArrayPaged_allocPage_ScanChainType(size_t nb)
{
    if (nb >= capacity)
    {
        if (blocks)
        {
            void** grown = static_cast<void**>(Scaleform_Render_LinearHeap_Alloc(pool, capacity * 16));
            memcpy(grown, blocks, blockCount * sizeof(void*));
            blocks = grown;
            capacity *= 2;
        }
        else
        {
            capacity = 8;
            blocks = static_cast<void**>(Scaleform_Render_LinearHeap_Alloc(pool, 0x40));
        }
    }
    blocks[nb] = Scaleform_Render_LinearHeap_Alloc(pool, 0x180);
    ++blockCount;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_allocPage_ScanChainType

// @f4 0x142376a90  Scaleform/render/render_containers.h:250
namespace ns_Scaleform_Render_ArrayPaged_allocPage_Tessellator_SrcVertexType {
// Allocates a new 0x80-byte block for slot a_index from the arena, first growing the block table (to 16 entries, then
// doubling, copying the existing pointers) when the index is past its capacity.

struct Arena;

void* Scaleform_Render_LinearHeap_Alloc(Arena* a_arena, uint64_t a_size);

struct BlockTable
{
	void Scaleform_Render_ArrayPaged_allocPage_Tessellator_SrcVertexType(uint64_t a_index);

	Arena* arena;       // 00
	uint64_t unk08;     // 08
	uint64_t count;     // 10
	uint64_t capacity;  // 18
	void** blocks;      // 20
};

void BlockTable::Scaleform_Render_ArrayPaged_allocPage_Tessellator_SrcVertexType(uint64_t nb)
{
	if (nb >= capacity) {
		if (blocks) {
			void** grown = static_cast<void**>(Scaleform_Render_LinearHeap_Alloc(arena, capacity * 2 * sizeof(void*)));
			memcpy(grown, blocks, count * sizeof(void*));
			blocks = grown;
			capacity *= 2;
		} else {
			capacity = 16;
			blocks = static_cast<void**>(Scaleform_Render_LinearHeap_Alloc(arena, 16 * sizeof(void*)));
		}
	}
	blocks[nb] = Scaleform_Render_LinearHeap_Alloc(arena, 0x80);
	++count;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_allocPage_Tessellator_SrcVertexType

// @f4 0x142376b30  Scaleform/render/render_containers.h:250
namespace ns_Scaleform_Render_ArrayPaged_allocPage_StarVertexType {
extern void* Scaleform_Render_LinearHeap_Alloc(void*, size_t);

// src: REASONED allocates or grows the arena-backed pointer table and installs the allocated block at the requested index.
void InsertArenaPointerTableBlockOfSize80(uintptr_t* fields, size_t nb) {
    if (nb >= fields[3]) {
        if (fields[4]) {
            void* table = Scaleform_Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 16 * fields[3]);
            memcpy(table, reinterpret_cast<const void*>(fields[4]), 8 * fields[2]);
            fields[4] = reinterpret_cast<uintptr_t>(table);
            fields[3] *= 2;
        } else {
            fields[3] = 0x10;
            fields[4] = reinterpret_cast<uintptr_t>(Scaleform_Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0x80));
        }
    }
    void* entry = Scaleform_Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0x80);
    reinterpret_cast<void**>(fields[4])[nb] = entry;
    ++fields[2];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_allocPage_StarVertexType

// @f4 0x142376bd0  Scaleform/render/render_containers.h:250
namespace ns_Scaleform_Render_ArrayPaged_allocPage_StrokerEdgeType {
void* Scaleform_Render_LinearHeap_Alloc(void* allocator, uint64_t size);

struct BlockArray {
    void* allocator;
    uint64_t pad08;
    uint64_t count;
    uint64_t capacity;
    void** blocks;

    void Scaleform_Render_ArrayPaged_allocPage_StrokerEdgeType(uint64_t index);
};

void BlockArray::Scaleform_Render_ArrayPaged_allocPage_StrokerEdgeType(uint64_t nb)
{
    if (nb >= capacity) {
        if (blocks) {
            void** newBlocks = (void**)Scaleform_Render_LinearHeap_Alloc(allocator, capacity * 16);
            memcpy(newBlocks, blocks, count * 8);
            blocks = newBlocks;
            capacity = capacity * 2;
        } else {
            capacity = 16;
            blocks = (void**)Scaleform_Render_LinearHeap_Alloc(allocator, 0x80);
        }
    }
    blocks[nb] = Scaleform_Render_LinearHeap_Alloc(allocator, 0x80);
    ++count;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_allocPage_StrokerEdgeType

// @f4 0x142376c70  Scaleform/render/render_containers.h:250
namespace ns_Scaleform_Render_ArrayPaged_Scaleform_Render_TessMesh_4_4_allocPage {
extern void* Scaleform_Render_LinearHeap_Alloc(void*, size_t);

// src: REASONED allocates or grows the arena-backed pointer table and installs the allocated block at the requested index.
void InsertArenaPointerTableBlockOfSize1C0(uintptr_t* fields, size_t nb) {
    if (nb >= fields[3]) {
        if (fields[4]) {
            void* table = Scaleform_Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 16 * fields[3]);
            memcpy(table, reinterpret_cast<const void*>(fields[4]), 8 * fields[2]);
            fields[4] = reinterpret_cast<uintptr_t>(table);
            fields[3] *= 2;
        } else {
            fields[3] = 0x4;
            fields[4] = reinterpret_cast<uintptr_t>(Scaleform_Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0x20));
        }
    }
    void* entry = Scaleform_Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0x1c0);
    reinterpret_cast<void**>(fields[4])[nb] = entry;
    ++fields[2];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_Scaleform_Render_TessMesh_4_4_allocPage

// @f4 0x142376d10  Scaleform/render/render_containers.h:250
namespace ns_Scaleform_Render_ArrayPaged_Scaleform_Render_TessVertex_4_16_allocPage {
extern void* Scaleform_Render_LinearHeap_Alloc(void*, size_t);

// src: REASONED allocates or grows the arena-backed pointer table and installs the allocated block at the requested index.
void InsertArenaPointerTableBlockOfSize140(uintptr_t* fields, size_t nb) {
    if (nb >= fields[3]) {
        if (fields[4]) {
            void* table = Scaleform_Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 16 * fields[3]);
            memcpy(table, reinterpret_cast<const void*>(fields[4]), 8 * fields[2]);
            fields[4] = reinterpret_cast<uintptr_t>(table);
            fields[3] *= 2;
        } else {
            fields[3] = 0x10;
            fields[4] = reinterpret_cast<uintptr_t>(Scaleform_Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0x80));
        }
    }
    void* entry = Scaleform_Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0x140);
    reinterpret_cast<void**>(fields[4])[nb] = entry;
    ++fields[2];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_Scaleform_Render_TessVertex_4_16_allocPage

// @f4 0x142376db0  Scaleform/render/render_containers.h:250
namespace ns_Scaleform_Render_ArrayPaged_allocPage_TmpEdgeAAType {
extern void* Scaleform_Render_LinearHeap_Alloc(void*, size_t);

// src: REASONED allocates or grows the arena-backed pointer table and installs the allocated block at the requested index.
void InsertArenaPointerTableBlockOfSizeC0(uintptr_t* fields, size_t nb) {
    if (nb >= fields[3]) {
        if (fields[4]) {
            void* table = Scaleform_Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 16 * fields[3]);
            memcpy(table, reinterpret_cast<const void*>(fields[4]), 8 * fields[2]);
            fields[4] = reinterpret_cast<uintptr_t>(table);
            fields[3] *= 2;
        } else {
            fields[3] = 0x4;
            fields[4] = reinterpret_cast<uintptr_t>(Scaleform_Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0x20));
        }
    }
    void* entry = Scaleform_Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0xc0);
    reinterpret_cast<void**>(fields[4])[nb] = entry;
    ++fields[2];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_allocPage_TmpEdgeAAType

// @f4 0x142376e50  Scaleform/render/Render_Tessellator.cpp:309
namespace ns_Scaleform_Render_Tessellator_buildEdgeList {
// src: PC_PDB_2019 0x142376e50
// Scaleform::Render::Tessellator::buildEdgeList(unsigned, unsigned, int,
// unsigned, unsigned), from Scaleform/Render/Render_Tessellator.cpp.

namespace Scaleform {
namespace Render {

typedef float    CoordType;
typedef int16_t  SInt16;
typedef uint16_t UInt16;
typedef size_t   UPInt;

class LinearHeap;

// Page-based array used by the tessellator. Pages are fixed-size blocks of
// 1 << PageSh elements; a page is allocated on first use.
template<class T, unsigned PageSh, unsigned PtrPoolInc>
class ArrayPaged
{
public:
    enum PageScale_e
    {
        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };

    typedef T ValueType;

    void PushBack(const T& val)
    {
        *dataPtr() = val;
        ++Size;
    }

    UPInt GetSize() const
    {
        return Size;
    }

    const T& operator [] (UPInt i) const
    {
        return Pages[i >> PageShift][i & PageMask];
    }

    T& operator [] (UPInt i)
    {
        return Pages[i >> PageShift][i & PageMask];
    }

private:
    void allocPage(UPInt nb);

    T* dataPtr()
    {
        UPInt nb = Size >> PageShift;
        if(nb >= NumPages)
        {
            allocPage(nb);
        }
        return Pages[nb] + (Size & PageMask);
    }

    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};

template<class T>
class ArrayUnsafe
{
private:
    LinearHeap* pHeap;
    size_t      Size;
    T*          Array;
};

// The tessellator's polymorphic base; only the vfptr slot matters for layout.
class TessBase
{
protected:
    void* vfptr;
};

class Tessellator : public TessBase
{
public:
    enum FillRuleType
    {
        FillNonZero,
        FillEvenOdd,
        FillStroker
    };

    struct SrcVertexType
    {
        CoordType x, y;
    };

private:
    struct PathType
    {
        unsigned start;
        unsigned end;
        unsigned leftStyle;
        unsigned rightStyle;
    };

    struct EdgeType
    {
        unsigned  lower;  // Edge lower point (global index)
        CoordType slope;  // Change in X for a unit Y increase
    };

    struct MonoChainType
    {
        unsigned    edge;       // Current edge index during monotonization
        unsigned    end;        // Ending edge in chain
        CoordType   ySort;      // Y coordinate to sort
        CoordType   xb;         // Scanbean bottom X during monotonization
        CoordType   xt;         // Scanbeam top X during monotonization

        SInt16      dir;        // Edge direction, +1=up, -1=down
        UInt16      flags;

        UInt16      leftStyle;  // Original left style
        UInt16      rightStyle; // Original right style
        UInt16      leftBelow;  // Left style below scan line
        UInt16      leftAbove;  // Left style above scan line
        UInt16      rightBelow; // Right style below scan line
        UInt16      rightAbove; // Right style above scan line

        unsigned    posIntr;    // Position in the ActiveChains table at
                                // the bottom of the slab, before perceiving
                                // the intersections
        unsigned    posScan;    // Position in the scan-beam
    };

    struct IntersectionType;
    struct ScanChainType;
    struct BaseLineType;
    struct PendingEndType;
    struct MonotoneType;
    struct MonoVertexType;
    struct TmpEdgeAAType;
    struct EdgeAAType;
    struct OuterEdgeType;
    struct StrokerEdgeType;
    struct InnerQuadType;
    struct StarVertexType;
    struct TriangleType;
    struct TessMesh;
    struct TessVertex;

    void buildEdgeList(unsigned start, unsigned numEdges, int step,
                       unsigned leftStyle, unsigned rightStyle);

    LinearHeap*                                 pHeap1;
    LinearHeap*                                 pHeap2;
    FillRuleType                                FillRule;
    CoordType                                   Epsilon;
    bool                                        HasEpsilon;
    bool                                        StrokerMode;
    bool                                        InvasiveMerge;
    bool                                        HasComplexFill;
    unsigned                                    VertexLimit;

    ArrayUnsafe<unsigned long>                  ComplexFlags;
    unsigned                                    MaxStyle;
    ArrayPaged<PathType, 4, 4>                  Paths;
    ArrayPaged<SrcVertexType, 4, 16>            SrcVertices;
    unsigned                                    LastVertex;
    ArrayPaged<EdgeType, 4, 16>                 Edges;
    ArrayPaged<MonoChainType, 4, 16>            MonoChains;
    ArrayUnsafe<MonoChainType*>                 MonoChainsSorted;
    ArrayPaged<unsigned, 4, 16>                 Scanbeams;

    ArrayPaged<MonoChainType*, 4, 8>            ActiveChains;
    ArrayPaged<MonoChainType*, 4, 8>            InteriorChains;
    ArrayPaged<unsigned, 4, 16>                 ValidChains;
    ArrayPaged<unsigned, 4, 16>                 InteriorOrder;
    ArrayPaged<IntersectionType, 4, 4>          Intersections;

    ArrayUnsafe<int>                            StyleCounts;

    CoordType                                   LastX;
    CoordType                                   MinX;
    CoordType                                   MinY;
    CoordType                                   MaxX;
    CoordType                                   MaxY;

    ArrayPaged<ScanChainType, 4, 8>             ChainsBelow;
    ArrayPaged<ScanChainType, 4, 8>             ChainsAbove;
    ArrayPaged<BaseLineType, 4, 4>              BaseLines;
    ArrayPaged<PendingEndType, 4, 4>            PendingEnds;

    ArrayPaged<MonotoneType, 4, 16>             Monotones;
    ArrayPaged<MonoVertexType, 4, 16>           MonoVertices;
    ArrayPaged<TessVertex, 4, 16>               MeshVertices;

    ArrayUnsafe<unsigned short>                 StyleMatrix;
    ArrayPaged<TessMesh, 4, 4>                  Meshes;
    ArrayPaged<TriangleType, 4, 16>             MeshTriangles;

    unsigned                                    MonoStyle;
    unsigned                                    MeshIdx;
    unsigned                                    FactorOneFlag;

    CoordType                                   EdgeAAWidth;
    bool                                        EdgeAAFlag;
    CoordType                                   IntersectionEpsilon;
    ArrayPaged<MonoVertexType*, 4, 8>           LeftChain;
    ArrayPaged<MonoVertexType*, 4, 8>           RightChain;
    ArrayPaged<TmpEdgeAAType, 3, 4>             TmpEdgeFan;
    ArrayUnsafe<EdgeAAType>                     EdgeFans;
    ArrayPaged<unsigned, 3, 4>                  StartFan;
    ArrayPaged<unsigned, 3, 4>                  EndFan;
    ArrayPaged<OuterEdgeType, 4, 16>            OuterEdges;
    ArrayPaged<StrokerEdgeType, 4, 16>          StrokerEdges;

    ArrayPaged<MonoVertexType*, 4, 2>           MonoStack;
    ArrayPaged<InnerQuadType, 4, 16>            InnerQuads;

    ArrayPaged<StarVertexType, 4, 16>           StarVertices;

    int                                         FakeVar;
};

void Tessellator::buildEdgeList(unsigned start, unsigned numEdges, int step,
                                unsigned leftStyle, unsigned rightStyle)
{
    EdgeType e;
    unsigned i;
    unsigned startEdgeIdx = (unsigned)Edges.GetSize();
    for(i = 0; i < numEdges; ++i)
    {
        e.lower = start;
        start  += step;
        const SrcVertexType& v1 = SrcVertices[e.lower];
        const SrcVertexType& v2 = SrcVertices[e.lower+step];
        e.slope = (v2.x - v1.x) / (v2.y - v1.y);
        Edges.PushBack(e);
    }
    MonoChainType mc;
    const SrcVertexType& v = SrcVertices[Edges[startEdgeIdx].lower];
    mc.edge        = startEdgeIdx;
    mc.end         = (unsigned)Edges.GetSize() - 1;
    mc.ySort       = v.y;
    mc.xb          = v.x;
    mc.xt          = Edges[startEdgeIdx].slope; // For initial sorting
    mc.dir         = (SInt16)step;
    mc.leftStyle   = (UInt16)leftStyle;
    mc.rightStyle  = (UInt16)rightStyle;
    mc.leftBelow   = 0;
    mc.leftAbove   = 0;
    mc.rightBelow  = 0;
    mc.rightAbove  = 0;
    mc.flags       = 0;
    mc.posScan     = 0;
    mc.posIntr     = ~0U;
    MonoChains.PushBack(mc);
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_Tessellator_buildEdgeList

// @f4 0x1423770d0  Scaleform/render/Render_Tessellator.cpp:147
namespace ns_Scaleform_Render_Tessellator_clearHeap1 {
// src: PC_PDB_2019 0x1423770d0
// Scaleform::Render::Tessellator::clearHeap1(), from
// Scaleform/Render/Render_Tessellator.cpp.

namespace Scaleform {
namespace Render {

// The linear heap the tessellator takes its pages from. Only Clear() is used
// here; the fields before pPagePool are kept so the layout is the real one.
struct PageType
{
    unsigned char* pStart;
    unsigned char* pEnd;
    unsigned char* pFree;
};

class LinearHeap
{
public:
    void Clear()
    {
        for (size_t i = 0; i < MaxPages; ++i)
        {
            pPagePool[i].pFree = pPagePool[i].pStart;
        }
        pLastPage = pPagePool;
    }

private:
    void*   pHeap;
    size_t  Granularity;
    PageType* pPagePool;
    PageType* pLastPage;
    size_t  MaxPages;
};

// Page-based array used by the tessellator; releasing it only drops the
// bookkeeping, because the pages live in the linear heap above.
template<class T, unsigned PageSh, unsigned PtrPoolInc>
class ArrayPaged
{
public:
    void ClearAndRelease()
    {
        Size = NumPages = MaxPages = 0;
        Pages = 0;
    }

private:
    LinearHeap* pHeap;
    size_t      Size;
    size_t      NumPages;
    size_t      MaxPages;
    T**         Pages;
};

// Unsafe array; its storage also lives in the linear heap.
template<class T>
class ArrayUnsafe
{
public:
    void ClearAndRelease()
    {
        Size = 0;
        Array = 0;
    }

private:
    LinearHeap* pHeap;
    size_t      Size;
    T*          Array;
};

// Jagged array of per-mesh triangle pages.
template<class T, unsigned PageSh, unsigned PtrPoolInc>
class ArrayJagged
{
public:
    void ClearAndRelease()
    {
        Arrays = 0;
        NumArrays = MaxArrays = 0;
    }

private:
    LinearHeap* pHeap;
    void*       Arrays;
    size_t      NumArrays;
    size_t      MaxArrays;
};

class TessBase
{
protected:
    void* vfptr;
};

class Tessellator : public TessBase
{
public:
    enum FillRuleType
    {
        FillNonZero,
        FillEvenOdd,
        FillStroker
    };

    struct PathType;
    struct SrcVertexType;
    struct EdgeType;
    struct MonoChainType;
    struct IntersectionType;
    struct ScanChainType;
    struct BaseLineType;
    struct PendingEndType;
    struct MonotoneType;
    struct MonoVertexType;
    struct TmpEdgeAAType;
    struct EdgeAAType;
    struct OuterEdgeType;
    struct StrokerEdgeType;
    struct InnerQuadType;
    struct StarVertexType;
    struct TriangleType;
    struct TessMesh;
    struct TessVertex;

private:
    void clearHeap1();

    LinearHeap*                                 pHeap1;
    LinearHeap*                                 pHeap2;
    FillRuleType                                FillRule;
    float                                       Epsilon;
    bool                                        HasEpsilon;
    bool                                        StrokerMode;
    bool                                        InvasiveMerge;
    bool                                        HasComplexFill;
    unsigned                                    VertexLimit;

    ArrayUnsafe<unsigned long>                  ComplexFlags;
    unsigned                                    MaxStyle;
    ArrayPaged<PathType, 4, 4>                  Paths;
    ArrayPaged<SrcVertexType, 4, 16>            SrcVertices;
    unsigned                                    LastVertex;
    ArrayPaged<EdgeType, 4, 16>                 Edges;
    ArrayPaged<MonoChainType, 4, 16>            MonoChains;
    ArrayUnsafe<MonoChainType*>                 MonoChainsSorted;
    ArrayPaged<unsigned, 4, 16>                 Scanbeams;

    ArrayPaged<MonoChainType*, 4, 8>            ActiveChains;
    ArrayPaged<MonoChainType*, 4, 8>            InteriorChains;
    ArrayPaged<unsigned, 4, 16>                 ValidChains;
    ArrayPaged<unsigned, 4, 16>                 InteriorOrder;
    ArrayPaged<IntersectionType, 4, 4>          Intersections;

    ArrayUnsafe<int>                            StyleCounts;

    float                                       LastX;
    float                                       MinX;
    float                                       MinY;
    float                                       MaxX;
    float                                       MaxY;

    ArrayPaged<ScanChainType, 4, 8>             ChainsBelow;
    ArrayPaged<ScanChainType, 4, 8>             ChainsAbove;
    ArrayPaged<BaseLineType, 4, 4>              BaseLines;
    ArrayPaged<PendingEndType, 4, 4>            PendingEnds;

    ArrayPaged<MonotoneType, 4, 16>             Monotones;
    ArrayPaged<MonoVertexType, 4, 16>           MonoVertices;
    ArrayPaged<TessVertex, 4, 16>               MeshVertices;

    ArrayUnsafe<unsigned short>                 StyleMatrix;
    ArrayPaged<TessMesh, 4, 4>                  Meshes;
    ArrayJagged<TriangleType, 4, 16>            MeshTriangles;

    unsigned                                    MonoStyle;
    unsigned                                    MeshIdx;
    unsigned                                    FactorOneFlag;

    float                                       EdgeAAWidth;
    bool                                        EdgeAAFlag;
    float                                       IntersectionEpsilon;
    ArrayPaged<MonoVertexType*, 4, 8>           LeftChain;
    ArrayPaged<MonoVertexType*, 4, 8>           RightChain;
    ArrayPaged<TmpEdgeAAType, 3, 4>             TmpEdgeFan;
    ArrayUnsafe<EdgeAAType>                     EdgeFans;
    ArrayPaged<unsigned, 3, 4>                  StartFan;
    ArrayPaged<unsigned, 3, 4>                  EndFan;
    ArrayPaged<OuterEdgeType, 4, 16>            OuterEdges;
    ArrayPaged<StrokerEdgeType, 4, 16>          StrokerEdges;

    ArrayPaged<MonoVertexType*, 4, 2>           MonoStack;
    ArrayPaged<InnerQuadType, 4, 16>            InnerQuads;

    ArrayPaged<StarVertexType, 4, 16>           StarVertices;

    int                                         FakeVar;
};

void Tessellator::clearHeap1()
{
    Paths.ClearAndRelease();
    SrcVertices.ClearAndRelease();
    Edges.ClearAndRelease();
    MonoChains.ClearAndRelease();
    MonoChainsSorted.ClearAndRelease();
    Scanbeams.ClearAndRelease();
    ActiveChains.ClearAndRelease();
    InteriorChains.ClearAndRelease();
    ValidChains.ClearAndRelease();
    InteriorOrder.ClearAndRelease();
    Intersections.ClearAndRelease();
    StyleCounts.ClearAndRelease();
    ChainsBelow.ClearAndRelease();
    ChainsAbove.ClearAndRelease();
    BaseLines.ClearAndRelease();
    PendingEnds.ClearAndRelease();
    MeshTriangles.ClearAndRelease();

    LeftChain.ClearAndRelease();
    RightChain.ClearAndRelease();
    EdgeFans.ClearAndRelease();
    StartFan.ClearAndRelease();
    TmpEdgeFan.ClearAndRelease();
    EndFan.ClearAndRelease();
    OuterEdges.ClearAndRelease();
    StrokerEdges.ClearAndRelease();
    MonoStack.ClearAndRelease();
    InnerQuads.ClearAndRelease();
    StarVertices.ClearAndRelease();
    pHeap1->Clear();
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_Tessellator_clearHeap1

// @f4 0x1423773e0  Scaleform/render/Render_Tessellator.cpp:231
namespace ns_Scaleform_Render_Tessellator_cmpActiveChains {
struct MonoChainType
{
    uint8_t unknown000[0xc];
    float unknown00c;
    float unknown010;
};

bool Scaleform_Render_Tessellator_cmpActiveChains(MonoChainType* a, MonoChainType* b)
{
    if (a->unknown00c != b->unknown00c)
        return b->unknown00c > a->unknown00c;
    return a->unknown010 < b->unknown010;
}
}   // namespace ns_Scaleform_Render_Tessellator_cmpActiveChains

// @f4 0x142377410  Scaleform/render/Render_Tessellator.cpp:247
namespace ns_Scaleform_Render_Tessellator_cmpEdgeAA {
struct TmpEdgeAAType
{
    uint8_t unk00[0x10];
    float unk10;
    uint32_t unk14;
};

extern "C" bool Scaleform_Render_Tessellator_cmpEdgeAA(TmpEdgeAAType* a, TmpEdgeAAType* b)
{
    if (a->unk10 == b->unk10)
    {
        return (a->unk14 < b->unk14);
    }

    return (b->unk10 > a->unk10);
}
}   // namespace ns_Scaleform_Render_Tessellator_cmpEdgeAA

// @f4 0x142377440  Scaleform/render/Render_Tessellator.cpp:239
// An object with a float key at +8.
struct FloatKey
{
	void* unk00;
	float m_key;  // 08

	bool Scaleform_Render_Tessellator_cmpIntersectionY(const FloatKey& a_other) const;
};

// True when the other object's key is greater than this one's.
bool FloatKey::Scaleform_Render_Tessellator_cmpIntersectionY(const FloatKey& a_other) const
{
	return a_other.m_key > m_key;
}

// @f4 0x142377450  Scaleform/render/Render_Tessellator.cpp:222
namespace ns_Scaleform_Render_Tessellator_cmpMonoChains {
// Item keyed by a 3D position stored at 0x08.
struct MonoChainType
{
    void* owner;
    float x;  // 0x08
    float y;  // 0x0c
    float z;  // 0x10
};

// Orders items by position: x, then y, then z.
bool Scaleform_Render_Tessellator_cmpMonoChains(const MonoChainType* a, const MonoChainType* b)
{
    if (a->x != b->x)
        return a->x < b->x;
    if (a->y != b->y)
        return a->y < b->y;
    return a->z < b->z;
}
}   // namespace ns_Scaleform_Render_Tessellator_cmpMonoChains

// @f4 0x142377490  Scaleform/render/Render_Tessellator.cpp:255
bool Scaleform_Render_Tessellator_cmpOuterEdges(uint64_t a, uint64_t b)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(a);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(b);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value2);
    if (value3 != value4) {
        return value3 < value4;
    }
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value2 + 0x8);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value1 + 0x8);
    return value6 < value5;
}

// @f4 0x1423774b0  Scaleform/render/Render_Tessellator.cpp:263
struct FormIdPair
{
    uint32_t first;
    uint32_t second;
};

bool Scaleform_Render_Tessellator_cmpStrokerEdges(const FormIdPair* a, const FormIdPair* b)
{
    uint32_t aFirst = a->first & 0x0FFFFFFF;
    uint32_t bFirst = b->first & 0x0FFFFFFF;

    if (aFirst != bFirst)
        return aFirst < bFirst;

    uint32_t aSecond = a->second & 0x0FFFFFFF;
    uint32_t bSecond = b->second & 0x0FFFFFFF;
    return aSecond < bSecond;
}

// @f4 0x1423774f0  Scaleform/render/Render_Tessellator.cpp:271
extern "C" {
    bool Scaleform_Render_Tessellator_cmpStrokerNode1(uint32_t* param_rcx, uint32_t param_rdx);
}

extern "C" bool Scaleform_Render_Tessellator_cmpStrokerNode1(uint32_t* e, uint32_t node) {
    uint32_t val_rcx = *e & 0x0FFFFFFF;
    uint32_t val_rdx = node & 0x0FFFFFFF;

    return val_rcx < val_rdx;
}

// @f4 0x142377510  Scaleform/render/Render_Tessellator.cpp:2346
namespace ns_Scaleform_Render_Tessellator_collectFanEdges_ArrayPaged {
// src: PC_PDB_2019 0x142377510

namespace Scaleform { namespace Render {

struct MonoVertexType {
    uint32_t unk00;
};

struct MeshVertex {
    uint8_t unk00[0x08];
    uint32_t EdgeStart; // +0x08
    uint8_t unk0c[0x06];
    uint16_t EdgeCount; // +0x12
};

struct EdgeAAType {
    MonoVertexType* pV1; // +0x00
    MonoVertexType* pV2; // +0x08
    uint16_t Style;      // +0x10
    uint16_t unk12;      // +0x12
    uint32_t unk14;      // +0x14
};

template <typename T, int PageShift = 4>
struct ArrayPaged {
    uint8_t unk00[0x08];
    uintptr_t Size;  // +0x08
    uint8_t unk10[0x10];
    T** Pages;       // +0x20

    T& operator[](uintptr_t i) const {
        return Pages[i >> PageShift][i & ((1 << PageShift) - 1)];
    }
};

template <typename T>
struct ArrayUnsafe {
    uint8_t unk00[0x10];
    T* Data; // +0x10
};

struct Tessellator {
    uint8_t unk00[0x318];
    ArrayPaged<MeshVertex, 4> MeshVertices; // +0x318
    uint8_t unk340[0xF0];
    ArrayUnsafe<EdgeAAType> EdgeFans;       // +0x430

    void collectFanEdges(const ArrayPaged<MonoVertexType*, 4>* chain,
                         const ArrayPaged<MonoVertexType*, 4>* oppos,
                         uint32_t style);
};

void Tessellator::collectFanEdges(const ArrayPaged<MonoVertexType*, 4>* chain,
                                  const ArrayPaged<MonoVertexType*, 4>* oppos,
                                  uint32_t style) {
    MonoVertexType* prev = oppos->Size ? (*oppos)[0] : (*chain)[chain->Size - 1];
    MonoVertexType* curr = (*chain)[0];
    if (chain->Size) {
        uint16_t oppStyle = static_cast<uint16_t>(style) ^ 0x8000;
        uintptr_t i = 1;
        do {
            MonoVertexType* next;
            if (i < chain->Size) {
                next = (*chain)[i];
            } else if (oppos->Size) {
                next = (*oppos)[oppos->Size - 1];
            } else {
                next = (*chain)[0];
            }
            MeshVertex& mv = MeshVertices[curr->unk00 & 0xfffffff];
            EdgeAAType* e = &EdgeFans.Data[mv.EdgeStart + mv.EdgeCount];
            e->pV1 = curr;
            e->pV2 = prev;
            e->unk12 = 0;
            e->Style = style;
            ++e;
            e->pV1 = curr;
            e->pV2 = next;
            e->unk12 = 0;
            e->Style = oppStyle;
            mv.EdgeCount += 2;
            prev = curr;
            curr = next;
            ++i;
        } while (i - 1 < chain->Size);
    }
}

}} // namespace Scaleform::Render
}   // namespace ns_Scaleform_Render_Tessellator_collectFanEdges_ArrayPaged

// @f4 0x142377680  Scaleform/render/Render_Tessellator.cpp:2449
namespace ns_Scaleform_Render_Tessellator_collectFanEdges_MonotoneType {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Tessellator.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142377680
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
}
namespace Scaleform { namespace Render {
typedef float CoordType;
}}
namespace Scaleform { namespace Render {
class LinearHeap
{
};
template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayPaged
{
public:
    enum PageScale_e
    {
        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };
    void Clear()
    {
        Size = 0;
    }
    void PushBack(const T& val)
    {
        *dataPtr() = val;
        ++Size;
    }
    UPInt GetSize() const
    {
        return Size;
    }
private:
    void allocPage(UPInt nb);
    T* dataPtr()
    {
        UPInt nb = Size >> PageShift;
        if(nb >= NumPages)
        {
            allocPage(nb);
        }
        return Pages[nb] + (Size & PageMask);
    }
    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};
template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayJagged
{
    struct ArrayType
    {
    };
private:
    LinearHeap* pHeap;
    ArrayType*  Arrays;
    UPInt       NumArrays;
    UPInt       MaxArrays;
};
template<class T> class ArrayUnsafe
{
private:
    LinearHeap* pHeap;
    UPInt       Size;
    T*          Array;
};
template<class T> class ArrayMatrix
{
private:
    LinearHeap* pHeap;
    UPInt       Size;
    T*          Array;
};
}}
namespace Scaleform { namespace Render {
struct TessMesh
{
};
struct TessVertex
{
};
class TessBase
{
public:
    virtual unsigned    GetVertices(TessMesh* mesh, TessVertex* vertices, unsigned num) const = 0;
};
}}
namespace Scaleform { namespace Render {
class Tessellator : public TessBase
{
public:
    enum FillRuleType
    {
        FillNonZero,
        FillEvenOdd,
        FillStroker
    };
    struct SrcVertexType
    {
    };
    struct MonoVertexType
    {
        unsigned        srcVer;
        MonoVertexType* next;
    };
    struct TriangleType
    {
    };
private:
    enum
    {
        LeftFlag    = 0x80000000U,
        VisitedFlag = 0x40000000U
    };
    static inline bool     isLeft(unsigned v)        { return (v & LeftFlag) != 0; }
    struct PathType
    {
    };
    struct EdgeType
    {
    };
    struct MonoChainType
    {
    };
    struct IntersectionType
    {
    };
    struct BaseLineType
    {
    };
    struct MonotoneType
    {
        MonoVertexType* start;
        union
        {
            struct
            {
                unsigned    lastIdx;
                unsigned    prevIdx1;
                unsigned    prevIdx2;
            } m;
            struct
            {
                unsigned    startTriangle;
                unsigned    numTriangles;
                unsigned    meshIdx;
            } t;
        }               d;
        unsigned        style;
    };
    struct ScanChainType
    {
    };
    struct PendingEndType
    {
    };
private:
    typedef ArrayPaged<SrcVertexType, 4, 16>   SrcVertexArray;
    typedef ArrayPaged<TessVertex, 4, 16>      MeshVertexArray;
    typedef ArrayPaged<MonoChainType*, 4, 8>   ChainPtrArray;
    typedef ArrayPaged<ScanChainType, 4, 8>    ScanChainArray;
    typedef ArrayPaged<PendingEndType, 4, 4>   PendingEndArray;
    typedef ArrayPaged<MonoVertexType*, 4, 8>  ChainVertexArray;
    typedef ArrayJagged<TriangleType, 4, 16>   TriangleArray;
    void collectFanEdges(const ChainVertexArray& chain,
                         const ChainVertexArray& oppos, unsigned style);
    void     collectFanEdges(MonotoneType* m);
    LinearHeap*                                 pHeap1;
    LinearHeap*                                 pHeap2;
    FillRuleType                                FillRule;
    CoordType                                   Epsilon;
    bool                                        HasEpsilon;
    ArrayUnsafe<UInt32>                         ComplexFlags;
    unsigned                                    MaxStyle;
    ArrayPaged<PathType, 4, 4>                  Paths;
    SrcVertexArray                              SrcVertices;
    unsigned                                    LastVertex;
    ArrayPaged<EdgeType, 4, 16>                 Edges;
    ArrayPaged<MonoChainType, 4, 16>            MonoChains;
    ArrayUnsafe<MonoChainType*>                 MonoChainsSorted;
    ArrayPaged<unsigned, 4, 16>                 Scanbeams;
    ChainPtrArray                               ActiveChains;
    ChainPtrArray                               InteriorChains;
    ArrayPaged<unsigned, 4, 16>                 ValidChains;
    ArrayPaged<unsigned, 4, 16>                 InteriorOrder;
    ArrayPaged<IntersectionType, 4, 4>          Intersections;
    ArrayUnsafe<int>                            StyleCounts;
    CoordType                                   LastX;
    CoordType                                   MinX;
    CoordType                                   MinY;
    CoordType                                   MaxX;
    CoordType                                   MaxY;
    ScanChainArray                              ChainsBelow;
    ScanChainArray                              ChainsAbove;
    ArrayPaged<BaseLineType, 4, 4>              BaseLines;
    PendingEndArray                             PendingEnds;
    ArrayPaged<MonotoneType, 4, 16>             Monotones;
    ArrayPaged<MonoVertexType, 4, 16>           MonoVertices;
    MeshVertexArray                             MeshVertices;
    ArrayMatrix<UInt16>                         StyleMatrix;
    ArrayPaged<TessMesh, 4, 4>                  Meshes;
    TriangleArray                               MeshTriangles;
    unsigned                                    MonoStyle;
    unsigned                                    MeshIdx;
    unsigned                                    FactorOneFlag;
    CoordType                                   EdgeAAWidth;
    bool                                        EdgeAAFlag;
    ChainVertexArray                            LeftChain;
    ChainVertexArray                            RightChain;
};
}}
namespace Scaleform { namespace Render {
void Tessellator::collectFanEdges(MonotoneType* m)
{
    LeftChain.Clear();
    RightChain.Clear();
    MonoVertexType* thisVer = m->start;
    while(thisVer)
    {
        if(isLeft(thisVer->srcVer))
        {
            LeftChain.PushBack(thisVer);
        }
        else
        {
            RightChain.PushBack(thisVer);
        }
        thisVer = thisVer->next;
    }
    if (LeftChain.GetSize())
    {
        collectFanEdges(LeftChain, RightChain, m->style | 0x8000U);
    }
    if (RightChain.GetSize())
    {
        collectFanEdges(RightChain, LeftChain, m->style);
    }
}
}}
}   // namespace ns_Scaleform_Render_Tessellator_collectFanEdges_MonotoneType

// @f4 0x142377780  Scaleform/render/Render_Tessellator.cpp:2485
namespace ns_Scaleform_Render_Tessellator_computeMiter {
namespace Scaleform {
namespace Render {

struct TessVertex
{
    float x;
    float y;
};

namespace Math2D {
template <class First, class Middle, class Last>
float TurnRatio(const First& first, const Middle& middle, const Last& last,
                float firstLength, float lastLength)
{
    const float ax = middle.x - first.x;
    const float ay = middle.y - first.y;
    const float bx = last.x - middle.x;
    const float by = last.y - middle.y;
    float ratio = (ax * bx + ay * by) / (firstLength * lastLength * 2);
    if (bx * ay > by * ax) {
        ratio = 1 - ratio;
    }
    return ratio - 0.5f;
}

inline float Distance(float ax, float ay, float bx, float by)
{
    const float dx = bx - ax;
    const float dy = by - ay;
    return sqrtf(dx * dx + dy * dy);
}

template <class A, class B>
inline float Distance(const A& a, const B& b)
{
    const float dx = b.x - a.x;
    const float dy = b.y - a.y;
    return sqrtf(dx * dx + dy * dy);
}

inline bool Intersection(float ax, float ay, float bx, float by,
                         float cx, float cy, float dx, float dy,
                         float* x, float* y, float epsilon)
{
    const float numerator = (ay - cy) * (dx - cx) - (ax - cx) * (dy - cy);
    const float denominator = (bx - ax) * (dy - cy) - (by - ay) * (dx - cx);
    if (fabsf(denominator) < epsilon) {
        return false;
    }
    const float t = numerator / denominator;
    *x = ax + t * (bx - ax);
    *y = ay + t * (by - ay);
    return true;
}
}

class Tessellator
{
    unsigned char precedingMembers[0x3ac];
    float EdgeAAWidth;
    bool EdgeAAFlag;
    float IntersectionEpsilon;

    bool computeMiter(const TessVertex& first, const TessVertex& middle, const TessVertex& last,
                      TessVertex* miter, TessVertex* bevel);
};

// src: PC_PDB_2019 0x142377780
bool Tessellator::computeMiter(const TessVertex& v1, const TessVertex& v2,
                              const TessVertex& v3, TessVertex* newVer1, TessVertex* newVer2)
{
    float x = v2.x;
    float y = v2.y;
    const float firstLength = Math2D::Distance(v1, v2);
    const float lastLength = Math2D::Distance(v2, v3);
    float turn = Math2D::TurnRatio(v1, v2, v3, firstLength, lastLength);
    const bool outside = turn < 0;
    const float epsilon = (firstLength + lastLength) * IntersectionEpsilon;
    const float firstOffsetX = EdgeAAWidth * (v2.y - v1.y) / firstLength;
    const float firstOffsetY = EdgeAAWidth * (v1.x - v2.x) / firstLength;
    const float lastOffsetX = EdgeAAWidth * (v3.y - v2.y) / lastLength;
    const float lastOffsetY = EdgeAAWidth * (v2.x - v3.x) / lastLength;
    bool split = false;

    turn = fabsf(turn);
    if (turn < 0.125f) {
        if (firstLength > lastLength) {
            x = v2.x + firstOffsetX;
            y = v2.y + firstOffsetY;
        } else {
            x = v2.x + lastOffsetX;
            y = v2.y + lastOffsetY;
        }
    } else {
        if (Math2D::Intersection(v1.x + firstOffsetX, v1.y + firstOffsetY,
                                 v2.x + firstOffsetX, v2.y + firstOffsetY,
                                 v2.x + lastOffsetX, v2.y + lastOffsetY,
                                 v3.x + lastOffsetX, v3.y + lastOffsetY,
                                 &x, &y, epsilon)) {
            const float distance = Math2D::Distance(v2.x, v2.y, x, y);
            float limit;
            if (outside) {
                limit = EdgeAAWidth * 4.0f;
            } else {
                limit = (firstLength < lastLength ? firstLength : lastLength) / turn;
            }
            if (distance > limit) {
                if (newVer2) {
                    const float extension = outside ? 2.0f : 0.0f;
                    x = v2.x + firstOffsetX - extension * firstOffsetY;
                    y = v2.y + firstOffsetY + extension * firstOffsetX;
                    newVer2->x = v2.x + lastOffsetX + extension * lastOffsetY;
                    newVer2->y = v2.y + lastOffsetY - extension * lastOffsetX;
                    split = true;
                } else {
                    limit /= distance;
                    x = v2.x + (x - v2.x) * limit;
                    y = v2.y + (y - v2.y) * limit;
                }
            }
        } else {
            x = v2.x;
            y = v2.y;
        }
    }
    newVer1->x = x;
    newVer1->y = y;
    return split;
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_Tessellator_computeMiter

// @f4 0x142377ba0  Scaleform/render/Render_Tessellator.cpp:1097
namespace ns_Scaleform_Render_Tessellator_connectPendingToLeft {
namespace Scaleform {
namespace Render {

class LinearHeap;

template <class T, unsigned PageShift, unsigned PtrPoolInc>
class ArrayPaged
{
public:
    typedef T ValueType;

    size_t GetSize() const { return Size; }
    T& operator[](size_t i) { return Pages[i >> PageShift][i & PageMask]; }
    const T& operator[](size_t i) const { return Pages[i >> PageShift][i & PageMask]; }
    T& Back() { return (*this)[Size - 1]; }

    void PopBack()
    {
        if (Size)
            --Size;
    }

    void CutAt(size_t size)
    {
        if (size < Size)
            Size = size;
    }

    void PushBack(const T& value)
    {
        size_t page = Size >> PageShift;
        if (page >= NumPages)
            allocPage(page);
        Pages[page][Size & PageMask] = value;
        ++Size;
    }

private:
    enum { PageMask = (1 << PageShift) - 1 };
    void allocPage(size_t page);

    LinearHeap* pHeap;
    size_t Size;
    size_t NumPages;
    size_t MaxPages;
    T** Pages;
};

template <class Chains>
class TessBaseLineIterator
{
public:
    typedef typename Chains::ValueType ChainType;

    template <class BaseLine>
    TessBaseLineIterator(const Chains& pending, const BaseLine* base, const ChainType* initial)
        : Pending(&pending), ChainIndex(base->firstChain), Remaining(base->numChains),
          RightVertex(base->vertexRight), Chain(initial), Vertex1(base->vertexLeft),
          Vertex2(pending[base->firstChain].vertex), Style(base->styleLeft), First(true)
    {
    }

    template <class GetStyle>
    bool Next(GetStyle getStyle)
    {
        First = false;
        if (!Remaining)
            return false;
        --Remaining;
        Vertex1 = Vertex2;
        Chain = &(*Pending)[ChainIndex++];
        Vertex2 = Remaining ? (*Pending)[ChainIndex].vertex : RightVertex;
        Style = getStyle(Chain);
        return true;
    }

private:
    const Chains* Pending;
    unsigned ChainIndex;
public:
    unsigned Remaining;

private:
    unsigned RightVertex;

public:
    const ChainType* Chain;
    unsigned Vertex1;
    unsigned Vertex2;
    unsigned Style;
    bool First;
};

template <class Pending>
unsigned pendingStyle(const Pending* pending)
{
    return pending->monotone ? pending->monotone->style : 0;
}

class Tessellator
{
    enum { LeftFlag = 0x80000000u };
    static const unsigned InvalidVertex = ~0u;

    struct BaseLineType
    {
        float y;
        unsigned styleLeft;
        unsigned vertexLeft;
        unsigned vertexRight;
        unsigned firstChain;
        unsigned numChains;
        unsigned leftAbove;
    };

    struct MonoVertexType
    {
        unsigned srcVer;
        unsigned aaVer;
        MonoVertexType* next;

        explicit MonoVertexType(unsigned vertex) : srcVer(vertex), aaVer(vertex), next(0) {}
    };

    struct MonotoneType
    {
        MonoVertexType* start;
        unsigned lastIdx;
        unsigned prevIdx1;
        unsigned prevIdx2;
        unsigned style;
        BaseLineType* lowerBase;
    };

    struct MonoChainType;
    struct ScanChainType
    {
        MonoChainType* chain;
        MonotoneType* monotone;
        unsigned vertex;
    };

    struct PendingEndType
    {
        unsigned vertex;
        MonotoneType* monotone;

        PendingEndType(unsigned vertex, MonotoneType* monotone) : vertex(vertex), monotone(monotone) {}
    };

    MonotoneType* startMonotone(unsigned style);

    __forceinline void growMonotone(MonotoneType* monotone, unsigned vertex)
    {
        MonoVertexType node(vertex);
        if (!monotone->start) {
            MonoVertices.PushBack(node);
            monotone->start = &MonoVertices.Back();
            monotone->prevIdx1 = monotone->prevIdx2 = InvalidVertex;
            monotone->lastIdx = static_cast<unsigned>(MonoVertices.GetSize() - 1);
        } else {
            MonoVertexType* last = &MonoVertices[monotone->lastIdx];
            if (last->srcVer != vertex) {
                MonoVertices.PushBack(node);
                last->next = &MonoVertices.Back();
                monotone->prevIdx2 = monotone->prevIdx1;
                monotone->prevIdx1 = monotone->lastIdx;
                monotone->lastIdx = static_cast<unsigned>(MonoVertices.GetSize() - 1);
            }
        }
    }

    __forceinline void growMonotone(MonotoneType* monotone, unsigned left, unsigned right)
    {
        if (left != InvalidVertex)
            growMonotone(monotone, left | LeftFlag);
        if (right != InvalidVertex)
            growMonotone(monotone, right & ~LeftFlag);
    }

    void connectPendingToLeft(ScanChainType* scan, unsigned vertex);

    unsigned char unknownBeforePending[0x278];
    ArrayPaged<BaseLineType, 4, 4> BaseLines;
    ArrayPaged<PendingEndType, 4, 4> PendingEnds;
    ArrayPaged<MonotoneType, 4, 16> Monotones;
    ArrayPaged<MonoVertexType, 4, 16> MonoVertices;
};

// src: PC_PDB_2019 0x142377ba0
void Tessellator::connectPendingToLeft(ScanChainType* scan, unsigned targetVertex)
{
    MonotoneType* monotone = scan->monotone;
    unsigned style = monotone->style;
    BaseLineType* base = monotone->lowerBase;
    monotone->lowerBase = 0;

    PendingEndType scanLeft(base->vertexLeft, scan->monotone);
    TessBaseLineIterator<ArrayPaged<PendingEndType, 4, 4> > it(PendingEnds, base, &scanLeft);
    do {
        PendingEndType* pending = const_cast<PendingEndType*>(it.Chain);
        if (it.Vertex1 != it.Vertex2) {
            if (it.First) {
                growMonotone(scan->monotone, it.Vertex2);
                growMonotone(scan->monotone, targetVertex, targetVertex);
            } else {
                if (it.Style != style || !pending->monotone) {
                    pending->monotone = startMonotone(style);
                    growMonotone(pending->monotone, it.Vertex1, it.Vertex2);
                }
                if (it.Remaining) {
                    growMonotone(pending->monotone, targetVertex, targetVertex);
                } else {
                    scan->monotone = pending->monotone;
                    growMonotone(scan->monotone, targetVertex | LeftFlag);
                }
            }
        }
    } while (it.Next(pendingStyle<PendingEndType>));

    if (base == &BaseLines.Back()) {
        PendingEnds.CutAt(base->firstChain);
        BaseLines.PopBack();
    }
}

}
}
}   // namespace ns_Scaleform_Render_Tessellator_connectPendingToLeft

// @f4 0x1423787b0  Scaleform/render/Render_Tessellator.cpp:1147
namespace ns_Scaleform_Render_Tessellator_connectPendingToRight {
namespace Scaleform {
namespace Render {

class LinearHeap;

template <class T, unsigned PageShift, unsigned PtrPoolInc>
class ArrayPaged
{
public:
    typedef T ValueType;

    size_t GetSize() const { return Size; }
    T& operator[](size_t i) { return Pages[i >> PageShift][i & PageMask]; }
    const T& operator[](size_t i) const { return Pages[i >> PageShift][i & PageMask]; }
    T& Back() { return (*this)[Size - 1]; }

    void PopBack()
    {
        if (Size)
            --Size;
    }

    void CutAt(size_t size)
    {
        if (size < Size)
            Size = size;
    }

    void PushBack(const T& value)
    {
        size_t page = Size >> PageShift;
        if (page >= NumPages)
            allocPage(page);
        Pages[page][Size & PageMask] = value;
        ++Size;
    }

private:
    enum { PageMask = (1 << PageShift) - 1 };
    void allocPage(size_t page);

    LinearHeap* pHeap;
    size_t Size;
    size_t NumPages;
    size_t MaxPages;
    T** Pages;
};

template <class Chains>
class TessBaseLineIterator
{
public:
    typedef typename Chains::ValueType ChainType;

    template <class BaseLine>
    TessBaseLineIterator(const Chains& chains, const BaseLine* base, const ChainType* initial, int style)
        : Pending(&chains), ChainIndex(base->firstChain), Remaining(base->numChains),
          RightVertex(base->vertexRight), Chain(initial), Vertex1(base->vertexLeft),
          Vertex2(chains[base->firstChain].vertex), Style(style), First(true)
    {}

    template <class GetStyle>
    bool Next(GetStyle getStyle)
    {
        First = false;
        if (!Remaining)
            return false;
        --Remaining;
        Vertex1 = Vertex2;
        Chain = &(*Pending)[ChainIndex++];
        Vertex2 = Remaining ? (*Pending)[ChainIndex].vertex : RightVertex;
        Style = getStyle(Chain);
        return true;
    }

    const Chains* Pending;
    unsigned ChainIndex;
    unsigned Remaining;
    unsigned RightVertex;
    const ChainType* Chain;
    unsigned Vertex1;
    unsigned Vertex2;
    int Style;
    bool First;
};

template <class Pending>
int pendingStyle(const Pending* pending)
{
    return pending->monotone ? pending->monotone->style : 0;
}

class Tessellator
{
    enum { LeftFlag = 0x80000000u };
    static const unsigned InvalidVertex = ~0u;

    struct BaseLineType
    {
        float y;
        unsigned styleLeft;
        unsigned vertexLeft;
        unsigned vertexRight;
        unsigned firstChain;
        unsigned numChains;
        unsigned upperVertex;
    };

    struct MonoVertexType
    {
        unsigned srcVer;
        unsigned aaVer;
        MonoVertexType* next;

        explicit MonoVertexType(unsigned vertex) : srcVer(vertex), aaVer(vertex), next(0) {}
    };

    struct MonotoneType
    {
        MonoVertexType* start;
        unsigned lastIdx;
        unsigned prevIdx1;
        unsigned prevIdx2;
        unsigned style;
        BaseLineType* lowerBase;
    };

    struct MonoChainType;
    struct ScanChainType
    {
        MonoChainType* chain;
        MonotoneType* monotone;
        unsigned vertex;
    };

    struct PendingEndType
    {
        unsigned vertex;
        MonotoneType* monotone;

        PendingEndType(unsigned v, MonotoneType* m) : vertex(v), monotone(m) {}
    };

    MonotoneType* startMonotone(unsigned style);

    void connectPendingToRight(ScanChainType* scan, unsigned vertex);

    unsigned char unknownBeforePending[0x278];
    ArrayPaged<BaseLineType, 4, 4> BaseLines;
    ArrayPaged<PendingEndType, 4, 4> PendingEnds;
    ArrayPaged<MonotoneType, 4, 16> Monotones;
    ArrayPaged<MonoVertexType, 4, 16> MonoVertices;
};

// src: PC_PDB_2019 0x1423787b0
void Tessellator::connectPendingToRight(ScanChainType* scan, unsigned targetVertex)
{
    MonotoneType* monotone = scan->monotone;
    BaseLineType* base = monotone->lowerBase;
    unsigned style = monotone->style;
    monotone->lowerBase = 0;

    PendingEndType scanLeft(base->vertexLeft, scan->monotone);
    TessBaseLineIterator<ArrayPaged<PendingEndType, 4, 4> > it(PendingEnds, base, &scanLeft, style);

    // Close the incoming monotone at the first pending endpoint and the new right vertex.
    {
        MonotoneType* segment = scan->monotone;
        unsigned vertexIndex = it.Vertex2;
        MonoVertexType newVertex(vertexIndex);
        if (!segment->start) {
            MonoVertices.PushBack(newVertex);
            segment->start = &MonoVertices.Back();
            segment->prevIdx1 = segment->prevIdx2 = InvalidVertex;
            segment->lastIdx = static_cast<unsigned>(MonoVertices.GetSize() - 1);
        } else {
            MonoVertexType* last = &MonoVertices[segment->lastIdx];
            if (last->srcVer != vertexIndex) {
                MonoVertices.PushBack(newVertex);
                last->next = &MonoVertices.Back();
                segment->prevIdx2 = segment->prevIdx1;
                segment->prevIdx1 = segment->lastIdx;
                segment->lastIdx = static_cast<unsigned>(MonoVertices.GetSize() - 1);
            }
        }
    }
    {
        MonotoneType* segment = scan->monotone;
        unsigned vertexIndex = targetVertex;
        MonoVertexType newVertex(vertexIndex);
        if (!segment->start) {
            MonoVertices.PushBack(newVertex);
            segment->start = &MonoVertices.Back();
            segment->prevIdx1 = segment->prevIdx2 = InvalidVertex;
            segment->lastIdx = static_cast<unsigned>(MonoVertices.GetSize() - 1);
        } else {
            MonoVertexType* last = &MonoVertices[segment->lastIdx];
            if (last->srcVer != vertexIndex) {
                MonoVertices.PushBack(newVertex);
                last->next = &MonoVertices.Back();
                segment->prevIdx2 = segment->prevIdx1;
                segment->prevIdx1 = segment->lastIdx;
                segment->lastIdx = static_cast<unsigned>(MonoVertices.GetSize() - 1);
            }
        }
    }

    while (it.Next(pendingStyle<PendingEndType>)) {
        PendingEndType* pending = const_cast<PendingEndType*>(it.Chain);
        if (it.Vertex1 != it.Vertex2) {
            // Seed a fresh monotone when this interval belongs to a different style.
            if (static_cast<unsigned>(it.Style) != style || !pending->monotone) {
                pending->monotone = startMonotone(style);
                MonotoneType* segment = pending->monotone;
                if (it.Vertex1 != InvalidVertex) {
                    unsigned vertexIndex = it.Vertex1 | LeftFlag;
                    MonoVertexType newVertex(vertexIndex);
                    if (!segment->start) {
                        MonoVertices.PushBack(newVertex);
                        segment->start = &MonoVertices.Back();
                        segment->prevIdx1 = segment->prevIdx2 = InvalidVertex;
                        segment->lastIdx = static_cast<unsigned>(MonoVertices.GetSize() - 1);
                    } else {
                        MonoVertexType* last = &MonoVertices[segment->lastIdx];
                        if (last->srcVer != vertexIndex) {
                            MonoVertices.PushBack(newVertex);
                            last->next = &MonoVertices.Back();
                            segment->prevIdx2 = segment->prevIdx1;
                            segment->prevIdx1 = segment->lastIdx;
                            segment->lastIdx = static_cast<unsigned>(MonoVertices.GetSize() - 1);
                        }
                    }
                }
                if (it.Vertex2 != InvalidVertex) {
                    unsigned vertexIndex = it.Vertex2 & ~LeftFlag;
                    MonoVertexType newVertex(vertexIndex);
                    if (!segment->start) {
                        MonoVertices.PushBack(newVertex);
                        segment->start = &MonoVertices.Back();
                        segment->prevIdx1 = segment->prevIdx2 = InvalidVertex;
                        segment->lastIdx = static_cast<unsigned>(MonoVertices.GetSize() - 1);
                    } else {
                        MonoVertexType* last = &MonoVertices[segment->lastIdx];
                        if (last->srcVer != vertexIndex) {
                            MonoVertices.PushBack(newVertex);
                            last->next = &MonoVertices.Back();
                            segment->prevIdx2 = segment->prevIdx1;
                            segment->prevIdx1 = segment->lastIdx;
                            segment->lastIdx = static_cast<unsigned>(MonoVertices.GetSize() - 1);
                        }
                    }
                }
            }
            {
                // The new vertex is both sides of each surviving interval.
                MonotoneType* segment = pending->monotone;
                if (targetVertex != InvalidVertex) {
                    unsigned vertexIndex = targetVertex | LeftFlag;
                    MonoVertexType newVertex(vertexIndex);
                    if (!segment->start) {
                        MonoVertices.PushBack(newVertex);
                        segment->start = &MonoVertices.Back();
                        segment->prevIdx1 = segment->prevIdx2 = InvalidVertex;
                        segment->lastIdx = static_cast<unsigned>(MonoVertices.GetSize() - 1);
                    } else {
                        MonoVertexType* last = &MonoVertices[segment->lastIdx];
                        if (last->srcVer != vertexIndex) {
                            MonoVertices.PushBack(newVertex);
                            last->next = &MonoVertices.Back();
                            segment->prevIdx2 = segment->prevIdx1;
                            segment->prevIdx1 = segment->lastIdx;
                            segment->lastIdx = static_cast<unsigned>(MonoVertices.GetSize() - 1);
                        }
                    }
                }
                if (targetVertex != InvalidVertex) {
                    unsigned vertexIndex = targetVertex & ~LeftFlag;
                    MonoVertexType newVertex(vertexIndex);
                    if (!segment->start) {
                        MonoVertices.PushBack(newVertex);
                        segment->start = &MonoVertices.Back();
                        segment->prevIdx1 = segment->prevIdx2 = InvalidVertex;
                        segment->lastIdx = static_cast<unsigned>(MonoVertices.GetSize() - 1);
                    } else {
                        MonoVertexType* last = &MonoVertices[segment->lastIdx];
                        if (last->srcVer != vertexIndex) {
                            MonoVertices.PushBack(newVertex);
                            last->next = &MonoVertices.Back();
                            segment->prevIdx2 = segment->prevIdx1;
                            segment->prevIdx1 = segment->lastIdx;
                            segment->lastIdx = static_cast<unsigned>(MonoVertices.GetSize() - 1);
                        }
                    }
                }
            }
        }
    }

    // The pending array is stack-like; only the newest baseline can release its tail.
    if (base == &BaseLines.Back()) {
        PendingEnds.CutAt(base->firstChain);
        BaseLines.PopBack();
    }
}

}
}
}   // namespace ns_Scaleform_Render_Tessellator_connectPendingToRight

// @f4 0x1423790b0  Scaleform/render/Render_Tessellator.cpp:1418
namespace ns_Scaleform_Render_Tessellator_connectStarting {
namespace Scaleform {
namespace Render {

class LinearHeap;

template <class T, unsigned PageShift, unsigned PagePool>
class ArrayPaged {
public:
    size_t GetSize() const { return Size; }

    T& operator[](size_t index) const {
        return Pages[index >> PageShift][index & ((size_t(1) << PageShift) - 1)];
    }

    T& Back() const { return (*this)[Size - 1]; }

    void PushBack(const T& value) {
        const size_t page = Size >> PageShift;
        if (page >= NumPages)
            allocPage(page);
        T* pageData = Pages[page];
        const size_t slot = Size & ((size_t(1) << PageShift) - 1);
        pageData[slot] = value;
        ++Size;
    }

private:
    void allocPage(size_t page);

    LinearHeap* Heap;
    size_t Size;
    size_t NumPages;
    size_t MaxPages;
    T** Pages;
};

struct TessVertex {
    float X;
    float Y;
    unsigned char MeshData[12];
};

class Tessellator {
    struct MonoVertexType {
        explicit MonoVertexType(unsigned vertex) : Vertex(vertex), AAVertex(vertex), Next(0) {}

        unsigned Vertex;
        unsigned AAVertex;
        MonoVertexType* Next;
    };

    struct BaseLineType {
        float Y;
        unsigned StyleLeft;
        unsigned VertexLeft;
        unsigned VertexRight;
        unsigned FirstChain;
        unsigned NumChains;
        unsigned LeftChain;
    };

    struct MonotoneType {
        MonoVertexType* Start;
        unsigned LastIdx;
        unsigned PrevIdx;
        unsigned PrevPrevIdx;
        unsigned Style;
        BaseLineType* PendingBase;
    };

    struct MonoChainType;

    struct ScanChainType {
        MonoChainType* Chain;
        MonotoneType* Monotone;
        unsigned Vertex;
    };

    unsigned lastMonoVertex(const MonotoneType* mono) const {
        return mono->LastIdx == ~0u ? ~0u : MonoVertices[mono->LastIdx].Vertex;
    }

    void removeLastMonoVertex(MonotoneType* mono);
    void connectStarting(ScanChainType* chain, BaseLineType* base);
    void connectStartingToPending(ScanChainType* chain, BaseLineType* base);
    void connectStartingToLeft(ScanChainType* chain, BaseLineType* base, unsigned vertex);
    void connectStartingToRight(ScanChainType* chain, BaseLineType* base, unsigned vertex);

    __forceinline void growMonotone(MonotoneType* mono, unsigned vertex) {
        const MonoVertexType node(vertex);
        if (!mono->Start) {
            MonoVertices.PushBack(node);
            mono->Start = &MonoVertices.Back();
            mono->PrevIdx = mono->PrevPrevIdx = ~0u;
            mono->LastIdx = static_cast<unsigned>(MonoVertices.GetSize()) - 1;
        } else {
            MonoVertexType& last = MonoVertices[mono->LastIdx];
            if (last.Vertex != vertex) {
                MonoVertices.PushBack(node);
                last.Next = &MonoVertices.Back();
                mono->PrevPrevIdx = mono->PrevIdx;
                mono->PrevIdx = mono->LastIdx;
                mono->LastIdx = static_cast<unsigned>(MonoVertices.GetSize()) - 1;
            }
        }
    }

    unsigned char OtherTessellationState[0x2f0];
    ArrayPaged<MonoVertexType, 4, 16> MonoVertices;
    ArrayPaged<TessVertex, 4, 16> Vertices;
};

// src: PC_PDB_2019 0x1423790b0
void Tessellator::connectStarting(ScanChainType* scan, BaseLineType* upperBase) {
    const unsigned invalidVertex = ~0u;
    const unsigned vertexMask = 0x0fffffffu;
    const unsigned leftFlag = 0x80000000u;

    if (scan && scan->Monotone) {
        unsigned vertex = lastMonoVertex(scan->Monotone);
        upperBase->VertexLeft = upperBase->VertexRight = invalidVertex;
        for (unsigned count = 0; count < 2; ++count) {
            if (vertex == invalidVertex || upperBase->Y > Vertices[vertex & vertexMask].Y)
                break;
            if (vertex & leftFlag)
                upperBase->VertexLeft = vertex & vertexMask;
            else
                upperBase->VertexRight = vertex;
            removeLastMonoVertex(scan->Monotone);
            vertex = lastMonoVertex(scan->Monotone);
        }

        if (scan->Monotone->PendingBase)
            return connectStartingToPending(scan, upperBase);

        if (vertex == invalidVertex) {
            if (upperBase->VertexRight != invalidVertex) {
                vertex = upperBase->VertexRight;
                upperBase->VertexRight = invalidVertex;
                growMonotone(scan->Monotone, vertex);
            } else if (upperBase->VertexLeft != invalidVertex) {
                vertex = upperBase->VertexLeft;
                upperBase->VertexLeft = invalidVertex;
                growMonotone(scan->Monotone, vertex);
            }
        }

        if (vertex & leftFlag)
            connectStartingToLeft(scan, upperBase, vertex & vertexMask);
        else
            connectStartingToRight(scan, upperBase, vertex);
    }
    upperBase->NumChains = 0;
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_Tessellator_connectStarting

// @f4 0x142379390  Scaleform/render/Render_Tessellator.cpp:1183
namespace ns_Scaleform_Render_Tessellator_connectStartingToLeft {
namespace Scaleform {
namespace Render {

class LinearHeap;

template <class T, unsigned PageShift, unsigned InitialPages>
class ArrayPaged {
public:
    typedef T ValueType;

    T& operator[](size_t index) {
        return Pages[index >> PageShift][index & ((size_t(1) << PageShift) - 1)];
    }

    size_t GetSize() const { return Size; }

    T& Back() { return (*this)[Size - 1]; }

    void PushBack(const T& value) {
        *dataPtr() = value;
        ++Size;
    }

private:
    T* dataPtr() {
        size_t page = Size >> PageShift;
        if (page >= NumPages)
            allocPage(page);
        return Pages[page] + (Size & ((size_t(1) << PageShift) - 1));
    }
    void allocPage(size_t page);

    LinearHeap* Heap;
    size_t Size;
    size_t NumPages;
    size_t MaxPages;
    T** Pages;
};

template <class Array>
struct TessBaseLineIterator {
    typedef typename Array::ValueType ChainType;

    template <class BaseLine>
    TessBaseLineIterator(Array& chains, BaseLine* base, ChainType* left)
        : Chains(chains), FirstChain(base->firstChain), NumChains(base->numChains), LastVertex(base->vertexRight),
          Chain(left), LeftVertex(base->vertexLeft), RightVertex(chains[base->firstChain].vertex),
          Style(base->styleLeft), First(true)
    {}

    bool IsFirst() const { return First; }
    bool IsLast() const { return NumChains == 0; }

    template <class GetStyle>
    bool Next(GetStyle getStyle)
    {
        First = false;
        if (NumChains) {
            --NumChains;
            LeftVertex = RightVertex;
            Chain = &Chains[FirstChain++];
            RightVertex = NumChains ? Chains[FirstChain].vertex : LastVertex;
            Style = getStyle(Chain);
            return true;
        }
        return false;
    }

    Array& Chains;
    unsigned FirstChain;
    unsigned NumChains;
    unsigned LastVertex;
    ChainType* Chain;
    unsigned LeftVertex;
    unsigned RightVertex;
    unsigned Style;
    bool First;
};

class Tessellator {
    static const unsigned InvalidVertex = ~0u;
    static const unsigned LeftVertexFlag = 0x80000000u;

    struct MonoVertexType {
        unsigned ver;
        unsigned aaVer;
        MonoVertexType* next;
    };

    struct BaseLineType {
        float y;
        unsigned styleLeft;
        unsigned vertexLeft;
        unsigned vertexRight;
        unsigned firstChain;
        unsigned numChains;
        unsigned leftAbove;
    };

    struct MonotoneType {
        MonoVertexType* start;
        unsigned lastIdx;
        unsigned prevIdx1;
        unsigned prevIdx2;
        unsigned style;
        BaseLineType* lowerBase;
    };

    struct MonoChainType {
        unsigned edge;
        unsigned end;
        float ySort;
        float xb;
        float xt;
        int16_t dir;
        uint16_t flags;
        uint16_t leftStyle;
        uint16_t rightStyle;
        uint16_t leftBelow;
        uint16_t leftAbove;
        uint16_t rightBelow;
        uint16_t rightAbove;
        unsigned posIntr;
        unsigned posScan;
    };

    struct ScanChainType {
        MonoChainType* chain;
        MonotoneType* monotone;
        unsigned vertex;
    };

    static int getStyleRight(const ScanChainType* chain) { return chain->chain->rightAbove; }

    void resetMonotone(MonotoneType* monotone, unsigned style)
    {
        monotone->start = 0;
        monotone->lastIdx = InvalidVertex;
        monotone->prevIdx1 = InvalidVertex;
        monotone->prevIdx2 = InvalidVertex;
        monotone->style = style;
        monotone->lowerBase = 0;
    }

    __forceinline void growMonotone(MonotoneType* monotone, unsigned vertex)
    {
        MonoVertexType node;
        node.next = 0;
        node.ver = vertex;
        node.aaVer = vertex;
        if (!monotone->start) {
            MonoVertices.PushBack(node);
            monotone->start = &MonoVertices.Back();
            monotone->prevIdx2 = InvalidVertex;
            monotone->prevIdx1 = InvalidVertex;
            monotone->lastIdx = static_cast<unsigned>(MonoVertices.GetSize()) - 1;
        } else {
            MonoVertexType& last = MonoVertices[monotone->lastIdx];
            if (last.ver != vertex) {
                MonoVertices.PushBack(node);
                last.next = &MonoVertices.Back();
                monotone->prevIdx2 = monotone->prevIdx1;
                monotone->prevIdx1 = monotone->lastIdx;
                monotone->lastIdx = static_cast<unsigned>(MonoVertices.GetSize()) - 1;
            }
        }
    }

    __forceinline void growMonotone(MonotoneType* monotone, unsigned left, unsigned right) {
        if (left != InvalidVertex)
            growMonotone(monotone, left | LeftVertexFlag);
        if (right != InvalidVertex)
            growMonotone(monotone, right & ~LeftVertexFlag);
    }

    MonotoneType* startMonotone(unsigned style);
    void replaceMonotone(ScanChainType* scan, unsigned style);
    void connectStartingToLeft(ScanChainType* scan, BaseLineType* upperBase, unsigned targetVertex);

    unsigned char sweepState[0x250];
    ArrayPaged<ScanChainType, 4, 8> ChainsAbove;
    unsigned char pendingState[0x78];
    ArrayPaged<MonoVertexType, 4, 16> MonoVertices;
};

// src: PC_PDB_2019 0x142379390
void Tessellator::connectStartingToLeft(ScanChainType* scan, BaseLineType* upperBase, unsigned targetVertex)
{
    ScanChainType* leftAbove = upperBase->leftAbove == InvalidVertex ? scan : &ChainsAbove[upperBase->leftAbove];
    TessBaseLineIterator<ArrayPaged<ScanChainType, 4, 8>> it(ChainsAbove, upperBase, scan);

    unsigned styleBelow = scan->monotone->style;
    MonotoneType* monotone = startMonotone(0);
    *monotone = *scan->monotone;
    resetMonotone(scan->monotone, styleBelow);

    do {
        if (!it.IsLast()) {
            if (it.LeftVertex != it.RightVertex) {
                replaceMonotone(it.Chain, styleBelow);
                growMonotone(it.Chain->monotone, targetVertex, targetVertex);
                growMonotone(it.Chain->monotone, it.LeftVertex, it.RightVertex);
            }
        } else {
            it.Chain->monotone = monotone;
            growMonotone(it.Chain->monotone, it.LeftVertex, it.RightVertex);
        }

        if (it.Style != styleBelow || it.Chain->monotone == 0) {
            if (!it.Style) {
                it.Chain->monotone = 0;
            } else {
                if (it.IsFirst())
                    it.Chain = leftAbove;
                replaceMonotone(it.Chain, it.Style);
                growMonotone(it.Chain->monotone, it.LeftVertex, it.RightVertex);
            }
        }
    } while (it.Next(getStyleRight));
    upperBase->numChains = 0;
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_Tessellator_connectStartingToLeft

// @f4 0x142379f70  Scaleform/render/Render_Tessellator.cpp:1282
namespace ns_Scaleform_Render_Tessellator_connectStartingToPending {
namespace Scaleform {
namespace Render {

class LinearHeap;

template <class T, unsigned PageShift, unsigned PtrPoolInc>
class ArrayPaged
{
public:
    typedef T ValueType;

    size_t GetSize() const { return Size; }
    T& operator[](size_t index) { return Pages[index >> PageShift][index & PageMask]; }
    T& Back() { return (*this)[Size - 1]; }

    void PushBack(const T& value)
    {
        size_t page = Size >> PageShift;
        if (page >= NumPages)
            allocPage(page);
        Pages[page][Size & PageMask] = value;
        ++Size;
    }

    void CutAt(size_t size)
    {
        if (size < Size)
            Size = size;
    }

    void PopBack()
    {
        if (Size)
            --Size;
    }

private:
    enum { PageMask = (1 << PageShift) - 1 };
    void allocPage(size_t page);

    LinearHeap* pHeap;
    size_t Size;
    size_t NumPages;
    size_t MaxPages;
    T** Pages;
};

template <class Chains>
class TessBaseLineIterator
{
public:
    typedef typename Chains::ValueType ChainType;

    template <class BaseLine>
    TessBaseLineIterator(Chains& chains, const BaseLine* base, ChainType* initial)
        : Array(&chains), ChainIndex(base->firstChain), NumChains(base->numChains),
          EndVertex(base->vertexRight), Chain(initial), Vertex1(base->vertexLeft),
          Vertex2(chains[base->firstChain].vertex), Style(base->styleLeft)
    {
    }

    template <class GetStyle>
    bool Next(GetStyle getStyle)
    {
        if (NumChains) {
            --NumChains;
            Vertex1 = Vertex2;
            Chain = &(*Array)[ChainIndex++];
            if (NumChains)
                Vertex2 = (*Array)[ChainIndex].vertex;
            else
                Vertex2 = EndVertex;
            Style = getStyle(Chain);
            return true;
        }
        return false;
    }

    Chains* Array;
    unsigned ChainIndex;
    unsigned NumChains;
    unsigned EndVertex;
    ChainType* Chain;
    unsigned Vertex1;
    unsigned Vertex2;
    int Style;
};

class Tessellator
{
    enum { LeftFlag = 0x80000000u };
    static const unsigned InvalidVertex = ~0u;

    struct BaseLineType
    {
        float y;
        unsigned styleLeft;
        unsigned vertexLeft;
        unsigned vertexRight;
        unsigned firstChain;
        unsigned numChains;
        unsigned leftAbove;
    };

    struct MonoVertexType
    {
        unsigned srcVer;
        unsigned aaVer;
        MonoVertexType* next;

        explicit MonoVertexType(unsigned vertex) : srcVer(vertex), aaVer(vertex), next(0) {}
    };

    struct MonotoneType
    {
        MonoVertexType* start;
        unsigned lastIdx;
        unsigned prevIdx1;
        unsigned prevIdx2;
        unsigned style;
        BaseLineType* lowerBase;

        void Reset(unsigned newStyle)
        {
            start = 0;
            lastIdx = InvalidVertex;
            prevIdx1 = InvalidVertex;
            prevIdx2 = InvalidVertex;
            style = newStyle;
            lowerBase = 0;
        }
    };

    struct MonoChainType
    {
        unsigned edge;
        unsigned end;
        float ySort;
        float xb;
        float xt;
        int16_t dir;
        uint16_t flags;
        uint16_t leftStyle;
        uint16_t rightStyle;
        uint16_t leftBelow;
        uint16_t leftAbove;
        uint16_t rightBelow;
        uint16_t rightAbove;
        unsigned posIntr;
        unsigned posScan;
    };

    struct ScanChainType
    {
        MonoChainType* chain;
        MonotoneType* monotone;
        unsigned vertex;
    };

    struct PendingEndType
    {
        unsigned vertex;
        MonotoneType* monotone;
    };

    typedef ArrayPaged<ScanChainType, 4, 8> ScanChainArray;
    typedef ArrayPaged<PendingEndType, 4, 4> PendingEndArray;

    static int getStyleRight(const ScanChainType* chain) { return chain->chain->rightAbove; }
    static int getPendingStyle(const PendingEndType* end) { return end->monotone ? end->monotone->style : 0; }

    MonotoneType* startMonotone(unsigned style);
    void replaceMonotone(ScanChainType* chain, unsigned style);
    void replaceMonotone(PendingEndType* end, unsigned style);

    __forceinline void growMonotone(MonotoneType* monotone, unsigned vertex)
    {
        MonoVertexType node(vertex);
        if (!monotone->start) {
            MonoVertices.PushBack(node);
            monotone->start = &MonoVertices.Back();
            monotone->prevIdx1 = InvalidVertex;
            monotone->prevIdx2 = InvalidVertex;
            monotone->lastIdx = static_cast<unsigned>(MonoVertices.GetSize() - 1);
            return;
        }
        MonoVertexType* last = &MonoVertices[monotone->lastIdx];
        if (last->srcVer != node.srcVer) {
            MonoVertices.PushBack(node);
            last->next = &MonoVertices.Back();
            monotone->prevIdx2 = monotone->prevIdx1;
            monotone->prevIdx1 = monotone->lastIdx;
            monotone->lastIdx = static_cast<unsigned>(MonoVertices.GetSize() - 1);
        }
    }

    __forceinline void growMonotone(MonotoneType* monotone, unsigned left, unsigned right)
    {
        if (left != InvalidVertex)
            growMonotone(monotone, left | LeftFlag);
        if (right != InvalidVertex)
            growMonotone(monotone, right & ~LeftFlag);
    }

    void connectStartingToPending(ScanChainType* chain, BaseLineType* upperBase);

    // Earlier sweep members do not participate in baseline connections.
    unsigned char sweepState[0x250];
    ScanChainArray ChainsAbove;
    ArrayPaged<BaseLineType, 4, 4> BaseLines;
    PendingEndArray PendingEnds;
    ArrayPaged<MonotoneType, 4, 16> Monotones;
    ArrayPaged<MonoVertexType, 4, 16> MonoVertices;
};

// src: PC_PDB_2019 0x142380ff0
void Tessellator::replaceMonotone(PendingEndType* end, unsigned style)
{
    if (style) {
        if (!end->monotone) {
            end->monotone = startMonotone(style);
            return;
        }
        if (end->monotone->style == style || !end->monotone->start) {
            end->monotone->style = style;
            return;
        }
        MonotoneType* copy = startMonotone(style);
        *copy = *end->monotone;
        end->monotone->Reset(style);
    }
}

// src: PC_PDB_2019 0x142379f70
void Tessellator::connectStartingToPending(ScanChainType* scan, BaseLineType* upperBase)
{
    BaseLineType* lowerBase = scan->monotone->lowerBase;
    unsigned style = scan->monotone->style;
    scan->monotone->lowerBase = 0;

    PendingEndType scanLeft;
    scanLeft.vertex = lowerBase->vertexLeft;
    scanLeft.monotone = scan->monotone;
    TessBaseLineIterator<PendingEndArray> pending(PendingEnds, lowerBase, &scanLeft);
    TessBaseLineIterator<ScanChainArray> starting(ChainsAbove, upperBase, scan);
    // Keep the last pending segment for the tail when there are more starting chains.
    unsigned pendingLimit = pending.NumChains < starting.NumChains;

    for (;;) {
        if (!(pending.Vertex1 == pending.Vertex2 &&
              (starting.Vertex1 == InvalidVertex || starting.Vertex2 == InvalidVertex)) &&
            !(starting.Vertex1 == starting.Vertex2 &&
              (pending.Vertex1 == InvalidVertex || pending.Vertex2 == InvalidVertex)) &&
            (pending.Vertex1 != pending.Vertex2 || starting.Vertex1 != starting.Vertex2)) {
            if (static_cast<unsigned>(pending.Style) != style) {
                replaceMonotone(pending.Chain, style);
                growMonotone(pending.Chain->monotone, pending.Vertex1, pending.Vertex2);
            }
            growMonotone(pending.Chain->monotone, starting.Vertex1, starting.Vertex2);
            starting.Chain->monotone = pending.Chain->monotone;
        }

        if (static_cast<unsigned>(starting.Style) != style || !starting.Chain->monotone) {
            if (!starting.Style) {
                starting.Chain->monotone = 0;
            } else {
                replaceMonotone(starting.Chain, starting.Style);
                growMonotone(starting.Chain->monotone, starting.Vertex1, starting.Vertex2);
            }
        }

        if (pending.NumChains == pendingLimit)
            break;
        pending.Next(getPendingStyle);
        starting.Next(getStyleRight);
    }

    // Fan the remaining starting segments out from the last valid pending endpoint.
    unsigned vertex = pending.Vertex2 != InvalidVertex ? pending.Vertex2 : pending.Vertex1;
    if (starting.NumChains && vertex != InvalidVertex) {
        MonotoneType* saved = 0;
        pending.Next(getPendingStyle);
        starting.Next(getStyleRight);

        if (pending.Chain->monotone && pending.Chain->monotone->style == style) {
            saved = startMonotone(style);
            *saved = *pending.Chain->monotone;
            pending.Chain->monotone->Reset(style);
        }

        do {
            if (!starting.NumChains) {
                starting.Chain->monotone = saved;
                if (!saved) {
                    starting.Chain->monotone = startMonotone(style);
                    growMonotone(starting.Chain->monotone, pending.Vertex1, pending.Vertex2);
                }
                growMonotone(starting.Chain->monotone, starting.Vertex1, starting.Vertex2);
            } else if (starting.Vertex1 != starting.Vertex2) {
                replaceMonotone(starting.Chain, style);
                growMonotone(starting.Chain->monotone, vertex, vertex);
                growMonotone(starting.Chain->monotone, starting.Vertex1, starting.Vertex2);
            }

            if (static_cast<unsigned>(starting.Style) != style || !starting.Chain->monotone) {
                if (!starting.Style) {
                    starting.Chain->monotone = 0;
                } else {
                    replaceMonotone(starting.Chain, starting.Style);
                    growMonotone(starting.Chain->monotone, starting.Vertex1, starting.Vertex2);
                }
            }
        } while (starting.Next(getStyleRight));
    }

    if (lowerBase == &BaseLines.Back()) {
        PendingEnds.CutAt(lowerBase->firstChain);
        BaseLines.PopBack();
    }
    upperBase->numChains = 0;
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_Tessellator_connectStartingToPending

// @f4 0x14237b850  Scaleform/render/Render_Tessellator.cpp:1235
namespace ns_Scaleform_Render_Tessellator_connectStartingToRight {
namespace Scaleform {
namespace Render {

class LinearHeap;

template <class T, unsigned PageShift, unsigned InitialPages>
class ArrayPaged {
public:
    typedef T ValueType;

    T& operator[](size_t index) {
        return Pages[index >> PageShift][index & ((size_t(1) << PageShift) - 1)];
    }

    size_t GetSize() const { return Size; }

    T& Back() { return (*this)[Size - 1]; }

    void PushBack(const T& value) {
        size_t page = Size >> PageShift;
        if (page >= NumPages)
            allocPage(page);
        Pages[page][Size & ((size_t(1) << PageShift) - 1)] = value;
        ++Size;
    }

private:
    void allocPage(size_t page);

    LinearHeap* Heap;
    size_t Size;
    size_t NumPages;
    size_t MaxPages;
    T** Pages;
};

template <class Array>
struct TessBaseLineIterator {
    typedef typename Array::ValueType ChainType;

    template <class GetStyle>
    bool Next(GetStyle getStyle)
    {
        First = false;
        if (!NumChains)
            return false;
        --NumChains;
        LeftVertex = RightVertex;
        Chain = &Chains[FirstChain++];
        RightVertex = NumChains ? Chains[FirstChain].vertex : LastVertex;
        Style = getStyle(Chain);
        return true;
    }

    Array& Chains;
    unsigned FirstChain;
    unsigned NumChains;
    unsigned LastVertex;
    ChainType* Chain;
    unsigned LeftVertex;
    unsigned RightVertex;
    unsigned Style;
    bool First;
};

class Tessellator {
    struct MonoVertexType {
        unsigned ver;
        unsigned aaVer;
        MonoVertexType* next;
    };

    struct BaseLineType {
        float y;
        unsigned styleLeft;
        unsigned vertexLeft;
        unsigned vertexRight;
        unsigned firstChain;
        unsigned numChains;
        unsigned leftAbove;
    };

    struct MonotoneType {
        MonoVertexType* start;
        unsigned lastIdx;
        unsigned prevIdx1;
        unsigned prevIdx2;
        unsigned style;
        BaseLineType* lowerBase;
    };

    struct MonoChainType {
        unsigned char edgeState[0x22];
        uint16_t rightAbove;
    };

    struct ScanChainType {
        MonoChainType* chain;
        MonotoneType* monotone;
        unsigned vertex;
    };

    static int getStyleRight(const ScanChainType* chain) { return chain->chain->rightAbove; }

    __forceinline void growMonotone(MonotoneType* monotone, unsigned vertex)
    {
        MonoVertexType node = {vertex, vertex, 0};
        if (!monotone->start) {
            MonoVertices.PushBack(node);
            monotone->start = &MonoVertices.Back();
            monotone->prevIdx1 = monotone->prevIdx2 = ~0u;
            monotone->lastIdx = static_cast<unsigned>(MonoVertices.GetSize() - 1);
        } else {
            MonoVertexType& last = MonoVertices[monotone->lastIdx];
            if (last.ver != node.ver) {
                MonoVertices.PushBack(node);
                last.next = &MonoVertices.Back();
                monotone->prevIdx2 = monotone->prevIdx1;
                monotone->prevIdx1 = monotone->lastIdx;
                monotone->lastIdx = static_cast<unsigned>(MonoVertices.GetSize() - 1);
            }
        }
    }

    __forceinline void growMonotone(MonotoneType* monotone, unsigned left, unsigned right) {
        if (left != ~0u)
            growMonotone(monotone, left | 0x80000000u);
        if (right != ~0u)
            growMonotone(monotone, right & 0x7FFFFFFFu);
    }

    void replaceMonotone(ScanChainType* chain, unsigned style);
    void connectStartingToRight(ScanChainType* chain, BaseLineType* base, unsigned vertex);

    unsigned char sweepState[0x250];
    ArrayPaged<ScanChainType, 4, 8> ChainsAbove;
    unsigned char pendingState[0x78];
    ArrayPaged<MonoVertexType, 4, 16> MonoVertices;
};

// src: PC_PDB_2019 0x14237b850
void Tessellator::connectStartingToRight(ScanChainType* scan, BaseLineType* upperBase, unsigned targetVertex)
{
    ScanChainType* leftAbove = upperBase->leftAbove == ~0u ? scan : &ChainsAbove[upperBase->leftAbove];
    TessBaseLineIterator<ArrayPaged<ScanChainType, 4, 8>> it = {
        ChainsAbove, upperBase->firstChain, upperBase->numChains, upperBase->vertexRight, scan, upperBase->vertexLeft,
        ChainsAbove[upperBase->firstChain].vertex, upperBase->styleLeft, true
    };
    unsigned styleRight = scan->monotone->style;

    do {
        ScanChainType* current = it.Chain;
        if (it.First) {
            growMonotone(current->monotone, it.LeftVertex, it.RightVertex);
        } else if (it.LeftVertex != it.RightVertex) {
            replaceMonotone(current, styleRight);
            growMonotone(current->monotone, targetVertex, targetVertex);
            growMonotone(current->monotone, it.LeftVertex, it.RightVertex);
        }

        if (it.Style != styleRight || !current->monotone) {
            if (!it.Style) {
                current->monotone = 0;
            } else {
                if (it.First)
                    current = leftAbove;
                replaceMonotone(current, it.Style);
                growMonotone(current->monotone, it.LeftVertex, it.RightVertex);
            }
        }
    } while (it.Next(getStyleRight));
    upperBase->numChains = 0;
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_Tessellator_connectStartingToRight

// @f4 0x14237c350  Scaleform/render/Render_Tessellator.cpp:2381
namespace ns_Scaleform_Render_Tessellator_countFanEdges {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Tessellator.cpp, Tessellator::countFanEdges
// src: PC_PDB_2019 0x14237c350

namespace Scaleform {

typedef size_t UPInt;
typedef unsigned short UInt16;

namespace Render {

typedef float CoordType;

class LinearHeap;

template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayPaged
{
public:
    enum PageScale_e
    {
        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };

    typedef T ValueType;

    UPInt GetSize() const { return Size; }

    const T& operator [] (UPInt i) const { return Pages[i >> PageShift][i & PageMask]; }
    T&       operator [] (UPInt i)       { return Pages[i >> PageShift][i & PageMask]; }

    void Scaleform_Render_ArrayPaged_PushBack_MonotoneType(const T& val);
    void PushBack(const T& val) { Scaleform_Render_ArrayPaged_PushBack_MonotoneType(val); }

private:
    ArrayPaged(const ArrayPaged<T,PageSh,PtrPoolInc>& v);
    const ArrayPaged<T,PageSh,PtrPoolInc>& operator = (const ArrayPaged<T,PageSh,PtrPoolInc>& v);

    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};

struct TessVertex
{
    CoordType x, y;
    unsigned  Idx;
    UInt16    Styles[2];
    UInt16    Flags;
    UInt16    Mesh;
};

class TessBase
{
public:
    virtual ~TessBase();
};

class Tessellator : public TessBase
{
public:
    struct MonoVertexType
    {
        unsigned        srcVer;
        unsigned        aaVer;
        MonoVertexType* next;
    };

    struct BaseLineType;

    struct MonotoneType
    {
        MonoVertexType* start;
        union
        {
            struct
            {
                unsigned    lastIdx;
                unsigned    prevIdx1;
                unsigned    prevIdx2;
            } m;
            struct
            {
                unsigned    startTriangle;
                unsigned    numTriangles;
                unsigned    meshIdx;
            } t;
        }               d;
        unsigned        style;
        BaseLineType*   lowerBase;
    };

    static inline unsigned verIdx(unsigned v) { return v & 0x0FFFFFFF; }

    unsigned countFanEdges(MonotoneType* m);

private:
    char                                    Pad0[0x2c8 - 8];
    ArrayPaged<MonotoneType, 4, 16>         Monotones;
    char                                    Pad1[0x318 - 0x2c8 - 40];
    ArrayPaged<TessVertex, 4, 16>           MeshVertices;
};

unsigned Tessellator::countFanEdges(MonotoneType* m)
{
    unsigned totalEdges = 0;
    MonoVertexType* prevVer = m->start;
    MonoVertexType* thisVer = prevVer ? prevVer->next : 0;
    if (thisVer == 0)
    {
        m->start = 0;
        return 0;
    }
    MonoVertexType* nextVer = thisVer->next;

    while(nextVer)
    {
        unsigned srcVer2 = verIdx(prevVer->srcVer);
        unsigned srcVer3 = verIdx(thisVer->srcVer);
        unsigned srcVer4 = verIdx(nextVer->srcVer);
        if (srcVer2 != srcVer3 && srcVer3 != srcVer4 && srcVer4 != srcVer2)
        {
            m->start = prevVer;
            break;
        }
        prevVer = thisVer;
        thisVer = nextVer;
        nextVer = nextVer->next;
    }

    if (nextVer == 0)
    {
        m->start = 0;
        return 0;
    }

    prevVer = 0;
    thisVer = m->start;
    while(thisVer)
    {
        if(prevVer && verIdx(prevVer->srcVer) == verIdx(thisVer->srcVer))
        {
            if (thisVer->next && thisVer->next->next)
            {
                MonotoneType m2 = *m;
                m2.start = thisVer;
                Monotones.PushBack(m2);
            }
            prevVer->next = 0;
            break;
        }
        MeshVertices[verIdx(thisVer->srcVer)].Mesh += 2;
        totalEdges += 2;
        prevVer = thisVer;
        thisVer = thisVer->next;
    }
    return totalEdges;
}

}
}
}   // namespace ns_Scaleform_Render_Tessellator_countFanEdges

// @f4 0x14237c4c0  Scaleform/render/render_containers.h:473
extern "C" void Scaleform_Render_ArrayJagged_allocPage(void* self, void* block, uint64_t count);

struct Cls_14237c4c0 {
    uint8_t unk00[8];
    void* data;
};

struct Block_14237c4c0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

extern "C" void* Scaleform_Render_ArrayJagged_dataPtr(Cls_14237c4c0* self, uint64_t index)
{
    Block_14237c4c0* block = reinterpret_cast<Block_14237c4c0*>(
        reinterpret_cast<uint8_t*>(self->data) + (index << 5));
    uint64_t slot = block->unk00 >> 4;
    if (slot >= block->unk08) {
        Scaleform_Render_ArrayJagged_allocPage(self, block, slot);
    }
    uint64_t flags = static_cast<uint32_t>(block->unk00) & 0xF;
    void** table = static_cast<void**>(block->unk18);
    uint8_t* base = static_cast<uint8_t*>(table[slot]);
    return base + flags * 24;
}

// @f4 0x14237c510  Scaleform/render/render_containers.h:271
namespace ns_Scaleform_Render_ArrayPaged_unsigned_int_3_4_dataPtr {
extern "C" void Scaleform_Render_ArrayPaged_unsigned_int_3_4_allocPage(void* self, uint64_t index);

struct Scaleform_Render_ArrayPaged_unsigned_int_3_4_dataPtr_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

extern "C" void* Scaleform_Render_ArrayPaged_unsigned_int_3_4_dataPtr(Scaleform_Render_ArrayPaged_unsigned_int_3_4_dataPtr_Struct* self)
{
    uint64_t index = self->unk08 >> 3;
    if (index >= self->unk10) {
        Scaleform_Render_ArrayPaged_unsigned_int_3_4_allocPage(self, index);
    }
    uint32_t sub = static_cast<uint32_t>(self->unk08) & 7;
    uint8_t* base = static_cast<uint8_t*>(self->unk20);
    uint8_t* entry = *reinterpret_cast<uint8_t**>(base + index * 8);
    return entry + static_cast<uint64_t>(sub) * 4;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_unsigned_int_3_4_dataPtr

// @f4 0x14237c550  Scaleform/render/render_containers.h:271
namespace ns_Scaleform_Render_ArrayPaged_unsigned_int_4_16_dataPtr {
struct Element
{
    uint32_t unknown000;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    Element** blocks;
};

void Scaleform_Render_ArrayPaged_unsigned_int_4_16_allocPage(Object* object, uint64_t blockIndex);

Element* Scaleform_Render_ArrayPaged_unsigned_int_4_16_dataPtr(Object* object)
{
    uint64_t blockIndex = object->count >> 4;
    if (blockIndex >= object->capacity)
    {
        Scaleform_Render_ArrayPaged_unsigned_int_4_16_allocPage(object, blockIndex);
    }
    uint32_t slot = (uint32_t)object->count & 0xf;
    Element* block = object->blocks[blockIndex];
    return &block[slot];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_unsigned_int_4_16_dataPtr

// @f4 0x14237c590  Scaleform/render/render_containers.h:271
namespace ns_Scaleform_Render_ArrayPaged_dataPtr_Tessellator_MonoChainType_8 {
struct PagedStorage {
    void* heap;
    size_t size;
    size_t pageCount;
    size_t pageCapacity;
    uint64_t** pages;
};

extern void Scaleform_Render_ArrayPaged_allocPage_Tessellator_MonoChainType_8(PagedStorage* storage, size_t pageIndex);

uint64_t* Scaleform_Render_ArrayPaged_dataPtr_Tessellator_MonoChainType_8(PagedStorage* storage)
{
    const size_t elementsPerPage = 16;
    size_t pageIndex = storage->size / elementsPerPage;
    if (pageIndex >= storage->pageCount) {
        Scaleform_Render_ArrayPaged_allocPage_Tessellator_MonoChainType_8(storage, pageIndex);
    }
    return &storage->pages[pageIndex][storage->size % elementsPerPage];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_dataPtr_Tessellator_MonoChainType_8

// @f4 0x14237c5d0  Scaleform/render/render_containers.h:271
namespace ns_Scaleform_Render_ArrayPaged_dataPtr_MonoVertexType_2 {
struct PagedStorage {
    void* heap;
    size_t size;
    size_t pageCount;
    size_t pageCapacity;
    uint64_t** pages;
};

extern void Scaleform_Render_ArrayPaged_allocPage_MonoVertexType_2(PagedStorage* storage, size_t pageIndex);

uint64_t* Scaleform_Render_ArrayPaged_dataPtr_MonoVertexType_2(PagedStorage* storage)
{
    const size_t elementsPerPage = 16;
    size_t pageIndex = storage->size / elementsPerPage;
    if (pageIndex >= storage->pageCount) {
        Scaleform_Render_ArrayPaged_allocPage_MonoVertexType_2(storage, pageIndex);
    }
    return &storage->pages[pageIndex][storage->size % elementsPerPage];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_dataPtr_MonoVertexType_2

// @f4 0x14237c610  Scaleform/render/render_containers.h:271
namespace ns_Scaleform_Render_ArrayPaged_dataPtr_MonoVertexType_8 {
struct PagedStorage {
    void* heap;
    size_t size;
    size_t pageCount;
    size_t pageCapacity;
    uint64_t** pages;
};

extern void Scaleform_Render_ArrayPaged_allocPage_MonoVertexType_8(PagedStorage* storage, size_t pageIndex);

uint64_t* Scaleform_Render_ArrayPaged_dataPtr_MonoVertexType_8(PagedStorage* storage)
{
    const size_t elementsPerPage = 16;
    size_t pageIndex = storage->size / elementsPerPage;
    if (pageIndex >= storage->pageCount) {
        Scaleform_Render_ArrayPaged_allocPage_MonoVertexType_8(storage, pageIndex);
    }
    return &storage->pages[pageIndex][storage->size % elementsPerPage];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_dataPtr_MonoVertexType_8

// @f4 0x14237c650  Scaleform/render/render_containers.h:271
namespace ns_Scaleform_Render_ArrayPaged_dataPtr_BaseLineType {
extern "C" void Scaleform_Render_ArrayPaged_allocPage_BaseLineType(void* self, uint64_t index);

struct Scaleform_Render_ArrayPaged_dataPtr_BaseLineType_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t* unk20;
};

extern "C" void* Scaleform_Render_ArrayPaged_dataPtr_BaseLineType(Scaleform_Render_ArrayPaged_dataPtr_BaseLineType_Struct* self)
{
    uint64_t index = self->unk08 >> 4;
    if (index >= self->unk10) {
        Scaleform_Render_ArrayPaged_allocPage_BaseLineType(self, index);
    }
    uint32_t low = static_cast<uint32_t>(self->unk08) & 0xF;
    uint64_t* base = self->unk20;
    return reinterpret_cast<void*>(base[index] + static_cast<uint64_t>(low) * 0x1C);
}
}   // namespace ns_Scaleform_Render_ArrayPaged_dataPtr_BaseLineType

// @f4 0x14237c690  Scaleform/render/render_containers.h:271
namespace ns_Scaleform_Render_ArrayPaged_dataPtr_EdgeType {
struct PagedStorage {
    void* heap;
    size_t size;
    size_t pageCount;
    size_t pageCapacity;
    uint64_t** pages;
};

extern void Scaleform_Render_ArrayPaged_allocPage_EdgeType(PagedStorage* storage, size_t pageIndex);

uint64_t* Scaleform_Render_ArrayPaged_dataPtr_EdgeType(PagedStorage* storage)
{
    const size_t elementsPerPage = 16;
    size_t pageIndex = storage->size / elementsPerPage;
    if (pageIndex >= storage->pageCount) {
        Scaleform_Render_ArrayPaged_allocPage_EdgeType(storage, pageIndex);
    }
    return &storage->pages[pageIndex][storage->size % elementsPerPage];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_dataPtr_EdgeType

// @f4 0x14237c6d0  Scaleform/render/render_containers.h:271
namespace ns_Scaleform_Render_ArrayPaged_dataPtr_InnerQuadType {
struct InnerQuadType
{
    uint8_t unknown000[0x10];
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t blockCount;
    uint8_t unknown018[0x8];
    InnerQuadType** blocks;
};

void Scaleform_Render_ArrayPaged_allocPage_InnerQuadType(Object* object, uint64_t blockIndex);

InnerQuadType* Scaleform_Render_ArrayPaged_dataPtr_InnerQuadType(Object* object)
{
    uint64_t blockIndex = object->count >> 4;
    if (blockIndex >= object->blockCount)
    {
        Scaleform_Render_ArrayPaged_allocPage_InnerQuadType(object, blockIndex);
    }
    uint32_t slot = (uint32_t)object->count & 0xf;
    InnerQuadType* block = object->blocks[blockIndex];
    return &block[slot];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_dataPtr_InnerQuadType

// @f4 0x14237c710  Scaleform/render/render_containers.h:271
namespace ns_Scaleform_Render_ArrayPaged_dataPtr_Tessellator_IntersectionType {
struct IntersectionType
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    IntersectionType** blocks;
};

void Scaleform_Render_ArrayPaged_allocPage_Tessellator_IntersectionType(Object* object, uint64_t blockIndex);

IntersectionType* Scaleform_Render_ArrayPaged_dataPtr_Tessellator_IntersectionType(Object* object)
{
    uint64_t blockIndex = object->count >> 4;
    if (blockIndex >= object->capacity)
    {
        Scaleform_Render_ArrayPaged_allocPage_Tessellator_IntersectionType(object, blockIndex);
    }
    uint32_t slot = (uint32_t)object->count & 0xf;
    IntersectionType* block = object->blocks[blockIndex];
    return &block[slot];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_dataPtr_Tessellator_IntersectionType

// @f4 0x14237c760  Scaleform/render/render_containers.h:271
namespace ns_Scaleform_Render_ArrayPaged_dataPtr_Tessellator_MonoChainType {
extern "C" void Scaleform_Render_ArrayPaged_allocPage_Tessellator_MonoChainType(void* self, uint64_t count);

struct Cls_14237c760 {
    uint8_t unk00[8];
    uint64_t field08;
    uint64_t field10;
    uint8_t unk18[8];
    void** field20;
};

extern "C" void* Scaleform_Render_ArrayPaged_dataPtr_Tessellator_MonoChainType(Cls_14237c760* self)
{
    uint64_t rbx = self->field08;
    rbx >>= 4;
    if (rbx >= self->field10) {
        Scaleform_Render_ArrayPaged_allocPage_Tessellator_MonoChainType(self, rbx);
    }
    uint32_t eax = static_cast<uint32_t>(self->field08) & 0xf;
    uint64_t offset = static_cast<uint64_t>(eax) * 0x2c;
    return reinterpret_cast<uint8_t*>(self->field20[rbx]) + offset;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_dataPtr_Tessellator_MonoChainType

// @f4 0x14237c7a0  Scaleform/render/render_containers.h:271
namespace ns_Scaleform_Render_ArrayPaged_dataPtr_Tessellator_MonoVertexType {
struct MonoVertexType
{
    uint8_t unknown000[0x10];
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t blockCount;
    uint8_t unknown018[0x8];
    MonoVertexType** blocks;
};

void Scaleform_Render_ArrayPaged_allocPage_Tessellator_MonoVertexType(Object* object, uint64_t blockIndex);

MonoVertexType* Scaleform_Render_ArrayPaged_dataPtr_Tessellator_MonoVertexType(Object* object)
{
    uint64_t blockIndex = object->count >> 4;
    if (blockIndex >= object->blockCount)
    {
        Scaleform_Render_ArrayPaged_allocPage_Tessellator_MonoVertexType(object, blockIndex);
    }
    uint32_t slot = (uint32_t)object->count & 0xf;
    MonoVertexType* block = object->blocks[blockIndex];
    return &block[slot];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_dataPtr_Tessellator_MonoVertexType

// @f4 0x14237c7e0  Scaleform/render/render_containers.h:271
namespace ns_Scaleform_Render_ArrayPaged_dataPtr_MonotoneType {
extern "C" void Scaleform_Render_ArrayPaged_allocPage_MonotoneType(void* self, uint64_t index);

struct Cls_14237c7e0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t* unk20;
};

extern "C" void* Scaleform_Render_ArrayPaged_dataPtr_MonotoneType(Cls_14237c7e0* self)
{
    uint64_t index = self->unk08 >> 4;
    if (index >= self->unk10) {
        Scaleform_Render_ArrayPaged_allocPage_MonotoneType(self, index);
    }
    uint64_t offset = (self->unk08 & 0xF) << 5;
    return reinterpret_cast<void*>(offset + self->unk20[index]);
}
}   // namespace ns_Scaleform_Render_ArrayPaged_dataPtr_MonotoneType

// @f4 0x14237c820  Scaleform/render/render_containers.h:271
namespace ns_Scaleform_Render_ArrayPaged_dataPtr_OuterEdgeType {
struct OuterEdgeType
{
    uint8_t unknown000[0x10];
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t blockCount;
    uint8_t unknown018[0x8];
    OuterEdgeType** blocks;
};

void Scaleform_Render_ArrayPaged_allocPage_OuterEdgeType(Object* object, uint64_t blockIndex);

OuterEdgeType* Scaleform_Render_ArrayPaged_dataPtr_OuterEdgeType(Object* object)
{
    uint64_t blockIndex = object->count >> 4;
    if (blockIndex >= object->blockCount)
    {
        Scaleform_Render_ArrayPaged_allocPage_OuterEdgeType(object, blockIndex);
    }
    uint32_t slot = (uint32_t)object->count & 0xf;
    OuterEdgeType* block = object->blocks[blockIndex];
    return &block[slot];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_dataPtr_OuterEdgeType

// @f4 0x14237c860  Scaleform/render/render_containers.h:271
namespace ns_Scaleform_Render_ArrayPaged_dataPtr_Tessellator_PathType {
struct PathType
{
    uint8_t unknown000[0x10];
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t blockCount;
    uint8_t unknown018[0x8];
    PathType** blocks;
};

void Scaleform_Render_ArrayPaged_allocPage_Tessellator_PathType(Object* object, uint64_t blockIndex);

PathType* Scaleform_Render_ArrayPaged_dataPtr_Tessellator_PathType(Object* object)
{
    uint64_t blockIndex = object->count >> 4;
    if (blockIndex >= object->blockCount)
    {
        Scaleform_Render_ArrayPaged_allocPage_Tessellator_PathType(object, blockIndex);
    }
    uint32_t slot = (uint32_t)object->count & 0xf;
    PathType* block = object->blocks[blockIndex];
    return &block[slot];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_dataPtr_Tessellator_PathType

// @f4 0x14237c8a0  Scaleform/render/render_containers.h:271
namespace ns_Scaleform_Render_ArrayPaged_dataPtr_PendingEndType {
// Scaleform_Render_ArrayPaged_dataPtr_PendingEndType: returns the slot for the next element of a paged array (16 entries of 16
// bytes per page), adding a page when needed.

struct PendingEndType
{
    unsigned char data[0x10];
};

struct PagedArray
{
    PendingEndType* Scaleform_Render_ArrayPaged_dataPtr_PendingEndType();
    void Scaleform_Render_ArrayPaged_allocPage_PendingEndType(unsigned long long a_page);

    void* unk00;
    unsigned long long size;
    unsigned long long pageCount;
    void* unk18;
    PendingEndType** pages;
};

PendingEndType* PagedArray::Scaleform_Render_ArrayPaged_dataPtr_PendingEndType()
{
    unsigned long long page = size >> 4;
    if (page >= pageCount) {
        Scaleform_Render_ArrayPaged_allocPage_PendingEndType(page);
    }
    return &pages[page][static_cast<unsigned int>(size) & 0xf];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_dataPtr_PendingEndType

// @f4 0x14237c8e0  Scaleform/render/render_containers.h:271
namespace ns_Scaleform_Render_ArrayPaged_dataPtr_ScanChainType {
struct ScanChainType
{
    uint8_t unknown000[0x18];
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    ScanChainType** blocks;
};

void Scaleform_Render_ArrayPaged_allocPage_ScanChainType(Object* object, uint64_t blockIndex);

ScanChainType* Scaleform_Render_ArrayPaged_dataPtr_ScanChainType(Object* object)
{
    uint64_t blockIndex = object->count >> 4;
    if (blockIndex >= object->capacity)
    {
        Scaleform_Render_ArrayPaged_allocPage_ScanChainType(object, blockIndex);
    }
    uint32_t slot = (uint32_t)object->count & 0xf;
    ScanChainType* block = object->blocks[blockIndex];
    return &block[slot];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_dataPtr_ScanChainType

// @f4 0x14237c930  Scaleform/render/render_containers.h:271
namespace ns_Scaleform_Render_ArrayPaged_dataPtr_Tessellator_SrcVertexType {
struct PagedStorage {
    void* heap;
    size_t size;
    size_t pageCount;
    size_t pageCapacity;
    uint64_t** pages;
};

extern void Scaleform_Render_ArrayPaged_allocPage_Tessellator_SrcVertexType(PagedStorage* storage, size_t pageIndex);

uint64_t* Scaleform_Render_ArrayPaged_dataPtr_Tessellator_SrcVertexType(PagedStorage* storage)
{
    const size_t elementsPerPage = 16;
    size_t pageIndex = storage->size / elementsPerPage;
    if (pageIndex >= storage->pageCount) {
        Scaleform_Render_ArrayPaged_allocPage_Tessellator_SrcVertexType(storage, pageIndex);
    }
    return &storage->pages[pageIndex][storage->size % elementsPerPage];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_dataPtr_Tessellator_SrcVertexType

// @f4 0x14237c970  Scaleform/render/render_containers.h:271
namespace ns_Scaleform_Render_ArrayPaged_dataPtr_StarVertexType {
struct PagedStorage {
    void* heap;
    size_t size;
    size_t pageCount;
    size_t pageCapacity;
    uint64_t** pages;
};

extern void Scaleform_Render_ArrayPaged_allocPage_StarVertexType(PagedStorage* storage, size_t pageIndex);

uint64_t* Scaleform_Render_ArrayPaged_dataPtr_StarVertexType(PagedStorage* storage)
{
    const size_t elementsPerPage = 16;
    size_t pageIndex = storage->size / elementsPerPage;
    if (pageIndex >= storage->pageCount) {
        Scaleform_Render_ArrayPaged_allocPage_StarVertexType(storage, pageIndex);
    }
    return &storage->pages[pageIndex][storage->size % elementsPerPage];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_dataPtr_StarVertexType

// @f4 0x14237c9b0  Scaleform/render/render_containers.h:271
namespace ns_Scaleform_Render_ArrayPaged_dataPtr_StrokerEdgeType {
struct PagedStorage {
    void* heap;
    size_t size;
    size_t pageCount;
    size_t pageCapacity;
    uint64_t** pages;
};

extern void Scaleform_Render_ArrayPaged_allocPage_StrokerEdgeType(PagedStorage* storage, size_t pageIndex);

uint64_t* Scaleform_Render_ArrayPaged_dataPtr_StrokerEdgeType(PagedStorage* storage)
{
    const size_t elementsPerPage = 16;
    size_t pageIndex = storage->size / elementsPerPage;
    if (pageIndex >= storage->pageCount) {
        Scaleform_Render_ArrayPaged_allocPage_StrokerEdgeType(storage, pageIndex);
    }
    return &storage->pages[pageIndex][storage->size % elementsPerPage];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_dataPtr_StrokerEdgeType

// @f4 0x14237c9f0  Scaleform/render/render_containers.h:271
namespace ns_Scaleform_Render_ArrayPaged_Scaleform_Render_TessMesh_4_4_dataPtr {
extern "C" void Scaleform_Render_ArrayPaged_Scaleform_Render_TessMesh_4_4_allocPage(void* self, uint64_t index);

struct Scaleform_Render_ArrayPaged_dataPtr_BaseLineType_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t* unk20;
};

extern "C" void* Scaleform_Render_ArrayPaged_Scaleform_Render_TessMesh_4_4_dataPtr(Scaleform_Render_ArrayPaged_dataPtr_BaseLineType_Struct* self)
{
    uint64_t index = self->unk08 >> 4;
    if (index >= self->unk10) {
        Scaleform_Render_ArrayPaged_Scaleform_Render_TessMesh_4_4_allocPage(self, index);
    }
    uint32_t low = static_cast<uint32_t>(self->unk08) & 0xF;
    uint64_t* base = self->unk20;
    return reinterpret_cast<void*>(base[index] + static_cast<uint64_t>(low) * 0x1C);
}
}   // namespace ns_Scaleform_Render_ArrayPaged_Scaleform_Render_TessMesh_4_4_dataPtr

// @f4 0x14237ca30  Scaleform/render/render_containers.h:271
extern "C" void Scaleform_Render_ArrayPaged_Scaleform_Render_TessVertex_4_16_allocPage(void* self, uint64_t index);

struct Scaleform_Render_ArrayPaged_Scaleform_Render_TessVertex_4_16_dataPtr_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t* unk20;
};

extern "C" void* Scaleform_Render_ArrayPaged_Scaleform_Render_TessVertex_4_16_dataPtr(Scaleform_Render_ArrayPaged_Scaleform_Render_TessVertex_4_16_dataPtr_Struct* self)
{
    uint64_t index = self->unk08 >> 4;
    if (index >= self->unk10) {
        Scaleform_Render_ArrayPaged_Scaleform_Render_TessVertex_4_16_allocPage(self, index);
    }
    uint32_t low = static_cast<uint32_t>(self->unk08) & 0xF;
    uint64_t* table = self->unk20;
    uint64_t base = table[index];
    return reinterpret_cast<void*>(base + static_cast<uint64_t>(low) * 20);
}

// @f4 0x14237ca80  Scaleform/render/render_containers.h:271
namespace ns_Scaleform_Render_ArrayPaged_dataPtr_TmpEdgeAAType {
extern "C" void Scaleform_Render_ArrayPaged_allocPage_TmpEdgeAAType(void* self, uint64_t index);

struct Cls_14237ca80 {
    uint8_t unk00[8];
    uint32_t flags;
    uint32_t unk0c;
    uint64_t count;
    uint8_t unk18[8];
    void** table;
};

extern "C" void* Scaleform_Render_ArrayPaged_dataPtr_TmpEdgeAAType(Cls_14237ca80* self)
{
    uint64_t index = *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 8) >> 3;
    if (index >= self->count) {
        Scaleform_Render_ArrayPaged_allocPage_TmpEdgeAAType(self, index);
    }
    uint32_t slot = self->flags & 7;
    uint64_t offset = static_cast<uint64_t>(slot) * 3;
    uint8_t* base = static_cast<uint8_t*>(self->table[index]);
    return base + offset * 8;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_dataPtr_TmpEdgeAAType

// @f4 0x14237cad0  Scaleform/render/Render_Tessellator.cpp:435
namespace ns_Scaleform_Render_Tessellator_decomposePath {
// src: PC_PDB_2019 0x14237cad0
// Scaleform::Render::Tessellator::decomposePath(const PathType&), from
// Scaleform/Render/Render_Tessellator.cpp.

namespace Scaleform {
namespace Render {

typedef float    CoordType;
typedef int16_t  SInt16;
typedef uint16_t UInt16;

class LinearHeap;

// Page-based array used by the tessellator. Pages are fixed-size blocks of
// 1 << PageSh elements.
template<class T, unsigned PageSh, unsigned PtrPoolInc>
class ArrayPaged
{
public:
    T& operator[](size_t i)
    {
        return Pages[i >> PageSh][i & ((1u << PageSh) - 1)];
    }
    const T& operator[](size_t i) const
    {
        return Pages[i >> PageSh][i & ((1u << PageSh) - 1)];
    }

private:
    LinearHeap* pHeap;
    size_t      Size;
    size_t      NumPages;
    size_t      MaxPages;
    T**         Pages;
};

template<class T>
class ArrayUnsafe
{
private:
    LinearHeap* pHeap;
    size_t      Size;
    T*          Array;
};

// The tessellator's polymorphic base; only the vfptr slot matters for layout.
class TessBase
{
protected:
    void* vfptr;
};

class Tessellator : public TessBase
{
public:
    enum FillRuleType
    {
        FillNonZero,
        FillEvenOdd,
        FillStroker
    };

    struct SrcVertexType
    {
        CoordType x, y;
    };

private:
    struct PathType
    {
        unsigned start;
        unsigned end;
        unsigned leftStyle;
        unsigned rightStyle;
    };

    struct EdgeType;
    struct MonoChainType;
    struct IntersectionType;
    struct ScanChainType;
    struct BaseLineType;
    struct PendingEndType;
    struct MonotoneType;
    struct MonoVertexType;
    struct TmpEdgeAAType;
    struct EdgeAAType;
    struct OuterEdgeType;
    struct StrokerEdgeType;
    struct InnerQuadType;
    struct StarVertexType;
    struct TriangleType;
    struct TessMesh;
    struct TessVertex;

    __forceinline bool forwardMin(int idx, int start) const
    {
        CoordType y = SrcVertices[idx].y;
        if (idx <= start) return SrcVertices[idx + 1].y > y;
        return SrcVertices[idx - 1].y >= y && SrcVertices[idx + 1].y > y;
    }

    __forceinline bool reverseMin(int idx, int end) const
    {
        CoordType y = SrcVertices[idx].y;
        if (idx >= end) return SrcVertices[idx - 1].y > y;
        return SrcVertices[idx - 1].y > y && SrcVertices[idx + 1].y >= y;
    }

    __forceinline bool forwardMax(int idx, int end) const
    {
        if (idx >= end) return true;
        return SrcVertices[idx + 1].y <= SrcVertices[idx].y;
    }

    __forceinline bool reverseMax(int idx, int start) const
    {
        if (idx <= start) return true;
        return SrcVertices[idx - 1].y <= SrcVertices[idx].y;
    }

    void buildEdgeList(unsigned start, unsigned numEdges, int step,
                       unsigned leftStyle, unsigned rightStyle);

    void decomposePath(const PathType& path);

    LinearHeap*                                 pHeap1;
    LinearHeap*                                 pHeap2;
    FillRuleType                                FillRule;
    CoordType                                   Epsilon;
    bool                                        HasEpsilon;
    bool                                        StrokerMode;
    bool                                        InvasiveMerge;
    bool                                        HasComplexFill;
    unsigned                                    VertexLimit;

    ArrayUnsafe<unsigned long>                  ComplexFlags;
    unsigned                                    MaxStyle;
    ArrayPaged<PathType, 4, 4>                  Paths;
    ArrayPaged<SrcVertexType, 4, 16>            SrcVertices;
    unsigned                                    LastVertex;
    ArrayPaged<EdgeType, 4, 16>                 Edges;
    ArrayPaged<MonoChainType, 4, 16>            MonoChains;
    ArrayUnsafe<MonoChainType*>                 MonoChainsSorted;
    ArrayPaged<unsigned, 4, 16>                 Scanbeams;

    ArrayPaged<MonoChainType*, 4, 8>            ActiveChains;
    ArrayPaged<MonoChainType*, 4, 8>            InteriorChains;
    ArrayPaged<unsigned, 4, 16>                 ValidChains;
    ArrayPaged<unsigned, 4, 16>                 InteriorOrder;
    ArrayPaged<IntersectionType, 4, 4>          Intersections;

    ArrayUnsafe<int>                            StyleCounts;

    CoordType                                   LastX;
    CoordType                                   MinX;
    CoordType                                   MinY;
    CoordType                                   MaxX;
    CoordType                                   MaxY;

    ArrayPaged<ScanChainType, 4, 8>             ChainsBelow;
    ArrayPaged<ScanChainType, 4, 8>             ChainsAbove;
    ArrayPaged<BaseLineType, 4, 4>              BaseLines;
    ArrayPaged<PendingEndType, 4, 4>            PendingEnds;

    ArrayPaged<MonotoneType, 4, 16>             Monotones;
    ArrayPaged<MonoVertexType, 4, 16>           MonoVertices;
    ArrayPaged<TessVertex, 4, 16>               MeshVertices;

    ArrayUnsafe<unsigned short>                 StyleMatrix;
    ArrayPaged<TessMesh, 4, 4>                  Meshes;
    ArrayPaged<TriangleType, 4, 16>             MeshTriangles;

    unsigned                                    MonoStyle;
    unsigned                                    MeshIdx;
    unsigned                                    FactorOneFlag;

    CoordType                                   EdgeAAWidth;
    bool                                        EdgeAAFlag;
    CoordType                                   IntersectionEpsilon;
    ArrayPaged<MonoVertexType*, 4, 8>           LeftChain;
    ArrayPaged<MonoVertexType*, 4, 8>           RightChain;
    ArrayPaged<TmpEdgeAAType, 3, 4>             TmpEdgeFan;
    ArrayUnsafe<EdgeAAType>                     EdgeFans;
    ArrayPaged<unsigned, 3, 4>                  StartFan;
    ArrayPaged<unsigned, 3, 4>                  EndFan;
    ArrayPaged<OuterEdgeType, 4, 16>            OuterEdges;
    ArrayPaged<StrokerEdgeType, 4, 16>          StrokerEdges;

    ArrayPaged<MonoVertexType*, 4, 2>           MonoStack;
    ArrayPaged<InnerQuadType, 4, 16>            InnerQuads;

    ArrayPaged<StarVertexType, 4, 16>           StarVertices;

    int                                         FakeVar;
};

void Tessellator::decomposePath(const PathType& path)
{
    int min, max;
    int numEdges;

    // Do the path forward pass
    for (min = path.start; min < (int)path.end; ++min)
    {
        // If a forward local minimum...
        if (forwardMin(min, path.start))
        {
            // Search for the next local maximum...
            numEdges = 1;
            max = min + 1;
            while (!forwardMax(max, path.end))
            {
                ++numEdges;
                ++max;
            }

            // Build the next edge list
            buildEdgeList(min, numEdges, +1, path.leftStyle, path.rightStyle);
            min += numEdges - 1;
        }
    }

    // Do the path reverse pass
    for (min = path.end; min > (int)path.start; --min)
    {
        // If a reverse local minimum...
        if (reverseMin(min, path.end))
        {
            // Search for the previous local maximum...
            numEdges = 1;
            max = min - 1;
            while (!reverseMax(max, path.start))
            {
                ++numEdges;
                --max;
            }

            // Build the previous edge list
            buildEdgeList(min, numEdges, -1, path.leftStyle, path.rightStyle);
            min -= numEdges - 1;
        }
    }
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_Tessellator_decomposePath

// @f4 0x14237cd50  Scaleform/render/Render_Tessellator.cpp:3504
namespace ns_Scaleform_Render_Tessellator_emitStrokerTrapezoid {
// src: PC_PDB_2019 0x14237cd50 (function name, class names)
// src: PDB 1.10.155 (members, parameter, local and helper names, layouts, base classes, template arguments, slot 0)
namespace Scaleform
{
    namespace Render
    {
        class LinearHeap;

        // src: PDB 1.10.155 (members, nested array type, PushBack, dataPtr, allocPage)
        template <class T, int Shift, int PoolGrowth>
        class ArrayJagged
        {
            struct ArrayType
            {
                unsigned __int64 Size;
                unsigned __int64 NumPages;
                unsigned __int64 MaxPages;
                T** Pages;
            };

        public:
            void PushBack(unsigned __int64 index, const T& item)
            {
                *dataPtr(index) = item;
                ++Arrays[index].Size;
            }

        private:
            // the slot for the given array's next element, adding a page when its last one is full
            T* dataPtr(unsigned __int64 index)
            {
                ArrayType* arr = &Arrays[index];
                unsigned __int64 page = arr->Size >> Shift;
                if (page >= arr->NumPages)
                {
                    allocPage(arr, page);
                }
                return arr->Pages[page] + (arr->Size & ((1 << Shift) - 1));
            }

            void allocPage(ArrayType* arr, unsigned __int64 count);

            LinearHeap* pHeap;
            ArrayType* Arrays;
            unsigned __int64 NumArrays;
            unsigned __int64 MaxArrays;
        };

        // src: PDB 1.10.155 (slot 0)
        class TessBase
        {
        public:
            virtual ~TessBase();
        };

        // src: PDB 1.10.155 (base, members, nested types, verIdx, emitStrokerTrapezoid)
        class Tessellator : public TessBase
        {
        public:
            // src: PDB 1.10.155 (member with its used union member and a gap at the union's size)
            struct TriangleType
            {
                union
                {
                    struct
                    {
                        unsigned int v1;
                        unsigned int v2;
                        unsigned int v3;
                    } t;
                    uint64_t unknown000[0x3];
                } d;
            };

            // src: PDB 1.10.155 (members)
            struct StrokerEdgeType
            {
                unsigned int node1;
                unsigned int node2;
            };

            // the vertex index without the flag bits above it
            static unsigned int verIdx(unsigned int v) { return v & 0x0fffffff; }

            void emitStrokerTrapezoid(const StrokerEdgeType* edge, unsigned int v1, unsigned int v2);

            uint8_t unknown008[0x378];
            ArrayJagged<TriangleType, 4, 16> MeshTriangles;
            uint8_t unknown3a0[0x1c8];
        };

        // two triangles over the edge's ends and the two given vertices
        void Tessellator::emitStrokerTrapezoid(const StrokerEdgeType* edge, unsigned int v1, unsigned int v2)
        {
            TriangleType tri;
            tri.d.t.v1 = verIdx(edge->node1);
            tri.d.t.v2 = v1;
            tri.d.t.v3 = v2;
            MeshTriangles.PushBack(0, tri);
            tri.d.t.v1 = verIdx(edge->node2);
            tri.d.t.v2 = verIdx(edge->node1);
            tri.d.t.v3 = v2;
            MeshTriangles.PushBack(0, tri);
        }
    }
}
}   // namespace ns_Scaleform_Render_Tessellator_emitStrokerTrapezoid

// @f4 0x14237ce70  Scaleform/render/Render_Tessellator.cpp:3519
namespace ns_Scaleform_Render_Tessellator_emitStrokerVertex {
struct TessVertex
{
    float a;
    float b;
    int32_t id;
    uint16_t s1;
    uint16_t s2;
    int32_t z;
};

void InsertArenaPointerTableBlockOfSize140(uint64_t* table, uint64_t block);

struct Deque_14237ce70
{
    uint64_t pad00;
    uint64_t offset;        // 0x08
    uint64_t mapSize;       // 0x10
    uint64_t pad18;
    TessVertex** map;   // 0x20

    void PushBack(const TessVertex& e)
    {
        uint64_t block = offset >> 4;
        if (block >= mapSize)
            InsertArenaPointerTableBlockOfSize140((uint64_t*)this, block);
        map[block][offset & 0xf] = e;
        ++offset;
    }
};

struct Tessellator
{
    char pad00[0x318];
    Deque_14237ce70 queue;  // 0x318

    void Scaleform_Render_Tessellator_emitStrokerVertex(float a, float b);
};

void InsertArenaPointerTableBlockOfSize140(uint64_t* table, uint64_t block);

void Tessellator::Scaleform_Render_Tessellator_emitStrokerVertex(float x, float y)
{
    TessVertex v;
    v.a = x;
    v.b = y;
    v.id = -1;
    v.s1 = 1;
    v.s2 = 1;
    v.z = 0;
    queue.PushBack(v);
}
}   // namespace ns_Scaleform_Render_Tessellator_emitStrokerVertex

// @f4 0x14237cf20  Scaleform/render/Render_Tessellator.cpp:2780
namespace ns_Scaleform_Render_Tessellator_emitTriangles {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Tessellator.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14237cf20
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
}
namespace Scaleform { namespace Alg {
template <typename T> inline void Swap(T &a, T &b)
    {  T temp(a); a = b; b = temp; }
template<class Array, class Less>
void QuickSortSliced(Array& arr, UPInt start, UPInt end, Less less);
template<class Array, class Less>
void QuickSort(Array& arr, Less less)
{
    QuickSortSliced(arr, 0, arr.GetSize(), less);
}
template<class Array, class Value, class Less>
UPInt LowerBoundSliced(const Array& arr, UPInt start, UPInt end, const Value& val, Less less)
{
    SPInt first = (SPInt)start;
    SPInt len   = (SPInt)(end - start);
    SPInt half;
    SPInt middle;
    while(len > 0)
    {
        half = len >> 1;
        middle = first + half;
        if(less(arr[middle], val))
        {
            first = middle + 1;
            len   = len - half - 1;
        }
        else
        {
            len = half;
        }
    }
    return (UPInt)first;
}
template<class Array, class Value, class Less>
UPInt LowerBound(const Array& arr, const Value& val, Less less)
{
    return LowerBoundSliced(arr, 0, arr.GetSize(), val, less);
}
}}
namespace Scaleform { namespace Render {
typedef float CoordType;
}}
namespace Scaleform { namespace Render {
class LinearHeap
{
};
template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayPaged
{
public:
    enum PageScale_e
    {
        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };
    UPInt GetSize() const
    {
        return Size;
    }
    const T& operator [] (UPInt i) const
    {
        return Pages[i >> PageShift][i & PageMask];
    }
    T& operator [] (UPInt i)
    {
        return Pages[i >> PageShift][i & PageMask];
    }
private:
    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};
template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayJagged
{
    struct ArrayType
    {
        UPInt   Size;
        UPInt   NumPages;
        UPInt   MaxPages;
        T**     Pages;
    };
public:
    enum PageScale_e
    {
        ArrayInc  = 16,
        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };
    void PushBack(UPInt i, const T& val)
    {
        *dataPtr(i) = val;
        ++Arrays[i].Size;
    }
    T& At(UPInt i, UPInt j)
    {
        return Arrays[i].Pages[j >> PageShift][j & PageMask];
    }
private:
    void allocPage(ArrayType* a, UPInt nb);
    T* dataPtr(UPInt i)
    {
        ArrayType* a = &Arrays[i];
        UPInt nb = a->Size >> PageShift;
        if(nb >= a->NumPages)
        {
            allocPage(a, nb);
        }
        return a->Pages[nb] + (a->Size & PageMask);
    }
    LinearHeap* pHeap;
    ArrayType*  Arrays;
    UPInt       NumArrays;
    UPInt       MaxArrays;
};
template<class T> class ArrayUnsafe
{
public:
    const T& operator [] (UPInt i) const { return Array[i]; }
private:
    LinearHeap* pHeap;
    UPInt       Size;
    T*          Array;
};
template<class T> class ArrayMatrix
{
private:
    LinearHeap* pHeap;
    UPInt       Size;
    T*          Array;
};
}}
namespace Scaleform { namespace Render {
enum TessStyleFlags
{
    TessStyleTranslucent = 0x0001,
    TessStyleOpaque      = 0x0002,
    TessStyleFactorHalf  = 0x0004,
    TessStyleFactorOne   = 0x0008,
    TessStyleMixColors   = 0x0010,
    TessStyleUseColor2   = 0x0020,
    TessStyleComplex     = 0x8000
};
inline unsigned TessStyleIsComplex(unsigned flags)   { return (flags & TessStyleComplex); }
struct TessMesh
{
    unsigned MeshIdx;
    unsigned Style1;
    unsigned Style2;
    unsigned Flags1;
    unsigned Flags2;
    unsigned StartVertex;
    unsigned VertexCount;
};
struct TessVertex
{
    CoordType x, y;
    unsigned  Idx;
    UInt16    Styles[2];
    UInt16    Flags;
};
class TessBase
{
public:
    virtual unsigned    GetVertices(TessMesh* mesh, TessVertex* vertices, unsigned num) const = 0;
};
}}
namespace Scaleform { namespace Render {
class Tessellator : public TessBase
{
public:
    enum FillRuleType
    {
        FillNonZero,
        FillEvenOdd,
        FillStroker
    };
    struct SrcVertexType
    {
    };
    struct MonoVertexType
    {
        unsigned        srcVer;
        unsigned        aaVer;
    };
    struct TriangleType
    {
        union
        {
            struct { MonoVertexType *v1, *v2, *v3; } m;
            struct { unsigned v1, v2, v3; } t;
        } d;
    };
private:
    enum
    {
        LeftFlag    = 0x80000000U,
        VisitedFlag = 0x40000000U
    };
    static inline unsigned verIdx(unsigned v)        { return v & 0x0FFFFFFF; }
    static inline UInt16   styleIdx(unsigned v)      { return UInt16(v & 0x7FFFU); }
    struct PathType
    {
    };
    struct EdgeType
    {
    };
    struct MonoChainType
    {
    };
    struct IntersectionType
    {
    };
    struct BaseLineType
    {
    };
    struct MonotoneType
    {
        MonoVertexType* start;
        union
        {
            struct
            {
                unsigned    lastIdx;
                unsigned    prevIdx1;
                unsigned    prevIdx2;
            } m;
            struct
            {
                unsigned    startTriangle;
                unsigned    numTriangles;
                unsigned    meshIdx;
            } t;
        }               d;
        unsigned        style;
        BaseLineType*   lowerBase;
    };
    struct ScanChainType
    {
    };
    struct PendingEndType
    {
    };
    struct EdgeAAType
    {
        MonoVertexType* cntVer;
        MonoVertexType* rayVer;
        UInt16          style;
        UInt16          slope;
    };
    struct TmpEdgeAAType
    {
    };
    struct InnerQuadType
    {
        EdgeAAType* e1;
        EdgeAAType* e2;
    };
    struct OuterEdgeType
    {
        EdgeAAType* edge;
        unsigned    outVer;
    };
    struct StrokerEdgeType
    {
    };
    struct StarVertexType
    {
        unsigned cntVer;
        unsigned starVer;
    };
private:
    typedef ArrayPaged<SrcVertexType, 4, 16>   SrcVertexArray;
    typedef ArrayPaged<TessVertex, 4, 16>      MeshVertexArray;
    typedef ArrayPaged<MonoChainType*, 4, 8>   ChainPtrArray;
    typedef ArrayPaged<ScanChainType, 4, 8>    ScanChainArray;
    typedef ArrayPaged<PendingEndType, 4, 4>   PendingEndArray;
    typedef ArrayPaged<MonoVertexType*, 4, 8>  ChainVertexArray;
    typedef ArrayJagged<TriangleType, 4, 16>   TriangleArray;
    typedef ArrayUnsafe<EdgeAAType>            EdgeFanArray;
    unsigned setMesh(unsigned style);
    unsigned setMesh(unsigned style1, unsigned style2);
    unsigned emitVertex(unsigned meshIdx, unsigned ver, unsigned style, unsigned flags);
    static bool cmpOuterEdges(const OuterEdgeType& a, const OuterEdgeType& b);
    unsigned emitVertex(unsigned meshIdx, unsigned ver, unsigned style1, unsigned style2,
                        unsigned flags, bool strictStyle=false);
    void emitTriangles();
    LinearHeap*                                 pHeap1;
    LinearHeap*                                 pHeap2;
    FillRuleType                                FillRule;
    CoordType                                   Epsilon;
    bool                                        HasEpsilon;
    ArrayUnsafe<UInt32>                         ComplexFlags;
    unsigned                                    MaxStyle;
    ArrayPaged<PathType, 4, 4>                  Paths;
    SrcVertexArray                              SrcVertices;
    unsigned                                    LastVertex;
    ArrayPaged<EdgeType, 4, 16>                 Edges;
    ArrayPaged<MonoChainType, 4, 16>            MonoChains;
    ArrayUnsafe<MonoChainType*>                 MonoChainsSorted;
    ArrayPaged<unsigned, 4, 16>                 Scanbeams;
    ChainPtrArray                               ActiveChains;
    ChainPtrArray                               InteriorChains;
    ArrayPaged<unsigned, 4, 16>                 ValidChains;
    ArrayPaged<unsigned, 4, 16>                 InteriorOrder;
    ArrayPaged<IntersectionType, 4, 4>          Intersections;
    ArrayUnsafe<int>                            StyleCounts;
    CoordType                                   LastX;
    CoordType                                   MinX;
    CoordType                                   MinY;
    CoordType                                   MaxX;
    CoordType                                   MaxY;
    ScanChainArray                              ChainsBelow;
    ScanChainArray                              ChainsAbove;
    ArrayPaged<BaseLineType, 4, 4>              BaseLines;
    PendingEndArray                             PendingEnds;
    ArrayPaged<MonotoneType, 4, 16>             Monotones;
    ArrayPaged<MonoVertexType, 4, 16>           MonoVertices;
    MeshVertexArray                             MeshVertices;
    ArrayMatrix<UInt16>                         StyleMatrix;
    ArrayPaged<TessMesh, 4, 4>                  Meshes;
    TriangleArray                               MeshTriangles;
    unsigned                                    MonoStyle;
    unsigned                                    MeshIdx;
    unsigned                                    FactorOneFlag;
    CoordType                                   EdgeAAWidth;
    bool                                        EdgeAAFlag;
    ChainVertexArray                            LeftChain;
    ChainVertexArray                            RightChain;
    ArrayPaged<TmpEdgeAAType, 3, 4>             TmpEdgeFan;
    EdgeFanArray                                EdgeFans;
    ArrayPaged<unsigned, 3, 4>                  StartFan;
    ArrayPaged<unsigned, 3, 4>                  EndFan;
    ArrayPaged<OuterEdgeType, 4, 16>            OuterEdges;
    ArrayPaged<StrokerEdgeType, 4, 16>          StrokerEdges;
    ArrayPaged<MonoVertexType*, 4, 2>           MonoStack;
    ArrayPaged<InnerQuadType, 4, 16>            InnerQuads;
    ArrayPaged<StarVertexType, 4, 16>           StarVertices;
};
}}
namespace Scaleform { namespace Render {
inline bool
Tessellator::cmpOuterEdges(const OuterEdgeType& a, const OuterEdgeType& b)
{
    if (a.edge->cntVer != b.edge->cntVer) return a.edge->cntVer < b.edge->cntVer;
    return a.edge->rayVer < b.edge->rayVer;
}
void Tessellator::emitTriangles()
{
    unsigned i;
    TriangleType tri;
    unsigned meshIdx;
    unsigned style;
    unsigned flags;
    unsigned s1=0, s2=0, s3=0, m1=0, m2=0, m3=0, f1=0, f2=0, f3=0;
    for (i = 0; i < Monotones.GetSize(); ++i)
    {
        const MonotoneType& m = Monotones[i];
        if (m.d.t.numTriangles)
        {
            meshIdx = m.d.t.meshIdx;
            flags = TessStyleOpaque |
                ((m.style == Meshes[meshIdx].Style1) ? TessStyleFactorOne : 0);
            for (unsigned j = 0; j < m.d.t.numTriangles; ++j)
            {
                TriangleType& tri = MeshTriangles.At(meshIdx, m.d.t.startTriangle+j);
                tri.d.m.v1->aaVer = emitVertex(meshIdx, tri.d.m.v1->aaVer, m.style, flags);
                tri.d.m.v2->aaVer = emitVertex(meshIdx, tri.d.m.v2->aaVer, m.style, flags);
                tri.d.m.v3->aaVer = emitVertex(meshIdx, tri.d.m.v3->aaVer, m.style, flags);
                tri.d.t.v1 = verIdx(tri.d.m.v1->aaVer);
                tri.d.t.v2 = verIdx(tri.d.m.v2->aaVer);
                tri.d.t.v3 = verIdx(tri.d.m.v3->aaVer);
            }
        }
    }
    for (i = 0; i < InnerQuads.GetSize(); ++i)
    {
        EdgeAAType* e1  = InnerQuads[i].e1;
        EdgeAAType* e2  = InnerQuads[i].e2;
        s1 = styleIdx(e1->style);
        s2 = styleIdx(e2->style);
        meshIdx = setMesh(s1, s2);
        const TessMesh& mesh = Meshes[meshIdx];
        if (mesh.Style1 && s1 != mesh.Style1)
        {
            Alg::Swap(e1, e2);
            Alg::Swap(s1, s2);
        }
        MonoVertexType* cntVer2 = e1->cntVer;
        MonoVertexType* rayVer2 = e1->rayVer;
        MonoVertexType* cntVer3 = e2->cntVer;
        MonoVertexType* rayVer3 = e2->rayVer;
        unsigned s3 = s1;
        unsigned f3 = 0;
        if (TessStyleIsComplex(mesh.Flags1 ^ mesh.Flags2))
        {
            s3 = s2;
            f3 = TessStyleUseColor2;
        }
        cntVer2->aaVer = emitVertex(meshIdx, cntVer2->aaVer, s1, s3, TessStyleOpaque | TessStyleFactorOne | f3);
        rayVer2->aaVer = emitVertex(meshIdx, rayVer2->aaVer, s1, s3, TessStyleOpaque | TessStyleFactorOne | f3);
        cntVer3->aaVer = emitVertex(meshIdx, cntVer3->aaVer, s2, TessStyleOpaque);
        rayVer3->aaVer = emitVertex(meshIdx, rayVer3->aaVer, s2, TessStyleOpaque);
        tri.d.t.v1 = verIdx(cntVer2->aaVer);
        tri.d.t.v2 = verIdx(rayVer2->aaVer);
        tri.d.t.v3 = verIdx(cntVer3->aaVer);
        MeshTriangles.PushBack(meshIdx, tri);
        tri.d.t.v1 = verIdx(rayVer3->aaVer);
        tri.d.t.v2 = verIdx(cntVer3->aaVer);
        tri.d.t.v3 = verIdx(rayVer2->aaVer);
        MeshTriangles.PushBack(meshIdx, tri);
    }
    Alg::QuickSort(OuterEdges, cmpOuterEdges);
    for (i = 0; i < OuterEdges.GetSize(); ++i)
    {
        OuterEdgeType* e1 = &OuterEdges[i];
        if ((e1->outVer & VisitedFlag) == 0)
        {
            EdgeAAType edgeAA;
            edgeAA.cntVer = e1->edge->rayVer;
            edgeAA.rayVer = e1->edge->cntVer;
            edgeAA.slope  = 0;
            edgeAA.style  = 0;
            OuterEdgeType oppos;
            oppos.edge = &edgeAA;
            oppos.outVer = ~0U;
            unsigned idx = (unsigned)Alg::LowerBound(OuterEdges, oppos, cmpOuterEdges);
            if (idx < OuterEdges.GetSize())
            {
                OuterEdgeType* e2 = &OuterEdges[idx];
                if (e2->edge->cntVer == e1->edge->rayVer)
                {
                    meshIdx = setMesh(style = styleIdx(e1->edge->style));
                    flags   = (style == Meshes[meshIdx].Style1) ? TessStyleFactorOne : 0;
                    MonoVertexType* mv1 = e1->edge->cntVer;
                    MonoVertexType* mv2 = e1->edge->rayVer;
                    unsigned i1 = emitVertex(meshIdx, mv1->aaVer, style, flags | TessStyleOpaque);
                    unsigned i2 = emitVertex(meshIdx, mv2->aaVer, style, flags | TessStyleOpaque);
                    e1->outVer  = emitVertex(meshIdx, e1->outVer, style, flags) | VisitedFlag;
                    e2->outVer  = emitVertex(meshIdx, e2->outVer, style, flags) | VisitedFlag;
                    unsigned i3 = verIdx(e1->outVer);
                    unsigned i4 = verIdx(e2->outVer);
                    tri.d.t.v1 = i1;
                    tri.d.t.v2 = i2;
                    tri.d.t.v3 = i3;
                    MeshTriangles.PushBack(meshIdx, tri);
                    tri.d.t.v1 = i4;
                    tri.d.t.v2 = i3;
                    tri.d.t.v3 = i2;
                    MeshTriangles.PushBack(meshIdx, tri);
                }
            }
        }
    }
    for(i = 0; i < StarVertices.GetSize(); )
    {
        unsigned cntVer = StarVertices[i].cntVer;
        unsigned endStar = i;
        while(++endStar < StarVertices.GetSize() &&
              cntVer == StarVertices[endStar].cntVer) {}
        meshIdx = ~0U;
        if(i+3 == endStar)
        {
            m1 = StarVertices[i+0].starVer;
            m2 = StarVertices[i+1].starVer;
            m3 = StarVertices[i+2].starVer;
            s1 = MeshVertices[m1].Styles[0];
            s2 = MeshVertices[m2].Styles[0];
            s3 = MeshVertices[m3].Styles[0];
            f1 = MeshVertices[m1].Flags;
            f2 = MeshVertices[m2].Flags;
            f3 = MeshVertices[m3].Flags;
            m1 = setMesh(s1, s2);
            m2 = setMesh(s2, s3);
            m3 = setMesh(s3, s1);
            if (m1 == m2 || m1 == m3)
            {
                meshIdx = m1;
            }
            else
            if (m2 == m3)
            {
                meshIdx = m2;
            }
        }
        if (meshIdx != ~0U)
        {
            m1 = StarVertices[i+0].starVer;
            m2 = StarVertices[i+1].starVer;
            m3 = StarVertices[i+2].starVer;
            tri.d.t.v1 = tri.d.t.v2 = tri.d.t.v3 = ~0U;
            if (TessStyleIsComplex(Meshes[meshIdx].Flags1 ^ Meshes[meshIdx].Flags2))
            {
                unsigned c1 = ComplexFlags[s1 >> 5] & (1 << (s1 & 31));
                unsigned c2 = ComplexFlags[s2 >> 5] & (1 << (s2 & 31));
                unsigned c3 = ComplexFlags[s3 >> 5] & (1 << (s3 & 31));
                if (c1) tri.d.t.v1 = emitVertex(meshIdx, m1, s1, c2 ? s3 : s2, f1 | TessStyleUseColor2);
                if (c2) tri.d.t.v2 = emitVertex(meshIdx, m2, s2, c3 ? s1 : s3, f2 | TessStyleUseColor2);
                if (c3) tri.d.t.v3 = emitVertex(meshIdx, m3, s3, c1 ? s2 : s1, f3 | TessStyleUseColor2);
            }
            if (tri.d.t.v1 == ~0U) tri.d.t.v1 = emitVertex(meshIdx, m1, s1, f1);
            if (tri.d.t.v2 == ~0U) tri.d.t.v2 = emitVertex(meshIdx, m2, s2, f2);
            if (tri.d.t.v3 == ~0U) tri.d.t.v3 = emitVertex(meshIdx, m3, s3, f3);
            MeshTriangles.PushBack(meshIdx, tri);
        }
        else
        {
            unsigned i1 = endStar - 1;
            unsigned i2 = i;
            for (; i2 < endStar; ++i2)
            {
                m1 = StarVertices[i1].starVer;
                m2 = StarVertices[i2].starVer;
                s1 = MeshVertices[m1].Styles[0];
                s2 = MeshVertices[m2].Styles[0];
                f1 = MeshVertices[m1].Flags & TessStyleOpaque;
                f2 = MeshVertices[m2].Flags & TessStyleOpaque;
                meshIdx = setMesh(s1, s2);
                const TessMesh& mesh = Meshes[meshIdx];
                if (mesh.Style1 && s1 != mesh.Style1)
                {
                    Alg::Swap(m1, m2);
                    Alg::Swap(s1, s2);
                    Alg::Swap(f1, f2);
                }
                s3 = s1;
                f3 = f1 | TessStyleFactorOne;
                if (TessStyleIsComplex(mesh.Flags1 ^ mesh.Flags2))
                {
                    s3  = s2;
                    f3 |= TessStyleUseColor2;
                }
                tri.d.t.v1 = emitVertex(meshIdx, m1, s1, s3, f3);
                tri.d.t.v2 = emitVertex(meshIdx, m2, s2, f2);
                f3 = ((f1 & f2) & TessStyleOpaque) ? TessStyleOpaque : TessStyleTranslucent;
                if (!TessStyleIsComplex(mesh.Flags1 | mesh.Flags2))
                {
                    s3  = s2;
                    f3 |= TessStyleMixColors;
                }
                else
                {
                    f3 |=  TessStyleFactorHalf | TessStyleUseColor2;
                    f3 &= ~TessStyleFactorOne;
                }
                tri.d.t.v3 = emitVertex(meshIdx, cntVer, s1, s3, f3, true);
                MeshTriangles.PushBack(meshIdx, tri);
                i1 = i2;
            }
        }
        i = endStar;
    }
}
}}
}   // namespace ns_Scaleform_Render_Tessellator_emitTriangles

// @f4 0x14237dcc0  Scaleform/render/Render_Tessellator.cpp:2135
namespace ns_Scaleform_Render_Tessellator_emitVertex {
// src: PC_PDB_2019 0x14237dcc0 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, virtual slots, template arguments)
namespace Scaleform
{
    namespace Render
    {
        class LinearHeap;

        // src: PDB 1.10.155 (members, PushBack, GetSize, operator[], allocPage)
        template <class T, int Bits, int Grow>
        class ArrayPaged
        {
        public:
            void PushBack(const T& value)
            {
                unsigned __int64 page = Size >> Bits;
                if (page >= NumPages)
                {
                    allocPage(page);
                }
                Pages[page][Size & ((1 << Bits) - 1)] = value;
                Size++;
            }

            unsigned __int64 GetSize() const { return Size; }
            T& operator[](unsigned __int64 index) { return Pages[index >> Bits][index & ((1 << Bits) - 1)]; }

            LinearHeap* pHeap;
            unsigned __int64 Size;
            unsigned __int64 NumPages;
            unsigned __int64 MaxPages;
            T** Pages;

        private:
            void allocPage(unsigned __int64 page);
        };

        // src: PDB 1.10.155 (members)
        struct TessVertex
        {
            float x;
            float y;
            unsigned int Idx;
            unsigned short Styles[2];
            unsigned short Flags;
            unsigned short Mesh;
        };

        // src: PDB 1.10.155 (slot 0)
        class TessBase
        {
        public:
            virtual ~TessBase();
        };

        // src: PDB 1.10.155 (base, member, verIdx, emitVertex)
        class Tessellator : public TessBase
        {
        public:
            static unsigned int verIdx(unsigned int v) { return v & 0x0fffffff; }

            uint8_t unknown008[0x310];
            ArrayPaged<TessVertex, 4, 16> MeshVertices;

        private:
            unsigned int emitVertex(unsigned int meshIdx, unsigned int ver, unsigned int style, unsigned int flags);
        };

        unsigned int Tessellator::emitVertex(unsigned int meshIdx, unsigned int ver, unsigned int style, unsigned int flags)
        {
            ver = verIdx(ver);
            TessVertex* vertex = &MeshVertices[ver];
            if (vertex->Idx == ~0U)
            {
                // the vertex's first use
                vertex->Idx = ver;
                vertex->Styles[0] = vertex->Styles[1] = (unsigned short)style;
                vertex->Flags = (unsigned short)flags;
                vertex->Mesh = (unsigned short)meshIdx;
                return ver;
            }

            if (vertex->Mesh == meshIdx && vertex->Styles[0] == style)
            {
                return ver;
            }

            // follow the chain of copies of this vertex
            while (vertex->Idx != ver)
            {
                ver = vertex->Idx;
                vertex = &MeshVertices[ver];
                if (vertex->Mesh == meshIdx && vertex->Styles[0] == style)
                {
                    return ver;
                }
            }

            // none fits: append a copy and link it into the chain
            ver = vertex->Idx = (unsigned int)MeshVertices.GetSize();

            TessVertex v2 = *vertex;
            v2.Idx = ver;
            v2.Styles[0] = v2.Styles[1] = (unsigned short)style;
            v2.Flags = (unsigned short)flags;
            v2.Mesh = (unsigned short)meshIdx;
            MeshVertices.PushBack(v2);
            return ver;
        }
    }
}
}   // namespace ns_Scaleform_Render_Tessellator_emitVertex

// @f4 0x14237de50  Scaleform/render/Render_Tessellator.cpp:2294
namespace ns_Scaleform_Render_Tessellator_emitVertex_bool {
// src: PC_PDB_2019 0x14237de50

namespace Scaleform {
namespace Render {

struct LinearHeap;

struct TessVertex {
	float x;
	float y;
	unsigned int Next;
	unsigned short Style1;
	unsigned short Style2;
	unsigned short Flags;
	unsigned short Mesh;

	bool Matches(unsigned int meshIdx, unsigned int style1, unsigned int style2, unsigned int flags, bool strictStyle) const
	{
		return Mesh == meshIdx && Style1 == style1 && Style2 == style2 && (!strictStyle || Flags == flags);
	}
};

template<class T, int S, int P>
class ArrayPaged {
public:
	LinearHeap* pHeap;
	unsigned __int64 Size;
	unsigned __int64 NumPages;
	unsigned __int64 MaxPages;
	T** Pages;

	T& operator[](unsigned __int64 i) { return Pages[i >> S][i & ((1 << S) - 1)]; }
	void PushBack(const T& v)
	{
		unsigned __int64 page = Size >> S;
		if (page >= NumPages)
			allocPage(page);
		Pages[page][Size & ((1 << S) - 1)] = v;
		++Size;
	}
private:
	void allocPage(unsigned __int64 page);
};

template<class T>
struct ArrayUnsafe {
	LinearHeap* pHeap;
	unsigned __int64 Size;
	T* Array;
};

struct TessBase {
	void* unk00;
};

class Tessellator : public TessBase {
public:
	unsigned int emitVertex(unsigned int meshIdx, unsigned int ver, unsigned int style1, unsigned int style2, unsigned int flags, bool strictStyle);

	struct PathType;
	struct SrcVertexType;
	struct EdgeType;
	struct MonoChainType;
	struct IntersectionType;
	struct ScanChainType;
	struct BaseLineType;
	struct PendingEndType;
	struct MonotoneType;
	struct MonoVertexType;
	enum FillRuleType {
		FillNonZero,
		FillEvenOdd
	};

	LinearHeap* pHeap1;
	LinearHeap* pHeap2;
	FillRuleType FillRule;
	float Epsilon;
	bool HasEpsilon;
	bool StrokerMode;
	bool InvasiveMerge;
	bool HasComplexFill;
	unsigned int VertexLimit;
	ArrayUnsafe<unsigned __int64> ComplexFlags;
	unsigned int MaxStyle;
	ArrayPaged<PathType, 4, 4> Paths;
	ArrayPaged<SrcVertexType, 4, 16> SrcVertices;
	unsigned int LastVertex;
	ArrayPaged<EdgeType, 4, 16> Edges;
	ArrayPaged<MonoChainType, 4, 16> MonoChains;
	ArrayUnsafe<MonoChainType*> MonoChainsSorted;
	ArrayPaged<unsigned int, 4, 16> Scanbeams;
	ArrayPaged<MonoChainType*, 4, 8> ActiveChains;
	ArrayPaged<MonoChainType*, 4, 8> InteriorChains;
	ArrayPaged<unsigned int, 4, 16> ValidChains;
	ArrayPaged<unsigned int, 4, 16> InteriorOrder;
	ArrayPaged<IntersectionType, 4, 4> Intersections;
	ArrayUnsafe<int> StyleCounts;
	float LastX;
	float MinX;
	float MinY;
	float MaxX;
	float MaxY;
	ArrayPaged<ScanChainType, 4, 8> ChainsBelow;
	ArrayPaged<ScanChainType, 4, 8> ChainsAbove;
	ArrayPaged<BaseLineType, 4, 4> BaseLines;
	ArrayPaged<PendingEndType, 4, 4> PendingEnds;
	ArrayPaged<MonotoneType, 4, 16> Monotones;
	ArrayPaged<MonoVertexType, 4, 16> MonoVertices;
	ArrayPaged<TessVertex, 4, 16> MeshVertices;
};

unsigned int Tessellator::emitVertex(unsigned int meshIdx, unsigned int ver, unsigned int style1, unsigned int style2, unsigned int flags, bool strictStyle)
{
	ver &= 0xfffffff;
	TessVertex* v = &MeshVertices[ver];
	unsigned int next = v->Next;
	if (next == 0xffffffff) {
		v->Next = ver;
		v->Style1 = (unsigned short)style1;
		v->Style2 = (unsigned short)style2;
		v->Mesh = (unsigned short)meshIdx;
		v->Flags = (unsigned short)flags;
		return ver;
	}
	if (v->Matches(meshIdx, style1, style2, flags, strictStyle))
		return ver;
	if (next != ver) {
		do {
			next = v->Next;
			v = &MeshVertices[next];
			if (v->Matches(meshIdx, style1, style2, flags, strictStyle))
				return next;
		} while (v->Next != next);
	}
	unsigned __int64 newIdx = MeshVertices.Size;
	v->Next = (unsigned int)newIdx;
	TessVertex v2 = *v;
	v2.Next = (unsigned int)newIdx;
	v2.Style1 = (unsigned short)style1;
	v2.Style2 = (unsigned short)style2;
	v2.Mesh = (unsigned short)meshIdx;
	v2.Flags = (unsigned short)flags;
	MeshVertices.PushBack(v2);
	return (unsigned int)newIdx;
}

}
}
}   // namespace ns_Scaleform_Render_Tessellator_emitVertex_bool

// @f4 0x14237e160  Scaleform/render/Render_Tessellator.cpp:855
namespace ns_Scaleform_Render_Tessellator_growMonotone_MonotoneType {
// src: PC_PDB_2019 0x14237e160

namespace Scaleform {
namespace Render {

template <typename T, int N1, int N2>
struct ArrayPaged {
    void* f00;
    unsigned long long Size;
    unsigned long long NumPages;
    void* f18;
    T** Pages;

private:
    void allocPage(unsigned long long page);

public:
    void PushBack(const T& val) {
        unsigned long long page = Size >> N1;
        if (page >= NumPages) {
            allocPage(page);
        }
        Pages[page][Size & ((1 << N1) - 1)] = val;
        ++Size;
    }

    T& Back() {
        unsigned long long idx = Size - 1;
        return Pages[idx >> N1][idx & ((1 << N1) - 1)];
    }

    T& At(unsigned long long idx) {
        return Pages[idx >> N1][idx & ((1 << N1) - 1)];
    }
};

class Tessellator {
public:
    struct MonoVertexType {
        unsigned int v1;
        unsigned int v2;
        unsigned long long next;
    };

    struct MonotoneType {
        MonoVertexType* start;
        unsigned int lastIdx;
        unsigned int prevIdx1;
        unsigned int prevIdx2;
    };

    char f00[0x2f0];
    ArrayPaged<MonoVertexType, 4, 16> MonoVertices; // 0x2f0

    void growMonotone(MonotoneType* m, unsigned int v);
};

void Tessellator::growMonotone(MonotoneType* m, unsigned int vertex) {
    MonoVertexType mv;
    mv.v1 = vertex;
    mv.v2 = vertex;
    mv.next = 0;
    if (m->start == 0) {
        MonoVertices.PushBack(mv);
        m->start = &MonoVertices.Back();
        m->prevIdx1 = (unsigned int)-1;
        m->prevIdx2 = (unsigned int)-1;
        m->lastIdx = (unsigned int)(MonoVertices.Size - 1);
    } else {
        MonoVertexType& tail = MonoVertices.At(m->lastIdx);
        if (tail.v1 == vertex) {
            return;
        }
        MonoVertices.PushBack(mv);
        tail.next = (unsigned long long)&MonoVertices.Back();
        m->prevIdx2 = m->prevIdx1;
        m->prevIdx1 = m->lastIdx;
        m->lastIdx = (unsigned int)(MonoVertices.Size - 1);
    }
}

}
}
}   // namespace ns_Scaleform_Render_Tessellator_growMonotone_MonotoneType

// @f4 0x14237e570  Scaleform/render/Render_Tessellator.cpp:926
namespace ns_Scaleform_Render_Tessellator_growMonotone_ScanChainType {
namespace Scaleform
{
namespace Render
{

class LinearHeap;

template <class T>
class ArrayUnsafe
{
public:
    LinearHeap* pHeap;
    size_t Size;
    T* Data;
};

template <class T, int PageShift, int PtrPoolInc>
class ArrayPaged
{
public:
    enum
    {
        PageSize = 1 << PageShift,
        PageMask = PageSize - 1
    };

    size_t GetSize() const { return Size; }

    T& At(size_t i)
    {
        return Pages[i >> PageShift][i & PageMask];
    }

    const T& At(size_t i) const
    {
        return Pages[i >> PageShift][i & PageMask];
    }

    T& operator[](size_t i) { return At(i); }
    const T& operator[](size_t i) const { return At(i); }

    T& Back() { return At(Size - 1); }

    void PushBack(const T& val)
    {
        size_t np = Size >> PageShift;
        if (np >= NumPages)
            allocPage(np);
        Pages[np][Size & PageMask] = val;
        ++Size;
    }

    LinearHeap* pHeap;
    size_t Size;
    size_t NumPages;
    size_t MaxPages;
    T** Pages;

private:
    void allocPage(size_t nb);
};

struct TessVertex
{
    float x;
    float y;
    unsigned int idx;
    unsigned short styles[2];
    unsigned short flags;
    unsigned short mesh;
};

class TessBase
{
public:
    virtual ~TessBase();
};

class Tessellator : public TessBase
{
public:
    enum FillRuleType
    {
        FillNonZero = 0,
        FillEvenOdd = 1
    };

    enum VertexFlags
    {
        VertexIndexMask = 0x0FFFFFFFU,
        LeftChainFlag = 0x80000000U
    };

    struct PathType;
    struct SrcVertexType;
    struct EdgeType;
    struct MonoChainType;
    struct IntersectionType;
    struct BaseLineType;

    struct PendingEndType
    {
        float y;
        unsigned int chain;
        unsigned int flags;
        unsigned int vertex;
    };

    struct MonoVertexType
    {
        unsigned int vertex;
        unsigned int flags;
        MonoVertexType* next;
    };

    struct MonotoneType
    {
        MonoVertexType* start;
        unsigned int lastVertex;
        unsigned int prevVertex1;
        unsigned int prevVertex2;
        PendingEndType* pending;
    };

    struct ScanChainType
    {
        MonoChainType* chain;
        MonotoneType* monotone;
        unsigned int vertex;
    };

private:
    void growMonotone(ScanChainType* scan, unsigned int vertex);
    void connectPendingToLeft(ScanChainType* scan, unsigned int vertex);
    void connectPendingToRight(ScanChainType* scan, unsigned int vertex);

    LinearHeap* pHeap1;
    LinearHeap* pHeap2;
    FillRuleType FillRule;
    float Epsilon;
    bool HasEpsilon;
    bool StrokerMode;
    bool InvasiveMerge;
    bool HasComplexFill;
    unsigned int VertexLimit;
    ArrayUnsafe<unsigned long> ComplexFlags;
    unsigned int MaxStyle;
    ArrayPaged<PathType, 4, 4> Paths;
    ArrayPaged<SrcVertexType, 4, 16> SrcVertices;
    unsigned int LastVertex;
    ArrayPaged<EdgeType, 4, 16> Edges;
    ArrayPaged<MonoChainType, 4, 16> MonoChains;
    ArrayUnsafe<MonoChainType*> MonoChainsSorted;
    ArrayPaged<unsigned int, 4, 16> Scanbeams;
    ArrayPaged<MonoChainType*, 4, 8> ActiveChains;
    ArrayPaged<MonoChainType*, 4, 8> InteriorChains;
    ArrayPaged<unsigned int, 4, 16> ValidChains;
    ArrayPaged<unsigned int, 4, 16> InteriorOrder;
    ArrayPaged<IntersectionType, 4, 4> Intersections;
    ArrayUnsafe<int> StyleCounts;
    float LastX;
    float MinX;
    float MinY;
    float MaxX;
    float MaxY;
    ArrayPaged<ScanChainType, 4, 8> ChainsBelow;
    ArrayPaged<ScanChainType, 4, 8> ChainsAbove;
    ArrayPaged<BaseLineType, 4, 4> BaseLines;
    ArrayPaged<PendingEndType, 4, 4> PendingEnds;
    ArrayPaged<MonotoneType, 4, 16> Monotones;
    ArrayPaged<MonoVertexType, 4, 16> MonoVertices;
    ArrayPaged<TessVertex, 4, 16> MeshVertices;
};

}
}

// src: PC_PDB_2019 0x14237e570
void Scaleform::Render::Tessellator::growMonotone(
    Scaleform::Render::Tessellator::ScanChainType* scan,
    unsigned int vertex)
{
    if (scan && scan->monotone) {
        MonotoneType* m = scan->monotone;
        if (m->pending) {
            if (m->pending->y == MeshVertices[vertex & VertexIndexMask].y) {
                m->pending->vertex = vertex & VertexIndexMask;
                return;
            }
            if (vertex & LeftChainFlag)
                connectPendingToLeft(scan, vertex);
            else
                connectPendingToRight(scan, vertex);
            return;
        }

        MonoVertexType v;
        v.vertex = vertex;
        v.flags = vertex;
        v.next = 0;

        if (m->start == 0) {
            MonoVertices.PushBack(v);
            m->start = &MonoVertices.Back();
            m->prevVertex1 = ~0U;
            m->prevVertex2 = ~0U;
            m->lastVertex = static_cast<unsigned int>(MonoVertices.GetSize() - 1);
        } else {
            MonoVertexType* last = &MonoVertices[m->lastVertex];
            if (last->vertex != vertex) {
                MonoVertices.PushBack(v);
                last->next = &MonoVertices.Back();
                m->prevVertex2 = m->prevVertex1;
                m->prevVertex1 = m->lastVertex;
                m->lastVertex = static_cast<unsigned int>(MonoVertices.GetSize() - 1);
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_Tessellator_growMonotone_ScanChainType

// @f4 0x14237e810  Scaleform/render/Render_Tessellator.cpp:1878
namespace ns_Scaleform_Render_Tessellator_monotonize {
namespace Scaleform {
namespace Render {

struct LinearHeap;

template <typename T>
struct ArrayPaged
{
    LinearHeap* pHeap;
    uint64_t Size;
    uint64_t NumPages;
    uint64_t Reserved;
    T** Pages;
};

template <typename T>
struct ArrayUnsafe
{
    LinearHeap* pHeap;
    uint64_t Size;
    T* Array;
};

struct PathType
{
    uint64_t first;
    uint64_t second;
};

struct SrcVertexType
{
    float x;
    float y;
};

struct MonoChainType
{
    uint32_t unk0;
    uint32_t unk4;
    float ySort;
    uint32_t unk12;
    uint32_t unk16;
    uint16_t unk20;
    uint8_t flags;
    uint8_t unk23;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk32;
    uint32_t unk36;
    uint32_t unk40;
};

struct TessBase
{
    void* vtable;
};

struct Tessellator : TessBase // src: PC_PDB_2019 0x14237e810
{
    LinearHeap* pHeap1;
    LinearHeap* pHeap2;
    int32_t FillRule;
    float Epsilon;
    bool HasEpsilon;
    bool StrokerMode;
    bool InvasiveMerge;
    bool HasComplexFill;
    uint32_t VertexLimit;
    ArrayUnsafe<uint32_t> ComplexFlags;
    uint32_t MaxStyle;
    ArrayPaged<PathType> Paths;
    ArrayPaged<SrcVertexType> SrcVertices;
    uint32_t LastVertex;
    ArrayPaged<uint32_t> Edges;
    ArrayPaged<MonoChainType> MonoChains;
    ArrayUnsafe<MonoChainType*> MonoChainsSorted;
    ArrayPaged<uint32_t> Scanbeams;
    ArrayPaged<MonoChainType*> ActiveChains;
    ArrayPaged<MonoChainType*> InteriorChains;
    ArrayPaged<uint32_t> ValidChains;
    ArrayPaged<uint32_t> InteriorOrder;
    ArrayPaged<uint32_t> Intersections;
    ArrayUnsafe<int32_t> StyleCounts;
    float LastX;
    float MinX;
    float MinY;
    float MaxX;
    float MaxY;
    ArrayPaged<uint32_t> ChainsBelow;
    ArrayPaged<uint32_t> ChainsAbove;
    ArrayPaged<uint32_t> BaseLines;
    ArrayPaged<uint32_t> PendingEnds;
    ArrayPaged<uint32_t> Monotones;
    ArrayPaged<uint32_t> MonoVertices;
    ArrayPaged<uint32_t> MeshVertices;
    ArrayUnsafe<uint16_t> StyleMatrix;
    ArrayPaged<uint32_t> Meshes;
    struct ArrayJagged
    {
        uint64_t first;
        uint64_t second;
        uint64_t third;
        uint64_t fourth;
    } MeshTriangles;
    uint32_t MonoStyle;
    uint32_t MeshIdx;
    uint32_t FactorOneFlag;
    float EdgeAAWidth;
    bool EdgeAAFlag;
    float IntersectionEpsilon;
    ArrayPaged<uint32_t> LeftChain;
    ArrayPaged<uint32_t> RightChain;
    ArrayPaged<uint32_t> TmpEdgeFan;
    ArrayUnsafe<uint32_t> EdgeFans;
    ArrayPaged<uint32_t> StartFan;
    ArrayPaged<uint32_t> EndFan;
    ArrayPaged<uint32_t> OuterEdges;
    ArrayPaged<uint32_t> StrokerEdges;
    ArrayPaged<uint32_t> MonoStack;
    ArrayPaged<uint32_t> InnerQuads;
    ArrayPaged<uint32_t> StarVertices;
    int32_t FakeVar;

private:
    void monotonize();
};

} // namespace Render
} // namespace Scaleform

using Scaleform::Render::ArrayPaged;
using Scaleform::Render::ArrayUnsafe;
using Scaleform::Render::LinearHeap;
using Scaleform::Render::MonoChainType;
using Scaleform::Render::PathType;
using Scaleform::Render::SrcVertexType;
using Scaleform::Render::Tessellator;

extern "C" {
void* Scaleform_Render_LinearHeap_Alloc(LinearHeap*, uint64_t);
void Scaleform_Alg_QuickSortSliced_uint_CmpScanbeams(ArrayPaged<uint32_t>*, int, uint64_t, ArrayPaged<SrcVertexType>*);
void Scaleform_Alg_QuickSortSliced_ArrayUnsafe(ArrayUnsafe<MonoChainType*>*, int, uint64_t, bool (*)(const MonoChainType*, const MonoChainType*));
void Scaleform_Render_ArrayUnsafe_int_Resize(ArrayUnsafe<int32_t>*, int);
void Scaleform_Render_ArrayPaged_unsigned_int_4_16_allocPage(ArrayPaged<uint32_t>*, uint64_t);
void Scaleform_Render_Tessellator_decomposePath(Tessellator*, PathType*);
uint32_t Scaleform_Render_Tessellator_nextScanbeam(Tessellator*, float, float, uint32_t, uint32_t);
void Scaleform_Render_Tessellator_perceiveStyles(Tessellator*, ArrayPaged<MonoChainType*>*);
void Scaleform_Render_Tessellator_processInterior(Tessellator*, float, float, uint32_t);
void Scaleform_Render_Tessellator_sweepScanbeam(Tessellator*, ArrayPaged<MonoChainType*>*, float);
void memset_2(void*, int, uint64_t);
void memcpy_2(void*, const void*, uint64_t);
}
void Scaleform_Render_Tessellator_cmpMonoChains();

// src: PC_PDB_2019 0x14237e810
void Tessellator::monotonize()
{
    if (SrcVertices.Size != 0)
    {
        Scaleform_Render_ArrayUnsafe_int_Resize(&StyleCounts, MaxStyle + 1);
        for (uint64_t i = 0; i < SrcVertices.Size; ++i)
        {
            ArrayPaged<uint32_t>* scanbeams = &Scanbeams;
            uint64_t pageIndex = scanbeams->Size >> 4;
            if (pageIndex >= scanbeams->NumPages)
                Scaleform_Render_ArrayPaged_unsigned_int_4_16_allocPage(scanbeams, scanbeams->Size >> 4);
            scanbeams->Pages[pageIndex][scanbeams->Size & 0xF] = static_cast<uint32_t>(i);
            ++scanbeams->Size;
        }

        Scaleform_Alg_QuickSortSliced_uint_CmpScanbeams(&Scanbeams, 0, Scanbeams.Size, &SrcVertices);

        uint64_t scanIndex = 0;
        uint64_t writeIndex = 0;
        float previousY = -1.0e30f;
        uint32_t** scanbeamPages;
        for (; scanIndex < Scanbeams.Size; ++scanIndex)
        {
            scanbeamPages = Scanbeams.Pages;
            int64_t vertexOffset = scanbeamPages[scanIndex >> 4][scanIndex & 0xF] & 0xF;
            SrcVertexType* vertexPage = SrcVertices.Pages[
                static_cast<uint64_t>(scanbeamPages[scanIndex >> 4][scanIndex & 0xF]) >> 4];
            if (static_cast<float>(vertexPage[vertexOffset].y - previousY) >
                static_cast<float>(static_cast<float>(fabs(static_cast<double>(vertexPage[vertexOffset].y))) * Epsilon))
            {
                uint64_t outputPage = writeIndex >> 4;
                uint64_t outputOffset = writeIndex++ & 0xF;
                scanbeamPages[outputPage][outputOffset] = scanbeamPages[scanIndex >> 4][scanIndex & 0xF];
                previousY = vertexPage[vertexOffset].y;
            }
            else
            {
                vertexPage[vertexOffset].y = previousY;
            }
        }

        if (writeIndex < Scanbeams.Size)
            Scanbeams.Size = writeIndex;

        for (uint64_t pathIndex = 0; pathIndex < Paths.Size; ++pathIndex)
            Scaleform_Render_Tessellator_decomposePath(this, &Paths.Pages[pathIndex >> 4][pathIndex & 0xF]);

        ArrayUnsafe<MonoChainType*>* sortedChains = &MonoChainsSorted;
        uint64_t chainSize = MonoChains.Size;
        if (chainSize > sortedChains->Size)
        {
            void* newArray = Scaleform_Render_LinearHeap_Alloc(sortedChains->pHeap, 8 * chainSize);
            memset_2(newArray, 0, 8 * chainSize);
            MonoChainType** oldArray = sortedChains->Array;
            if (oldArray != nullptr)
            {
                uint64_t oldSize = sortedChains->Size;
                if (oldSize != 0)
                    memcpy_2(newArray, oldArray, 8 * oldSize);
            }
            sortedChains->Array = static_cast<MonoChainType**>(newArray);
        }

        uint64_t chainIndex = 0;
        uint64_t chainPage = 0;
        uint64_t chainOffset = 0;
        for (sortedChains->Size = chainSize;
             chainIndex < MonoChains.Size;
             MonoChainsSorted.Array[chainIndex - 1] = &MonoChains.Pages[chainPage][chainOffset])
        {
            chainPage = chainIndex >> 4;
            chainOffset = chainIndex++ & 0xF;
        }

        Scaleform_Alg_QuickSortSliced_ArrayUnsafe(sortedChains, 0, sortedChains->Size,
                      reinterpret_cast<bool (*)(const MonoChainType*, const MonoChainType*)>(&Scaleform_Render_Tessellator_cmpMonoChains));

        uint32_t scanbeamIndex = 0;
        uint32_t chainCount = 0;
        uint32_t firstVertex = Scanbeams.Pages[0][0];
        float nextY = SrcVertices.Pages[firstVertex >> 4][firstVertex & 0xF].y;
        float scanY = nextY;
        uint64_t scanbeamSize = Scanbeams.Size;
        if (scanbeamSize != 0)
        {
            uint64_t sortedChainIndex = 0;
            do
            {
                if (++scanbeamIndex < scanbeamSize)
                {
                    uint32_t vertexIndex = Scanbeams.Pages[scanbeamIndex >> 4][scanbeamIndex & 0xF];
                    nextY = SrcVertices.Pages[vertexIndex >> 4][vertexIndex & 0xF].y;
                }

                uint32_t firstChain = chainCount;
                uint64_t sortedSize = MonoChainsSorted.Size;
                while (sortedChainIndex < sortedSize &&
                       scanY >= MonoChainsSorted.Array[sortedChainIndex]->ySort)
                {
                    sortedChainIndex = ++chainCount;
                }

                uint32_t scanbeamResult = Scaleform_Render_Tessellator_nextScanbeam(this, scanY, nextY, firstChain, chainCount - firstChain);
                if (Intersections.Size != 0)
                {
                    Scaleform_Render_Tessellator_processInterior(this, scanY, nextY, scanbeamResult);
                }
                else
                {
                    if (scanbeamResult != 0)
                        Scaleform_Render_Tessellator_perceiveStyles(this, &ActiveChains);
                    Scaleform_Render_Tessellator_sweepScanbeam(this, &ActiveChains, scanY);
                }

                if ((scanbeamResult & 2) != 0)
                {
                    uint64_t activeIndex = 0;
                    uint64_t activeWriteIndex = 0;
                    for (; activeIndex < ActiveChains.Size; ++activeIndex)
                    {
                        MonoChainType* chain = ActiveChains.Pages[activeIndex >> 4][activeIndex & 0xF];
                        if ((chain->flags & 2) == 0)
                        {
                            ActiveChains.Pages[activeWriteIndex >> 4][activeWriteIndex & 0xF] = chain;
                            ++activeWriteIndex;
                        }
                    }
                    if (activeWriteIndex < ActiveChains.Size)
                        ActiveChains.Size = activeWriteIndex;
                }

                scanbeamSize = Scanbeams.Size;
                scanY = nextY;
            } while (scanbeamIndex < scanbeamSize);
        }
    }
}
}   // namespace ns_Scaleform_Render_Tessellator_monotonize

// @f4 0x14237ec40  Scaleform/render/Render_Tessellator.cpp:3058
namespace ns_Scaleform_Render_Tessellator_moveVertexAA {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Tessellator.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14237ec40
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
}
namespace Scaleform { namespace Render {
typedef float CoordType;
}}
namespace Scaleform { namespace Render {
class LinearHeap
{
};
template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayPaged
{
private:
    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};
template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayJagged
{
    struct ArrayType
    {
    };
private:
    LinearHeap* pHeap;
    ArrayType*  Arrays;
    UPInt       NumArrays;
    UPInt       MaxArrays;
};
template<class T> class ArrayUnsafe
{
private:
    LinearHeap* pHeap;
    UPInt       Size;
    T*          Array;
};
template<class T> class ArrayMatrix
{
private:
    LinearHeap* pHeap;
    UPInt       Size;
    T*          Array;
};
}}
namespace Scaleform { namespace Render {
struct TessMesh
{
};
struct TessVertex
{
    CoordType x, y;
};
class TessBase
{
public:
    virtual unsigned    GetVertices(TessMesh* mesh, TessVertex* vertices, unsigned num) const = 0;
};
}}
namespace Scaleform { namespace Render {
class Tessellator : public TessBase
{
public:
    enum FillRuleType
    {
        FillNonZero,
        FillEvenOdd,
        FillStroker
    };
    struct SrcVertexType
    {
    };
    struct MonoVertexType
    {
    };
    struct TriangleType
    {
    };
private:
    struct PathType
    {
    };
    struct EdgeType
    {
    };
    struct MonoChainType
    {
    };
    struct IntersectionType
    {
    };
    struct BaseLineType
    {
    };
    struct MonotoneType
    {
    };
    struct ScanChainType
    {
    };
    struct PendingEndType
    {
    };
private:
    typedef ArrayPaged<SrcVertexType, 4, 16>   SrcVertexArray;
    typedef ArrayPaged<TessVertex, 4, 16>      MeshVertexArray;
    typedef ArrayPaged<MonoChainType*, 4, 8>   ChainPtrArray;
    typedef ArrayPaged<ScanChainType, 4, 8>    ScanChainArray;
    typedef ArrayPaged<PendingEndType, 4, 4>   PendingEndArray;
    typedef ArrayJagged<TriangleType, 4, 16>   TriangleArray;
    void moveVertexAA(const TessVertex& refVer, TessVertex* aaVer,
                      const TessVertex& v2, const TessVertex& v3);
    LinearHeap*                                 pHeap1;
    LinearHeap*                                 pHeap2;
    FillRuleType                                FillRule;
    CoordType                                   Epsilon;
    bool                                        HasEpsilon;
    ArrayUnsafe<UInt32>                         ComplexFlags;
    unsigned                                    MaxStyle;
    ArrayPaged<PathType, 4, 4>                  Paths;
    SrcVertexArray                              SrcVertices;
    unsigned                                    LastVertex;
    ArrayPaged<EdgeType, 4, 16>                 Edges;
    ArrayPaged<MonoChainType, 4, 16>            MonoChains;
    ArrayUnsafe<MonoChainType*>                 MonoChainsSorted;
    ArrayPaged<unsigned, 4, 16>                 Scanbeams;
    ChainPtrArray                               ActiveChains;
    ChainPtrArray                               InteriorChains;
    ArrayPaged<unsigned, 4, 16>                 ValidChains;
    ArrayPaged<unsigned, 4, 16>                 InteriorOrder;
    ArrayPaged<IntersectionType, 4, 4>          Intersections;
    ArrayUnsafe<int>                            StyleCounts;
    CoordType                                   LastX;
    CoordType                                   MinX;
    CoordType                                   MinY;
    CoordType                                   MaxX;
    CoordType                                   MaxY;
    ScanChainArray                              ChainsBelow;
    ScanChainArray                              ChainsAbove;
    ArrayPaged<BaseLineType, 4, 4>              BaseLines;
    PendingEndArray                             PendingEnds;
    ArrayPaged<MonotoneType, 4, 16>             Monotones;
    ArrayPaged<MonoVertexType, 4, 16>           MonoVertices;
    MeshVertexArray                             MeshVertices;
    ArrayMatrix<UInt16>                         StyleMatrix;
    ArrayPaged<TessMesh, 4, 4>                  Meshes;
    TriangleArray                               MeshTriangles;
    unsigned                                    MonoStyle;
    unsigned                                    MeshIdx;
    unsigned                                    FactorOneFlag;
    CoordType                                   EdgeAAWidth;
    bool                                        EdgeAAFlag;
    CoordType                                   IntersectionEpsilon;
};
}}
namespace Scaleform { namespace Render {
template<class V1, class V2, class V3, class V4>
inline static bool TessIntersection(const V1& v1, const V2& v2,
                                       const V3& v3, const V4& v4,
                                       CoordType* x, CoordType* y,
                                       CoordType epsilon)
{
    CoordType nom = (v1.y-v3.y) * (v4.x-v3.x) - (v1.x-v3.x) * (v4.y-v3.y);
    CoordType den = (v2.x-v1.x) * (v4.y-v3.y) - (v2.y-v1.y) * (v4.x-v3.x);
    if(fabs(den) < epsilon)
    {
        return false;
    }
    CoordType k = nom / den;
    if(k <= 0 || k >= 1)
    {
        return false;
    }
    *x = v1.x + k * (v2.x-v1.x);
    *y = v1.y + k * (v2.y-v1.y);
    return true;
}
void Tessellator::moveVertexAA(const TessVertex& refVer, TessVertex* aaVer,
                               const TessVertex& v2, const TessVertex& v3)
{
    CoordType x, y;
    CoordType epsilon = (fabsf(refVer.x - aaVer->x) +
                         fabsf(refVer.y - aaVer->y) +
                         fabsf(v2.x     - v3.x) +
                         fabsf(v2.y     - v3.y)) * IntersectionEpsilon;
    if(TessIntersection(refVer, *aaVer, v2, v3, &x, &y, epsilon))
    {
        aaVer->x = x + (refVer.x - x) * 0.125f;
        aaVer->y = y + (refVer.y - y) * 0.125f;
    }
    else
    {
        aaVer->x = refVer.x;
        aaVer->y = refVer.y;
    }
}
}}
}   // namespace ns_Scaleform_Render_Tessellator_moveVertexAA

// @f4 0x14237ee30  Scaleform/render/Render_Tessellator.cpp:1500
namespace ns_Scaleform_Render_Tessellator_nextChainInBundle {
struct Tessellator {
    uint8_t unk00[0x230];
    uint64_t unk230;
    uint8_t unk238[0x10];
    uint64_t* unk248;
    uint8_t unk250[8];
    uint64_t unk258;
    uint8_t unk260[0x10];
    uint64_t* unk270;
};

struct Entry {
    uint8_t unk00[0x10];
    uint32_t unk10;
};

extern "C" uint32_t Scaleform_Render_Tessellator_nextChainInBundle(Tessellator* self, uint32_t below, uint32_t above, uint32_t vertex)
{
    Entry* r10 = nullptr;
    Entry* r11 = nullptr;
    uint32_t ebx = below;
    if (static_cast<uint64_t>(ebx) < self->unk230) {
        uint64_t* rax = self->unk248;
        uint64_t rdx = static_cast<uint64_t>(ebx) >> 4;
        ebx &= 0xf;
        rax = reinterpret_cast<uint64_t*>(rax[rdx]);
        uint64_t rcx = static_cast<uint64_t>(ebx) * 3;
        r10 = reinterpret_cast<Entry*>(reinterpret_cast<uint8_t*>(rax) + rcx * 8);
    }
    uint32_t ecx = above;
    if (static_cast<uint64_t>(ecx) < self->unk258) {
        uint64_t* rax = self->unk270;
        uint64_t rdx = static_cast<uint64_t>(ecx) >> 4;
        ecx &= 0xf;
        rax = reinterpret_cast<uint64_t*>(rax[rdx]);
        uint64_t rcx = static_cast<uint64_t>(ecx) * 3;
        r11 = reinterpret_cast<Entry*>(reinterpret_cast<uint8_t*>(rax) + rcx * 8);
    }
    if (r10 != nullptr) {
        if (r11 != nullptr) {
            if (r10->unk10 == r11->unk10) {
                return 0;
            }
        }
    }
    if (r11 != nullptr) {
        if (r11->unk10 == vertex) {
            return 2;
        }
    }
    if (r10 != nullptr) {
        if (r10->unk10 == vertex) {
            return 3;
        }
    }
    return 0;
}
}   // namespace ns_Scaleform_Render_Tessellator_nextChainInBundle

// @f4 0x14237eef0  Scaleform/render/Render_Tessellator.cpp:556
namespace ns_Scaleform_Render_Tessellator_nextScanbeam {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Tessellator.cpp, Tessellator::nextScanbeam
// src: PC_PDB_2019 0x14237eef0

extern "C" double fabs(double);

namespace Scaleform {

typedef size_t UPInt;
typedef __int64 SPInt;
typedef unsigned short UInt16;
typedef short SInt16;

namespace Render {

typedef float CoordType;

inline float fabsf(float v) { return (float)fabs(v); }

class LinearHeap
{
public:
    void* Alloc(UPInt size);
};

template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayPaged
{
public:
    enum PageScale_e
    {
        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };

    typedef T ValueType;

    void PushBack(const T& val)
    {
        *dataPtr() = val;
        ++Size;
    }

    void Clear() { Size = 0; }

    UPInt GetSize() const
    {
        return Size;
    }

    const T& operator [] (UPInt i) const
    {
        return Pages[i >> PageShift][i & PageMask];
    }

    T& operator [] (UPInt i)
    {
        return Pages[i >> PageShift][i & PageMask];
    }

private:
    ArrayPaged(const ArrayPaged<T,PageSh,PtrPoolInc>& v);
    const ArrayPaged<T,PageSh,PtrPoolInc>& operator = (const ArrayPaged<T,PageSh,PtrPoolInc>& v);

    void allocPage(UPInt nb)
    {
        if(nb >= MaxPages)
        {
            if(Pages)
            {
                T** newPages = (T**)pHeap->Alloc((MaxPages * 2) * sizeof(T*));
                memcpy(newPages, Pages, NumPages * sizeof(T*));
                Pages = newPages;
                MaxPages *= 2;
            }
            else
            {
                Pages = (T**)pHeap->Alloc((MaxPages = PtrPoolInc) * sizeof(T*));
            }
        }
        Pages[nb] = (T*)pHeap->Alloc(PageSize * sizeof(T));
        NumPages++;
    }

    T* dataPtr()
    {
        UPInt nb = Size >> PageShift;
        if(nb >= NumPages)
        {
            allocPage(nb);
        }
        return Pages[nb] + (Size & PageMask);
    }

    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};

template<class T> class ArrayUnsafe
{
public:
    const T& operator [] (UPInt i) const { return Data[i]; }
          T& operator [] (UPInt i)       { return Data[i]; }
private:
    UPInt Size;
    UPInt Reserved;
    T*    Data;
};

}

namespace Alg {
template <typename T> inline void Swap(T &a, T &b) { T temp(a); a = b; b = temp; }
template<class Array, class Less>
void InsertionSortSliced(Array& arr, UPInt start, UPInt end, Less less);

template<class Array, class Less>
void InsertionSort(Array& arr, Less less)
{
    InsertionSortSliced(arr, 0, arr.GetSize(), less);
}
}

namespace Render {

class TessBase
{
public:
    virtual ~TessBase();
};

class Tessellator : public TessBase
{
public:
    struct SrcVertexType
    {
        CoordType x, y;
    };

    enum EdgeFlags_e
    {
        EndChainFlag    = 1 << 1,
        VisibleChain    = 1 << 2,
        EventFlag       = 1 << 3,
        HasIntersection = 1 << 4
    };

    enum ScanbeamFlags_e
    {
        InsertEdgesFlag = 1,
        RemoveEdgesFlag = 2
    };

    struct EdgeType
    {
        unsigned  lower;
        CoordType slope;
    };

    struct MonoChainType
    {
        unsigned    edge;
        unsigned    end;
        CoordType   ySort;
        CoordType   xb;
        CoordType   xt;
        SInt16      dir;
        UInt16      flags;
        UInt16      leftStyle;
        UInt16      rightStyle;
        UInt16      leftBelow;
        UInt16      leftAbove;
        UInt16      rightBelow;
        UInt16      rightAbove;
        unsigned    posIntr;
        unsigned    posScan;
    };

    struct IntersectionType
    {
        unsigned  pos1;
        unsigned  pos2;
        CoordType y;
    };

    typedef ArrayPaged<MonoChainType*, 4, 8>   ChainPtrArray;

private:
    static inline bool cmpActiveChains(const MonoChainType* a, const MonoChainType* b);
    static bool cmpIntersectionY(const IntersectionType& a, const IntersectionType& b);
    void setupIntersections();
    inline CoordType calcX(const EdgeType* edge, CoordType y) const;

public:
    unsigned nextScanbeam(CoordType yb, CoordType yt, unsigned startMc, unsigned numMc);

private:
    LinearHeap*                             pHeap1;
    LinearHeap*                             pHeap2;
    int                                     FillRule;
    CoordType                               Epsilon;
    bool                                    HasEpsilon;
    char                                    Pad1[0x70 - 0x21];
    ArrayPaged<SrcVertexType, 4, 16>        SrcVertices;
    char                                    Pad2[0xa0 - 0x98];
    ArrayPaged<EdgeType, 4, 16>             Edges;
    char                                    Pad3[0xf0 - 0xc8];
    ArrayUnsafe<MonoChainType*>             MonoChainsSorted;
    char                                    Pad4[0x130 - 0x108];
    ChainPtrArray                           ActiveChains;
    char                                    Pad5[0x180 - 0x158];
    ArrayPaged<unsigned, 4, 16>             ValidChains;
    char                                    Pad6[0x1d0 - 0x1a8];
    ArrayPaged<IntersectionType, 4, 4>      Intersections;
};

inline CoordType Tessellator::calcX(const EdgeType* edge, CoordType y) const
{
    const SrcVertexType& lower = SrcVertices[edge->lower];
    return lower.x + (y - lower.y) * edge->slope;
}

inline bool Tessellator::cmpActiveChains(const MonoChainType* a, const MonoChainType* b)
{
    if(a->xb != b->xb) return a->xb < b->xb;
    return a->xt < b->xt;
}

unsigned Tessellator::nextScanbeam(CoordType yb, CoordType yt,
                                   unsigned startMc, unsigned numMc)
{
    UPInt i, j;
    MonoChainType* mc;
    const SrcVertexType* lower;
    const SrcVertexType* upper;
    unsigned retFlags = 0;

    if(numMc) retFlags = InsertEdgesFlag;

    EdgeType* edge;
    ValidChains.Clear();
    for(i = 0; i < ActiveChains.GetSize(); ++i)
    {
        mc = ActiveChains[i];

        mc->flags &= ~EventFlag;

        edge = &Edges[mc->edge];
        if(SrcVertices[edge->lower+mc->dir].y == yb)
        {
            if(mc->edge < mc->end)
            {
                edge     = &Edges[++mc->edge];
                lower    = &SrcVertices[edge->lower];
                upper    = &SrcVertices[edge->lower+mc->dir];
                mc->xb   = lower->x;
                mc->xt   = (upper->y == yt) ? upper->x : calcX(edge, yt);
                ValidChains.PushBack((unsigned)i);
            }
            else
            {
                mc->xb     = mc->xt;
                mc->flags |= EndChainFlag;
                retFlags  |= RemoveEdgesFlag;
            }
            mc->flags |= EventFlag;
        }
        else
        {
            lower  = &SrcVertices[edge->lower];
            upper  = &SrcVertices[edge->lower+mc->dir];
            mc->xb = mc->xt;
            mc->xt = (upper->y == yt) ? upper->x : calcX(edge, yt);
            ValidChains.PushBack((unsigned)i);
        }
    }

    if (numMc)
    {
        for(i = 0; i < numMc; ++i)
        {
            mc        = MonoChainsSorted[startMc+i];
            edge      = &Edges[mc->edge];
            lower     = &SrcVertices[edge->lower];
            upper     = &SrcVertices[edge->lower+mc->dir];
            mc->xb    = lower->x;
            mc->flags = EventFlag;
            mc->xt    = (upper->y == yt) ? upper->x : calcX(edge, yt);
            ActiveChains.PushBack(0);
        }

        i = ActiveChains.GetSize();
        j = ActiveChains.GetSize() - numMc;
        while(numMc)
        {
            if (j == 0 ||
                cmpActiveChains(ActiveChains[j-1], MonoChainsSorted[startMc+numMc-1]))
            {
                ActiveChains[--i] = MonoChainsSorted[startMc + (--numMc)];
            }
            else
            {
                ActiveChains[--i] = ActiveChains[--j];
            }
        }
    }

    Intersections.Clear();

    if(retFlags & InsertEdgesFlag)
    {
        ValidChains.Clear();
        for(i = 0; i < ActiveChains.GetSize(); ++i)
        {
            if((ActiveChains[i]->flags & EndChainFlag) == 0)
            {
                ValidChains.PushBack((unsigned)i);
            }
        }
    }

    CoordType height = yt - yb;
    IntersectionType intr;
    for(i = 1; i < ValidChains.GetSize(); ++i)
    {
        SPInt j;
        for(j = i - 1; j >= 0; --j)
        {
            MonoChainType* mc1 = ActiveChains[ValidChains[j  ]];
            MonoChainType* mc2 = ActiveChains[ValidChains[j+1]];

            if(mc1->xt <= mc2->xt) break;

            if(Intersections.GetSize() == 0)
            {
                setupIntersections();
            }

            CoordType nom = mc1->xb - mc2->xb;
            CoordType den = mc2->xt - mc2->xb - mc1->xt + mc1->xb;

            intr.pos1 = mc1->posIntr;
            intr.pos2 = mc2->posIntr;
            intr.y    = (den == 0) ? yb : yb + height * nom / den;
            if(intr.y < yb)
            {
                intr.y = yb;
            }
            if(intr.y > yt)
            {
                intr.y = yt;
            }
            Intersections.PushBack(intr);
            Alg::Swap(ActiveChains[ValidChains[j  ]],
                      ActiveChains[ValidChains[j+1]]);
        }
    }

    if(Intersections.GetSize() > 1)
    {
        Alg::InsertionSort(Intersections, cmpIntersectionY);
        if (HasEpsilon)
        {
            CoordType y = yb;
            for (i = 0; i < Intersections.GetSize(); ++i)
            {
                if (Intersections[i].y - y < Epsilon * fabsf(y))
                    Intersections[i].y = y;
                y = Intersections[i].y;
            }
        }
    }

    return retFlags;
}

}}
}   // namespace ns_Scaleform_Render_Tessellator_nextScanbeam

// @f4 0x14237f7f0  Scaleform/render/Render_Tessellator.cpp:512
namespace ns_Scaleform_Render_Tessellator_perceiveStyles {
// src: PC_PDB_2019 0x14237f7f0

struct Node {
    uint8_t unk00[0x14];
    int16_t delta;
    uint16_t flags;
    uint16_t idx1;
    uint16_t idx2;
    uint16_t unk1c;
    uint16_t f1e;
    uint16_t unk20;
    uint16_t f22;
};

struct NodeList {
    uint64_t unk00;
    uint64_t count;
    uint8_t unk10[0x10];
    Node*** chunks;
};

struct Tessellator {
    uint8_t unk00[0x18];
    int32_t mode;
    uint8_t unk1c[0x1e4];
    uint64_t cap;
    int32_t* arr;

    void Scaleform_Render_Tessellator_perceiveStyles(const NodeList* list);
};

void Tessellator::Scaleform_Render_Tessellator_perceiveStyles(const NodeList* aet) {
    memset(arr, 0, cap * 4);
    uint16_t prevVal = 0;
    for (uint64_t i = 0; i < aet->count; ++i) {
        Node* node = aet->chunks[i >> 4][i & 0xF];
        node->flags &= static_cast<uint16_t>(~4);
        if ((node->flags & 2) == 0) {
            uint32_t idx1 = node->idx1;
            uint32_t idx2 = node->idx2;
            if (mode == 0) {
                arr[idx1] += node->delta;
                arr[idx2] -= node->delta;
            } else {
                arr[idx1] ^= 1;
                arr[idx2] ^= 1;
            }
            uint64_t j = cap;
            uint16_t val;
            while (j != 0) {
                if (arr[j - 1] != 0) {
                    val = static_cast<uint16_t>(j) - 1;
                    goto got_val;
                }
                --j;
            }
            val = 0;
        got_val:
            node->f22 = val;
            node->f1e = prevVal;
            if (prevVal != val) {
                node->flags |= 4;
            }
            prevVal = val;
        }
    }
}
}   // namespace ns_Scaleform_Render_Tessellator_perceiveStyles

// @f4 0x14237f930  Scaleform/render/Render_Tessellator.cpp:3750
namespace ns_Scaleform_Render_Tessellator_processEdgeAA {
extern const float real_f149f2ca;

namespace Scaleform {
namespace Alg {

template <class Array, class Less>
void QuickSortSliced(Array& array, size_t first, size_t last, Less less);

template <class Array, class Less>
void QuickSort(Array& array, Less less)
{
    QuickSortSliced(array, 0, array.GetSize(), less);
}

} // namespace Alg

namespace Render {

class LinearHeap
{
public:
    void* Alloc(size_t size);
};

template <class T>
class ArrayUnsafe
{
public:
    T& operator[](size_t i) { return Data[i]; }

    void Resize(size_t size)
    {
        if (size > Size) {
            T* elements = static_cast<T*>(pHeap->Alloc(size * sizeof(T)));
            memset(elements, 0, size * sizeof(T));
            if (Data && Size)
                memcpy(elements, Data, Size * sizeof(T));
            Data = elements;
        }
        Size = size;
    }

private:
    LinearHeap* pHeap;
    size_t Size;
    T* Data;
};

template <class T, unsigned PageShift, unsigned PtrPoolInc>
class ArrayPaged
{
public:
    size_t GetSize() const { return Size; }
    T& operator[](size_t i) { return Pages[i >> PageShift][i & PageMask]; }
    void Clear() { Size = 0; }

    void PushBack(const T& value)
    {
        size_t page = Size >> PageShift;
        if (page >= NumPages)
            allocPage(page);
        Pages[page][Size & PageMask] = value;
        ++Size;
    }

private:
    enum { PageSize = 1 << PageShift, PageMask = PageSize - 1 };

    void allocPage(size_t page)
    {
        if (page >= MaxPages) {
            if (Pages) {
                T** pages = static_cast<T**>(pHeap->Alloc(2 * MaxPages * sizeof(T*)));
                memcpy(pages, Pages, NumPages * sizeof(T*));
                Pages = pages;
                MaxPages *= 2;
            } else {
                MaxPages = PtrPoolInc;
                Pages = static_cast<T**>(pHeap->Alloc(PtrPoolInc * sizeof(T*)));
            }
        }
        Pages[page] = static_cast<T*>(pHeap->Alloc(PageSize * sizeof(T)));
        ++NumPages;
    }

    LinearHeap* pHeap;
    size_t Size;
    size_t NumPages;
    size_t MaxPages;
    T** Pages;
};

struct TessVertex
{
    float x, y;
    unsigned idx;
    uint16_t Styles[2];
    uint16_t Flags;
    uint16_t Mesh;
};

static inline float slopeRatio(const TessVertex& start, const TessVertex& end)
{
    float dx = end.x - start.x;
    float dy = end.y - start.y;
    float magnitude = (dx * dx + dy * dy) * 2.0f;
    if (magnitude == 0.0f)
        return 0.0f;
    float slope = dx * dx / magnitude;
    if (dx < 0.0f)
        slope = -slope;
    if (dy > 0.0f)
        slope = 1.0f - slope;
    return slope - 0.5f;
}

class Tessellator
{
    enum { VertexMask = 0x0FFFFFFF };

    struct BaseLineType;
    struct MonoVertexType
    {
        unsigned srcVer;
        unsigned aaVer;
        MonoVertexType* next;
    };

    struct MonotoneType
    {
        MonoVertexType* start;
        unsigned lastIdx;
        unsigned prevIdx1;
        unsigned prevIdx2;
        unsigned style;
        BaseLineType* lowerBase;
    };

    struct EdgeAAType
    {
        MonoVertexType* center;
        MonoVertexType* ray;
        uint16_t style;
        uint16_t slope;
    };

    struct TmpEdgeAAType
    {
        MonoVertexType* center;
        MonoVertexType* ray;
        float slope;
        unsigned style;
    };

    void processEdgeAA();
    unsigned countFanEdges(MonotoneType* monotone);
    void collectFanEdges(MonotoneType* monotone);
    static bool cmpEdgeAA(const TmpEdgeAAType& a, const TmpEdgeAAType& b);
    void processFan(unsigned first, unsigned last);
    void triangulateMonotoneAA(MonotoneType* monotone);
    void unflipTriangles();
    void emitTriangles();

    unsigned char beforeMonotones[712];
    ArrayPaged<MonotoneType, 4, 16> Monotones;
    ArrayPaged<MonoVertexType, 4, 16> MonoVertices;
    ArrayPaged<TessVertex, 4, 16> MeshVertices;
    unsigned char beforeTmpEdgeFan[200];
    ArrayPaged<TmpEdgeAAType, 3, 4> TmpEdgeFan;
    ArrayUnsafe<EdgeAAType> EdgeFans;
};

// src: PC_PDB_2019 0x14237f930
void Tessellator::processEdgeAA()
{
    unsigned edgeCount = 0;
    for (size_t i = 0; i < Monotones.GetSize(); ++i)
        edgeCount += countFanEdges(&Monotones[i]);
    EdgeFans.Resize(edgeCount);

    unsigned edgeOffset = 0;
    for (size_t i = 0; i < MeshVertices.GetSize(); ++i) {
        TessVertex& vertex = MeshVertices[i];
        vertex.idx = edgeOffset;
        edgeOffset += vertex.Mesh;
        vertex.Mesh = 0;
    }

    for (size_t i = 0; i < Monotones.GetSize(); ++i)
        collectFanEdges(&Monotones[i]);

    for (size_t numVertices = MeshVertices.GetSize(), i = 0; i < numVertices; ++i) {
        TessVertex& vertex = MeshVertices[i];
        TmpEdgeFan.Clear();
        for (size_t j = 0; j < vertex.Mesh; ++j) {
            const EdgeAAType& edge = EdgeFans[vertex.idx + j];
            TmpEdgeAAType te;
            te.center = edge.center;
            te.ray = edge.ray;
            te.style = edge.style;
            unsigned rayVertex = te.ray->srcVer & VertexMask;
            unsigned centerVertex = te.center->srcVer & VertexMask;
            te.slope = slopeRatio(MeshVertices[centerVertex], MeshVertices[rayVertex]);
            TmpEdgeFan.PushBack(te);
        }

        Alg::QuickSort(TmpEdgeFan, cmpEdgeAA);

        float lastSlope = real_f149f2ca;
        unsigned slope = 0;
        for (size_t j = 0; j < TmpEdgeFan.GetSize(); ++j) {
            EdgeAAType& edge = EdgeFans[vertex.idx + j];
            const TmpEdgeAAType& te = TmpEdgeFan[j];
            edge.center = te.center;
            edge.ray = te.ray;
            edge.style = static_cast<uint16_t>(te.style);
            edge.slope = static_cast<uint16_t>(slope);
            if (te.slope != lastSlope) {
                ++slope;
                lastSlope = te.slope;
            }
        }
        processFan(vertex.idx, vertex.idx + vertex.Mesh);
        vertex.idx = ~0u;
        vertex.Mesh = 0xFFFF;
    }

    for (size_t i = 0; i < Monotones.GetSize(); ++i)
        triangulateMonotoneAA(&Monotones[i]);
    unflipTriangles();
    emitTriangles();
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_Tessellator_processEdgeAA

// @f4 0x14237fe90  Scaleform/render/Render_Tessellator.cpp:2579
namespace ns_Scaleform_Render_Tessellator_processFan {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Tessellator.cpp:2578, Tessellator::processFan

namespace Scaleform {

typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
typedef unsigned __int64    UPInt;

// src: Kernel/SF_Alg.h (Swap)
namespace Alg {
template<class T> void Swap(T& a, T& b) { T c = a; a = b; b = c; }
}

namespace Render {

typedef float CoordType;

class LinearHeap;

// src: Render/Render_TessDefs.h:27
enum TessStyleFlags
{
    TessStyleTranslucent = 0x0001,
    TessStyleOpaque      = 0x0002,
    TessStyleFactorHalf  = 0x0004,
    TessStyleFactorOne   = 0x0008,
    TessStyleMixColors   = 0x0010,
    TessStyleUseColor2   = 0x0020,
    TessStyleComplex     = 0x8000
};

// src: Render/Render_TessDefs.h:43
inline unsigned TessStyleIsComplex(unsigned flags) { return (flags & TessStyleComplex); }

// src: Render/Render_ToleranceParams.h:21
struct ToleranceParams
{
    float      Epsilon;
    float      CurveTolerance;
    float      CollinearityTolerance;
    float      IntersectionEpsilon;
    float      FillLowerScale;
    float      FillUpperScale;
    float      FillAliasedLowerScale;
    float      FillAliasedUpperScale;
    float      StrokeLowerScale;
    float      StrokeUpperScale;
    float      HintedStrokeLowerScale;
    float      HintedStrokeUpperScale;
    float      Scale9LowerScale;
    float      Scale9UpperScale;
    float      EdgeAAScale;
    float      MorphTolerance;
    float      MinDet3D;
    float      MinScale3D;
    unsigned   CurveRecursionLimit;
};

// src: Render/Render_Math2D.h:82
namespace Math2D
{
inline CoordType Distance(CoordType x1, CoordType y1, CoordType x2, CoordType y2)
{
    CoordType dx = x2 - x1;
    CoordType dy = y2 - y1;
    return sqrtf(dx * dx + dy * dy);
}
template<class V1, class V2>
inline CoordType Distance(const V1& v1, const V2& v2)
{
    CoordType dx = v2.x - v1.x;
    CoordType dy = v2.y - v1.y;
    return sqrtf(dx * dx + dy * dy);
}
template<class V1, class V2, class V3>
inline CoordType TurnRatio(const V1& v1, const V2& v2, const V3& v3, CoordType len1, CoordType len2)
{
    CoordType ax = v2.x - v1.x;
    CoordType ay = v2.y - v1.y;
    CoordType bx = v3.x - v2.x;
    CoordType by = v3.y - v2.y;
    CoordType a = (ax * bx + ay * by) / (len1 * len2 * 2);
    if (bx * ay > by * ax) a = 1 - a;
    return a - 0.5f;
}
inline bool Intersection(CoordType ax, CoordType ay, CoordType bx, CoordType by,
                         CoordType cx, CoordType cy, CoordType dx, CoordType dy,
                         CoordType* x, CoordType* y, CoordType epsilon)
{
    CoordType na  = (ay - cy) * (dx - cx) - (ax - cx) * (dy - cy);
    CoordType den = (bx - ax) * (dy - cy) - (by - ay) * (dx - cx);
    if (fabsf(den) < epsilon)
    {
        return false;
    }
    CoordType u = na / den;
    *x = ax + u * (bx - ax);
    *y = ay + u * (by - ay);
    return true;
}
}

// src: Render/Render_TessDefs.h:46
struct TessMesh
{
    unsigned MeshIdx;
    unsigned Style1;
    unsigned Style2;
    unsigned Flags1;
    unsigned Flags2;
    unsigned StartVertex;
    unsigned VertexCount;
};

// src: Render/Render_TessDefs.h:58
struct TessVertex
{
    CoordType x, y;
    unsigned  Idx;
    UInt16    Styles[2];
    UInt16    Flags;
    UInt16    Mesh;
};

// src: Render/Render_Containers.h:169
template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayPaged
{
public:
    enum PageScale_e
    {
        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };

    typedef T ValueType;

    void Clear()
    {
        Size = 0;
    }

    void PushBack(const T& val)
    {
        *dataPtr() = val;
        ++Size;
    }

    void CutAt(UPInt size)
    {
        if(size < Size) Size = size;
    }

    UPInt GetSize() const
    {
        return Size;
    }

    const T& operator [] (UPInt i) const
    {
        return Pages[i >> PageShift][i & PageMask];
    }

    T& operator [] (UPInt i)
    {
        return Pages[i >> PageShift][i & PageMask];
    }

    const T& Back() const
    {
        return (*this)[Size - 1];
    }

    T& Back()
    {
        return (*this)[Size - 1];
    }

private:
    ArrayPaged(const ArrayPaged<T,PageSh,PtrPoolInc>& v);
    const ArrayPaged<T,PageSh,PtrPoolInc>& operator = (const ArrayPaged<T,PageSh,PtrPoolInc>& v);

    void allocPage(UPInt nb);

    T* dataPtr()
    {
        UPInt nb = Size >> PageShift;
        if(nb >= NumPages)
        {
            allocPage(nb);
        }
        return Pages[nb] + (Size & PageMask);
    }

    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};

// src: Render/Render_Containers.h:489
template<class T> class ArrayUnsafe
{
public:
    typedef T ValueType;

    const T& operator [] (UPInt i) const { return Array[i]; }
          T& operator [] (UPInt i)       { return Array[i]; }

private:
    ArrayUnsafe(const ArrayUnsafe<T>& v);
    const ArrayUnsafe<T>& operator = (const ArrayUnsafe<T>& v);

    LinearHeap* pHeap;
    UPInt       Size;
    T*          Array;
};

// src: Render/Render_Containers.h:540
template<class T> class ArrayMatrix
{
public:
    typedef T ValueType;

    const T& At(UPInt i, UPInt j) const       { return Array[i * Size + j]; }
          T& At(UPInt i, UPInt j)             { return Array[i * Size + j]; }
    T        ValueAt(UPInt i, UPInt j) const  { return Array[i * Size + j]; }

private:
    ArrayMatrix(const ArrayMatrix<T>& v);
    const ArrayMatrix<T>& operator = (const ArrayMatrix<T>& v);

    LinearHeap* pHeap;
    UPInt       Size;
    T*          Array;
};

// src: Render/Render_Containers.h:282
template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayJagged
{
    struct ArrayType
    {
    };

public:
    typedef T ValueType;

    void AddArray();

private:
    ArrayJagged(const ArrayJagged<T,PageSh,PtrPoolInc>& v);
    const ArrayJagged<T,PageSh,PtrPoolInc>& operator = (const ArrayJagged<T,PageSh,PtrPoolInc>& v);

    LinearHeap* pHeap;
    ArrayType*  Arrays;
    UPInt       NumArrays;
    UPInt       MaxArrays;
};

class TessBase
{
public:
    virtual ~TessBase();
};

class Tessellator : public TessBase
{
public:
    // src: Render/Render_Tessellator.h:37
    enum FillRuleType
    {
        FillNonZero,
        FillEvenOdd,
        FillStroker
    };

    void SetFillRule(FillRuleType f);
    void SetToleranceParam(const ToleranceParams& param);
    void SetEdgeAAWidth(CoordType w);

    struct TriangleType
    {
    };

    struct MonoVertexType
    {
        unsigned        srcVer;
        unsigned        aaVer;
        MonoVertexType* next;
    };

    struct EdgeAAType
    {
        MonoVertexType* cntVer;
        MonoVertexType* rayVer;
        UInt16          style;
        UInt16          slope;
    };

    struct InnerQuadType
    {
        EdgeAAType* e1;
        EdgeAAType* e2;
    };

    struct OuterEdgeType
    {
        EdgeAAType* edge;
        unsigned    outVer;
    };

    struct StarVertexType
    {
        unsigned cntVer;
        unsigned starVer;
    };

private:
    enum
    {
        LeftFlag    = 0x80000000U,
        VisitedFlag = 0x40000000U
    };

    static inline unsigned verIdx(unsigned v)        { return v & 0x0FFFFFFF; }
    static inline UInt16   styleIdx(unsigned v)      { return UInt16(v & 0x7FFFU); }
    static inline unsigned styleIsLeft(unsigned v)   { return v & 0x8000; }

    bool computeMiter(const TessVertex& v1,
                      const TessVertex& v2,
                      const TessVertex& v3,
                      TessVertex* newVer1,
                      TessVertex* newVer2);

    unsigned setMesh(unsigned style1, unsigned style2);

    void processFan(unsigned start, unsigned end);

    // src: Render/Render_Tessellator.h:443 (fields before MeshVertices kept as one pad)
    LinearHeap*                             pHeap1;
    LinearHeap*                             pHeap2;
    FillRuleType                            FillRule;
    CoordType                               Epsilon;
    bool                                    HasEpsilon;
    bool                                    StrokerMode;
    bool                                    InvasiveMerge;
    bool                                    HasComplexFill;
    unsigned                                VertexLimit;
    ArrayUnsafe<UInt32>                     ComplexFlags;
    unsigned                                MaxStyle;
    char pad0[0x318 - 0x44];
    ArrayPaged<TessVertex, 4, 16>           MeshVertices;
    ArrayMatrix<UInt16>                     StyleMatrix;
    ArrayPaged<TessMesh, 4, 4>              Meshes;
    ArrayJagged<TriangleType, 4, 16>        MeshTriangles;
    unsigned                                MonoStyle;
    unsigned                                MeshIdx;
    unsigned                                FactorOneFlag;
    CoordType                               EdgeAAWidth;
    bool                                    EdgeAAFlag;
    char pad1a[3];
    CoordType                               IntersectionEpsilon;
    char pad1b[0x430 - 0x3b8];
    ArrayUnsafe<EdgeAAType>                 EdgeFans;
    ArrayPaged<unsigned, 3, 4>              StartFan;
    ArrayPaged<unsigned, 3, 4>              EndFan;
    ArrayPaged<OuterEdgeType, 4, 16>        OuterEdges;
    char pad2[0x510 - 0x498 - 40];
    ArrayPaged<InnerQuadType, 4, 16>        InnerQuads;
    ArrayPaged<StarVertexType, 4, 16>       StarVertices;
};

// @f4-second-body 0x142374770
// src: Render/Render_Tessellator.cpp:185
void Tessellator::SetToleranceParam(const ToleranceParams& param)
{
    Epsilon = param.Epsilon;
    HasEpsilon = Epsilon > 0;
    IntersectionEpsilon = param.IntersectionEpsilon;
}

// @f4-second-body 0x1423746a0
// src: Render/Render_Tessellator.cpp:196
void Tessellator::SetEdgeAAWidth(CoordType w)
{
    EdgeAAWidth = w;
    EdgeAAFlag = w > 0;
}

// @f4-second-body 0x1423746c0
// src: Render/Render_Tessellator.cpp:205
void Tessellator::SetFillRule(FillRuleType f)
{
    if (f == FillStroker)
    {
        FillRule    = FillNonZero;
        StrokerMode = true;
    }
    else
    {
        FillRule    = f;
        StrokerMode = false;
    }
}

// @f4-second-body 0x142381360
// src: Render/Render_Tessellator.cpp:2018
unsigned Tessellator::setMesh(unsigned style1, unsigned style2)
{
    if (!HasComplexFill)
        return 0;

    if (StyleMatrix.ValueAt(style1, style2) == 0xFFFFU)
    {
        UInt32 cf1 = ComplexFlags[style1 >> 5] & (1 << (style1 & 31));
        UInt32 cf2 = ComplexFlags[style2 >> 5] & (1 << (style2 & 31));

        if (cf1 | cf2)
        {
            if (cf1) cf1 = TessStyleComplex;
            if (cf2) cf2 = TessStyleComplex;

            if (cf1 == 0)
            {
                Alg::Swap(style1, style2);
                Alg::Swap(cf1, cf2);
            }

            UInt16 meshIdx = (UInt16)Meshes.GetSize();
            UInt16 meshSt1 = StyleMatrix.ValueAt(style1, style1);

            if (cf2 == 0 &&
                meshSt1 != 0xFFFF &&
                TessStyleIsComplex(Meshes[meshSt1].Flags2) == 0)
            {
                meshIdx = meshSt1;
            }
            else
            {
                TessMesh mesh;
                mesh.MeshIdx = (unsigned)Meshes.GetSize();
                mesh.Style1  =       style1;
                mesh.Style2  = cf2 ? style2:0;
                mesh.Flags1  = cf1;
                mesh.Flags2  = cf2;
                mesh.VertexCount = 0;
                mesh.StartVertex = 0;
                Meshes.PushBack(mesh);
                MeshTriangles.AddArray();
            }
            StyleMatrix.At(style1, style2) = meshIdx;
            StyleMatrix.At(style2, style1) = meshIdx;

            if (InvasiveMerge)
            {
                if (StyleMatrix.ValueAt(style1, style1) == 0xFFFFU)
                    StyleMatrix.At(style1, style1) = meshIdx;

                if (StyleMatrix.ValueAt(style2, style2) == 0xFFFFU)
                    StyleMatrix.At(style2, style2) = meshIdx;
            }
            else
            {
                if (StyleMatrix.ValueAt(style1, style1) == 0xFFFFU && cf1 && !cf2)
                    StyleMatrix.At(style1, style1) = meshIdx;
            }
        }
        else
        {
            StyleMatrix.At(style1, style1) = 0;
            StyleMatrix.At(style2, style2) = 0;
            StyleMatrix.At(style1, style2) = 0;
            StyleMatrix.At(style2, style1) = 0;
        }
    }
    return StyleMatrix.ValueAt(style1, style2);
}

// @f4-second-body 0x142377780
// src: Render/Render_Tessellator.cpp:2480
bool Tessellator::computeMiter(const TessVertex& v1,
                               const TessVertex& v2,
                               const TessVertex& v3,
                               TessVertex* newVer1,
                               TessVertex* newVer2)
{
    CoordType xi = v2.x;
    CoordType yi = v2.y;

    CoordType len1 = Math2D::Distance(v1, v2);
    CoordType len2 = Math2D::Distance(v2, v3);
    CoordType turn = Math2D::TurnRatio(v1, v2, v3, len1, len2);
    bool      left = turn < 0;
    CoordType epsilon = (len1 + len2) * IntersectionEpsilon;
    CoordType dx1 = EdgeAAWidth * (v2.y - v1.y) / len1;
    CoordType dy1 = EdgeAAWidth * (v1.x - v2.x) / len1;
    CoordType dx2 = EdgeAAWidth * (v3.y - v2.y) / len2;
    CoordType dy2 = EdgeAAWidth * (v2.x - v3.x) / len2;
    bool      bevel = false;

    turn = fabsf(turn);

    if (turn < 0.125f)
    {
        if(len1 > len2) { xi = v2.x + dx1; yi = v2.y + dy1; }
        else            { xi = v2.x + dx2; yi = v2.y + dy2; }
    }
    else
    {
        if (Math2D::Intersection(v1.x + dx1, v1.y + dy1,
                                 v2.x + dx1, v2.y + dy1,
                                 v2.x + dx2, v2.y + dy2,
                                 v3.x + dx2, v3.y + dy2,
                                 &xi, &yi, epsilon))
        {
            CoordType d1 = Math2D::Distance(v2.x, v2.y, xi, yi);
            CoordType lim;
            if (left)
            {
                lim = EdgeAAWidth * 4.0f;
            }
            else
            {
                lim = ((len1 < len2) ? len1 : len2) / turn;
            }
            if(d1 > lim)
            {
                if (newVer2)
                {
                    CoordType k = left ? 2.0f : 0.0f;
                    xi          = v2.x + dx1 - k*dy1;
                    yi          = v2.y + dy1 + k*dx1;
                    newVer2->x  = v2.x + dx2 + k*dy2;
                    newVer2->y  = v2.y + dy2 - k*dx2;
                    bevel = true;
                }
                else
                {
                    lim /= d1;
                    xi = v2.x + (xi - v2.x) * lim;
                    yi = v2.y + (yi - v2.y) * lim;
                }
            }
        }
        else
        {
            xi = v2.x;
            yi = v2.y;
        }
    }
    newVer1->x = xi;
    newVer1->y = yi;
    return bevel;
}

void Tessellator::processFan(unsigned start, unsigned end)
{
    if (start == end) return;

    UPInt    i;
    unsigned i1;
    unsigned i2;
    unsigned nv = end - start;
    unsigned ev;
    TessVertex v1;
    EdgeAAType* e1;
    EdgeAAType* e2;

    i1 = end-1;
    StartFan.Clear();
    EndFan.Clear();
    for(i2 = start; i2 < end; ++i2)
    {
        e1 = &EdgeFans[i1];
        e2 = &EdgeFans[i2];
        if (verIdx(e1->rayVer->srcVer) == verIdx(e2->rayVer->srcVer))
        {
            if (styleIdx(e1->style) != styleIdx(e2->style))
            {
                StartFan.PushBack(i2);
                EndFan.PushBack(i1);
            }
        }
        else
        {
            if (e1->slope != e2->slope &&
                !styleIsLeft(e1->style) && styleIsLeft(e2->style))
            {
                StartFan.PushBack(i2);
                EndFan.PushBack(i1);
            }
        }
        i1 = i2;
    }

    if (StartFan.GetSize() == 0)
    {
        i2      = verIdx(EdgeFans[start].cntVer->srcVer);
        v1.x    = MeshVertices[i2].x;
        v1.y    = MeshVertices[i2].y;
        v1.Idx  = ~0U;
        v1.Styles[0] =
        v1.Styles[1] = styleIdx(EdgeFans[start].style);
        v1.Flags= TessStyleOpaque;
        v1.Mesh = 0xFFFFU;
        for(i = start; i < end; ++i)
        {
            EdgeFans[i].cntVer->aaVer = (unsigned)MeshVertices.GetSize();
        }
        MeshVertices.PushBack(v1);
        return;
    }

    EndFan.PushBack(EndFan[0]);

    unsigned endVer = (unsigned)StarVertices.GetSize();
    StarVertexType sv;
    sv.cntVer = verIdx(EdgeFans[start].cntVer->srcVer);

    for(i = 0; i < StartFan.GetSize(); ++i)
    {
        i1 = StartFan[i];
        i2 = EndFan[i+1];
        e1 = &EdgeFans[i1];
        e2 = &EdgeFans[i2];

        v1.Styles[0] = v1.Styles[1] = styleIdx(e1->style);
        if (verIdx(e1->rayVer->srcVer) != verIdx(e1->cntVer->srcVer) &&
            verIdx(e2->rayVer->srcVer) != verIdx(e1->cntVer->srcVer))
        {
            computeMiter(MeshVertices[verIdx(e1->rayVer->srcVer)],
                         MeshVertices[verIdx(e1->cntVer->srcVer)],
                         MeshVertices[verIdx(e2->rayVer->srcVer)],
                         &v1, 0);
        }
        else
        {
            v1.x = MeshVertices[verIdx(e1->cntVer->srcVer)].x;
            v1.y = MeshVertices[verIdx(e1->cntVer->srcVer)].y;
        }

        ev = (unsigned)MeshVertices.GetSize();
        if(i2 < i1) i2 += nv;
        for(; i1 <= i2; ++i1)
        {
            EdgeFans[(i1 < end) ? i1 : i1 - nv].cntVer->aaVer = ev;
        }
        v1.Idx     = ~0U;
        v1.Styles[0] =
        v1.Styles[1] = styleIdx(e1->style);
        v1.Flags   = TessStyleOpaque;
        v1.Mesh    = 0xFFFFU;
        sv.starVer = ev;
        MeshVertices.PushBack(v1);
        StarVertices.PushBack(sv);

        e2 = &EdgeFans[EndFan[i]];
        if(verIdx(e1->rayVer->srcVer) == verIdx(e2->rayVer->srcVer))
        {
            if ((e2->rayVer->aaVer & VisitedFlag) == 0)
            {
                InnerQuadType q;
                q.e1 = e1;
                q.e2 = e2;
                InnerQuads.PushBack(q);
                e1->cntVer->aaVer |= VisitedFlag;
            }
        }
        else
        {
            TessVertex v2;
            bool bevel = false;

            if (verIdx(e1->rayVer->srcVer) != verIdx(e1->cntVer->srcVer) &&
                verIdx(e2->rayVer->srcVer) != verIdx(e1->cntVer->srcVer))
            {
                bevel = computeMiter(MeshVertices[verIdx(e2->rayVer->srcVer)],
                                     MeshVertices[verIdx(e1->cntVer->srcVer)],
                                     MeshVertices[verIdx(e1->rayVer->srcVer)],
                                     &v1, &v2);
            }
            else
            {
                v1.x = MeshVertices[verIdx(e1->cntVer->srcVer)].x;
                v1.y = MeshVertices[verIdx(e1->cntVer->srcVer)].y;
            }

            unsigned vi1 = (unsigned)MeshVertices.GetSize();
            unsigned vi2 = vi1;
            v1.Idx       =
            v2.Idx       = ~0U;
            v1.Styles[0] =
            v1.Styles[1] = styleIdx(e2->style);
            v2.Styles[0] =
            v2.Styles[1] = styleIdx(e1->style);
            v1.Flags     =
            v2.Flags     = 0;
            v1.Mesh      =
            v2.Mesh      = 0xFFFFU;

            if (v1.Styles[0] != v2.Styles[0])
            {
                setMesh(v1.Styles[0], v2.Styles[1]);
            }

            MeshVertices.PushBack(v1);
            if (bevel)
            {
                vi2 = (unsigned)MeshVertices.GetSize();
                MeshVertices.PushBack(v2);
            }

            StarVertices.PushBack(StarVertices.Back());
            if (bevel)
            {
                StarVertices.PushBack(StarVertices.Back());
                StarVertices[StarVertices.GetSize() - 3].starVer = vi1;
                StarVertices[StarVertices.GetSize() - 2].starVer = vi2;
            }
            else
            {
                StarVertices[StarVertices.GetSize() - 2].starVer = vi1;
            }

            OuterEdgeType oe;
            oe.edge   = e1;
            oe.outVer = vi2;
            OuterEdges.PushBack(oe);
            oe.edge   = e2;
            oe.outVer = vi1 | VisitedFlag;
            OuterEdges.PushBack(oe);
        }
    }

    if (endVer+3 > StarVertices.GetSize())
    {
        StarVertices.CutAt(endVer);
    }
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_Tessellator_processFan

// @f4 0x142380900  Scaleform/render/Render_Tessellator.cpp:1825
namespace ns_Scaleform_Render_Tessellator_processInterior {
// src: PC_PDB_2019 0x142380900 (function name, class names)
// src: PDB 1.10.155 (members, parameter and helper names, layouts, base classes, template arguments, slot 0)
namespace Scaleform
{
    namespace Render
    {
        class LinearHeap;

        // src: PDB 1.10.155 (members, GetSize, operator[])
        template <class T, int Shift, int PoolGrowth>
        class ArrayPaged
        {
        public:
            unsigned __int64 GetSize() const { return Size; }

            const T& operator[](unsigned __int64 i) const { return Pages[i >> Shift][i & ((1 << Shift) - 1)]; }

        private:
            LinearHeap* pHeap;
            unsigned __int64 Size;
            unsigned __int64 NumPages;
            unsigned __int64 MaxPages;
            T** Pages;
        };

        // src: PDB 1.10.155 (slot 0)
        class TessBase
        {
        public:
            virtual ~TessBase();
        };

        // src: PDB 1.10.155 (base, members, nested types, processInterior and its callees)
        class Tessellator : public TessBase
        {
        public:

            struct MonoChainType;

            // src: PDB 1.10.155 (members)
            struct IntersectionType
            {
                unsigned int pos1;
                unsigned int pos2;
                float y;
            };

            typedef ArrayPaged<MonoChainType*, 4, 8> MonoChainList;

            void processInterior(float yb, float yTop, unsigned int perceiveFlag);

        private:
            void swapChains(unsigned int from, unsigned int to);
            void perceiveStyles(const MonoChainList& chains);
            void sweepScanbeam(const MonoChainList& chains, float bottom);

            uint8_t unknown008[0x128];
            MonoChainList ActiveChains;
            MonoChainList InteriorChains;
            uint8_t unknown180[0x50];
            ArrayPaged<IntersectionType, 4, 4> Intersections;
            uint8_t unknown1f8[0x370];
        };

        // the scan beam's interior is swept in slices: each slice ends at the next intersection height above the
        // last one; the intersections of a slice swap their chains once the slice is swept
        void Tessellator::processInterior(float yb, float yTop, unsigned int perceiveFlag)
        {
            unsigned int first = 0;
            unsigned int last = 0;
            float top = yb;

            // the intersections at the bottom line come first
            while (last < Intersections.GetSize())
            {
                top = Intersections[last].y;
                if (top > yb)
                {
                    break;
                }
                perceiveFlag = 1;
                ++last;
            }
            swapChains(first, last);
            if (perceiveFlag)
            {
                perceiveStyles(InteriorChains);
            }

            while (last < Intersections.GetSize())
            {
                float next = top;
                first = last;
                while (last < Intersections.GetSize())
                {
                    next = Intersections[last].y;
                    if (next > top)
                    {
                        break;
                    }
                    ++last;
                }
                perceiveStyles(InteriorChains);
                sweepScanbeam(InteriorChains, yb);
                swapChains(first, last);
                yb = top;
                top = next;
            }

            perceiveStyles(ActiveChains);
            if (top < yTop)
            {
                sweepScanbeam(ActiveChains, top);
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_Tessellator_processInterior

// @f4 0x142380a90  Scaleform/render/Render_Tessellator.cpp:3638
namespace ns_Scaleform_Render_Tessellator_processStrokerEdges {
namespace Scaleform {
namespace Alg {

template <class Array, class Less>
void QuickSortSliced(Array& array, size_t first, size_t last, Less less);

template <class Array, class Less>
void QuickSort(Array& array, Less less)
{
    QuickSortSliced(array, 0, array.GetSize(), less);
}

template <class Array, class Value, class Less>
size_t LowerBound(const Array& array, const Value& value, Less less)
{
    size_t first = 0;
    ptrdiff_t length = array.GetSize();
    while (length > 0) {
        ptrdiff_t half = length >> 1;
        size_t middle = first + half;
        if (less(array[middle], value)) {
            first = middle + 1;
            length -= half + 1;
        } else {
            length = half;
        }
    }
    return first;
}

} // namespace Alg

namespace Render {

class LinearHeap;
struct TessVertex;

template <class T, unsigned PageShift, unsigned PtrPoolInc>
class ArrayPaged
{
public:
    size_t GetSize() const { return Size; }
    T& operator[](size_t i) { return Pages[i >> PageShift][i & PageMask]; }
    const T& operator[](size_t i) const { return Pages[i >> PageShift][i & PageMask]; }

    void PushBack(const T& value)
    {
        size_t page = Size >> PageShift;
        if (page >= NumPages)
            allocPage(page);
        Pages[page][Size & PageMask] = value;
        ++Size;
    }

private:
    enum { PageMask = (1 << PageShift) - 1 };
    void allocPage(size_t page);

    LinearHeap* pHeap;
    size_t Size;
    size_t NumPages;
    size_t MaxPages;
    T** Pages;
};

class Tessellator
{
    enum { VertexMask = 0x0FFFFFFF, LeftFlag = 0x80000000u, VisitedFlag = 0x40000000 };

    struct BaseLineType;
    struct MonoVertexType
    {
        unsigned srcVer;
        unsigned aaVer;
        MonoVertexType* next;

        bool IsLeft() const { return (srcVer & LeftFlag) != 0; }
    };

    struct MonotoneType
    {
        MonoVertexType* start;
        unsigned lastIdx;
        unsigned prevIdx1;
        unsigned prevIdx2;
        unsigned style;
        BaseLineType* lowerBase;
    };

    struct StrokerEdgeType
    {
        unsigned node1;
        unsigned node2;
    };

    static bool cmpStrokerEdges(const StrokerEdgeType& a, const StrokerEdgeType& b)
    {
        unsigned firstA = a.node1 & VertexMask;
        unsigned firstB = b.node1 & VertexMask;
        if (firstA != firstB)
            return firstA < firstB;
        return (a.node2 & VertexMask) < (b.node2 & VertexMask);
    }
    static bool cmpStrokerEdgeVertex(const StrokerEdgeType& a, unsigned vertex)
    {
        return (a.node1 & VertexMask) < (vertex & VertexMask);
    }

    void addStrokerEdge(unsigned from, unsigned to)
    {
        StrokerEdgeType edge = {from & VertexMask, to & VertexMask};
        if (edge.node1 != edge.node2)
            StrokerEdges.PushBack(edge);
    }

    unsigned addStrokerJoin(const StrokerEdgeType* edge, const StrokerEdgeType* next);
    void emitStrokerTrapezoid(const StrokerEdgeType* edge, unsigned first, unsigned last);
    void processStrokerEdges();

    unsigned char sweepState[712];
    ArrayPaged<MonotoneType, 4, 16> Monotones;
    ArrayPaged<MonoVertexType, 4, 16> MonoVertices;
    ArrayPaged<TessVertex, 4, 16> MeshVertices;
    unsigned char tessellationState[384];
    ArrayPaged<StrokerEdgeType, 4, 16> StrokerEdges;
};

// src: PC_PDB_2019 0x142380a90
void Tessellator::processStrokerEdges()
{
    for (size_t i = 0; i < Monotones.GetSize(); ++i) {
        const MonoVertexType* vertex = Monotones[i].start;
        if (!vertex)
            continue;
        unsigned left = vertex->srcVer;
        vertex = vertex->next;
        if (!vertex)
            continue;
        unsigned right = vertex->srcVer;
        addStrokerEdge(left, right);
        for (vertex = vertex->next; vertex; vertex = vertex->next) {
            if (vertex->IsLeft()) {
                addStrokerEdge(vertex->srcVer, left);
                left = vertex->srcVer;
            } else {
                addStrokerEdge(right, vertex->srcVer);
                right = vertex->srcVer;
            }
        }
        addStrokerEdge(right, left);
    }

    if (StrokerEdges.GetSize() < 2)
        return;
    Alg::QuickSort(StrokerEdges, cmpStrokerEdges);

    for (size_t i = 0; i < StrokerEdges.GetSize(); ++i) {
        StrokerEdgeType& edge = StrokerEdges[i];
        if (edge.node1 & VisitedFlag)
            continue;
        StrokerEdgeType reverse = {edge.node2, edge.node1};
        size_t j = Alg::LowerBound(StrokerEdges, reverse, cmpStrokerEdges);
        if (j < StrokerEdges.GetSize()) {
            StrokerEdgeType& other = StrokerEdges[j];
            if (edge.node1 == other.node2 && edge.node2 == other.node1) {
                edge.node1 |= VisitedFlag;
                other.node1 |= VisitedFlag;
            }
        }
    }

    for (size_t i = 0; i < StrokerEdges.GetSize(); ++i) {
        StrokerEdgeType* start = &StrokerEdges[i];
        if (start->node1 & VisitedFlag)
            continue;
        StrokerEdgeType* edge = start;
        unsigned firstJoin = ~0u;
        unsigned previousJoin = ~0u;
        for (;;) {
            size_t j = Alg::LowerBound(StrokerEdges, edge->node2, cmpStrokerEdgeVertex);
            StrokerEdgeType* next = 0;
            for (; j < StrokerEdges.GetSize(); ++j) {
                StrokerEdgeType& other = StrokerEdges[j];
                if (!(other.node1 & VisitedFlag) &&
                    (other.node1 & VertexMask) == (edge->node2 & VertexMask)) {
                    next = &other;
                    break;
                }
            }
            if (!next)
                break;
            unsigned joinSize = addStrokerJoin(edge, next);
            if (previousJoin != ~0u) {
                emitStrokerTrapezoid(edge, previousJoin, unsigned(MeshVertices.GetSize()) - joinSize);
                edge->node1 |= VisitedFlag;
            } else {
                firstJoin = unsigned(MeshVertices.GetSize()) - joinSize;
            }
            if (next == start) {
                emitStrokerTrapezoid(start, unsigned(MeshVertices.GetSize()) - 1, firstJoin);
                start->node1 |= VisitedFlag;
                break;
            }
            previousJoin = unsigned(MeshVertices.GetSize()) - 1;
            edge = next;
        }
    }
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_Tessellator_processStrokerEdges

// @f4 0x142380f70  Scaleform/render/Render_Tessellator.cpp:893
void Scaleform_Render_Tessellator_removeLastMonoVertex(uint64_t self, uint64_t m)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(m + 0x8);
    if (!(value1 == 0xffffffffu)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(self + 0x2f8);
        if (!(value1 != (value2 - 1))) {
            const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self + 0x2f8);
            if (!(value3 == 0)) {
                *reinterpret_cast<uint64_t*>(self + 0x2f8) = (value3 - 1);
                const uint32_t value5 = *reinterpret_cast<const uint32_t*>(m + 0xc);
                const uint32_t value6 = *reinterpret_cast<const uint32_t*>(m + 0x10);
                *reinterpret_cast<uint32_t*>(m + 0x10) = 0xffffffffu;
                *reinterpret_cast<uint32_t*>(m + 0x8) = value5;
                *reinterpret_cast<uint32_t*>(m + 0xc) = value6;
                if (!(value5 != 0xffffffffu)) {
                    *reinterpret_cast<uint64_t*>(m) = 0;
                    return;
                }
                const uint64_t value10 = *reinterpret_cast<const uint64_t*>(self + 0x310);
                const uint64_t value11 = *reinterpret_cast<const uint64_t*>(value10 + ((static_cast<uint64_t>(value5) >> 4) * 8));
                *reinterpret_cast<uint64_t*>(value11 + ((static_cast<uint64_t>((static_cast<uint32_t>(static_cast<uint64_t>(value5)) & 15)) + static_cast<uint64_t>((static_cast<uint32_t>(static_cast<uint64_t>(value5)) & 15))) * 8) + 0x8) = 0;
                return;
            }
            const uint32_t value4 = *reinterpret_cast<const uint32_t*>(m + 0xc);
            const uint32_t value5 = *reinterpret_cast<const uint32_t*>(m + 0x10);
            *reinterpret_cast<uint32_t*>(m + 0x10) = 0xffffffffu;
            *reinterpret_cast<uint32_t*>(m + 0x8) = value4;
            *reinterpret_cast<uint32_t*>(m + 0xc) = value5;
            if (!(value4 != 0xffffffffu)) {
                *reinterpret_cast<uint64_t*>(m) = 0;
                return;
            }
            const uint64_t value9 = *reinterpret_cast<const uint64_t*>(self + 0x310);
            const uint64_t value10 = *reinterpret_cast<const uint64_t*>(value9 + ((static_cast<uint64_t>(value4) >> 4) * 8));
            *reinterpret_cast<uint64_t*>(value10 + ((static_cast<uint64_t>((static_cast<uint32_t>(static_cast<uint64_t>(value4)) & 15)) + static_cast<uint64_t>((static_cast<uint32_t>(static_cast<uint64_t>(value4)) & 15))) * 8) + 0x8) = 0;
            return;
        }
        const uint32_t value3 = *reinterpret_cast<const uint32_t*>(m + 0xc);
        const uint32_t value4 = *reinterpret_cast<const uint32_t*>(m + 0x10);
        *reinterpret_cast<uint32_t*>(m + 0x10) = 0xffffffffu;
        *reinterpret_cast<uint32_t*>(m + 0x8) = value3;
        *reinterpret_cast<uint32_t*>(m + 0xc) = value4;
        if (!(value3 != 0xffffffffu)) {
            *reinterpret_cast<uint64_t*>(m) = 0;
            return;
        }
        const uint64_t value8 = *reinterpret_cast<const uint64_t*>(self + 0x310);
        const uint64_t value9 = *reinterpret_cast<const uint64_t*>(value8 + ((static_cast<uint64_t>(value3) >> 4) * 8));
        *reinterpret_cast<uint64_t*>(value9 + ((static_cast<uint64_t>((static_cast<uint32_t>(static_cast<uint64_t>(value3)) & 15)) + static_cast<uint64_t>((static_cast<uint32_t>(static_cast<uint64_t>(value3)) & 15))) * 8) + 0x8) = 0;
        return;
    }
    return;
}

// @f4 0x142380ff0  Scaleform/render/Render_Tessellator.cpp:994
namespace ns_Scaleform_Render_Tessellator_replaceMonotone_PendingEndType {
uint64_t Scaleform_Render_Tessellator_startMonotone(uint64_t, uint32_t);

void Scaleform_Render_Tessellator_replaceMonotone_PendingEndType(uint64_t self,int64_t pe,unsigned int style)

{
  uint64_t *value1;
  uint64_t startMonotone;
  uint64_t *destination3;
  int64_t *destination4;

  if (style != 0) {
    destination4 = *(int64_t **)(pe + 8);
    if (destination4 == (int64_t *)0x0) {
      startMonotone = Scaleform_Render_Tessellator_startMonotone((uint64_t)(self),(uint32_t)(style));
      *(uint64_t *)(pe + 8) = startMonotone;
      return;
    }
    if ((*(int *)((int64_t)destination4 + 0x14) != style) && (*destination4 != 0)) {
      destination3 = (uint64_t *)Scaleform_Render_Tessellator_startMonotone((uint64_t)(self),(uint32_t)(style));
      value1 = *(uint64_t **)(pe + 8);
      *destination3 = *value1;
      destination3[1] = value1[1];
      destination3[2] = value1[2];
      destination3[3] = value1[3];
      destination4 = *(int64_t **)(pe + 8);
      *destination4 = 0;
      destination4[1] = -1;
      *(uint32_t *)(destination4 + 2) = 0xffffffff;
      destination4[3] = 0;
    }
    *(int *)((int64_t)destination4 + 0x14) = style;
  }
  return;
}
}   // namespace ns_Scaleform_Render_Tessellator_replaceMonotone_PendingEndType

// @f4 0x142381090  Scaleform/render/Render_Tessellator.cpp:972
namespace ns_Scaleform_Render_Tessellator_replaceMonotone_ScanChainType {
extern "C" void* Scaleform_Render_Tessellator_startMonotone(void* context, uint32_t flags);

// The two 32-bit halves of the packed field at 0x10.  src: reasoned name
struct CachedHalves
{
    uint32_t m_uField10;
    uint32_t m_uFlags14;
};

// The packed field at 0x10.  src: reasoned name
union CachedField10
{
    uint64_t m_uPacked;
    CachedHalves m_kHalves;
};

// One cached entry.  src: reasoned name
struct MonotoneType
{
    uint64_t m_uField00;   // 0x00
    uint64_t m_uField08;   // 0x08
    CachedField10 m_kField10;  // 0x10
    uint64_t m_uField18;   // 0x18
};

// The holder of the current entry.  src: reasoned name
struct ScanChainType
{
    uint8_t m_auGap00[8];
    MonotoneType* m_pEntry;  // 0x08
};

// src: reasoned name — caches an entry for the given flags, recycling a stale one.
void Scaleform_Render_Tessellator_replaceMonotone_ScanChainType(void* context, ScanChainType* scan, uint32_t style)
{
    if (style == 0)
        return;

    if (!scan->m_pEntry)
    {
        scan->m_pEntry = (MonotoneType*)Scaleform_Render_Tessellator_startMonotone(context, style);
        return;
    }

    MonotoneType* cached = scan->m_pEntry;
    if (cached->m_kField10.m_kHalves.m_uFlags14 != style && cached->m_uField00 != 0)
    {
        MonotoneType* entry = (MonotoneType*)Scaleform_Render_Tessellator_startMonotone(context, style);
        MonotoneType* old = scan->m_pEntry;
        entry->m_uField00 = old->m_uField00;
        entry->m_uField08 = old->m_uField08;
        entry->m_kField10.m_uPacked = old->m_kField10.m_uPacked;
        entry->m_uField18 = old->m_uField18;

        cached = scan->m_pEntry;
        cached->m_uField00 = 0;
        cached->m_uField08 = 0xffffffffffffffffull;
        cached->m_kField10.m_kHalves.m_uField10 = 0xffffffff;
        cached->m_uField18 = 0;
    }

    cached->m_kField10.m_kHalves.m_uFlags14 = style;
}
}   // namespace ns_Scaleform_Render_Tessellator_replaceMonotone_ScanChainType

// @f4 0x142381220  Scaleform/render/Render_Tessellator.cpp:1980
namespace ns_Scaleform_Render_Tessellator_setMesh {
// src: PC_PDB_2019 0x142381220 (function name, class names)
// src: PDB 1.10.155 (members, parameter and helper names, layouts, base classes, template arguments, slot 0, enum value)
namespace Scaleform
{
    namespace Render
    {
        class LinearHeap;

        // src: PDB 1.10.155 (TessStyleComplex)
        enum
        {
            TessStyleComplex = 0x8000
        };

        // src: PDB 1.10.155 (members, operator[])
        template <class T>
        class ArrayUnsafe
        {
        public:
            T& operator[](unsigned __int64 i) { return Array[i]; }

            LinearHeap* pHeap;
            unsigned __int64 Size;
            T* Array;
        };

        // src: PDB 1.10.155 (members, At, ValueAt)
        template <class T>
        class ArrayMatrix
        {
        public:
            T& At(unsigned __int64 row, unsigned __int64 col) { return Array[row * Size + col]; }
            T ValueAt(unsigned __int64 row, unsigned __int64 col) const { return Array[row * Size + col]; }

            LinearHeap* pHeap;
            unsigned __int64 Size;
            T* Array;
        };

        // src: PDB 1.10.155 (members, PushBack, GetSize, dataPtr, allocPage)
        template <class T, int Shift, int PoolGrowth>
        class ArrayPaged
        {
        public:
            void PushBack(const T& val)
            {
                *dataPtr() = val;
                ++Size;
            }

            unsigned __int64 GetSize() const { return Size; }

        private:
            // the slot for the next element, adding a page when the last one is full
            T* dataPtr()
            {
                unsigned __int64 nb = Size >> Shift;
                if (nb >= NumPages)
                {
                    allocPage(nb);
                }
                return Pages[nb] + (Size & ((1 << Shift) - 1));
            }

            void allocPage(unsigned __int64 nb);

            LinearHeap* pHeap;
            unsigned __int64 Size;
            unsigned __int64 NumPages;
            unsigned __int64 MaxPages;
            T** Pages;
        };

        // src: PDB 1.10.155 (AddArray, size)
        template <class T, int Shift, int PoolGrowth>
        class ArrayJagged
        {
        public:
            void AddArray();

            uint8_t unknown000[0x50];
        };

        // src: PDB 1.10.155 (members)
        struct TessMesh
        {
            unsigned int MeshIdx;
            unsigned int Style1;
            unsigned int Style2;
            unsigned int Flags1;
            unsigned int Flags2;
            unsigned int StartVertex;
            unsigned int VertexCount;
        };

        // src: PDB 1.10.155 (slot 0)
        class TessBase
        {
        public:
            virtual ~TessBase();
        };

        // src: PDB 1.10.155 (base, members, nested type, setMesh)
        class Tessellator : public TessBase
        {
        public:
            struct TriangleType;

        private:
            unsigned int setMesh(unsigned int style);

            uint8_t unknown008[0x1b];
            bool HasComplexFill;
            uint8_t unknown024[0x4];
            ArrayUnsafe<unsigned long> ComplexFlags;
            uint8_t unknown040[0x300];
            ArrayMatrix<unsigned short> StyleMatrix;
            ArrayPaged<TessMesh, 4, 4> Meshes;
            ArrayJagged<TriangleType, 4, 16> MeshTriangles;
            uint8_t unknown3d0[0x198];
        };

        // the mesh of a single style: made on first use for a complex fill, 0 for a simple one
        unsigned int Tessellator::setMesh(unsigned int style)
        {
            if (!HasComplexFill)
            {
                return 0;
            }
            if (StyleMatrix.ValueAt(style, style) == 0xffff)
            {
                unsigned long cf = ComplexFlags[style >> 5] & (1 << (style & 31));
                if (cf)
                {
                    StyleMatrix.At(style, style) = (unsigned short)Meshes.GetSize();
                    TessMesh entry;
                    entry.MeshIdx = (unsigned int)Meshes.GetSize();
                    entry.Style1 = style;
                    entry.Style2 = style;
                    entry.Flags1 = cf ? TessStyleComplex : 0;
                    entry.Flags2 = entry.Flags1;
                    entry.VertexCount = 0;
                    entry.StartVertex = 0;
                    Meshes.PushBack(entry);
                    MeshTriangles.AddArray();
                }
                else
                {
                    StyleMatrix.At(style, style) = 0;
                }
            }
            return StyleMatrix.ValueAt(style, style);
        }
    }
}
}   // namespace ns_Scaleform_Render_Tessellator_setMesh

// @f4 0x142381360  Scaleform/render/Render_Tessellator.cpp:2019
namespace ns_Scaleform_Render_Tessellator_setMesh_2 {
namespace Scaleform {

typedef size_t UPInt;

namespace Render {

class LinearHeap;

struct TessMesh {
    uint32_t MeshIdx;
    uint32_t Style1;
    uint32_t Style2;
    uint32_t Flags1;
    uint32_t Flags2;
    uint32_t StartVertex;
    uint32_t VertexCount;
};

class TessBase {
public:
    virtual ~TessBase();
};

template <typename T>
class ArrayUnsafe {
public:
    LinearHeap* pHeap;
    UPInt Size;
    T* Array;

    const T& operator[](UPInt i) const { return Array[i]; }
};

template <typename T, int PageSh, int PtrPoolInc>
class ArrayPaged {
public:
    enum {
        PageShift = PageSh,
        PageSize = 1 << PageShift,
        PageMask = PageSize - 1
    };

    LinearHeap* pHeap;
    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T** Pages;

private:
    void allocPage(UPInt nb);

public:
    UPInt GetSize() const { return Size; }
    const T& operator[](UPInt i) const { return Pages[i >> PageShift][i & PageMask]; }
    void PushBack(const T& val) {
        UPInt nb = Size >> PageShift;
        if (nb >= NumPages) {
            allocPage(nb);
        }
        Pages[nb][Size & PageMask] = val;
        ++Size;
    }
};

template <typename T>
class ArrayMatrix {
public:
    LinearHeap* pHeap;
    UPInt Width;
    T* Data;

    T& operator()(UPInt r, UPInt c) { return Data[r * Width + c]; }
    const T& operator()(UPInt r, UPInt c) const { return Data[r * Width + c]; }
};

template <typename T, int PageSh, int PtrPoolInc>
class ArrayJagged {
public:
    uint8_t unk00[0x20];
    void AddArray();
};

class Tessellator : public TessBase {
public:
    struct TriangleType {
        uint32_t v1;
        uint32_t v2;
        uint32_t v3;
    };

    LinearHeap* pHeap1;
    LinearHeap* pHeap2;
    uint32_t FillRule;
    float Epsilon;
    bool HasEpsilon;
    bool StrokerMode;
    bool InvasiveMerge;
    bool HasComplexFill;
    uint32_t VertexLimit;
    ArrayUnsafe<unsigned long> ComplexFlags;
    uint8_t unk40[0x300];
    ArrayMatrix<uint16_t> StyleMatrix;
    ArrayPaged<TessMesh, 4, 4> Meshes;
    ArrayJagged<TriangleType, 4, 16> MeshTriangles;

    uint32_t setMesh(uint32_t style1, uint32_t style2);
};

// src: PC_PDB_2019 0x142381360
uint32_t Tessellator::setMesh(uint32_t style1, uint32_t style2) {
    if (!HasComplexFill) {
        return 0;
    }

    if (StyleMatrix(style1, style2) == 0xffff) {
        uint32_t f1 = ComplexFlags[style1 >> 5] & (1u << (style1 & 31));
        uint32_t f2 = ComplexFlags[style2 >> 5] & (1u << (style2 & 31));
        if (f1 | f2) {
            if (f1) {
                f1 = 0x8000u;
            }
            if (f2) {
                f2 = 0x8000u;
            }
            if (f1 == 0) {
                uint32_t tmp = style1;
                style1 = style2;
                style2 = tmp;
                f1 = f2;
                f2 = 0;
            }

            uint16_t meshIdx = static_cast<uint16_t>(Meshes.GetSize());
            uint16_t diag = StyleMatrix(style1, style1);
            if (f2 == 0 && diag != 0xffff && (Meshes[diag].Flags2 & 0x8000) == 0) {
                meshIdx = diag;
            } else {
                TessMesh m;
                m.MeshIdx = static_cast<uint32_t>(Meshes.GetSize());
                m.Style1 = style1;
                m.Style2 = f2 ? style2 : 0u;
                m.Flags1 = f1;
                m.Flags2 = f2;
                m.StartVertex = 0;
                m.VertexCount = 0;
                Meshes.PushBack(m);
                MeshTriangles.AddArray();
            }

            StyleMatrix(style1, style2) = meshIdx;
            StyleMatrix(style2, style1) = meshIdx;
            if (InvasiveMerge) {
                if (StyleMatrix(style1, style1) == 0xffff) {
                    StyleMatrix(style1, style1) = meshIdx;
                }
                if (StyleMatrix(style2, style2) == 0xffff) {
                    StyleMatrix(style2, style2) = meshIdx;
                }
            } else {
                if (StyleMatrix(style1, style1) == 0xffff && f1 != 0 && f2 == 0) {
                    StyleMatrix(style1, style1) = meshIdx;
                }
            }
        } else {
            StyleMatrix(style1, style1) = 0;
            StyleMatrix(style2, style2) = 0;
            StyleMatrix(style1, style2) = 0;
            StyleMatrix(style2, style1) = 0;
        }
    }

    return StyleMatrix(style1, style2);
}

}  // namespace Render
}  // namespace Scaleform
}   // namespace ns_Scaleform_Render_Tessellator_setMesh_2

// @f4 0x142381650  Scaleform/render/Render_Tessellator.cpp:535
namespace ns_Scaleform_Render_Tessellator_setupIntersections {
// src: PC_PDB_2019 0x142381650 (function name, class names)
// src: PDB 1.10.155 (members, layouts, base classes, template arguments, slot 0, helper names)
namespace Scaleform
{
    namespace Render
    {
        class LinearHeap;

        // src: PDB 1.10.155 (members, Clear, PushBack, operator[], GetSize, dataPtr, allocPage)
        template <class T, int Shift, int PoolGrowth>
        class ArrayPaged
        {
        public:
            void Clear() { Size = 0; }

            void PushBack(const T& item)
            {
                *dataPtr() = item;
                ++Size;
            }

            unsigned __int64 GetSize() const { return Size; }

            T& operator[](unsigned __int64 index) { return Pages[index >> Shift][index & ((1 << Shift) - 1)]; }

        private:
            // the slot for the next element, adding a page when the last one is full
            T* dataPtr()
            {
                const unsigned __int64 page = Size >> Shift;
                if (page >= NumPages)
                {
                    allocPage(page);
                }
                return Pages[page] + (Size & ((1 << Shift) - 1));
            }

            void allocPage(unsigned __int64 page);

            LinearHeap* pHeap;
            unsigned __int64 Size;
            unsigned __int64 NumPages;
            unsigned __int64 MaxPages;
            T** Pages;
        };

        // src: PDB 1.10.155 (slot 0)
        class TessBase
        {
        public:
            virtual ~TessBase();
        };

        // src: PDB 1.10.155 (base, members, nested type, setupIntersections)
        class Tessellator : public TessBase
        {
        public:
            // src: PDB 1.10.155 (member)
            struct MonoChainType
            {
                uint8_t unknown000[0x24];
                unsigned int posIntr;
            };

            void setupIntersections();

            uint8_t unknown008[0x128];
            ArrayPaged<MonoChainType*, 4, 8> ActiveChains;
            ArrayPaged<MonoChainType*, 4, 8> InteriorChains;
            ArrayPaged<unsigned int, 4, 16> ValidChains;
            ArrayPaged<unsigned int, 4, 16> InteriorOrder;
        };

        void Tessellator::setupIntersections()
        {
            // every active chain starts out in its own order slot
            InteriorChains.Clear();
            InteriorOrder.Clear();
            for (unsigned __int64 index = 0; index < ActiveChains.GetSize(); index++)
            {
                ActiveChains[index]->posIntr = static_cast<unsigned int>(index);
                InteriorChains.PushBack(ActiveChains[index]);
                InteriorOrder.PushBack(static_cast<unsigned int>(index));
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_Tessellator_setupIntersections

// @f4 0x142381770  Scaleform/render/Render_Tessellator.cpp:2189
namespace ns_Scaleform_Render_Tessellator_splitMesh {
namespace Scaleform {
namespace Alg {

template <class Array, class Less>
void QuickSortSliced(Array& array, size_t first, size_t last, Less less);

} // namespace Alg

namespace Render {

class LinearHeap
{
public:
    void* Alloc(size_t size);
};

struct TessVertex
{
    float x, y;
    unsigned Idx;
    uint16_t Styles[2];
    uint16_t Flags;
    uint16_t Mesh;
};

struct TessMesh
{
    unsigned MeshIdx;
    unsigned Style1, Style2;
    unsigned Flags1, Flags2;
    unsigned StartVertex;
    unsigned VertexCount;
};

template <class T, unsigned PageShift, unsigned PtrPoolInc>
class ArrayPaged
{
public:
    size_t GetSize() const { return Size; }
    T& operator[](size_t index) { return Pages[index >> PageShift][index & PageMask]; }
    T& Back() { return (*this)[Size - 1]; }

    void PushBack(const T& value)
    {
        size_t page = Size >> PageShift;
        if (page >= NumPages)
            allocPage(page);
        Pages[page][Size & PageMask] = value;
        ++Size;
    }

private:
    enum { PageSize = 1 << PageShift, PageMask = PageSize - 1 };

    void allocPage(size_t page)
    {
        if (page >= MaxPages) {
            if (Pages) {
                T** pages = static_cast<T**>(pHeap->Alloc(MaxPages * 2 * sizeof(T*)));
                memcpy(pages, Pages, NumPages * sizeof(T*));
                Pages = pages;
                MaxPages *= 2;
            } else {
                MaxPages = PtrPoolInc;
                Pages = static_cast<T**>(pHeap->Alloc(MaxPages * sizeof(T*)));
            }
        }
        Pages[page] = static_cast<T*>(pHeap->Alloc(PageSize * sizeof(T)));
        ++NumPages;
    }

    LinearHeap* pHeap;
    size_t Size;
    size_t NumPages;
    size_t MaxPages;
    T** Pages;
};

template <>
void ArrayPaged<TessMesh, 4, 4>::allocPage(size_t page);

template <class T, unsigned PageShift, unsigned PtrPoolInc>
class ArrayJagged
{
public:
    struct ArrayType
    {
        size_t Size;
        size_t NumPages;
        size_t MaxPages;
        T** Pages;
    };

    class ArrayAdaptor
    {
    public:
        ArrayAdaptor(const ArrayJagged& arrays, size_t index)
        {
            const size_t size = arrays.Arrays[index].Size;
            T** pages = arrays.Arrays[index].Pages;
            Pages = pages;
            Size = size;
        }
        size_t GetSize() const { return Size; }

    private:
        size_t Size;
        T** Pages;
    };

    size_t GetSize(size_t array) const { return Arrays[array].Size; }
    T& At(size_t array, size_t index)
    {
        return Arrays[array].Pages[index >> PageShift][index & ((1 << PageShift) - 1)];
    }
    bool Split(size_t array, size_t index);

private:
    LinearHeap* pHeap;
    ArrayType* Arrays;
    size_t NumArrays;
    size_t MaxArrays;
};

class Tessellator
{
    struct MonotoneType;

    struct TriangleType
    {
        unsigned v1, v2, v3;
        MonotoneType* monotone;
    };

    struct CmpVer1
    {
        explicit CmpVer1(const ArrayPaged<TessVertex, 4, 16>* vertices) : Vertices(vertices) {}
        const ArrayPaged<TessVertex, 4, 16>* Vertices;
    };

    void splitMesh(TessMesh* mesh);

    unsigned char tessellationOptions[0x24];
    unsigned VertexLimit;
    unsigned char sweepState[0x318 - 0x28];
    ArrayPaged<TessVertex, 4, 16> MeshVertices;
    unsigned char styleMatrix[0x18];
    ArrayPaged<TessMesh, 4, 4> Meshes;
    ArrayJagged<TriangleType, 4, 16> MeshTriangles;
};

// src: PC_PDB_2019 0x142381770
void Tessellator::splitMesh(TessMesh* mesh)
{
    unsigned limit = VertexLimit - VertexLimit / 4;
    unsigned numMeshes = (mesh->VertexCount + limit - 1) / limit;
    unsigned numTriangles = static_cast<unsigned>(MeshTriangles.GetSize(mesh->MeshIdx)) / numMeshes;
    unsigned meshIdx = mesh->MeshIdx;

    ArrayJagged<TriangleType, 4, 16>& meshTriangles = MeshTriangles;
    {
        ArrayJagged<TriangleType, 4, 16>::ArrayAdaptor triangles(meshTriangles, meshIdx);
        Alg::QuickSortSliced(triangles, 0, triangles.GetSize(), CmpVer1(&MeshVertices));
    }

    const size_t triangleCount = MeshTriangles.GetSize(mesh->MeshIdx);
    for (size_t i = 0; i < triangleCount; ++i) {
        const TriangleType& triangle = MeshTriangles.At(meshIdx, i);
        MeshVertices[triangle.v1].Mesh = 0xFFFF;
        MeshVertices[triangle.v2].Mesh = 0xFFFF;
        MeshVertices[triangle.v3].Mesh = 0xFFFF;
    }

    for (size_t i = 1, n = numMeshes; i < n && meshTriangles.Split(meshIdx, numTriangles); ++i) {
        Meshes[meshIdx].VertexCount = unsigned(-1);
        TessMesh newMesh = Meshes[meshIdx];
        newMesh.MeshIdx = static_cast<unsigned>(Meshes.GetSize());
        Meshes.PushBack(newMesh);
        meshIdx = newMesh.MeshIdx;
    }

    for (size_t i = 0; i < Meshes.GetSize(); ++i) {
        if (Meshes[i].VertexCount == unsigned(-1)) {
            for (size_t j = 0, n = MeshTriangles.GetSize(i); j < n; ++j) {
                TriangleType& triangle = MeshTriangles.At(i, j);
                TessVertex& v1 = MeshVertices[triangle.v1];
                TessVertex& v2 = MeshVertices[triangle.v2];
                TessVertex& v3 = MeshVertices[triangle.v3];
                if (v1.Mesh == 0xFFFF)
                    v1.Mesh = static_cast<uint16_t>(i);
                if (v2.Mesh == 0xFFFF)
                    v2.Mesh = static_cast<uint16_t>(i);
                if (v3.Mesh == 0xFFFF)
                    v3.Mesh = static_cast<uint16_t>(i);
                if (v1.Mesh != i) {
                    triangle.v1 = static_cast<unsigned>(MeshVertices.GetSize());
                    MeshVertices.PushBack(v1);
                    MeshVertices.Back().Mesh = static_cast<uint16_t>(i);
                }
                if (v2.Mesh != i) {
                    triangle.v2 = static_cast<unsigned>(MeshVertices.GetSize());
                    MeshVertices.PushBack(v2);
                    MeshVertices.Back().Mesh = static_cast<uint16_t>(i);
                }
                if (v3.Mesh != i) {
                    triangle.v3 = static_cast<unsigned>(MeshVertices.GetSize());
                    MeshVertices.PushBack(v3);
                    MeshVertices.Back().Mesh = static_cast<uint16_t>(i);
                }
            }
        }
    }
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_Tessellator_splitMesh

// @f4 0x142381e70  Scaleform/render/Render_Tessellator.cpp:952
namespace ns_Scaleform_Render_Tessellator_startMonotone {
namespace Scaleform { namespace Render {
template <class T, unsigned SzShift, unsigned PageSize>
class ArrayPaged
{
public:
    unsigned __int64 unk00;
    unsigned __int64 Size;
    unsigned __int64 NumPages;
    unsigned __int64 unk18;
    T** Pages;
private:
    void allocPage(unsigned __int64 aPage) throw();
public:
    T& PushBack(const T& arVal)
    {
        unsigned __int64 uiPage = Size >> 4;
        if (uiPage >= NumPages)
            allocPage(uiPage);
        unsigned __int64 uiSlot = Size & 0xf;
        T* pSlot = Pages[uiPage] + uiSlot;
        *pSlot = arVal;
        ++Size;
        return (*this)[Size - 1];
    }
    T& operator[](unsigned __int64 aIdx) { return Pages[aIdx >> 4][aIdx & 0xf]; }
};
class Tessellator
{
public:
    struct MonotoneType { unsigned __int64 qStart; int iA; int iB; int iC; unsigned int uiStyle; unsigned __int64 qEnd; };
    char unk00[0x2c8];
    ArrayPaged<MonotoneType, 4, 16> Monotones;
    MonotoneType* startMonotone(unsigned int style);
};
// src: PC_PDB_2019 0x142381e70
Tessellator::MonotoneType* Tessellator::startMonotone(unsigned int style)
{
    MonotoneType m;
    m.qStart = 0;
    m.iA = -1;
    m.iB = -1;
    m.iC = -1;
    m.uiStyle = style;
    m.qEnd = 0;
    return &Monotones.PushBack(m);
}
}}
}   // namespace ns_Scaleform_Render_Tessellator_startMonotone

// @f4 0x142381f20  Scaleform/render/Render_Tessellator.cpp:961
namespace ns_Scaleform_Render_Tessellator_startMonotone_ScanChainType {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Tessellator.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: __forceinline is the library's own SF_INLINE (Kernel/SF_Types.h:388) on growMonotone (render/render_tessellator.cpp:854), growMonotone (render/render_tessellator.cpp:925).
// src: PC_PDB_2019 0x142381f20
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef short               SInt16;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
}
namespace Scaleform { namespace Render {
typedef float CoordType;
}}
namespace Scaleform { namespace Render {
class LinearHeap
{
};
template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayPaged
{
public:
    enum PageScale_e
    {
        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };
    void PushBack(const T& val)
    {
        *dataPtr() = val;
        ++Size;
    }
    UPInt GetSize() const
    {
        return Size;
    }
    T& operator [] (UPInt i)
    {
        return Pages[i >> PageShift][i & PageMask];
    }
    T& Back()
    {
        return (*this)[Size - 1];
    }
private:
    void allocPage(UPInt nb);
    T* dataPtr()
    {
        UPInt nb = Size >> PageShift;
        if(nb >= NumPages)
        {
            allocPage(nb);
        }
        return Pages[nb] + (Size & PageMask);
    }
    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};
template<class T> class ArrayUnsafe
{
private:
    LinearHeap* pHeap;
    UPInt       Size;
    T*          Array;
};
}}
namespace Scaleform { namespace Render {
struct TessMesh
{
};
struct TessVertex
{
    CoordType x, y;
    unsigned  Idx;
    UInt16    Styles[2];
    UInt16    Flags;
};
class TessBase
{
public:
    virtual unsigned    GetVertices(TessMesh* mesh, TessVertex* vertices, unsigned num) const = 0;
};
}}
namespace Scaleform { namespace Render {
class Tessellator : public TessBase
{
public:
    enum FillRuleType
    {
        FillNonZero,
        FillEvenOdd,
        FillStroker
    };
    struct SrcVertexType
    {
    };
    struct MonoVertexType
    {
        unsigned        srcVer;
        unsigned        aaVer;
        MonoVertexType* next;
    };
private:
    enum
    {
        LeftFlag    = 0x80000000U,
        VisitedFlag = 0x40000000U
    };
    static inline unsigned verIdx(unsigned v)        { return v & 0x0FFFFFFF; }
    struct PathType
    {
    };
    struct EdgeType
    {
    };
    struct MonoChainType
    {
        unsigned    edge;
        unsigned    end;
        CoordType   ySort;
        CoordType   xb;
        CoordType   xt;
        SInt16      dir;
        UInt16      flags;
        UInt16      leftStyle;
        UInt16      rightStyle;
        UInt16      leftBelow;
        UInt16      leftAbove;
        UInt16      rightBelow;
        UInt16      rightAbove;
    };
    struct IntersectionType
    {
    };
    struct BaseLineType
    {
        CoordType y;
        unsigned  styleLeft;
        unsigned  vertexLeft;
        unsigned  vertexRight;
    };
    struct MonotoneType
    {
        MonoVertexType* start;
        union
        {
            struct
            {
                unsigned    lastIdx;
                unsigned    prevIdx1;
                unsigned    prevIdx2;
            } m;
            struct
            {
                unsigned    startTriangle;
                unsigned    numTriangles;
                unsigned    meshIdx;
            } t;
        }               d;
        BaseLineType*   lowerBase;
    };
    struct ScanChainType
    {
        MonoChainType*  chain;
        MonotoneType*   monotone;
    };
    struct PendingEndType
    {
    };
private:
    typedef ArrayPaged<SrcVertexType, 4, 16>   SrcVertexArray;
    typedef ArrayPaged<TessVertex, 4, 16>      MeshVertexArray;
    typedef ArrayPaged<MonoChainType*, 4, 8>   ChainPtrArray;
    typedef ArrayPaged<ScanChainType, 4, 8>    ScanChainArray;
    typedef ArrayPaged<PendingEndType, 4, 4>   PendingEndArray;
    MonotoneType* startMonotone(unsigned style);
    void startMonotone(ScanChainType* chain, unsigned vertex);
    void connectPendingToLeft    (ScanChainType* chain, unsigned targetVertex);
    void connectPendingToRight   (ScanChainType* chain, unsigned targetVertex);
    void growMonotone(MonotoneType* m, unsigned vertex);
    void growMonotone(ScanChainType* chain, unsigned vertex);
    LinearHeap*                                 pHeap1;
    LinearHeap*                                 pHeap2;
    FillRuleType                                FillRule;
    CoordType                                   Epsilon;
    bool                                        HasEpsilon;
    ArrayUnsafe<UInt32>                         ComplexFlags;
    unsigned                                    MaxStyle;
    ArrayPaged<PathType, 4, 4>                  Paths;
    SrcVertexArray                              SrcVertices;
    unsigned                                    LastVertex;
    ArrayPaged<EdgeType, 4, 16>                 Edges;
    ArrayPaged<MonoChainType, 4, 16>            MonoChains;
    ArrayUnsafe<MonoChainType*>                 MonoChainsSorted;
    ArrayPaged<unsigned, 4, 16>                 Scanbeams;
    ChainPtrArray                               ActiveChains;
    ChainPtrArray                               InteriorChains;
    ArrayPaged<unsigned, 4, 16>                 ValidChains;
    ArrayPaged<unsigned, 4, 16>                 InteriorOrder;
    ArrayPaged<IntersectionType, 4, 4>          Intersections;
    ArrayUnsafe<int>                            StyleCounts;
    CoordType                                   LastX;
    CoordType                                   MinX;
    CoordType                                   MinY;
    CoordType                                   MaxX;
    CoordType                                   MaxY;
    ScanChainArray                              ChainsBelow;
    ScanChainArray                              ChainsAbove;
    ArrayPaged<BaseLineType, 4, 4>              BaseLines;
    PendingEndArray                             PendingEnds;
    ArrayPaged<MonotoneType, 4, 16>             Monotones;
    ArrayPaged<MonoVertexType, 4, 16>           MonoVertices;
    MeshVertexArray                             MeshVertices;
};
}}
namespace Scaleform { namespace Render {
__forceinline void Tessellator::growMonotone(MonotoneType* m, unsigned vertex)
{
    MonoVertexType mv;
    mv.next   = 0;
    mv.srcVer = vertex;
    mv.aaVer  = vertex;
    if(m->start == 0)
    {
        MonoVertices.PushBack(mv);
        m->start    = &MonoVertices.Back();
        m->d.m.prevIdx2 = ~0U;
        m->d.m.prevIdx1 = ~0U;
        m->d.m.lastIdx  = (unsigned)MonoVertices.GetSize() - 1;
    }
    else
    {
        MonoVertexType& last = MonoVertices[m->d.m.lastIdx];
        if(last.srcVer != vertex)
        {
            MonoVertices.PushBack(mv);
            last.next   = &MonoVertices.Back();
            m->d.m.prevIdx2 = m->d.m.prevIdx1;
            m->d.m.prevIdx1 = m->d.m.lastIdx;
            m->d.m.lastIdx  = (unsigned)MonoVertices.GetSize() - 1;
        }
    }
}
__forceinline void Tessellator::growMonotone(ScanChainType* scan, unsigned vertex)
{
    if(scan && scan->monotone)
    {
        MonotoneType* m = scan->monotone;
        if(m->lowerBase)
        {
            if(m->lowerBase->y == MeshVertices[verIdx(vertex)].y)
            {
                m->lowerBase->vertexRight = verIdx(vertex);
            }
            else
            {
                if(vertex & LeftFlag) connectPendingToLeft (scan, vertex);
                else                  connectPendingToRight(scan, vertex);
            }
        }
        else
        {
            growMonotone(m, vertex);
        }
    }
}
void Tessellator::startMonotone(ScanChainType* scan, unsigned vertex)
{
    scan->monotone = 0;
    if(scan->chain->rightAbove)
    {
        scan->monotone = startMonotone(scan->chain->rightAbove);
        growMonotone(scan, vertex);
    }
}
}}
}   // namespace ns_Scaleform_Render_Tessellator_startMonotone_ScanChainType

// @f4 0x142382150  Scaleform/render/Render_Tessellator.cpp:1809
namespace ns_Scaleform_Render_Tessellator_swapChains {
// src: PC_PDB_2019 0x142382150 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, template arguments, Alg::Swap)
namespace Scaleform
{
    namespace Alg
    {
        template <class T>
        inline void Swap(T& a, T& b)
        {
            T temp(a);
            a = b;
            b = temp;
        }
    }

    namespace Render
    {
        class LinearHeap;

        // src: PDB 1.10.155 (members, operator[])
        template <class T, int Shift, int Step>
        class ArrayPaged
        {
        public:
            T& operator[](unsigned __int64 i) { return Pages[i >> Shift][i & ((1 << Shift) - 1)]; }

            LinearHeap* pHeap;
            unsigned __int64 Size;
            unsigned __int64 NumPages;
            unsigned __int64 MaxPages;
            T** Pages;
        };

        // src: PDB 1.10.155 (members)
        class Tessellator
        {
        public:
            struct IntersectionType
            {
                unsigned int pos1;
                unsigned int pos2;
                float y;
            };

            struct MonoChainType
            {
                unsigned int edge;
                unsigned int end;
                float ySort;
                float xb;
                float xt;
                short dir;
                unsigned short flags;
                unsigned short leftStyle;
                unsigned short rightStyle;
                unsigned short leftBelow;
                unsigned short leftAbove;
                unsigned short rightBelow;
                unsigned short rightAbove;
                unsigned int posIntr;
                unsigned int posScan;
            };

        private:
            void swapChains(unsigned int startIn, unsigned int endIn);

            uint8_t unknown000[0x158];
            ArrayPaged<MonoChainType*, 4, 8> InteriorChains;
            uint8_t unknown180[0x28];
            ArrayPaged<unsigned int, 4, 16> InteriorOrder;
            ArrayPaged<IntersectionType, 4, 4> Intersections;
        };

        void Tessellator::swapChains(unsigned int startIn, unsigned int endIn)
        {
            for (unsigned int i = startIn; i < endIn; ++i)
            {
                const IntersectionType& crossing = Intersections[i];
                unsigned int first = InteriorOrder[crossing.pos1];
                unsigned int second = InteriorOrder[crossing.pos2];
                InteriorChains[first]->flags |= 0x10;
                InteriorChains[second]->flags |= 0x10;
                Alg::Swap(InteriorChains[first], InteriorChains[second]);
                Alg::Swap(InteriorOrder[crossing.pos1], InteriorOrder[crossing.pos2]);
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_Tessellator_swapChains

// @f4 0x142384160  Scaleform/render/Render_Tessellator.cpp:3139
namespace ns_Scaleform_Render_Tessellator_triangleRatio {
namespace Scaleform {
namespace Render {

class LinearHeap;

class TessBase { // src: PC_PDB_2019 0x142384160
public:
    virtual ~TessBase();
};

template <class T>
class ArrayUnsafe { // src: PC_PDB_2019 0x142384160
    LinearHeap* pHeap;
    size_t Size;
    T* Array;
};

template <class T, unsigned PageShift, unsigned PagePool>
class ArrayPaged { // src: PC_PDB_2019 0x142384160
public:
    const T& operator[](size_t index) const
    {
        return Pages[index >> PageShift][index & ((size_t(1) << PageShift) - 1)];
    }

private:
    LinearHeap* pHeap;
    size_t Size;
    size_t NumPages;
    size_t MaxPages;
    T** Pages;
};

struct TessVertex { // src: PC_PDB_2019 0x142384160
    float x;
    float y;
    unsigned Idx;
    uint16_t Styles[2];
    uint16_t Flags;
    uint16_t Mesh;
};

namespace Math2D {

float LinePointDistance(float x1, float y1, float x2, float y2, float x, float y); // src: PC_PDB_2019 0x1423738b0

}

class Tessellator : public TessBase { // src: PC_PDB_2019 0x142384160
    enum FillRuleType { FillNonZero, FillEvenOdd };
    struct PathType;
    struct SrcVertexType;
    struct EdgeType;
    struct MonoChainType;
    struct IntersectionType;
    struct ScanChainType;
    struct BaseLineType;
    struct PendingEndType;
    struct MonotoneType;

    struct MonoVertexType {
        unsigned srcVer;
        unsigned aaVer;
        MonoVertexType* next;
    };

    float triangleRatio(MonoVertexType* m1, MonoVertexType* m2, MonoVertexType* m3) const;

    LinearHeap* pHeap1;
    LinearHeap* pHeap2;
    FillRuleType FillRule;
    float Epsilon;
    bool HasEpsilon;
    bool StrokerMode;
    bool InvasiveMerge;
    bool HasComplexFill;
    unsigned VertexLimit;
    ArrayUnsafe<unsigned long> ComplexFlags;
    unsigned MaxStyle;
    ArrayPaged<PathType, 4, 4> Paths;
    ArrayPaged<SrcVertexType, 4, 16> SrcVertices;
    unsigned LastVertex;
    ArrayPaged<EdgeType, 4, 16> Edges;
    ArrayPaged<MonoChainType, 4, 16> MonoChains;
    ArrayUnsafe<MonoChainType*> MonoChainsSorted;
    ArrayPaged<unsigned, 4, 16> Scanbeams;
    ArrayPaged<MonoChainType*, 4, 8> ActiveChains;
    ArrayPaged<MonoChainType*, 4, 8> InteriorChains;
    ArrayPaged<unsigned, 4, 16> ValidChains;
    ArrayPaged<unsigned, 4, 16> InteriorOrder;
    ArrayPaged<IntersectionType, 4, 4> Intersections;
    ArrayUnsafe<int> StyleCounts;
    float LastX;
    float MinX;
    float MinY;
    float MaxX;
    float MaxY;
    ArrayPaged<ScanChainType, 4, 8> ChainsBelow;
    ArrayPaged<ScanChainType, 4, 8> ChainsAbove;
    ArrayPaged<BaseLineType, 4, 4> BaseLines;
    ArrayPaged<PendingEndType, 4, 4> PendingEnds;
    ArrayPaged<MonotoneType, 4, 16> Monotones;
    ArrayPaged<MonoVertexType, 4, 16> MonoVertices;
    ArrayPaged<TessVertex, 4, 16> MeshVertices;
};

// src: PC_PDB_2019 0x142384160
float Tessellator::triangleRatio(MonoVertexType* m1, MonoVertexType* m2, MonoVertexType* m3) const
{
    const unsigned vertexIndexMask = 0x0FFFFFFF;
    const size_t i3 = m3->srcVer & vertexIndexMask;
    const size_t i2 = m2->srcVer & vertexIndexMask;
    const size_t i1 = m1->srcVer & vertexIndexMask;
    const TessVertex& v3 = MeshVertices[i3];
    const TessVertex& v2 = MeshVertices[i2];
    const TessVertex& v1 = MeshVertices[i1];
    return Math2D::LinePointDistance(v1.x, v1.y, v2.x, v2.y, v3.x, v3.y);
}

}
}
}   // namespace ns_Scaleform_Render_Tessellator_triangleRatio

// @f4 0x142384200  Scaleform/render/Render_Tessellator.cpp:3287
namespace ns_Scaleform_Render_Tessellator_triangulateMonotoneAA {
// src: PC_PDB_2019 0x142384200
// Scaleform::Render::Tessellator::triangulateMonotoneAA(MonotoneType*),
// from Scaleform/Render/Render_Tessellator.cpp.

namespace Scaleform {
namespace Render {

typedef float    CoordType;
typedef int16_t  SInt16;
typedef uint16_t UInt16;
typedef uint32_t UInt32;
typedef size_t   UPInt;

class LinearHeap;

// Page-based array used by the tessellator. Pages are fixed-size blocks of
// 1 << PageSh elements; a page is allocated on first use.
template<class T, unsigned PageSh, unsigned PtrPoolInc>
class ArrayPaged
{
public:
    enum PageScale_e
    {
        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };

    typedef T ValueType;

    void Clear()
    {
        Size = 0;
    }

    void PushBack(const T& val)
    {
        *dataPtr() = val;
        ++Size;
    }

    void PopBack()
    {
        if(Size) --Size;
    }

    UPInt GetSize() const
    {
        return Size;
    }

    const T& operator [] (UPInt i) const
    {
        return Pages[i >> PageShift][i & PageMask];
    }

    T& operator [] (UPInt i)
    {
        return Pages[i >> PageShift][i & PageMask];
    }

    const T& Back() const
    {
        return (*this)[Size - 1];
    }

    T& Back()
    {
        return (*this)[Size - 1];
    }

private:
    void allocPage(UPInt nb);

    T* dataPtr()
    {
        UPInt nb = Size >> PageShift;
        if(nb >= NumPages)
        {
            allocPage(nb);
        }
        return Pages[nb] + (Size & PageMask);
    }

    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};

// Jagged array: one page-based array per index.
template<class T, unsigned PageSh, unsigned PtrPoolInc>
class ArrayJagged
{
    struct ArrayType
    {
        UPInt   Size;
        UPInt   NumPages;
        UPInt   MaxPages;
        T**     Pages;
    };

public:
    enum PageScale_e
    {
        ArrayInc  = 16,

        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };

    typedef T ValueType;

    UPInt GetSize(UPInt i) const
    {
        return Arrays[i].Size;
    }

private:
    void allocPage(ArrayType* a, UPInt nb);

    T* dataPtr(UPInt i)
    {
        ArrayType* a = &Arrays[i];
        UPInt nb = a->Size >> PageShift;
        if(nb >= a->NumPages)
        {
            allocPage(a, nb);
        }
        return a->Pages[nb] + (a->Size & PageMask);
    }

    LinearHeap* pHeap;
    ArrayType*  Arrays;
    UPInt       NumArrays;
    UPInt       MaxArrays;
};

template<class T>
class ArrayUnsafe
{
private:
    LinearHeap* pHeap;
    UPInt       Size;
    T*          Array;
};

template<class T>
class ArrayMatrix
{
public:
    const T& At(UPInt i, UPInt j) const { return Array[i * Size + j]; }
          T& At(UPInt i, UPInt j)       { return Array[i * Size + j]; }
    T   ValueAt(UPInt i, UPInt j) const { return Array[i * Size + j]; }

private:
    LinearHeap* pHeap;
    UPInt       Size;
    T*          Array;
};

enum TessStyleFlags
{
    TessStyleTranslucent = 0x0001,
    TessStyleOpaque      = 0x0002,
    TessStyleFactorHalf  = 0x0004,
    TessStyleFactorOne   = 0x0008,
    TessStyleMixColors   = 0x0010,
    TessStyleUseColor2   = 0x0020,
    TessStyleComplex     = 0x8000
};

struct TessMesh
{
    unsigned MeshIdx;
    unsigned Style1;
    unsigned Style2;
    unsigned Flags1;
    unsigned Flags2;
    unsigned StartVertex;
    unsigned VertexCount;
};

// The tessellator's polymorphic base; only the vfptr slot matters for layout.
class TessBase
{
protected:
    void* vfptr;
};

class Tessellator : public TessBase
{
public:
    enum FillRuleType
    {
        FillNonZero,
        FillEvenOdd,
        FillStroker
    };

    struct SrcVertexType
    {
        CoordType x, y;
    };

    struct MonoVertexType
    {
        unsigned        srcVer;
        unsigned        aaVer;
        MonoVertexType* next;
    };

    struct TriangleType
    {
        union
        {
            struct { MonoVertexType *v1, *v2, *v3; } m;
            struct { unsigned v1, v2, v3; } t;
        } d;
    };

private:
    enum EdgeFlags_e
    {
        EndChainFlag    = 1 << 1,
        VisibleChain    = 1 << 2,
        EventFlag       = 1 << 3,
        HasIntersection = 1 << 4
    };

    enum
    {
        LeftFlag    = 0x80000000U,
        VisitedFlag = 0x40000000U
    };

    static inline bool isLeft(unsigned v)        { return (v & LeftFlag) != 0; }

    struct PathType
    {
        unsigned start;
        unsigned end;
        unsigned leftStyle;
        unsigned rightStyle;
    };

    struct EdgeType
    {
        unsigned  lower;
        CoordType slope;
    };

    struct MonoChainType
    {
        unsigned    edge;
        unsigned    end;
        CoordType   ySort;
        CoordType   xb;
        CoordType   xt;
        SInt16      dir;
        UInt16      flags;
        UInt16      leftStyle;
        UInt16      rightStyle;
        UInt16      leftBelow;
        UInt16      leftAbove;
        UInt16      rightBelow;
        UInt16      rightAbove;
        unsigned    posIntr;
        unsigned    posScan;
    };

    struct IntersectionType;
    struct BaseLineType;
    struct ScanChainType;
    struct PendingEndType;
    struct MonotoneType;
    struct TmpEdgeAAType;
    struct EdgeAAType;
    struct OuterEdgeType;
    struct StrokerEdgeType;
    struct InnerQuadType;
    struct StarVertexType;
    struct TessVertex;

    void triangulateMonotoneAA(MonotoneType* m);
    void triangulateMountainAA();
    unsigned setMesh(unsigned style);

    LinearHeap*                                 pHeap1;
    LinearHeap*                                 pHeap2;
    FillRuleType                                FillRule;
    CoordType                                   Epsilon;
    bool                                        HasEpsilon;
    bool                                        StrokerMode;
    bool                                        InvasiveMerge;
    bool                                        HasComplexFill;
    unsigned                                    VertexLimit;

    ArrayUnsafe<unsigned long>                  ComplexFlags;
    unsigned                                    MaxStyle;
    ArrayPaged<PathType, 4, 4>                  Paths;
    ArrayPaged<SrcVertexType, 4, 16>            SrcVertices;
    unsigned                                    LastVertex;
    ArrayPaged<EdgeType, 4, 16>                 Edges;
    ArrayPaged<MonoChainType, 4, 16>            MonoChains;
    ArrayUnsafe<MonoChainType*>                 MonoChainsSorted;
    ArrayPaged<unsigned, 4, 16>                 Scanbeams;

    ArrayPaged<MonoChainType*, 4, 8>            ActiveChains;
    ArrayPaged<MonoChainType*, 4, 8>            InteriorChains;
    ArrayPaged<unsigned, 4, 16>                 ValidChains;
    ArrayPaged<unsigned, 4, 16>                 InteriorOrder;
    ArrayPaged<IntersectionType, 4, 4>          Intersections;

    ArrayUnsafe<int>                            StyleCounts;

    CoordType                                   LastX;
    CoordType                                   MinX;
    CoordType                                   MinY;
    CoordType                                   MaxX;
    CoordType                                   MaxY;

    ArrayPaged<ScanChainType, 4, 8>             ChainsBelow;
    ArrayPaged<ScanChainType, 4, 8>             ChainsAbove;
    ArrayPaged<BaseLineType, 4, 4>              BaseLines;
    ArrayPaged<PendingEndType, 4, 4>            PendingEnds;

    ArrayPaged<MonotoneType, 4, 16>             Monotones;
    ArrayPaged<MonoVertexType, 4, 16>           MonoVertices;
    ArrayPaged<TessVertex, 4, 16>               MeshVertices;

    ArrayMatrix<UInt16>                         StyleMatrix;
    ArrayPaged<TessMesh, 4, 4>                  Meshes;
    ArrayJagged<TriangleType, 4, 16>            MeshTriangles;

    unsigned                                    MonoStyle;
    unsigned                                    MeshIdx;
    unsigned                                    FactorOneFlag;

    CoordType                                   EdgeAAWidth;
    bool                                        EdgeAAFlag;
    CoordType                                   IntersectionEpsilon;
    ArrayPaged<MonoVertexType*, 4, 8>           LeftChain;
    ArrayPaged<MonoVertexType*, 4, 8>           RightChain;
    ArrayPaged<TmpEdgeAAType, 3, 4>             TmpEdgeFan;
    ArrayUnsafe<EdgeAAType>                     EdgeFans;
    ArrayPaged<unsigned, 3, 4>                  StartFan;
    ArrayPaged<unsigned, 3, 4>                  EndFan;
    ArrayPaged<OuterEdgeType, 4, 16>            OuterEdges;
    ArrayPaged<StrokerEdgeType, 4, 16>          StrokerEdges;

    ArrayPaged<MonoVertexType*, 4, 2>           MonoStack;
    ArrayPaged<InnerQuadType, 4, 16>            InnerQuads;

    ArrayPaged<StarVertexType, 4, 16>           StarVertices;

    int                                         FakeVar;
};

struct Tessellator::MonotoneType
{
    MonoVertexType* start;
    union
    {
        struct
        {
            unsigned    lastIdx;
            unsigned    prevIdx1;
            unsigned    prevIdx2;
        } m;
        struct
        {
            unsigned    startTriangle;
            unsigned    numTriangles;
            unsigned    meshIdx;
        } t;
    } d;
    unsigned        style;
    BaseLineType*   lowerBase;
};

void Tessellator::triangulateMonotoneAA(MonotoneType* m)
{
    MonoVertexType* vertex = m->start;
    MonoStyle = m->style;

    MeshIdx = setMesh(MonoStyle);
    FactorOneFlag = TessStyleOpaque |
        ((MonoStyle == Meshes[MeshIdx].Style1) ? TessStyleFactorOne : 0);
    Meshes[MeshIdx].Flags1 |= FactorOneFlag & TessStyleFactorOne;

    m->d.t.startTriangle = ~0U;
    m->d.t.numTriangles  = 0;
    m->d.t.meshIdx = MeshIdx;

    if(vertex == 0 || vertex->next == 0 || vertex->next->next == 0)
    {
        return;
    }

    m->d.t.startTriangle = (unsigned)MeshTriangles.GetSize(MeshIdx);

    MonoStack.Clear();
    MonoStack.PushBack(vertex); vertex = vertex->next;
    MonoStack.PushBack(vertex); vertex = vertex->next;

    while(vertex)
    {
        MonoVertexType* topStrip = vertex;
        MonoVertexType* topStack = MonoStack.Back();
        MonoStack.PushBack(topStrip);
        if(isLeft(topStrip->srcVer) != isLeft(topStack->srcVer))
        {
            triangulateMountainAA();
            MonoStack.Clear();
            MonoStack.PushBack(topStack);
            MonoStack.PushBack(topStrip);
        }
        vertex = vertex->next;
    }
    triangulateMountainAA();

    m->d.t.numTriangles = (unsigned)MeshTriangles.GetSize(MeshIdx) - m->d.t.startTriangle;
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_Tessellator_triangulateMonotoneAA

// @f4 0x142384480  Scaleform/render/Render_Tessellator.cpp:3152
namespace ns_Scaleform_Render_Tessellator_triangulateMountainAA {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Tessellator.cpp, Tessellator::triangulateMountainAA
// src: PC_PDB_2019 0x142384480

namespace Scaleform {

typedef size_t UPInt;
typedef unsigned short UInt16;

namespace Render {

typedef float CoordType;

class LinearHeap
{
public:
    void* Alloc(UPInt size);
};

template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayPaged
{
public:
    enum PageScale_e
    {
        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };

    typedef T ValueType;

    UPInt GetSize() const
    {
        return Size;
    }

    const T& operator [] (UPInt i) const
    {
        return Pages[i >> PageShift][i & PageMask];
    }

    T& operator [] (UPInt i)
    {
        return Pages[i >> PageShift][i & PageMask];
    }

    const T& Back() const { return (*this)[Size-1]; }
    T&       Back()       { return (*this)[Size-1]; }

private:
    ArrayPaged(const ArrayPaged<T,PageSh,PtrPoolInc>& v);
    const ArrayPaged<T,PageSh,PtrPoolInc>& operator = (const ArrayPaged<T,PageSh,PtrPoolInc>& v);

    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};

struct TessVertex
{
    CoordType x, y;
    unsigned  Idx;
    UInt16    Styles[2];
    UInt16    Flags;
    UInt16    Mesh;
};

extern "C" float sqrtf(float);

namespace Math2D {

inline CoordType Distance(CoordType x1, CoordType y1,
                          CoordType x2, CoordType y2)
{
    CoordType dx = x2 - x1;
    CoordType dy = y2 - y1;
    return sqrtf(dx * dx + dy * dy);
}

CoordType LinePointDistance(CoordType x1, CoordType y1,
                            CoordType x2, CoordType y2,
                            CoordType x,  CoordType y)
{
    CoordType dx = x2-x1;
    CoordType dy = y2-y1;
    CoordType d = sqrtf(dx * dx + dy * dy);
    if(d == 0)
    {
        return Distance(x1, y1, x, y);
    }
    return ((x - x2) * dy - (y - y2) * dx) / d;
}

template<class V1, class V2, class V3>
inline CoordType LinePointDistance(const V1& v1, const V2& v2, const V3& v)
{
    return LinePointDistance(v1.x, v1.y, v2.x, v2.y, v.x, v.y);
}

template<class V1, class V2, class V3>
inline CoordType CrossProduct(const V1& v1, const V2& v2, const V3& v)
{
    return (v.x - v2.x)*(v2.y - v1.y) - (v.y - v2.y)*(v2.x - v1.x);
}

}

class TessBase
{
public:
    virtual ~TessBase();
};

class Tessellator : public TessBase
{
public:
    struct MonoVertexType
    {
        unsigned        srcVer;
        unsigned        aaVer;
        MonoVertexType* next;
    };

    static inline unsigned verIdx(unsigned v) { return v & 0x0FFFFFFF; }


private:
    void triangulateMountainAA();
private:
    inline CoordType triangleRatio(MonoVertexType* m1, MonoVertexType* m2, MonoVertexType* m3) const;
    void addTriangleAA(MonoVertexType* v1, MonoVertexType* v2, MonoVertexType* v3, CoordType cp);

    char                                       Pad0[0x318 - 8];
    ArrayPaged<TessVertex, 4, 16>              MeshVertices;
    char                                       Pad1[0x3ac - 0x340];
    CoordType                                  EdgeAAWidth;
    char                                       Pad2[0x4e8 - 0x3b0];
    ArrayPaged<MonoVertexType*, 4, 2>          MonoStack;
};

inline CoordType
Tessellator::triangleRatio(MonoVertexType* m1, MonoVertexType* m2, MonoVertexType* m3) const
{
    return Math2D::LinePointDistance(MeshVertices[verIdx(m1->srcVer)],
                                     MeshVertices[verIdx(m2->srcVer)],
                                     MeshVertices[verIdx(m3->srcVer)]);
}

void Tessellator::triangulateMountainAA()
{
    if (MonoStack.GetSize() > 2)
    {
        UPInt i;
        CoordType s = 0;
        unsigned ear = ~0U;

        const TessVertex& v1 = MeshVertices[verIdx(MonoStack[0]->srcVer)];
        const TessVertex& v2 = MeshVertices[verIdx(MonoStack.Back()->srcVer)];
        for(i = 1; i+1 < MonoStack.GetSize(); ++i)
        {
            const TessVertex& v = MeshVertices[verIdx(MonoStack[i]->srcVer)];
            s += Math2D::CrossProduct(v1, v2, v);
        }
        int      d = (s > 0) ? +1 : -1;
        unsigned n1 = 0;
        unsigned n2 = (unsigned)MonoStack.GetSize();

        while(n2 > n1+3)
        {
            CoordType s1, s2, s3, s4;
            s1 = triangleRatio(MonoStack[n1+2], MonoStack[n1+0], MonoStack[n1+1]);
            s2 = triangleRatio(MonoStack[n1+3], MonoStack[n1+1], MonoStack[n1+2]);
            s3 = triangleRatio(MonoStack[n2-1], MonoStack[n2-3], MonoStack[n2-2]);
            s4 = triangleRatio(MonoStack[n2-2], MonoStack[n2-4], MonoStack[n2-3]);

            ear = ~0U;
            if (d > 0)
            {
                s = -EdgeAAWidth;
                if(s1 < 0 && s2 < 0)
                {
                    if(s1 < s) { s = s1; ear = n1+1; }
                    if(s2 < s) { s = s2; ear = n1+2; }
                }
                if(s2 < 0 && s4 < 0)
                {
                    if(s3 < s) { s = s3; ear = n2-2; }
                    if(s4 < s) { s = s4; ear = n2-3; }
                }
            }
            else
            {
                s = +EdgeAAWidth;
                if(s1 > 0 && s2 > 0)
                {
                    if(s1 > s) { s = s1; ear = n1+1; }
                    if(s2 > s) { s = s2; ear = n1+2; }
                }
                if(s3 > 0 && s4 > 0)
                {
                    if(s3 > s) { s = s3; ear = n2-2; }
                    if(s4 > s) { s = s4; ear = n2-3; }
                }
            }

            if(ear != ~0U)
            {
                addTriangleAA(MonoStack[ear-d], MonoStack[ear], MonoStack[ear+d], 0);
                if (ear == n1+1)
                {
                    MonoStack[n1+1] = MonoStack[n1+0]; ++n1;
                }
                else if(ear == n1+2)
                {
                    MonoStack[n1+2] = MonoStack[n1+1];
                    MonoStack[n1+1] = MonoStack[n1+0]; ++n1;
                }
                else if(ear == n2-2)
                {
                    MonoStack[n2-2] = MonoStack[n2-1]; --n2;
                }
                else
                {
                    MonoStack[n2-3] = MonoStack[n2-2];
                    MonoStack[n2-2] = MonoStack[n2-1]; --n2;
                }
            }
            else
            {
                s = 0;
                for (i = n1+1; i+1 < n2; ++i)
                {
                    s1 = triangleRatio(MonoStack[i+1], MonoStack[i-1], MonoStack[i]);
                    if (d > 0) { if (s1 < s) { s = s1; ear = (unsigned)i; }}
                    else       { if (s1 > s) { s = s1; ear = (unsigned)i; }}
                }
                if(ear == ~0U)
                {
                    return;
                }
                addTriangleAA(MonoStack[ear-d], MonoStack[ear], MonoStack[ear+d], 0);
                for (i = ear+1; i < n2; ++i)
                {
                    MonoStack[i-1] = MonoStack[i];
                }
                n2--;
            }
        }
        addTriangleAA(MonoStack[n1+1-d], MonoStack[n1+1], MonoStack[n1+1+d], 0);
    }
}

}}
}   // namespace ns_Scaleform_Render_Tessellator_triangulateMountainAA

// @f4 0x142384e40  Scaleform/render/Render_Tessellator.cpp:3382
namespace ns_Scaleform_Render_Tessellator_unflipTriangles {
namespace Scaleform {
namespace Render {

class LinearHeap;

template <class T, unsigned PageShift, unsigned InitialPages>
class ArrayPaged {
public:
    T& operator[](size_t index) { return Pages[index >> PageShift][index & ((1u << PageShift) - 1)]; }

private:
    LinearHeap* Heap;
    size_t Size;
    size_t NumPages;
    size_t MaxPages;
    T** Pages;
};

template <class T, unsigned PageShift, unsigned InitialPages>
class ArrayJagged {
public:
    size_t GetSize() const { return Size; }
    size_t GetSize(size_t array) const { return Arrays[array].Size; }
    T& At(size_t array, size_t index) {
        return Arrays[array].Pages[index >> PageShift][index & ((1u << PageShift) - 1)];
    }

private:
    struct ArrayType {
        size_t Size;
        size_t NumPages;
        size_t MaxPages;
        T** Pages;
    };

    LinearHeap* Heap;
    ArrayType* Arrays;
    size_t Size;
    size_t Capacity;
};

struct TessVertex {
    float x;
    float y;
    unsigned Index;
    unsigned short Styles[2];
    unsigned short Flags;
    unsigned short Mesh;
};

class Tessellator {
    struct MonoVertexType {
        unsigned ver;
        unsigned aaVer;
        MonoVertexType* next;
    };

    struct TriangleType {
        MonoVertexType* ver1;
        MonoVertexType* ver2;
        MonoVertexType* ver3;
    };

    unsigned char workingGeometry[0x318];
    ArrayPaged<TessVertex, 4, 16> MeshVertices;
    unsigned char meshWork[0x40];
    ArrayJagged<TriangleType, 4, 16> MeshTriangles;
    unsigned char tessellationParams[0x14];
    float IntersectionEpsilon;

    void unflipTriangles();
};

static inline float reversedCrossProduct(const TessVertex& a, const TessVertex& b, const TessVertex& c) {
    return (b.y - a.y) * (c.x - b.x) - (b.x - a.x) * (c.y - b.y);
}

void Tessellator::unflipTriangles() { // src: shared symbol map
    const unsigned vertexMask = 0x0FFFFFFF;
    unsigned pass = 0;
    bool flipped;
    do {
        if (pass >= 8)
            break;
        flipped = false;
        for (size_t mesh = 0; mesh < MeshTriangles.GetSize(); ++mesh) {
            const size_t triangleCount = MeshTriangles.GetSize(mesh);
            for (size_t index = 0; index < triangleCount; ++index) {
                const TriangleType& triangle = MeshTriangles.At(mesh, index);
                const TessVertex& a = MeshVertices[triangle.ver1->ver & vertexMask];
                const TessVertex& b = MeshVertices[triangle.ver2->ver & vertexMask];
                const TessVertex& c = MeshVertices[triangle.ver3->ver & vertexMask];
                TessVertex& aa = MeshVertices[triangle.ver1->aaVer & vertexMask];
                TessVertex& ab = MeshVertices[triangle.ver2->aaVer & vertexMask];
                TessVertex& ac = MeshVertices[triangle.ver3->aaVer & vertexMask];

                if (reversedCrossProduct(aa, ab, ac) >= 0.0f) {
                    const float dx1 = ab.x - aa.x;
                    const float dy1 = ab.y - aa.y;
                    const float dx2 = ac.x - ab.x;
                    const float dy2 = ac.y - ab.y;
                    const float len1 = dy1 * dy1 + dx1 * dx1;
                    const float len2 = dy2 * dy2 + dx2 * dx2;
                    const float dx3 = aa.x - ac.x;
                    const float dy3 = aa.y - ac.y;
                    const float len3 = dy3 * dy3 + dx3 * dx3;
                    const float epsilon = sqrtf(len2 + len1 + len3) * IntersectionEpsilon;
                    int longest;
                    if (len1 > len2)
                        longest = len1 > len3 ? 1 : 3;
                    else
                        longest = len2 > len3 ? 2 : 3;

                    // Intersect the opposite vertex's return path with the longest edge.
                    // On a hit, move it one eighth of the way from the edge toward its original position.
                    switch (longest) {
                    case 1: {
                        const float moveX = c.x - ac.x;
                        const float moveY = c.y - ac.y;
                        const float denominator = (ab.y - aa.y) * moveX - (ab.x - aa.x) * moveY;
                        if (!(epsilon > static_cast<float>(fabs(static_cast<double>(denominator))))) {
                            const float t = ((ac.y - aa.y) * (ab.x - aa.x) -
                                             (ac.x - aa.x) * (ab.y - aa.y)) / denominator;
                            if (!(t <= 0.0f || t >= 1.0f)) {
                                const float x = moveX * t + ac.x;
                                const float y = moveY * t + ac.y;
                                ac.x = (c.x - x) * 0.125f + x;
                                ac.y = (c.y - y) * 0.125f + y;
                                break;
                            }
                        }
                        ac.x = c.x;
                        ac.y = c.y;
                        break;
                    }
                    case 2: {
                        const float moveX = a.x - aa.x;
                        const float moveY = a.y - aa.y;
                        const float denominator = (ac.y - ab.y) * moveX - (ac.x - ab.x) * moveY;
                        if (!(epsilon > static_cast<float>(fabs(static_cast<double>(denominator))))) {
                            const float t = ((aa.y - ab.y) * (ac.x - ab.x) -
                                             (aa.x - ab.x) * (ac.y - ab.y)) / denominator;
                            if (!(t <= 0.0f || t >= 1.0f)) {
                                const float x = moveX * t + aa.x;
                                const float y = moveY * t + aa.y;
                                aa.x = (a.x - x) * 0.125f + x;
                                aa.y = (a.y - y) * 0.125f + y;
                                break;
                            }
                        }
                        aa.x = a.x;
                        aa.y = a.y;
                        break;
                    }
                    case 3: {
                        const float denominator = dy3 * (b.x - ab.x) - dx3 * (b.y - ab.y);
                        if (!(epsilon > static_cast<float>(fabs(static_cast<double>(denominator))))) {
                            const float t = ((ab.y - ac.y) * dx3 - (ab.x - ac.x) * dy3) / denominator;
                            if (!(t <= 0.0f || t >= 1.0f)) {
                                const float x = ab.x + t * (b.x - ab.x);
                                const float y = ab.y + t * (b.y - ab.y);
                                ab.x = (b.x - x) * 0.125f + x;
                                ab.y = (b.y - y) * 0.125f + y;
                                break;
                            }
                        }
                        ab.x = b.x;
                        ab.y = b.y;
                        break;
                    }
                    }

                    // If the triangle is still flipped, restore the original positions.
                    float area = ab.y - aa.y;
                    area *= ac.x - ab.x;
                    float otherArea = ab.x - aa.x;
                    otherArea *= ac.y - ab.y;
                    area -= otherArea;
                    if (area >= 0.0f) {
                        aa.x = a.x;
                        aa.y = a.y;
                        ab.x = b.x;
                        ab.y = b.y;
                        ac.x = c.x;
                        ac.y = c.y;
                    }
                    flipped = true;
                }
            }
        }
        ++pass;
    } while (flipped);
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_Tessellator_unflipTriangles
