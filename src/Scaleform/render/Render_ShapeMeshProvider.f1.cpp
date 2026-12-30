// Functions of Scaleform/render/Render_ShapeMeshProvider in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>
#include <xmmintrin.h>

// @f4 0x1421d05c0  Scaleform/render/Render_HitTest.h:189
namespace ns_Scaleform_Render_AddStrokeToSorter_Scaleform_Render_Matrix2x4_float {
// src: PC_PDB_2019 0x1421d05c0 (function name)
// src: PDB 1.10.155 (class, member, method, parameter, local and enumerator names, layouts, base classes, template
// arguments)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (enumerators)
        enum ShapePathType
        {
            Shape_EndShape = 0,
            Shape_NewPath = 1,
            Shape_NewLayer = 2
        };

        // src: PDB 1.10.155 (enumerators)
        enum PathEdgeType
        {
            Edge_EndPath = 0,
            Edge_LineTo = 1,
            Edge_QuadTo = 2,
            Edge_CubicTo = 3,
            Edge_MaxCoord = 6
        };

        // src: PDB 1.10.155 (members, constructors): a reading position in packed shape data
        struct ShapePosInfo
        {
            ShapePosInfo()
                : Pos(0), StartX(0), StartY(0), LastX(0), LastY(0), FillBase(0), StrokeBase(0), NumFillBits(0),
                  NumStrokeBits(0), Fill0(0), Fill1(0), Stroke(0), Sfactor(1.0f), Initialized(false)
            {
            }

            unsigned int Pos;
            int StartX;
            int StartY;
            int LastX;
            int LastY;
            unsigned int FillBase;
            unsigned int StrokeBase;
            unsigned int NumFillBits;
            unsigned int NumStrokeBits;
            unsigned int Fill0;
            unsigned int Fill1;
            unsigned int Stroke;
            float Sfactor;
            bool Initialized;
        };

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

        struct FillStyleType;
        struct StrokeStyleType;

        // src: PDB 1.10.155 (slots 0 to 10)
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
            virtual void SkipPathData(ShapePosInfo* pos) const;
        };

        // src: PDB 1.10.155 (slots 0 to 6)
        class TessBase
        {
        public:
            virtual ~TessBase() {}
            virtual void Clear() = 0;
            virtual float GetLastX() const = 0;
            virtual float GetLastY() const = 0;
            virtual void AddVertex(float x, float y) = 0;
            virtual void ClosePath() = 0;
            virtual void FinalizePath(unsigned int, unsigned int, bool, bool) = 0;
        };

        // src: PDB 1.10.155 (base, methods and their parameters): collects stroke paths for sorting
        class StrokeSorter : public TessBase
        {
        public:
            virtual void Clear();
            virtual float GetLastX() const;
            virtual float GetLastY() const;
            virtual void AddVertex(float x, float y);
            virtual void ClosePath();
            virtual void FinalizePath(unsigned int closeFlag, unsigned int, bool, bool);

            void AddVertexNV(float x, float y, unsigned int segType = 1);
            void AddQuad(float x2, float y2, float x3, float y3);
            void AddCubic(float x2, float y2, float x3, float y3, float x4, float y4);
            void Sort();

            uint8_t unknown008[0xc8];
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

        // Collects into the generator's sorter the paths of one layer drawn with stroke style strokeStyleIdx, transformed;
        // the other paths are skipped. Stops at the end of the shape or at the next layer, leaving pos at its start, and
        // returns the kind of record it stopped at.
        template <>
        ShapePathType AddStrokeToSorter<Matrix2x4<float> >(const ShapeDataInterface& shape, ShapePosInfo* pos,
                                                         unsigned int strokeStyleIdx, const Matrix2x4<float>& trans,
                                                         StrokeGenerator* gen)
        {
            ShapePathType pathKind;
            ShapePosInfo start;
            float coord[Edge_MaxCoord];
            unsigned int styles[3];
            bool firstPath = true;

            gen->mStrokeSorter.Clear();
            for (;;)
            {
                start = *pos;
                pathKind = shape.ReadPathInfo(pos, coord, styles);

                if (pathKind == Shape_EndShape)
                {
                    *pos = start;
                    break;
                }

                if (pathKind == Shape_NewLayer && !firstPath)
                {
                    *pos = start;
                    break;
                }

                if (styles[2] == strokeStyleIdx)
                {
                    trans.Transform(&coord[0], &coord[1]);
                    gen->mStrokeSorter.AddVertexNV(coord[0], coord[1]);
                    PathEdgeType edgeKind;
                    while ((edgeKind = shape.ReadEdge(pos, coord)) != Edge_EndPath)
                    {
                        if (edgeKind == Edge_LineTo)
                        {
                            trans.Transform(&coord[0], &coord[1]);
                            gen->mStrokeSorter.AddVertexNV(coord[0], coord[1]);
                        }
                        else if (edgeKind == Edge_QuadTo)
                        {
                            trans.Transform(&coord[0], &coord[1]);
                            trans.Transform(&coord[2], &coord[3]);
                            gen->mStrokeSorter.AddQuad(coord[0], coord[1], coord[2], coord[3]);
                        }
                        else if (edgeKind == Edge_CubicTo)
                        {
                            trans.Transform(&coord[0], &coord[1]);
                            trans.Transform(&coord[2], &coord[3]);
                            trans.Transform(&coord[4], &coord[5]);
                            gen->mStrokeSorter.AddCubic(coord[0], coord[1], coord[2], coord[3], coord[4], coord[5]);
                        }
                    }
                    gen->mStrokeSorter.FinalizePath(0, 0, false, false);
                }
                else
                {
                    shape.SkipPathData(pos);
                }
                firstPath = false;
            }
            gen->mStrokeSorter.Sort();
            return pathKind;
        }
    }
}
}   // namespace ns_Scaleform_Render_AddStrokeToSorter_Scaleform_Render_Matrix2x4_float

// @f4 0x1421d0b40  Scaleform/render/Render_HitTest.h:189
namespace ns_Scaleform_Render_AddStrokeToSorter_Scaleform_Render_TransformerBase {
// src: PC_PDB_2019 0x1421d0b40 (function name)
// src: PDB 1.10.155 (class, member, method, parameter, local and enumerator names, layouts, base classes, template
// arguments)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (enumerators)
        enum ShapePathType
        {
            Shape_EndShape = 0,
            Shape_NewPath = 1,
            Shape_NewLayer = 2
        };

        // src: PDB 1.10.155 (enumerators)
        enum PathEdgeType
        {
            Edge_EndPath = 0,
            Edge_LineTo = 1,
            Edge_QuadTo = 2,
            Edge_CubicTo = 3,
            Edge_MaxCoord = 6
        };

        // src: PDB 1.10.155 (members, constructors): a reading position in packed shape data
        struct ShapePosInfo
        {
            ShapePosInfo()
                : Pos(0), StartX(0), StartY(0), LastX(0), LastY(0), FillBase(0), StrokeBase(0), NumFillBits(0),
                  NumStrokeBits(0), Fill0(0), Fill1(0), Stroke(0), Sfactor(1.0f), Initialized(false)
            {
            }

            unsigned int Pos;
            int StartX;
            int StartY;
            int LastX;
            int LastY;
            unsigned int FillBase;
            unsigned int StrokeBase;
            unsigned int NumFillBits;
            unsigned int NumStrokeBits;
            unsigned int Fill0;
            unsigned int Fill1;
            unsigned int Stroke;
            float Sfactor;
            bool Initialized;
        };

        // src: PDB 1.10.155 (slots 0 to 4)
        class TransformerBase
        {
        public:
            virtual ~TransformerBase();
            virtual void Transform(float* x, float* y) const = 0;
            virtual float GetScale() const = 0;
            virtual float GetXScale() const = 0;
            virtual float GetYScale() const = 0;
        };

        struct FillStyleType;
        struct StrokeStyleType;

        // src: PDB 1.10.155 (slots 0 to 10)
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
            virtual void SkipPathData(ShapePosInfo* pos) const;
        };

        // src: PDB 1.10.155 (slots 0 to 6)
        class TessBase
        {
        public:
            virtual ~TessBase() {}
            virtual void Clear() = 0;
            virtual float GetLastX() const = 0;
            virtual float GetLastY() const = 0;
            virtual void AddVertex(float x, float y) = 0;
            virtual void ClosePath() = 0;
            virtual void FinalizePath(unsigned int, unsigned int, bool, bool) = 0;
        };

        // src: PDB 1.10.155 (base, methods and their parameters): collects stroke paths for sorting
        class StrokeSorter : public TessBase
        {
        public:
            virtual void Clear();
            virtual float GetLastX() const;
            virtual float GetLastY() const;
            virtual void AddVertex(float x, float y);
            virtual void ClosePath();
            virtual void FinalizePath(unsigned int closeFlag, unsigned int, bool, bool);

            void AddVertexNV(float x, float y, unsigned int segType = 1);
            void AddQuad(float x2, float y2, float x3, float y3);
            void AddCubic(float x2, float y2, float x3, float y3, float x4, float y4);
            void Sort();

            uint8_t unknown008[0xc8];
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

        // Collects into the generator's sorter the paths of one layer drawn with stroke style strokeStyleIdx, transformed;
        // the other paths are skipped. Stops at the end of the shape or at the next layer, leaving pos at its start, and
        // returns the kind of record it stopped at.
        template <>
        ShapePathType AddStrokeToSorter<TransformerBase>(const ShapeDataInterface& shape, ShapePosInfo* pos,
                                                       unsigned int strokeStyleIdx, const TransformerBase& trans,
                                                       StrokeGenerator* gen)
        {
            ShapePathType pathKind;
            ShapePosInfo start;
            float coord[Edge_MaxCoord];
            unsigned int styles[3];
            bool firstPath = true;

            gen->mStrokeSorter.Clear();
            for (;;)
            {
                start = *pos;
                pathKind = shape.ReadPathInfo(pos, coord, styles);

                if (pathKind == Shape_EndShape)
                {
                    *pos = start;
                    break;
                }

                if (pathKind == Shape_NewLayer && !firstPath)
                {
                    *pos = start;
                    break;
                }

                if (styles[2] == strokeStyleIdx)
                {
                    trans.Transform(&coord[0], &coord[1]);
                    gen->mStrokeSorter.AddVertexNV(coord[0], coord[1]);
                    PathEdgeType edgeKind;
                    while ((edgeKind = shape.ReadEdge(pos, coord)) != Edge_EndPath)
                    {
                        if (edgeKind == Edge_LineTo)
                        {
                            trans.Transform(&coord[0], &coord[1]);
                            gen->mStrokeSorter.AddVertexNV(coord[0], coord[1]);
                        }
                        else if (edgeKind == Edge_QuadTo)
                        {
                            trans.Transform(&coord[0], &coord[1]);
                            trans.Transform(&coord[2], &coord[3]);
                            gen->mStrokeSorter.AddQuad(coord[0], coord[1], coord[2], coord[3]);
                        }
                        else if (edgeKind == Edge_CubicTo)
                        {
                            trans.Transform(&coord[0], &coord[1]);
                            trans.Transform(&coord[2], &coord[3]);
                            trans.Transform(&coord[4], &coord[5]);
                            gen->mStrokeSorter.AddCubic(coord[0], coord[1], coord[2], coord[3], coord[4], coord[5]);
                        }
                    }
                    gen->mStrokeSorter.FinalizePath(0, 0, false, false);
                }
                else
                {
                    shape.SkipPathData(pos);
                }
                firstPath = false;
            }
            gen->mStrokeSorter.Sort();
            return pathKind;
        }
    }
}
}   // namespace ns_Scaleform_Render_AddStrokeToSorter_Scaleform_Render_TransformerBase

// @f4 0x1421d22a0  Scaleform/render/render_boundbox.h:199
namespace ns_Scaleform_Render_ExpandBoundsToFill_Scaleform_Render_Matrix2x4_float {
// src: PC_PDB_2019 0x1421d22a0
// Scaleform/Render/Render_ShapeMeshProvider.cpp

extern float real_3f800000;

namespace Scaleform {
namespace Render {

template <class T> class Matrix2x4Data {
public:
    float m[8];
};

template <class T> class Matrix2x4 : public Matrix2x4Data<T> {
};

template <class T> class RectData {
public:
    float left, top, right, bottom;
};

template <class T> class Rect : public RectData<T> {
};

enum BoundEdges {
    BoundEdge_None = 0,
    BoundEdge_Left = 1,
    BoundEdge_Right = 2,
    BoundEdge_Default = 3
};

struct ShapePosInfo {
    uint32_t styles;
    uint32_t f1, f2, f3, f4, f5, f6, f7, f8, f9, f10;
    uint32_t f11;
    float f12;
    uint8_t f13;
    uint8_t pad0[3];
    uint32_t x, y;
    uint32_t pad1[2];
    float coord;
    uint32_t pad2[5];
};

class ShapeDataInterface {
public:
    virtual void vf00() const = 0;
    virtual void vf08() const = 0;
    virtual void vf10() const = 0;
    virtual void vf18() const = 0;
    virtual void vf20() const = 0;
    virtual void vf28() const = 0;
    virtual unsigned GetStylesCount() const = 0;
    virtual void vf38() const = 0;
    virtual int GetPathInfo(ShapePosInfo* pos, float* coord, uint32_t* point) const = 0;
    virtual void vf48() const = 0;
    virtual void NextPath(ShapePosInfo* pos) const = 0;
};

template <class M>
void ExpandBoundsToPath(const ShapeDataInterface& shape, const M& trans,
                        ShapePosInfo* pos, float* coord, Rect<float>* bounds);

void ExpandBoundsToFill(const ShapeDataInterface& shape, const Matrix2x4<float>& trans,
                   Rect<float>* bounds, BoundEdges edgesToCheck)
{
    ShapePosInfo pos;

    pos.styles = shape.GetStylesCount();
    pos.f1 = 0; pos.f2 = 0; pos.f3 = 0; pos.f4 = 0; pos.f5 = 0;
    pos.f6 = 0; pos.f7 = 0; pos.f8 = 0; pos.f9 = 0; pos.f10 = 0;
    pos.f11 = 0;
    pos.f12 = real_3f800000;
    pos.f13 = 0;

    while (shape.GetPathInfo(&pos, &pos.coord, &pos.x))
    {
        bool expand;
        switch (edgesToCheck)
        {
        case BoundEdge_None:
            expand = (pos.x == 0) != (pos.y == 0);
            break;
        case BoundEdge_Left:
            expand = pos.x != pos.y;
            break;
        case BoundEdge_Right:
            expand = true;
            break;
        default:
            expand = false;
            break;
        }
        if (expand)
            ExpandBoundsToPath(shape, trans, &pos, &pos.coord, bounds);
        else
            shape.NextPath(&pos);
    }
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_ExpandBoundsToFill_Scaleform_Render_Matrix2x4_float

// @f4 0x1421d33b0  Scaleform/render/render_boundbox.h:584
namespace ns_Scaleform_Render_ExpandBoundsToStrokes_Scaleform_Render_Matrix2x4_float {
// src: PC_PDB_2019 0x1421d33b0 (function name)
// src: PDB 1.10.155 (class, struct, member, method, enumerator, parameter and local names, layouts, template
// arguments)
namespace Scaleform
{
    namespace Render
    {
        template <class Element>
        class Matrix2x4;
        template <class Element>
        class Rect;
        struct StrokeGenerator;
        struct ToleranceParams;
        struct FillStyleType;
        struct StrokeStyleType;

        // src: PDB 1.10.155 (enumerators)
        enum ShapePathType
        {
            Shape_EndShape = 0,
            Shape_NewPath = 1,
            Shape_NewLayer = 2
        };

        // src: PDB 1.10.155 (enumerators)
        enum PathEdgeType
        {
            Edge_EndPath = 0,
            Edge_LineTo = 1,
            Edge_QuadTo = 2,
            Edge_CubicTo = 3,
            Edge_MaxCoord = 6
        };

        // src: PDB 1.10.155 (members, constructors and their parameter): a reading position in a shape's data
        struct ShapePosInfo
        {
            unsigned Pos;
            int StartX;
            int StartY;
            int LastX;
            int LastY;
            unsigned FillBase;
            unsigned StrokeBase;
            unsigned NumFillBits;
            unsigned NumStrokeBits;
            unsigned Fill0;
            unsigned Fill1;
            unsigned Stroke;
            float Sfactor;
            bool Initialized;

            ShapePosInfo()
                : Pos(0), StartX(0), StartY(0), LastX(0), LastY(0), FillBase(0), StrokeBase(0), NumFillBits(0),
                  NumStrokeBits(0), Fill0(0), Fill1(0), Stroke(0), Sfactor(1.0f), Initialized(false)
            {
            }

            ShapePosInfo(unsigned pos)
                : Pos(pos), StartX(0), StartY(0), LastX(0), LastY(0), FillBase(0), StrokeBase(0), NumFillBits(0),
                  NumStrokeBits(0), Fill0(0), Fill1(0), Stroke(0), Sfactor(1.0f), Initialized(false)
            {
            }
        };

        // src: PDB 1.10.155 (virtual slots 0 to 10 and their names). Its reference-counted base (RefCountBase in the
        // PDB) is not declared: what it adds after the vtable pointer is the untouched range at 0x8.
        class ShapeDataInterface
        {
        public:
            virtual ~ShapeDataInterface();
            virtual bool IsEmpty() const;
            virtual unsigned GetFillStyleCount() const = 0;
            virtual unsigned GetStrokeStyleCount() const = 0;
            virtual void GetFillStyle(unsigned, FillStyleType*) const = 0;
            virtual void GetStrokeStyle(unsigned, StrokeStyleType*) const = 0;
            virtual unsigned GetStartingPos() const = 0;
            virtual void Rewind() const;
            virtual ShapePathType ReadPathInfo(ShapePosInfo*, float*, unsigned*) const = 0;
            virtual PathEdgeType ReadEdge(ShapePosInfo*, float*) const = 0;
            virtual void SkipPathData(ShapePosInfo*) const;

        private:
            uint8_t unknown008[0x8];
        };

        template <class Placement>
        void ExpandBoundsToLayerStrokes(const ShapeDataInterface& shape, ShapePosInfo* pos, const Placement& trans,
                                        StrokeGenerator* gen, const ToleranceParams& tol, Rect<float>* bounds);

        template <class Placement>
        void ExpandBoundsToStrokes(const ShapeDataInterface& shape, const Placement& trans, StrokeGenerator* gen,
                                   const ToleranceParams& tol, Rect<float>* bounds);

        // Expands bounds by the strokes of every layer of shape: each time a layer starts, the position is put back
        // to its start and the layer is measured from there.
        template <>
        void ExpandBoundsToStrokes<Matrix2x4<float> >(const ShapeDataInterface& shape, const Matrix2x4<float>& trans,
                                                      StrokeGenerator* gen, const ToleranceParams& tol,
                                                      Rect<float>* bounds)
        {
            ShapePosInfo pos(shape.GetStartingPos());
            ShapePosInfo layerStart;
            float coord[Edge_MaxCoord];
            unsigned styles[3];

            for (;;)
            {
                layerStart = pos;
                if (shape.ReadPathInfo(&pos, coord, styles) == Shape_EndShape)
                {
                    break;
                }

                pos = layerStart;
                ExpandBoundsToLayerStrokes(shape, &pos, trans, gen, tol, bounds);
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_ExpandBoundsToStrokes_Scaleform_Render_Matrix2x4_float

// @f4 0x1421d3530  Scaleform/render/render_boundbox.h:281
namespace ns_Scaleform_Render_ExpandBoundsToStrokesSimplified {
// src: PC_PDB_2019 0x1421d3530 (function name)
// src: PDB 1.10.155 (class, struct, member, method, enumerator, parameter and local names, layouts, template
// arguments)
namespace Scaleform
{
    namespace Alg
    {
        // src: PDB 1.10.155 (function names and parameters)
        template <class Operand>
        inline const Operand Min(const Operand a, const Operand b)
        {
            return (a < b) ? a : b;
        }

        template <class Operand>
        inline const Operand Max(const Operand a, const Operand b)
        {
            return (b < a) ? a : b;
        }
    }
    namespace Render
    {
        template <class Element>
        class Matrix2x4;
        struct StrokeGenerator;
        struct ToleranceParams;
        struct FillStyleType;
        struct StrokeStyleType;

        // src: PDB 1.10.155 (enumerators)
        enum ShapePathType
        {
            Shape_EndShape = 0,
            Shape_NewPath = 1,
            Shape_NewLayer = 2
        };

        // src: PDB 1.10.155 (enumerators)
        enum PathEdgeType
        {
            Edge_EndPath = 0,
            Edge_LineTo = 1,
            Edge_QuadTo = 2,
            Edge_CubicTo = 3,
            Edge_MaxCoord = 6
        };

        // src: PDB 1.10.155 (members, constructors and their parameter): a reading position in a shape's data
        struct ShapePosInfo
        {
            unsigned Pos;
            int StartX;
            int StartY;
            int LastX;
            int LastY;
            unsigned FillBase;
            unsigned StrokeBase;
            unsigned NumFillBits;
            unsigned NumStrokeBits;
            unsigned Fill0;
            unsigned Fill1;
            unsigned Stroke;
            float Sfactor;
            bool Initialized;

            ShapePosInfo()
                : Pos(0), StartX(0), StartY(0), LastX(0), LastY(0), FillBase(0), StrokeBase(0), NumFillBits(0),
                  NumStrokeBits(0), Fill0(0), Fill1(0), Stroke(0), Sfactor(1.0f), Initialized(false)
            {
            }

            ShapePosInfo(unsigned pos)
                : Pos(pos), StartX(0), StartY(0), LastX(0), LastY(0), FillBase(0), StrokeBase(0), NumFillBits(0),
                  NumStrokeBits(0), Fill0(0), Fill1(0), Stroke(0), Sfactor(1.0f), Initialized(false)
            {
            }
        };

        // src: PDB 1.10.155 (virtual slots 0 to 10 and their names). Its reference-counted base (RefCountBase in the
        // PDB) is not declared: what it adds after the vtable pointer is the untouched range at 0x8.
        class ShapeDataInterface
        {
        public:
            virtual ~ShapeDataInterface();
            virtual bool IsEmpty() const;
            virtual unsigned GetFillStyleCount() const = 0;
            virtual unsigned GetStrokeStyleCount() const = 0;
            virtual void GetFillStyle(unsigned, FillStyleType*) const = 0;
            virtual void GetStrokeStyle(unsigned, StrokeStyleType*) const = 0;
            virtual unsigned GetStartingPos() const = 0;
            virtual void Rewind() const;
            virtual ShapePathType ReadPathInfo(ShapePosInfo*, float*, unsigned*) const = 0;
            virtual PathEdgeType ReadEdge(ShapePosInfo*, float*) const = 0;
            virtual void SkipPathData(ShapePosInfo*) const;

        private:
            uint8_t unknown008[0x8];
        };

        template <class Element>
        class RectData;

        // src: PDB 1.10.155 (members). The float form starts on a 16-byte boundary, as the library declares it for its
        // SIMD builds.
        template <>
        class RectData<float>
        {
        public:
            __declspec(align(16)) float x1;
            float y1;
            float x2;
            float y2;
        };

        // src: PDB 1.10.155 (base, methods and their parameters)
        template <class Element>
        class Rect : public RectData<Element>
        {
        public:
            bool IsNormal() const { return this->x2 >= this->x1 && this->y2 >= this->y1; }

            Rect& ExpandToPoint(Element x, Element y)
            {
                this->x1 = Alg::Min<Element>(this->x1, x);
                this->y1 = Alg::Min<Element>(this->y1, y);
                this->x2 = Alg::Max<Element>(this->x2, x);
                this->y2 = Alg::Max<Element>(this->y2, y);
                return *this;
            }
        };

        template <class Placement>
        Rect<float> ComputeBoundsRoundStroke(const ShapeDataInterface& shape, const Placement& trans, ShapePosInfo* pos,
                                             float* coord, unsigned* styles);

        template <class Placement>
        void ExpandBoundsToStrokesSimplified(const ShapeDataInterface& shape, const Placement& trans,
                                             Rect<float>* bounds);

        // Expands bounds by the strokes of shape, each path's stroke taken as round (the cheap estimate): a path
        // with a line style adds its round-stroke bounds; a path without one is skipped.
        template <>
        void ExpandBoundsToStrokesSimplified<Matrix2x4<float> >(const ShapeDataInterface& shape,
                                                                const Matrix2x4<float>& trans, Rect<float>* bounds)
        {
            ShapePosInfo pos(shape.GetStartingPos());
            float coord[Edge_MaxCoord];
            unsigned styles[3];

            while (shape.ReadPathInfo(&pos, coord, styles) != Shape_EndShape)
            {
                if (styles[2])
                {
                    Rect<float> b2 = ComputeBoundsRoundStroke(shape, trans, &pos, coord, styles);
                    if (b2.IsNormal())
                    {
                        bounds->ExpandToPoint(b2.x1, b2.y1);
                        bounds->ExpandToPoint(b2.x2, b2.y2);
                    }
                }
                else
                {
                    shape.SkipPathData(&pos);
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_ExpandBoundsToStrokesSimplified

// @f4 0x1421d36e0  Scaleform/render/Render_HitTest.h:107
namespace ns_Scaleform_Render_HitTestFill_Scaleform_Render_Matrix2x4_float {
// src: PC_PDB_2019 0x1421d36e0 (function name)
// src: PDB 1.10.155 (class, member, method, parameter, local and enumerator names, layouts, base classes, template
// arguments)
namespace Scaleform
{
    namespace Alg
    {
        // src: PDB 1.10.155 (Swap and its parameters)
        template <typename T>
        inline void Swap(T& a, T& b)
        {
            T saved(a);
            a = b;
            b = saved;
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

        // src: PDB 1.10.155 (enumerators)
        enum PathEdgeType
        {
            Edge_EndPath = 0,
            Edge_LineTo = 1,
            Edge_QuadTo = 2,
            Edge_CubicTo = 3,
            Edge_MaxCoord = 6
        };

        // src: PDB 1.10.155 (members, constructors): a reading position in packed shape data
        struct ShapePosInfo
        {
            ShapePosInfo(unsigned int position)
                : Pos(position), StartX(0), StartY(0), LastX(0), LastY(0), FillBase(0), StrokeBase(0), NumFillBits(0),
                  NumStrokeBits(0), Fill0(0), Fill1(0), Stroke(0), Sfactor(1.0f), Initialized(false)
            {
            }

            unsigned int Pos;
            int StartX;
            int StartY;
            int LastX;
            int LastY;
            unsigned int FillBase;
            unsigned int StrokeBase;
            unsigned int NumFillBits;
            unsigned int NumStrokeBits;
            unsigned int Fill0;
            unsigned int Fill1;
            unsigned int Stroke;
            float Sfactor;
            bool Initialized;
        };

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

        struct FillStyleType;
        struct StrokeStyleType;

        // src: PDB 1.10.155 (slots 0 to 10)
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
            virtual void SkipPathData(ShapePosInfo* pos) const;
        };

        namespace Math2D
        {
            // src: PDB 1.10.155 (CrossProduct and its parameters): positive when (x, y) lies to one side of the line
            // from (x1, y1) to (x2, y2)
            inline float CrossProduct(float x1, float y1, float x2, float y2, float x, float y)
            {
                return (x - x2) * (y2 - y1) - (y - y2) * (x2 - x1);
            }

            int CheckQuadraticIntersection(int styleCount, float x1, float y1, float x2, float y2, float x3, float y3,
                                           float x, float y);
            int CheckCubicIntersection(int styleCount, float x1, float y1, float x2, float y2, float x3, float y3,
                                       float x4, float y4, float x, float y);
        }

        template <class Transformer>
        bool HitTestFill(const ShapeDataInterface& shape, const Transformer& trans, float x, float y);

        // Whether (x, y) is inside a fill of the shape: counts, per layer, the crossings of the outer paths (those
        // with exactly one empty fill side) on one side of the point; an odd count is a hit.
        template <>
        bool HitTestFill<Matrix2x4<float> >(const ShapeDataInterface& shape, const Matrix2x4<float>& trans, float x,
                                            float y)
        {
            ShapePosInfo pos(shape.GetStartingPos());
            ShapePathType pathKind;
            float coord[Edge_MaxCoord];
            unsigned int styles[3];
            int parity = 0;

            while ((pathKind = shape.ReadPathInfo(&pos, coord, styles)) != Shape_EndShape)
            {
                if (pathKind == Shape_NewLayer)
                {
                    if (parity)
                        return true;
                    parity = 0;
                }

                if ((styles[0] == 0) != (styles[1] == 0))
                {
                    trans.Transform(&coord[0], &coord[1]);
                    float previousX = coord[0];
                    float previousY = coord[1];
                    float lowX, lowY, highX, highY;
                    PathEdgeType edgeKind;
                    while ((edgeKind = shape.ReadEdge(&pos, coord)) != Edge_EndPath)
                    {
                        if (edgeKind == Edge_LineTo)
                        {
                            trans.Transform(&coord[0], &coord[1]);
                            lowX = previousX;
                            lowY = previousY;
                            highX = coord[0];
                            highY = coord[1];
                            if (lowY > highY)
                            {
                                Alg::Swap(lowX, highX);
                                Alg::Swap(lowY, highY);
                            }
                            if (y >= lowY && y < highY && Math2D::CrossProduct(lowX, lowY, highX, highY, x, y) > 0)
                            {
                                parity ^= 1;
                            }
                            previousX = coord[0];
                            previousY = coord[1];
                        }
                        else if (edgeKind == Edge_QuadTo)
                        {
                            trans.Transform(&coord[0], &coord[1]);
                            trans.Transform(&coord[2], &coord[3]);
                            parity = Math2D::CheckQuadraticIntersection(parity, previousX, previousY, coord[0],
                                                                            coord[1], coord[2], coord[3], x, y);
                            previousX = coord[2];
                            previousY = coord[3];
                        }
                        else if (edgeKind == Edge_CubicTo)
                        {
                            trans.Transform(&coord[0], &coord[1]);
                            trans.Transform(&coord[2], &coord[3]);
                            trans.Transform(&coord[4], &coord[5]);
                            parity = Math2D::CheckCubicIntersection(parity, previousX, previousY, coord[0],
                                                                        coord[1], coord[2], coord[3], coord[4],
                                                                        coord[5], x, y);
                            previousX = coord[4];
                            previousY = coord[5];
                        }
                    }
                }
                else
                {
                    shape.SkipPathData(&pos);
                }
            }
            return parity != 0;
        }
    }
}
}   // namespace ns_Scaleform_Render_HitTestFill_Scaleform_Render_Matrix2x4_float

// @f4 0x1421d3bd0  Scaleform/render/Render_HitTest.h:107
namespace ns_Scaleform_Render_HitTestFill_Scaleform_Render_TransformerBase {
namespace Scaleform {
namespace Render {
struct ShapePosInfo {
  unsigned Pos;
  int StartX, StartY, LastX, LastY;
  unsigned FillBase, StrokeBase, NumFillBits, NumStrokeBits, Fill0, Fill1,
      Stroke;
  float Sfactor;
  bool Initialized;
  explicit ShapePosInfo(unsigned pos)
      : Pos(pos), StartX(0), StartY(0), LastX(0), LastY(0), FillBase(0),
        StrokeBase(0), NumFillBits(0), NumStrokeBits(0), Fill0(0), Fill1(0),
        Stroke(0), Sfactor(1.0f), Initialized(false) {}
};
class ShapeDataInterface {
public:
  struct Operations {
    void *styleMethods[6];
    unsigned (*GetStartingPos)(const ShapeDataInterface *);
    void *rewind;
    int (*ReadPathInfo)(const ShapeDataInterface *, ShapePosInfo *, float *,
                        unsigned *);
    int (*ReadEdge)(const ShapeDataInterface *, ShapePosInfo *, float *);
    void (*SkipPathData)(const ShapeDataInterface *, ShapePosInfo *);
  } *methods;
};
class TransformerBase {
public:
  virtual ~TransformerBase();
  virtual void Transform(float *x, float *y) const = 0;
};
namespace Math2D {
int CheckQuadraticIntersection(int, float, float, float, float, float, float,
                               float, float);
int CheckCubicIntersection(int, float, float, float, float, float, float, float,
                           float, float, float);
} // namespace Math2D
template <class Transformer>
bool HitTestFill(const ShapeDataInterface &, const Transformer &, float, float);
// src: PC_PDB_2019 0x1421d3bd0
template <>
bool HitTestFill<TransformerBase>(const ShapeDataInterface &shape,
                                  const TransformerBase &trans, float x,
                                  float y) {
  ShapePosInfo pos(shape.methods->GetStartingPos(&shape));
  unsigned styles[3];
  float coord[6];
  int count = 0;
  while (int path = shape.methods->ReadPathInfo(&shape, &pos, coord, styles)) {
    if (path == 2) {
      if (count)
        return true;
      count = 0;
    }
    if ((!styles[0]) != (!styles[1])) {
      trans.Transform(coord, coord + 1);
      float lastX = coord[0], lastY = coord[1];
      while (int edge = shape.methods->ReadEdge(&shape, &pos, coord)) {
        if (edge == 1) {
          trans.Transform(coord, coord + 1);
          float x1 = lastX, y1 = lastY, x2 = coord[0], y2 = coord[1];
          if (y1 > y2) {
            float t = x1;
            x1 = x2;
            x2 = t;
            t = y1;
            y1 = y2;
            y2 = t;
          }
          if (y >= y1 && y < y2 &&
              (x - x2) * (y2 - y1) - (y - y2) * (x2 - x1) > 0)
            count ^= 1;
          lastX = coord[0];
          lastY = coord[1];
        } else if (edge == 2) {
          trans.Transform(coord, coord + 1);
          trans.Transform(coord + 2, coord + 3);
          count = Math2D::CheckQuadraticIntersection(count, lastX, lastY,
                                                     coord[0], coord[1],
                                                     coord[2], coord[3], x, y);
          lastX = coord[2];
          lastY = coord[3];
        } else if (edge == 3) {
          trans.Transform(coord, coord + 1);
          trans.Transform(coord + 2, coord + 3);
          trans.Transform(coord + 4, coord + 5);
          count = Math2D::CheckCubicIntersection(count, lastX, lastY, coord[0],
                                                 coord[1], coord[2], coord[3],
                                                 coord[4], coord[5], x, y);
          lastX = coord[4];
          lastY = coord[5];
        }
      }
    } else
      shape.methods->SkipPathData(&shape, &pos);
  }
  return count != 0;
}
} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_HitTestFill_Scaleform_Render_TransformerBase

// @f4 0x1421d4650  Scaleform/render/Render_HitTest.h:451
namespace ns_Scaleform_Render_HitTestShapeStrokes_Scaleform_Render_TransformerBase {
// src: Scaleform GFx 4.3.28, Src/Render/Render_ShapeMeshProvider.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421d4650
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
template<class T>
class AtomicValueBase
{
};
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
class SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C>
class Ptr
{
public:
    inline C* operator -> ()  const        ;
    inline operator C* () const            ;
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform { namespace Render {
class LinearHeap
{
public:
    MemoryHeap* GetMemoryHeap() ;
};
template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayPaged
{
};
class BitSet
{
public:
    BitSet(MemoryHeap* heap) ;
    void Set(unsigned bit);
    UInt32 operator [] (unsigned bit) const;
};
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
typedef Rect<float>  RectF;
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
typedef Matrix2x4<float> Matrix2F;
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
}}
namespace Scaleform { namespace Render {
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
    ShapePosInfo() : Pos(0), StartX(0), StartY(0), LastX(0), LastY(0),
        FillBase(0), StrokeBase(0), NumFillBits(0), NumStrokeBits(0),
        Fill0(0), Fill1(0), Stroke(0), Sfactor(1.0f), Initialized(false) {}
    ShapePosInfo(unsigned pos) : Pos(pos), StartX(0), StartY(0),
        LastX(0), LastY(0),         FillBase(0), StrokeBase(0), NumFillBits(0), NumStrokeBits(0),
        Fill0(0), Fill1(0), Stroke(0), Sfactor(1.0f), Initialized(false) {}
};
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
    Edge_EndPath = 0,
    Edge_MaxCoord = 6
};
enum StrokeStyleFlags
{
    StrokeFlag_StrokeHinting  = 0x0001,
    StrokeScaling_Normal      = 0x0000,
    StrokeScaling_Horizontal  = 0x0002,
    StrokeScaling_Vertical    = 0x0004,
    StrokeScaling_None        = 0x0006,
    StrokeScaling_Mask        = 0x0006,
    StrokeFlag_ComplexFill    = 0x0008,
    StrokeJoin_Round          = 0x0000,
    StrokeJoin_Bevel          = 0x0010,
    StrokeJoin_Miter          = 0x0020,
    StrokeJoin_Mask           = 0x0030,
    StrokeCap_Round           = 0x0000,
    StrokeCap_None            = 0x0040,
    StrokeCap_Square          = 0x0080,
    StrokeCap_Mask            = 0x00C0,
    StrokeEndCap_Round        = 0x0000,
    StrokeEndCap_None         = 0x0100,
    StrokeEndCap_Square       = 0x0200,
    StrokeEndCap_Mask         = 0x0300
};
struct FillStyleType
{
};
struct StrokeStyleType
{
    float               Width;
    unsigned            Flags;
    float               Miter;
};
class ShapeDataInterface : public RefCountBase<ShapeDataInterface, StatRender_TreeCache_Mem>
{
public:
    virtual bool     IsEmpty() const ;
    virtual unsigned GetFillStyleCount()   const = 0;
    virtual unsigned GetStrokeStyleCount() const = 0;
    virtual void GetFillStyle(unsigned idx, FillStyleType* p) const = 0;
    virtual void GetStrokeStyle(unsigned idx, StrokeStyleType* p) const = 0;
    virtual unsigned GetStartingPos() const = 0;
    virtual void Rewind() const ;
    virtual ShapePathType ReadPathInfo(ShapePosInfo* pos, float* coord, unsigned* styles) const = 0;
    virtual void SkipPathData(ShapePosInfo* pos) const;
};
}}
namespace Scaleform { namespace Render {
struct Scale9GridData;
struct Scale9GridInfo : public RefCountBase<Scale9GridInfo, StatRender_TreeCache_Mem>
{
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix4x4Data
{
};
}}
namespace Scaleform { namespace Render {
struct ToleranceParams
{
};
}}
namespace Scaleform { namespace Render {
typedef float CoordType;
namespace Math2D
{
enum SegmentType
{
    Seg_MoveTo  = 0,
    Seg_LineTo  = 1,
    Seg_QuadTo  = 2,
    Seg_CubicTo = 3,
    Seg_EndPath = 4
};
}}}
namespace Scaleform { namespace Render {
class Renderer2DImpl;
struct MeshStagingNode : public ListNode<MeshStagingNode>
{
};
struct StrokeGenerator;
class MeshProvider
{
};
class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, Stat_Default_Mem>,
    public MeshProvider
{
};
class RenderQueueItem
{
};
}}
namespace Scaleform { namespace Render {
class MeshProvider_KeySupport : public MeshProvider_RCImpl
{
};
}}
namespace Scaleform { namespace Render {
class TessBase
{
};
class VertexPath : public TessBase
{
public:
    virtual void        Clear();
};
class TransformerBase
{
public:
    virtual float GetScale() const = 0;
    virtual float GetXScale() const = 0;
    virtual float GetYScale() const = 0;
};
}}
namespace Scaleform { namespace Render {
template<class ContainerType>
class ShapeDataFloatTempl : public ShapeDataInterface
{
public:
    virtual unsigned        GetFillStyleCount()   const ;
    virtual unsigned        GetStrokeStyleCount() const ;
    virtual void            GetFillStyle(unsigned idx, FillStyleType* p) const ;
    virtual void            GetStrokeStyle(unsigned idx, StrokeStyleType* p) const ;
    virtual unsigned        GetStartingPos() const ;
    virtual ShapePathType   ReadPathInfo(ShapePosInfo* pos, float* coord, unsigned* styles) const;
    virtual PathEdgeType    ReadEdge(ShapePosInfo* pos, float* coord) const;
};
}}
namespace Scaleform { namespace Render {
template<class TransformerType>
class TransformerWrapper : public TransformerBase
{
public:
    TransformerWrapper() ;
    TransformerWrapper(const TransformerType* tr) ;
    virtual float GetScale() const ;
    virtual float GetXScale() const ;
    virtual float GetYScale() const ;
};
struct MorphShapeData : public RefCountBase<MorphShapeData, StatRender_TreeCache_Mem>
{
    typedef ArrayLH_POD<UByte> ContainerType;
};
class ShapeMeshProvider : public MeshProvider_KeySupport
{
public:
    bool            HitTestShape(const Matrix2F& m, float x, float y, float morphRatio,
                                 StrokeGenerator* gen, const ToleranceParams* tol, Scale9GridInfo* s9g) const;
private:
    Ptr<ShapeDataInterface>     pShapeData;
    Ptr<MorphShapeData>         pMorphData;
};
}}
namespace Scaleform { namespace Render {
class StrokerTypes
{
public:
    enum LineCapType
    {
        ButtCap,
        SquareCap,
        RoundCap
    };
    enum LineJoinType
    {
        MiterJoin,
        MiterBevelJoin,
        RoundJoin,
        BevelJoin
    };
};
class Stroker : public StrokerTypes, public TessBase
{
public:
    void    SetToleranceParam(const ToleranceParams& param);
    void    SetWidth(CoordType v)           ;
    void    SetLineJoin(LineJoinType v)     ;
    void    SetStartLineCap(LineCapType v)  ;
    void    SetEndLineCap(LineCapType v)    ;
    void    SetMiterLimit(CoordType v)      ;
    virtual void        Clear();
    virtual void        AddVertex(CoordType x, CoordType y);
    void                GenerateStroke(TessBase* tess);
};
class StrokeSorter : public TessBase
{
    struct PathType
    {
    };
public:
    struct VertexType
    {
        CoordType x, y;
        UInt8     segType;
    };
    unsigned GetPathCount() const;
    unsigned GetVertexCount(unsigned pathIdx) const;
    const VertexType& GetVertex(unsigned pathIdx, unsigned verIdx) const;
};
}}
namespace Scaleform { namespace Render {
struct StrokeGenerator
{
    LinearHeap      Heap1;
    Stroker         mStroker;
    StrokeSorter    mStrokeSorter;
    VertexPath      mPath;
};
}}
namespace Scaleform { namespace Render {
void TessellateQuadCurve(TessBase* con, const ToleranceParams& param,
                         CoordType x2, CoordType y2,
                         CoordType x3, CoordType y3);
void TessellateCubicCurve(TessBase* con, const ToleranceParams& param,
                          CoordType x2, CoordType y2,
                          CoordType x3, CoordType y3,
                          CoordType x4, CoordType y4);
}}
namespace Scaleform { namespace Render {
template<class Transformer>
bool HitTestFill(const ShapeDataInterface& shape, const Transformer& trans, float x, float y);
template<class Transformer>
ShapePathType AddStrokeToSorter(const ShapeDataInterface& shape, ShapePosInfo* pos, unsigned strokeStyleIdx,
                                const Transformer& trans, StrokeGenerator* gen);
bool HitTestGeneralStroke(const VertexPath& path, float x, float y);
template<class Transformer>
bool HitTestRoundJoinStroke(const ShapeDataInterface& shape, ShapePosInfo* pos, unsigned strokeStyleIdx,
                            const Transformer& trans, float scaledWidth, float x, float y,
                            StrokeGenerator* gen, const ToleranceParams& tol);
template<class Transformer>
bool HitTestSingleStroke(const ShapeDataInterface& shape, ShapePosInfo* pos, unsigned strokeStyleIdx,
                         const Transformer& trans, float x, float y,
                         StrokeGenerator* gen, const ToleranceParams& tol)
{
    StrokeStyleType strokeStyle;
    shape.GetStrokeStyle(strokeStyleIdx, &strokeStyle);
    float widthScale = 1.0f;
    switch(strokeStyle.Flags & StrokeScaling_Mask)
    {
    case StrokeScaling_Normal:      widthScale = trans.GetScale();  break;
    case StrokeScaling_Horizontal:  widthScale = trans.GetXScale(); break;
    case StrokeScaling_Vertical:    widthScale = trans.GetYScale(); break;
    case StrokeScaling_None:                                        break;
    }
    float scaledWidth = strokeStyle.Width * widthScale;
    if ((strokeStyle.Flags & StrokeJoin_Mask) == StrokeJoin_Round &&
        (strokeStyle.Flags & StrokeCap_Mask)  == StrokeCap_Round)
    {
        return HitTestRoundJoinStroke(shape, pos, strokeStyleIdx, trans, scaledWidth, x, y, gen, tol);
    }
    StrokerTypes::LineJoinType join     = StrokerTypes::RoundJoin;
    StrokerTypes::LineCapType  startCap = StrokerTypes::RoundCap;
    StrokerTypes::LineCapType  endCap   = StrokerTypes::RoundCap;
    switch(strokeStyle.Flags & StrokeJoin_Mask)
    {
    case StrokeJoin_Round: break;
    case StrokeJoin_Bevel: join = StrokerTypes::BevelJoin; break;
    case StrokeJoin_Miter: join = StrokerTypes::MiterJoin; break;
    }
    switch(strokeStyle.Flags & StrokeCap_Mask)
    {
    case StrokeCap_Round:  break;
    case StrokeCap_None:   startCap = StrokerTypes::ButtCap;   break;
    case StrokeCap_Square: startCap = StrokerTypes::SquareCap; break;
    }
    switch(strokeStyle.Flags & StrokeEndCap_Mask)
    {
    case StrokeEndCap_Round:  break;
    case StrokeEndCap_None:   endCap = StrokerTypes::ButtCap;   break;
    case StrokeEndCap_Square: endCap = StrokerTypes::SquareCap; break;
    }
    gen->mStroker.SetWidth(scaledWidth);
    gen->mStroker.SetLineJoin(join);
    gen->mStroker.SetStartLineCap(startCap);
    gen->mStroker.SetEndLineCap(endCap);
    gen->mStroker.SetMiterLimit(strokeStyle.Miter);
    gen->mStroker.SetToleranceParam(tol);
    AddStrokeToSorter(shape, pos, strokeStyleIdx, trans, gen);
    unsigned i, j;
    gen->mStroker.Clear();
    for (i = 0; i < gen->mStrokeSorter.GetPathCount(); ++i)
    {
        gen->mPath.Clear();
        unsigned n = gen->mStrokeSorter.GetVertexCount(i);
        for (j = 0; j < n; )
        {
            const StrokeSorter::VertexType& v1 = gen->mStrokeSorter.GetVertex(i, j++);
            if (v1.segType == Math2D::Seg_MoveTo || v1.segType == Math2D::Seg_LineTo)
            {
                gen->mStroker.AddVertex(v1.x, v1.y);
            }
            else
            if (v1.segType == Math2D::Seg_QuadTo)
            {
                const StrokeSorter::VertexType& v2 = gen->mStrokeSorter.GetVertex(i, j++);
                TessellateQuadCurve(&gen->mStroker, tol, v1.x, v1.y, v2.x, v2.y);
            }
            else
            if (v1.segType == Math2D::Seg_CubicTo)
            {
                const StrokeSorter::VertexType& v2 = gen->mStrokeSorter.GetVertex(i, j++);
                const StrokeSorter::VertexType& v3 = gen->mStrokeSorter.GetVertex(i, j++);
                TessellateCubicCurve(&gen->mStroker, tol, v1.x, v1.y, v2.x, v2.y, v3.x, v3.y);
            }
        }
        gen->mStroker.GenerateStroke(&gen->mPath);
        if (HitTestGeneralStroke(gen->mPath, x, y))
            return true;
    }
    return false;
}
template<class Transformer>
bool HitTestLayerStrokes(const ShapeDataInterface& shape, ShapePosInfo* pos,
                         const Transformer& trans, float x, float y,
                         StrokeGenerator* gen, const ToleranceParams& tol)
{
    BitSet strokeStyles(gen->Heap1.GetMemoryHeap());
    ShapePathType pathType;
    ShapePosInfo prevPos;
    float coord[Edge_MaxCoord];
    unsigned styles[3];
    bool first = true;
    for(;;)
    {
        prevPos = *pos;
        pathType = shape.ReadPathInfo(pos, coord, styles);
        if (pathType == Shape_EndShape)
        {
            *pos = prevPos;
            break;
        }
        if (pathType == Shape_NewLayer && !first)
        {
            *pos = prevPos;
            break;
        }
        if (styles[2] && strokeStyles[styles[2]] == 0)
        {
            if (HitTestSingleStroke(shape, &prevPos, styles[2], trans, x, y, gen, tol))
                return true;
            strokeStyles.Set(styles[2]);
        }
        shape.SkipPathData(pos);
        first = false;
    }
    return false;
}
template<class Transformer>
bool HitTestShapeStrokes(const ShapeDataInterface& shape,
                         const Transformer& trans, float x, float y,
                         StrokeGenerator* gen, const ToleranceParams& tol)
{
    ShapePathType pathType;
    ShapePosInfo pos(shape.GetStartingPos());
    ShapePosInfo prevPos;
    float coord[Edge_MaxCoord];
    unsigned styles[3];
    bool first = true;
    for(;;)
    {
        prevPos = pos;
        pathType = shape.ReadPathInfo(&pos, coord, styles);
        if (pathType == Shape_EndShape)
            break;
        pos = prevPos;
        if (HitTestLayerStrokes(shape, &pos, trans, x, y, gen, tol))
            return true;
        first = false;
    }
    return false;
}
template<class Transformer>
bool HitTestFillAndStrokes(const ShapeDataInterface& shape,
                           const Transformer& trans, float x, float y,
                           StrokeGenerator* gen, const ToleranceParams& tol)
{
    if (HitTestFill(shape, trans, x, y))
    {
        return true;
    }
    if (shape.GetStrokeStyleCount())
    {
        shape.Rewind();
        return HitTestShapeStrokes(shape, trans, x, y, gen, tol);
    }
    return false;
}
}}
namespace Scaleform { namespace Render {
class MorphInterpolator : public ShapeDataInterface
{
public:
    MorphInterpolator(ShapeDataInterface* shape, MorphShapeData* morph, float ratio,
                      const ShapePosInfo& pos2);
    virtual unsigned GetFillStyleCount() const;
    virtual unsigned GetStrokeStyleCount() const;
    virtual void GetFillStyle(unsigned idx, FillStyleType* f1) const;
    virtual void GetStrokeStyle(unsigned idx, StrokeStyleType* s1) const;
    virtual unsigned GetStartingPos() const;
    virtual ShapePathType ReadPathInfo(ShapePosInfo* pos1, float* coord1, unsigned* styles1) const;
    virtual PathEdgeType ReadEdge(ShapePosInfo* pos1, float* coord1) const;
};
template bool HitTestShapeStrokes<TransformerBase>(const ShapeDataInterface& shape,
                                                   const TransformerBase& trans, float x, float y,
                                                   StrokeGenerator* gen, const ToleranceParams& tol);
}}
}   // namespace ns_Scaleform_Render_HitTestShapeStrokes_Scaleform_Render_TransformerBase

// @f4 0x1421d6840  Scaleform/render/render_shapedatadefs.h:264
typedef uint64_t (*Callback3R)(uint64_t, uint64_t, uint64_t);
extern uint64_t security_cookie;

int Scaleform_Render_ShapeDataInterface_CountPathEdges(int64_t *self,uint64_t pos)
{
  int value1;
  int index;
  uint8_t buffer48 [32];
  uint8_t buffer28 [24];
  uint64_t frame10;

  frame10 = security_cookie ^ (uint64_t)buffer48;
  index = 0;
  value1 = (int32_t)(((Callback3R)(*(uint64_t *)(*self + 0x48)))((uint64_t)(self), (uint64_t)(pos), (uint64_t)(buffer28)));
  while (value1 != 0) {
    index = index + 1;
    value1 = (int32_t)(((Callback3R)(*(uint64_t *)(*self + 0x48)))((uint64_t)(self), (uint64_t)(pos), (uint64_t)(buffer28)));
  }
  return index;
}

// @f4 0x1421d6cc0  Scaleform/render/Render_ShapeMeshProvider.cpp:1809
namespace ns_Scaleform_Render_ShapeMeshProvider_GetBounds {
extern __m128 xmm_f149f2caf149f2ca7149f2ca7149f2ca;

namespace Scaleform
{
template <class T>
struct ArrayLHLayout // src: reasoned layout of the local-heap array
{
    T* Data;
    size_t Size;
    size_t Capacity;
};

namespace Render
{
template <class T>
class Matrix2x4; // src: PC_PDB_2019 0x1421d6cc0

template <class T>
struct RectData // src: PC_PDB_2019 0x1421d6cc0
{
    T x1, y1, x2, y2;
};

template <class T>
class Rect : public RectData<T> // src: PC_PDB_2019 0x1421d6cc0
{
public:
    using RectData<T>::x1;
    using RectData<T>::y1;
    using RectData<T>::x2;
    using RectData<T>::y2;

    static T Min(T left, T right) { return left > right ? right : left; }
    static T Max(T left, T right) { return left > right ? left : right; }

    Rect Union(const Rect& other) const
    {
        Rect result;
        const T left = Min(x1, other.x1);
        const T right = Max(x2, other.x2);
        const T top = Min(y1, other.y1);
        const T bottom = Max(y2, other.y2);
        result.x1 = left;
        result.x2 = right;
        result.y1 = top;
        result.y2 = bottom;
        return result;
    }


    void SetBoundsToEmpty()
    {
        _mm_store_ps(&x1, xmm_f149f2caf149f2ca7149f2ca7149f2ca);
    }

};

struct ShapePosInfo // src: reasoned path decoder state
{
    unsigned Pos;
    int StartX, StartY, LastX, LastY;
    unsigned FillBase, StrokeBase, NumFillBits, NumStrokeBits;
    unsigned Fill0, Fill1, Stroke;
    float Scale;
    bool Initialized;

    explicit ShapePosInfo(unsigned pos)
        : Pos(pos), StartX(0), StartY(0), LastX(0), LastY(0), FillBase(0), StrokeBase(0),
          NumFillBits(0), NumStrokeBits(0), Fill0(0), Fill1(0), Stroke(0), Scale(1.0f),
          Initialized(false)
    {
    }
};

struct FillStyleType;
struct StrokeStyleType;

enum ShapePathType // src: reasoned path traversal result
{
    Shape_EndShape = 0,
    Shape_NewPath,
    Shape_NewLayer
};

enum PathEdgeType : int;
enum BoundEdges // src: reasoned bounds mode
{
    Bound_OuterEdges = 0,
    Bound_FillEdges,
    Bound_AllEdges
};

class ShapeDataInterface // src: PC_PDB_2019 0x1420b3780
{
public:
    virtual ~ShapeDataInterface();
    virtual bool IsEmpty() const;
    virtual unsigned GetFillStyleCount() const;
    virtual unsigned GetStrokeStyleCount() const;
    virtual void GetFillStyle(unsigned index, FillStyleType* style) const;
    virtual void GetStrokeStyle(unsigned index, StrokeStyleType* style) const;
    virtual unsigned GetStartingPos() const;
    virtual void Rewind() const;
    virtual ShapePathType ReadPathInfo(ShapePosInfo* pos, float* coord, unsigned* styles) const;
    virtual PathEdgeType ReadEdge(ShapePosInfo* pos, float* coord) const;
    virtual void SkipPathData(ShapePosInfo* pos) const;

private:
    int RefCount;
};

struct ShapeDataFloatLayout : ShapeDataInterface // src: reasoned layout of the morph path stream
{
    ArrayLHLayout<unsigned char> Data;
    ArrayLHLayout<FillStyleType> FillStyles;
    ArrayLHLayout<StrokeStyleType> StrokeStyles;
    size_t PathStart;
    size_t PathCount;
};

struct MorphShapeData // src: PC_PDB_2019 0x1421d52f0
{
    virtual ~MorphShapeData();
    int RefCount;
    ShapeDataInterface* pMorphTo;
    ArrayLHLayout<FillStyleType> FillStyles;
    ArrayLHLayout<StrokeStyleType> StrokeStyles;
    ShapeDataFloatLayout Shape1;
    ShapeDataFloatLayout Shape2;
};

class MeshProvider_KeySupport // src: PC_PDB_2019 0x1421d6cc0
{
protected:
    virtual ~MeshProvider_KeySupport();
    int RefCount;
    class MeshKeySet* pKeySet;
};

class ShapeMeshProvider : public MeshProvider_KeySupport // src: PC_PDB_2019 0x1421d6cc0
{
public:
    virtual Rect<float> GetBounds(const Matrix2x4<float>& m) const;

private:
    struct DrawLayerType;
    ArrayLHLayout<DrawLayerType> DrawLayers;
    ArrayLHLayout<unsigned> FillToStyleTable;
    ShapeDataInterface* pShapeData;
    MorphShapeData* pMorphData;
};

template <class Matrix>
void ExpandBoundsToPath(const ShapeDataInterface& shape, const Matrix& m, ShapePosInfo* pos,
                        float* coord, Rect<float>* bounds); // src: PC_PDB_2019 0x1421d2860

template <class Matrix>
void ExpandBoundsToStrokesSimplified(const ShapeDataInterface& shape, const Matrix& m,
                                     Rect<float>* bounds); // src: PC_PDB_2019 0x1421d3530

template <class Matrix>
Rect<float> ComputeBoundsFillAndStrokesSimplified(const ShapeDataInterface& shape, const Matrix& m,
                                                 BoundEdges edges); // src: PC_PDB_2019 0x1421d1000

// src: PC_PDB_2019 0x1421d22a0
template <class Matrix>
inline void ExpandBoundsToFill(const ShapeDataInterface& shape, const Matrix& m, Rect<float>* bounds,
                               BoundEdges edges)
{
    ShapePosInfo pos(shape.GetStartingPos());
    unsigned styles[3];
    float coord[6];
    while (shape.ReadPathInfo(&pos, coord, styles) != Shape_EndShape) {
        bool isBoundary = (styles[0] == 0) != (styles[1] == 0);
        switch (edges) {
        case Bound_FillEdges:
            isBoundary = styles[0] != styles[1];
            break;
        case Bound_AllEdges:
            isBoundary = true;
            break;
        default:
            break;
        }
        if (isBoundary)
            ExpandBoundsToPath(shape, m, &pos, coord, bounds);
        else
            shape.SkipPathData(&pos);
    }
}

template <class Matrix>
inline Rect<float> ComputeMorphBounds(const ShapeDataFloatLayout& shape, const Matrix& m, BoundEdges edges)
{
    __declspec(align(16)) Rect<float> bounds;
    bounds.SetBoundsToEmpty();
    ExpandBoundsToFill(shape, m, &bounds, edges);
    if (shape.GetStrokeStyleCount()) {
        shape.Rewind();
        ExpandBoundsToStrokesSimplified(shape, m, &bounds);
    }
    return bounds;
}

// src: PC_PDB_2019 0x1421d6cc0
Rect<float> ShapeMeshProvider::GetBounds(const Matrix2x4<float>& m) const
{
    if (pMorphData) {
        Rect<float> b1 = ComputeMorphBounds(pMorphData->Shape1, m, Bound_OuterEdges);
        Rect<float> b2 = ComputeMorphBounds(pMorphData->Shape2, m, Bound_OuterEdges);
        Rect<float> result = b1.Union(b2);
        return result;
    }
    return ComputeBoundsFillAndStrokesSimplified(*pShapeData, m, Bound_OuterEdges);
}
}
}
}   // namespace ns_Scaleform_Render_ShapeMeshProvider_GetBounds

// @f4 0x1421d7580  Scaleform/render/Render_ShapeMeshProvider.cpp:1745
namespace ns_Scaleform_Render_ShapeMeshProvider_GetFillMatrix {
namespace Scaleform {

class RefCountImplCore {
public:
    virtual ~RefCountImplCore();

private:
    long RefCount;
};

namespace Render {

class MeshBase;
class TextureManager;
class GradientData;
class MorphShapeData;
struct Scale9GridData;

template <class T> class __declspec(align(16)) Matrix2x4 {
public:
    enum NoInitType { NoInit };

    Matrix2x4() { SetIdentity(); }
    explicit Matrix2x4(NoInitType) {}

    Matrix2x4(const Matrix2x4& other) { SetMatrix(other); }

    Matrix2x4& operator=(const Matrix2x4& other)
    {
        SetMatrix(other);
        return *this;
    }

    void SetMatrix(const Matrix2x4& other)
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

    void SetIdentity()
    {
        M[0][0] = T(1);
        M[0][1] = T(0);
        M[0][2] = T(0);
        M[0][3] = T(0);
        M[1][0] = T(0);
        M[1][1] = T(1);
        M[1][2] = T(0);
        M[1][3] = T(0);
    }

    Matrix2x4 GetInverse() const
    {
        Matrix2x4 inverse;
        inverse.SetInverse(*this);
        return inverse;
    }

    void SetInverse(const Matrix2x4& other);
    Matrix2x4& Invert();
    Matrix2x4& Append(const Matrix2x4& other);

    void SetLerp(const Matrix2x4& start, const Matrix2x4& end, T ratio)
    {
        for (unsigned column = 0; column < 4; ++column) {
            M[0][column] = (end.M[0][column] - start.M[0][column]) * ratio + start.M[0][column];
            M[1][column] = (end.M[1][column] - start.M[1][column]) * ratio + start.M[1][column];
        }
    }

    Matrix2x4& Prepend(const Matrix2x4& other)
    {
        const Matrix2x4 original(*this);
        M[0][0] = original.M[0][0] * other.M[0][0] + original.M[0][1] * other.M[1][0];
        M[1][0] = original.M[1][0] * other.M[0][0] + original.M[1][1] * other.M[1][0];
        M[0][1] = original.M[0][0] * other.M[0][1] + original.M[0][1] * other.M[1][1];
        M[1][1] = original.M[1][0] * other.M[0][1] + original.M[1][1] * other.M[1][1];
        M[0][2] = M[1][2] = T(0);
        M[0][3] = original.M[0][0] * other.M[0][3] + original.M[0][1] * other.M[1][3] + original.M[0][3];
        M[1][3] = original.M[1][0] * other.M[0][3] + original.M[1][1] * other.M[1][3] + original.M[1][3];
        return *this;
    }

    T M[2][4];
};

typedef Matrix2x4<float> Matrix2F;

class HAL {
    struct VirtualTable {
        void (*earlierSlots[61])();
        TextureManager* (*GetTextureManager)(const HAL*);
    };

    const VirtualTable* Table;

public:
    TextureManager* GetTextureManager() const { return Table->GetTextureManager(this); }
};

class Renderer2DImpl {
    unsigned char EarlierFields[0x50];
    HAL* pHAL;

public:
    HAL* GetHAL() const { return pHAL; }
};

class Image {
    struct VirtualTable {
        void (*earlierSlots[22])();
        void (*GetUVGenMatrix)(Image*, Matrix2F*, TextureManager*);
    };

    const VirtualTable* Table;

public:
    void GetUVGenMatrix(Matrix2F* matrix, TextureManager* manager)
    {
        Table->GetUVGenMatrix(this, matrix, manager);
    }
};

struct ComplexFill : RefCountImplCore {
    Image* pImage;
    GradientData* pGradient;
    Matrix2F Matrix;
};

class MeshProvider {
public:
    virtual void GetFillMatrix(MeshBase* mesh, Matrix2F* matrix, unsigned layer,
                               unsigned fill, unsigned meshGenFlags);
};

class MeshBase {
    unsigned char EarlierFields[0x50];
    Renderer2DImpl* pRenderer;
    MeshProvider* pProvider;
    Scale9GridData* pScale9Grid;
    Matrix2F ViewMatrix;
    float MorphRatio;

public:
    Renderer2DImpl* GetRenderer() const { return pRenderer; }
    const Scale9GridData* GetScale9Grid() const { return pScale9Grid; }
    float GetMorphRatio() const { return MorphRatio; }
};

class ShapeMeshProvider : public RefCountImplCore, public MeshProvider {
public:
    virtual void GetFillMatrix(MeshBase* mesh, Matrix2F* matrix, unsigned layer,
                               unsigned fill, unsigned meshGenFlags);

private:
    ComplexFill* getComplexFill(unsigned layer, unsigned fill, unsigned* style) const;
    Matrix2F getMorphMatrix(unsigned layer, unsigned fill) const;
    void computeImgAdjustMatrix(const Scale9GridData* scale9Grid, unsigned layer,
                                unsigned style, Matrix2F* matrix);

    unsigned char EarlierFields[0x48];
    MorphShapeData* pMorphData;
};

// src: PC_PDB_2019 0x1421d7580
void ShapeMeshProvider::GetFillMatrix(MeshBase* mesh, Matrix2F* matrix, unsigned drawLayer,
                                      unsigned fillIndex, unsigned)
{
    unsigned imgFillStyle = 0;
    const ComplexFill* complexFill = getComplexFill(drawLayer, fillIndex, &imgFillStyle);
    if (complexFill) {
        *matrix = complexFill->Matrix;
        if (pMorphData) {
            const float morphRatio = mesh->GetMorphRatio();
            if (morphRatio != 0.0f) {
                const Matrix2F morphInverse = getMorphMatrix(drawLayer, fillIndex).GetInverse();
                matrix->SetLerp(complexFill->Matrix.GetInverse(), morphInverse, morphRatio);
                matrix->Invert();
            }
        }

        const Scale9GridData* scale9Grid = 0;
        if (mesh)
            scale9Grid = mesh->GetScale9Grid();
        if (scale9Grid) {
            Matrix2F adjustment;
            computeImgAdjustMatrix(scale9Grid, drawLayer, imgFillStyle, &adjustment);
            matrix->Prepend(adjustment.GetInverse());
        }
        if (complexFill->pImage) {
            Matrix2F uvGenMatrix(Matrix2F::NoInit);
            TextureManager* textureManager = mesh->GetRenderer()->GetHAL()->GetTextureManager();
            complexFill->pImage->GetUVGenMatrix(&uvGenMatrix, textureManager);
            matrix->Append(uvGenMatrix);
        }
    } else {
        *matrix = Matrix2F();
    }
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_ShapeMeshProvider_GetFillMatrix

// @f4 0x1421d9280  Scaleform/render/Render_ShapeMeshProvider.cpp:115
namespace ns_Scaleform_Render_MorphInterpolator_ReadEdge {
namespace Scaleform {
namespace Render {
enum PathEdgeType { Edge_EndPath, Edge_LineTo, Edge_QuadTo, Edge_CubicTo };
enum ShapePathType : int;
struct FillStyleType;
struct StrokeStyleType;

struct ShapePosInfo {
    unsigned char ReaderState[0x38];
};

class ShapeDataInterface {
public:
    virtual ~ShapeDataInterface();
    virtual bool IsEmpty() const;
    virtual unsigned int GetFillStyleCount() const;
    virtual unsigned int GetStrokeStyleCount() const;
    virtual void GetFillStyle(unsigned int index, FillStyleType* style) const;
    virtual void GetStrokeStyle(unsigned int index, StrokeStyleType* style) const;
    virtual unsigned int GetStartingPos() const;
    virtual void Rewind() const;
    virtual ShapePathType ReadPathInfo(ShapePosInfo* position, float* coordinates, unsigned int* styles) const;
    virtual PathEdgeType ReadEdge(ShapePosInfo* position, float* coordinates) const;

private:
    unsigned int RefCount;
};

class ShapeDataFloat : public ShapeDataInterface {
    unsigned char FloatPathState[0x58];
};

struct MorphShapeData {
    unsigned char StyleState[0x48];
    ShapeDataFloat Shape1;
    ShapeDataFloat Shape2;
};

class MorphInterpolator : public ShapeDataInterface {
public:
    virtual PathEdgeType ReadEdge(ShapePosInfo* position, float* coordinates) const;

private:
    const ShapeDataInterface* pShapeData;
    const MorphShapeData* pMorphData;
    float MorphRatio;
    mutable ShapePosInfo Pos2;
};

// src: PC_PDB_2019 0x1421d9280
PathEdgeType MorphInterpolator::ReadEdge(ShapePosInfo* pos1, float* coord1) const {
    if (!pMorphData)
        return pShapeData->ReadEdge(pos1, coord1);

    float coord2[6];
    PathEdgeType edge = pMorphData->Shape1.ReadEdge(pos1, coord1);
    pMorphData->Shape2.ReadEdge(&Pos2, coord2);
    if (edge != Edge_EndPath) {
        coord1[0] += (coord2[0] - coord1[0]) * MorphRatio;
        coord1[1] += (coord2[1] - coord1[1]) * MorphRatio;
        if (edge == Edge_QuadTo || edge == Edge_CubicTo) {
            coord1[2] += (coord2[2] - coord1[2]) * MorphRatio;
            coord1[3] += (coord2[3] - coord1[3]) * MorphRatio;
            if (edge == Edge_CubicTo) {
                coord1[4] += (coord2[4] - coord1[4]) * MorphRatio;
                coord1[5] += (coord2[5] - coord1[5]) * MorphRatio;
            }
        }
    }
    return edge;
}
}
}
}   // namespace ns_Scaleform_Render_MorphInterpolator_ReadEdge

// @f4 0x1421d9710  Scaleform/render/Render_ShapeMeshProvider.cpp:93
namespace ns_Scaleform_Render_MorphInterpolator_ReadPathInfo {
namespace Scaleform {
namespace Render {

enum ShapePathType {
    Shape_EndShape,
    Shape_NewPath,
    Shape_NewLayer
};

enum { Edge_MaxCoord = 6 };

struct ShapePosInfo {
    unsigned Pos;
    int StartX, StartY;
    int LastX, LastY;
    unsigned FillBase, StrokeBase;
    unsigned NumFillBits, NumStrokeBits;
    unsigned Fill0, Fill1, Stroke;
    float Sfactor;
    bool Initialized;
};

class ShapeDataInterface {
public:
    virtual ~ShapeDataInterface();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual ShapePathType ReadPathInfo(ShapePosInfo* pos, float* coord, unsigned* styles) const = 0;

    volatile int RefCount;
};

template <class C>
class Ptr {
public:
    C* pObject;
    C* operator->() const { return pObject; }
    bool operator==(const C* p) const { return pObject == p; }
};

struct MorphShapeDataLayout {
    char pad00[0x48];
    char Shape1[0x68];
    char Shape2[0x68];
};

class MorphInterpolator : public ShapeDataInterface {
public:
    virtual ShapePathType ReadPathInfo(ShapePosInfo* pos1, float* coord1, unsigned* styles1) const;

    Ptr<ShapeDataInterface> pShapeData;
    Ptr<MorphShapeDataLayout> pMorphData;
    float MorphRatio;
    mutable ShapePosInfo Pos2;
    mutable ShapePosInfo Pos2s;
};

// src: PC_PDB_2019 0x1421d9710
ShapePathType MorphInterpolator::ReadPathInfo(ShapePosInfo* pos1, float* coord1, unsigned* styles1) const
{
    if (pMorphData == 0)
        return pShapeData->ReadPathInfo(pos1, coord1, styles1);

    ShapePathType pathType = reinterpret_cast<ShapeDataInterface*>(pMorphData->Shape1)->ReadPathInfo(pos1, coord1, styles1);
    float coord2[Edge_MaxCoord];
    unsigned styles2[3];
    reinterpret_cast<ShapeDataInterface*>(pMorphData->Shape2)->ReadPathInfo(&Pos2, coord2, styles2);
    if (pathType != Shape_EndShape)
    {
        coord1[0] += (coord2[0] - coord1[0]) * MorphRatio;
        coord1[1] += (coord2[1] - coord1[1]) * MorphRatio;
    }
    return pathType;
}

}
}
}   // namespace ns_Scaleform_Render_MorphInterpolator_ReadPathInfo

// @f4 0x1421da180  Scaleform/render/Render_Matrix2x4.h:1103
namespace ns_Scaleform_Render_Matrix2x4_float_SetParlToParl {
namespace Scaleform
{
namespace Render
{

template<typename T>
class Matrix2x4
{
public:
    Matrix2x4() {}

    Matrix2x4(T sx, T shx, T tx, T shy, T sy, T ty) { SetMatrix(sx, shx, tx, shy, sy, ty); }

    void SetMatrix(T sx, T shx, T tx, T shy, T sy, T ty)
    {
        M[0][0] = sx;
        M[0][1] = shx;
        M[0][2] = 0;
        M[0][3] = tx;
        M[1][0] = shy;
        M[1][1] = sy;
        M[1][2] = 0;
        M[1][3] = ty;
    }

    Matrix2x4& Invert();

    Matrix2x4& Append(const Matrix2x4& m);

    // Sets the matrix that maps the parallelogram src onto the parallelogram dst; each is three corners (x, y pairs),
    // with the first as the origin.
    // src: PC_PDB_2019 0x1421da180
    Matrix2x4& SetParlToParl(const T* src, const T* dst)
    {
        SetMatrix(src[2] - src[0], src[4] - src[0], src[0], src[3] - src[1], src[5] - src[1], src[1]);
        Matrix2x4 d(dst[2] - dst[0], dst[4] - dst[0], dst[0], dst[3] - dst[1], dst[5] - dst[1], dst[1]);
        Invert();
        Append(d);
        return *this;
    }

    T M[2][4];
};

template Matrix2x4<float>& Matrix2x4<float>::SetParlToParl(const float* src, const float* dst);

}
}
}   // namespace ns_Scaleform_Render_Matrix2x4_float_SetParlToParl

// @f4 0x1421de320  Scaleform/render/Render_ShapeMeshProvider.cpp:1019
namespace ns_Scaleform_Render_ShapeMeshProvider_createNullMesh {
namespace Scaleform { namespace Render {
enum FillType { FillType_None = 0, FillType_Three = 3 };
struct FillData { char unk00[0x18]; unsigned __int64 qValue;
    FillData(FillType aeType); };
struct VertexFill { unsigned int uiA; unsigned int uiB; unsigned __int64 qValue; unsigned __int64 unk10; unsigned __int64 unk18; };
extern unsigned char Scaleform_Render_Matrix2x4_float_Identity[];
class VertexOutput
{
public:
    virtual void unk00();
    virtual bool addVertices(const VertexFill* apFill, unsigned int auiCount, const void* apData);
    virtual void unk10();
    virtual void addTriangles(void* apA, unsigned int auiB, void* apOut, int aiCount);
    virtual void addIndices(void* apA, unsigned int auiB, void* apOut, int aiCount);
};
class ShapeMeshProvider
{
public:
    bool createNullMesh(VertexOutput* pout, unsigned int drawLayer, unsigned int meshGenFlags);
};
// src: PC_PDB_2019 0x1421de320
bool ShapeMeshProvider::createNullMesh(VertexOutput* pout, unsigned int drawLayer, unsigned int meshGenFlags)
{
    unsigned __int64 ver = 0;
    unsigned short tri[3];
    tri[1] = 0; tri[2] = 0; tri[0] = 0;
    FillData fd(FillType_Three);
    VertexFill vfill;
    vfill.uiA = 1;
    vfill.uiB = 3;
    vfill.qValue = fd.qValue;
    vfill.unk10 = 0;
    vfill.unk18 = 0;
    if (!pout->addVertices(&vfill, 1, Scaleform_Render_Matrix2x4_float_Identity))
        return false;
    pout->addTriangles(0, 0, &ver, 1);
    pout->addIndices(0, 0, tri, 3);
    pout->unk10();
    return true;
}
}}
}   // namespace ns_Scaleform_Render_ShapeMeshProvider_createNullMesh

// @f4 0x1421de910  Scaleform/render/Render_ShapeMeshProvider.cpp:1488
namespace ns_Scaleform_Render_ShapeMeshProvider_getLayerBounds {
// src: Scaleform GFx 4.3.28, Src/Render/Render_ShapeMeshProvider.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421de910
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<class T>
class AtomicValueBase
{
};
template<class T>
class AtomicPtr : public AtomicValueBase<T*>
{
};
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
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
}
    using ContextImpl::Context;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class RenderNotify
{
};
class Context
{
};
}}}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
public:
    T x1, y1, x2, y2;
};
template <class T>
class Rect : public RectData<T>
{
public:
    inline Rect(T left, T top, T right, T bottom)          { SetRect(left, top, right, bottom); }
    inline void SetRect(T l, T t, T r, T b)                      { x1=l; y1=t; x2=r; y2=b; }
    inline Rect<T>& ExpandToPoint(T x, T y);
};
typedef Rect<float>  RectF;
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
 public:
    inline Matrix2x4();
     void     SetIdentity();
    inline void			Transform(T* x, T* y) const;
};
template<typename T>
inline Matrix2x4<T>::Matrix2x4()
{
    SetIdentity();
}
template<typename T>
inline void Matrix2x4<T>::Transform(T* x, T* y) const
{
    T tx = *x;
    T ty = *y;
    *x = M[0][0] * tx + M[0][1] * ty + M[0][3];
    *y = M[1][0] * tx + M[1][1] * ty + M[1][3];
}
template<typename T>
void    Matrix2x4<T>::SetIdentity()
{
    M[0][0] = 1.0f;
    M[0][1] = 0.0f;
    M[0][2] = 0.0f;
    M[0][3] = 0.0f;
    M[1][0] = 0.0f;
    M[1][1] = 1.0f;
    M[1][2] = 0.0f;
    M[1][3] = 0.0f;
}
typedef Matrix2x4<float> Matrix2F;
template<>
class Matrix2x4Data<float>
{
public:
    static const unsigned Rows = 2;
    __declspec(align(16)) float M[Rows][4];
};
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    };
}}
namespace Scaleform { namespace Render {
class Image;
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
}}
namespace Scaleform { namespace Render {
class StateData
{
};
}}
namespace Scaleform { namespace Render {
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
    ShapePosInfo(unsigned pos) : Pos(pos), StartX(0), StartY(0),
        LastX(0), LastY(0),         FillBase(0), StrokeBase(0), NumFillBits(0), NumStrokeBits(0),
        Fill0(0), Fill1(0), Stroke(0), Sfactor(1.0f), Initialized(false) {}
};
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
    Edge_EndPath = 0,
    Edge_MaxCoord = 6
};
struct FillStyleType
{
};
struct StrokeStyleType
{
};
class ShapeDataInterface : public RefCountBase<ShapeDataInterface, StatRender_TreeCache_Mem>
{
public:
    virtual bool     IsEmpty() const ;
    virtual unsigned GetFillStyleCount()   const = 0;
    virtual unsigned GetStrokeStyleCount() const = 0;
    virtual void GetFillStyle(unsigned idx, FillStyleType* p) const = 0;
    virtual void GetStrokeStyle(unsigned idx, StrokeStyleType* p) const = 0;
    virtual unsigned GetStartingPos() const = 0;
    virtual void Rewind() const ;
    virtual ShapePathType ReadPathInfo(ShapePosInfo* pos, float* coord, unsigned* styles) const = 0;
    virtual PathEdgeType ReadEdge(ShapePosInfo* pos, float* coord) const = 0;
    virtual void SkipPathData(ShapePosInfo* pos) const;
};
}}
namespace Scaleform { namespace Render {
typedef float CoordType;
namespace Math2D
{
inline void PointOnQuadCurve(CoordType x1, CoordType y1,
                             CoordType x2, CoordType y2,
                             CoordType x3, CoordType y3,
                             CoordType t,
                             CoordType* x, CoordType* y);
inline void PointOnCubicCurve(CoordType x1, CoordType y1,
                              CoordType x2, CoordType y2,
                              CoordType x3, CoordType y3,
                              CoordType x4, CoordType y4,
                              CoordType t,
                              CoordType* x, CoordType* y);
inline CoordType QuadCurveExtremum(CoordType x1, CoordType x2, CoordType x3);
inline void CubicCurveExtremum(CoordType x1, CoordType x2, CoordType x3, CoordType x4, CoordType* t1, CoordType* t2);
}}}
namespace Scaleform { namespace Render {
struct MeshStagingNode : public ListNode<MeshStagingNode>
{
};
class MeshProvider
{
public:
    virtual ~MeshProvider() ;
};
class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, Stat_Default_Mem>,
    public MeshProvider
{
};
class MeshBase : public RefCountBase<MeshBase, StatRender_MeshCacheMgmt_Mem>, public MeshStagingNode
{
};
class RenderQueueItem
{
};
}}
namespace Scaleform { namespace Render {
class MeshKeySet;
class MeshKeySetHandle
{
    friend class MeshKeyManager;
    AtomicPtr<MeshKeyManager> pManager;
    MeshKeySet* pKeySet;
};
class MeshProvider_KeySupport : public MeshProvider_RCImpl
{
    MeshKeySetHandle hKeySet;
};
}}
namespace Scaleform { namespace Render {
class TessBase
{
};
}}
namespace Scaleform { namespace Render {
class ShapeMeshProvider : public MeshProvider_KeySupport
{
public:
    enum I9gType
    {
        I9gNone,
        I9gNormalSlice,
        I9gMergedSlice
    };
    struct DrawLayerType
    {
        unsigned StartPos;
        unsigned StartFill;
        unsigned FillCount;
        unsigned StrokeStyle;
        I9gType  Image9GridType;
    };
    unsigned GetLayerStartPos(unsigned drawLayer) const { return DrawLayers[drawLayer].StartPos; }
private:
    RectF getLayerBounds(unsigned drawLayer) const;
    ArrayLH_POD<DrawLayerType>  DrawLayers;
    ArrayLH_POD<unsigned>       FillToStyleTable;
    Ptr<ShapeDataInterface>     pShapeData;
};
}}
namespace Scaleform { namespace Render {
template<class Transformer>
void ExpandBoundsToPath(const ShapeDataInterface& shape, const Transformer& trans,
                        ShapePosInfo* pos, float* coord, RectF* bounds)
{
    trans.Transform(&coord[0], &coord[1]);
    bounds->ExpandToPoint(coord[0], coord[1]);
    float lastX = coord[0];
    float lastY = coord[1];
    PathEdgeType edgeType;
    while((edgeType = shape.ReadEdge(pos, coord)) != Edge_EndPath)
    {
        if(edgeType == Edge_LineTo)
        {
            trans.Transform(&coord[0], &coord[1]);
            bounds->ExpandToPoint(coord[0], coord[1]);
            lastX = coord[0];
            lastY = coord[1];
        }
        else
        if(edgeType == Edge_QuadTo)
        {
            trans.Transform(&coord[0], &coord[1]);
            trans.Transform(&coord[2], &coord[3]);
            float x, y, t;
            t = Math2D::QuadCurveExtremum(lastX, coord[0], coord[2]);
            if (t > 0 && t < 1)
            {
                Math2D::PointOnQuadCurve(lastX, lastY,
                                         coord[0], coord[1],
                                         coord[2], coord[3],
                                         t, &x, &y);
                bounds->ExpandToPoint(x, y);
            }
            t = Math2D::QuadCurveExtremum(lastY, coord[1], coord[3]);
            if (t > 0 && t < 1)
            {
                Math2D::PointOnQuadCurve(lastX, lastY,
                                         coord[0], coord[1],
                                         coord[2], coord[3],
                                         t, &x, &y);
                bounds->ExpandToPoint(x, y);
            }
            bounds->ExpandToPoint(coord[2], coord[3]);
            lastX = coord[2];
            lastY = coord[3];
        }
        else
        if(edgeType == Edge_CubicTo)
        {
            trans.Transform(&coord[0], &coord[1]);
            trans.Transform(&coord[2], &coord[3]);
            trans.Transform(&coord[3], &coord[4]);
            float x, y, t1, t2;
            Math2D::CubicCurveExtremum(lastX, coord[0], coord[2], coord[4], &t1, &t2);
            if (t1 > 0 && t1 < 1)
            {
                Math2D::PointOnCubicCurve(lastX, lastY,
                                          coord[0], coord[1],
                                          coord[2], coord[3],
                                          coord[4], coord[5],
                                          t1, &x, &y);
                bounds->ExpandToPoint(x, y);
            }
            if (t2 > 0 && t2 < 1)
            {
                Math2D::PointOnCubicCurve(lastX, lastY,
                                          coord[0], coord[1],
                                          coord[2], coord[3],
                                          coord[4], coord[5],
                                          t2, &x, &y);
                bounds->ExpandToPoint(x, y);
            }
            Math2D::CubicCurveExtremum(lastY, coord[1], coord[3], coord[5], &t1, &t2);
            if (t1 > 0 && t1 < 1)
            {
                Math2D::PointOnCubicCurve(lastX, lastY,
                                          coord[0], coord[1],
                                          coord[2], coord[3],
                                          coord[4], coord[5],
                                          t1, &x, &y);
                bounds->ExpandToPoint(x, y);
            }
            if (t2 > 0 && t2 < 1)
            {
                Math2D::PointOnCubicCurve(lastX, lastY,
                                          coord[0], coord[1],
                                          coord[2], coord[3],
                                          coord[4], coord[5],
                                          t2, &x, &y);
                bounds->ExpandToPoint(x, y);
            }
            bounds->ExpandToPoint(coord[4], coord[5]);
            lastX = coord[4];
            lastY = coord[5];
        }
    }
}
}}
namespace Scaleform { namespace Render {
class HALNotify : public ListNode<HALNotify>
{
};
}}
namespace Scaleform { namespace Render {
RectF ShapeMeshProvider::getLayerBounds(unsigned drawLayer) const
{
    ShapePosInfo pos(GetLayerStartPos(drawLayer));
    ShapePathType pathType;
    float coord[Edge_MaxCoord];
    unsigned styles[3];
    bool first = true;
    RectF bounds(1e30f, 1e30f, -1e30f, -1e30f);
    Matrix2F im;
    while((pathType = pShapeData->ReadPathInfo(&pos, coord, styles)) != Shape_EndShape)
    {
        if (!first && pathType == Shape_NewLayer)
            break;
        first = false;
        if (styles[0] || styles[1])
        {
            ExpandBoundsToPath(*pShapeData, im, &pos, coord, &bounds);
        }
        else
        {
            pShapeData->SkipPathData(&pos);
        }
    }
    return bounds;
}
}}
}   // namespace ns_Scaleform_Render_ShapeMeshProvider_getLayerBounds
