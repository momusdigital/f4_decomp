// Scaleform::GFx::AS3::Instances::fl_display::BitmapData::draw
// src: PC_PDB_2019 0x142259000
// src: Scaleform GFx 4.3.28 Src/GFx/AS3/Obj/Display/AS3_Obj_Display_BitmapData.cpp:474 (function body)

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned int     UInt32;
typedef long             SInt32;

namespace GFx {

// src: Scaleform GFx 4.3.28 Src/GFx/GFx_ASString.h
class ASStringManager;
class ASStringNode
{
public:
    const char*      pData;
    ASStringManager* pManager;
    ASStringNode*    pNextAlloc;
    int              RefCount;
    UInt32           HashFlags;
    UInt32           Size;
    void ReleaseNode();
    void Release() { if (--RefCount == 0) ReleaseNode(); }
};

class ASString
{
public:
    ASStringNode* pNode;
    ~ASString() { pNode->Release(); }
};

} // namespace GFx

namespace Render {

// src: Scaleform GFx 4.3.28 Src/Render/Render_Types2D.h (Rect)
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
    using RectData<T>::x1;
    using RectData<T>::y1;
    using RectData<T>::x2;
    using RectData<T>::y2;

    inline Rect()                                 { SetRect(0, 0, 0, 0); }
    inline Rect(const Rect<T> &rc)                { SetRect(rc); }
    inline Rect(T left, T top, T right, T bottom) { SetRect(left, top, right, bottom); }

    inline void SetRect(T l, T t, T r, T b)       { x1=l; y1=t; x2=r; y2=b; }
    inline void SetRect(const Rect<T> &rc)        { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }

    inline const Rect<T>& operator = (const Rect<T> &r) { SetRect(r); return *this; }
};

// src: Scaleform GFx 4.3.28 Src/Render/Render_Twips.h:28
inline float TwipsToPixels(float x) { return x * 0.05f; }

// src: Scaleform GFx 4.3.28 Src/Render/Render_Matrix2x4.h
template <typename T>
class Matrix2x4Data
{
public:
    static const unsigned Rows = 2;
    T   M[Rows][4];
};

template <>
class Matrix2x4Data<float>
{
public:
    static const unsigned Rows = 2;
    __declspec(align(16)) float M[Rows][4];
};

template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
public:
    using Matrix2x4Data<T>::M;

    inline Matrix2x4() { SetIdentity(); }
    inline Matrix2x4(const Matrix2x4 &m) { SetMatrix(m); }
    inline Matrix2x4(T v0, T v1, T v2, T v3, T v4, T v5, T v6, T v7)
    {
        SetMatrix(v0, v1, v2, v3, v4, v5, v6, v7);
    }

    inline void SetMatrix(const Matrix2x4 &m)
    {
        M[0][0] = m.M[0][0];
        M[0][1] = m.M[0][1];
        M[0][2] = m.M[0][2];
        M[0][3] = m.M[0][3];
        M[1][0] = m.M[1][0];
        M[1][1] = m.M[1][1];
        M[1][2] = m.M[1][2];
        M[1][3] = m.M[1][3];
    }

    inline void SetMatrix(T v0_Sx, T v1_ShX, T v2_0, T v3_Tx, T v4_Shy, T v5_Sy, T v6_0, T v7_Ty)
    {
        M[0][0] = v0_Sx;
        M[0][1] = v1_ShX;
        M[0][2] = v2_0;
        M[0][3] = v3_Tx;
        M[1][0] = v4_Shy;
        M[1][1] = v5_Sy;
        M[1][2] = v6_0;
        M[1][3] = v7_Ty;
    }

    void SetIdentity()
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

    Matrix2x4& Append(const Matrix2x4& m);

    Matrix2x4& Prepend(const Matrix2x4& m)
    {
        Matrix2x4 t = *this;
        M[0][0] = t.M[0][0] * m.M[0][0] + t.M[0][1] * m.M[1][0];
        M[1][0] = t.M[1][0] * m.M[0][0] + t.M[1][1] * m.M[1][0];
        M[0][1] = t.M[0][0] * m.M[0][1] + t.M[0][1] * m.M[1][1];
        M[1][1] = t.M[1][0] * m.M[0][1] + t.M[1][1] * m.M[1][1];
        M[0][2] = M[1][2] = 0;
        M[0][3] = t.M[0][0] * m.M[0][3] + t.M[0][1] * m.M[1][3] + t.M[0][3];
        M[1][3] = t.M[1][0] * m.M[0][3] + t.M[1][1] * m.M[1][3] + t.M[1][3];
        return *this;
    }

    static Matrix2x4 Scaling(T sx, T sy)
    {
        return Matrix2x4(sx,  0.0, 0.0, 0.0,
                         0.0, sy,  0.0, 0.0);
    }

    Matrix2x4& PrependScaling(T sx, T sy) { return Prepend(Scaling(sx, sy)); }
    Matrix2x4& PrependScaling(T scale)    { return PrependScaling(scale, scale); }
};

typedef Matrix2x4<float> Matrix2F;

// src: Scaleform GFx 4.3.28 Src/Render/Render_CxForm.h
class Cxform
{
public:
    __declspec(align(16)) float M[2][4];
    Cxform();
};

enum BlendMode
{
    Blend_None
};

class Image
{
};
class TreeNode;

// src: Scaleform GFx 4.3.28 Src/Render/Render_DrawableImage.h
class DrawableImage : public Image
{
public:
    void Draw(Image* source, const Matrix2F& matrix, const Cxform& cform, BlendMode blendMode,
              const Rect<SInt32>* clipRect, bool smoothing);
    void Draw(TreeNode* source, const Matrix2F& matrix, const Cxform& cform, BlendMode blendMode,
              const Rect<SInt32>* clipRect);
};

} // namespace Render

namespace GFx {

class MovieImpl
{
public:
    void UpdateAllRenderNodes();
};

// src: Scaleform GFx 4.3.28 Src/GFx/GFx_ASMovieRootBase.h:57
class ASMovieRootBase
{
    UPInt       Unknown00[2];   // +0x00 (fields this function does not use)
    MovieImpl*  pMovieImpl;     // +0x10
public:
    MovieImpl* GetMovieImpl() const { return pMovieImpl; }
};

class DisplayObjectBase
{
public:
    Render::TreeNode* GetRenderNode() const;
};

class DisplayObject : public DisplayObjectBase
{
};

namespace AS3 {

class VM;
class VMAppDomain;
class Object;
class Class;
class Traits;
class MovieRoot;

namespace ClassTraits { class Traits; }

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_Value.h
class Value
{
public:
    enum KindType
    {
        kUndefined = 0,
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kThunk,
        kMethodInd,
        kVTableInd,
        kInstanceTraits,
        kClassTraits
    };

    ~Value()
    {
        Release();
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & kindMask); }
    bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }
    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }

private:
    enum { kindMask = 0x1F, weakRefMask = 0x200 };

    void ReleaseInternal();
    void ReleaseWeakRef();

    void Release()
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }

    UInt32  Flags;
    void*   Bonus;
    void*   value[2];
};

// Q14: Value::Value(Object*) (0x142065d50) is called by address; it returns the new Value through the hidden result pointer, as the constructor does
Value Scaleform_GFx_AS3_Value_ctor_Object(Object* v);

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_VM.h
class VM
{
public:
    enum ErrorID
    {
        eInvalidArgumentError = 1508,
        eArgumentError        = 2015
    };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm);
        ErrorID      ID;
        GFx::ASString Message;
    };

    bool IsOfType(const Value& v, const ClassTraits::Traits& ctr) const;
    bool IsOfType(const Value& v, const char* type_name, VMAppDomain& appDomain);

    VMAppDomain& GetCurrentAppDomain() const { return *CurrentDomain; }

private:
    char            Unknown00[0x1a0];   // +0x00 (fields this function does not use)
    VMAppDomain*    CurrentDomain;      // +0x1a0
};

// VM::ThrowArgumentError (called by address)
void Scaleform_GFx_AS3_VM_ThrowArgumentError(VM* vm, const VM::Error& e);

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_MovieRoot.h
class ASVM : public VM
{
    char            Unknown1a8[0x2d0 - 0x1a8];  // (fields this function does not use)
    MovieRoot*      pMovieRoot;                 // +0x2d0
public:
    inline GFx::MovieImpl* GetMovieImpl() const;
};

class MovieRoot : public GFx::ASMovieRootBase
{
};

inline GFx::MovieImpl* ASVM::GetMovieImpl() const
{
    return pMovieRoot->GetMovieImpl();
}

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_Traits.h
class Traits
{
    char    Unknown00[0x80];    // +0x00 (fields this function does not use)
    VM*     pVM;                // +0x80
public:
    VM& GetVM() const { return *pVM; }
};

// Traits::GetConstructor (called by address)
Class& Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All(Traits* traits);

namespace ClassTraits {
class Traits : public AS3::Traits
{
};
}

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_Object.h
class Object
{
    char            Unknown00[0x28];    // +0x00 (fields this function does not use)
protected:
    AS3::Traits*    pTraits;            // +0x28
public:
    AS3::Traits& GetTraits() const { return *pTraits; }
    VM& GetVM() const { return pTraits->GetVM(); }
    Class& GetClass() const { return Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All(pTraits); }
};

class Class : public Object
{
public:
    const ClassTraits::Traits& GetClassTraits() const { return static_cast<const ClassTraits::Traits&>(GetTraits()); }
};

namespace Instances {
namespace fl { class Object : public AS3::Object { }; }

namespace fl_geom {
class Matrix
{
public:
    Render::Matrix2F GetMatrixF() const;
};

class ColorTransform;

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/Obj/Geom/AS3_Obj_Geom_Rectangle.h
class Rectangle : public fl::Object
{
    char            Unknown30[0x10];    // +0x30 (fields this function does not use)
public:
    double GetX() const      { return x; }
    double GetY() const      { return y; }
    double GetWidth() const  { return width; }
    double GetHeight() const { return height; }
    double height;  // +0x40
    double width;   // +0x48
    double x;       // +0x50
    double y;       // +0x58
};
}

namespace fl_display {
// src: Scaleform GFx 4.3.28 Src/GFx/AS3/Obj/Display/AS3_Obj_Display_DisplayObject.h
class DisplayObject : public fl::Object
{
    char                    Unknown30[0x30];    // +0x30 (fields this function does not use)
public:
    bool HasDisplayObject() const { return pDispObj != 0; }
    GFx::DisplayObject*     pDispObj;           // +0x60
};

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/Obj/Display/AS3_Obj_Display_BitmapData.h
class BitmapData : public fl::Object
{
public:
    void draw(const Value& result, Instances::fl::Object* source, Instances::fl_geom::Matrix* matrix,
              Instances::fl_geom::ColorTransform* colorTransform, const ASString& blendMode,
              Instances::fl_geom::Rectangle* clipRect, bool smoothing);
    Render::DrawableImage* getDrawableImageFromBitmapData(Instances::fl_display::BitmapData* sourceBitmapData);
    Render::Rect<SInt32> RectangleToRect(const Instances::fl_geom::Rectangle& rect)
    {
        return Render::Rect<SInt32>((SInt32)rect.GetX(), (SInt32)rect.GetY(),
            (SInt32)(rect.GetX() + rect.GetWidth()),
            (SInt32)(rect.GetY() + rect.GetHeight()));
    }
};
}
} // namespace Instances

namespace ClassTraits { namespace fl_geom {
class ColorTransform
{
public:
    static Render::Cxform GetCxformFromColorTransform(Instances::fl_geom::ColorTransform* value);
};
}}

namespace Classes { namespace fl_display {
class BlendMode
{
public:
    static Render::BlendMode GetBlendMode(const ASString& mode);
};
}}

namespace Instances { namespace fl_display {

using Render::Rect;
using Render::Matrix2F;
using Render::Cxform;
using Render::DrawableImage;

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/Obj/Display/AS3_Obj_Display_BitmapData.cpp:474
void BitmapData::draw(const Value& result, Instances::fl::Object* source, Instances::fl_geom::Matrix* matrix, Instances::fl_geom::ColorTransform* colorTransform, const ASString& blendMode, Instances::fl_geom::Rectangle* clipRect, bool smoothing)
{
    if ( !source )
        return Scaleform_GFx_AS3_VM_ThrowArgumentError(&GetVM(), VM::Error(VM::eInvalidArgumentError, GetVM()));

    // Convert given parameters.
    Matrix2F mtx;
    if ( matrix )
        mtx.Append(matrix->GetMatrixF());

    Cxform cx;
    if ( colorTransform )
        cx = ClassTraits::fl_geom::ColorTransform::GetCxformFromColorTransform(colorTransform);

    Render::BlendMode blend = Classes::fl_display::BlendMode::GetBlendMode(blendMode);

    Rect<SInt32> clip;
    if ( clipRect )
        clip = RectangleToRect(*clipRect);

    DrawableImage* image = getDrawableImageFromBitmapData(this);
    if (!image)
        return Scaleform_GFx_AS3_VM_ThrowArgumentError(&GetVM(), VM::Error(VM::eArgumentError, GetVM()));

    if ( GetVM().IsOfType(Scaleform_GFx_AS3_Value_ctor_Object(source), GetClass().GetClassTraits()))
    {
        Instances::fl_display::BitmapData* sourceBitmapData = static_cast<Instances::fl_display::BitmapData*>(source);
        DrawableImage* sourceImage = getDrawableImageFromBitmapData(sourceBitmapData);
        image->Draw(sourceImage, mtx, cx, blend, clipRect ? &clip : 0, smoothing);
    }
    else if ( GetVM().IsOfType(Scaleform_GFx_AS3_Value_ctor_Object(source), "flash.display.DisplayObject", GetVM().GetCurrentAppDomain()))
    {
        // In the case we are drawing a DisplayObject, make sure to convert Twips -> Pixels.
        mtx.PrependScaling(Render::TwipsToPixels(1.0f));

        Instances::fl_display::DisplayObject* displayObject = static_cast<Instances::fl_display::DisplayObject*>(source);
        if (!displayObject->HasDisplayObject())
            return;
        Render::TreeNode* node = displayObject->pDispObj->GetRenderNode();

        // Force any active Shape drawing to be pushed into a TreeShape tree
        ASVM& asvm = static_cast<ASVM&>(GetVM());
        asvm.GetMovieImpl()->UpdateAllRenderNodes();

        image->Draw(node, mtx, cx, blend, clipRect ? &clip : 0);
    }
    else
    {
        Scaleform_GFx_AS3_VM_ThrowArgumentError(&GetVM(), VM::Error(VM::eInvalidArgumentError, GetVM()));
    }
}

}} // namespace Instances::fl_display

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
