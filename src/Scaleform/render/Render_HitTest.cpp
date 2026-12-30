// Functions of Scaleform/render/Render_HitTest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <string.h>
#include <stdint.h>

// @f4 0x142396070  Scaleform/render/Render_HitTest.cpp:209
namespace ns_Scaleform_Render_Math2D_SubdivideCubic {
// src: PC_PDB_2019 0x142396070 (function name)
// src: PDB 1.10.155 (class, member and parameter names, layouts, template arguments)
namespace Scaleform
{
    namespace Render
    {
        namespace Math2D
        {
            // src: PDB 1.10.155 (members)
            struct CubicCurveCoord
            {
                float x1;
                float y1;
                float x2;
                float y2;
                float x3;
                float y3;
                float x4;
                float y4;
            };

            template <class Curve>
            void SubdivideCubic(const Curve& c, float t, Curve* c1, Curve* c2);

            // Splits the cubic curve c at parameter t (de Casteljau) into c1 before t and c2 after it. Every value is
            // read before anything is written, so c1 or c2 may be c itself.
            template <>
            void SubdivideCubic<CubicCurveCoord>(const CubicCurveCoord& c, float t, CubicCurveCoord* c1,
                                                 CubicCurveCoord* c2)
            {
                float startX = c.x1;
                float startY = c.y1;
                float abX = c.x1 + t * (c.x2 - c.x1);
                float abY = c.y1 + t * (c.y2 - c.y1);
                float bcX = c.x2 + t * (c.x3 - c.x2);
                float bcY = c.y2 + t * (c.y3 - c.y2);
                float cdX = c.x3 + t * (c.x4 - c.x3);
                float cdY = c.y3 + t * (c.y4 - c.y3);
                float abcX = abX + t * (bcX - abX);
                float abcY = abY + t * (bcY - abY);
                float bcdX = bcX + t * (cdX - bcX);
                float bcdY = bcY + t * (cdY - bcY);
                float splitX = abcX + t * (bcdX - abcX);
                float splitY = abcY + t * (bcdY - abcY);
                float endX = c.x4;
                float endY = c.y4;

                c1->x1 = startX;
                c1->y1 = startY;
                c1->x2 = abX;
                c1->y2 = abY;
                c1->x3 = abcX;
                c1->y3 = abcY;
                c1->x4 = splitX;
                c1->y4 = splitY;

                c2->x1 = splitX;
                c2->y1 = splitY;
                c2->x2 = bcdX;
                c2->y2 = bcdY;
                c2->x3 = cdX;
                c2->y3 = cdY;
                c2->x4 = endX;
                c2->y4 = endY;
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_Math2D_SubdivideCubic

// @f4 0x142396260  Scaleform/render/Render_HitTest.cpp:150
namespace ns_Scaleform_Render_Math2D_SubdivideCubicToQuads {
// src: PC_PDB_2019 0x142396260 (function name)
// src: PDB 1.10.155 (class, member, method, parameter and local names, layouts, template arguments)
namespace Scaleform
{
    struct AllocInfo;
    class SysAllocPaged;

    // src: PDB 1.10.155 (virtual slots 0 to 14 and their names); overloads are listed in the order that gives the
    // PDB's slots
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(unsigned __int64, SysAllocPaged*) = 0;
        virtual void DestroyArena(unsigned __int64) = 0;
        virtual bool ArenaIsEmpty(unsigned __int64) = 0;
        virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&) = 0;
        virtual void SetLimitHandler(LimitHandler*) = 0;
        virtual void SetLimit(unsigned __int64) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(unsigned __int64, const AllocInfo*) = 0;
        virtual void* Alloc(unsigned __int64, unsigned __int64, const AllocInfo*) = 0;
        virtual void* Realloc(void*, unsigned __int64) = 0;
        virtual void Free(void*) = 0;
        virtual void* AllocAutoHeap(const void*, unsigned __int64, const AllocInfo*) = 0;
        virtual void* AllocAutoHeap(const void*, unsigned __int64, unsigned __int64, const AllocInfo*) = 0;
    };

    // Memory::pGlobalHeap (src: PDB 1.10.155), a static member the shared map does not name
    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

    // src: PDB 1.10.155 (members, PushBack and its parameter): an array that keeps its first StaticCount elements
    // in place and moves to the heap beyond them
    template <class Element, int StaticCount, int HeapTag>
    class ArrayStaticBuffPOD
    {
    public:
        void PushBack(const Element& val)
        {
            if (Size < StaticCount)
            {
                Static[Size++] = val;
                return;
            }
            if (Size == StaticCount)
            {
                Reserved *= 2;
                Data = (Element*)(pHeap ? pHeap->Alloc(Reserved * sizeof(Element), 0)
                                        : Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, Reserved * sizeof(Element), 0));
                memcpy(Data, Static, sizeof(Static));
            }
            else if (Size >= Reserved)
            {
                Reserved *= 2;
                Data = (Element*)Scaleform_Memory_pGlobalHeap->Realloc(Data, Reserved * sizeof(Element));
            }
            Data[Size++] = val;
        }

    private:
        MemoryHeap* pHeap;
        unsigned __int64 Size;
        unsigned __int64 Reserved;
        Element Static[StaticCount];
        Element* Data;
    };

    namespace Render
    {
        namespace Math2D
        {
            // src: PDB 1.10.155 (members)
            struct QuadCoord
            {
                float cx;
                float cy;
                float ax;
                float ay;
            };

            // src: PDB 1.10.155 (member, QuadTo, its parameters and local)
            class QuadCurvePath
            {
            public:
                void QuadTo(float cx, float cy, float ax, float ay)
                {
                    QuadCoord c = {cx, cy, ax, ay};
                    Quads.PushBack(c);
                }

            private:
                ArrayStaticBuffPOD<QuadCoord, 32, 2> Quads;
            };

            // src: PDB 1.10.155 (parameters)
            inline float Distance(float x1, float y1, float x2, float y2)
            {
                float spanX = x2 - x1;
                float spanY = y2 - y1;
                return sqrtf(spanX * spanX + spanY * spanY);
            }

            // src: PDB 1.10.155 (parameters): the signed distance of (x, y) from the line through 1 and 2
            inline float LinePointDistance(float x1, float y1, float x2, float y2, float x, float y)
            {
                float spanX = x2 - x1;
                float spanY = y2 - y1;
                float span = sqrtf(spanX * spanX + spanY * spanY);
                if (span == 0)
                {
                    return Distance(x1, y1, x, y);
                }
                return ((x - x2) * spanY - (y - y2) * spanX) / span;
            }

            // src: PDB 1.10.155 (parameters): where the line through a and b meets the line through c and d; false
            // when they are parallel within epsilon
            inline bool Intersection(float ax, float ay, float bx, float by, float cx, float cy, float dx, float dy,
                                     float* x, float* y, float epsilon)
            {
                float along = (ay - cy) * (dx - cx) - (ax - cx) * (dy - cy);
                float cross = (bx - ax) * (dy - cy) - (by - ay) * (dx - cx);
                if (fabsf(cross) < epsilon)
                {
                    return false;
                }
                float ratio = along / cross;
                *x = ax + ratio * (bx - ax);
                *y = ay + ratio * (by - ay);
                return true;
            }

            template <class Output>
            void SubdivideCubicToQuads(float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4,
                                       Output& path);

            // Approximates the cubic curve 1-2-3-4 by quadratic curves: one quadratic through the meeting point of
            // the end tangents when it stays close enough to the cubic, else the cubic is split in half (de
            // Casteljau) and each half approximated in turn.
            template <>
            void SubdivideCubicToQuads<QuadCurvePath>(float x1, float y1, float x2, float y2, float x3, float y3,
                                                      float x4, float y4, QuadCurvePath& path)
            {
                float allowance = Distance(x1, y1, x2, y2) + Distance(x2, y2, x3, y3) + Distance(x3, y3, x4, y4);

                allowance *= 1.0f / 200.0f;

                float controlX;
                float controlY;
                if (!Intersection(x1, y1, x2, y2, x3, y3, x4, y4, &controlX, &controlY, allowance))
                {
                    controlX = (x2 + x3) / 2;
                    controlY = (y2 + y3) / 2;
                }

                float startMidX = (x1 + controlX) / 2;
                float startMidY = (y1 + controlY) / 2;
                float endMidX = (controlX + x4) / 2;
                float endMidY = (controlY + y4) / 2;
                float apexX = (startMidX + endMidX) / 2;
                float apexY = (startMidY + endMidY) / 2;

                float abX = (x1 + x2) / 2;
                float abY = (y1 + y2) / 2;
                float bcX = (x2 + x3) / 2;
                float bcY = (y2 + y3) / 2;
                float cdX = (x3 + x4) / 2;
                float cdY = (y3 + y4) / 2;
                float abcX = (abX + bcX) / 2;
                float abcY = (abY + bcY) / 2;
                float bcdX = (bcX + cdX) / 2;
                float bcdY = (bcY + cdY) / 2;
                float splitX = (abcX + bcdX) / 2;
                float splitY = (abcY + bcdY) / 2;

                float error = fabsf(fabsf(LinePointDistance(x1, y1, x4, y4, apexX, apexY)) -
                                    fabsf(LinePointDistance(x1, y1, x4, y4, splitX, splitY))) +
                              fabsf(LinePointDistance(abcX, abcY, bcdX, bcdY, apexX, apexY));

                if (error < allowance)
                {
                    path.QuadTo(controlX, controlY, x4, y4);
                    return;
                }
                SubdivideCubicToQuads(x1, y1, abX, abY, abcX, abcY, splitX, splitY, path);
                SubdivideCubicToQuads(splitX, splitY, bcdX, bcdY, cdX, cdY, x4, y4, path);
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_Math2D_SubdivideCubicToQuads

// @f4 0x142396730  Scaleform/render/Render_HitTest.h:64
namespace ns_Scaleform_Render_Math2D_SubdivideQuadCurve {
namespace Scaleform
{
    namespace Render
    {
        namespace Math2D
        {
            struct QuadCoordType
            {
                float x1;
                float y1;
                float x2;
                float y2;
                float x3;
                float y3;
            };

            template<class CurveType>
            void SubdivideQuadCurve(float x1, float y1, float x2, float y2, float x3, float y3, float t, CurveType* c1, CurveType* c2);
        }
    }
}

// Splits the quadratic curve at parameter t (de Casteljau) into c1 and c2.
// src: PC_PDB_2019 0x142396730
template<class CurveType>
void Scaleform::Render::Math2D::SubdivideQuadCurve(float x1, float y1, float x2, float y2, float x3, float y3, float t, CurveType* c1, CurveType* c2)
{
    float x12 = x1 + t * (x2 - x1);
    float y12 = y1 + t * (y2 - y1);
    float x23 = x2 + t * (x3 - x2);
    float y23 = y2 + t * (y3 - y2);
    float x123 = x12 + t * (x23 - x12);
    float y123 = y12 + t * (y23 - y12);
    c1->x1 = x1;
    c1->y1 = y1;
    c1->x2 = x12;
    c1->y2 = y12;
    c1->x3 = x123;
    c1->y3 = y123;
    c2->x1 = x123;
    c2->y1 = y123;
    c2->x2 = x23;
    c2->y2 = y23;
    c2->x3 = x3;
    c2->y3 = y3;
}

template void Scaleform::Render::Math2D::SubdivideQuadCurve<Scaleform::Render::Math2D::QuadCoordType>(float x1, float y1, float x2, float y2, float x3, float y3, float t,
                                                                                                     Scaleform::Render::Math2D::QuadCoordType* c1, Scaleform::Render::Math2D::QuadCoordType* c2);
}   // namespace ns_Scaleform_Render_Math2D_SubdivideQuadCurve

// @f4 0x1423968c0  Scaleform/kernel/sf_arraystaticbuff.h:38
namespace ns_Scaleform_ArrayStaticBuffPOD_Scaleform_Render_Math2D_QuadCoord_32_2_dtor {
struct Object
{
    uint8_t unknown000[0x8];
    void* unknown008;
    uint8_t DestroyArena[0x8];
    void* unknown018;
    uint8_t CreateHeap[0x1f8];
    void* unknown218;
};

struct MemoryHeap
{
    virtual void unknown000();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void unknown048();
    virtual void unknown050();
    virtual void Realloc();
    virtual void Free(void* current);
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayStaticBuffPOD_Scaleform_Render_Math2D_QuadCoord_32_2_dtor(Object* object)
{
    void* current = object->unknown218;
    void* head = &object->unknown018;
    if (current != head)
    {
        Scaleform_Memory_pGlobalHeap->Free(current);
        object->unknown218 = head;
        object->unknown008 = 0;
    }
    else
    {
        object->unknown218 = head;
        object->unknown008 = 0;
    }
}
}   // namespace ns_Scaleform_ArrayStaticBuffPOD_Scaleform_Render_Math2D_QuadCoord_32_2_dtor

// @f4 0x142396920
namespace ns_Scaleform_Render_Math2D_QuadCurvePath_dtor {
struct QuadCurvePath
{
    uint8_t unknown000[0x8];
    void* Quads_Size;
    uint8_t DestroyArena[0x8];
    void* unknown018;
    uint8_t CreateHeap[0x1f8];
    void* Quads_Data;
};

struct MemoryHeap
{
    virtual void unknown000();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void unknown048();
    virtual void unknown050();
    virtual void Realloc();
    virtual void Free(void* current);
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_Render_Math2D_QuadCurvePath_dtor(QuadCurvePath* object)
{
    void* current = object->Quads_Data;
    void* head = &object->unknown018;
    if (current != head)
    {
        Scaleform_Memory_pGlobalHeap->Free(current);
        object->Quads_Data = head;
        object->Quads_Size = 0;
    }
    else
    {
        object->Quads_Data = head;
        object->Quads_Size = 0;
    }
}
}   // namespace ns_Scaleform_Render_Math2D_QuadCurvePath_dtor

// @f4 0x142396bf0  Scaleform/render/Render_HitTest.cpp:37
namespace ns_Scaleform_Render_Math2D_CheckMonoQuadIntersection {
namespace Scaleform {
namespace Render {
namespace Math2D {

// src: PC_PDB_2019 0x142396bf0
bool CheckMonoQuadIntersection(float x1, float y1, float x2, float y2, float x3, float y3, float x, float y)
{
    if (!(y >= y1 && y < y3)) {
        return false;
    }

    const int rightOfFirstEdge = (y2 - y1) * (x - x2) - (y - y2) * (x2 - x1) > 0.0f;
    const int rightOfSecondEdge = (y3 - y2) * (x - x3) - (y - y3) * (x3 - x2) > 0.0f;
    const int rightOfChord = (y3 - y1) * (x - x3) - (y - y3) * (x3 - x1) > 0.0f;

    if (rightOfFirstEdge & rightOfSecondEdge & rightOfChord) {
        return true;
    }
    if ((rightOfFirstEdge ^ 1) & (rightOfSecondEdge ^ 1) & (rightOfChord ^ 1)) {
        return false;
    }

    const float curvature = y1 - y2 * 2.0f + y3;
    float t = -1.0f;
    if (curvature == 0.0f) {
        if (y3 - y1 != 0.0f) {
            t = (y - y1) / (y3 - y1);
        }
    } else {
        const float discriminant = y2 * y2 - (y3 - y) * y1 - y * 2.0f * y2 + y3 * y;
        t = ((discriminant > 0.0f ? sqrtf(discriminant) : 0.0f) + y1 - y2) / curvature;
    }

    const float firstX = (x2 - x1) * t + x1;
    const float secondX = (x3 - x2) * t + x2;
    return x > (secondX - firstX) * t + firstX;
}

}
}
}
}   // namespace ns_Scaleform_Render_Math2D_CheckMonoQuadIntersection

// @f4 0x142396e60  Scaleform/render/Render_HitTest.cpp:93
namespace ns_Scaleform_Render_Math2D_CheckQuadIntersection {
// src: Scaleform GFx 4.3.28, Src/Render/Render_HitTest.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142396e60

namespace Scaleform { namespace Alg {
template <typename T> inline void Swap(T &a, T &b)
    {  T temp(a); a = b; b = temp; }
}}
namespace Scaleform {
struct MemAddressStub { };
}
namespace Scaleform { namespace Render {
namespace Math2D
{
struct QuadCoordType
{
    float x1, y1, x2, y2, x3, y3;
};
template<class CurveType>
void SubdivideQuadCurve(float x1, float y1,
                        float x2, float y2,
                        float x3, float y3,
                        float t,
                        CurveType* c1, CurveType* c2)
{
    float x12  = x1  + t*(x2  - x1);
    float y12  = y1  + t*(y2  - y1);
    float x23  = x2  + t*(x3  - x2);
    float y23  = y2  + t*(y3  - y2);
    float x123 = x12 + t*(x23 - x12);
    float y123 = y12 + t*(y23 - y12);
    c1->x1 = x1;
    c1->y1 = y1;
    c1->x2 = x12;
    c1->y2 = y12;
    c1->x3 = x123;
    c1->y3 = y123;
    c2->x1 = x123;
    c2->y1 = y123;
    c2->x2 = x23;
    c2->y2 = y23;
    c2->x3 = x3;
    c2->y3 = y3;
}
}
}}
namespace Scaleform { namespace Render {
namespace Math2D {
bool CheckMonoQuadIntersection(float x1, float y1, float x2, float y2,
                               float x3, float y3, float x,  float y);
bool CheckQuadIntersection(float x1, float y1, float x2, float y2,
                            float x3, float y3, float x,  float y)
{
    if(y2 >= y1 && y2 <= y3)
    {
        return CheckMonoQuadIntersection(x1, y1, x2, y2, x3, y3, x, y);
    }
    float dy = (2*y2 - y1 - y3);
    float ty = (dy == 0) ? -1 : (y2 - y1) / dy;
    QuadCoordType c1, c2;
    SubdivideQuadCurve(x1, y1, x2, y2, x3, y3, ty, &c1, &c2);
    if(c1.y1 > c1.y3)
    {
        Alg::Swap(c1.x1, c1.x3);
        Alg::Swap(c1.y1, c1.y3);
    }
    if(c2.y1 > c2.y3)
    {
        Alg::Swap(c2.x1, c2.x3);
        Alg::Swap(c2.y1, c2.y3);
    }
    return CheckMonoQuadIntersection(c1.x1, c1.y1, c1.x2, c1.y2, c1.x3, c1.y3, x, y) !=
           CheckMonoQuadIntersection(c2.x1, c2.y1, c2.x2, c2.y2, c2.x3, c2.y3, x, y);
}
}
}}
}   // namespace ns_Scaleform_Render_Math2D_CheckQuadIntersection

// @f4 0x1423970d0  Scaleform/render/Render_HitTest.cpp:347
namespace ns_Scaleform_Render_Math2D_CheckQuadraticIntersection {
// src: PC_PDB_2019 0x1423970d0
namespace Scaleform { namespace Render { namespace Math2D {

bool CheckQuadIntersection(float x1, float y1, float x2, float y2, float x3, float y3, float x, float y);

int CheckQuadraticIntersection(int styleCount, float x1, float y1, float x2, float y2,
                               float x3, float y3, float x, float y)
{
    // Order the two end points by their y coordinate so that the intersection
    // test sees the curve from bottom to top.
    if (y1 > y3)
    {
        float t;
        t = x1; x1 = x3; x3 = t;
        t = y1; y1 = y3; y3 = t;
    }

    if (CheckQuadIntersection(x1, y1, x2, y2, x3, y3, x, y))
        styleCount ^= 1;

    return styleCount;
}

}}}
}   // namespace ns_Scaleform_Render_Math2D_CheckQuadraticIntersection

// @f4 0x142397180  Scaleform/kernel/sf_arraystaticbuff.h:43
namespace ns_Scaleform_ArrayStaticBuffPOD_Clear_Math2D {
struct Object
{
    uint8_t unknown000[0x8];
    void* unknown008;
    uint8_t DestroyArena[0x8];
    void* unknown018;
    uint8_t CreateHeap[0x1f8];
    void* unknown218;
};

struct MemoryHeap
{
    virtual void unknown000();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void unknown048();
    virtual void unknown050();
    virtual void Realloc();
    virtual void Free(void* current);
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayStaticBuffPOD_Clear_Math2D(Object* object)
{
    void* current = object->unknown218;
    void* head = &object->unknown018;
    if (current != head)
    {
        Scaleform_Memory_pGlobalHeap->Free(current);
        object->unknown218 = head;
        object->unknown008 = 0;
    }
    else
    {
        object->unknown218 = head;
        object->unknown008 = 0;
    }
}
}   // namespace ns_Scaleform_ArrayStaticBuffPOD_Clear_Math2D

// @f4 0x142397250  Scaleform/render/Render_HitTest.cpp:426
namespace ns_Scaleform_Render_HitTestGeneralStroke {
// src: PC_PDB_2019 0x142397250 (function name)
// src: PDB 1.10.155 (parameter and local names, layouts, base classes, template arguments, helper names)
namespace Scaleform
{
    namespace Alg
    {
        // src: PDB 1.10.155 (Swap)
        template <typename T>
        inline void Swap(T& first, T& second)
        {
            T saved(first);
            first = second;
            second = saved;
        }
    }

    namespace Render
    {
        class LinearHeap;

        // src: PDB 1.10.155 (members)
        struct VertexBasic
        {
            float x;
            float y;
        };

        // src: PDB 1.10.155 (members)
        struct PathBasic
        {
            unsigned int Start;
            unsigned int Count;
        };

        // src: PDB 1.10.155 (members, GetSize, operator[]): pages of 1 << Shift elements
        template <class T, unsigned int Shift, unsigned int PoolGrowth>
        class ArrayPaged
        {
        public:
            unsigned __int64 GetSize() const { return Size; }
            const T& operator[](unsigned __int64 index) const { return Pages[index >> Shift][index & ((1 << Shift) - 1)]; }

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

        // src: PDB 1.10.155 (base, members, GetNumPaths, GetPath, GetVertex)
        class VertexPath : public TessBase
        {
        public:
            unsigned __int64 GetNumPaths() const { return Paths.GetSize(); }
            const PathBasic& GetPath(unsigned int index) const { return Paths[index]; }
            const VertexBasic& GetVertex(unsigned int index) const { return Vertices[index]; }

            ArrayPaged<VertexBasic, 4, 16> Vertices;
            ArrayPaged<PathBasic, 2, 4> Paths;
        };

        namespace Math2D
        {
            // src: PDB 1.10.155 (CrossProduct and its parameters): positive when (x, y) lies to one side of the line from
            // (x1, y1) to (x2, y2)
            inline float CrossProduct(float x1, float y1, float x2, float y2, float x, float y)
            {
                return (x - x2) * (y2 - y1) - (y - y2) * (x2 - x1);
            }
        }

        // The winding test of a stroke outline: counts, with their direction, the edges that cross the horizontal line
        // through (x, y) on one side of the point; the point is inside when the count is not zero.
        bool HitTestGeneralStroke(const VertexPath& path, float x, float y)
        {
            int crossings = 0;
            unsigned int pathIndex, edgeEnd;

            for (pathIndex = 0; pathIndex < path.GetNumPaths(); ++pathIndex)
            {
                const PathBasic& pathInfo = path.GetPath(pathIndex);
                for (edgeEnd = 1; edgeEnd < pathInfo.Count; ++edgeEnd)
                {
                    VertexBasic p1 = path.GetVertex(pathInfo.Start + edgeEnd - 1);
                    VertexBasic p2 = path.GetVertex(pathInfo.Start + edgeEnd);
                    if (p1.y != p2.y)
                    {
                        // edges are walked upwards; a downward edge counts against
                        int direction = 1;
                        if (p1.y > p2.y)
                        {
                            Alg::Swap(p1, p2);
                            direction = -1;
                        }
                        if (y >= p1.y && y < p2.y && Math2D::CrossProduct(p1.x, p1.y, p2.x, p2.y, x, y) > 0)
                        {
                            crossings += direction;
                        }
                    }
                }
            }
            return crossings != 0;
        }
    }
}
}   // namespace ns_Scaleform_Render_HitTestGeneralStroke

// @f4 0x142397690  Scaleform/render/Render_HitTest.cpp:387
namespace ns_Scaleform_Render_HitTestRoundStroke {
// src: Scaleform GFx 4.3.28, Src/Render/Render_HitTest.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142397690
extern "C" float sqrtf(float x);
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
}
namespace Scaleform {
struct MemAddressStub { };
}
namespace Scaleform { namespace Render {
typedef float CoordType;
namespace Math2D
{
inline CoordType CrossProduct(CoordType x1, CoordType y1,
                              CoordType x2, CoordType y2,
                              CoordType x,  CoordType y)
{
    return (x - x2)*(y2 - y1) - (y - y2)*(x2 - x1);
}
inline CoordType Distance(CoordType x1, CoordType y1,
                          CoordType x2, CoordType y2)
{
    CoordType dx = x2 - x1;
    CoordType dy = y2 - y1;
    return sqrtf(dx * dx + dy * dy);
}
inline CoordType SqDistance(CoordType x1, CoordType y1,
                            CoordType x2, CoordType y2)
{
    CoordType dx = x2 - x1;
    CoordType dy = y2 - y1;
    return dx*dx + dy*dy;
}
inline CoordType LinePointDistance(CoordType x1, CoordType y1,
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
inline CoordType LinePointDistanceAbs(CoordType x1, CoordType y1,
                                      CoordType x2, CoordType y2,
                                      CoordType x,  CoordType y)
{
    CoordType d = LinePointDistance(x1, y1, x2, y2, x, y);
    return (d < 0) ? -d : d;
}
}}}
namespace Scaleform {
class RefCountImplCore
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorMov
{
};
}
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
private:
    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};
}}
namespace Scaleform { namespace Render {
struct VertexBasic
{
    float x,y;
};
struct PathBasic
{
    unsigned Start, Count;
};
class TessBase
{
public:
    virtual ~TessBase() ;
};
class VertexPath : public TessBase
{
public:
    typedef VertexBasic VertexType;
    UPInt             GetNumPaths()           const { return Paths.GetSize(); }
    const PathBasic&  GetPath(unsigned idx)   const { return Paths[idx]; }
    UPInt             GetNumVertices()        const { return Vertices.GetSize(); }
    const VertexType& GetVertex(unsigned idx) const { return Vertices[idx]; }
private:
    ArrayPaged<VertexBasic, 4, 16>  Vertices;
    ArrayPaged<PathBasic, 2, 4>     Paths;
};
}}
namespace Scaleform { namespace Render {
bool HitTestRoundStroke(const VertexPath& path, float w, float x, float y)
{
    unsigned i, j;
    w /= 2;
    for(i = 0; i < path.GetNumPaths(); ++i)
    {
        const PathBasic& p = path.GetPath(i);
        for(j = 1; j < p.Count; ++j)
        {
            const VertexPath::VertexType& v1 = path.GetVertex(p.Start + j-1);
            const VertexPath::VertexType& v2 = path.GetVertex(p.Start + j);
            float dx = v2.x - v1.x;
            float dy = v2.y - v1.y;
            VertexPath::VertexType p1 = { v1.x - dy, v1.y + dx };
            VertexPath::VertexType p2 = { v2.x - dy, v2.y + dx };
            if(Math2D::CrossProduct(v1.x, v1.y, p1.x, p1.y, x, y) >= 0 &&
               Math2D::CrossProduct(v2.x, v2.y, p2.x, p2.y, x, y) <= 0 &&
               Math2D::LinePointDistanceAbs(v1.x, v1.y, v2.x, v2.y, x, y) <= w)
            {
                return true;
            }
        }
    }
    w *= w;
    for(i = 0; i < path.GetNumVertices(); ++i)
    {
        const VertexPath::VertexType& v1 = path.GetVertex(i);
        if (Math2D::SqDistance(v1.x, v1.y, x, y) <= w)
        {
            return true;
        }
    }
    return false;
}
}}
}   // namespace ns_Scaleform_Render_HitTestRoundStroke

// @f4 0x142397950  Scaleform/kernel/sf_arraystaticbuff.h:51
namespace ns_Scaleform_ArrayStaticBuffPOD_PushBack_Math2D {
struct MemoryHeap {
    void (**vtbl)(void);
    __forceinline void* Alloc(size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap*, size_t, const void*))vtbl[10])(this, sz, info);
    }
    __forceinline void* Realloc(void* p, size_t sz) {
        return ((void* (*)(MemoryHeap*, void*, size_t))vtbl[11])(this, p, sz);
    }
    __forceinline void* AllocAutoHeap(const void* thisPtr, size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap*, const void*, size_t, const void*))vtbl[14])(this, thisPtr, sz, info);
    }
};

extern "C" extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct QuadCoord { uint32_t a, b, c, d; };

struct ArrayStaticBuffPOD {
    MemoryHeap* pHeap;
    size_t Size;
    size_t Reserved;
    QuadCoord StaticBuff[32];
    QuadCoord* Data;

    void PushBack(const QuadCoord& val);
};

// src: PC_PDB_2019 0x142397950
void ArrayStaticBuffPOD::PushBack(const QuadCoord& val) {
    if (Size < 32) {
        StaticBuff[Size++] = val;
        return;
    }
    if (Size == 32) {
        Reserved *= 2;
        QuadCoord* newData;
        if (pHeap) {
            newData = static_cast<QuadCoord*>(pHeap->Alloc(Reserved * sizeof(QuadCoord), 0));
        } else {
            newData = static_cast<QuadCoord*>(Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, Reserved * sizeof(QuadCoord), 0));
        }
        Data = newData;
        memcpy(newData, StaticBuff, sizeof(StaticBuff));
    } else if (Size >= Reserved) {
        Reserved *= 2;
        Data = static_cast<QuadCoord*>(Scaleform_Memory_pGlobalHeap->Realloc(Data, Reserved * sizeof(QuadCoord)));
    }
    Data[Size++] = val;
}
}   // namespace ns_Scaleform_ArrayStaticBuffPOD_PushBack_Math2D

// @f4 0x142397ac0  Scaleform/render/Render_HitTest.cpp:330
uint64_t Scaleform_ArrayStaticBuffPOD_PushBack_Math2D(float, uint64_t);

uint64_t Scaleform_Render_Math2D_QuadCurvePath_QuadTo(uint64_t self, float cx, float cy, float ax, float ay)
{
    struct LocalHelperState1 {
        float value1;
        float value2;
        float value3;
        float value4;
    };
    LocalHelperState1 localState1;
    localState1.value1 = cx;
    localState1.value2 = cy;
    localState1.value3 = ax;
    localState1.value4 = ay;
    const uint64_t callResult1 = Scaleform_ArrayStaticBuffPOD_PushBack_Math2D(ay, reinterpret_cast<uintptr_t>(&localState1));
    return callResult1;
}
