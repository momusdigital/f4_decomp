// Functions of Scaleform/render/Render_Stroker in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <math.h>

// @f4 0x1423856c0  Scaleform/kernel/sf_alg.h:171
namespace ns_Scaleform_Alg_QuickSortSliced_StrokeSorter {
namespace Scaleform {
namespace Alg {
struct SortedPathType {
    uint64_t unk00;
    uint64_t unk08;
};
struct ArrayUnsafe_SortedPath {
    uint64_t unk00;
    uint64_t unk08;
    SortedPathType* Data;
    SortedPathType& operator[](size_t i) { return Data[i]; }
};

template <class T>
static __forceinline void Swap(T& a, T& b) {
    T temp = a;
    a = b;
    b = temp;
}

// src: PC_PDB_2019 0x1423856c0
void QuickSortSliced(
    ArrayUnsafe_SortedPath& arr,
    size_t start,
    size_t end,
    bool (*less)(const SortedPathType&, const SortedPathType&)) {
    enum {
        Threshold = 9
    };

    if (end - start < 2) {
        return;
    }

    intptr_t stack[80];
    intptr_t* top = stack;
    intptr_t base = static_cast<intptr_t>(start);
    intptr_t limit = static_cast<intptr_t>(end);

    for (;;) {
        intptr_t len = limit - base;
        intptr_t i;
        intptr_t j;
        intptr_t pivot;

        if (len > Threshold) {
            pivot = base + len / 2;
            Swap(arr[base], arr[pivot]);

            i = base + 1;
            j = limit - 1;

            if (less(arr[j], arr[i])) {
                Swap(arr[j], arr[i]);
            }
            if (less(arr[base], arr[i])) {
                Swap(arr[base], arr[i]);
            }
            if (less(arr[j], arr[base])) {
                Swap(arr[j], arr[base]);
            }

            for (;;) {
                do {
                    i++;
                } while (less(arr[i], arr[base]));
                do {
                    j--;
                } while (less(arr[base], arr[j]));

                if (i > j) {
                    break;
                }

                Swap(arr[i], arr[j]);
            }

            Swap(arr[base], arr[j]);

            if (j - base > limit - i) {
                top[0] = base;
                top[1] = j;
                base = i;
            } else {
                top[0] = i;
                top[1] = limit;
                limit = j;
            }
            top += 2;
        } else {
            j = base;
            i = j + 1;

            for (; i < limit; j = i, i++) {
                for (; less(arr[j + 1], arr[j]); j--) {
                    Swap(arr[j + 1], arr[j]);
                    if (j == base) {
                        break;
                    }
                }
            }
            if (top > stack) {
                top -= 2;
                base = top[0];
                limit = top[1];
            } else {
                break;
            }
        }
    }
}

}  // namespace Alg
}  // namespace Scaleform
}   // namespace ns_Scaleform_Alg_QuickSortSliced_StrokeSorter

// @f4 0x142386ad0  Scaleform/render/Render_Stroker.cpp:791
namespace ns_Scaleform_Render_StrokeSorter_GenerateDashes {
// src: PC_PDB_2019 0x142386ad0 (function name, parameter names, local names)
// src: PDB 1.10.155 (class, struct and member names, layouts and virtual slots of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (enum SegmentType)
        enum SegmentType
        {
            Seg_MoveTo = 0,
            Seg_LineTo = 1,
            Seg_QuadTo = 2,
            Seg_CubicTo = 3,
            Seg_EndPath = 4
        };

        // src: PDB 1.10.155 (struct ToleranceParams)
        struct ToleranceParams
        {
            float Epsilon;
            float CurveTolerance;
            float CollinearityTolerance;
            float IntersectionEpsilon;
            float FillLowerScale;
            float FillUpperScale;
            float FillAliasedLowerScale;
            float FillAliasedUpperScale;
            float StrokeLowerScale;
            float StrokeUpperScale;
            float HintedStrokeLowerScale;
            float HintedStrokeUpperScale;
            float Scale9LowerScale;
            float Scale9UpperScale;
            float EdgeAAScale;
            float MorphTolerance;
            float MinDet3D;
            float MinScale3D;

            ToleranceParams();
        };

        // src: PDB 1.10.155 (struct DashArray: the reference-counted base is named by offset)
        struct DashArray
        {
            enum
            {
                MaxDashes = 8
            };

            virtual ~DashArray();
            int RefCount;
            unsigned char gap00c[4];
            float Dashes[MaxDashes * 2];
            float DashStart;
            unsigned DashCount;
        };

        // src: PDB 1.10.155 (class LinearHeap, the allocator the paged arrays use; Alloc stays in the library)
        class LinearHeap
        {
        public:
            void* Alloc(size_t size);
        };

        // src: PDB 1.10.155 (class template ArrayPaged: pages of 1 << ShiftBits elements behind a pointer pool taken from the linear heap)
        template <class T, unsigned ShiftBits, unsigned PoolGrowth>
        class ArrayPaged
        {
        public:
            enum
            {
                PageShift = ShiftBits,
                PageSize = 1 << PageShift,
                PageMask = PageSize - 1
            };

            void ClearAndRelease()
            {
                Size = NumPages = MaxPages = 0;
                Pages = 0;
            }

            void PushBack(const T& val)
            {
                *dataPtr() = val;
                ++Size;
            }

            size_t GetSize() const { return Size; }

            const T& operator[](size_t index) const { return Pages[index >> PageShift][index & PageMask]; }
            T& operator[](size_t index) { return Pages[index >> PageShift][index & PageMask]; }
            T& Back() { return (*this)[Size - 1]; }

        private:
            void allocPage(size_t nb)
            {
                if (nb >= MaxPages)
                {
                    if (Pages)
                    {
                        T** grown = (T**)pHeap->Alloc((MaxPages * 2) * sizeof(T*));
                        memcpy(grown, Pages, NumPages * sizeof(T*));
                        Pages = grown;
                        MaxPages *= 2;
                    }
                    else
                    {
                        Pages = (T**)pHeap->Alloc((MaxPages = PoolGrowth) * sizeof(T*));
                    }
                }
                Pages[nb] = (T*)pHeap->Alloc(PageSize * sizeof(T));
                NumPages++;
            }

            T* dataPtr()
            {
                size_t page = Size >> PageShift;
                if (page >= NumPages)
                {
                    allocPage(page);
                }
                return Pages[page] + (Size & PageMask);
            }

            LinearHeap* pHeap;
            size_t Size;
            size_t NumPages;
            size_t MaxPages;
            T** Pages;
        };

        class TessMesh;
        class TessVertex;

        // src: PDB 1.10.155 (class TessBase: the slots are named by the library's names where used here, the others by their offset)
        class TessBase
        {
        public:
            virtual ~TessBase();
            virtual void unknown008() = 0;
            virtual void unknown010() = 0;
            virtual void unknown018() = 0;
            virtual void AddVertex(float, float) = 0;
            virtual void unknown028() = 0;
            virtual void FinalizePath(unsigned, unsigned, bool, bool) = 0;
            virtual void unknown038() = 0;
            virtual void unknown040() = 0;
            virtual void unknown048() = 0;
            virtual void unknown050() = 0;
            virtual void unknown058() = 0;
            virtual void unknown060() = 0;
            virtual void unknown068() = 0;
            virtual void unknown070() = 0;
            virtual void unknown078() = 0;
        };

        void TessellateQuadCurve(TessBase* tess, const ToleranceParams& tolerance, float x1, float y1, float x2, float y2);
        void TessellateCubicCurve(TessBase* tess, const ToleranceParams& tolerance, float x1, float y1, float x2, float y2, float x3, float y3);

        class DashGenerator;

        // src: PDB 1.10.155 (class StrokeSorter: the path and vertex arrays; the unused slots are named by offset, the gaps by offset)
        class StrokeSorter : public TessBase
        {
            enum
            {
                NumVerMask = 0x0FFFFFFF,
                ClosedFlag = 0x20000000
            };

            struct PathType
            {
                unsigned start;
                unsigned numVer;
            };

        public:
            struct VertexType
            {
                float x;
                float y;
                float Dist;
                unsigned char segType;
                bool snapX;
                bool snapY;
            };

            typedef ArrayPaged<VertexType, 4, 16> VertexArrayType;
            typedef ArrayPaged<PathType, 4, 16> PathArrayType;

            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void AddVertex(float x, float y);
            virtual void unknown028();
            virtual void FinalizePath(unsigned closeFlag, unsigned, bool, bool);

            void GenerateDashes(const DashArray* da, const ToleranceParams& param, float scale);

            unsigned GetPathCount() const { return (unsigned)OutPaths.GetSize(); }

            bool IsClosed(unsigned pathIdx) const { return (OutPaths[pathIdx].numVer & ClosedFlag) != 0; }

            unsigned GetVertexCount(unsigned pathIdx) const { return OutPaths[pathIdx].numVer & NumVerMask; }

            const VertexType& GetVertex(unsigned pathIdx, unsigned verIdx) const
            {
                const PathType& path = OutPaths[pathIdx];
                unsigned count = path.numVer & NumVerMask;
                return OutVertices[path.start + ((verIdx < count) ? verIdx : verIdx - count)];
            }

        private:
            LinearHeap* pHeap;
            VertexArrayType SrcVertices;
            PathArrayType SrcPaths;
            unsigned char gap060[0x18];
            VertexArrayType OutVertices;
            PathArrayType OutPaths;
            unsigned LastVertex;
        };

        namespace Math2D
        {
            // src: PDB 1.10.155 (function template Math2D::Distance and its parameter names; the body is written after the Scaleform GFx 4.3 source)
            template <class FirstPoint, class SecondPoint>
            inline float Distance(const FirstPoint& v1, const SecondPoint& v2)
            {
                float deltaX = v2.x - v1.x;
                float deltaY = v2.y - v1.y;
                return sqrtf(deltaX * deltaX + deltaY * deltaY);
            }
        }

        // src: PDB 1.10.155 (class DashGenerator: members, layout and enum DashStatus)
        class DashGenerator
        {
            enum DashStatus
            {
                Status_Ready = 0,
                Status_Polyline = 1,
                Status_Stop = 2
            };

        public:
            DashGenerator(const float* dashArray, unsigned dashCount, float dashStart, StrokeSorter::VertexType* ver, unsigned verCount, bool closed);

            unsigned GetVertex(float* x, float* y);

        private:
            const float* pDashArray;
            unsigned DashCount;
            float DashStart;
            unsigned CurrDash;
            float CurrRest;
            float CurrDashStart;
            StrokeSorter::VertexType* Vertices;
            unsigned VerCount;
            const StrokeSorter::VertexType* Ver1;
            const StrokeSorter::VertexType* Ver2;
            bool Closed;
            DashStatus Status;
            unsigned SrcVertex;
        };

        void StrokeSorter::GenerateDashes(const DashArray* da, const ToleranceParams& param, float scale)
        {
            SrcVertices.ClearAndRelease();
            SrcPaths.ClearAndRelease();
            LastVertex = 0;

            scale = 1 / scale;
            ToleranceParams p2 = param;
            p2.CollinearityTolerance *= scale;
            p2.CurveTolerance *= scale;

            unsigned pathIdx, cursor;
            for (pathIdx = 0; pathIdx < GetPathCount(); ++pathIdx)
            {
                unsigned vertexTotal = GetVertexCount(pathIdx);
                for (cursor = 0; cursor < vertexTotal;)
                {
                    const VertexType& first = GetVertex(pathIdx, cursor++);
                    switch (first.segType)
                    {
                    case Seg_LineTo:
                    {
                        AddVertex(first.x, first.y);
                    }
                    break;

                    case Seg_QuadTo:
                    {
                        const VertexType& second = GetVertex(pathIdx, cursor++);
                        TessellateQuadCurve(this, p2, first.x, first.y, second.x, second.y);
                    }
                    break;

                    case Seg_CubicTo:
                    {
                        const VertexType& second = GetVertex(pathIdx, cursor++);
                        const VertexType& third = GetVertex(pathIdx, cursor++);
                        TessellateCubicCurve(this, p2, first.x, first.y, second.x, second.y, third.x, third.y);
                    }
                    break;
                    }
                }
                FinalizePath(IsClosed(pathIdx), 0, false, false);
            }

            OutVertices.ClearAndRelease();
            OutPaths.ClearAndRelease();

            unsigned dashTotal = 0;
            float dashArray[DashArray::MaxDashes * 4];
            for (pathIdx = 0; pathIdx < da->DashCount; ++pathIdx)
                dashArray[dashTotal++] = da->Dashes[pathIdx];

            if (dashTotal & 1)
            {
                for (pathIdx = 0; pathIdx < da->DashCount; ++pathIdx)
                    dashArray[dashTotal++] = da->Dashes[pathIdx];
            }

            unsigned outStart = 0;

            for (pathIdx = 0; pathIdx < SrcPaths.GetSize(); ++pathIdx)
            {
                VertexType* srcVerts = &SrcVertices[SrcPaths[pathIdx].start];
                unsigned vertCount = SrcPaths[pathIdx].numVer & NumVerMask;
                bool closedPath = (SrcPaths[pathIdx].numVer & ClosedFlag) != 0;
                DashGenerator dash(dashArray, dashTotal, da->DashStart, srcVerts, vertCount, closedPath);

                for (;;)
                {
                    float x, y;
                    unsigned segment = dash.GetVertex(&x, &y);
                    if (segment == Seg_EndPath)
                        break;

                    if (segment == Seg_MoveTo)
                    {
                        PathType path = {outStart, 0};
                        OutPaths.PushBack(path);
                    }
                    VertexType ver = {x, y, 0, Seg_LineTo, false, false};
                    OutVertices.PushBack(ver);
                    OutPaths.Back().numVer++;
                    ++outStart;
                }
            }
        }

        // src: PC_PDB_2019 0x142385a90
        // @f4-second-body 0x142385a90
        DashGenerator::DashGenerator(const float* dashArray, unsigned dashCount, float dashStart,
                                     StrokeSorter::VertexType* ver, unsigned verCount, bool closed) :
            pDashArray(dashArray),
            DashCount(dashCount),
            DashStart(dashStart),
            CurrDash(0),
            CurrRest(0),
            CurrDashStart(0),
            Vertices(ver),
            VerCount(verCount),
            Ver1(0),
            Ver2(0),
            Closed(closed),
            Status(Status_Ready),
            SrcVertex(0)
        {
            if (DashStart > 0)
            {
                // walk the pattern to the dash the start offset falls in
                float remaining = DashStart;
                CurrDash = 0;
                CurrDashStart = 0.0;
                while (remaining > 0)
                {
                    if (remaining > pDashArray[CurrDash])
                    {
                        remaining -= pDashArray[CurrDash];
                        ++CurrDash;
                        CurrDashStart = 0;
                        if (CurrDash >= DashCount)
                            CurrDash = 0;
                    }
                    else
                    {
                        CurrDashStart = remaining;
                        remaining = 0.0;
                    }
                }
            }

            // segment lengths; a vertex that coincides with the one before it is dropped
            unsigned from;
            unsigned kept = 0;
            float length;
            for (from = 1; from < VerCount; ++from)
            {
                length = Math2D::Distance(Vertices[from - 1], Vertices[from]);
                if (length > 1e-10f)
                {
                    if (kept < from - 1)
                        Vertices[kept] = Vertices[from - 1];
                    Vertices[kept++].Dist = length;
                }
            }
            Vertices[kept].Dist = 1e10f;
            VerCount = kept + 1;
            if (Closed && VerCount > 2)
            {
                // a closed contour also measures its closing segment
                length = Math2D::Distance(Vertices[0], Vertices[VerCount - 1]);
                if (length > 1e-10f)
                {
                    Vertices[VerCount - 1].Dist = length;
                }
                else
                {
                    VerCount--;
                    Vertices[VerCount - 1].Dist = Math2D::Distance(Vertices[0], Vertices[VerCount - 1]);
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_StrokeSorter_GenerateDashes
