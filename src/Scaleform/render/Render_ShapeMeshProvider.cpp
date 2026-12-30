// Functions of Scaleform/render/Render_ShapeMeshProvider in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <stddef.h>
#include <stdarg.h>
#include <new>
#include <string.h>
#include <atomic>
#include "shared/ArrData.h"
#include "shared/ObjectSlot.h"
#include "shared/Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object.h"

// @f4 0x1421d0580  Scaleform/kernel/SF_RefCount.h:409
namespace ns_Scaleform_Ptr_Scaleform_Render_ShapeDataInterface_ctor_Render_ShapeMeshProvider {
void Scaleform_RefCountImpl_AddRef(void* object);

ObjectSlot* Scaleform_Ptr_Scaleform_Render_ShapeDataInterface_ctor_Render_ShapeMeshProvider(ObjectSlot* destination, ObjectSlot* src)
{
    void* object = src->object;
    if (object)
        Scaleform_RefCountImpl_AddRef(object);
    destination->object = src->object;
    return destination;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_ShapeDataInterface_ctor_Render_ShapeMeshProvider

// @f4 0x1421d0f60  Scaleform/render/render_boundbox.h:616
namespace ns_Scaleform_Render_ComputeBoundsFillAndStrokes {
namespace Scaleform { namespace Render {

enum BoundEdges { BoundEdges_Fill = 0 };

template <class T>
class Rect
{
public:
    T x1, y1, x2, y2;
    Rect() : x1(1e30f), y1(1e30f), x2(-1e30f), y2(-1e30f) {}
};

template <class T>
class Matrix2x4 { public: T m[2][4]; };

struct StrokeGenerator;
struct ToleranceParams;

class ShapeDataInterface
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual unsigned GetPathCount() const;
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void Rewind() const;
};

template <class Matrix>
void ExpandBoundsToFill(const ShapeDataInterface& shape, const Matrix& trans, Rect<float>* bounds, BoundEdges edges);

template <class Matrix>
void ExpandBoundsToStrokes(const ShapeDataInterface& shape, const Matrix& trans, StrokeGenerator* gen, const ToleranceParams& tol, Rect<float>* bounds);

// src: PC_PDB_2019 0x1421d0f60
template <class Matrix>
Rect<float> ComputeBoundsFillAndStrokes(const ShapeDataInterface& shape, const Matrix& trans, StrokeGenerator* gen, const ToleranceParams& tol, BoundEdges edgesToCheck)
{
    Rect<float> bounds;
    ExpandBoundsToFill(shape, trans, &bounds, edgesToCheck);
    if (shape.GetPathCount())
    {
        shape.Rewind();
        ExpandBoundsToStrokes(shape, trans, gen, tol, &bounds);
    }
    return bounds;
}

template Rect<float> ComputeBoundsFillAndStrokes<Matrix2x4<float> >(const ShapeDataInterface&, const Matrix2x4<float>&, StrokeGenerator*, const ToleranceParams&, BoundEdges);

} }
}   // namespace ns_Scaleform_Render_ComputeBoundsFillAndStrokes

// @f4 0x1421d1000  Scaleform/render/render_boundbox.h:314
namespace ns_Scaleform_Render_ComputeBoundsFillAndStrokesSimplified {
struct ShapeDataInterface;
struct Object2;

struct ShapeDataInterface
{
    int m0; // +0x0
    int m4; // +0x4
    unsigned int m8; // +0x8
    unsigned int mc; // +0xc
};

struct Object2
{
    virtual void vf0();
    virtual void IsEmpty();
    virtual void GetFillStyleCount();
    virtual int GetStrokeStyleCount();
    virtual void GetFillStyle();
    virtual void GetStrokeStyle();
    virtual void GetStartingPos();
    virtual void Rewind();
};

void Scaleform_Render_ExpandBoundsToFill_Scaleform_Render_Matrix2x4_float(void*, void*, ShapeDataInterface*);
void Scaleform_Render_ExpandBoundsToStrokesSimplified(void*, void*, void*);

void* Scaleform_Render_ComputeBoundsFillAndStrokesSimplified(ShapeDataInterface* apArg1, Object2* shape, void* trans)
{
    apArg1->m0 = 0x7149f2ca;
    apArg1->m4 = 0x7149f2ca;
    apArg1->m8 = 0xf149f2ca;
    apArg1->mc = 0xf149f2ca;
    Scaleform_Render_ExpandBoundsToFill_Scaleform_Render_Matrix2x4_float(shape, trans, apArg1);
    if (shape->GetStrokeStyleCount() != 0)
    {
        shape->Rewind();
        Scaleform_Render_ExpandBoundsToStrokesSimplified(shape, trans, apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_ComputeBoundsFillAndStrokesSimplified

// @f4 0x1421d1230  Scaleform/render/render_boundbox.h:339
namespace ns_Scaleform_Render_ComputeBoundsRoundStrokeSorter {
// src: PC_PDB_2019 0x1421d1230 (function name)
// src: PDB 1.10.155 (class, member, method, parameter and enumerator names, layouts, base classes, template arguments)
namespace Scaleform
{
    namespace Alg
    {
        // src: PDB 1.10.155 (Min, Max); forced inline because the library declares them so
        template <typename T>
        __forceinline const T Min(const T a, const T b)
        {
            return (a < b) ? a : b;
        }

        template <typename T>
        __forceinline const T Max(const T a, const T b)
        {
            return (b < a) ? a : b;
        }
    }

    namespace Render
    {
        class LinearHeap;

        // src: PDB 1.10.155 (enumerators)
        enum ShapePathType
        {
            Shape_EndShape = 0,
            Shape_NewPath = 1,
            Shape_NewLayer = 2
        };

        struct ShapePosInfo;
        class ShapeDataInterface;

        template <class T>
        class Matrix2x4;

        // src: PDB 1.10.155 (members)
        template <class T>
        struct RectData
        {
            T x1;
            T y1;
            T x2;
            T y2;
        };

        // src: PDB 1.10.155 (base, constructor, SetRect, ExpandToPoint, IsNormal)
        template <class T>
        class Rect : public RectData<T>
        {
        public:
            Rect(T left, T top, T right, T bottom) { SetRect(left, top, right, bottom); }

            void SetRect(T left, T top, T right, T bottom)
            {
                this->x1 = left;
                this->y1 = top;
                this->x2 = right;
                this->y2 = bottom;
            }

            inline Rect<T>& ExpandToPoint(T x, T y);
            bool IsNormal() const { return (this->x2 >= this->x1) && (this->y2 >= this->y1); }
        };

        template <class T>
        inline Rect<T>& Rect<T>::ExpandToPoint(T x, T y)
        {
            this->x1 = Alg::Min<T>(this->x1, x);
            this->y1 = Alg::Min<T>(this->y1, y);
            this->x2 = Alg::Max<T>(this->x2, x);
            this->y2 = Alg::Max<T>(this->y2, y);
            return *this;
        }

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

        namespace Math2D
        {
            // src: PDB 1.10.155 (enumerators)
            enum SegmentType
            {
                Seg_MoveTo = 0,
                Seg_LineTo = 1,
                Seg_QuadTo = 2,
                Seg_CubicTo = 3,
                Seg_EndPath = 4
            };

            // src: PDB 1.10.155 (helpers and their parameters)
            // the parameter of the quadratic's turning point in one coordinate, or -1 when it has none
            inline float QuadCurveExtremum(float x1, float x2, float x3)
            {
                float denominator = 2 * x2 - x1 - x3;
                return (denominator == 0) ? -1 : (x2 - x1) / denominator;
            }

            // the point at parameter t on a quadratic curve (de Casteljau)
            inline void PointOnQuadCurve(float x1, float y1, float x2, float y2, float x3, float y3, float t, float* x,
                                         float* y)
            {
                float ax = x1 + t * (x2 - x1);
                float ay = y1 + t * (y2 - y1);
                float bx = x2 + t * (x3 - x2);
                float by = y2 + t * (y3 - y2);
                *x = ax + t * (bx - ax);
                *y = ay + t * (by - ay);
            }

            // the point at parameter t on a cubic curve (de Casteljau)
            inline void PointOnCubicCurve(float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4,
                                          float t, float* x, float* y)
            {
                float ax = x1 + t * (x2 - x1);
                float ay = y1 + t * (y2 - y1);
                float bx = x2 + t * (x3 - x2);
                float by = y2 + t * (y3 - y2);
                float cx = x3 + t * (x4 - x3);
                float cy = y3 + t * (y4 - y3);

                float abx = ax + t * (bx - ax);
                float aby = ay + t * (by - ay);
                float bcx = bx + t * (cx - bx);
                float bcy = by + t * (cy - by);

                *x = abx + t * (bcx - abx);
                *y = aby + t * (bcy - aby);
            }

            // the parameters of the cubic's turning points in one coordinate (-1 where there is none): the roots of
            // its derivative, a quadratic; a nearly vanishing leading term leaves the linear case
            inline void CubicCurveExtremum(float x1, float x2, float x3, float x4, float* t1, float* t2)
            {
                float cubic = x4 - 3 * x3 + 3 * x2 - x1;
                float quadratic = x3 - 2 * x2 + x1;
                float linear = x2 - x1;
                float discriminant;
                float epsilon = 0.001f;
                *t1 = -1;
                *t2 = -1;

                if (fabsf(cubic) > epsilon)
                {
                    discriminant = quadratic * quadratic - cubic * linear;
                    if (discriminant > 0)
                    {
                        discriminant = sqrtf(discriminant);
                        *t1 = -(quadratic - discriminant) / cubic;
                        *t2 = -(quadratic + discriminant) / cubic;
                    }
                    else if (discriminant == 0)
                    {
                        *t1 = -quadratic / cubic;
                    }
                }
                else
                {
                    if (fabsf(quadratic) > epsilon)
                        *t1 = -linear / (2 * quadratic);
                }
            }
        }

        // src: PDB 1.10.155 (members, accessors): the sorted stroke paths; a path's vertex count keeps flags in its top
        // bits, and a vertex index past the count wraps to the path's start
        class StrokeSorter
        {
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

            struct PathType
            {
                unsigned int start;
                unsigned int numVer;
            };

            unsigned int GetPathCount() const { return (unsigned int)OutPaths.GetSize(); }

            unsigned int GetVertexCount(unsigned int pathIndex) const { return OutPaths[pathIndex].numVer & 0x0FFFFFFF; }

            const VertexType& GetVertex(unsigned int pathIndex, unsigned int vertexIndex) const
            {
                const PathType& path = OutPaths[pathIndex];
                unsigned int count = path.numVer & 0x0FFFFFFF;
                return OutVertices[path.start + ((vertexIndex < count) ? vertexIndex : vertexIndex - count)];
            }

            uint8_t unknown000[0x78];
            ArrayPaged<VertexType, 4, 16> OutVertices;
            ArrayPaged<PathType, 4, 16> OutPaths;
            unsigned int LastVertex;
        };

        // src: PDB 1.10.155 (member)
        struct StrokeGenerator
        {
            uint8_t unknown000[0xa8];
            StrokeSorter mStrokeSorter;
        };

        template <class Transformer>
        ShapePathType AddStrokeToSorter(const ShapeDataInterface& shape, ShapePosInfo* pos, unsigned int strokeStyleIdx,
                                        const Transformer& trans, StrokeGenerator* gen);

        // The bounds of a stroke with round joins and caps: the bounds of its sorted paths (curves by their end points
        // and turning points) grown by half the stroke width.
        template <class Transformer>
        Rect<float> ComputeBoundsRoundStrokeSorter(const ShapeDataInterface& shape, ShapePosInfo* pos,
                                                   unsigned int strokeStyleIdx, const Transformer& trans, float scaledWidth,
                                                   StrokeGenerator* gen);

        template <>
        Rect<float> ComputeBoundsRoundStrokeSorter<Matrix2x4<float> >(const ShapeDataInterface& shape, ShapePosInfo* pos,
                                                                    unsigned int strokeStyleIdx,
                                                                    const Matrix2x4<float>& trans, float scaledWidth,
                                                                    StrokeGenerator* gen)
        {
            Rect<float> box(1e30f, 1e30f, -1e30f, -1e30f);
            AddStrokeToSorter(shape, pos, strokeStyleIdx, trans, gen);

            unsigned int pathIndex, vertexIndex;
            for (pathIndex = 0; pathIndex < gen->mStrokeSorter.GetPathCount(); ++pathIndex)
            {
                unsigned int count = gen->mStrokeSorter.GetVertexCount(pathIndex);
                float previousX = 0;
                float previousY = 0;
                for (vertexIndex = 0; vertexIndex < count;)
                {
                    const StrokeSorter::VertexType& point1 = gen->mStrokeSorter.GetVertex(pathIndex, vertexIndex++);

                    if (point1.segType == Math2D::Seg_MoveTo || point1.segType == Math2D::Seg_LineTo)
                    {
                        box.ExpandToPoint(previousX = point1.x, previousY = point1.y);
                    }
                    else if (point1.segType == Math2D::Seg_QuadTo)
                    {
                        const StrokeSorter::VertexType& point2 = gen->mStrokeSorter.GetVertex(pathIndex, vertexIndex++);
                        float px, py, param;
                        param = Math2D::QuadCurveExtremum(previousX, point1.x, point2.x);
                        if (param > 0 && param < 1)
                        {
                            Math2D::PointOnQuadCurve(previousX, previousY, point1.x, point1.y, point2.x, point2.y, param, &px, &py);
                            box.ExpandToPoint(px, py);
                        }
                        param = Math2D::QuadCurveExtremum(previousY, point1.y, point2.y);
                        if (param > 0 && param < 1)
                        {
                            Math2D::PointOnQuadCurve(previousX, previousY, point1.x, point1.y, point2.x, point2.y, param, &px, &py);
                            box.ExpandToPoint(px, py);
                        }
                        box.ExpandToPoint(point2.x, point2.y);
                        previousX = point2.x;
                        previousY = point2.y;
                    }
                    else if (point1.segType == Math2D::Seg_CubicTo)
                    {
                        const StrokeSorter::VertexType& point2 = gen->mStrokeSorter.GetVertex(pathIndex, vertexIndex++);
                        const StrokeSorter::VertexType& point3 = gen->mStrokeSorter.GetVertex(pathIndex, vertexIndex++);

                        float px, py, t1, t2;
                        Math2D::CubicCurveExtremum(previousX, point1.x, point2.x, point3.x, &t1, &t2);
                        if (t1 > 0 && t1 < 1)
                        {
                            Math2D::PointOnCubicCurve(previousX, previousY, point1.x, point1.y, point2.x, point2.y, point3.x, point3.y, t1, &px, &py);
                            box.ExpandToPoint(px, py);
                        }
                        if (t2 > 0 && t2 < 1)
                        {
                            Math2D::PointOnCubicCurve(previousX, previousY, point1.x, point1.y, point2.x, point2.y, point3.x, point3.y, t2, &px, &py);
                            box.ExpandToPoint(px, py);
                        }

                        Math2D::CubicCurveExtremum(previousY, point1.y, point2.y, point3.y, &t1, &t2);
                        if (t1 > 0 && t1 < 1)
                        {
                            Math2D::PointOnCubicCurve(previousX, previousY, point1.x, point1.y, point2.x, point2.y, point3.x, point3.y, t1, &px, &py);
                            box.ExpandToPoint(px, py);
                        }
                        if (t2 > 0 && t2 < 1)
                        {
                            Math2D::PointOnCubicCurve(previousX, previousY, point1.x, point1.y, point2.x, point2.y, point3.x, point3.y, t2, &px, &py);
                            box.ExpandToPoint(px, py);
                        }
                        box.ExpandToPoint(point3.x, point3.y);
                        previousX = point3.x;
                        previousY = point3.y;
                    }
                }
            }

            if (box.IsNormal())
            {
                scaledWidth /= 2;
                box.x1 -= scaledWidth;
                box.y1 -= scaledWidth;
                box.x2 += scaledWidth;
                box.y2 += scaledWidth;
            }
            return box;
        }
    }
}
}   // namespace ns_Scaleform_Render_ComputeBoundsRoundStrokeSorter

// @f4 0x1421d2860  Scaleform/render/render_boundbox.h:88
namespace ns_Scaleform_Render_ExpandBoundsToPath_Scaleform_Render_Matrix2x4_float {
// src: PC_PDB_2019 0x1421d2860 (function name)
// src: PDB 1.10.155 (class, member, method, parameter and enumerator names, layouts, base classes, template arguments)
namespace Scaleform
{
    namespace Alg
    {
        // src: PDB 1.10.155 (Min, Max); forced inline because the library declares them so
        template <typename T>
        __forceinline const T Min(const T a, const T b)
        {
            return (a < b) ? a : b;
        }

        template <typename T>
        __forceinline const T Max(const T a, const T b)
        {
            return (b < a) ? a : b;
        }
    }

    namespace Render
    {
        // src: PDB 1.10.155 (enumerators)
        enum ShapePathType
        {
            Shape_EndShape = 0,
            Shape_NewPath = 1,
            Shape_NewLayer = 2
        };

        struct ShapePosInfo;

        // src: PDB 1.10.155 (members)
        template <class T>
        struct Matrix2x4Data
        {
            T M[2][4];
        };

        // src: PDB 1.10.155 (base, Transform)
        template <class T>
        class Matrix2x4 : public Matrix2x4Data<T>
        {
        public:
            inline void Transform(T* x, T* y) const;
        };

        // the point through the matrix: rotation and scale, then translation
        template <class T>
        inline void Matrix2x4<T>::Transform(T* x, T* y) const
        {
            T originalX = *x;
            T originalY = *y;
            *x = this->M[0][0] * originalX + this->M[0][1] * originalY + this->M[0][3];
            *y = this->M[1][0] * originalX + this->M[1][1] * originalY + this->M[1][3];
        }

        // src: PDB 1.10.155 (enumerators)
        enum PathEdgeType
        {
            Edge_EndPath = 0,
            Edge_LineTo = 1,
            Edge_QuadTo = 2,
            Edge_CubicTo = 3,
            Edge_MaxCoord = 6
        };

        struct FillStyleType;
        struct StrokeStyleType;

        // src: PDB 1.10.155 (slots 0 to 9)
        class ShapeDataInterface
        {
        public:
            virtual ~ShapeDataInterface();
            virtual bool IsEmpty() const;
            virtual unsigned int GetFillStyleCount() const = 0;
            virtual unsigned int GetStrokeStyleCount() const = 0;
            virtual void GetFillStyle(unsigned int idx, FillStyleType* p) const = 0;
            virtual void GetStrokeStyle(unsigned int idx, StrokeStyleType* p) const = 0;
            virtual unsigned int GetStartingPos() const = 0;
            virtual void Rewind() const;
            virtual ShapePathType ReadPathInfo(ShapePosInfo* pos, float* coord, unsigned int* styles) const = 0;
            virtual PathEdgeType ReadEdge(ShapePosInfo* pos, float* coord) const = 0;
        };
        // src: PDB 1.10.155 (members)
        template <class T>
        struct RectData
        {
            T x1;
            T y1;
            T x2;
            T y2;
        };

        // src: PDB 1.10.155 (base, constructor, ExpandToPoint)
        template <class T>
        class Rect : public RectData<T>
        {
        public:
            Rect(T left, T top, T right, T bottom)
            {
                this->x1 = left;
                this->y1 = top;
                this->x2 = right;
                this->y2 = bottom;
            }

            inline Rect<T>& ExpandToPoint(T x, T y);
        };

        template <class T>
        inline Rect<T>& Rect<T>::ExpandToPoint(T x, T y)
        {
            this->x1 = Alg::Min<T>(this->x1, x);
            this->y1 = Alg::Min<T>(this->y1, y);
            this->x2 = Alg::Max<T>(this->x2, x);
            this->y2 = Alg::Max<T>(this->y2, y);
            return *this;
        }

        namespace Math2D
        {
            // src: PDB 1.10.155 (enumerators)
            enum SegmentType
            {
                Seg_MoveTo = 0,
                Seg_LineTo = 1,
                Seg_QuadTo = 2,
                Seg_CubicTo = 3,
                Seg_EndPath = 4
            };

            // src: PDB 1.10.155 (helpers and their parameters)
            // the parameter of the quadratic's turning point in one coordinate, or -1 when it has none
            inline float QuadCurveExtremum(float x1, float x2, float x3)
            {
                float denominator = 2 * x2 - x1 - x3;
                return (denominator == 0) ? -1 : (x2 - x1) / denominator;
            }

            // the point at parameter t on a quadratic curve (de Casteljau)
            inline void PointOnQuadCurve(float x1, float y1, float x2, float y2, float x3, float y3, float t, float* x,
                                         float* y)
            {
                float ax = x1 + t * (x2 - x1);
                float ay = y1 + t * (y2 - y1);
                float bx = x2 + t * (x3 - x2);
                float by = y2 + t * (y3 - y2);
                *x = ax + t * (bx - ax);
                *y = ay + t * (by - ay);
            }

            // the point at parameter t on a cubic curve (de Casteljau)
            inline void PointOnCubicCurve(float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4,
                                          float t, float* x, float* y)
            {
                float ax = x1 + t * (x2 - x1);
                float ay = y1 + t * (y2 - y1);
                float bx = x2 + t * (x3 - x2);
                float by = y2 + t * (y3 - y2);
                float cx = x3 + t * (x4 - x3);
                float cy = y3 + t * (y4 - y3);

                float abx = ax + t * (bx - ax);
                float aby = ay + t * (by - ay);
                float bcx = bx + t * (cx - bx);
                float bcy = by + t * (cy - by);

                *x = abx + t * (bcx - abx);
                *y = aby + t * (bcy - aby);
            }

            // the parameters of the cubic's turning points in one coordinate (-1 where there is none): the roots of
            // its derivative, a quadratic; a nearly vanishing leading term leaves the linear case
            inline void CubicCurveExtremum(float x1, float x2, float x3, float x4, float* t1, float* t2)
            {
                float cubic = x4 - 3 * x3 + 3 * x2 - x1;
                float quadratic = x3 - 2 * x2 + x1;
                float linear = x2 - x1;
                float discriminant;
                float epsilon = 0.001f;
                *t1 = -1;
                *t2 = -1;

                if (fabsf(cubic) > epsilon)
                {
                    discriminant = quadratic * quadratic - cubic * linear;
                    if (discriminant > 0)
                    {
                        discriminant = sqrtf(discriminant);
                        *t1 = -(quadratic - discriminant) / cubic;
                        *t2 = -(quadratic + discriminant) / cubic;
                    }
                    else if (discriminant == 0)
                    {
                        *t1 = -quadratic / cubic;
                    }
                }
                else
                {
                    if (fabsf(quadratic) > epsilon)
                        *t1 = -linear / (2 * quadratic);
                }
            }
        }

        template <class Transformer>
        void ExpandBoundsToPath(const ShapeDataInterface& shape, const Transformer& trans, ShapePosInfo* pos, float* coord,
                                Rect<float>* bounds);

        // Grows bounds to one path of the shape, read from pos on and transformed: its points, and the turning points
        // of its curves.
        template <>
        void ExpandBoundsToPath<Matrix2x4<float> >(const ShapeDataInterface& shape, const Matrix2x4<float>& trans,
                                                   ShapePosInfo* pos, float* coord, Rect<float>* bounds)
        {
            trans.Transform(&coord[0], &coord[1]);
            bounds->ExpandToPoint(coord[0], coord[1]);
            float previousX = coord[0];
            float previousY = coord[1];

            PathEdgeType edgeKind;
            while ((edgeKind = shape.ReadEdge(pos, coord)) != Edge_EndPath)
            {
                if (edgeKind == Edge_LineTo)
                {
                    trans.Transform(&coord[0], &coord[1]);
                    bounds->ExpandToPoint(coord[0], coord[1]);
                    previousX = coord[0];
                    previousY = coord[1];
                }
                else if (edgeKind == Edge_QuadTo)
                {
                    trans.Transform(&coord[0], &coord[1]);
                    trans.Transform(&coord[2], &coord[3]);

                    float px, py, param;
                    param = Math2D::QuadCurveExtremum(previousX, coord[0], coord[2]);
                    if (param > 0 && param < 1)
                    {
                        Math2D::PointOnQuadCurve(previousX, previousY, coord[0], coord[1], coord[2], coord[3], param, &px, &py);
                        bounds->ExpandToPoint(px, py);
                    }
                    param = Math2D::QuadCurveExtremum(previousY, coord[1], coord[3]);
                    if (param > 0 && param < 1)
                    {
                        Math2D::PointOnQuadCurve(previousX, previousY, coord[0], coord[1], coord[2], coord[3], param, &px, &py);
                        bounds->ExpandToPoint(px, py);
                    }
                    bounds->ExpandToPoint(coord[2], coord[3]);
                    previousX = coord[2];
                    previousY = coord[3];
                }
                else if (edgeKind == Edge_CubicTo)
                {
                    trans.Transform(&coord[0], &coord[1]);
                    trans.Transform(&coord[2], &coord[3]);
                    // the game's code transforms coord[3] and coord[4] here (as the library does), not the last point
                    trans.Transform(&coord[3], &coord[4]);

                    float px, py, t1, t2;

                    Math2D::CubicCurveExtremum(previousX, coord[0], coord[2], coord[4], &t1, &t2);
                    if (t1 > 0 && t1 < 1)
                    {
                        Math2D::PointOnCubicCurve(previousX, previousY, coord[0], coord[1], coord[2], coord[3], coord[4], coord[5],
                                                  t1, &px, &py);
                        bounds->ExpandToPoint(px, py);
                    }
                    if (t2 > 0 && t2 < 1)
                    {
                        Math2D::PointOnCubicCurve(previousX, previousY, coord[0], coord[1], coord[2], coord[3], coord[4], coord[5],
                                                  t2, &px, &py);
                        bounds->ExpandToPoint(px, py);
                    }

                    Math2D::CubicCurveExtremum(previousY, coord[1], coord[3], coord[5], &t1, &t2);
                    if (t1 > 0 && t1 < 1)
                    {
                        Math2D::PointOnCubicCurve(previousX, previousY, coord[0], coord[1], coord[2], coord[3], coord[4], coord[5],
                                                  t1, &px, &py);
                        bounds->ExpandToPoint(px, py);
                    }
                    if (t2 > 0 && t2 < 1)
                    {
                        Math2D::PointOnCubicCurve(previousX, previousY, coord[0], coord[1], coord[2], coord[3], coord[4], coord[5],
                                                  t2, &px, &py);
                        bounds->ExpandToPoint(px, py);
                    }

                    bounds->ExpandToPoint(coord[4], coord[5]);
                    previousX = coord[4];
                    previousY = coord[5];
                }
            }
        }    }
}
}   // namespace ns_Scaleform_Render_ExpandBoundsToPath_Scaleform_Render_Matrix2x4_float

// @f4 0x1421d3f20  Scaleform/render/Render_HitTest.h:484
namespace ns_Scaleform_Render_HitTestFillAndStrokes_Scaleform_Render_TransformerBase {
struct ShapeDataInterface
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual int unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
};

bool Scaleform_Render_HitTestFill_Scaleform_Render_TransformerBase(ShapeDataInterface* object);
bool Scaleform_Render_HitTestShapeStrokes_Scaleform_Render_TransformerBase(ShapeDataInterface* object, void* arg, float a, float b, uint64_t p1, uint64_t p2);

bool Scaleform_Render_HitTestFillAndStrokes_Scaleform_Render_TransformerBase(ShapeDataInterface* shape, void* trans, float x, float y, uint64_t gen, uint64_t tol)
{
    if (Scaleform_Render_HitTestFill_Scaleform_Render_TransformerBase(shape))
        return true;

    if (shape->unk18() != 0) {
        shape->unk38();
        return Scaleform_Render_HitTestShapeStrokes_Scaleform_Render_TransformerBase(shape, trans, x, y, gen, tol);
    }

    return false;
}
}   // namespace ns_Scaleform_Render_HitTestFillAndStrokes_Scaleform_Render_TransformerBase

// @f4 0x1421d43d0  Scaleform/render/Render_HitTest.h:266
namespace ns_Scaleform_Render_HitTestRoundJoinStroke_Scaleform_Render_TransformerBase {
namespace Scaleform {
namespace Render {
class ShapeDataInterface;
struct ShapePosInfo;
class TransformerBase;
struct ToleranceParams;
class VertexPath {
public:
  virtual ~VertexPath();
  virtual void Clear();
  virtual float GetLastX() const;
  virtual float GetLastY() const;
  virtual void AddVertex(float, float);
};
struct StrokeSorter {
  struct PathType {
    unsigned start, numVer;
    unsigned count() const { return numVer & 0x0fffffff; }
  };
  struct VertexType {
    float x, y, Dist;
    unsigned char segType, snapX, snapY;
  };
  template <class T> struct Paged {
    void *pHeap;
    size_t Size, NumPages, MaxPages;
    T **Pages;
    const T &operator[](size_t i) const { return Pages[i >> 4][i & 15]; }
  };
  char sourcePathsAndSortOrder[120];
  Paged<VertexType> OutVertices;
  Paged<PathType> OutPaths;
  void *LastVertex;
  const VertexType &vertex(unsigned p, unsigned i) const {
    const PathType &path = OutPaths[p];
    unsigned n = path.count();
    if (i >= n)
      i -= n;
    return OutVertices[path.start + i];
  }
};
struct StrokeGenerator {
  char heapsAndStroker[168];
  StrokeSorter mStrokeSorter;
  VertexPath mPath;
};
extern int AddStrokeToSorter(const ShapeDataInterface &, ShapePosInfo *, unsigned,
                         const TransformerBase &, StrokeGenerator *);
extern void TessellateQuadCurve(VertexPath *, const ToleranceParams &, float, float,
                          float, float);
extern void TessellateCubicCurve(VertexPath *, const ToleranceParams &, float, float,
                          float, float, float, float);
extern bool HitTestRoundStroke(const VertexPath &, float, float, float);
template <class T>
bool HitTestRoundJoinStroke(const ShapeDataInterface &, ShapePosInfo *,
                            unsigned, const T &, float, float, float,
                            StrokeGenerator *, const ToleranceParams &);
// src: PC_PDB_2019 0x1421d43d0
template <>
bool HitTestRoundJoinStroke<TransformerBase>(
    const ShapeDataInterface &shape, ShapePosInfo *pos, unsigned strokeStyleIdx,
    const TransformerBase &trans, float scaledWidth, float x, float y,
    StrokeGenerator *gen, const ToleranceParams &tol) {
  AddStrokeToSorter(shape, pos, strokeStyleIdx, trans, gen);
  StrokeSorter &sorter = gen->mStrokeSorter;
  for (unsigned p = 0; p < (unsigned)sorter.OutPaths.Size; ++p) {
    unsigned count = sorter.OutPaths[p].count();
    gen->mPath.Clear();
    for (unsigned i = 0; i < count;) {
      const StrokeSorter::VertexType &v = sorter.vertex(p, i++);
      if (v.segType >= 2) {
        if (v.segType == 2) {
          const StrokeSorter::VertexType &end = sorter.vertex(p, i++);
          TessellateQuadCurve(&gen->mPath, tol, v.x, v.y, end.x, end.y);
        }
      } else
        gen->mPath.AddVertex(v.x, v.y);
      if (v.segType == 3) {
        const StrokeSorter::VertexType &c = sorter.vertex(p, i++);
        const StrokeSorter::VertexType &end = sorter.vertex(p, i++);
        TessellateCubicCurve(&gen->mPath, tol, v.x, v.y, c.x, c.y, end.x, end.y);
      }
    }
    if (HitTestRoundStroke(gen->mPath, scaledWidth, x, y))
      return true;
  }
  return false;
}
} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_HitTestRoundJoinStroke_Scaleform_Render_TransformerBase

// @f4 0x1421d4ec0  Scaleform/kernel/SF_RefCount.h:402
void Scaleform_RefCountImpl_AddRef(void* object);

ObjectSlot* Scaleform_Ptr_Scaleform_Render_DashArray_ctor(ObjectSlot* destination, ObjectSlot* source)
{
    void* object = source->object;
    if (object)
        Scaleform_RefCountImpl_AddRef(object);
    destination->object = source->object;
    return destination;
}

// @f4 0x1421d4f10  Scaleform/kernel/SF_RefCount.h:397
namespace ns_Scaleform_Ptr_Scaleform_Render_MorphShapeData_ctor {
void Scaleform_RefCountImpl_AddRef(void* object);

ObjectSlot* Scaleform_Ptr_Scaleform_Render_MorphShapeData_ctor(ObjectSlot* slot, void* pobj)
{
    if (pobj)
        Scaleform_RefCountImpl_AddRef(pobj);
    slot->object = pobj;
    return slot;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_MorphShapeData_ctor

// @f4 0x1421d4f60  Scaleform/kernel/SF_RefCount.h:402
void Scaleform_RefCountImpl_AddRef(void* object);

ObjectSlot* Scaleform_Ptr_Scaleform_Render_ShapeDataInterface_ctor_Render_ShapeMeshProvider_2(ObjectSlot* destination, ObjectSlot* source)
{
    void* object = source->object;
    if (object)
        Scaleform_RefCountImpl_AddRef(object);
    destination->object = source->object;
    return destination;
}

// @f4 0x1421d4fa0  Scaleform/kernel/SF_RefCount.h:397
namespace ns_Scaleform_Ptr_Scaleform_Render_ShapeDataInterface_ctor_Render_ShapeMeshProvider_3 {
void Scaleform_RefCountImpl_AddRef(void* object);

ObjectSlot* Scaleform_Ptr_Scaleform_Render_ShapeDataInterface_ctor_Render_ShapeMeshProvider_3(ObjectSlot* slot, void* pobj)
{
    if (pobj)
        Scaleform_RefCountImpl_AddRef(pobj);
    slot->object = pobj;
    return slot;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_ShapeDataInterface_ctor_Render_ShapeMeshProvider_3

// @f4 0x1421d51b0  Scaleform/render/Render_ShapeMeshProvider.cpp:34
namespace ns_Scaleform_Render_MorphInterpolator_ctor {
struct MorphInterpolator;
struct ShapePosInfo;

struct MorphInterpolator
{
    void* volatile m0;
    int m8;
    uint8_t padc[0x4];
    void* pShapeData;
    void* pMorphData;
    float m20;
    int m24;
    int m28;
    int m2c;
    int m30;
    int m34;
    int m38;
    int m3c;
    int m40;
    int m44;
    int m48;
    int m4c;
    int m50;
    int m54;
    int m58;
    int m5c;
    int m60;
    int m64;
    int m68;
    int m6c;
    int m70;
    int m74;
    int m78;
    int m7c;
    int m80;
    int m84;
    int m88;
    int m8c;
    int m90;
};

struct ShapePosInfo
{
    int m0;
    int m4;
    int m8;
    int mc;
    int m10;
    int m14;
    int m18;
    int m1c;
    int m20;
    int m24;
    int m28;
    int m2c;
    int m30;
    int m34;
};

extern void* Scaleform_RefCountImplCore_vftable;
extern void* Scaleform_Render_MorphInterpolator_vftable;
void Scaleform_RefCountImpl_AddRef(void*);

MorphInterpolator* Scaleform_Render_MorphInterpolator_ctor(MorphInterpolator* apArg1, void* shape, void* morph, float ratio, ShapePosInfo* pos2)
{
    apArg1->m0 = &Scaleform_RefCountImplCore_vftable;
    (&apArg1->m0)[0] = &Scaleform_Render_MorphInterpolator_vftable;
    (&apArg1->m8)[0] = 1;
    if (shape != 0)
    {
        Scaleform_RefCountImpl_AddRef(shape);
    }
    apArg1->pShapeData = shape;
    if (morph != 0)
    {
        Scaleform_RefCountImpl_AddRef(morph);
    }
    apArg1->pMorphData = morph;
    (&apArg1->m20)[0] = ratio;
    apArg1->m24 = pos2->m0;
    apArg1->m28 = pos2->m4;
    apArg1->m2c = pos2->m8;
    apArg1->m30 = pos2->mc;
    apArg1->m34 = pos2->m10;
    apArg1->m38 = pos2->m14;
    apArg1->m3c = pos2->m18;
    apArg1->m40 = pos2->m1c;
    apArg1->m44 = pos2->m20;
    apArg1->m48 = pos2->m24;
    apArg1->m4c = pos2->m28;
    apArg1->m50 = pos2->m2c;
    apArg1->m54 = pos2->m30;
    apArg1->m58 = pos2->m34;
    apArg1->m5c = pos2->m0;
    apArg1->m60 = pos2->m4;
    apArg1->m64 = pos2->m8;
    apArg1->m68 = pos2->mc;
    apArg1->m6c = pos2->m10;
    apArg1->m70 = pos2->m14;
    apArg1->m74 = pos2->m18;
    apArg1->m78 = pos2->m1c;
    apArg1->m7c = pos2->m20;
    apArg1->m80 = pos2->m24;
    apArg1->m84 = pos2->m28;
    apArg1->m88 = pos2->m2c;
    apArg1->m8c = pos2->m30;
    apArg1->m90 = pos2->m34;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_MorphInterpolator_ctor

// @f4 0x1421d55a0
namespace ns_Scaleform_Render_StrokeStyleType_ctor {
void Scaleform_RefCountImpl_AddRef(void* object);

struct StrokeStyleType
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    void* unk18;
    void* unk20;
};

StrokeStyleType* Scaleform_Render_StrokeStyleType_ctor(StrokeStyleType* destination, const StrokeStyleType* source)
{
    destination->unk00 = source->unk00;
    destination->unk04 = source->unk04;
    destination->unk08 = source->unk08;
    destination->unk0c = source->unk0c;
    destination->unk10 = source->unk10;

    if (source->unk18 != nullptr)
        Scaleform_RefCountImpl_AddRef(source->unk18);
    destination->unk18 = source->unk18;

    if (source->unk20 != nullptr)
        Scaleform_RefCountImpl_AddRef(source->unk20);
    destination->unk20 = source->unk20;

    return destination;
}
}   // namespace ns_Scaleform_Render_StrokeStyleType_ctor

// @f4 0x1421d57b0  Scaleform/kernel/sf_arraystaticbuff.h:38
namespace ns_Scaleform_ArrayStaticBuffPOD_unsigned_short_72_2_dtor {
struct MemoryHeap
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* ptr);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct Object
{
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
    void* unkA8;
};

void Scaleform_ArrayStaticBuffPOD_unsigned_short_72_2_dtor(Object* object)
{
    void* buffer = object->unkA8;
    void* inlineBuffer = &object->unk18;

    if (buffer != inlineBuffer)
        Scaleform_Memory_pGlobalHeap->unk60(buffer);

    object->unkA8 = inlineBuffer;
    object->unk08 = 0;
}
}   // namespace ns_Scaleform_ArrayStaticBuffPOD_unsigned_short_72_2_dtor

// @f4 0x1421d5810  Scaleform/kernel/sf_arraystaticbuff.h:38
namespace ns_Scaleform_ArrayStaticBuffPOD_unsigned_int_16_2_dtor {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct ArrayStaticBuffPOD
{
    void* pHeap;
    uint64_t Size;
    uint64_t Reserved;
    uint32_t Static[16];
    uint32_t* Data;
};

struct MemoryHeap
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* current);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayStaticBuffPOD_unsigned_int_16_2_dtor(ArrayStaticBuffPOD* const object)
{
    uint32_t* current = object->Data;
    uint32_t* head = object->Static;
    if (current != head)
    {
        Scaleform_Memory_pGlobalHeap->unknown060(current);
        object->Data = head;
        object->Size = 0;
    }
    else
    {
        object->Data = head;
        object->Size = 0;
    }
}
}   // namespace ns_Scaleform_ArrayStaticBuffPOD_unsigned_int_16_2_dtor

// @f4 0x1421d5870  Scaleform/kernel/sf_arraystaticbuff.h:38
namespace ns_Scaleform_ArrayStaticBuffPOD_dtor_VertexOutput {
struct Object
{
    uint8_t unknown000[0x8];
    void* unknown008;
    uint8_t unknown010[0x8];
    void* unknown018;
    uint8_t unknown020[0x1f8];
    void* unknown218;
};

struct MemoryHeap
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* current);
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayStaticBuffPOD_dtor_VertexOutput(Object* object)
{
    void* current = object->unknown218;
    void* head = &object->unknown018;
    if (current != head)
    {
        Scaleform_Memory_pGlobalHeap->unknown060(current);
        object->unknown218 = head;
        object->unknown008 = 0;
    }
    else
    {
        object->unknown218 = head;
        object->unknown008 = 0;
    }
}
}   // namespace ns_Scaleform_ArrayStaticBuffPOD_dtor_VertexOutput

// @f4 0x1421d58d0  Scaleform/kernel/sf_arraystaticbuff.h:38
namespace ns_Scaleform_ArrayStaticBuffPOD_dtor_ShapeMeshProvider {
struct MemoryHeap
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* ptr);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct Object
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t inlineBuffer[0x300];
    void* buffer;
};

void Scaleform_ArrayStaticBuffPOD_dtor_ShapeMeshProvider(Object* object)
{
    void* buffer = object->buffer;
    void* inlineBuffer = &object->inlineBuffer[0];

    if (buffer != inlineBuffer)
        Scaleform_Memory_pGlobalHeap->unk60(buffer);

    object->buffer = inlineBuffer;
    object->unk08 = 0;
}
}   // namespace ns_Scaleform_ArrayStaticBuffPOD_dtor_ShapeMeshProvider

// @f4 0x1421d5990
namespace ns_Scaleform_Render_ShapeDataFloatTempl_dtor_ArrayLH_POD {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
    uint8_t pad19[0x17];
    unsigned char m30; // +0x30
};

void Scaleform_ArrayDataBase_dtor_Render_FillStyleType(void*);
void Scaleform_ArrayDataBase_dtor_Render_StrokeStyleType(void*);
void Scaleform_RefCountImplCore_dtor(void*);

void Scaleform_Render_ShapeDataFloatTempl_dtor_ArrayLH_POD(Object* apArg1)
{
    Scaleform_ArrayDataBase_dtor_Render_StrokeStyleType(&apArg1->m30);
    Scaleform_ArrayDataBase_dtor_Render_FillStyleType(&apArg1->m18);
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace ns_Scaleform_Render_ShapeDataFloatTempl_dtor_ArrayLH_POD

// @f4 0x1421d5a20  Scaleform/render/Render_MeshKey.h:148
namespace ns_Scaleform_Render_MeshProvider_KeySupport_dtor {
extern uint8_t Scaleform_Render_MeshProvider_KeySupport_vftable_RefCountBase;
extern uint8_t Scaleform_Render_MeshProvider_KeySupport_vftable;
extern uint8_t Scaleform_Render_MeshProvider_vftable;

void Scaleform_Render_MeshKeySetHandle_releaseCache(void* p);
void Scaleform_RefCountImplCore_dtor(void* p);

struct MeshProvider_KeySupport {
    void* vtable;
    void* unk08;
    void* unk10;
    void* hKeySet_pManager;
    void* hKeySet_pKeySet;
};

void Scaleform_Render_MeshProvider_KeySupport_dtor(MeshProvider_KeySupport* object)
{
    object->vtable = &Scaleform_Render_MeshProvider_KeySupport_vftable_RefCountBase;
    object->unk10 = &Scaleform_Render_MeshProvider_KeySupport_vftable;
    Scaleform_Render_MeshKeySetHandle_releaseCache(&object->hKeySet_pManager);
    object->unk10 = &Scaleform_Render_MeshProvider_vftable;
    Scaleform_RefCountImplCore_dtor(object);
}
}   // namespace ns_Scaleform_Render_MeshProvider_KeySupport_dtor

// @f4 0x1421d5a70
namespace ns_Scaleform_Render_MorphInterpolator_dtor {
struct MorphInterpolator;

struct MorphInterpolator
{
    uint8_t pad0[0x10];
    void* pShapeData; // +0x10
    void* pMorphData; // +0x18
};

void Scaleform_RefCountImplCore_dtor(void*);
void Scaleform_RefCountImpl_Release(void*);

void Scaleform_Render_MorphInterpolator_dtor(MorphInterpolator* apArg1)
{
    if (apArg1->pMorphData != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->pMorphData);
    }
    if (apArg1->pShapeData != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->pShapeData);
    }
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace ns_Scaleform_Render_MorphInterpolator_dtor

// @f4 0x1421d5b50
namespace ns_Scaleform_Render_Scale9GridTess_dtor {
struct Scale9GridTess
{
    uint8_t unknown000[0x190];
    void* unknown190;
    uint8_t unknown198[0x8];
    uint8_t unknown1a0;
    uint8_t unknown1a1[0x8f];
    void* unknown230;
};

struct MemoryHeap
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* current);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_Render_Scale9GridTess_dtor(Scale9GridTess* object)
{
    void* current = object->unknown230;
    void* head = &object->unknown1a0;
    if (current != head)
    {
        Scaleform_Memory_pGlobalHeap->unknown060(current);
        object->unknown230 = head;
        object->unknown190 = 0;
    }
    else
    {
        object->unknown230 = head;
        object->unknown190 = 0;
    }
}
}   // namespace ns_Scaleform_Render_Scale9GridTess_dtor

// @f4 0x1421d5bc0  Scaleform/render/Render_ShapeMeshProvider.h:114
namespace ns_Scaleform_Render_ShapeMeshProvider_dtor {
struct ShapeMeshProvider;
struct MemoryHeap;

struct ShapeMeshProvider
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    unsigned char m18; // +0x18
    uint8_t pad19[0xf];
    void* m28; // +0x28
    uint8_t pad30[0x10];
    void* m40; // +0x40
    uint8_t pad48[0x10];
    void* m58; // +0x58
    void* m60; // +0x60
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_Render_MeshProvider_vftable[];
extern unsigned char Scaleform_Render_MeshProvider_KeySupport_vftable_RefCountBase[];
extern unsigned char Scaleform_Render_MeshProvider_KeySupport_vftable[];
extern unsigned char Scaleform_Render_ShapeMeshProvider_vftable_RefCountBase[];
extern unsigned char Scaleform_Render_ShapeMeshProvider_vftable_MeshProvider[];
void Scaleform_RefCountImplCore_dtor(void*);
void Scaleform_RefCountImpl_Release(void*);
void Scaleform_Render_MeshKeySetHandle_releaseCache(void*);

void Scaleform_Render_ShapeMeshProvider_dtor(ShapeMeshProvider* apArg1)
{
    apArg1->m0 = Scaleform_Render_ShapeMeshProvider_vftable_RefCountBase;
    apArg1->m10 = Scaleform_Render_ShapeMeshProvider_vftable_MeshProvider;
    if (apArg1->m60 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m60);
    }
    if (apArg1->m58 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m58);
    }
    Scaleform_Memory_pGlobalHeap->Free(apArg1->m40);
    Scaleform_Memory_pGlobalHeap->Free(apArg1->m28);
    apArg1->m0 = Scaleform_Render_MeshProvider_KeySupport_vftable_RefCountBase;
    apArg1->m10 = Scaleform_Render_MeshProvider_KeySupport_vftable;
    Scaleform_Render_MeshKeySetHandle_releaseCache(&apArg1->m18);
    apArg1->m10 = Scaleform_Render_MeshProvider_vftable;
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace ns_Scaleform_Render_ShapeMeshProvider_dtor

// @f4 0x1421d5c70  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_Render_MorphShapeData_operator_assign {
// src: PC_PDB_2019 0x1421d5c70
namespace Scaleform
{
	class Unnamed;
	void Scaleform_RefCountImpl_Release(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			Scaleform_RefCountImpl_Release(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<Unnamed>;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_MorphShapeData_operator_assign

// @f4 0x1421d5cb0  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_Render_Scale9GridInfo_operator_assign {
// src: PC_PDB_2019 0x1421d5cb0
namespace Scaleform
{
	class Unnamed;
	void Scaleform_RefCountImpl_Release(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			Scaleform_RefCountImpl_Release(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<Unnamed>;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Scale9GridInfo_operator_assign

// @f4 0x1421d5cf0  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_Render_ShapeDataInterface_operator_assign {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_Scaleform_Render_ShapeDataInterface_operator_assign(Object* apArg1, void* psrc)
{
    if (psrc != 0)
    {
        Scaleform_RefCountImpl_AddRef(psrc, psrc);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = psrc;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_ShapeDataInterface_operator_assign

// @f4 0x1421d5f44
namespace ns_Scaleform_Render_MeshProvider_KeySupport_vector_deleting_dtor {
namespace Scaleform {
namespace Render {

struct MeshProvider_KeySupportPrimaryBase {
    virtual ~MeshProvider_KeySupportPrimaryBase();
    char pad[0x8];
};

struct MeshProvider_KeySupportSecondaryBase {
    virtual ~MeshProvider_KeySupportSecondaryBase();
};

class MeshProvider_KeySupport : public MeshProvider_KeySupportPrimaryBase, public MeshProvider_KeySupportSecondaryBase {
public:
    // src: RTTI 0x1421d5f44
    virtual ~MeshProvider_KeySupport();
};

} // namespace Render
} // namespace Scaleform

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<Scaleform::Render::MeshProvider_KeySupport>();
}   // namespace ns_Scaleform_Render_MeshProvider_KeySupport_vector_deleting_dtor

// @f4 0x1421d5f50
namespace ns_Scaleform_Render_MeshProvider_RCImpl_vector_deleting_dtor {
namespace Scaleform
{
    // src: reasoned from the reference count and the MeshProvider_KeySupport base symbols.
    class RefCountImpl
    {
    public:
        virtual ~RefCountImpl();
        int RefCount;
    };

    template <class C, int Stat>
    class RefCountBase : public RefCountImpl
    {
    };

    namespace Render
    {
        class MeshProvider
        {
        public:
            virtual ~MeshProvider();
        };

        // src: PC_PDB_2019 0x1421d5f50
        // Destruction through MeshProvider adjusts to the complete object.
        class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, 2>, public MeshProvider
        {
        public:
            virtual ~MeshProvider_RCImpl();
        };

        // src: reasoned from the construction of a reference-counted provider.
        template <class T>
        inline T* CreateProvider()
        {
            return new T;
        }

        template MeshProvider_RCImpl* CreateProvider<MeshProvider_RCImpl>();
    }
}
}   // namespace ns_Scaleform_Render_MeshProvider_RCImpl_vector_deleting_dtor

// @f4 0x1421d5f5c
namespace ns_Scaleform_Render_ShapeMeshProvider_vector_deleting_dtor {
struct ThunkPrimaryBase {
    virtual ~ThunkPrimaryBase();
    virtual void Scaleform_Render_ShapeMeshProvider_scalar_deleting_dtor();
    char pad[0x8];
};

struct ThunkSecondaryBase {
    virtual void Scaleform_Render_ShapeMeshProvider_scalar_deleting_dtor();
};

class ThunkOwner : public ThunkPrimaryBase, public ThunkSecondaryBase {
public:
    // src: REASONED 0x1421d5f5c
    virtual void Scaleform_Render_ShapeMeshProvider_scalar_deleting_dtor();
};

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<ThunkOwner>();
}   // namespace ns_Scaleform_Render_ShapeMeshProvider_vector_deleting_dtor

// @f4 0x1421d5f70
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_MorphShapeData {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBase_scalar_deleting_dtor_MorphShapeData(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_MorphShapeData

// @f4 0x1421d5fb0
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_MeshProvider_RCImpl {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBase_scalar_deleting_dtor_MeshProvider_RCImpl(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_MeshProvider_RCImpl

// @f4 0x1421d5ff0
namespace ns_Scaleform_Render_ShapeDataFloatTempl_scalar_deleting_dtor_ArrayLH_POD {
struct Object;
struct MemoryHeap;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
    uint8_t pad19[0x17];
    unsigned char m30; // +0x30
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_ArrayDataBase_dtor_Render_FillStyleType(void*);
void Scaleform_ArrayDataBase_dtor_Render_StrokeStyleType(void*, int);
void Scaleform_RefCountImplCore_dtor(void*);

void* Scaleform_Render_ShapeDataFloatTempl_scalar_deleting_dtor_ArrayLH_POD(Object* apArg1, int apArg2)
{
    Scaleform_ArrayDataBase_dtor_Render_StrokeStyleType(&apArg1->m30, apArg2);
    Scaleform_ArrayDataBase_dtor_Render_FillStyleType(&apArg1->m18);
    Scaleform_RefCountImplCore_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_ShapeDataFloatTempl_scalar_deleting_dtor_ArrayLH_POD

// @f4 0x1421d6040
namespace ns_Scaleform_Render_TransformerWrapper_scalar_deleting_dtor_Scale9GridInfo {
void operator_delete_BGSAIWorldLocation(void *object);

extern void *Scaleform_Render_TransformerBase_vftable;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *Scaleform_Render_TransformerWrapper_scalar_deleting_dtor_Scale9GridInfo(UnkObject *object, unsigned char flags)
{
    object->vftable = &Scaleform_Render_TransformerBase_vftable;
    if (flags & 1)
        operator_delete_BGSAIWorldLocation(object);
    return object;
}
}   // namespace ns_Scaleform_Render_TransformerWrapper_scalar_deleting_dtor_Scale9GridInfo

// @f4 0x1421d6070
namespace ns_Scaleform_Render_TransformerWrapper_scalar_deleting_dtor_Matrix2x4 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_Render_TransformerBase_vftable[];
void operator_delete_BGSAIWorldLocation(Object*, unsigned char);

void* Scaleform_Render_TransformerWrapper_scalar_deleting_dtor_Matrix2x4(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_Render_TransformerBase_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_TransformerWrapper_scalar_deleting_dtor_Matrix2x4

// @f4 0x1421d60a0
namespace ns_Scaleform_Render_MeshProvider_scalar_deleting_dtor {
struct MeshProvider;

struct MeshProvider
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_Render_MeshProvider_vftable[];
void operator_delete_BGSAIWorldLocation(MeshProvider*, unsigned char);

void* Scaleform_Render_MeshProvider_scalar_deleting_dtor(MeshProvider* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_Render_MeshProvider_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_MeshProvider_scalar_deleting_dtor

// @f4 0x1421d60d0
namespace ns_Scaleform_Render_MeshProvider_KeySupport_scalar_deleting_dtor {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct MeshProviderKeySupport;
struct MemoryHeap;

struct MeshProviderKeySupport
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    unsigned char m18; // +0x18
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void* vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_Render_MeshProvider_vftable[];
extern unsigned char Scaleform_Render_MeshProvider_KeySupport_vftable_RefCountBase[];
extern unsigned char Scaleform_Render_MeshProvider_KeySupport_vftable[];
void* Scaleform_RefCountImplCore_dtor(void*);
void* Scaleform_Render_MeshKeySetHandle_releaseCache(void*, int);

// src: PC_PDB_2019 0x1421d60d0 (Scaleform::Render::MeshProvider_KeySupport vector deleting destructor)
void* MeshProviderKeySupport_VectorDeletingDestructor(MeshProviderKeySupport* self, int flags)
{
    self->m0 = Scaleform_Render_MeshProvider_KeySupport_vftable_RefCountBase;
    self->m10 = Scaleform_Render_MeshProvider_KeySupport_vftable;
    Scaleform_Render_MeshKeySetHandle_releaseCache(&self->m18, flags);
    self->m10 = Scaleform_Render_MeshProvider_vftable;
    Scaleform_RefCountImplCore_dtor(self);
    if ((flags & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(self);
    }
    return self;
}
}   // namespace ns_Scaleform_Render_MeshProvider_KeySupport_scalar_deleting_dtor

// @f4 0x1421d6140
namespace ns_Scaleform_Render_MeshProvider_RCImpl_scalar_deleting_dtor {
struct MeshProvider_RCImpl;
struct MemoryHeap;

struct MeshProvider_RCImpl
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_Render_MeshProvider_vftable[];
void Scaleform_RefCountImplCore_dtor(MeshProvider_RCImpl*, int);

void* Scaleform_Render_MeshProvider_RCImpl_scalar_deleting_dtor(MeshProvider_RCImpl* apArg1, int apArg2)
{
    apArg1->m10 = Scaleform_Render_MeshProvider_vftable;
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_MeshProvider_RCImpl_scalar_deleting_dtor

// @f4 0x1421d6190
namespace ns_Scaleform_Render_MorphInterpolator_scalar_deleting_dtor {
struct MorphInterpolator;
struct MemoryHeap;

struct MorphInterpolator
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    void* m18; // +0x18
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Render_MorphInterpolator_scalar_deleting_dtor(MorphInterpolator* apArg1, int apArg2)
{
    if (apArg1->m18 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m18);
    }
    if (apArg1->m10 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m10);
    }
    Scaleform_RefCountImplCore_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_MorphInterpolator_scalar_deleting_dtor

// @f4 0x1421d61f0
namespace ns_Scaleform_Render_MorphShapeData_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_Render_MorphShapeData_dtor(void*, int);

void* Scaleform_Render_MorphShapeData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_Render_MorphShapeData_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_MorphShapeData_scalar_deleting_dtor

// @f4 0x1421d6230
namespace ns_Scaleform_Render_ShapeMeshProvider_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_Render_ShapeMeshProvider_dtor(void*, int);

void* Scaleform_Render_ShapeMeshProvider_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_Render_ShapeMeshProvider_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_ShapeMeshProvider_scalar_deleting_dtor

// @f4 0x1421d6270
namespace ns_Scaleform_Render_TransformerBase_scalar_deleting_dtor {
struct TransformerBase;

struct TransformerBase
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_Render_TransformerBase_vftable[];
void operator_delete_BGSAIWorldLocation(TransformerBase*, unsigned char);

void* Scaleform_Render_TransformerBase_scalar_deleting_dtor(TransformerBase* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_Render_TransformerBase_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_TransformerBase_scalar_deleting_dtor

// @f4 0x1421d62a0  Scaleform/render/Render_Primitive.h:177
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_MeshProvider_AddRef() {
}

// @f4 0x1421d62b0  Scaleform/render/Render_Primitive.h:241
namespace ns_Scaleform_Render_MeshProvider_RCImpl_AddRef {
namespace Scaleform {

class RefCountVImpl {
public:
    virtual ~RefCountVImpl();
    int RefCount;
    void AddRef();
};

template <class T, int Stat>
class RefCountBase : public RefCountVImpl {
};

namespace Render {

class MeshProvider {
public:
    virtual ~MeshProvider();
    virtual void AddRef() = 0;
};

class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, 2>, public MeshProvider {
public:
    virtual void AddRef();
};

// src: PC_PDB_2019 0x1421d62b0
void MeshProvider_RCImpl::AddRef() {
    RefCountVImpl::AddRef();
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_MeshProvider_RCImpl_AddRef

// @f4 0x1421d62c0  Scaleform/render/Render_ShapeMeshProvider.cpp:192
namespace ns_Scaleform_Render_ShapeMeshProvider_AttachShape {
struct ShapeMeshProvider;
struct MemoryHeap;

struct ShapeMeshProvider
{
    uint8_t pad0[0x58];
    void* pShapeData; // +0x58
    void* m60; // +0x60
    void AttachShape(void* apArg2, void* apArg3);
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void* vf14(void*, int, void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void* Scaleform_RefCountImpl_AddRef(void*, void*, void*);
void* Scaleform_RefCountImpl_Release(void*);
void* Scaleform_Render_MorphShapeData_ctor(void*, void*);
void Scaleform_Render_ShapeMeshProvider_acquireShapeData(void*);
void* Scaleform_Render_ShapeMeshProvider_createMorphData(void*);

void ShapeMeshProvider::AttachShape(void* shape, void* shapeMorph)
{
    if (shape != 0)
    {
        Scaleform_RefCountImpl_AddRef(shape, shape, shapeMorph);
    }
    if (pShapeData != 0)
    {
        Scaleform_RefCountImpl_Release(pShapeData);
    }
    pShapeData = shape;
    void* value9 = shape;
    {
        int tmp;
        if (shapeMorph != 0)
        {
            tmp = 0x47;
            void* result3 = Scaleform_Memory_pGlobalHeap->vf14(this, 0x118, &tmp);
            void* value6;
            if (result3 != 0)
            {
                void* result4 = Scaleform_Render_MorphShapeData_ctor(result3, shapeMorph);
                value6 = result4;
            }
            else
            {
                value6 = 0;
            }
            if (m60 != 0)
            {
                Scaleform_RefCountImpl_Release(m60);
            }
            m60 = value6;
            Scaleform_Render_ShapeMeshProvider_createMorphData(this);
            value9 = value6;
        }
    }
    Scaleform_Render_ShapeMeshProvider_acquireShapeData(this);
}
}   // namespace ns_Scaleform_Render_ShapeMeshProvider_AttachShape

// @f4 0x1421d6370  Scaleform/kernel/sf_array.h:457
namespace ns_Scaleform_ArrayBase_Clear_uchar_AllocatorLH_POD {
void Scaleform_ArrayDataBase_Reserve_uchar_AllocatorLH_POD(void* self, void* arg, uint64_t flags);

struct Container
{
    uint64_t unk00;
    uint64_t count;
    uint64_t unk10;
};

void Scaleform_ArrayBase_Clear_uchar_AllocatorLH_POD(Container* self)
{
    if (self->count > 0 && (self->unk10 & ~(uint64_t)1) > 0)
        Scaleform_ArrayDataBase_Reserve_uchar_AllocatorLH_POD(self, self, 0);
    self->count = 0;
}
}   // namespace ns_Scaleform_ArrayBase_Clear_uchar_AllocatorLH_POD

// @f4 0x1421d63c0  Scaleform/kernel/sf_array.h:457
namespace ns_Scaleform_ArrayBase_Clear_uint {
struct MemoryHeap
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* pointer);
};

struct Object
{
    void* pointer;
    uint64_t unknown008;
    uint64_t unknown010;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayBase_Clear_uint(Object* object)
{
    if (object->unknown008 <= 0ull || (object->unknown010 & ~1ull) <= 0ull)
    {
        object->unknown008 = 0ull;
        return;
    }
    if (object->pointer != NULL)
    {
        Scaleform_Memory_pGlobalHeap->unknown060(object->pointer);
        object->pointer = NULL;
    }
    object->unknown010 = 0ull;
    object->unknown008 = 0ull;
}
}   // namespace ns_Scaleform_ArrayBase_Clear_uint

// @f4 0x1421d6420  Scaleform/kernel/sf_array.h:457
namespace ns_Scaleform_ArrayBase_Clear_ShapeMeshProvider {
struct MemoryHeap
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* pointer);
};

struct Object
{
    void* pointer;
    uint64_t unknown008;
    uint64_t unknown010;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayBase_Clear_ShapeMeshProvider(Object* object)
{
    if (object->unknown008 <= 0ull || (object->unknown010 & ~1ull) <= 0ull)
    {
        object->unknown008 = 0ull;
        return;
    }
    if (object->pointer != NULL)
    {
        Scaleform_Memory_pGlobalHeap->unknown060(object->pointer);
        object->pointer = NULL;
    }
    object->unknown010 = 0ull;
    object->unknown008 = 0ull;
}
}   // namespace ns_Scaleform_ArrayBase_Clear_ShapeMeshProvider

// @f4 0x1421d64a0  Scaleform/kernel/sf_arraystaticbuff.h:43
namespace ns_Scaleform_ArrayStaticBuffPOD_unsigned_short_72_2_Clear {
struct Object;
struct MemoryHeap;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    uint8_t pad10[0x8];
    unsigned char m18; // +0x18
    uint8_t pad19[0x8f];
    void* ma8; // +0xa8
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayStaticBuffPOD_unsigned_short_72_2_Clear(Object* apArg1)
{
    if (apArg1->ma8 != &apArg1->m18)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1->ma8);
        apArg1->ma8 = &apArg1->m18;
        apArg1->m8 = 0;
        return;
    }
    apArg1->ma8 = &apArg1->m18;
    apArg1->m8 = 0;
}
}   // namespace ns_Scaleform_ArrayStaticBuffPOD_unsigned_short_72_2_Clear

// @f4 0x1421d6500  Scaleform/kernel/sf_arraystaticbuff.h:43
namespace ns_Scaleform_ArrayStaticBuffPOD_unsigned_int_16_2_Clear {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct ArrayStaticBuffPOD
{
    void* pHeap;
    uint64_t Size;
    uint64_t Reserved;
    uint32_t Static[16];
    uint32_t* Data;
};

struct MemoryHeap
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* current);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayStaticBuffPOD_unsigned_int_16_2_Clear(ArrayStaticBuffPOD* const object)
{
    uint32_t* current = object->Data;
    uint32_t* head = object->Static;
    if (current != head)
    {
        Scaleform_Memory_pGlobalHeap->unknown060(current);
        object->Data = head;
        object->Size = 0;
    }
    else
    {
        object->Data = head;
        object->Size = 0;
    }
}
}   // namespace ns_Scaleform_ArrayStaticBuffPOD_unsigned_int_16_2_Clear

// @f4 0x1421d6560  Scaleform/kernel/sf_arraystaticbuff.h:43
namespace ns_Scaleform_ArrayStaticBuffPOD_Clear_VertexOutput {
struct Object
{
    uint8_t unknown000[0x8];
    void* unknown008;
    uint8_t unknown010[0x8];
    void* unknown018;
    uint8_t unknown020[0x1f8];
    void* unknown218;
};

struct MemoryHeap
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* current);
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayStaticBuffPOD_Clear_VertexOutput(Object* object)
{
    void* current = object->unknown218;
    void* head = &object->unknown018;
    if (current != head)
    {
        Scaleform_Memory_pGlobalHeap->unknown060(current);
        object->unknown218 = head;
        object->unknown008 = 0;
    }
    else
    {
        object->unknown218 = head;
        object->unknown008 = 0;
    }
}
}   // namespace ns_Scaleform_ArrayStaticBuffPOD_Clear_VertexOutput

// @f4 0x1421d65c0  Scaleform/kernel/sf_arraystaticbuff.h:43
namespace ns_Scaleform_ArrayStaticBuffPOD_Clear_ShapeMeshProvider {
struct Object;
struct MemoryHeap;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    uint8_t pad10[0x8];
    unsigned char m18; // +0x18
    uint8_t pad19[0x2ff];
    void* m318; // +0x318
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayStaticBuffPOD_Clear_ShapeMeshProvider(Object* apArg1)
{
    if (apArg1->m318 != &apArg1->m18)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1->m318);
        apArg1->m318 = &apArg1->m18;
        apArg1->m8 = 0;
        return;
    }
    apArg1->m318 = &apArg1->m18;
    apArg1->m8 = 0;
}
}   // namespace ns_Scaleform_ArrayStaticBuffPOD_Clear_ShapeMeshProvider

// @f4 0x1421d6620  Scaleform/render/render_shapedatafloat.h:70
namespace ns_Scaleform_Render_ShapeDataFloatTempl_Clear {
namespace Scaleform {

template<class T, int N> struct AllocatorLH {};
template<class T, int N> struct AllocatorLH_POD {};
struct ArrayDefaultPolicy { uint64_t Capacity; };

template<class T, class A, class P>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, uint64_t newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, uint64_t newSize);
    T* Data;
    uint64_t Size;
    P Policy;
};

template<class T, int N, class P>
struct ArrayLH : ArrayDataBase<T, AllocatorLH<T, N>, P>
{
    void Clear() { this->ResizeNoConstruct(this, 0); }
};

template<class T, int N, class P>
struct ArrayLH_POD : ArrayDataBase<T, AllocatorLH_POD<T, N>, P>
{
    void Clear()
    {
        if (0 < this->Size && 0 < (this->Policy.Capacity >> 1))
            this->Reserve(this, 0);
        this->Size = 0;
    }
};

namespace Render {

struct FillStyleType { uint64_t Type; void* pFill; };
struct StrokeStyleType { uint64_t a; uint64_t b; };

class ShapeDataInterface
{
public:
    virtual void v00();
    virtual void v01();
    uint64_t RefCount;
};

template <class Container>
class ShapeDataFloatTempl : public ShapeDataInterface
{
public:
    void Clear();

    uint32_t Status;                        // 0x10
    ArrayLH<FillStyleType, 2, ArrayDefaultPolicy> Fills;     // 0x18
    ArrayLH<StrokeStyleType, 2, ArrayDefaultPolicy> Strokes; // 0x30
    Container* Data;                        // 0x48
    uint32_t StartingPos;                   // 0x50
    float StartX;                           // 0x54
    float StartY;                           // 0x58
    float LastX;                            // 0x5c
    float LastY;                            // 0x60
};

// src: PC_PDB_2019 0x1421d6620
template<>
void ShapeDataFloatTempl<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> >::Clear()
{
    Status = 0;
    Fills.Clear();
    Strokes.Clear();
    Data->Clear();
    StartX = 0;
    StartY = 0;
    LastX = 0;
    LastY = 0;
}

}}
}   // namespace ns_Scaleform_Render_ShapeDataFloatTempl_Clear

// @f4 0x1421d66a0  Scaleform/render/render_tessgen.h:67
namespace ns_Scaleform_Render_MeshGenerator_Clear {
struct MeshGenerator;
struct Tessellator;
struct Stroker;
struct StrokeSorter;
struct Hairliner;
struct StrokerAA;

struct MeshGenerator
{
    uint8_t pad0[0x28];
    unsigned char m28; // +0x28
    uint8_t pad29[0x27];
    unsigned char m50; // +0x50
    uint8_t pad51[0x27];
    unsigned char m78; // +0x78
    uint8_t pad79[0x27];
    unsigned char ma0; // +0xa0
    uint8_t pada1[0x567];
    unsigned char m608; // +0x608
    uint8_t pad609[0x57];
    unsigned char m660; // +0x660
    uint8_t pad661[0xcf];
    unsigned char m730; // +0x730
    uint8_t pad731[0x29f];
    unsigned char m9d0; // +0x9d0
    void Clear();
};

struct Tessellator
{
    virtual void vf0();
    virtual void vf1();
};

struct Stroker
{
    virtual void vf0();
    virtual void vf1();
};

struct StrokeSorter
{
    virtual void vf0();
    virtual void vf1();
};

struct Hairliner
{
    virtual void vf0();
    virtual void Clear();
};

struct StrokerAA
{
    virtual void vf0();
    virtual void Clear();
};

void Scaleform_Render_LinearHeap_ClearAndRelease(void*);

void MeshGenerator::Clear()
{
    Tessellator* sub = (Tessellator*)&ma0;
    sub->vf1();
    Stroker* sub2 = (Stroker*)&m608;
    sub2->vf1();
    StrokeSorter* sub3 = (StrokeSorter*)&m660;
    sub3->vf1();
    Hairliner* sub4 = (Hairliner*)&m730;
    sub4->Clear();
    StrokerAA* sub5 = (StrokerAA*)&m9d0;
    sub5->Clear();
    Scaleform_Render_LinearHeap_ClearAndRelease(this);
    Scaleform_Render_LinearHeap_ClearAndRelease(&m28);
    Scaleform_Render_LinearHeap_ClearAndRelease(&m50);
    Scaleform_Render_LinearHeap_ClearAndRelease(&m78);
}
}   // namespace ns_Scaleform_Render_MeshGenerator_Clear

// @f4 0x1421d6720  Scaleform/render/render_containers.h:1346
namespace ns_Scaleform_Render_BitSet_Clr {
struct LocalBitSet;

struct BitSet {
    uint32_t size;
    uint32_t* bits;
    void Clr(uint32_t index);
};
void Scaleform_Render_BitSet_resize(LocalBitSet*,uint32_t);

void BitSet::Clr(uint32_t bit)
{
    if (bit >= size)
        Scaleform_Render_BitSet_resize((LocalBitSet*)this, bit + 1);

    uint32_t* word = &bits[bit >> 5];
    *word &= ~(1u << (bit & 0x1f));
}
}   // namespace ns_Scaleform_Render_BitSet_Clr

// @f4 0x1421d68f0  Scaleform/render/render_math2d.h:456
namespace ns_Scaleform_Render_Math2D_CubicCurveExtremum {
// src: PC_PDB_2019 0x1421d68f0 (function name)
// src: PDB 1.10.155 (parameter names)
namespace Scaleform
{
    namespace Render
    {
        namespace Math2D
        {
            // The parameters (in 0 .. 1 or beyond) where the cubic curve with coordinates x1 .. x4 has its extremes along
            // that axis: the roots of its derivative. Each of t1 and t2 is -1 when there is no such root; when the curve
            // is almost quadratic, only t1 is set.
            void CubicCurveExtremum(float x1, float x2, float x3, float x4, float* t1, float* t2)
            {
                float cubic = x4 - 3 * x3 + 3 * x2 - x1;
                float square = x3 - 2 * x2 + x1;
                float linear = x2 - x1;
                float discriminant;
                float tolerance = 0.001f;
                *t1 = -1;
                *t2 = -1;

                if (fabsf(cubic) > tolerance)
                {
                    discriminant = square * square - cubic * linear;
                    if (discriminant > 0)
                    {
                        // two roots: a loop or an S
                        discriminant = sqrtf(discriminant);
                        *t1 = -(square - discriminant) / cubic;
                        *t2 = -(square + discriminant) / cubic;
                    }
                    else if (discriminant == 0)
                    {
                        *t1 = -square / cubic;
                    }
                }
                else
                {
                    if (fabsf(square) > tolerance)
                    {
                        *t1 = -linear / (2 * square);
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_Math2D_CubicCurveExtremum

// @f4 0x1421d6a20  Scaleform/render/render_shapedatafloat.h:156
namespace ns_Scaleform_Render_ShapeDataFloatTempl_CubicTo {
struct ArrayData
{
    uint8_t* data; // +0x0
    uint64_t size; // +0x8
    uint64_t capacity; // +0x10
};

struct Encoder
{
    ArrayData* data; // +0x0
};

struct ShapeData
{
    uint8_t pad0[0x10];
    uint32_t status; // +0x10
    uint8_t pad14[0x34];
    ArrayData* Data; // +0x48
    uint32_t StartingPos; // +0x50
    float StartX; // +0x54
    float StartY; // +0x58
    float LastX; // +0x5c
    float LastY; // +0x60
};

extern "C" void Scaleform_ArrayDataBase_Reserve_uchar_AllocatorLH_POD(ArrayData*, ArrayData*, uint64_t);
extern "C" void Scaleform_Render_PathDataEncoder_WriteFloat_ArrayLH_POD(Encoder*, float);

void Scaleform_Render_ShapeDataFloatTempl_CubicTo(ShapeData* shape, float cx1, float cy1, float cx2, float cy2, float ax, float ay)
{
    ArrayData* data = shape->Data;
    ArrayData* __restrict rdata = data;
    Encoder encoder;
    (&encoder.data)[0] = rdata;
    uint64_t oldSize = rdata->size;
    uint64_t newSize = oldSize + 1;
    if (newSize < oldSize)
    {
        uint64_t cap = rdata->capacity >> 1;
        if (newSize >= cap)
        {
            goto reserveDone;
        }
        Scaleform_ArrayDataBase_Reserve_uchar_AllocatorLH_POD(rdata, rdata, newSize);
    }
    else
    {
        if (newSize <= rdata->capacity)
        {
            goto reserveDone;
        }
        uint64_t grown = newSize >> 2;
        grown += newSize;
        Scaleform_ArrayDataBase_Reserve_uchar_AllocatorLH_POD(rdata, rdata, grown);
    }
reserveDone:
    (&data->size)[0] = newSize;
    data->data[newSize - 1] = 5;
    Scaleform_Render_PathDataEncoder_WriteFloat_ArrayLH_POD(&encoder, cx1);
    Scaleform_Render_PathDataEncoder_WriteFloat_ArrayLH_POD(&encoder, cy1);
    Scaleform_Render_PathDataEncoder_WriteFloat_ArrayLH_POD(&encoder, cx2);
    Scaleform_Render_PathDataEncoder_WriteFloat_ArrayLH_POD(&encoder, cy2);
    Scaleform_Render_PathDataEncoder_WriteFloat_ArrayLH_POD(&encoder, ax);
    Scaleform_Render_PathDataEncoder_WriteFloat_ArrayLH_POD(&encoder, ay);
    shape->LastX = ax;
    shape->LastY = ay;
    shape->status = 4;
}
}   // namespace ns_Scaleform_Render_ShapeDataFloatTempl_CubicTo

// @f4 0x1421d6b50  Scaleform/kernel/sf_allocator.h:359
namespace ns_Scaleform_ConstructorMov_Scaleform_Render_StrokeStyleType_Destruct {
// StrokeStyleType and the pointer template live in Scaleform/Render/Render_ShapeMeshProvider.h.

namespace Scaleform
{

// Releases the object it is given (Scaleform::RefCountVImpl::Release).
extern "C" void Scaleform_RefCountImpl_Release(void* self);

namespace Render
{

class ComplexFill;
class DashArray;

// Reference-counted pointer; drops its reference when destroyed.
template<class T>
class Ptr
{
    T* pObject;

public:
    Ptr() : pObject(0) { }

    ~Ptr()
    {
        if (pObject)
            Scaleform_RefCountImpl_Release(pObject);
    }
};

// Style of a stroked path.
struct StrokeStyleType
{
    float             Width;    // 0x00
    float             Units;    // 0x04
    unsigned int      Flags;    // 0x08
    float             Miter;    // 0x0C
    unsigned long     Color;    // 0x10
    Ptr<ComplexFill>  pFill;    // 0x18
    Ptr<DashArray>    pDashes;  // 0x20
};

} // namespace Render

// Builds and destroys array elements by moving raw memory.
template<class T>
class ConstructorMov
{
public:
    static void Destruct(T* p);
};

} // namespace Scaleform

// src: PC_PDB_2019 0x1421d6b50
template<>
void Scaleform::ConstructorMov<Scaleform::Render::StrokeStyleType>::Destruct(
    Scaleform::Render::StrokeStyleType* p)
{
    p->~StrokeStyleType();
}
}   // namespace ns_Scaleform_ConstructorMov_Scaleform_Render_StrokeStyleType_Destruct

// @f4 0x1421d6ba0  Scaleform/render/render_shapedatafloat.h:177
namespace ns_Scaleform_Render_ShapeDataFloatTempl_EndPath_ArrayLH_POD {
struct Object {
    uint8_t* data;
    uint64_t count;
    uint64_t capacity;
};

struct Owner {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    Object* buffer;
};
void Scaleform_ArrayDataBase_Reserve_uchar_AllocatorLH_POD(void*,void*,uint64_t);

void Scaleform_Render_ShapeDataFloatTempl_EndPath_ArrayLH_POD(Owner* owner)
{
    uint64_t newCount = owner->buffer->count;
    ++newCount;
    Object* buffer = owner->buffer;
    if (newCount < buffer->count) {
        if (newCount < (buffer->capacity >> 1))
            Scaleform_ArrayDataBase_Reserve_uchar_AllocatorLH_POD(buffer, buffer, newCount);
    } else {
        if (newCount > buffer->capacity)
            Scaleform_ArrayDataBase_Reserve_uchar_AllocatorLH_POD(buffer, buffer, newCount + (newCount >> 2));
    }
    buffer->count = newCount;
    buffer->data[newCount - 1] = 6;
    owner->unk10 = 5;
}
}   // namespace ns_Scaleform_Render_ShapeDataFloatTempl_EndPath_ArrayLH_POD

// @f4 0x1421d6c20  Scaleform/render/render_shapedatafloat.h:185
namespace ns_Scaleform_Render_ShapeDataFloatTempl_EndShape_ArrayLH_POD {
extern "C" void Scaleform_Render_ShapeDataFloatTempl_EndPath_ArrayLH_POD(void* self);
extern "C" void Scaleform_ArrayDataBase_Reserve_uchar_AllocatorLH_POD(void* array, void* oldData, unsigned __int64 capacity);

struct Array
{
    char* m_data;
    unsigned __int64 m_size;
    unsigned __int64 m_capacity;
};

struct Shape
{
    char m_pad10[0x10];
    unsigned int m_state;
    char m_pad48[0x34];
    Array* m_array;
};

// src: PC_PDB_2019 0x1421d6c20
void Scaleform_Render_ShapeDataFloatTempl_EndShape_ArrayLH_POD(Shape* self)
{
    unsigned int state = self->m_state;
    if (state == 6 || state == 0)
        return;
    if (state != 5)
        Scaleform_Render_ShapeDataFloatTempl_EndPath_ArrayLH_POD(self);

    unsigned __int64 size = self->m_array->m_size;
    ++size;
    Array* array = self->m_array;
    if (size < *(unsigned __int64*)((char*)array + 8))
    {
        unsigned __int64 half = array->m_capacity >> 1;
        if (size < half)
            Scaleform_ArrayDataBase_Reserve_uchar_AllocatorLH_POD(array, array, size);
    }
    else
    {
        if (size > array->m_capacity)
        {
            unsigned __int64 capacity = size + (size >> 2);
            Scaleform_ArrayDataBase_Reserve_uchar_AllocatorLH_POD(array, array, capacity);
        }
    }
    char* data = array->m_data;
    array->m_size = size;
    data[size - 1] = 7;
    self->m_state = 6;
}
}   // namespace ns_Scaleform_Render_ShapeDataFloatTempl_EndShape_ArrayLH_POD

// @f4 0x1421d6cb0  Scaleform/render/Render_Primitive.h:192
namespace ns_Scaleform_Render_MeshProvider_GetBounds {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object* Scaleform_Render_MeshProvider_GetBounds(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    apArg2->m8 = 0;
    return apArg2;
}
}   // namespace ns_Scaleform_Render_MeshProvider_GetBounds

// @f4 0x1421d6fa0  Scaleform/render/Render_Primitive.h:197
namespace ns_Scaleform_Render_MeshProvider_GetCorrectBounds {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object* Scaleform_Render_MeshProvider_GetCorrectBounds(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    apArg2->m8 = 0;
    return apArg2;
}
}   // namespace ns_Scaleform_Render_MeshProvider_GetCorrectBounds

// @f4 0x1421d73d0  Scaleform/render/Render_Primitive.h:216
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_Render_MeshProvider_GetFillCount();
};

int BGSActionData::Scaleform_Render_MeshProvider_GetFillCount() {
    return 0;
}

// @f4 0x1421d73e0  Scaleform/render/Render_ShapeMeshProvider.cpp:1659
namespace ns_Scaleform_Render_ShapeMeshProvider_GetFillCount {
struct MeshKeyManager {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t RefCount;
    uint32_t unk0c;
    uint32_t value;
};

struct ShapeMeshProvider {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    MeshKeyManager* entries;
};

uint32_t Scaleform_Render_ShapeMeshProvider_GetFillCount(ShapeMeshProvider* container, uint32_t drawLayer)
{
    return container->entries[drawLayer].RefCount;
}
}   // namespace ns_Scaleform_Render_ShapeMeshProvider_GetFillCount

// @f4 0x1421d73f0  Scaleform/render/Render_Primitive.h:220
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_MeshProvider_GetFillData() {
}

// @f4 0x1421d7400  Scaleform/render/Render_ShapeMeshProvider.cpp:1668
namespace ns_Scaleform_Render_ShapeMeshProvider_GetFillData {
namespace Scaleform {
namespace Render {
class GradientData;
class Image;
struct VertexFormat;
extern "C" const VertexFormat Scaleform_Render_VertexXY16iCF32_Format;
extern "C" const VertexFormat Scaleform_Render_Image9GridVertex_Format;

struct ImageFillMode {
    unsigned char Mode;
    ImageFillMode(const ImageFillMode& mode) : Mode(mode.Mode) {}
};
enum FillType { Fill_Mask = 1, Fill_VColor = 3 };
enum PrimitiveFillType { PrimFill_UVTexture = 11 };
enum MeshGenFlags { MeshGen_Mask = 2, MeshGen_Scale9 = 8 };

class FillData {
    FillType Type;
    union {
        unsigned Color;
        Image* pImage;
        GradientData* pGradient;
    };

public:
    PrimitiveFillType PrimFill;
    ImageFillMode FillMode;
    const VertexFormat* pFormat;

    explicit FillData(FillType type);
    explicit FillData(GradientData* gradient);
    FillData(Image* image, ImageFillMode mode);

    FillData& operator=(const FillData& fill)
    {
        Type = fill.Type;
        Color = fill.Color;
        pImage = fill.pImage;
        pGradient = fill.pGradient;
        PrimFill = fill.PrimFill;
        FillMode = fill.FillMode;
        pFormat = fill.pFormat;
        return *this;
    }
};

enum ImageFormat : int;
template <class T> class Rect;
template <class T> class Size;
class ImageData;
class Palette;

class ImageBase {
public:
    virtual ~ImageBase();
    enum ImageType : int;
    typedef void (*CopyScanline)(unsigned char*, const unsigned char*, size_t, Palette*, void*);

    virtual void AddRef();
    virtual void Release();
    virtual ImageType GetImageType() const;
    virtual ImageFormat GetFormat() const;
    virtual Size<unsigned long> GetSize() const;
    virtual Rect<unsigned long> GetRect() const;
    virtual unsigned GetMipmapCount() const;
    virtual bool Decode(ImageData* data, CopyScanline copyScanline, void* argument) const;
    virtual Image* GetAsImage();
};

struct ComplexFill {
    char RefCountState[0x10];
    ImageBase* pImage;
    GradientData* pGradient;
    float ImageMatrix[2][4];
    ImageFillMode FillMode;
};

class RefCountVImpl {
    unsigned RefCount;
public:
    virtual ~RefCountVImpl();
};

class MeshProvider {
    char ProviderState[0x10];

public:
    virtual ~MeshProvider();
    virtual void AddRef();
    virtual void Release();
    virtual void GetData();
    virtual void OnEvict();
    virtual void GetIdentityBounds();
    virtual void GetBounds();
    virtual void GetCorrectBounds();
    virtual bool HitTestShape();
    virtual unsigned GetLayerCount() const;
    virtual unsigned GetFillCount(unsigned layer, unsigned flags) const;
    virtual void GetFillData(FillData* data, unsigned layer, unsigned fill, unsigned flags);
};

class ShapeMeshProvider : public RefCountVImpl, public MeshProvider {
    struct DrawLayer {
        unsigned StartPos;
        unsigned FillToStyleTable;
        unsigned FillCount;
        unsigned StrokeStyle;
        unsigned Image9GridType;
    };

    ComplexFill* getComplexFill(unsigned layer, unsigned fill, unsigned* style) const;
    DrawLayer* DrawLayers;

public:
    virtual void GetFillData(FillData* data, unsigned layer, unsigned fill, unsigned flags);
};

// src: PC_PDB_2019 0x1421d7400
void ShapeMeshProvider::GetFillData(FillData* pdata, unsigned drawLayer, unsigned fillIndex, unsigned meshGenFlags)
{
    if (meshGenFlags & MeshGen_Mask) {
        *pdata = FillData(Fill_Mask);
        pdata->pFormat = &Scaleform_Render_VertexXY16iCF32_Format;
    } else {
        ComplexFill* complex = getComplexFill(drawLayer, fillIndex, nullptr);
        if (complex) {
            if (complex->pGradient) {
                *pdata = FillData(complex->pGradient);
            } else {
                ImageBase* image = complex->pImage;
                *pdata = FillData(image->GetAsImage(), complex->FillMode);
                if (DrawLayers[drawLayer].Image9GridType && (meshGenFlags & MeshGen_Scale9)) {
                    pdata->PrimFill = PrimFill_UVTexture;
                    pdata->pFormat = &Scaleform_Render_Image9GridVertex_Format;
                }
            }
        } else {
            *pdata = FillData(Fill_VColor);
        }
    }
}
}
}
}   // namespace ns_Scaleform_Render_ShapeMeshProvider_GetFillData

// @f4 0x1421d7570  Scaleform/render/Render_Primitive.h:225
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_MeshProvider_GetFillMatrix() {
}

// @f4 0x1421d7920  Scaleform/render/render_shapedatafloat.h:202
namespace ns_Scaleform_Render_ShapeDataFloatTempl_GetFillStyle_ArrayLH_POD {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

void Scaleform_RefCountImpl_AddRef(void* object);
void Scaleform_RefCountImpl_Release(void* object);

struct FillStyleType
{
    uint32_t unknown000;
    uint8_t unknown004[4];
    void* unknown008;
};

struct ShapeData
{
    uint8_t unknown000[0x18];
    FillStyleType* fills;
};

void Scaleform_Render_ShapeDataFloatTempl_GetFillStyle_ArrayLH_POD(const ShapeData* object, uint32_t idx, FillStyleType* p)
{
    FillStyleType* source = &object->fills[idx - 1];
    p->unknown000 = source->unknown000;
    if (source->unknown008)
        Scaleform_RefCountImpl_AddRef(source->unknown008);
    if (p->unknown008)
        Scaleform_RefCountImpl_Release(p->unknown008);
    p->unknown008 = source->unknown008;
}
}   // namespace ns_Scaleform_Render_ShapeDataFloatTempl_GetFillStyle_ArrayLH_POD

// @f4 0x1421d7970  Scaleform/render/Render_ShapeMeshProvider.cpp:50
namespace ns_Scaleform_Render_MorphInterpolator_GetFillStyle {
struct ShapeDataInterface
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20(uint32_t arg, void* out) = 0;
};

struct MorphShapeData
{
    uint64_t unk00;
    uint64_t unk08;
    ShapeDataInterface* unk10;
};

struct MorphInterpolator
{
    uint64_t unk00;
    uint64_t unk08;
    ShapeDataInterface* unk10;
    MorphShapeData* unk18;
    float unk20;
};

struct FillStyleType
{
    uint32_t unk00;
    uint64_t unk08;
};

struct WorkState
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    void* unk10;
};

struct QueryValue
{
    uint32_t unk00;
};

struct InputValue
{
    uint32_t unk00;
};

extern uint32_t* Scaleform_Render_Color_Blend(uint32_t* out, uint32_t* in, uint32_t* state, float value);
extern void Scaleform_RefCountImpl_Release(void* ptr);

void Scaleform_Render_MorphInterpolator_GetFillStyle(MorphInterpolator* context, uint32_t idx, FillStyleType* f1)
{
    context->unk10->unk20(idx, f1);

    if (context->unk18 != 0 && context->unk20 != 0.0f)
    {
        WorkState state;
        state.unk10 = 0;

        context->unk18->unk10->unk20(idx, &state.unk08);

        if (f1->unk08 == 0)
        {
            QueryValue queriedValue;
            queriedValue.unk00 = state.unk08;
            InputValue inputValue;
            inputValue.unk00 = f1->unk00;
            f1->unk00 = *Scaleform_Render_Color_Blend(reinterpret_cast<uint32_t*>(&state), reinterpret_cast<uint32_t*>(&inputValue), reinterpret_cast<uint32_t*>(&queriedValue), context->unk20);
        }

        if (state.unk10 != 0)
            Scaleform_RefCountImpl_Release(state.unk10);
    }
}
}   // namespace ns_Scaleform_Render_MorphInterpolator_GetFillStyle

// @f4 0x1421d7a20  Scaleform/render/Render_ShapeMeshProvider.cpp:723
namespace ns_Scaleform_Render_ShapeMeshProvider_GetFillStyle {
struct FillStyleType;

struct ResultState {
    ResultState() : cleanup(0) {}
    uint32_t value;
    uint32_t unk04;
    void* cleanup;
};

struct ShapeDataInterface {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void query(int index, ResultState* state);
};

struct MorphShapeData {
    uint64_t unk00;
    uint64_t unk08;
    ShapeDataInterface* inner;
};

struct PrimaryObject {
    virtual void unk00();
    virtual void IsEmpty();
    virtual void GetFillStyleCount();
    virtual void GetStrokeStyleCount();
    virtual void apply(int index, FillStyleType* target, float value);
};

struct FillStyleType {
    uint32_t value;
    uint32_t unk04;
    uint64_t field08;
};

struct ShapeMeshProvider {
    uint8_t unk00[0x58];
    PrimaryObject* primary;
    MorphShapeData* middle;
    void GetFillStyle(unsigned int index, FillStyleType* target, float value);
};

extern uint32_t* Scaleform_Render_Color_Blend(uint32_t* out, uint32_t* in, uint32_t* state, float value);
extern void Scaleform_RefCountImpl_Release(void* ptr);

void ShapeMeshProvider::GetFillStyle(unsigned int idx, FillStyleType* f1, float morphRatio)
{
    primary->apply(idx, f1, morphRatio);

    if (middle != 0 && morphRatio != 0.0f) {
        ResultState f2;
        middle->inner->query(idx, &f2);

        if (f1->field08 == 0) {
            uint32_t stateValue = f2.value;
            uint32_t in = f1->value;
            uint32_t out;
            f1->value = *Scaleform_Render_Color_Blend(&out, &in, &stateValue, morphRatio);
        }

        if (f2.cleanup != 0)
            Scaleform_RefCountImpl_Release(f2.cleanup);
    }
}
}   // namespace ns_Scaleform_Render_ShapeMeshProvider_GetFillStyle

// @f4 0x1421d7ad0  Scaleform/render/render_shapedatafloat.h:200
namespace ns_Scaleform_Render_ShapeDataFloatTempl_GetFillStyleCount_ArrayLH_POD {
struct Obj
{
    char pad[32];
    int f;
    int Scaleform_Render_ShapeDataFloatTempl_GetFillStyleCount_ArrayLH_POD();
};

int Obj::Scaleform_Render_ShapeDataFloatTempl_GetFillStyleCount_ArrayLH_POD()
{
    return f;
}
}   // namespace ns_Scaleform_Render_ShapeDataFloatTempl_GetFillStyleCount_ArrayLH_POD

// @f4 0x1421d7ae0  Scaleform/render/Render_ShapeMeshProvider.cpp:38
namespace ns_Scaleform_Render_MorphInterpolator_GetFillStyleCount {
struct MorphInterpolator;
struct ShapeDataInterface;

struct MorphInterpolator
{
    uint8_t pad0[0x10];
    ShapeDataInterface* pShapeData; // +0x10
};

struct ShapeDataInterface
{
    virtual void vf0();
    virtual void IsEmpty();
    virtual void GetFillStyleCount();
};


void Scaleform_Render_MorphInterpolator_GetFillStyleCount(MorphInterpolator* apArg1)
{
    apArg1->pShapeData->GetFillStyleCount();
}
}   // namespace ns_Scaleform_Render_MorphInterpolator_GetFillStyleCount

// @f4 0x1421d7af0  Scaleform/render/Render_ShapeMeshProvider.h:145
namespace ns_Scaleform_Render_ShapeMeshProvider_GetFillStyleCount {
struct ShapeMeshProvider;
struct ShapeDataInterface;

struct ShapeMeshProvider
{
    uint8_t pad0[0x58];
    ShapeDataInterface* m58; // +0x58
    void GetFillStyleCount();
};

struct ShapeDataInterface
{
    virtual void vf0();
    virtual void IsEmpty();
    virtual void GetFillStyleCount();
};


void ShapeMeshProvider::GetFillStyleCount()
{
    m58->GetFillStyleCount();
}
}   // namespace ns_Scaleform_Render_ShapeMeshProvider_GetFillStyleCount

// @f4 0x1421d7b00  Scaleform/render/Render_Primitive.h:189
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t Scaleform_Render_Matrix2x4_float_Identity[];

uint64_t Scaleform_Render_MeshProvider_GetIdentityBounds(int64_t *argument1,uint64_t argument2)
{
  ((Callback3V)(*(uint64_t *)(*argument1 + 0x30)))((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(Scaleform_Render_Matrix2x4_float_Identity));
  return argument2;
}

// @f4 0x1421d7b20  Scaleform/render/Render_ShapeMeshProvider.h:123
namespace ns_Scaleform_Render_ShapeMeshProvider_GetIdentityBounds {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x60];
    int m60; // +0x60
    int m64; // +0x64
    int m68; // +0x68
    int m6c; // +0x6c
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
};


Object2* Scaleform_Render_ShapeMeshProvider_GetIdentityBounds(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m60;
    apArg2->m4 = apArg1->m64;
    apArg2->m8 = apArg1->m68;
    apArg2->mc = apArg1->m6c;
    return apArg2;
}
}   // namespace ns_Scaleform_Render_ShapeMeshProvider_GetIdentityBounds

// @f4 0x1421d7b40  Scaleform/render/Render_Scale9Grid.h:121
namespace ns_Scaleform_Render_Scale9GridTess_GetIndexCount {
namespace Scaleform
{
namespace Render
{

struct ArrayStaticBuffPOD
{
    void *Data;
    unsigned int Size;
    unsigned int Capacity;
};

struct Scale9GridTess // src: PDB 1.10.155
{
    char Vertices[0x180];
    unsigned int VerCount;
    unsigned int Reserved;
    ArrayStaticBuffPOD Indices;

    unsigned int GetIndexCount() const; // src: PC_PDB_2019 0x1421d7b40
};

unsigned int Scale9GridTess::GetIndexCount() const // src: PC_PDB_2019 0x1421d7b40
{
    return Indices.Size;
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_Scale9GridTess_GetIndexCount

// @f4 0x1421d7b50  Scaleform/render/Render_Scale9Grid.h:122
namespace ns_Scaleform_Render_Scale9GridTess_GetIndices {
struct Scale9GridTess;

struct Scale9GridTess
{
    uint8_t pad0[0x230];
    void* m230; // +0x230
    void* GetIndices();
};


void* Scale9GridTess::GetIndices()
{
    return m230;
}
}   // namespace ns_Scaleform_Render_Scale9GridTess_GetIndices

// @f4 0x1421d7b60  Scaleform/render/Render_Matrix2x4.h:520
namespace ns_Scaleform_Render_Matrix2x4_float_GetInverse {
void Scaleform_Render_Matrix2x4_float_SetInverse(void* self, void* arg);

struct Transform {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

Transform* Scaleform_Render_Matrix2x4_float_GetInverse(void* arg, Transform* self)
{
    self->unk00 = 0x3f800000;
    self->unk08 = 0;
    self->unk10 = 0;
    self->unk1c = 0;
    *(uint64_t*)&self->unk14 = 0x3f800000;
    Scaleform_Render_Matrix2x4_float_SetInverse(self, arg);
    return self;
}
}   // namespace ns_Scaleform_Render_Matrix2x4_float_GetInverse

// @f4 0x1421d7bb0  Scaleform/render/Render_Primitive.h:207
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int Scaleform_Render_MeshProvider_GetLayerCount()
{
    return 1;
}

// @f4 0x1421d7bc0  Scaleform/render/Render_ShapeMeshProvider.h:137
namespace ns_Scaleform_Render_ShapeMeshProvider_GetLayerCount {
struct ShapeMeshProvider
{
    char pad[32];
    int f;
};

int Scaleform_Render_ShapeMeshProvider_GetLayerCount(ShapeMeshProvider* p)
{
    return p->f;
}
}   // namespace ns_Scaleform_Render_ShapeMeshProvider_GetLayerCount

// @f4 0x1421d7bd0  Scaleform/render/Render_ShapeMeshProvider.h:151
struct Table {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t* rows;
};

uint32_t Scaleform_Render_ShapeMeshProvider_GetLayerStartPos(Table* table, uint32_t index)
{
    uint64_t scaled = (uint64_t)index * 5;
    return table->rows[scaled];
}

// @f4 0x1421d7be0  Scaleform/render/Render_ShapeMeshProvider.h:150
namespace ns_Scaleform_Render_ShapeMeshProvider_GetLayerStroke {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform
{
namespace Render
{
class ShapeMeshProvider
{
public:
    unsigned int GetLayerStroke(unsigned int layer) const;

    unsigned char unknown000[0x28];
    unsigned int* strokes;
};
}
}

unsigned int Scaleform::Render::ShapeMeshProvider::GetLayerStroke(unsigned int drawLayer) const
{
    uint64_t index = (uint64_t)drawLayer * 5;
    return strokes[index + 3];
}
}   // namespace ns_Scaleform_Render_ShapeMeshProvider_GetLayerStroke

// @f4 0x1421d7bf0  Scaleform/render/render_containers.h:129
namespace ns_Scaleform_Render_LinearHeap_GetMemoryHeap {
struct LinearHeap
{
    void* pHeap;
    void* Scaleform_Render_LinearHeap_GetMemoryHeap();
};

void* LinearHeap::Scaleform_Render_LinearHeap_GetMemoryHeap()
{
    return pHeap;
}
}   // namespace ns_Scaleform_Render_LinearHeap_GetMemoryHeap

// @f4 0x1421d7c00  Scaleform/render/Renderer2DImpl.h:86
struct Renderer2DImpl
{
    char pad[88];
    char f;
    void* GetMeshGen();
};

void* Renderer2DImpl::GetMeshGen()
{
    return &f;
}

// @f4 0x1421d7c10  Scaleform/render/Render_Primitive.h:288
namespace ns_Scaleform_Render_MeshBase_GetMorphRatio {
struct MeshBase;

struct MeshBase
{
    uint8_t pad0[0x90];
    float m90; // +0x90
    float GetMorphRatio();
};


float MeshBase::GetMorphRatio()
{
    return m90;
}
}   // namespace ns_Scaleform_Render_MeshBase_GetMorphRatio

// @f4 0x1421d7c20  Scaleform/render/render_tessdefs.h:142
uint64_t Scaleform_Render_VertexPath_GetNumVertices(Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object *object)
{
    return object->unk10;
}

// @f4 0x1421d7c30  Scaleform/render/Render_Stroker.h:385
namespace ns_Scaleform_Render_StrokeSorter_GetPathCount {
// src: PC_PDB_2019 0x1421d7c30

namespace Scaleform
{
    namespace Render
    {
        // The header of a paged array: the page table, the element count and the capacity.
        struct PagedArray
        {
            void** m_pPageTable;
            unsigned int Size;
            unsigned int Capacity;
        };

        // The stroke sorter's path arrays; only the output path count is read here.
        class StrokeSorter
        {
        public:
            unsigned int GetPathCount() const;

        private:
            uint8_t m_reserved[0xa0];
            PagedArray OutPaths;
        };

        // src: PC_PDB_2019 0x1421d7c30
        unsigned int StrokeSorter::GetPathCount() const
        {
            return OutPaths.Size;
        }
    }
}
}   // namespace ns_Scaleform_Render_StrokeSorter_GetPathCount

// @f4 0x1421d7c40  Scaleform/kernel/SF_RefCount.h:530
namespace ns_Scaleform_Ptr_Scaleform_Render_ComplexFill_GetPtr {
struct Obj
{
    void* f;
    void* Scaleform_Ptr_Scaleform_Render_ComplexFill_GetPtr();
};

void* Obj::Scaleform_Ptr_Scaleform_Render_ComplexFill_GetPtr()
{
    return f;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_ComplexFill_GetPtr

// @f4 0x1421d7c50  Scaleform/kernel/SF_RefCount.h:530
namespace ns_Scaleform_Ptr_Scaleform_Render_DashArray_GetPtr {
struct Obj
{
    void* f;
    void* Scaleform_Ptr_Scaleform_Render_DashArray_GetPtr();
};

void* Obj::Scaleform_Ptr_Scaleform_Render_DashArray_GetPtr()
{
    return f;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_DashArray_GetPtr

// @f4 0x1421d7c60  Scaleform/kernel/SF_RefCount.h:530
namespace ns_Scaleform_Ptr_Scaleform_Render_MorphShapeData_GetPtr {
struct Obj
{
    void* f;
    void* Scaleform_Ptr_Scaleform_Render_MorphShapeData_GetPtr();
};

void* Obj::Scaleform_Ptr_Scaleform_Render_MorphShapeData_GetPtr()
{
    return f;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_MorphShapeData_GetPtr

// @f4 0x1421d7c70  Scaleform/kernel/SF_RefCount.h:530
namespace ns_Scaleform_Ptr_Scaleform_Render_GradientData_GetPtr {
struct Obj
{
    void* f;
    void* Scaleform_Ptr_Scaleform_Render_GradientData_GetPtr();
};

void* Obj::Scaleform_Ptr_Scaleform_Render_GradientData_GetPtr()
{
    return f;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_GradientData_GetPtr

// @f4 0x1421d7c80  Scaleform/kernel/SF_RefCount.h:530
namespace ns_Scaleform_Ptr_Scaleform_Render_Image_GetPtr {
struct Obj
{
    void* f;
    void* Scaleform_Ptr_Scaleform_Render_Image_GetPtr();
};

void* Obj::Scaleform_Ptr_Scaleform_Render_Image_GetPtr()
{
    return f;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Image_GetPtr

// @f4 0x1421d7c90  Scaleform/render/Render_Primitive.h:286
namespace ns_Scaleform_Render_MeshBase_GetRenderer {
struct MeshBase
{
    char pad[80];
    __int64 f;
    __int64 GetRenderer();
};

__int64 MeshBase::GetRenderer()
{
    return f;
}
}   // namespace ns_Scaleform_Render_MeshBase_GetRenderer

// @f4 0x1421d7ca0  Scaleform/render/Render_Primitive.h:292
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 value;
};
unsigned __int64 Scaleform_Render_MeshBase_GetScale9Grid(const Record* record)
{
    return record->value;
}

// @f4 0x1421d7cb0  Scaleform/render/Render_Matrix2x4.h:1021
namespace ns_Scaleform_Render_Matrix2x4_float_GetScale {
struct Object;

struct Object
{
    float m0; // +0x0
    float m4; // +0x4
    uint8_t pad8[0x8];
    float m10; // +0x10
    float m14; // +0x14
};

void sqrtf_2(float, float, float, float);

void Scaleform_Render_Matrix2x4_float_GetScale(Object* apArg1)
{
    sqrtf_2((((apArg1->m14 * 0.70710677f) + (apArg1->m10 * 0.70710677f)) * ((apArg1->m14 * 0.70710677f) + (apArg1->m10 * 0.70710677f))) + (((apArg1->m4 * 0.70710677f) + (apArg1->m0 * 0.70710677f)) * ((apArg1->m4 * 0.70710677f) + (apArg1->m0 * 0.70710677f))), apArg1->m10 * 0.70710677f, 0.70710677f, ((apArg1->m4 * 0.70710677f) + (apArg1->m0 * 0.70710677f)) * ((apArg1->m4 * 0.70710677f) + (apArg1->m0 * 0.70710677f)));
}
}   // namespace ns_Scaleform_Render_Matrix2x4_float_GetScale

// @f4 0x1421d7d00  Scaleform/render/Render_ShapeMeshProvider.h:58
namespace ns_Scaleform_Render_TransformerWrapper_GetScale_Scale9GridInfo {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void Scaleform_Render_Scale9GridInfo_GetScale(void*);

void Scaleform_Render_TransformerWrapper_GetScale_Scale9GridInfo(Object* apArg1)
{
    Scaleform_Render_Scale9GridInfo_GetScale(apArg1->m8);
}
}   // namespace ns_Scaleform_Render_TransformerWrapper_GetScale_Scale9GridInfo

// @f4 0x1421d7d10  Scaleform/render/Render_ShapeMeshProvider.h:58
namespace ns_Scaleform_Render_TransformerWrapper_GetScale_Matrix2x4 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
};

struct Object2
{
    float m0; // +0x0
    float m4; // +0x4
    uint8_t pad8[0x8];
    float m10; // +0x10
    float m14; // +0x14
};

void sqrtf_2(float, float, float, float);

void Scaleform_Render_TransformerWrapper_GetScale_Matrix2x4(Object* apArg1)
{
    sqrtf_2((((apArg1->m8->m14 * 0.70710677f) + (apArg1->m8->m10 * 0.70710677f)) * ((apArg1->m8->m14 * 0.70710677f) + (apArg1->m8->m10 * 0.70710677f))) + (((apArg1->m8->m4 * 0.70710677f) + (apArg1->m8->m0 * 0.70710677f)) * ((apArg1->m8->m4 * 0.70710677f) + (apArg1->m8->m0 * 0.70710677f))), apArg1->m8->m10 * 0.70710677f, 0.70710677f, ((apArg1->m8->m4 * 0.70710677f) + (apArg1->m8->m0 * 0.70710677f)) * ((apArg1->m8->m4 * 0.70710677f) + (apArg1->m8->m0 * 0.70710677f)));
}
}   // namespace ns_Scaleform_Render_TransformerWrapper_GetScale_Matrix2x4

// @f4 0x1421d7d60  Scaleform/kernel/sf_array.h:451
namespace ns_Scaleform_ArrayBase_GetSize_uchar_AllocatorLH_POD {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_ArrayBase_GetSize_uchar_AllocatorLH_POD();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_ArrayBase_GetSize_uchar_AllocatorLH_POD()
{
    return form;
}
}   // namespace ns_Scaleform_ArrayBase_GetSize_uchar_AllocatorLH_POD

// @f4 0x1421d7d70  Scaleform/kernel/sf_array.h:451
namespace ns_Scaleform_ArrayBase_GetSize_uint {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_ArrayBase_GetSize_uint();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_ArrayBase_GetSize_uint()
{
    return form;
}
}   // namespace ns_Scaleform_ArrayBase_GetSize_uint

// @f4 0x1421d7d80  Scaleform/kernel/sf_array.h:451
namespace ns_Scaleform_ArrayBase_GetSize_ShapeMeshProvider {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_ArrayBase_GetSize_ShapeMeshProvider();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_ArrayBase_GetSize_ShapeMeshProvider()
{
    return form;
}
}   // namespace ns_Scaleform_ArrayBase_GetSize_ShapeMeshProvider

// @f4 0x1421d7d90  Scaleform/render/render_containers.h:220
namespace ns_Scaleform_Render_ArrayPaged_GetSize_StrokeSorter_PathType {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_Render_ArrayPaged_GetSize_StrokeSorter_PathType();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_Render_ArrayPaged_GetSize_StrokeSorter_PathType()
{
    return form;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_GetSize_StrokeSorter_PathType

// @f4 0x1421d7da0  Scaleform/render/render_containers.h:220
namespace ns_Scaleform_Render_ArrayPaged_GetSize_Tessellator_SrcVertexType {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_Render_ArrayPaged_GetSize_Tessellator_SrcVertexType();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_Render_ArrayPaged_GetSize_Tessellator_SrcVertexType()
{
    return form;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_GetSize_Tessellator_SrcVertexType

// @f4 0x1421d7db0  Scaleform/render/render_containers.h:220
namespace ns_Scaleform_Render_ArrayPaged_Scaleform_Render_VertexBasic_4_16_GetSize {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_Render_ArrayPaged_Scaleform_Render_VertexBasic_4_16_GetSize();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_Render_ArrayPaged_Scaleform_Render_VertexBasic_4_16_GetSize()
{
    return form;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_Scaleform_Render_VertexBasic_4_16_GetSize

// @f4 0x1421d7dc0  Scaleform/kernel/sf_arraystaticbuff.h:74
namespace ns_Scaleform_ArrayStaticBuffPOD_unsigned_short_72_2_GetSize {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_ArrayStaticBuffPOD_unsigned_short_72_2_GetSize();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_ArrayStaticBuffPOD_unsigned_short_72_2_GetSize()
{
    return form;
}
}   // namespace ns_Scaleform_ArrayStaticBuffPOD_unsigned_short_72_2_GetSize

// @f4 0x1421d7dd0  Scaleform/kernel/sf_arraystaticbuff.h:74
namespace ns_Scaleform_ArrayStaticBuffPOD_GetSize_VertexOutput {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_ArrayStaticBuffPOD_GetSize_VertexOutput();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_ArrayStaticBuffPOD_GetSize_VertexOutput()
{
    return form;
}
}   // namespace ns_Scaleform_ArrayStaticBuffPOD_GetSize_VertexOutput

// @f4 0x1421d7de0  Scaleform/kernel/sf_arraystaticbuff.h:74
namespace ns_Scaleform_ArrayStaticBuffPOD_GetSize_ShapeMeshProvider {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_ArrayStaticBuffPOD_GetSize_ShapeMeshProvider();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_ArrayStaticBuffPOD_GetSize_ShapeMeshProvider()
{
    return form;
}
}   // namespace ns_Scaleform_ArrayStaticBuffPOD_GetSize_ShapeMeshProvider

// @f4 0x1421d7df0  Scaleform/render/Render_Tessellator.h:298
struct Tessellator
{
    char pad[120];
    int f;
    int GetSrcVertexCount();
};

int Tessellator::GetSrcVertexCount()
{
    return f;
}

// @f4 0x1421d7e00  Scaleform/render/render_shapedatafloat.h:204
namespace ns_Scaleform_Render_ShapeDataFloatTempl_GetStartingPos_ArrayLH_POD {
struct Obj
{
    char pad[80];
    int f;
    int Scaleform_Render_ShapeDataFloatTempl_GetStartingPos_ArrayLH_POD();
};

int Obj::Scaleform_Render_ShapeDataFloatTempl_GetStartingPos_ArrayLH_POD()
{
    return f;
}
}   // namespace ns_Scaleform_Render_ShapeDataFloatTempl_GetStartingPos_ArrayLH_POD

// @f4 0x1421d7ec0  Scaleform/render/render_shapedatafloat.h:203
namespace ns_Scaleform_Render_ShapeDataFloatTempl_GetStrokeStyle_ArrayLH_POD {
// src: PC_PDB_2019 0x1421d7ec0
// Scaleform::Render::ShapeDataFloatTempl<
//     Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::GetStrokeStyle
// Copies the indexed stroke style into the caller's slot.

namespace Scaleform
{

struct ArrayDefaultPolicy
{
};

template <class T, int N, class Policy>
class Array
{
};

template <class T, int N, class Policy>
class ArrayLH_POD
{
public:
	T* m_pData;        // 0x0
	int m_size;        // 0x8
	int m_capacity;    // 0xc
	int m_allocFlags;  // 0x10
};

namespace Render
{

class FillStyleType
{
};

struct StrokeStyleType
{
public:
	StrokeStyleType& operator=(StrokeStyleType const& other);

	char m_data[40];
};

// Shared state of a shape data object.
class ShapeDataInterface
{
public:
	virtual ~ShapeDataInterface();

	int m_refCount;   // 0x8
	int m_flags;      // 0xc
};

template <class T>
class ShapeDataFloatTempl : public ShapeDataInterface
{
public:
	virtual void GetStrokeStyle(unsigned int idx, StrokeStyleType* p) const;

	int Status;                                                                 // 0x10
	Scaleform::ArrayLH_POD<FillStyleType, 2, Scaleform::ArrayDefaultPolicy> Fills;  // 0x18
	Scaleform::ArrayLH_POD<StrokeStyleType, 2, Scaleform::ArrayDefaultPolicy> Strokes;  // 0x30
};

template <class T>
void ShapeDataFloatTempl<T>::GetStrokeStyle(unsigned int idx, StrokeStyleType* p) const
{
	*p = Strokes.m_pData[idx - 1];
}

}   // namespace Render
}   // namespace Scaleform

template void Scaleform::Render::ShapeDataFloatTempl<Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::GetStrokeStyle(unsigned int idx, Scaleform::Render::StrokeStyleType* p) const;
}   // namespace ns_Scaleform_Render_ShapeDataFloatTempl_GetStrokeStyle_ArrayLH_POD

// @f4 0x1421d80a0  Scaleform/render/render_shapedatafloat.h:201
namespace ns_Scaleform_Render_ShapeDataFloatTempl_GetStrokeStyleCount_ArrayLH_POD {
struct Obj
{
    char pad[56];
    int f;
    int Scaleform_Render_ShapeDataFloatTempl_GetStrokeStyleCount_ArrayLH_POD();
};

int Obj::Scaleform_Render_ShapeDataFloatTempl_GetStrokeStyleCount_ArrayLH_POD()
{
    return f;
}
}   // namespace ns_Scaleform_Render_ShapeDataFloatTempl_GetStrokeStyleCount_ArrayLH_POD

// @f4 0x1421d80b0  Scaleform/render/Render_ShapeMeshProvider.cpp:44
namespace ns_Scaleform_Render_MorphInterpolator_GetStrokeStyleCount {
struct MorphInterpolator;
struct ShapeDataInterface;

struct MorphInterpolator
{
    uint8_t pad0[0x10];
    ShapeDataInterface* m10; // +0x10
};

struct ShapeDataInterface
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
};


void Scaleform_Render_MorphInterpolator_GetStrokeStyleCount(MorphInterpolator* apArg1)
{
    apArg1->m10->vf3();
}
}   // namespace ns_Scaleform_Render_MorphInterpolator_GetStrokeStyleCount

// @f4 0x1421d80c0  Scaleform/render/Render_ShapeMeshProvider.h:146
namespace ns_Scaleform_Render_ShapeMeshProvider_GetStrokeStyleCount {
struct ShapeMeshProvider;
struct ShapeDataInterface;

struct ShapeMeshProvider
{
    uint8_t pad0[0x58];
    ShapeDataInterface* m58; // +0x58
    void GetStrokeStyleCount();
};

struct ShapeDataInterface
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
};


void ShapeMeshProvider::GetStrokeStyleCount()
{
    m58->vf3();
}
}   // namespace ns_Scaleform_Render_ShapeMeshProvider_GetStrokeStyleCount

// @f4 0x1421d80d0  Scaleform/render/Render_ShapeMeshProvider.h:154
uint32_t Scaleform_Render_ShapeMeshProvider_GetStyleByFillIdx(int64_t self,uint64_t drawLayer,int fillIdx)
{
  return *(uint32_t *)
          (*(int64_t *)(self + 0x40) +
          (uint64_t)
          (uint32_t)(*(int *)(*(int64_t *)(self + 0x28) + 4 + (drawLayer & 0xffffffff) * 0x14) +
                fillIdx) * 4);
}

// @f4 0x1421d80f0  Scaleform/render/Render_Stroker.h:400
namespace ns_Scaleform_Render_StrokeSorter_GetVertex {
namespace Scaleform {
namespace Render {
template <class T, unsigned PageShift, unsigned InitialPageCount>
class ArrayPaged {
public:
    const T& operator[](size_t index) const
    {
        return Pages[index >> PageShift][index & ((1u << PageShift) - 1)];
    }

private:
    void* pHeap;
    size_t Size;
    size_t NumPages;
    size_t MaxPages;
    T** Pages;
};

class StrokeSorter {
public:
    struct VertexType {
        float x;
        float y;
        unsigned int Dist;
        unsigned int SegType;
    };

    const VertexType& GetVertex(unsigned int pathIdx, unsigned int vertexIdx) const;

private:
    struct PathType {
        unsigned int Start;
        unsigned int CountAndFlags;

        unsigned int GetCount() const { return CountAndFlags & 0x0fffffffu; }
    };

    unsigned char sourceGeometry[0x78];
    ArrayPaged<VertexType, 4, 16> OutVertices;
    ArrayPaged<PathType, 4, 16> OutPaths;
};

// src: PC_PDB_2019 0x1421d80f0
const StrokeSorter::VertexType& StrokeSorter::GetVertex(unsigned int pathIdx,
                                                       unsigned int verIdx) const
{
    const PathType& path = OutPaths[pathIdx];
    const unsigned int count = path.GetCount();
    if (verIdx >= count)
        verIdx -= count;
    return OutVertices[path.Start + verIdx];
}
}
}
}   // namespace ns_Scaleform_Render_StrokeSorter_GetVertex

// @f4 0x1421d8140  Scaleform/render/render_tessdefs.h:143
int64_t Scaleform_Render_VertexPath_GetVertex(int64_t self,uint32_t idx)
{
  return *(int64_t *)(*(int64_t *)(self + 0x28) + (uint64_t)(idx >> 4) * 8) +
         (uint64_t)(idx & 0xf) * 8;
}

// @f4 0x1421d8160  Scaleform/render/Render_Scale9Grid.h:119
namespace ns_Scaleform_Render_Scale9GridTess_GetVertexCount {
// src: PC_PDB_2019 0x1421d8160

namespace Scaleform
{
    namespace Render
    {
        // The nine-grid tessellator; only the vertex count is read here.
        class Scale9GridTess
        {
        public:
            unsigned int GetVertexCount() const;

        private:
            uint8_t m_vertices[0x180];
            unsigned int VerCount;
        };

        // src: PC_PDB_2019 0x1421d8160
        unsigned int Scale9GridTess::GetVertexCount() const
        {
            return VerCount;
        }
    }
}
}   // namespace ns_Scaleform_Render_Scale9GridTess_GetVertexCount

// @f4 0x1421d8170  Scaleform/render/Render_Stroker.h:395
uint32_t Scaleform_Render_StrokeSorter_GetVertexCount_uint(int64_t self,uint32_t pathIdx)
{
  return *(uint32_t *)(*(int64_t *)(*(int64_t *)(self + 0xc0) + (uint64_t)(pathIdx >> 4) * 8) + 4
                  + (uint64_t)(pathIdx & 0xf) * 8) & 0xfffffff;
}

// @f4 0x1421d81a0  Scaleform/render/Render_Scale9Grid.h:120
namespace ns_Scaleform_Render_Scale9GridTess_GetVertices {
// src: PC_PDB_2019 0x1421d81a0

namespace Scaleform { namespace Render {

struct Image9GridVertex
{
    float x;
    float y;
    float u;
    float v;
};

struct Scale9GridTess
{
    Image9GridVertex Vertices[24];  // 0x000, 384 bytes
    unsigned int VerCount;          // 0x180
    unsigned int unk184;            // 0x184
    unsigned short Indices[72];     // 0x188
    unsigned int unk230;            // 0x230
    unsigned int unk234;            // 0x234
    unsigned int unk238;            // 0x238

    Image9GridVertex* GetVertices();
};

Image9GridVertex* Scale9GridTess::GetVertices()
{
    return &Vertices[0];
}

} }
}   // namespace ns_Scaleform_Render_Scale9GridTess_GetVertices

// @f4 0x1421d81b0  Scaleform/render/Render_Primitive.h:287
namespace ns_Scaleform_Render_MeshBase_GetViewMatrix {
namespace Scaleform { namespace Render {
template<class T> class Matrix2x4 { public: T data[2][4]; };
class MeshBase { public: unsigned __int64 prefix[14]; Matrix2x4<float> ViewMatrix; const Matrix2x4<float>& GetViewMatrix() const; };
// src: PC_PDB_2019 0x1421d81b0
const Matrix2x4<float>& MeshBase::GetViewMatrix() const { return ViewMatrix; }
} }
}   // namespace ns_Scaleform_Render_MeshBase_GetViewMatrix

// @f4 0x1421d81c0  Scaleform/render/Render_Image.h:1837
namespace ns_Scaleform_Render_ImageFillMode_GetWrapMode {
// src: PC_PDB_2019 0x1421d81c0

namespace Scaleform
{
namespace Render
{

enum WrapMode
{
    WrapMode_Stretch = 0,
    WrapMode_Repeat  = 1
};

struct ImageFillMode
{
    WrapMode GetWrapMode() const;

    unsigned char Fill;   // 0x00
};

WrapMode ImageFillMode::GetWrapMode() const
{
    return (WrapMode)(Fill & WrapMode_Repeat);
}

}   // namespace Render
}   // namespace Scaleform
}   // namespace ns_Scaleform_Render_ImageFillMode_GetWrapMode

// @f4 0x1421d81d0  Scaleform/render/Render_ShapeMeshProvider.h:59
namespace ns_Scaleform_Render_TransformerWrapper_GetXScale_Scale9GridInfo {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void Scaleform_Render_Scale9GridInfo_GetXScale(void*);

void Scaleform_Render_TransformerWrapper_GetXScale_Scale9GridInfo(Object* apArg1)
{
    Scaleform_Render_Scale9GridInfo_GetXScale(apArg1->m8);
}
}   // namespace ns_Scaleform_Render_TransformerWrapper_GetXScale_Scale9GridInfo

// @f4 0x1421d81e0  Scaleform/render/Render_ShapeMeshProvider.h:59
namespace ns_Scaleform_Render_TransformerWrapper_GetXScale_Matrix2x4 {
struct Vec2Holder
{
    float x;
    float y;
    float z;
    float w;
    float v;
};

struct Holder
{
    void* unk00;
    Vec2Holder* vec;
};

float Scaleform_Render_TransformerWrapper_GetXScale_Matrix2x4(Holder* holder)
{
    Vec2Holder* v = holder->vec;
    return sqrtf(v->x * v->x + v->v * v->v);
}
}   // namespace ns_Scaleform_Render_TransformerWrapper_GetXScale_Matrix2x4

// @f4 0x1421d8200  Scaleform/render/Render_ShapeMeshProvider.h:60
namespace ns_Scaleform_Render_TransformerWrapper_GetYScale_Scale9GridInfo {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void Scaleform_Render_Scale9GridInfo_GetYScale(void*);

void Scaleform_Render_TransformerWrapper_GetYScale_Scale9GridInfo(Object* apArg1)
{
    Scaleform_Render_Scale9GridInfo_GetYScale(apArg1->m8);
}
}   // namespace ns_Scaleform_Render_TransformerWrapper_GetYScale_Scale9GridInfo

// @f4 0x1421d8210  Scaleform/render/Render_ShapeMeshProvider.h:60
namespace ns_Scaleform_Render_TransformerWrapper_GetYScale_Matrix2x4 {
struct Vec2Holder
{
    float unk00;
    float x;
    float unk08;
    float unk0c;
    float unk10;
    float y;
};

struct Holder
{
    void* unk00;
    Vec2Holder* vec;
};

float Scaleform_Render_TransformerWrapper_GetYScale_Matrix2x4(Holder* holder)
{
    Vec2Holder* vec = holder->vec;
    return sqrtf(vec->x * vec->x + vec->y * vec->y);
}
}   // namespace ns_Scaleform_Render_TransformerWrapper_GetYScale_Matrix2x4

// @f4 0x1421d8230  Scaleform/render/Render_Primitive.h:203
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_Render_MeshProvider_HitTestShape()
{
    return false;
}

// @f4 0x1421d8240  Scaleform/render/Render_ShapeMeshProvider.cpp:1843
namespace ns_Scaleform_Render_ShapeMeshProvider_HitTestShape_Scale9GridInfo {
extern float real_3f800000;
extern uint64_t Scaleform_Render_TransformerWrapper_vftable_Matrix2x4;
extern uint64_t Scaleform_Render_TransformerWrapper_vftable_Scale9GridInfo;
extern uint64_t Scaleform_Render_TransformerBase_vftable;

struct ShapeDataInterface {
    virtual uint32_t unk00();
    virtual uint32_t unk08();
    virtual uint32_t unk10();
    virtual uint32_t unk18();
    virtual uint32_t unk20();
    virtual uint32_t unk28();
    virtual uint32_t readPos(void* matrix);
};

struct ShapeMeshProvider {
    uint8_t unk00[0x58];
    ShapeDataInterface* shapeData;
    void* morphData;
    bool HitTestShape(void* matrix, float x, float y, float morphRatio, void* gen, const void* tol, void* s9g) const;
};

struct ShapePosInfo {
    uint32_t value;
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
    uint32_t unk2c;
};

struct MorphInterpolator {
    virtual uint32_t unk00();
    virtual uint32_t unk08();
    virtual uint32_t unk10();
    virtual uint32_t hasStrokes();
    virtual uint32_t unk20();
    virtual uint32_t unk28();
    virtual void unk30();
    virtual void generateStrokes();
    uint8_t unk08_data[8];
    void* firstRef;
    void* secondRef;
};

struct MorphHolder {
    float tolerance;
    uint8_t flag;
    uint8_t unk05[0x0b];
    uint8_t transformerStorage[0x20];
    uint8_t scale9Storage[0x80];
};

struct ShapeProxy {
    uint64_t tag;
    void* data;
};

void Scaleform_Render_MorphInterpolator_ctor(MorphInterpolator* transformer, ShapeDataInterface* shape,
                   void* morph, float morphRatio, const ShapePosInfo* pos);
bool Scaleform_Render_HitTestFill_Scaleform_Render_TransformerBase(MorphInterpolator* transformer, ShapeProxy* proxy,
                   float x, float y);
bool Scaleform_Render_HitTestShapeStrokes_Scaleform_Render_TransformerBase(MorphInterpolator* transformer, ShapeProxy* proxy,
                   float x, float y, void* gen, const void* tol);
bool Scaleform_Render_HitTestFill_Scaleform_Render_Matrix2x4_float(MorphInterpolator* transformer, void* matrix, float x, float y);
void Scaleform_RefCountImpl_Release(void* object);
void Scaleform_RefCountImplCore_dtor(void* object);

// src: PC_PDB_2019 0x1421d8240
// Scaleform::Render::ShapeMeshProvider::HitTestShape (class modeled as Provider)
bool ShapeMeshProvider::HitTestShape(void* m, float x, float y,
                   float morphRatio, void* gen, const void* tol, void* s9g) const
{
    ShapeMeshProvider* self = const_cast<ShapeMeshProvider*>(this);
    uint32_t position = self->shapeData->readPos(m);

    MorphHolder holder;
    holder.tolerance = real_3f800000;
    MorphInterpolator* transformer =
        reinterpret_cast<MorphInterpolator*>(holder.transformerStorage);

    ShapePosInfo pos2;
    pos2.value = position;
    pos2.unk04 = 0;
    pos2.unk08 = 0;
    pos2.unk0c = 0;
    pos2.unk10 = 0;
    pos2.unk14 = 0;
    pos2.unk18 = 0;
    pos2.unk1c = 0;
    pos2.unk20 = 0;
    pos2.unk24 = 0;
    pos2.unk28 = 0;
    pos2.unk2c = 0;
    holder.flag = 0;

    Scaleform_Render_MorphInterpolator_ctor(transformer, self->shapeData, self->morphData, morphRatio, &pos2);

    ShapeProxy trAffine = { (uint64_t)&Scaleform_Render_TransformerWrapper_vftable_Matrix2x4, 0 };
    ShapeProxy trScale9 = { (uint64_t)&Scaleform_Render_TransformerWrapper_vftable_Scale9GridInfo, 0 };
    ShapeProxy* chosen;
    if (s9g) {
        trScale9.data = s9g;
        chosen = &trScale9;
    } else {
        trAffine.data = m;
        chosen = &trAffine;
    }

    bool result;
    if (gen) {
        if (Scaleform_Render_HitTestFill_Scaleform_Render_TransformerBase(transformer, chosen, x, y))
            result = true;
        else if (transformer->hasStrokes()) {
            transformer->generateStrokes();
            result = Scaleform_Render_HitTestShapeStrokes_Scaleform_Render_TransformerBase(transformer, chosen, x, y, gen, tol);
        } else {
            result = false;
        }
    } else {
        result = Scaleform_Render_HitTestFill_Scaleform_Render_Matrix2x4_float(transformer, m, x, y);
    }

    trScale9.tag = (uint64_t)&Scaleform_Render_TransformerBase_vftable;
    trAffine.tag = (uint64_t)&Scaleform_Render_TransformerBase_vftable;
    if (transformer->secondRef)
        Scaleform_RefCountImpl_Release(transformer->secondRef);
    if (transformer->firstRef)
        Scaleform_RefCountImpl_Release(transformer->firstRef);
    Scaleform_RefCountImplCore_dtor(transformer);
    return result;
}
}   // namespace ns_Scaleform_Render_ShapeMeshProvider_HitTestShape_Scale9GridInfo

// @f4 0x1421d83f0  Scaleform/render/Render_ShapeMeshProvider.h:130
namespace ns_Scaleform_Render_ShapeMeshProvider_HitTestShape {
namespace Scaleform { namespace Render
{
    template<typename T>
    class Matrix2x4
    {
    public:
        T M[2][4];
    };

    typedef Matrix2x4<float> Matrix2F;

    struct StrokeGenerator;
    struct ToleranceParams;
    struct Scale9GridInfo;

    class MeshProvider
    {
    public:
        virtual ~MeshProvider();

        volatile int RefCount;
    };

    class ShapeHitTester
    {
    public:
        virtual bool HitTestShape(const Matrix2F& m, float x, float y, float morphRatio,
                                  StrokeGenerator* gen, const ToleranceParams* tol) const = 0;
    };

    class MeshProvider_KeySupport : public MeshProvider, public ShapeHitTester
    {
    public:
        uint64_t unk18;
        uint64_t unk20;
    };

    class ShapeMeshProvider : public MeshProvider_KeySupport
    {
    public:
        virtual bool HitTestShape(const Matrix2F& m, float x, float y, float morphRatio,
                                  StrokeGenerator* gen, const ToleranceParams* tol) const;

        bool HitTestShape(const Matrix2F& m, float x, float y, float morphRatio,
                          StrokeGenerator* gen, const ToleranceParams* tol, Scale9GridInfo* s9g) const;
    };

    // The hit test without a scale-9 grid.
    // src: PC_PDB_2019 0x1421d83f0
    bool ShapeMeshProvider::HitTestShape(const Matrix2F& m, float x, float y, float morphRatio,
                                         StrokeGenerator* gen, const ToleranceParams* tol) const
    {
        return HitTestShape(m, x, y, morphRatio, gen, tol, 0);
    }
} }
}   // namespace ns_Scaleform_Render_ShapeMeshProvider_HitTestShape

// @f4 0x1421d8430  Scaleform/render/Render_Matrix2x4.h:711
namespace ns_Scaleform_Render_Matrix2x4_float_IsFreeRotation {
namespace Scaleform {
namespace Render {

template <class T>
struct Matrix2x4Data
{
    T M[2][4];
};

template <class T>
class Matrix2x4 : public Matrix2x4Data<T>
{
public:
    bool IsFreeRotation(T epsilon) const;
};

template <class T>
struct Point
{
    T x, y;
};

template <class T>
inline T Abs(T v) { return (T)fabs(v); }

// src: PC_PDB_2019 0x1421d8430
template <>
bool Matrix2x4<float>::IsFreeRotation(float epsilon) const
{
    Point<float> p;
    p.x = M[0][1] * 0.0f + M[0][0] + 0.0f;
    p.y = M[1][1] * 0.0f + M[1][0] + 0.0f;
    return Abs(p.x) > epsilon && Abs(p.y) > epsilon;
}
}
}
}   // namespace ns_Scaleform_Render_Matrix2x4_float_IsFreeRotation

// @f4 0x1421d8490  Scaleform/kernel/sf_allocator.h:381
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ConstructorMov_Scaleform_Render_StrokeStyleType_IsMovable()
{
    return true;
}

// @f4 0x1421d84a0  Scaleform/kernel/sf_allocator.h:308
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ConstructorPOD_IsMovable_Render()
{
    return true;
}

// @f4 0x1421d84b0  Scaleform/render/Render_Primitive.h:231
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_Render_MeshProvider_IsValid()
{
    return true;
}

// @f4 0x1421d84c0  Scaleform/render/render_shapedatafloat.h:132
namespace ns_Scaleform_Render_ShapeDataFloatTempl_LineTo_ArrayLH_POD {
struct ArrayData
{
    uint8_t* data;
    uint64_t size;
    uint64_t capacity;
};

struct Encoder
{
    ArrayData* data;
};

struct ShapeData
{
    uint8_t pad0[0x10];
    uint32_t status;
    uint8_t pad14[0x34];
    ArrayData* Data;
    uint32_t StartingPos;
    float StartX;
    float StartY;
    float LastX;
    float LastY;
};

extern "C" void Scaleform_ArrayDataBase_Reserve_uchar_AllocatorLH_POD(ArrayData*, ArrayData*, uint64_t);
extern "C" void Scaleform_Render_PathDataEncoder_WriteFloat_ArrayLH_POD(Encoder*, float);

void Scaleform_Render_ShapeDataFloatTempl_LineTo_ArrayLH_POD(ShapeData* shape, float x, float y)
{
    ArrayData* data = shape->Data;
    ArrayData* __restrict rdata = data;
    Encoder encoder;
    (&encoder.data)[0] = rdata;
    uint64_t oldSize = rdata->size;
    uint64_t newSize = oldSize + 1;
    if (newSize < oldSize)
    {
        uint64_t cap = rdata->capacity >> 1;
        if (newSize >= cap)
        {
            goto reserveDone;
        }
        Scaleform_ArrayDataBase_Reserve_uchar_AllocatorLH_POD(rdata, rdata, newSize);
    }
    else
    {
        if (newSize <= rdata->capacity)
        {
            goto reserveDone;
        }
        uint64_t grown = newSize >> 2;
        grown += newSize;
        Scaleform_ArrayDataBase_Reserve_uchar_AllocatorLH_POD(rdata, rdata, grown);
    }
reserveDone:
    uint8_t* bytes = data->data;
    (&data->size)[0] = newSize;
    bytes[newSize - 1] = 3;
    Scaleform_Render_PathDataEncoder_WriteFloat_ArrayLH_POD(&encoder, x);
    Scaleform_Render_PathDataEncoder_WriteFloat_ArrayLH_POD(&encoder, y);
    shape->status = 4;
    shape->LastX = x;
    shape->LastY = y;
}
}   // namespace ns_Scaleform_Render_ShapeDataFloatTempl_LineTo_ArrayLH_POD

// @f4 0x1421d8580  Scaleform/kernel/SF_Log.h:200
struct LogInfo
{
    uint32_t unknown000;
};

struct Logger
{
    virtual void unknown000();
    virtual void unknown008(LogInfo* info, const char* format, va_list args);
};

void Scaleform_Log_LogWarning(Logger* object, const char* format, ...)
{
    LogInfo info;
    info.unknown000 = 0x21000;
    va_list args;
    va_start(args, format);
    object->unknown008(&info, format, args);
}

// @f4 0x1421d85c0  Scaleform/render/render_shapedatafloat.h:120
namespace ns_Scaleform_Render_ShapeDataFloatTempl_MoveTo_ArrayLH_POD {
// src: PC_PDB_2019 0x1421d85c0 (function name)
// src: PDB 1.10.155 (class, struct and member names and layouts of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (struct, member Capacity)
    struct ArrayDefaultPolicy
    {
        size_t GetCapacity() const { return Capacity; }

        size_t Capacity;
    };

    // src: PDB 1.10.155 (struct template, allocator of plain-data elements)
    template <class T, int StatTag>
    struct AllocatorLH_POD
    {
        static void Construct(T* dest, const T& source) { *dest = source; }
    };

    // src: PDB 1.10.155 (struct template, members Data, Size, Policy; Reserve is a kept out-of-line copy)
    template <class T, class AllocT, class PolicyT>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, size_t newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, size_t newSize)
        {
            size_t oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                    Reserve(pheapAddr, newSize);
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T* Data;
        size_t Size;
        PolicyT Policy;
    };

    // src: PDB 1.10.155 (struct template, PushBack)
    template <class T, class AllocT, class PolicyT>
    struct ArrayData : ArrayDataBase<T, AllocT, PolicyT>
    {
        typedef T ValueType;

        void PushBack(const T& val)
        {
            this->ResizeNoConstruct(this, this->Size + 1);
            AllocT::Construct(this->Data + this->Size - 1, val);
        }
    };

    // src: PDB 1.10.155 (class template, member Data, PushBack)
    template <class ArrayDataT>
    class ArrayBase
    {
    public:
        void PushBack(const typename ArrayDataT::ValueType& val) { Data.PushBack(val); }

        ArrayDataT Data;
    };

    // src: PDB 1.10.155 (class template, array of plain-data elements in the local heap)
    template <class T, int StatTag, class PolicyT>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, StatTag>, PolicyT> >
    {
    };

    namespace Render
    {
        // src: PDB 1.10.155 (class template, member Data; WriteFloat is a kept out-of-line copy)
        template <class ContT>
        class PathDataEncoder
        {
        public:
            PathDataEncoder(ContT& data) : Data(&data) {}

            void WriteChar(char v) { Data->PushBack(unsigned char(v)); }
            void WriteFloat(float v)
            {
                const unsigned char* p = (const unsigned char*)&v;
                Data->PushBack(p[0]);
                Data->PushBack(p[1]);
                Data->PushBack(p[2]);
                Data->PushBack(p[3]);
            }

        private:
            ContT* Data;
        };

        // src: PDB 1.10.155 (class template, members Status, Data, StartX, StartY, LastX, LastY; gaps named by offset)
        template <class ContT>
        class ShapeDataFloatTempl
        {
            enum DataStatus
            {
                Status_MoveTo = 3
            };

            enum DataTags
            {
                Tag_MoveTo = 2
            };

        public:
            void MoveTo(float x, float y);

            unsigned char unknown000[0x10];
            DataStatus Status;
            unsigned char unknown014[0x34];
            ContT* Data;
            unsigned char unknown050[4];
            float StartX, StartY;
            float LastX, LastY;
        };

        template <>
        void ShapeDataFloatTempl<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> >::MoveTo(float x, float y)
        {
            PathDataEncoder<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> > encoder(*Data);
            encoder.WriteChar(Tag_MoveTo);
            encoder.WriteFloat(x);
            encoder.WriteFloat(y);
            Status = Status_MoveTo;
            StartX = x; StartY = y;
            LastX = x; LastY = y;
        }
    }
}
}   // namespace ns_Scaleform_Render_ShapeDataFloatTempl_MoveTo_ArrayLH_POD

// @f4 0x1421d8680  Scaleform/render/Render_Primitive.h:184
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_MeshProvider_OnEvict() {
}

// @f4 0x1421d8690  Scaleform/render/Render_ShapeMeshProvider.h:122
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_ShapeMeshProvider_OnEvict() {
}

// @f4 0x1421d86a0  Scaleform/render/render_math2d.h:430
namespace ns_Scaleform_Render_Math2D_PointOnCubicCurve {
namespace Scaleform
{
    namespace Render
    {
        namespace Math2D
        {
            void PointOnCubicCurve(float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4, float t, float* x, float* y);
        }
    }
}

// The point at parameter t on the cubic curve (de Casteljau).
// src: PC_PDB_2019 0x1421d86a0
void Scaleform::Render::Math2D::PointOnCubicCurve(float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4, float t, float* x, float* y)
{
    float x12 = x1 + t * (x2 - x1);
    float y12 = y1 + t * (y2 - y1);
    float x23 = x2 + t * (x3 - x2);
    float y23 = y2 + t * (y3 - y2);
    float x34 = x3 + t * (x4 - x3);
    float y34 = y3 + t * (y4 - y3);
    float x123 = x12 + t * (x23 - x12);
    float y123 = y12 + t * (y23 - y12);
    float x234 = x23 + t * (x34 - x23);
    float y234 = y23 + t * (y34 - y23);
    *x = x123 + t * (x234 - x123);
    *y = y123 + t * (y234 - y123);
}
}   // namespace ns_Scaleform_Render_Math2D_PointOnCubicCurve

// @f4 0x1421d87d0  Scaleform/render/render_math2d.h:414
namespace ns_Scaleform_Render_Math2D_PointOnQuadCurve {
namespace Scaleform { namespace Render { namespace Math2D {
    void PointOnQuadCurve(float, float, float, float, float, float, float, float*, float*);
}}}

// src: PC_PDB_2019 0x1421d87d0 (function name)
// src: PDB 1.10.155 (parameter names)
void Scaleform::Render::Math2D::PointOnQuadCurve(float x1, float y1, float x2, float y2, float x3, float y3, float t, float* x, float* y)
{
    float amount;
    float scale;

    amount = (x2 - x1) * t + x1;
    scale = (y2 - y1) * t + y1;
    *x = ((x3 - x2) * t + x2 - amount) * t + amount;
    *y = ((y3 - y2) * t + y2 - scale) * t + scale;
}
}   // namespace ns_Scaleform_Render_Math2D_PointOnQuadCurve

// @f4 0x1421d8860  Scaleform/kernel/sf_array.h:503
namespace ns_Scaleform_ArrayBase_PushBack_uchar_AllocatorLH_POD {
namespace Scaleform {
typedef unsigned __int64 UPInt;
struct ArrayDefaultPolicy {
    UPInt GetCapacity() const { return Capacity; }
    UPInt Capacity;
};
template <class T, int SID>
struct AllocatorLH_POD {
    static void Construct(void* p, const T& source) { *static_cast<T*>(p) = source; }
};
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    typedef T ValueType;
    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize) {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy> {
    void PushBack(const T& val) {
        this->ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};
template <class ArrayDataT>
class ArrayBase {
public:
    typedef typename ArrayDataT::ValueType ValueType;
    void PushBack(const ValueType& val);
    ArrayDataT Data;
};
}

using namespace Scaleform;
typedef ArrayData<unsigned char, AllocatorLH_POD<unsigned char, 2>, ArrayDefaultPolicy> UByteData;

// src: PC_PDB_2019 0x1421d8860
template <>
void ArrayBase<UByteData>::PushBack(const unsigned char& val) {
    Data.PushBack(val);
}
}   // namespace ns_Scaleform_ArrayBase_PushBack_uchar_AllocatorLH_POD

// @f4 0x1421d88d0  Scaleform/kernel/sf_array.h:503
namespace ns_Scaleform_ArrayBase_PushBack_uint_AllocatorLH_POD {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static void Construct(void* p, const T& source) { *(T*)p = source; }
    static void ConstructArray(void*, UPInt) {}
    static void DestructArray(T*, UPInt) {}
};
}

namespace Scaleform {
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;

    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;
    typedef Allocator AllocatorType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;

    void PushBack(const ValueType& val);

    ArrayData Data;
};
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421d88d0
template <>
void ArrayBase<ArrayData<unsigned int, AllocatorLH_POD<unsigned int, 2>, ArrayDefaultPolicy> >::PushBack(unsigned int const& val)
{
    Data.PushBack(val);
}
}
}   // namespace ns_Scaleform_ArrayBase_PushBack_uint_AllocatorLH_POD

// @f4 0x1421d8950  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_uchar_AllocatorLH_POD {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;


    template<class T, int SID>
    struct AllocatorLH_POD
    {
        static void Construct(void* p, const T& source)
        {
            *static_cast<T*>(p) = source;
        }

        static void ConstructArray(void*, UPInt)
        {
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1421d8950
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(this, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }
    };

    template void ArrayData<unsigned char, AllocatorLH_POD<unsigned char, 2>, ArrayDefaultPolicy>::PushBack(unsigned char const& val);
}
}   // namespace ns_Scaleform_ArrayData_PushBack_uchar_AllocatorLH_POD

// @f4 0x1421d89c0  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_uint_AllocatorLH_POD {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;


    template<class T, int SID>
    struct AllocatorLH_POD
    {
        static void Construct(void* p, const T& source)
        {
            *static_cast<T*>(p) = source;
        }

        static void ConstructArray(void*, UPInt)
        {
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1421d89c0
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(this, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }
    };

    template void ArrayData<unsigned int, AllocatorLH_POD<unsigned int, 2>, ArrayDefaultPolicy>::PushBack(unsigned int const& val);
}
}   // namespace ns_Scaleform_ArrayData_PushBack_uint_AllocatorLH_POD

// @f4 0x1421d8a30  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_ShapeMeshProvider {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static void Construct(void* p, const T& source) { *(T*)p = source; }
    static void ConstructArray(void*, UPInt) {}
    static void DestructArray(T*, UPInt) {}
};
}

namespace Scaleform {
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;

    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;
    typedef Allocator AllocatorType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
    void PushBack(const T& val);
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;

    void PushBack(const ValueType& val) { Data.PushBack(val); }

    ArrayData Data;
};
}

namespace Scaleform {
namespace Render {
class ShapeMeshProvider
{
public:
    enum I9gType : int;

    struct DrawLayerType
    {
        unsigned int StartPos;
        unsigned int StartFill;
        unsigned int FillCount;
        unsigned int StrokeStyle;
        Scaleform::Render::ShapeMeshProvider::I9gType Image9GridType;
    };
};
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421d8a30
template <>
void ArrayData<Scaleform::Render::ShapeMeshProvider::DrawLayerType, AllocatorLH_POD<Scaleform::Render::ShapeMeshProvider::DrawLayerType, 2>, ArrayDefaultPolicy>::PushBack(Scaleform::Render::ShapeMeshProvider::DrawLayerType const& val)
{
    BaseType::ResizeNoConstruct(this, this->Size + 1);
    AllocatorType::Construct(this->Data + this->Size - 1, val);
}
}
}   // namespace ns_Scaleform_ArrayData_PushBack_ShapeMeshProvider

// @f4 0x1421d8ac0  Scaleform/kernel/sf_arraystaticbuff.h:51
namespace ns_Scaleform_ArrayStaticBuffPOD_unsigned_int_16_2_PushBack {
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


struct ArrayStaticBuffPOD {
    MemoryHeap* pHeap;
    size_t Size;
    size_t Reserved;
    uint32_t StaticBuff[16];
    uint32_t* Data;

    void PushBack(const uint32_t& val);
};

// src: PC_PDB_2019 0x1421d8ac0
void ArrayStaticBuffPOD::PushBack(const uint32_t& val) {
    if (Size < 16) {
        StaticBuff[Size++] = val;
        return;
    }
    if (Size == 16) {
        Reserved *= 2;
        uint32_t* newData;
        if (pHeap) {
            newData = static_cast<uint32_t*>(pHeap->Alloc(Reserved * sizeof(uint32_t), 0));
        } else {
            newData = static_cast<uint32_t*>(Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, Reserved * sizeof(uint32_t), 0));
        }
        Data = newData;
        memcpy(newData, StaticBuff, sizeof(StaticBuff));
    } else if (Size >= Reserved) {
        Reserved *= 2;
        Data = static_cast<uint32_t*>(Scaleform_Memory_pGlobalHeap->Realloc(Data, Reserved * sizeof(uint32_t)));
    }
    Data[Size++] = val;
}
}   // namespace ns_Scaleform_ArrayStaticBuffPOD_unsigned_int_16_2_PushBack

// @f4 0x1421d8bf0  Scaleform/kernel/sf_arraystaticbuff.h:51
namespace ns_Scaleform_ArrayStaticBuffPOD_PushBack_VertexOutput {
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

struct Fill { uint64_t a, b, c, d; };

struct ArrayStaticBuffPOD {
    MemoryHeap* pHeap;
    size_t Size;
    size_t Reserved;
    Fill StaticBuff[16];
    Fill* Data;

    void PushBack(const Fill& val);
};

// src: PC_PDB_2019 0x1421d8bf0
void ArrayStaticBuffPOD::PushBack(const Fill& val) {
    if (Size < 16) {
        StaticBuff[Size++] = val;
        return;
    }
    if (Size == 16) {
        Reserved *= 2;
        Fill* newData;
        if (pHeap) {
            newData = static_cast<Fill*>(pHeap->Alloc(Reserved * sizeof(Fill), 0));
        } else {
            newData = static_cast<Fill*>(Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, Reserved * sizeof(Fill), 0));
        }
        Data = newData;
        memcpy(newData, StaticBuff, sizeof(StaticBuff));
    } else if (Size >= Reserved) {
        Reserved *= 2;
        Data = static_cast<Fill*>(Scaleform_Memory_pGlobalHeap->Realloc(Data, Reserved * sizeof(Fill)));
    }
    Data[Size++] = val;
}
}   // namespace ns_Scaleform_ArrayStaticBuffPOD_PushBack_VertexOutput

// @f4 0x1421d8d70  Scaleform/kernel/sf_arraystaticbuff.h:51
namespace ns_Scaleform_ArrayStaticBuffPOD_PushBack_ShapeMeshProvider {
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

struct Elem { uint32_t a, b, c, d, e, f; };

typedef Elem ElemT;
struct ArrayStaticBuffPOD {
    MemoryHeap* pHeap;
    size_t Size;
    size_t Reserved;
    ElemT StaticBuff[32];
    ElemT* Data;

    void PushBack(const ElemT& val);
};

// src: PC_PDB_2019 0x1421d8d70
void ArrayStaticBuffPOD::PushBack(const ElemT& val) {
    if (Size < 32) {
        StaticBuff[Size++] = val;
        return;
    }
    if (Size == 32) {
        Reserved *= 2;
        ElemT* newData;
        if (pHeap) {
            newData = static_cast<ElemT*>(pHeap->Alloc(Reserved * sizeof(ElemT), 0));
        } else {
            newData = static_cast<ElemT*>(Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, Reserved * sizeof(ElemT), 0));
        }
        Data = newData;
        memcpy(newData, StaticBuff, sizeof(StaticBuff));
    } else if (Size >= Reserved) {
        Reserved *= 2;
        Data = static_cast<ElemT*>(Scaleform_Memory_pGlobalHeap->Realloc(Data, Reserved * sizeof(ElemT)));
    }
    Data[Size++] = val;
}
}   // namespace ns_Scaleform_ArrayStaticBuffPOD_PushBack_ShapeMeshProvider

// @f4 0x1421d8f50  Scaleform/render/render_shapedatafloat.h:143
namespace ns_Scaleform_Render_ShapeDataFloatTempl_QuadTo {
// src: PC_PDB_2019 0x1421d8f50 (function name)
// src: PDB 1.10.155 (class, struct and member names and layouts of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (struct, member Capacity)
    struct ArrayDefaultPolicy
    {
        size_t GetCapacity() const { return Capacity; }

        size_t Capacity;
    };

    // src: PDB 1.10.155 (struct template, allocator of plain-data elements)
    template <class T, int StatTag>
    struct AllocatorLH_POD
    {
        static void Construct(T* dest, const T& source) { *dest = source; }
    };

    // src: PDB 1.10.155 (struct template, members Data, Size, Policy; Reserve is a kept out-of-line copy)
    template <class T, class AllocT, class PolicyT>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, size_t newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, size_t newSize)
        {
            size_t oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                    Reserve(pheapAddr, newSize);
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T* Data;
        size_t Size;
        PolicyT Policy;
    };

    // src: PDB 1.10.155 (struct template, PushBack)
    template <class T, class AllocT, class PolicyT>
    struct ArrayData : ArrayDataBase<T, AllocT, PolicyT>
    {
        typedef T ValueType;

        void PushBack(const T& val)
        {
            this->ResizeNoConstruct(this, this->Size + 1);
            AllocT::Construct(this->Data + this->Size - 1, val);
        }
    };

    // src: PDB 1.10.155 (class template, member Data, PushBack)
    template <class ArrayDataT>
    class ArrayBase
    {
    public:
        void PushBack(const typename ArrayDataT::ValueType& val) { Data.PushBack(val); }

        ArrayDataT Data;
    };

    // src: PDB 1.10.155 (class template, array of plain-data elements in the local heap)
    template <class T, int StatTag, class PolicyT>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, StatTag>, PolicyT> >
    {
    };

    namespace Render
    {
        // src: PDB 1.10.155 (class template, member Data; WriteFloat is a kept out-of-line copy)
        template <class ContT>
        class PathDataEncoder
        {
        public:
            PathDataEncoder(ContT& data) : Data(&data) {}

            void WriteChar(char v) { Data->PushBack(unsigned char(v)); }
            void WriteFloat(float v)
            {
                const unsigned char* p = (const unsigned char*)&v;
                Data->PushBack(p[0]);
                Data->PushBack(p[1]);
                Data->PushBack(p[2]);
                Data->PushBack(p[3]);
            }

        private:
            ContT* Data;
        };

        // src: PDB 1.10.155 (class template, members Status, Data, StartX, StartY, LastX, LastY; gaps named by offset)
        template <class ContT>
        class ShapeDataFloatTempl
        {
            enum DataStatus
            {
                Status_EdgeTo = 4
            };

            enum DataTags
            {
                Tag_QuadTo = 4
            };

        public:
            void QuadTo(float cx, float cy, float ax, float ay);

            unsigned char unknown000[0x10];
            DataStatus Status;
            unsigned char unknown014[0x34];
            ContT* Data;
            unsigned char unknown050[4];
            float StartX, StartY;
            float LastX, LastY;
        };

        template <>
        void ShapeDataFloatTempl<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> >::QuadTo(float cx, float cy, float ax, float ay)
        {
            PathDataEncoder<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> > encoder(*Data);
            encoder.WriteChar(Tag_QuadTo);
            encoder.WriteFloat(cx);
            encoder.WriteFloat(cy);
            encoder.WriteFloat(ax);
            encoder.WriteFloat(ay);
            Status = Status_EdgeTo;
            LastX = ax; LastY = ay;
        }
    }
}
}   // namespace ns_Scaleform_Render_ShapeDataFloatTempl_QuadTo

// @f4 0x1421d9050  Scaleform/render/render_shapedatafloat.h:236
namespace ns_Scaleform_Render_ShapeDataFloatTempl_ReadEdge_ArrayLH_POD {
// src: PC_PDB_2019 0x1421d9050
// Scaleform::Render::ShapeDataFloatTempl<Scaleform::ArrayLH_POD<unsigned char, 2,
// Scaleform::ArrayDefaultPolicy> >::ReadEdge(ShapePosInfo*, float*) const,
// from Scaleform/Render/Render_ShapeMeshProvider.cpp.

namespace Scaleform {

typedef size_t        UPInt;
typedef unsigned char UByte;
typedef unsigned char UInt8;
typedef unsigned      UInt32;

// Resize policy of the light-heap arrays. Only the capacity field is stored.
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const { return 4; }
    bool  NeverShrinking() const { return false; }
    UPInt GetCapacity() const { return Capacity; }
    void  SetCapacity(UPInt capacity) { Capacity = capacity; }
private:
    UPInt Capacity;
};

// Light-heap array of plain data: pointer, size, capacity policy.
template<class T, int SID = 0, class SizePolicy = ArrayDefaultPolicy>
class ArrayLH_POD
{
public:
    typedef T ValueType;

    UPInt GetSize() const { return Size; }
    T     ValueAt(UPInt index) const { return pData[index]; }

    T*         pData;
    UPInt      Size;
    SizePolicy Policy;
};

// Light-heap array used for the style tables; only its size matters here.
template<class T>
class ArrayLH
{
public:
    T*    pData;
    UPInt Size;
    ArrayDefaultPolicy Policy;
};

namespace Render {

enum ShapePathType
{
    Shape_NewPath  = 1,
    Shape_NewLayer = 2,
    Shape_EndShape = 0
};

enum PathEdgeType
{
    Edge_LineTo  = 1,
    Edge_QuadTo  = 2,
    Edge_CubicTo = 3,
    Edge_EndPath = 0
};

struct ShapePosInfo
{
    unsigned Pos;
    int StartX, StartY;
    int LastX, LastY;
    unsigned FillBase, StrokeBase;
    unsigned NumFillBits, NumStrokeBits;
    unsigned Fill0, Fill1, Stroke;
    float Sfactor;
    bool Initialized;
};

struct FillStyleType;
struct StrokeStyleType;

struct PathDataPackerTypes
{
};

// Reads the packed path records out of the shape byte container.
template<class ContainerType>
class PathDataDecoder : public PathDataPackerTypes
{
public:
    PathDataDecoder(const ContainerType& data) : pData(&data) {}

    char ReadChar(unsigned pos) const
    {
        return (char)pData->ValueAt(pos);
    }

    float ReadFloat(unsigned pos) const
    {
        float v = 0;
        UInt8* p = (UInt8*)&v;
        p[0] = pData->ValueAt(pos+0);
        p[1] = pData->ValueAt(pos+1);
        p[2] = pData->ValueAt(pos+2);
        p[3] = pData->ValueAt(pos+3);
        return v;
    }

private:
    const ContainerType* pData;
};

// Float-backed shape data. The byte container is owned by the caller and
// referenced through Data; the style tables follow the interface subobject.
template<class ContainerType>
class ShapeDataFloatTempl
{
    enum DataTags
    {
        Tag_NewLayer = 0,
        Tag_NewPath  = 1,
        Tag_MoveTo   = 2,
        Tag_LineTo   = 3,
        Tag_QuadTo   = 4,
        Tag_CubicTo  = 5,
        Tag_EndPath  = 6,
        Tag_EndShape = 7
    };

public:
    virtual PathEdgeType ReadEdge(ShapePosInfo* pos, float* coord) const;

private:
    UPInt      RefCount;
    int        Status;
    int        Unused14;
    ArrayLH<FillStyleType>   Fills;
    ArrayLH<StrokeStyleType> Strokes;
    ContainerType*           Data;
    unsigned   StartingPos;
    float      StartX, StartY;
    float      LastX, LastY;
};

//------------------------------------------------------------------------
template<class ContainerType>
PathEdgeType ShapeDataFloatTempl<ContainerType>::ReadEdge(
    ShapePosInfo* pos, float* coord) const
{
    PathEdgeType ret = Edge_EndPath;
    PathDataDecoder<ContainerType> decoder(*Data);
    char tag = decoder.ReadChar(pos->Pos); ++pos->Pos;
    if (tag != Tag_EndPath)
    {
        ret = Edge_LineTo;
        coord[0] = decoder.ReadFloat(pos->Pos); pos->Pos += 4;
        coord[1] = decoder.ReadFloat(pos->Pos); pos->Pos += 4;
        if (tag == Tag_QuadTo || tag == Tag_CubicTo)
        {
            ret = Edge_QuadTo;
            coord[2] = decoder.ReadFloat(pos->Pos); pos->Pos += 4;
            coord[3] = decoder.ReadFloat(pos->Pos); pos->Pos += 4;
        }
        if (tag == Tag_CubicTo)
        {
            ret = Edge_CubicTo;
            coord[4] = decoder.ReadFloat(pos->Pos); pos->Pos += 4;
            coord[5] = decoder.ReadFloat(pos->Pos); pos->Pos += 4;
        }
    }
    return ret;
}

template class ShapeDataFloatTempl<
    ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> >;

}} // Scaleform::Render
}   // namespace ns_Scaleform_Render_ShapeDataFloatTempl_ReadEdge_ArrayLH_POD

// @f4 0x1421d9400  Scaleform/render/render_shapedatafloat.h:207
namespace ns_Scaleform_Render_ShapeDataFloatTempl_ReadPathInfo_ArrayLH_POD {
// src: PC_PDB_2019 0x1421d9400
// Scaleform::Render::ShapeDataFloatTempl<Scaleform::ArrayLH_POD<unsigned char, 2,
// Scaleform::ArrayDefaultPolicy> >::ReadPathInfo(ShapePosInfo*, float*, unsigned*)
// const, from Scaleform/Render/Render_ShapeMeshProvider.cpp.

namespace Scaleform {

typedef size_t        UPInt;
typedef unsigned char UByte;
typedef unsigned char UInt8;
typedef unsigned      UInt32;

// Resize policy of the light-heap arrays. Only the capacity field is stored.
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const { return 4; }
    bool  NeverShrinking() const { return false; }
    UPInt GetCapacity() const { return Capacity; }
    void  SetCapacity(UPInt capacity) { Capacity = capacity; }
private:
    UPInt Capacity;
};

// Light-heap array of plain data: pointer, size, capacity policy.
template<class T, int SID = 0, class SizePolicy = ArrayDefaultPolicy>
class ArrayLH_POD
{
public:
    typedef T ValueType;

    UPInt GetSize() const { return Size; }
    T     ValueAt(UPInt index) const { return pData[index]; }

    T*         pData;
    UPInt      Size;
    SizePolicy Policy;
};

// Light-heap array used for the style tables; only its size matters here.
template<class T>
class ArrayLH
{
public:
    T*    pData;
    UPInt Size;
    ArrayDefaultPolicy Policy;
};

namespace Render {

enum ShapePathType
{
    Shape_NewPath  = 1,
    Shape_NewLayer = 2,
    Shape_EndShape = 0
};

struct ShapePosInfo
{
    unsigned Pos;
    int StartX, StartY;
    int LastX, LastY;
    unsigned FillBase, StrokeBase;
    unsigned NumFillBits, NumStrokeBits;
    unsigned Fill0, Fill1, Stroke;
    float Sfactor;
    bool Initialized;
};

struct FillStyleType;
struct StrokeStyleType;

struct PathDataPackerTypes
{
};

// Reads the packed path records out of the shape byte container.
template<class ContainerType>
class PathDataDecoder : public PathDataPackerTypes
{
public:
    PathDataDecoder(const ContainerType& data) : pData(&data) {}

    char ReadChar(unsigned pos) const
    {
        return (char)pData->ValueAt(pos);
    }

    float ReadFloat(unsigned pos) const
    {
        float v = 0;
        UInt8* p = (UInt8*)&v;
        p[0] = pData->ValueAt(pos+0);
        p[1] = pData->ValueAt(pos+1);
        p[2] = pData->ValueAt(pos+2);
        p[3] = pData->ValueAt(pos+3);
        return v;
    }

    unsigned ReadUInt30(unsigned pos, unsigned* v) const
    {
        unsigned t = UInt8(pData->ValueAt(pos));
        switch(t & 3)
        {
        case 0:
            *v = t >> 2;
            return 1;

        case 1:
            t  = t >> 2;
            *v = t | (pData->ValueAt(pos+1) << 6);
            return 2;

        case 2:
            t  = t >> 2;
            t  = t | (pData->ValueAt(pos+1) << 6);
            *v = t | (pData->ValueAt(pos+2) << 14);
            return 3;
        }
        t  = t >> 2;
        t  = t | (pData->ValueAt(pos+1) << 6);
        t  = t | (pData->ValueAt(pos+2) << 14);
        *v = t | (pData->ValueAt(pos+3) << 22);
        return 4;
    }

private:
    const ContainerType* pData;
};

// Float-backed shape data. The byte container is owned by the caller and
// referenced through Data; the style tables follow the interface subobject.
template<class ContainerType>
class ShapeDataFloatTempl
{
    enum DataTags
    {
        Tag_NewLayer = 0,
        Tag_NewPath  = 1,
        Tag_MoveTo   = 2,
        Tag_LineTo   = 3,
        Tag_QuadTo   = 4,
        Tag_CubicTo  = 5,
        Tag_EndPath  = 6,
        Tag_EndShape = 7
    };

public:
    virtual ShapePathType ReadPathInfo(ShapePosInfo* pos, float* coord,
                                       unsigned* styles) const;

private:
    UPInt      RefCount;
    int        Status;
    int        Unused14;
    ArrayLH<FillStyleType>   Fills;
    ArrayLH<StrokeStyleType> Strokes;
    ContainerType*           Data;
    unsigned   StartingPos;
    float      StartX, StartY;
    float      LastX, LastY;
};

//------------------------------------------------------------------------
template<class ContainerType>
ShapePathType ShapeDataFloatTempl<ContainerType>::ReadPathInfo(
    ShapePosInfo* pos, float* coord, unsigned* styles) const
{
    if (pos->Pos >= Data->GetSize())
        return Shape_EndShape;

    ShapePathType ret = Shape_NewPath;
    PathDataDecoder<ContainerType> decoder(*Data);
    char tag = decoder.ReadChar(pos->Pos); ++pos->Pos;

    if (tag == Tag_EndShape)
        return Shape_EndShape;

    if (tag == Tag_NewLayer)
    {
        ret = Shape_NewLayer;
        tag = decoder.ReadChar(pos->Pos); ++pos->Pos;
    }

    pos->Pos += decoder.ReadUInt30(pos->Pos, &styles[0]);
    pos->Pos += decoder.ReadUInt30(pos->Pos, &styles[1]);
    pos->Pos += decoder.ReadUInt30(pos->Pos, &styles[2]);
    tag = decoder.ReadChar(pos->Pos); ++pos->Pos;
    coord[0] = decoder.ReadFloat(pos->Pos); pos->Pos += 4;
    coord[1] = decoder.ReadFloat(pos->Pos); pos->Pos += 4;
    return ret;
}

template class ShapeDataFloatTempl<
    ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> >;

}} // Scaleform::Render
}   // namespace ns_Scaleform_Render_ShapeDataFloatTempl_ReadPathInfo_ArrayLH_POD

// @f4 0x1421d9870  Scaleform/render/Render_Primitive.h:178
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_MeshProvider_Release() {
}

// @f4 0x1421d9880  Scaleform/render/Render_Primitive.h:242
namespace ns_Scaleform_Render_MeshProvider_RCImpl_Release {
namespace Scaleform {

class RefCountVImpl {
public:
    virtual ~RefCountVImpl();
    int RefCount;
    void Release();
};

template <class T, int Stat>
class RefCountBase : public RefCountVImpl {
};

namespace Render {

class MeshProvider {
public:
    virtual ~MeshProvider();
    virtual void Release() = 0;
};

class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, 2>, public MeshProvider {
public:
    virtual void Release();
};

// src: PC_PDB_2019 0x1421d9880
void MeshProvider_RCImpl::Release() {
    RefCountVImpl::Release();
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_MeshProvider_RCImpl_Release

// @f4 0x1421d9890  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_uchar_AllocatorLH_POD {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421d9890
template <>
void ArrayDataBase<unsigned char, AllocatorLH_POD<unsigned char, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH_POD<unsigned char, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (unsigned char*)Allocator::Realloc(Data, sizeof(unsigned char) * newCapacity);
        } else {
            Data = (unsigned char*)Allocator::Alloc(pheapAddr, sizeof(unsigned char) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_uchar_AllocatorLH_POD

// @f4 0x1421d9930  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_uint_AllocatorLH_POD {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421d9930
template <>
void ArrayDataBase<unsigned int, AllocatorLH_POD<unsigned int, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH_POD<unsigned int, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (unsigned int*)Allocator::Realloc(Data, sizeof(unsigned int) * newCapacity);
        } else {
            Data = (unsigned int*)Allocator::Alloc(pheapAddr, sizeof(unsigned int) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_uint_AllocatorLH_POD

// @f4 0x1421d99d0  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_ShapeMeshProvider {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
namespace Render {
class ShapeMeshProvider
{
public:
    enum I9gType : int;

    struct DrawLayerType
    {
        unsigned int StartPos;
        unsigned int StartFill;
        unsigned int FillCount;
        unsigned int StrokeStyle;
        Scaleform::Render::ShapeMeshProvider::I9gType Image9GridType;
    };
};
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421d99d0
template <>
void ArrayDataBase<Scaleform::Render::ShapeMeshProvider::DrawLayerType, AllocatorLH_POD<Scaleform::Render::ShapeMeshProvider::DrawLayerType, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH_POD<Scaleform::Render::ShapeMeshProvider::DrawLayerType, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::Render::ShapeMeshProvider::DrawLayerType*)Allocator::Realloc(Data, sizeof(Scaleform::Render::ShapeMeshProvider::DrawLayerType) * newCapacity);
        } else {
            Data = (Scaleform::Render::ShapeMeshProvider::DrawLayerType*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Render::ShapeMeshProvider::DrawLayerType) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_ShapeMeshProvider

// @f4 0x1421d9a70  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_Render_StrokeStyleType {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
template <class C>
class Ptr
{
    C* pObject;
};

namespace Render {
struct ComplexFill;

struct DashArray;

struct StrokeStyleType
{
    float Width;
    float Units;
    unsigned int Flags;
    float Miter;
    unsigned long Color;
    Scaleform::Ptr<Scaleform::Render::ComplexFill> pFill;
    Scaleform::Ptr<Scaleform::Render::DashArray> pDashes;
};
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421d9a70
template <>
void ArrayDataBase<Scaleform::Render::StrokeStyleType, AllocatorLH<Scaleform::Render::StrokeStyleType, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::Render::StrokeStyleType, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::Render::StrokeStyleType*)Allocator::Realloc(Data, sizeof(Scaleform::Render::StrokeStyleType) * newCapacity);
        } else {
            Data = (Scaleform::Render::StrokeStyleType*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Render::StrokeStyleType) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_Render_StrokeStyleType

// @f4 0x1421d9b20  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_uchar_AllocatorLH_POD {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;


    template<class T, int SID>
    struct AllocatorLH_POD
    {
        static void Construct(void* p, const T& source)
        {
            *p = source;
        }

        static void ConstructArray(void*, UPInt)
        {
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1421d9b20
        void Resize(UPInt newSize)
        {
            UPInt oldSize = this->Size;
            BaseType::ResizeNoConstruct(this, newSize);
            if (newSize > oldSize)
                Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
        }
    };

    template void ArrayData<unsigned char, AllocatorLH_POD<unsigned char, 2>, ArrayDefaultPolicy>::Resize(UPInt newSize);
}
}   // namespace ns_Scaleform_ArrayData_Resize_uchar_AllocatorLH_POD

// @f4 0x1421d9ba0  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_uint {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;


    template<class T, int SID>
    struct AllocatorLH_POD
    {
        static void Construct(void* p, const T& source)
        {
            *p = source;
        }

        static void ConstructArray(void*, UPInt)
        {
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1421d9ba0
        void Resize(UPInt newSize)
        {
            UPInt oldSize = this->Size;
            BaseType::ResizeNoConstruct(this, newSize);
            if (newSize > oldSize)
                Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
        }
    };

    template void ArrayData<unsigned int, AllocatorLH_POD<unsigned int, 2>, ArrayDefaultPolicy>::Resize(UPInt newSize);
}
}   // namespace ns_Scaleform_ArrayData_Resize_uint

// @f4 0x1421d9c20  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_ShapeMeshProvider {
namespace Scaleform {

template<class T, int N> struct AllocatorLH_POD {};
struct ArrayDefaultPolicy { uint64_t Capacity; };

namespace Render {
namespace ShapeMeshProvider {
struct DrawLayerType { uint32_t a; uint32_t b; };
}
}

template<class T, class A, class P>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, uint64_t newCapacity) throw();
    void ResizeNoConstruct(const void* pheapAddr, uint64_t newSize) throw()
    {
        if (newSize < Size)
        {
            if (newSize < (Policy.Capacity >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.Capacity)
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
    T* Data;
    uint64_t Size;
    P Policy;
};

template<class T, class A, class P>
struct ArrayData : ArrayDataBase<T, A, P>
{
    void Resize(uint64_t newSize);
};

// src: PC_PDB_2019 0x1421d9c20
template<>
void ArrayData<Render::ShapeMeshProvider::DrawLayerType, AllocatorLH_POD<Render::ShapeMeshProvider::DrawLayerType, 2>, ArrayDefaultPolicy>::Resize(uint64_t newSize)
{
    ResizeNoConstruct(this, newSize);
}

}
}   // namespace ns_Scaleform_ArrayData_Resize_ShapeMeshProvider

// @f4 0x1421d9ca0  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_Render_FillStyleType {
struct FillStyleType
{
    uint8_t unknown000[0x8];
    void* pFill;
};

struct Object
{
    FillStyleType* elements;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_Render_FillStyleType(Object* object, Object* other, uint64_t count);

void Scaleform_ArrayData_Resize_Render_FillStyleType(Object* object, uint64_t newSize)
{
    uint64_t oldCount = object->count;
    Scaleform_ArrayDataBase_ResizeNoConstruct_Render_FillStyleType(object, object, newSize);
    if (newSize > oldCount)
    {
        FillStyleType* element = object->elements + oldCount;
        uint64_t remaining = newSize - oldCount;
        for (; remaining != 0; --remaining)
        {
            if (element)
                element->pFill = nullptr;
            ++element;
        }
    }
}
}   // namespace ns_Scaleform_ArrayData_Resize_Render_FillStyleType

// @f4 0x1421d9d10  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_Render_StrokeStyleType {
struct StrokeStyleType
{
    uint8_t unknown000[0x18];
    uint64_t pFill;
    uint64_t pDashes;
};

struct ElementArray
{
    StrokeStyleType* elements;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_Render_StrokeStyleType(ElementArray* array, ElementArray* other, uint64_t count);

void Scaleform_ArrayData_Resize_Render_StrokeStyleType(ElementArray* array, uint64_t newSize)
{
    uint64_t oldCount = array->count;
    Scaleform_ArrayDataBase_ResizeNoConstruct_Render_StrokeStyleType(array, array, newSize);
    if (newSize <= oldCount)
        return;
    StrokeStyleType* element = array->elements + oldCount;
    uint64_t remaining = newSize - oldCount;
    while (remaining != 0)
    {
        if (element)
        {
            element->pFill = 0;
            element->pDashes = 0;
        }
        ++element;
        --remaining;
    }
}
}   // namespace ns_Scaleform_ArrayData_Resize_Render_StrokeStyleType

// @f4 0x1421d9d80  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_uchar_AllocatorLH_POD {
extern "C" void Scaleform_ArrayDataBase_Reserve_uchar_AllocatorLH_POD(ArrData* self, void* heap, uint64_t newCap);

void target(ArrData* self, void* pheapAddr, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            Scaleform_ArrayDataBase_Reserve_uchar_AllocatorLH_POD(self, pheapAddr, newSize);
        }
    } else if (newSize > self->cap) {
        Scaleform_ArrayDataBase_Reserve_uchar_AllocatorLH_POD(self, pheapAddr, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_uchar_AllocatorLH_POD

// @f4 0x1421d9de0  Scaleform/kernel/sf_array.h:176
extern "C" void Scaleform_ArrayDataBase_Reserve_uint(ArrData* self, void* heap, uint64_t newCap);

void target(ArrData* self, void* heap, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            Scaleform_ArrayDataBase_Reserve_uint(self, heap, newSize);
        }
    } else if (newSize > self->cap) {
        Scaleform_ArrayDataBase_Reserve_uint(self, heap, newSize + (newSize >> 2));
    }
    self->size = newSize;
}

// @f4 0x1421d9e40  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_ShapeMeshProvider {
extern "C" void Scaleform_ArrayDataBase_Reserve_ShapeMeshProvider(ArrData* self, void* heap, uint64_t newCap);

void target(ArrData* self, void* pheapAddr, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            Scaleform_ArrayDataBase_Reserve_ShapeMeshProvider(self, pheapAddr, newSize);
        }
    } else if (newSize > self->cap) {
        Scaleform_ArrayDataBase_Reserve_ShapeMeshProvider(self, pheapAddr, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_ShapeMeshProvider

// @f4 0x1421d9f60  Scaleform/render/Render_ShapeMeshProvider.cpp:156
namespace ns_Scaleform_Render_MorphInterpolator_Rewind {
struct MorphInterpolator;

struct MorphInterpolator
{
    uint8_t pad0[0x24];
    int m24; // +0x24
    int m28; // +0x28
    int m2c; // +0x2c
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
    int m40; // +0x40
    int m44; // +0x44
    int m48; // +0x48
    int m4c; // +0x4c
    int m50; // +0x50
    int m54; // +0x54
    int m58; // +0x58
    int m5c; // +0x5c
    int m60; // +0x60
    int m64; // +0x64
    int m68; // +0x68
    int m6c; // +0x6c
    int m70; // +0x70
    int m74; // +0x74
    int m78; // +0x78
    int m7c; // +0x7c
    int m80; // +0x80
    int m84; // +0x84
    int m88; // +0x88
    int m8c; // +0x8c
    int m90; // +0x90
};


int Scaleform_Render_MorphInterpolator_Rewind(MorphInterpolator* apArg1)
{
    apArg1->m24 = apArg1->m5c;
    apArg1->m28 = apArg1->m60;
    apArg1->m2c = apArg1->m64;
    apArg1->m30 = apArg1->m68;
    apArg1->m34 = apArg1->m6c;
    apArg1->m38 = apArg1->m70;
    apArg1->m3c = apArg1->m74;
    apArg1->m40 = apArg1->m78;
    apArg1->m44 = apArg1->m7c;
    apArg1->m48 = apArg1->m80;
    apArg1->m4c = apArg1->m84;
    apArg1->m50 = apArg1->m88;
    apArg1->m54 = apArg1->m8c;
    apArg1->m58 = apArg1->m90;
    return apArg1->m90;
}
}   // namespace ns_Scaleform_Render_MorphInterpolator_Rewind

// @f4 0x1421d9fd0  Scaleform/render/render_containers.h:1339
namespace ns_Scaleform_Render_BitSet_Set {
struct BitSet {
    uint32_t size;
    uint32_t* bits;
    void Set(uint32_t index);
};

void Scaleform_Render_BitSet_resize(BitSet* set, uint32_t newSize);

void BitSet::Set(uint32_t bit)
{
    if (bit >= size)
        Scaleform_Render_BitSet_resize(this, bit + 1);

    uint32_t* word = &bits[bit >> 5];
    *word |= 1u << (bit & 0x1f);
}
}   // namespace ns_Scaleform_Render_BitSet_Set

// @f4 0x1421da280  Scaleform/render/Render_Matrix2x4.h:1117
namespace ns_Scaleform_Render_Matrix2x4_float_SetRectToParl {
namespace Scaleform { namespace Render
{
    template<typename T>
    class Matrix2x4Data
    {
    public:
        T M[2][4];
    };

    template<typename T>
    class Matrix2x4 : public Matrix2x4Data<T>
    {
    public:
        Matrix2x4& SetParlToParl(const T* srcParl, const T* dstParl);

        // The rectangle as a parallelogram: its corners (x1,y1), (x2,y1) and (x2,y2).
        // src: PC_PDB_2019 0x1421da280
        Matrix2x4& SetRectToParl(T x1, T y1, T x2, T y2, const T* parl)
        {
            T src[6] = { x1, y1, x2, y1, x2, y2 };
            return SetParlToParl(src, parl);
        }
    };

    template Matrix2x4<float>& Matrix2x4<float>::SetRectToParl(float x1, float y1, float x2, float y2, const float* parl);
} }
}   // namespace ns_Scaleform_Render_Matrix2x4_float_SetRectToParl

// @f4 0x1421da320  Scaleform/render/Render_ShapeMeshProvider.cpp:144
namespace ns_Scaleform_Render_MorphInterpolator_SkipPathData {
// virtual void Scaleform::Render::MorphInterpolator::SkipPathData(Scaleform::Render::ShapePosInfo* pos1) const
// src: PC_PDB_2019 0x1421da320
namespace Scaleform { namespace Render {

struct ShapePosInfo;

class ShapeDataInterface
{
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4();
    virtual void V5(); virtual void V6(); virtual void V7(); virtual void V8(); virtual void V9();
    virtual void SkipPathData(ShapePosInfo* pos) const;
};

class MorphShapeData
{
public:
    char pad[0x48];
    ShapeDataInterface Shape1;
    char pad2[0xb0 - 0x50];
    ShapeDataInterface Shape2;
};

class MorphInterpolator : public ShapeDataInterface
{
public:
    char pad[8];
    ShapeDataInterface* pShape;
    MorphShapeData* pMorph;
    unsigned int pad2;
    ShapePosInfo* Pos2() const { return (ShapePosInfo*)((char*)this + 0x24); }
    virtual void SkipPathData(ShapePosInfo* pos1) const;
};

// src: PC_PDB_2019 0x1421da320
void MorphInterpolator::SkipPathData(ShapePosInfo* pos1) const
{
    if (pMorph == 0)
    {
        pShape->SkipPathData(pos1);
        return;
    }
    pMorph->Shape1.SkipPathData(pos1);
    pMorph->Shape2.SkipPathData(Pos2());
}

}}
}   // namespace ns_Scaleform_Render_MorphInterpolator_SkipPathData

// @f4 0x1421da370  Scaleform/render/render_shapedatafloat.h:99
namespace ns_Scaleform_Render_ShapeDataFloatTempl_StartLayer_ArrayLH_POD {
struct Object {
    char* data;
    uint64_t count;
    uint64_t capacity;
};

struct Owner {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t dirty;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    Object* buffer;
};
void Scaleform_ArrayDataBase_Reserve_uchar_AllocatorLH_POD(void*,void*,uint64_t);

void Scaleform_Render_ShapeDataFloatTempl_StartLayer(Owner* owner)
{
    uint64_t newCount = owner->buffer->count + 1;
    Object* buffer = owner->buffer;

    if (newCount < buffer->count) {
        if (newCount < buffer->capacity / 2)
            Scaleform_ArrayDataBase_Reserve_uchar_AllocatorLH_POD(buffer, buffer, newCount);
    } else if (newCount > buffer->capacity) {
        Scaleform_ArrayDataBase_Reserve_uchar_AllocatorLH_POD(buffer, buffer, newCount + newCount / 4);
    }

    char* data = buffer->data;
    buffer->count = newCount;
    data[newCount - 1] = 0;
    owner->dirty = 1;
}
}   // namespace ns_Scaleform_Render_ShapeDataFloatTempl_StartLayer_ArrayLH_POD

// @f4 0x1421da3f0  Scaleform/render/render_shapedatafloat.h:107
namespace ns_Scaleform_Render_ShapeDataFloatTempl_StartPath_ArrayLH_POD {
namespace Scaleform
{

struct ArrayDefaultPolicy
{
    size_t Capacity;
    size_t GetMinCapacity() const { return Capacity >> 1; }
    size_t GetCapacity() const { return Capacity; }
};

template <typename T, int SID>
struct AllocatorLH_POD
{
};

template <typename T, typename Allocator, typename SizePolicy>
class ArrayDataBase
{
public:
    T* Data;
    size_t Size;
    SizePolicy Policy;

    void Reserve(const void* pheapAddr, size_t newCapacity);

    T* ResizeNoConstruct(const void* pheapAddr, size_t newSize)
    {
        size_t oldSize = Size;
        if (newSize < oldSize)
        {
            if (newSize < Policy.GetMinCapacity())
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        T* data = Data;
        Size = newSize;
        return data;
    }
};

template <typename T, unsigned int SID, typename SizePolicy>
class ArrayLH_POD
{
public:
    ArrayDataBase<T, AllocatorLH_POD<T, SID>, SizePolicy> Data;

    void PushBack(const T& val)
    {
        size_t newSize = Data.Size + 1;
        T* elements = Data.ResizeNoConstruct(this, newSize);
        elements[newSize - 1] = val;
    }
};

namespace Render
{

struct FillStyleType;
struct StrokeStyleType;

template <typename ContainerType>
class PathDataEncoder
{
public:
    ContainerType* Data;

    PathDataEncoder(ContainerType* data) : Data(data) {}

    void WriteUInt8(unsigned char v) { Data->PushBack(v); }
    unsigned int WriteUInt30(unsigned int v);
};

class ShapeDataInterface
{
public:
    void* vftable;
    size_t refCount;
};

template <typename ContainerType>
class ShapeDataFloatTempl : public ShapeDataInterface
{
public:
    enum DataStatus
    {
        Status_Clean = 0,
        Status_Layer = 1,
        Status_Path = 2
    };

    DataStatus Status;
    ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> Fills;
    ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> Strokes;
    ContainerType* Data;
    unsigned int StartingPos;
    float StartX;
    float StartY;
    float LastX;
    float LastY;

    void StartLayer();
    void StartPath(unsigned int leftStyle, unsigned int rightStyle, unsigned int strokeStyle);
};

} // namespace Render
} // namespace Scaleform

// src: PC_PDB_2019 0x1421da3f0
void Scaleform::Render::ShapeDataFloatTempl<Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy> >::StartPath(
    unsigned int leftStyle, unsigned int rightStyle, unsigned int strokeStyle)
{
    ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy>* data = Data;
    PathDataEncoder<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> > encoder(data);
    if (Status == Status_Clean)
        StartLayer();

    data->PushBack(1);
    encoder.WriteUInt30(leftStyle);
    encoder.WriteUInt30(rightStyle);
    encoder.WriteUInt30(strokeStyle);
    Status = Status_Path;
}
}   // namespace ns_Scaleform_Render_ShapeDataFloatTempl_StartPath_ArrayLH_POD

// @f4 0x1421da550  Scaleform/render/Render_ShapeMeshProvider.h:57
namespace ns_Scaleform_Render_TransformerWrapper_Transform_Scale9GridInfo {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void Scaleform_Render_Scale9GridInfo_Transform(void*);

void Scaleform_Render_TransformerWrapper_Transform_Scale9GridInfo(Object* apArg1)
{
    Scaleform_Render_Scale9GridInfo_Transform(apArg1->m8);
}
}   // namespace ns_Scaleform_Render_TransformerWrapper_Transform_Scale9GridInfo

// @f4 0x1421da560  Scaleform/render/Render_ShapeMeshProvider.h:57
void Scaleform_Render_TransformerWrapper_Transform_Matrix2x4(int64_t self,float *x,float *y)
{
  float value1;
  float value2;
  float *value3;

  value3 = *(float **)(self + 8);
  value1 = *x;
  value2 = *y;
  *x = value2 * value3[1] + value1 * *value3 + value3[3];
  *y = value2 * value3[5] + value1 * value3[4] + value3[7];
  return;
}

// @f4 0x1421da5b0  Scaleform/kernel/sf_array.h:480
// A view over a byte table: the table pointer sits at offset 0.
class ByteTable {
public:
    unsigned char Scaleform_ArrayBase_ValueAt_AllocatorLH_POD(size_t index);

    unsigned char* entries;
};

// Returns the byte at the given index in the table.
unsigned char ByteTable::Scaleform_ArrayBase_ValueAt_AllocatorLH_POD(size_t index)
{
    return entries[index];
}

// @f4 0x1421da5c0  Scaleform/render/render_pathdatapacker.h:207
namespace ns_Scaleform_Render_PathDataEncoder_WriteChar_ArrayLH_POD {
namespace Scaleform {

struct ArrayDefaultPolicy {
    unsigned __int64 capacity;  // +0
};

template<class T, class P>
struct ArrayDataBase {
    T* data;                 // +0
    unsigned __int64 size;   // +8
    P policy;                // +0x10
};

template<class T, int N, class P>
struct ArrayLH_POD {
    ArrayDataBase<T, P> Data;  // +0
};

namespace Render {

template<class T>
struct PathDataEncoder {
    T* Data;  // +0
    void WriteChar(char v);
};

}  // namespace Render
}  // namespace Scaleform

extern "C" void Scaleform_ArrayDataBase_Reserve_uchar_AllocatorLH_POD(void* dataArray, void* owner, unsigned __int64 newCapacity);

// src: PC_PDB_2019 0x1421da5c0
void Scaleform::Render::PathDataEncoder<
    Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy>
>::WriteChar(char v) {
    Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy>* data = Data;
    unsigned __int64 newSize = data->Data.size + 1;
    std::atomic_signal_fence(std::memory_order_seq_cst);

    if (newSize < data->Data.size) {
        if (newSize < (data->Data.policy.capacity >> 1))
            Scaleform_ArrayDataBase_Reserve_uchar_AllocatorLH_POD(&data->Data, data, newSize);
    } else {
        if (newSize > data->Data.policy.capacity)
            Scaleform_ArrayDataBase_Reserve_uchar_AllocatorLH_POD(&data->Data, data, newSize + (newSize >> 2));
    }

    unsigned char* buffer = data->Data.data;
    data->Data.size = newSize;
    buffer[newSize - 1] = (unsigned char)v;
}
}   // namespace ns_Scaleform_Render_PathDataEncoder_WriteChar_ArrayLH_POD

// @f4 0x1421da630  Scaleform/render/render_pathdatapacker.h:333
namespace ns_Scaleform_Render_PathDataEncoder_WriteFloat_ArrayLH_POD {
// src: PC_PDB_2019 0x1421da630 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, base classes, template arguments, helpers)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, GetCapacity)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 GetCapacity() const { return Capacity; }

        unsigned __int64 Capacity;
    };

    template <int Id>
    class AllocatorBaseLH
    {
    };

    // src: PDB 1.10.155 (Construct)
    template <class T>
    class ConstructorPOD
    {
    public:
        static void Construct(void* place, const T& value) { *static_cast<T*>(place) = value; }
    };

    // src: PDB 1.10.155 (bases)
    template <class T, int Id>
    struct AllocatorLH_POD : AllocatorBaseLH<Id>, ConstructorPOD<T>
    {
    };

    // src: PDB 1.10.155 (members, Reserve, ResizeNoConstruct)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        void Reserve(const void* owner, unsigned __int64 capacity);

        // grows by a quarter, gives memory back once under half full
        void ResizeNoConstruct(const void* owner, unsigned __int64 newCount)
        {
            const unsigned __int64 current = Size;
            if (newCount < current)
            {
                if (newCount < (Policy.GetCapacity() >> 1))
                {
                    Reserve(owner, newCount);
                }
            }
            else if (newCount > Policy.GetCapacity())
            {
                Reserve(owner, newCount + (newCount >> 2));
            }
            Size = newCount;
        }

        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (base, ValueType, PushBack)
    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
        typedef T ValueType;

        void PushBack(const T& item)
        {
            this->ResizeNoConstruct(this, this->Size + 1);
            Allocation::Construct(this->Data + this->Size - 1, item);
        }
    };

    // src: PDB 1.10.155 (member, PushBack)
    template <class Storage>
    class ArrayBase
    {
    public:
        typedef typename Storage::ValueType ValueType;

        void PushBack(const ValueType& item) { Data.PushBack(item); }

        Storage Data;
    };

    // src: PDB 1.10.155 (base)
    template <class T, int Id, class Sizing = ArrayDefaultPolicy>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, Id>, Sizing> >
    {
    };

    namespace Render
    {
        struct PathDataPackerTypes
        {
        };

        template <class Container> class PathDataEncoder;

        // src: PDB 1.10.155 (base, member, WriteFloat)
        template <>
        class PathDataEncoder<ArrayLH_POD<unsigned char, 2> > : public PathDataPackerTypes
        {
        public:
            void WriteFloat(float v);

            ArrayLH_POD<unsigned char, 2>* Data;
        };

        void PathDataEncoder<ArrayLH_POD<unsigned char, 2> >::WriteFloat(float v)
        {
            // the float goes out as its four raw bytes, in memory order
            const unsigned char* bytes = reinterpret_cast<const unsigned char*>(&v);
            Data->PushBack(bytes[0]);
            Data->PushBack(bytes[1]);
            Data->PushBack(bytes[2]);
            Data->PushBack(bytes[3]);
        }
    }
}
}   // namespace ns_Scaleform_Render_PathDataEncoder_WriteFloat_ArrayLH_POD

// @f4 0x1421da790  Scaleform/render/render_pathdatapacker.h:419
namespace ns_Scaleform_Render_PathDataEncoder_WriteUInt30_ArrayLH_POD {
namespace Scaleform {
struct ArrayDefaultPolicy {
  size_t Capacity;
};
template <int Stat> struct AllocatorBaseLH {};
template <class T> struct ConstructorPOD {
  static void Construct(void *dst, const T &val) {
    *static_cast<T *>(dst) = val;
  }
};
template <class T, int Stat>
struct AllocatorLH_POD : AllocatorBaseLH<Stat>, ConstructorPOD<T> {};
template <class T, class Allocator, class SizePolicy> struct ArrayDataBase {
public:
  T *Data;
  size_t Size;
  SizePolicy Policy;
  size_t GetSize() const { return Size; }
  void Reserve(const void *, size_t);
  void ResizeNoConstruct(const void *heap, size_t newSize) {
    if (newSize < Size) {
      if (newSize < (Policy.Capacity >> 1))
        Reserve(heap, newSize);
    } else if (newSize > Policy.Capacity) {
      Reserve(heap, newSize + (newSize >> 2));
    }
    Size = newSize;
  }
};
template <class T, class Allocator, class Policy>
struct ArrayData : ArrayDataBase<T, Allocator, Policy> {
  typedef T ValueType;
  void PushBack(const T &val) {
    this->ResizeNoConstruct(this, this->GetSize() + 1);
    T *const &data = this->Data;
    Allocator::Construct(&data[this->GetSize() - 1], val);
  }
};
template <class D> class ArrayBase {
  D Data;

public:
  void PushBack(const typename D::ValueType &val) { Data.PushBack(val); }
};
template <class T, int Stat, class Policy>
class ArrayLH_POD
    : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, Stat>, Policy>> {};
namespace Render {
template <class Container> class PathDataEncoder {
  Container *Data;

public:
  unsigned WriteUInt30(unsigned);
};
typedef ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> PathBytes;
template <>
// src: PC_PDB_2019 0x1421da790
unsigned PathDataEncoder<PathBytes>::WriteUInt30(unsigned v) {
  if (v <= 0x3fu) {
    Data->PushBack(static_cast<unsigned char>(v << 2));
    return 1;
  }
  if (v <= 0x3fffu) {
    Data->PushBack(static_cast<unsigned char>((v << 2) | 1));
    Data->PushBack(static_cast<unsigned char>(v >> 6));
    return 2;
  }
  if (v <= 0x3fffffu) {
    Data->PushBack(static_cast<unsigned char>((v << 2) | 2));
    Data->PushBack(static_cast<unsigned char>(v >> 6));
    Data->PushBack(static_cast<unsigned char>(v >> 14));
    return 3;
  }
  Data->PushBack(static_cast<unsigned char>((v << 2) | 3));
  Data->PushBack(static_cast<unsigned char>(v >> 6));
  Data->PushBack(static_cast<unsigned char>(v >> 14));
  Data->PushBack(static_cast<unsigned char>(v >> 22));
  return 4;
}
} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_PathDataEncoder_WriteUInt30_ArrayLH_POD

// @f4 0x1421dbe30  Scaleform/render/Render_ShapeMeshProvider.cpp:977
namespace ns_Scaleform_Render_ShapeMeshProvider_addStroke {
namespace Scaleform {
namespace Render {
struct ToleranceParams;
class TransformerBase;
class TessBase {
public:
  virtual ~TessBase();
  virtual void Clear();
  virtual float GetLastX() const;
  virtual float GetLastY() const;
  virtual void AddVertex(float, float);
  virtual void ClosePath();
  virtual void FinalizePath(unsigned, unsigned, bool, bool);
};
struct StrokeSorter {
  struct VertexType {
    float x, y, Dist;
    unsigned char segType;
    bool snapX, snapY;
  };
  struct PathType {
    unsigned start, numVer;
  };
  template <class T> struct Pages {
    void *pHeap;
    unsigned long long size, numPages, maxPages;
    T **pages;
    const T &operator[](unsigned long long i) const {
      return pages[i >> 4][i & 15];
    }
  };
  char sourceAndSortedPaths[120];
  Pages<VertexType> OutVertices;
  Pages<PathType> OutPaths;
  const VertexType &GetVertex(unsigned path, unsigned index) const {
    const PathType &p = OutPaths[path];
    unsigned n = p.numVer & 0xfffffff;
    if (index >= n)
      index -= n;
    return OutVertices[p.start + index];
  }
};
class Stroker : public TessBase { public: void GenerateStroke(TessBase*); };
struct MeshGenerator {
  char generatorState[0xa0];
  TessBase tess;
  char tessellationState[0x560];
  Stroker stroker;
  char strokeState[0x50];
  StrokeSorter mStrokeSorter;
};
void TessellateCubicCurve(TessBase *, const ToleranceParams &, float, float,
                          float, float, float, float);
void TessellateQuadCurve(TessBase *, const ToleranceParams *, float, float,
                         float, float);
class ShapeMeshProvider {
  void addToStrokeSorter(MeshGenerator *, const ToleranceParams &,
                         const TransformerBase *, unsigned, unsigned, float,
                         float);
  void addStroke(MeshGenerator *, const ToleranceParams &,
                 const TransformerBase *, unsigned, unsigned, float, float);
};
// src: PC_PDB_2019 0x1421dbe30
void ShapeMeshProvider::addStroke(MeshGenerator *gen,
                                  const ToleranceParams &param,
                                  const TransformerBase *tr, unsigned startPos,
                                  unsigned strokeStyleIdx, float snapOffset,
                                  float morphRatio) {
  addToStrokeSorter(gen, param, tr, startPos, strokeStyleIdx, snapOffset,
                    morphRatio);
  Stroker *stroker = &gen->stroker;
  stroker->Clear();
  StrokeSorter &sorter = gen->mStrokeSorter;
  for (unsigned i = 0; i < unsigned(sorter.OutPaths.size); ++i) {
    unsigned n = sorter.OutPaths[i].numVer & 0xfffffff;
    for (unsigned j = 0; j < n;) {
      const StrokeSorter::VertexType &v = sorter.GetVertex(i, j++);
      switch (v.segType) {
      case 1:
        stroker->AddVertex(v.x, v.y);
        break;
      case 2: {
        const StrokeSorter::VertexType &end = sorter.GetVertex(i, j++);
        TessellateQuadCurve(stroker, &param, v.x, v.y, end.x, end.y);
        break;
      }
      case 3: {
        const StrokeSorter::VertexType &control = sorter.GetVertex(i, j++);
        const StrokeSorter::VertexType &end = sorter.GetVertex(i, j++);
        TessellateCubicCurve(stroker, param, v.x, v.y, control.x, control.y,
                             end.x, end.y);
        break;
      }
      }
    }
    stroker->GenerateStroke(&gen->tess);
  }
}
} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_ShapeMeshProvider_addStroke

// @f4 0x1421dc090  Scaleform/render/Render_ShapeMeshProvider.cpp:932
namespace ns_Scaleform_Render_ShapeMeshProvider_addStroke_TessBase {
namespace Scaleform {
namespace Render {
struct ToleranceParams;
class TransformerBase;
class TessBase {
public:
  virtual ~TessBase();
  virtual void Clear() = 0;
  virtual float GetLastX() const = 0;
  virtual float GetLastY() const = 0;
  virtual void AddVertex(float, float) = 0;
  virtual void ClosePath() = 0;
  virtual void FinalizePath(unsigned, unsigned, bool, bool) = 0;
};
struct StrokeSorter {
  struct VertexType {
    float x, y, Dist;
    unsigned char segType;
    bool snapX, snapY;
  };
  struct PathType {
    unsigned start, numVer;
  };
  template <class T> struct Pages {
    void *pHeap;
    unsigned long long size, numPages, maxPages;
    T **pages;
    const T &operator[](unsigned long long i) const {
      return pages[i >> 4][i & 15];
    }
  };
  char sourceAndSortedPaths[120];
  Pages<VertexType> OutVertices;
  Pages<PathType> OutPaths;
  const VertexType &GetVertex(unsigned path, unsigned index) const {
    const PathType &p = OutPaths[path];
    unsigned n = p.numVer & 0xfffffff;
    if (index >= n)
      index -= n;
    return OutVertices[p.start + index];
  }
};
struct MeshGenerator {
  char tessellationState[0x660];
  StrokeSorter mStrokeSorter;
};
void TessellateCubicCurve(TessBase *, const ToleranceParams &, float, float,
                          float, float, float, float);
void TessellateQuadCurve(TessBase *, const ToleranceParams *, float, float,
                         float, float);
class ShapeMeshProvider {
  void addToStrokeSorter(MeshGenerator *, const ToleranceParams &,
                         const TransformerBase *, unsigned, unsigned, float,
                         float);
  void addStroke(MeshGenerator *, TessBase *, const ToleranceParams &,
                 const TransformerBase *, unsigned, unsigned, float, float);
};
// src: PC_PDB_2019 0x1421dc090
void ShapeMeshProvider::addStroke(MeshGenerator *gen, TessBase *stroker,
                                  const ToleranceParams &param,
                                  const TransformerBase *tr, unsigned startPos,
                                  unsigned strokeStyleIdx, float snapOffset,
                                  float morphRatio) {
  addToStrokeSorter(gen, param, tr, startPos, strokeStyleIdx, snapOffset,
                    morphRatio);
  stroker->Clear();
  StrokeSorter &sorter = gen->mStrokeSorter;
  for (unsigned i = 0; i < unsigned(sorter.OutPaths.size); ++i) {
    unsigned n = sorter.OutPaths[i].numVer & 0xfffffff;
    for (unsigned j = 0; j < n;) {
      const StrokeSorter::VertexType &v = sorter.GetVertex(i, j++);
      switch (v.segType) {
      case 1:
        stroker->AddVertex(v.x, v.y);
        break;
      case 2: {
        const StrokeSorter::VertexType &end = sorter.GetVertex(i, j++);
        TessellateQuadCurve(stroker, &param, v.x, v.y, end.x, end.y);
        break;
      }
      case 3: {
        const StrokeSorter::VertexType &control = sorter.GetVertex(i, j++);
        const StrokeSorter::VertexType &end = sorter.GetVertex(i, j++);
        TessellateCubicCurve(stroker, param, v.x, v.y, control.x, control.y,
                             end.x, end.y);
        break;
      }
      }
    }
    stroker->FinalizePath(0, 0, false, false);
  }
}
} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_ShapeMeshProvider_addStroke_TessBase

// @f4 0x1421de410  Scaleform/render/Render_ShapeMeshProvider.cpp:711
namespace ns_Scaleform_Render_fillStyleIsComplex {
struct ShapeDataInterface
{
    virtual void unk00();
    virtual void IsEmpty();
    virtual void GetFillStyleCount();
    virtual void GetStrokeStyleCount();
    virtual void GetFillStyle(int flag, void* out);
};

void Scaleform_RefCountImpl_Release(void* ptr);

bool Scaleform_Render_fillStyleIsComplex(ShapeDataInterface* shape, unsigned int style)
{
    if (style != 0)
    {
        struct Holder
        {
            void* unk00;
            void* ptr;
        };

        Holder f;
        f.ptr = 0;
        shape->GetFillStyle(style, &f);

        void* ptr = f.ptr;
        bool result = ptr != 0;
        if (ptr != 0)
            Scaleform_RefCountImpl_Release(ptr);
        return result;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_fillStyleIsComplex

// @f4 0x1421deb70  Scaleform/render/Render_ShapeMeshProvider.cpp:698
namespace ns_Scaleform_Render_ShapeMeshProvider_perceiveImage9GridLayers {
struct DrawLayerType {
    uint32_t StartPos;
    uint32_t StartFill;
    uint32_t FillCount;
    uint32_t StrokeStyle;
    uint32_t Image9GridType;
};

struct ShapeMeshProvider {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t hKeySet_pManager;
    uint64_t hKeySet_pKeySet;
    DrawLayerType* DrawLayers_Data_Data;
    uint64_t DrawLayers_Data_Size;
    void perceiveImage9GridLayers();
};

bool Scaleform_Render_ShapeMeshProvider_checkI9gLayer(ShapeMeshProvider* container, DrawLayerType* entry);

void ShapeMeshProvider::perceiveImage9GridLayers()
{
    for (uint64_t i = 0; i < DrawLayers_Data_Size; ++i) {
        DrawLayerType* entry = &DrawLayers_Data_Data[i];
        if (entry->StrokeStyle == 0) {
            if (Scaleform_Render_ShapeMeshProvider_checkI9gLayer(this, entry))
                entry->Image9GridType = 1;
        }
    }
}
}   // namespace ns_Scaleform_Render_ShapeMeshProvider_perceiveImage9GridLayers

// @f4 0x1421debe0  Scaleform/render/render_containers.h:1384
namespace ns_Scaleform_Render_BitSet_resize {
namespace Scaleform
{

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void* Alloc(size_t size, const void* info);
    virtual void* Realloc(void* oldPtr, size_t newSize);
};

namespace Render
{

class BitSet
{
public:
    void resize(unsigned int newSize);

    unsigned int Size;      // 0x00
    unsigned long Local;    // 0x04
    unsigned long* pData;   // 0x08
    MemoryHeap* pHeap;      // 0x10
};

// src: PC_PDB_2019 0x1421debe0
void BitSet::resize(unsigned int newSize)
{
    unsigned int oldWords = (Size + 31) >> 5;
    unsigned int newWords = (newSize + 31) >> 5;
    if (newWords < oldWords * 2)
        newWords = oldWords * 2;
    if (newWords > oldWords)
    {
        if (pData == &Local)
        {
            pData = (unsigned long*)pHeap->Alloc((size_t)newWords * 4, 0);
            pData[0] = Local;
        }
        else
        {
            pData = (unsigned long*)pHeap->Realloc(pData, (size_t)newWords * 4);
        }
        memset(pData + oldWords, 0, (size_t)(newWords - oldWords) * 4);
        Size = newWords << 5;
    }
}

}
}
}   // namespace ns_Scaleform_Render_BitSet_resize

// @f4 0x142b1ae90  Scaleform/kernel/SF_RefCount.h:402
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Scaleform_Render_Matrix3x4_float_Identity;

// Sets the global matrix to identity.
void init_Scaleform_Render_Matrix3x4_float_Identity_Render_ShapeMeshProvider()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.entry[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[2][2] = 1.0f;
}
