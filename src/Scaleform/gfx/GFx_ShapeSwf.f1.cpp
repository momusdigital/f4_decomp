// Functions of Scaleform/gfx/GFx_ShapeSwf in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x14231a1e0  Scaleform/gfx/GFx_ShapeSwf.cpp:1233
namespace ns_Scaleform_GFx_ShapeDataBase_ComputeBound {
namespace Scaleform {
namespace Render {
template <class T> class Matrix2x4 {
public:
    Matrix2x4() {
        _mm_store_ps(matrix[0], _mm_setr_ps(1, 0, 0, 0));
        _mm_store_ps(matrix[1], _mm_setr_ps(0, 1, 0, 0));
    }

private:
    T matrix[2][4];
};
template <class T> class Rect {
public:
    Rect(T left, T top, T right, T bottom) : x1(left), y1(top), x2(right), y2(bottom) {}
    T x1, y1, x2, y2;
};

struct FillStyleType;
struct StrokeStyleType;
enum ShapePathType { Shape_EndShape, Shape_NewPath, Shape_NewLayer };
enum PathEdgeType : int;

struct ShapePosInfo {
    explicit ShapePosInfo(unsigned pos)
        : Pos(pos), StartX(0), StartY(0), LastX(0), LastY(0), FillBase(0), StrokeBase(0),
          NumFillBits(0), NumStrokeBits(0), Fill0(0), Fill1(0), Stroke(0), Scale(1.0f), Initialized(false) {}

    unsigned Pos;
    int StartX, StartY;
    int LastX, LastY;
    unsigned FillBase, StrokeBase;
    unsigned NumFillBits, NumStrokeBits;
    unsigned Fill0, Fill1, Stroke;
    float Scale;
    bool Initialized;
};

class ShapeDataInterface {
public:
    virtual ~ShapeDataInterface();
    virtual bool IsEmpty() const;
    virtual unsigned GetFillStyleCount() const;
    virtual unsigned GetStrokeStyleCount() const;
    virtual void GetFillStyle(unsigned, FillStyleType*) const;
    virtual void GetStrokeStyle(unsigned, StrokeStyleType*) const;
    virtual unsigned GetStartingPos() const;
    virtual void Rewind() const;
    virtual ShapePathType ReadPathInfo(ShapePosInfo*, float*, unsigned*) const;
    virtual PathEdgeType ReadEdge(ShapePosInfo*, float*) const;
    virtual void SkipPathData(ShapePosInfo*) const;
};

template <class Transformer>
void ExpandBoundsToPath(const ShapeDataInterface&, const Transformer&, ShapePosInfo*, float*, Rect<float>*);
}
namespace GFx {
class ShapeDataBase : public Render::ShapeDataInterface {
public:
    void ComputeBound(Render::Rect<float>* result) const;
};

enum BoundEdges { Bound_Outer, Bound_Fill, Bound_All };

inline bool IsBoundEdge(const unsigned* styles, BoundEdges edges) {
    switch (edges) {
    case Bound_Outer:
        return (styles[0] == 0) != (styles[1] == 0);
    case Bound_Fill:
        return styles[0] != styles[1];
    case Bound_All:
        return true;
    }
    return false;
}

// src: PC_PDB_2019 0x14231a1e0
void ShapeDataBase::ComputeBound(Render::Rect<float>* r) const {
    __declspec(align(16)) Render::Matrix2x4<float> identity;
    __declspec(align(16)) Render::Rect<float> bounds(1e30f, 1e30f, -1e30f, -1e30f);
    Render::ShapePosInfo pos(GetStartingPos());
    unsigned styles[3];
    float coordinates[6];
    while (ReadPathInfo(&pos, coordinates, styles) != Render::Shape_EndShape) {
        if (IsBoundEdge(styles, Bound_Outer))
            Render::ExpandBoundsToPath(*this, identity, &pos, coordinates, &bounds);
        else
            SkipPathData(&pos);
    }
    r->x1 = bounds.x1;
    r->y1 = bounds.y1;
    r->x2 = bounds.x2;
    r->y2 = bounds.y2;
}
}
}
}   // namespace ns_Scaleform_GFx_ShapeDataBase_ComputeBound

// @f4 0x14231a3e0  Scaleform/gfx/GFx_ShapeSwf.cpp:1603
namespace ns_Scaleform_GFx_ImageShapeCharacterDef_DefPointTestLocal {
// src: PC_PDB_2019 0x14231a3e0
// Scaleform::GFx::ImageShapeCharacterDef::DefPointTestLocal

struct RectF
{
    float x1;
    float y1;
    float x2;
    float y2;
};

struct PointF
{
    float x;
    float y;
};

struct Matrix2x4F
{
    float m[2][4];
};

struct ShapeDataInterface;

struct BoundsSource
{
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void GetBounds(RectF* bounds) const;
};

struct ShapeMeshProvider
{
    void* vtable;
    int64_t refCount;
    BoundsSource bounds;
};

struct DisplayObjectBase;

extern Matrix2x4F Scaleform_Render_Matrix2x4_float_Identity;
bool Scaleform_Render_HitTestFill_Scaleform_Render_Matrix2x4_float(const ShapeDataInterface& shape, const Matrix2x4F& matrix, float x, float y);

struct ImageShapeCharacterDef
{
    void* vtable;
    int64_t refCount;
    void* pHeap;
    uint32_t resourceId;
    uint32_t flags;
    ShapeMeshProvider* pImage;
    ShapeDataInterface* pShape;

    bool DefPointTestLocal(const PointF& pt, bool testShape, const DisplayObjectBase* pinst) const;
};

bool ImageShapeCharacterDef::DefPointTestLocal(const PointF& pt, bool testShape, const DisplayObjectBase* pinst) const
{
    RectF b;
    pImage->bounds.GetBounds(&b);
    if (pt.x <= b.x2 && pt.x >= b.x1 && pt.y <= b.y2 && pt.y >= b.y1)
    {
        if (testShape)
            return Scaleform_Render_HitTestFill_Scaleform_Render_Matrix2x4_float(*pShape, Scaleform_Render_Matrix2x4_float_Identity, pt.x, pt.y);
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_GFx_ImageShapeCharacterDef_DefPointTestLocal

// @f4 0x14231a680  Scaleform/gfx/GFx_ShapeSwf.cpp:1522
namespace ns_Scaleform_GFx_SwfShapeCharacterDef_GetBoundsLocal {
namespace Scaleform {
namespace Render {
template <class T>
struct Rect {
    T x1, y1, x2, y2;

    bool IsNull() const { return x1 >= x2 || y1 >= y2; }
};
}

namespace GFx {

class ShapeDataBase {
public:
    virtual void vf000();
    virtual void vf008();
    virtual void vf010();
    virtual void vf018();
    virtual void vf020();
    virtual void vf028();
    virtual void vf030();
    virtual void vf038();
    virtual void vf040();
    virtual void vf048();
    virtual void vf050();
    virtual void GetRectBoundsLocal(Render::Rect<float>* apRect) const;
};

class BoundsProvider {
public:
    virtual void vf000();
    virtual void vf008();
    virtual void vf010();
    virtual void vf018();
    virtual void vf020();
    virtual const Render::Rect<float>& GetRectBound(Render::Rect<float>* apTemp) const;
};

class ShapeHolderBase {
public:
    virtual void vf000();
    uint64_t unk08;
};

class ShapeHolder : public ShapeHolderBase, public BoundsProvider {
public:
};

class SwfShapeCharacterDef {
public:
    virtual void vf000();
    uint64_t unk08, unk10, unk18;
    ShapeHolder* pHolder;
    ShapeDataBase* pShapeData;

    virtual Render::Rect<float> GetBoundsLocal(float afSomething) const;
};

// src: PC_PDB_2019 0x14231a680
Render::Rect<float> SwfShapeCharacterDef::GetBoundsLocal(float) const
{
    Render::Rect<float> temp;
    Render::Rect<float> bnd;
    pShapeData->GetRectBoundsLocal(&bnd);
    const Render::Rect<float>* result;
    if (!bnd.IsNull()) {
        temp.x1 = bnd.x1;
        temp.y1 = bnd.y1;
        temp.x2 = bnd.x2;
        temp.y2 = bnd.y2;
        result = &temp;
    } else {
        result = &pHolder->GetRectBound(&temp);
    }
    float y2 = result->y2;
    float x2 = result->x2;
    float y1 = result->y1;
    float x1 = result->x1;
    Render::Rect<float> out;
    out.x1 = x1;
    out.y1 = y1;
    out.x2 = x2;
    out.y2 = y2;
    return out;
}

}
}
}   // namespace ns_Scaleform_GFx_SwfShapeCharacterDef_GetBoundsLocal

// @f4 0x14231a880  Scaleform/gfx/GFx_ShapeSwf.cpp:1529
namespace ns_Scaleform_GFx_SwfShapeCharacterDef_GetRectBoundsLocal {
namespace Scaleform
{
namespace Render
{
    // src: Scaleform SDK (RectData<T>)
    template <class T>
    struct RectData
    {
        T x1, y1, x2, y2;
    };

    // src: Scaleform SDK (Rect<T>, reduced)
    template <class T>
    class Rect : public RectData<T>
    {
    public:
        Rect() {}
        Rect(T l, T t, T r, T b) { this->x1 = l; this->y1 = t; this->x2 = r; this->y2 = b; }
        Rect(const Rect<T>& rc) { SetRect(rc); }

        void SetRect(T l, T t, T r, T b) { this->x1 = l; this->y1 = t; this->x2 = r; this->y2 = b; }
        void SetRect(const Rect<T>& r) { SetRect(r.x1, r.y1, r.x2, r.y2); }

        bool IsEmpty() const { return (this->x1 >= this->x2) || (this->y1 >= this->y2); }
    };
}

typedef Render::Rect<float> RectF;

namespace GFx
{
    // src: Scaleform SDK (ShapeDataBase, reduced to the slots used here)
    class ShapeDataBase
    {
    public:
        virtual ~ShapeDataBase();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual void Unk04();
        virtual void Unk05();
        virtual void Unk06();
        virtual void Unk07();
        virtual void Unk08();
        virtual void Unk09();
        virtual void Unk10();
        virtual void Unk11();
        virtual void Unk12();
        virtual RectF GetRectBounds() const;    // slot 13
    };

    // src: Scaleform SDK (ShapeBaseCharacterDef, reduced to the slots used here)
    class ShapeBaseCharacterDef
    {
    public:
        virtual ~ShapeBaseCharacterDef();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual void Unk04();
        virtual void Unk05();
        virtual void Unk06();
        virtual RectF GetBoundsLocal(float morphRatio) const;       // slot 7
        virtual RectF GetRectBoundsLocal(float morphRatio) const;   // slot 8
    };

    // src: Scaleform SDK (SwfShapeCharacterDef)
    class SwfShapeCharacterDef : public ShapeBaseCharacterDef
    {
    public:
        virtual RectF GetRectBoundsLocal(float mr) const;

        char unk08[0x20];
        ShapeDataBase* pShape;      // 28 (Ptr<ShapeDataBase>)
    };
}
}

// src: PC_PDB_2019 0x14231a880 (Scaleform SDK)
Scaleform::RectF Scaleform::GFx::SwfShapeCharacterDef::GetRectBoundsLocal(float mr) const
{
    RectF rbnd = pShape->GetRectBounds();
    return !rbnd.IsEmpty() ? rbnd : GetBoundsLocal(mr);
}
}   // namespace ns_Scaleform_GFx_SwfShapeCharacterDef_GetRectBoundsLocal
