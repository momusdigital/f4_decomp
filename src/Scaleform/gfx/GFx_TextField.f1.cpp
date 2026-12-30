// Functions of Scaleform/gfx/GFx_TextField in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x1422931a0  Scaleform/gfx/GFx_TextField.cpp:1347
namespace ns_Scaleform_GFx_TextField_GetBounds {
namespace Scaleform {
namespace Render {

template <class T>
class Rect
{
public:
    T x1, y1, x2, y2;
};

template <class T>
class Matrix2x4
{
public:
    T M[2][4];
    void EncloseTransform(Rect<T>* pr, const Rect<T>& r) const;
    Rect<T> EncloseTransform(const Rect<T>& r) const
    {
        Rect<T> out;
        EncloseTransform(&out, r);
        return out;
    }
};

namespace Text {
class DocView
{
public:
    const Rect<float>& GetViewRect();
};
}
}

namespace GFx {

class DisplayObjectBase
{
public:
    virtual void vf0();
};

class InteractiveObject : public DisplayObjectBase
{
public:
    char pad[0xe0 - 8];
};

class TextField : public InteractiveObject
{
public:
    virtual Render::Rect<float> GetBounds(const Render::Matrix2x4<float>& t) const;
    Render::Text::DocView* pDocument;
};

// src: PC_PDB_2019 0x1422931a0
Render::Rect<float> TextField::GetBounds(const Render::Matrix2x4<float>& t) const
{
    return t.EncloseTransform(pDocument->GetViewRect());
}

}
}
}   // namespace ns_Scaleform_GFx_TextField_GetBounds

// @f4 0x142293470  Scaleform/gfx/GFx_TextField.cpp:1805
namespace ns_Scaleform_GFx_TextField_GetCursorBounds {
namespace Scaleform {
namespace Render {

template <class T>
class RectData
{
public:
    T x1, y1, x2, y2;
};

template <>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
    float y1, x2, y2;
};

template <class T>
class Rect : public RectData<T>
{
public:
    Rect() { SetRect(0, 0, 0, 0); }
    Rect(const Rect& rc) { SetRect(rc); }

    void SetRect(T l, T t, T r, T b) { x1 = l; y1 = t; x2 = r; y2 = b; }
    void SetRect(const Rect& rc) { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
};

typedef Rect<float> RectF;

namespace Text {

class EditorKit;

class DocView
{
public:
    bool HasEditorKit() const { return pEditorKit != 0; }
    EditorKit* GetEditorKit() const { return pEditorKit; }
    int GetHScrollOffset();
    int GetVScrollOffset();

    unsigned char reserved[0xd8];
    EditorKit* pEditorKit;
};

} // namespace Text
} // namespace Render

bool Scaleform_GFx_Text_EditorKit_CalcCursorRectOnScreen(void* editorKit, unsigned __int64 charIndex,
                   Scaleform::Render::RectF* pcursorRect,
                   unsigned int* plineIndex, unsigned int* pglyphIndex,
                   bool avoidComposStr, void* plineAlignment);
unsigned int Scaleform_Render_Text_DocView_GetHScrollOffset(void* docView);
unsigned int Scaleform_Render_Text_DocView_GetVScrollOffset(void* docView);

namespace GFx {

class TextField
{
public:
    Scaleform::Render::RectF GetCursorBounds(unsigned __int64 cursorPos,
                                             float* phscroll, float* pvscroll);

    unsigned char reserved[0xe0];
    Scaleform::Render::Text::DocView* pDocument;
};

} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x142293470
Scaleform::Render::RectF Scaleform::GFx::TextField::GetCursorBounds(
    unsigned __int64 cursorPos, float* phscroll, float* pvscroll)
{
    if (pDocument->HasEditorKit())
    {
        Scaleform::Render::Text::EditorKit* peditor = pDocument->GetEditorKit();
        Scaleform::Render::RectF newCursorRect;
        if (Scaleform_GFx_Text_EditorKit_CalcCursorRectOnScreen(peditor, cursorPos, &newCursorRect, 0, 0, false, 0))
        {
            if (phscroll)
                *phscroll = float(Scaleform_Render_Text_DocView_GetHScrollOffset(pDocument));
            if (pvscroll)
                *pvscroll = float(Scaleform_Render_Text_DocView_GetVScrollOffset(pDocument));
            return newCursorRect;
        }
    }
    if (phscroll)
        *phscroll = 0;
    if (pvscroll)
        *pvscroll = 0;
    return Scaleform::Render::RectF();
}
}   // namespace ns_Scaleform_GFx_TextField_GetCursorBounds

// @f4 0x142294380  Scaleform/gfx/GFx_TextField.cpp:804
namespace ns_Scaleform_GFx_TextField_GetPosition {
namespace Scaleform {
template <class T> class Ptr;

namespace Render {
template <class T> class Matrix2x4 {
public:
    Matrix2x4()
    {
        _mm_store_ps(M[0], _mm_setr_ps(1.0f, 0.0f, 0.0f, 0.0f));
        _mm_store_ps(M[1], _mm_setr_ps(0.0f, 1.0f, 0.0f, 0.0f));
    }

    __declspec(align(16)) T M[2][4];
};

typedef Matrix2x4<float> Matrix2F;
template <class T> class Matrix3x4;
template <class T> class Matrix4x4;
template <class T> class Point;
template <class T> class Rect;
class FilterSet;
class TreeNode;
namespace ContextImpl { class Context; }
enum BlendMode : int;

class Cxform {
public:
    float M[2][4];
};
}

namespace GFx {
class Value {
public:
    class DisplayInfo {
    public:
        void SetVisible(bool visible)
        {
            Visible = visible;
            Flags |= V_visible;
        }

        void SetPosition(double x, double y, double rotation, double xScale,
                         double yScale, double alpha, double z, double xRotation,
                         double yRotation, double zScale)
        {
            Flags |= V_transform;
            Z = z;
            XRotation = xRotation;
            YRotation = yRotation;
            ZScale = zScale;
            X = x;
            Y = y;
            Rotation = rotation;
            XScale = xScale;
            YScale = yScale;
            Alpha = alpha;
        }

    private:
        enum { V_visible = 0x40, V_transform = 0x7ff & ~V_visible };
        double X, Y, Rotation, XScale, YScale, Alpha;
        double Z, XRotation, YRotation, ZScale;
        unsigned char cameraProperties[0x84];
        unsigned short Flags;
        bool Visible;
    };
};

class DisplayObjectBase {
public:
    virtual ~DisplayObjectBase();
    virtual Ptr<Render::TreeNode> CreateRenderNode(Render::ContextImpl::Context&) const;
    virtual const Render::Matrix2F& GetMatrix() const;
    virtual void SetMatrix(const Render::Matrix2F&);
    virtual const Render::Matrix3x4<float>& GetMatrix3D() const;
    virtual void SetMatrix3D(const Render::Matrix3x4<float>&);
    virtual bool GetProjectionMatrix3D(Render::Matrix4x4<float>*, bool) const;
    virtual void SetProjectionMatrix3D(const Render::Matrix4x4<float>&);
    virtual void ClearProjectionMatrix3D();
    virtual bool GetViewMatrix3D(Render::Matrix3x4<float>*, bool) const;
    virtual void SetViewMatrix3D(const Render::Matrix3x4<float>&);
    virtual void ClearViewMatrix3D();
    virtual void UpdateViewAndPerspective();
    virtual void UpdateTransform3D();
    virtual bool Has3D();
    virtual Render::BlendMode GetBlendMode() const;
    virtual void SetBlendMode(Render::BlendMode);
    virtual float GetRatio() const;
    virtual void SetRatio(float);
    virtual void SetScale9Grid(const Render::Rect<float>&);
    virtual void OnScale9GridChanged();
    virtual void SetX(double);
    virtual double GetX() const;
    virtual void SetY(double);
    virtual double GetY() const;
    virtual void SetZ(double);
    virtual double GetZ() const;
    virtual void SetXScale(double);
    virtual double GetXScale() const;
    virtual void SetYScale(double);
    virtual double GetYScale() const;
    virtual void SetZScale(double);
    virtual double GetZScale() const;
    virtual void SetRotation(double);
    virtual double GetRotation() const;
    virtual void SetXRotation(double);
    virtual double GetXRotation() const;
    virtual void SetYRotation(double);
    virtual double GetYRotation() const;
    virtual void SetFOV(double);
    virtual double GetFOV() const;
    virtual void SetFocalLength(double);
    virtual double GetFocalLength() const;
    virtual void SetProjectionCenter(Render::Point<float>);
    virtual Render::Point<float> GetProjectionCenter() const;
    virtual void SetWidth(double);
    virtual double GetWidth() const;
    virtual void SetHeight(double);
    virtual double GetHeight() const;
    virtual double GetMouseX() const;
    virtual double GetMouseY() const;
    virtual bool GetAcceptAnimMoves() const;
    virtual bool GetContinueAnimationFlag() const;
    virtual void SetAcceptAnimMoves(bool);
    virtual bool GetCacheAsBitmap() const;
    virtual void SetCacheAsBitmap(bool);
    virtual void SetFilters(const Render::FilterSet*);
    virtual const Render::FilterSet* GetFilters() const;
    virtual void SetVisible(bool);
    virtual bool GetVisible() const;

    const Render::Cxform& GetCxform() const;

    struct GeomDataType {
        GeomDataType()
        {
            X = Y = 0;
            XScale = YScale = 100.0;
            Rotation = 0.0;
            Z = 0.0;
            ZScale = 100.0;
            XRotation = YRotation = 0.0;
        }

        int X, Y;
        double XScale, YScale, Rotation;
        Render::Matrix2F OrigMatrix;
        double Z, ZScale, XRotation, YRotation;
    };
};

class TextField : public DisplayObjectBase {
public:
    GeomDataType& UpdateAndGetGeomData(GeomDataType*, bool);
    void GetPosition(Value::DisplayInfo* info);
};

// src: PC_PDB_2019 0x142294380
void TextField::GetPosition(Value::DisplayInfo* pinfo)
{
    GeomDataType geomData;
    UpdateAndGetGeomData(&geomData, false);
    const double x = geomData.X * 0.05;
    const double y = geomData.Y * 0.05;
    const double rotation = geomData.Rotation;
    const double xScale = geomData.XScale;
    const double yScale = geomData.YScale;
    const double alpha = GetCxform().M[0][3] * 100.0f;
    pinfo->SetVisible(GetVisible());
    pinfo->SetPosition(x, y, rotation, xScale, yScale, alpha, geomData.Z,
                      geomData.XRotation, geomData.YRotation, geomData.ZScale);
}
}
}
}   // namespace ns_Scaleform_GFx_TextField_GetPosition

// @f4 0x142294a00  Scaleform/gfx/GFx_TextField.cpp:856
namespace ns_Scaleform_GFx_TextField_GetTopMostMouseEntity {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_TextField.cpp, TextField::GetTopMostMouseEntity
// src: PC_PDB_2019 0x142294a00
// Note: InteractiveObject::ActsAsButton uses __forceinline, which is what the library's SF_INLINE on it (GFx_InteractiveObject.h:417) expands to on MSVC (Kernel/SF_Types.h:388).

namespace Scaleform {

typedef size_t UPInt;
typedef unsigned char UInt8;
typedef unsigned short UInt16;
typedef unsigned int UInt32;

template<class C>
class Ptr {
public:
    C* pObject;
    C* GetPtr() const { return pObject; }
    C* operator->() const { return pObject; }
    operator C*() const { return pObject; }
};

class Range;

namespace Render {

template<class T>
class Point {
public:
    T x, y;
    Point() { }
    Point(T x1, T y1) : x(x1), y(y1) { }
    Point(const Point<T>& pt) { SetPoint(pt); }
    void SetPoint(T x2, T y2) { x = x2; y = y2; }
    void SetPoint(const Point<T>& pt) { SetPoint(pt.x, pt.y); }
    const Point<T>& operator=(const Point<T>& pt) { SetPoint(pt); return *this; }
};
typedef Point<float> PointF;

template<class T>
class __declspec(align(16)) Matrix2x4Data {
public:
    T M[2][4];
};

template<class T>
class Matrix2x4 : public Matrix2x4Data<T> {
public:
    Matrix2x4() { SetIdentity(); }
    Matrix2x4(const Matrix2x4& m) { SetMatrix(m); }
    void SetMatrix(const Matrix2x4& m)
    {
        M[0][0] = m.M[0][0]; M[0][1] = m.M[0][1]; M[0][2] = m.M[0][2]; M[0][3] = m.M[0][3];
        M[1][0] = m.M[1][0]; M[1][1] = m.M[1][1]; M[1][2] = m.M[1][2]; M[1][3] = m.M[1][3];
    }
    void SetIdentity()
    {
        M[0][0] = 1.0f; M[0][1] = 0.0f; M[0][2] = 0.0f; M[0][3] = 0.0f;
        M[1][0] = 0.0f; M[1][1] = 1.0f; M[1][2] = 0.0f; M[1][3] = 0.0f;
    }
    void SetInverse(const Matrix2x4& m);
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
    Matrix2x4& operator*=(const Matrix2x4& m) { return Prepend(m); }
    void Transform(Point<T>* result, const Point<T>& p) const
    {
        result->x = M[0][0] * p.x + M[0][1] * p.y + M[0][3];
        result->y = M[1][0] * p.x + M[1][1] * p.y + M[1][3];
    }
    Point<T> Transform(const Point<T>& p) const
    {
        Point<T> pt;
        Transform(&pt, p);
        return pt;
    }
};
typedef Matrix2x4<float> Matrix2F;

template<class T>
class __declspec(align(16)) Matrix3x4 {
public:
    T M[3][4];
    Matrix3x4() { SetIdentity(); }
    void Clear() { memset(M, 0, sizeof(M)); }
    void SetIdentity()
    {
        Clear();
        M[0][0] = 1;
        M[1][1] = 1;
        M[2][2] = 1;
    }
    void Set(const T* pVals, int count) { memcpy(M, pVals, count * sizeof(T)); }
    void Set(const Matrix3x4& mat) { Set(&mat.M[0][0], 12); }
    const Matrix3x4& operator=(const Matrix3x4& m) { Set(m); return *this; }
};
typedef Matrix3x4<float> Matrix3F;

template<class T>
class __declspec(align(16)) Matrix4x4 {
public:
    T M[4][4];
    Matrix4x4() { SetIdentity(); }
    void Clear() { memset(M, 0, sizeof(M)); }
    void SetIdentity()
    {
        Clear();
        M[0][0] = 1;
        M[1][1] = 1;
        M[2][2] = 1;
        M[3][3] = 1;
    }
    void Set(const T* pVals, int count) { memcpy(M, pVals, count * sizeof(T)); }
    void Set(const Matrix4x4& mat) { Set(&mat.M[0][0], 16); }
    const Matrix4x4& operator=(const Matrix4x4& m) { Set(m); return *this; }
};
typedef Matrix4x4<float> Matrix4F;

class ScreenToWorld {
public:
    ScreenToWorld() { }
    void SetView(const Matrix3F& mView) { MatView = mView; }
    void SetProjection(const Matrix4F& mProj) { MatProj = mProj; }
    void SetWorld(const Matrix3F& mWorld) { MatWorld = mWorld; }
    void GetWorldPoint(PointF* ppt);
private:
    float Sx, Sy;
    float LastX, LastY;
    Matrix4F MatProj;
    Matrix3F MatView;
    Matrix3F MatWorld;
    Matrix4F MatInvProj;
};

namespace Text {

class Document {
public:
    char pad[0x40];
    UInt8 Flags;
    bool MayHaveUrl() const { return (Flags & 1) != 0; }
};

class DocView {
public:
    char pad[0x10];
    Ptr<Document> pDocument;
    bool MayHaveUrl() const { return pDocument->MayHaveUrl(); }
    bool IsUrlAtPoint(float x, float y, Scaleform::Range* purlPosRange = 0);
};

}
}

namespace GFx {

class InteractiveObject;
class Sprite;
class DisplayObject;
class MovieImpl;

class TextFieldDef {
public:
    char pad[0x80];
    UInt16 Flags;
    bool WasStatic() const { return (Flags & 0x1000) != 0; }
};

class AvmInteractiveObjBase {
public:
    virtual void a00(); virtual void a01(); virtual void a02(); virtual void a03();
    virtual void a04(); virtual void a05(); virtual void a06(); virtual void a07();
    virtual void a08(); virtual void a09(); virtual void a0a(); virtual void a0b();
    virtual bool ActsAsButton() const;
};

class AvmDisplayObjBase {
public:
    virtual ~AvmDisplayObjBase();
    virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase();
};

class ASMovieRootBase {
public:
    char pad[0x10];
    MovieImpl* pMovieImpl;
    MovieImpl* GetMovieImpl() const { return pMovieImpl; }
};

class MovieImpl {
public:
    char pad[0x130];
    Render::ScreenToWorld ScreenToWorld;
};

class DisplayObjectBase {
public:
    struct TopMostDescr {
        InteractiveObject* pResult;
        Render::PointF LocalPt;
        const InteractiveObject* pIgnoreMC;
        const DisplayObjectBase* pHitArea;
        unsigned ControllerIdx;
        bool TestAll;
    };
    enum TopMostResult {
        TopMost_Found = 1,
        TopMost_FoundNothing = 2,
        TopMost_Continue = 3
    };

    virtual ~DisplayObjectBase();
    virtual void d01(); virtual void d02(); virtual void d03(); virtual void d04(); virtual void d05();
    virtual bool GetProjectionMatrix3D(Render::Matrix4F* m, bool bInherit = false) const;
    virtual void d07(); virtual void d08();
    virtual bool GetViewMatrix3D(Render::Matrix3F* m, bool bInherit = false) const;
    virtual void d0a(); virtual void d0b(); virtual void d0c(); virtual void d0d(); virtual void d0e(); virtual void d0f();
    virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15();
    virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual void d1a(); virtual void d1b();
    virtual void d1c(); virtual void d1d(); virtual void d1e(); virtual void d1f(); virtual void d20(); virtual void d21();
    virtual void d22(); virtual void d23(); virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27();
    virtual void d28(); virtual void d29(); virtual void d2a(); virtual void d2b(); virtual void d2c(); virtual void d2d();
    virtual void d2e(); virtual void d2f(); virtual void d30(); virtual void d31(); virtual void d32(); virtual void d33();
    virtual void d34(); virtual void d35(); virtual void d36(); virtual void d37(); virtual void d38(); virtual void d39();
    virtual void d3a();
    virtual bool GetVisible() const;
    virtual void d3c(); virtual void d3d(); virtual void d3e();
    virtual bool PointTestLocal(const Render::PointF& pt, unsigned char hitTestMask = 0) const;
    virtual TopMostResult GetTopMostMouseEntity(const Render::PointF& pt, TopMostDescr* pdescr);
    virtual void d41(); virtual void d42(); virtual void d43(); virtual void d44(); virtual void d45(); virtual void d46();
    virtual void d47(); virtual void d48(); virtual void d49(); virtual void d4a(); virtual void d4b(); virtual void d4c();
    virtual void d4d();
    virtual bool IsUsedAsMask() const;

    char pad0[0x18];
    ASMovieRootBase* pASRoot;
    char pad1[0x10];
    DisplayObjectBase* pParent;
    char pad2[0x28];
    UInt16 ClipDepth;
    UInt16 Flags;
    char pad3;
    UInt8 AvmObjOffset;
    char pad4[0x4a];
    UInt32 IFlags;

    DisplayObjectBase* GetParent() const { return pParent; }
    MovieImpl* GetMovieImpl() const { return pASRoot->GetMovieImpl(); }
    bool IsUnloaded() const { return (Flags & 0x10) != 0; }
    bool IsSprite() const { return (Flags & 0x400) != 0; }
    bool IsHitTestDisableFlagSet() const { return (IFlags & 0x800) != 0; }
    bool HasAvmObject() const { return AvmObjOffset != 0; }
    Sprite* CharToSprite_Unsafe() { return (Sprite*)this; }
    bool Is3D() const;
    void TransformPointToLocal(Render::PointF* p, const Render::PointF& pt, bool b = true, const Render::Matrix2F* pm = 0) const;
    void GetWorldMatrix(Render::Matrix2F* pmat) const;
    Render::Matrix2F GetWorldMatrix() const { Render::Matrix2F m; GetWorldMatrix(&m); return m; }
    void GetWorldMatrix3D(Render::Matrix3F* pmat) const;
    Render::Matrix3F GetWorldMatrix3D() const { Render::Matrix3F m; GetWorldMatrix3D(&m); return m; }
    DisplayObject* Scaleform_GFx_DisplayObject_GetMask() const;
    DisplayObject* GetMask() const { return Scaleform_GFx_DisplayObject_GetMask(); }
    AvmDisplayObjBase* GetAvmObjImpl()
    {
        return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<UInt32*>(this) + AvmObjOffset);
    }
};

class DisplayObject : public DisplayObjectBase {
};

class InteractiveObject : public DisplayObjectBase {
public:
    __forceinline bool ActsAsButton()
    {
        if (HasAvmObject())
            return GetAvmObjImpl()->ToAvmInteractiveObjBase()->ActsAsButton();
        return false;
    }
};

class Sprite : public InteractiveObject {
};

class TextField : public InteractiveObject {
public:
    char pad5[0xd8 - sizeof(InteractiveObject)];
    Ptr<TextFieldDef> pDef;
    Ptr<Render::Text::DocView> pDocument;
    char pad6[0xfc - 0xe8];
    UInt32 TFlags;

    bool IsSelectable() const;
    bool IsHtml() const { return (TFlags & 0x2) != 0; }
    DisplayObjectBase::TopMostResult GetTopMostMouseEntity(const Render::PointF& pt, TopMostDescr* pdescr);
};

DisplayObjectBase::TopMostResult TextField::GetTopMostMouseEntity(const Render::PointF& pt, TopMostDescr* pdescr)
{
    pdescr->pResult = NULL;
    if (pDef->WasStatic() || IsHitTestDisableFlagSet() || !GetVisible())
        return TopMost_FoundNothing;

    if (pdescr->pIgnoreMC == this)
        return TopMost_FoundNothing;

    Render::PointF localPt;
    TransformPointToLocal(&localPt, pt);

    DisplayObject* pmask = GetMask();
    if (pmask)
    {
        if (pmask->IsUsedAsMask() && !pmask->IsUnloaded())
        {
            Render::PointF pp;
            if (!pmask->Is3D())
            {
                Render::Matrix2F matrix;
                matrix.SetInverse(pmask->GetWorldMatrix());
                matrix *= GetWorldMatrix();
                pp = matrix.Transform(localPt);
            }
            else
            {
                Render::Matrix3F view;
                Render::Matrix4F proj;
                Render::Matrix3F world = pmask->GetWorldMatrix3D();
                Render::ScreenToWorld& stw = GetMovieImpl()->ScreenToWorld;

                if (pmask->GetProjectionMatrix3D(&proj))
                    stw.SetProjection(proj);

                if (pmask->GetViewMatrix3D(&view))
                    stw.SetView(view);

                stw.SetWorld(world);
                stw.GetWorldPoint(&pp);
            }

            if (!pmask->PointTestLocal(pp, 1))
            {
                pdescr->pResult = NULL;
                return TopMost_FoundNothing;
            }
        }
    }

    if ((ClipDepth == 0) && PointTestLocal(localPt, 1))
    {
        if (pdescr->TestAll || IsSelectable())
        {
            pdescr->pResult = this;
            return TopMost_Found;
        }
        else if (!IsSelectable() && IsHtml() &&
            pDocument->MayHaveUrl() && pDocument->IsUrlAtPoint(localPt.x, localPt.y))
        {
            pdescr->pResult = this;
            return TopMost_Found;
        }
        else
        {
            InteractiveObject* pparent = (InteractiveObject*)GetParent();
            while (pparent && pparent->IsSprite())
            {
                Sprite* psprite = pparent->CharToSprite_Unsafe();
                if (pdescr->TestAll || psprite->ActsAsButton())
                {
                    if (!pdescr->pIgnoreMC || (psprite != pdescr->pIgnoreMC))
                    {
                        pdescr->pResult = psprite;
                        return TopMost_Found;
                    }
                }
                pparent = (InteractiveObject*)pparent->GetParent();
            }
        }
    }

    pdescr->LocalPt = localPt;
    pdescr->pResult = NULL;
    return TopMost_Continue;
}

}}
}   // namespace ns_Scaleform_GFx_TextField_GetTopMostMouseEntity

// @f4 0x1422950b0  Scaleform/gfx/GFx_TextField.cpp:2347
namespace ns_Scaleform_GFx_TextField_GetX {
// src: PC_PDB_2019 0x1422950b0
extern __m128 xmm_0000000000000000000000003f800000; // identity row 0
extern __m128 xmm_00000000000000003f80000000000000; // identity row 1

namespace Scaleform {
namespace Render {
template <class T> class Matrix2x4
{
public:
    __m128 M0;
    __m128 M1;
    Matrix2x4() : M0(xmm_0000000000000000000000003f800000), M1(xmm_00000000000000003f80000000000000) {}
};
}
namespace GFx {

inline double TwipsToPixels(double x) { return x * 0.05; }

class DisplayObjectBase
{
public:
    struct GeomDataType
    {
        int X, Y;
        double XScale, YScale;
        double Rotation;
        Render::Matrix2x4<float> OrigMatrix;
        double Z;
        double ZScale;
        double XRotation;
        double YRotation;
        GeomDataType()
        {
            X = Y = 0;
            XScale = YScale = 100.0;
            Rotation = 0;
            Z = 0;
            ZScale = 100.0;
            XRotation = YRotation = 0;
        }
    };
};

class TextField : public DisplayObjectBase
{
public:
    GeomDataType& UpdateAndGetGeomData(GeomDataType* pgeomData, bool force = false);
    virtual double GetX() const;
};

double TextField::GetX() const
{
    GeomDataType geomData;
    const_cast<TextField*>(this)->UpdateAndGetGeomData(&geomData);
    return TwipsToPixels(double(geomData.X));
}

}
}
}   // namespace ns_Scaleform_GFx_TextField_GetX

// @f4 0x142295150  Scaleform/gfx/GFx_TextField.cpp:2354
namespace ns_Scaleform_GFx_TextField_GetY {
// src: PC_PDB_2019 0x142295150
extern __m128 xmm_0000000000000000000000003f800000; // identity row 0
extern __m128 xmm_00000000000000003f80000000000000; // identity row 1

namespace Scaleform {
namespace Render {
template <class T> class Matrix2x4
{
public:
    __m128 M0;
    __m128 M1;
    Matrix2x4() : M0(xmm_0000000000000000000000003f800000), M1(xmm_00000000000000003f80000000000000) {}
};
}
namespace GFx {

inline double TwipsToPixels(double x) { return x * 0.05; }

class DisplayObjectBase
{
public:
    struct GeomDataType
    {
        int X, Y;
        double XScale, YScale;
        double Rotation;
        Render::Matrix2x4<float> OrigMatrix;
        double Z;
        double ZScale;
        double XRotation;
        double YRotation;
        GeomDataType()
        {
            X = Y = 0;
            XScale = YScale = 100.0;
            Rotation = 0;
            Z = 0;
            ZScale = 100.0;
            XRotation = YRotation = 0;
        }
    };
};

class TextField : public DisplayObjectBase
{
public:
    GeomDataType& UpdateAndGetGeomData(GeomDataType* pgeomData, bool force = false);
    virtual double GetY() const;
};

double TextField::GetY() const
{
    GeomDataType geomData;
    const_cast<TextField*>(this)->UpdateAndGetGeomData(&geomData);
    return TwipsToPixels(double(geomData.Y));
}

}
}
}   // namespace ns_Scaleform_GFx_TextField_GetY

// @f4 0x142295a80  Scaleform/gfx/GFx_TextField.cpp:957
namespace ns_Scaleform_GFx_TextField_IsUrlUnderMouseCursor {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_TextField.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142295a80
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef short               SInt16;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
typedef unsigned __int64    UInt64;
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
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
template<class T, class B = T> class List
{
private:
    ListNode<B> Root;
};
}
namespace Scaleform {
class SysAllocBase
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
class   WeakPtrProxy;
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
protected:
    mutable int    RefCount;
public:
     virtual ~RefCountNTSImplCore();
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
class RefCountWeakSupportImpl : public RefCountNTSImpl
{
protected:
    mutable WeakPtrProxy*   pWeakProxy;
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
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline C* operator -> ()  const        { return pObject; }
};
template<class C>
class WeakPtr
{
private:
    mutable Ptr<WeakPtrProxy> pProxy;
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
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
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform { namespace GFx {
class InteractiveObject;
}}
namespace Scaleform {
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
};
}
namespace Scaleform { namespace GFx {
struct ASStringNodeHolder
{
};
}}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
public:
    T   x;
    T   y;
    inline Point()                     { }
    inline Point(const Point<T> &pt)   { SetPoint(pt); }
    inline void SetPoint(T x2, T y2)           { x=x2; y=y2; }
    inline void SetPoint(const Point<T> &pt)   { SetPoint(pt.x, pt.y); }
    inline const Point<T>& operator = (const Point<T> &pt) { SetPoint(pt); return *this; }
};
template <class T>
class RectData
{
public:
    T x1, y1, x2, y2;
};
template <class T>
class Rect : public RectData<T>
{
};
typedef Point<float> PointF;
typedef Rect<float>  RectF;
}}
namespace Scaleform { namespace Render {
class Color
{
};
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
    inline Matrix2x4(const Matrix2x4 &m);
    inline void        SetMatrix(const Matrix2x4 &m);
     void     SetIdentity();
     void     SetInverse(const Matrix2x4& m);
    inline Matrix2x4&      Invert();
     void		Transform(Point<T>* result, const Point<T>& p) const;
     void     TransformByInverse(Point<T>* result, const Point<T>& p) const;
};
template<typename T>
inline Matrix2x4<T>::Matrix2x4()
{
    SetIdentity();
}
template<typename T>
inline Matrix2x4<T>::Matrix2x4(const Matrix2x4<T> &m)
{
    SetMatrix(m);
}
template<typename T>
inline void    Matrix2x4<T>::SetMatrix(const Matrix2x4<T> &m)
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
template<typename T>
inline Matrix2x4<T>&      Matrix2x4<T>::Invert()
{
    SetInverse( Matrix2x4<T>(*this) );
    return *this;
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
template<typename T>
void    Matrix2x4<T>::Transform(Point<T>* result, const Point<T>& p) const
{
    result->x = M[0][0] * p.x + M[0][1] * p.y + M[0][3];
    result->y = M[1][0] * p.x + M[1][1] * p.y + M[1][3];
}
template<typename T>
void    Matrix2x4<T>::TransformByInverse(Point<T>* result, const Point<T>& p) const
{
    Matrix2x4<T>(*this).Invert().Transform(result, p);
}
template<typename T>
void    Matrix2x4<T>::SetInverse(const Matrix2x4& m)
{
    T   det = m.M[0][0] * m.M[1][1] - m.M[0][1] * m.M[1][0];
    if (det == 0.0f)
    {
        SetIdentity();
        M[0][3] = -m.M[0][3];
        M[1][3] = -m.M[1][3];
    }
    else
    {
        T   invDet = 1.0f / det;
        M[0][0] =  m.M[1][1] * invDet;
        M[1][1] =  m.M[0][0] * invDet;
        M[0][1] = -m.M[0][1] * invDet;
        M[1][0] = -m.M[1][0] * invDet;
        M[0][3] = -(M[0][0] * m.M[0][3] + M[0][1] * m.M[1][3]);
        M[1][3] = -(M[1][0] * m.M[0][3] + M[1][1] * m.M[1][3]);
    }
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
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
    typedef Matrix3x4<float> Matrix3F;
    template<>
    class Matrix3x4Data<float>
    {
    public:
        static const unsigned Rows = 3;
        __declspec(align(16)) float M[Rows][4];
    };
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix4x4Data
{
public:
    static const unsigned Rows = 4;
    T   M[Rows][4];
};
template <typename T>
class Matrix4x4 : public Matrix4x4Data<T>
{
};
typedef Matrix4x4<float>    Matrix4F;
}}
namespace Scaleform { namespace Render {
class Cxform
{
};
}}
namespace Scaleform {
namespace GFx {
using Render::Color;
using Render::RectF;
using Render::PointF;
using Render::Matrix2F;
}}
namespace Scaleform {
class Log : public RefCountBase<Log, Stat_Default_Mem>
{
};
}
namespace Scaleform {
class AmpStats;
}
namespace Scaleform { namespace Render {
enum ImageTarget
{
    ImageTarget_Any       = 0,
    ImageTarget_X360      = 0x2000,
    ImageTarget_PS3       = 0x3000,
    ImageTarget_Wii       = 0x4000,
    ImageTarget_3DS       = 0x5000,
    ImageTarget_PSVita    = 0x6000,
    ImageTarget_WiiU      = 0x7000,
    ImageTarget_Adreno    = 0x8000,
    ImageTarget_DX11      = 0x9000,
    ImageTarget_Orbis     = 0xA000,
    ImageTarget_Mask      = 0xF000
};
enum ImageStorage
{
    ImageStorage_Linear   = 0,
    ImageStorage_Swizzle  = 0x10000,
    ImageStorage_Tile     = 0x20000,
    ImageStorage_Mask     = 0x30000
};
class Image;
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
class Image : public ImageBase
{
};
}}
namespace Scaleform { namespace GFx {
class ResourceId
{
};
class FileTypeConstants
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
};
}}
namespace Scaleform {
namespace GFx {
class MovieDefImpl;
class CharacterDef : public Resource
{
};
}}
namespace Scaleform {
namespace GFx {
class   ExternalInterface;
class State :  public RefCountBase<State, Stat_Default_Mem>
{
public:
    enum StateType
    {
        State_None,
        State_Translator,
        State_Log,
        State_ActionControl,
        State_UserEventHandler,
        State_FSCommandHandler,
        State_ExternalInterface,
		State_MultitouchInterface,
		State_ExtensionContextInterface,
        State_VirtualKeyboardInterface,
		State_AccelerometerInterface,
		State_GeolocationInterface,
        State_FileOpener,
        State_URLBuilder,
        State_ImageCreator,
        State_ImageFileHandlerRegistry,
        State_ParseControl,
        State_ProgressHandler,
        State_ImportVisitor,
        State_FontPackParams,
        State_FontLib,
        State_DefaultFontLibName,
        State_FontProvider,
        State_FontMap,
        State_TaskManager,
        State_Clipboard,
        State_TextKeyMap,
        State_IMEManager,
        State_XMLSupport,
        State_ZlibSupport,
        State_FontCompactorParams,
        State_ImagePackerParams,
        State_Audio,
        State_Video,
        State_TestStream,
        State_SharedObject,
        State_UrlNavigator,
        State_LocSupport,
        State_AS2Support,
        State_AS3Support
    };
};
class UserEventHandler : public State
{
};
class FSCommandHandler : public State
{
};
class StateBag : public FileTypeConstants
{
public:
    virtual void        SetState(State::StateType state, State* pstate);
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
protected:
    virtual bool    IsVerboseActionErrors() const   ;
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    template <class C> class DisplayHandle;
}
    using ContextImpl::Context;
    using ContextImpl::DisplayHandle;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class RTHandle
{
};
template<class C>
class DisplayHandle : public RTHandle
{
};
class Entry
{
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
};
}}}
namespace Scaleform { namespace Render {
class Viewport
{
public:
    int      BufferWidth, BufferHeight;
    int      Left, Top;
    int      Width, Height;
    int      ScissorLeft,  ScissorTop;
    int      ScissorWidth, ScissorHeight;
    unsigned Flags;
};
}}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry
{
};
class TreeContainer : public TreeNode
{
};
class TreeRoot : public TreeContainer
{
};
}}
namespace Scaleform { namespace Render {
class Filter : public RefCountBase<Filter, Stat_Default_Mem>
{
};
}}
namespace Scaleform { namespace Render {
class MeshProvider
{
};
}}
namespace Scaleform {
namespace GFx {
class ASMovieRootBase;
class Viewport : public Render::Viewport
{
public:
    float Scale;
    float AspectRatio;
};
class Value : public ListNode<Value>
{
    friend class MovieImpl;
protected:
    class ObjectInterface : public NewOverrideBase<StatMV_Other_Mem>
    {
    };
};
typedef Render::DisplayHandle<Render::TreeRoot> MovieDisplayHandle;
class Movie : public RefCountBase<Movie, StatMV_Other_Mem>, public StateBag
{
public:
    Ptr<ASMovieRootBase> pASMovieRoot;
};
class ExternalLibPtr
{
};
}}
namespace Scaleform {
namespace GFx {
class LoadQueueEntry;
class MovieDefRootNode;
class ASMovieRootBase : public RefCountBase<ASMovieRootBase, StatMV_Other_Mem>
{
protected:
    MovieImpl*          pMovieImpl;
public:
    inline MovieImpl* GetMovieImpl() const  { return pMovieImpl; }
};
}}
namespace Scaleform {
namespace GFx {
class AvmDisplayObjBase
{
};
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, StatMV_MovieClip_Mem>,
                          public LogBase<DisplayObjectBase>
{
public:
    typedef Matrix2F                    Matrix;
    struct GeomDataType : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
    struct IndirectTransformDataType : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
    struct PerspectiveDataType : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
public:
    void                    GetWorldMatrix(Matrix *pmat) const;
    Matrix                  GetWorldMatrix() const              { Matrix m; GetWorldMatrix(&m); return m; }
public:
    MovieImpl*        GetMovieImpl() const    { return pASRoot->GetMovieImpl(); }
protected:
    ASMovieRootBase*        pASRoot;
    ResourceId              Id;
    int                     Depth;
    unsigned                CreateFrame;
    union
    {
        InteractiveObject*  pParent;
        DisplayObjectBase*  pParentChar;
    };
    mutable float           LastHitTestX;
    mutable Ptr<Render::TreeNode> pRenNode;
    GeomDataType*           pGeomData;
    PerspectiveDataType*    pPerspectiveData;
    IndirectTransformDataType* pIndXFormData;
    UInt16                  ClipDepth;
};
class CharacterHandle : public NewOverrideBase<StatMV_MovieClip_Mem>
{
};
class DisplayObject : public DisplayObjectBase
{
protected:
    mutable Ptr<CharacterHandle>    pNameHandle;
    union
    {
        DisplayObject*              pMaskCharacter;
        DisplayObject*              pMaskOwner;
    };
    struct ScrollRectInfo : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
    ScrollRectInfo*                 pScrollRect;
    UInt16                          Flags;
};
}}
namespace Scaleform {
namespace GFx {
class StateBagImpl : public RefCountBase<StateBagImpl, Stat_Default_Mem>,
    public StateBag,
    public LogBase<StateBagImpl>
{
};
}}
namespace Scaleform { namespace GFx {
class InteractiveObject : public DisplayObject
{
public:
    InteractiveObject*  pPlayNext;
    InteractiveObject*  pPlayPrev;
    union
    {
        InteractiveObject* pPlayNextOpt;
        InteractiveObject* pNextUnloaded;
    };
    InteractiveObject*  pPlayPrevOpt;
protected:
    Ptr<MovieDefImpl>               pDefImpl;
    UInt32      Flags;
    SInt16      TabIndex;
    UInt16      FocusGroupMask;
    UInt8       RollOverCnt;
public:
    void                    (__cdecl *pDisplayCallback)(void*);
    void*                   DisplayCallbackUserPtr;
};
}}
namespace Scaleform { namespace GFx {
class InputEventsQueueEntry
{
public:
    enum QueueEntryType
    {
        QE_Mouse,
        QE_Key,
        QE_Touch,
        QE_Gesture,
        QE_AnalogGamePad,
		QE_Accelerometer,
		QE_Geolocation,
		QE_Status
    } t;
    struct MouseEntry
    {
    };
    struct KeyEntry
    {
    };
    struct GamePadAnalogEntry
    {
    };
    struct TouchEntry
    {
    };
    struct GestureEntry
    {
    };
	struct AccelerometerEntry
    {
    };
	struct GeolocationEntry
    {
		int IdGeo;
		double Latitude, Longitude, Altitude;
		double HAccuracy, VAccuracy, Speed, Heading, Timestamp;
    };
	struct StatusEntry
    {
    };
    union Entry
    {
        MouseEntry      mouseEntry;
        KeyEntry        keyEntry;
        TouchEntry      touchEntry;
        GestureEntry    gestureEntry;
        GamePadAnalogEntry  gamepadAnalogEntry;
		AccelerometerEntry accelerometerEntry;
		GeolocationEntry geolocationEntry;
		StatusEntry statusEntry;
    } u;
};
class InputEventsQueue
{
public:
    typedef InputEventsQueueEntry                    QueueEntry;
protected:
    enum
    {
        Queue_Length = 100
    };
    QueueEntry  Queue[Queue_Length];
    UPInt       StartPos;
    UPInt       UsedEntries;
    PointF      LastMousePos[1];
    UInt32      LastMousePosMask;
};
class MouseState
{
protected:
    mutable WeakPtr<InteractiveObject>    TopmostEntity;
    mutable WeakPtr<InteractiveObject>    PrevTopmostEntity;
    mutable WeakPtr<InteractiveObject>    ActiveEntity;
    mutable ArrayLH<WeakPtr<InteractiveObject> > MouseButtonDownEntities;
    unsigned    CurButtonsState;
    unsigned    PrevButtonsState;
    PointF      LastPosition;
    unsigned    mPresetCursorType;
    unsigned    CursorType;
    int         WheelDelta;
public:
    PointF GetLastPosition() const
    {
        return LastPosition;
    }
};
}}
namespace Scaleform {
namespace GFx {
struct TextFieldDef : public CharacterDef
{
};
}}
namespace Scaleform {
class Range
{
};
}
namespace Scaleform {
namespace Render {
namespace Text {
class EditorKitBase : public RefCountBase<EditorKitBase, StatRender_Text_Mem>
{
};
class DocView : public RefCountBase<DocView, StatRender_Text_Mem>
{
public:
    bool IsUrlAtPoint(float x, float y, Range* purlPosRange = 0);
};
}}}
namespace Scaleform {
namespace GFx {
namespace Text {
using namespace Render::Text;
}}}
namespace Scaleform {
namespace GFx {
class TextField : public InteractiveObject
{
protected:
    Ptr<TextFieldDef>   pDef;
    Ptr<Text::DocView>  pDocument;
public:
    bool                    IsUrlUnderMouseCursor(unsigned mouseIndex, Render::PointF* pPnt = 0, Range* purlRangePos = 0);
};
}}
namespace Scaleform { namespace GFx {
class FontManagerStates : public RefCountBaseNTS<FontManagerStates, StatMV_Other_Mem>, public StateBag
{
};
}}
namespace Scaleform { namespace Render {
class ScreenToWorld
{
private:
    float LastX, LastY;
    Matrix4F MatProj;
    Matrix3F MatView;
    Matrix3F MatWorld;
    Matrix4F MatInvProj;
};
}}
namespace Scaleform {
namespace GFx {
class MovieImpl : public Movie
{
public:
    typedef Matrix2F Matrix;
    struct LevelInfo
    {
    };
    const MouseState* GetMouseState(unsigned mouseIndex) const
    {
        if (mouseIndex >= 1)
            return 0;
        return &mMouseState[mouseIndex];
    }
    LoadQueueEntry*     pLoadQueueHead;
    UInt32              LastLoadQueueEntryCnt;
    Ptr<AmpStats> AdvanceStats;
public:
    Value::ObjectInterface*     pObjectInterface;
    MemoryHeap*                 pHeap;
    Ptr<MovieDefImpl>           pMainMovieDef;
    InteractiveObject*          pMainMovie;
    ArrayLH<LevelInfo, StatMV_Other_Mem>  MovieLevels;
    List<MovieDefRootNode>      RootMovieDefNodes;
    Ptr<StateBagImpl>           pStateBag;
    Ptr<Render::TreeRoot>       pRenderRoot;
    MovieDisplayHandle          hDisplayRoot;
    Ptr<Render::TreeContainer>  pTopMostRoot;
    GFx::Viewport               mViewport;
    float                       ViewScaleX, ViewScaleY;
    float                       ViewOffsetX, ViewOffsetY;
    RectF                       VisibleFrameRect;
    RectF                       SafeRect;
    Matrix                      ViewportMatrix;
    Render::ScreenToWorld       ScreenToWorld;
    mutable Ptr<Log>            pCachedLog;
    Ptr<UserEventHandler>       pUserEventHandler;
    Ptr<FSCommandHandler>       pFSCommandHandler;
    Ptr<ExternalInterface>      pExtIntfHandler;
    Ptr<FontManagerStates>      pFontManagerStates;
    ExternalLibPtr*             pXMLObjectManager;
    UInt64                      TimeElapsed;
    float                       TimeRemainder;
    float                       FrameTime;
    unsigned                    ForceFrameCatchUp;
    GFx::InputEventsQueue			InputEventsQueue;
    Color                       BackgroundColor;
    MouseState                  mMouseState[1];
};
}}
namespace Scaleform {
namespace GFx {
bool TextField::IsUrlUnderMouseCursor(unsigned mouseIndex, Render::PointF* pPnt, Scaleform::Range* purlRangePos)
{
    MovieImpl* proot = GetMovieImpl();
    if (!proot)
        return false;
    Render::PointF a = proot->GetMouseState(mouseIndex)->GetLastPosition();
    Matrix  m = GetWorldMatrix();
    Render::PointF b;
    m.TransformByInverse(&b, a);
    if (pPnt) *pPnt = b;
    return pDocument->IsUrlAtPoint(b.x, b.y, purlRangePos);
}
}}
}   // namespace ns_Scaleform_GFx_TextField_IsUrlUnderMouseCursor

// @f4 0x142295d90  Scaleform/gfx/GFx_TextField.cpp:1435
namespace ns_Scaleform_GFx_TextField_OnEventLoad {
// Matrix2x4<float> identity rows (unbound constants)
extern const __m128 xmm_0000000000000000000000003f800000;
extern const __m128 xmm_00000000000000003f80000000000000;

namespace Scaleform
{
    typedef double Double;
    typedef size_t UPInt;

    // src: Scaleform SDK (Scaleform::String: data pointer with the heap type in the low 2 bits)
    class String
    {
    public:
        struct DataDesc
        {
            UPInt Size;               // 00
            volatile int RefCount;    // 08
            char Data[1];             // 0c
        };

        UPInt GetLength() const;
        DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(UPInt)3); }
        const char* ToCStr() const { return GetData()->Data; }

        UPInt HeapTypeBits;
    };

    namespace Render
    {
        // src: Scaleform SDK (Matrix2x4<T>)
        template <typename T>
        class Matrix2x4
        {
        public:
            Matrix2x4() { SetIdentity(); }
            void SetIdentity()
            {
                _mm_store_ps(M[0], xmm_0000000000000000000000003f800000);
                _mm_store_ps(M[1], xmm_00000000000000003f80000000000000);
            }

            T M[2][4];
        };
        typedef Matrix2x4<float> Matrix2F;

        namespace Text
        {
            // src: PC_PDB_2019 (Scaleform::Render::Text::DocView)
            class DocView
            {
            public:
                void Format();
            };
        }
    }

    namespace GFx
    {
        // src: PC_PDB_2019 (Scaleform::GFx::TextFieldDef, reduced)
        class TextFieldDef
        {
        public:
            char TextFieldDefData[0x70];
            String DefaultText;   // 70
        };

        // src: PC_PDB_2019 (Scaleform::GFx::DisplayObjectBase, reduced)
        class DisplayObjectBase
        {
        public:
            // src: Scaleform SDK (DisplayObjectBase::GeomDataType)
            struct GeomDataType
            {
                int X, Y;
                Double XScale, YScale;
                Double Rotation;
                Render::Matrix2F OrigMatrix;
                Double Z;
                Double ZScale;
                Double XRotation;
                Double YRotation;

                GeomDataType()
                {
                    X = Y = 0;
                    XScale = YScale = 100;
                    Rotation = 0;
                    Z = 0;
                    ZScale = 100;
                    XRotation = YRotation = 0;
                }
            };

            virtual ~DisplayObjectBase();

            char DisplayObjectBaseData[0x48];
            GeomDataType* pGeomData;   // 50
        };

        // src: PC_PDB_2019 (Scaleform::GFx::InteractiveObject, reduced)
        class InteractiveObject : public DisplayObjectBase
        {
        public:
            virtual void OnEventLoad();

            char InteractiveObjectData[0x80];
        };

        // src: PC_PDB_2019 (Scaleform::GFx::TextField, reduced)
        class TextField : public InteractiveObject
        {
        public:
            enum
            {
                Flags_Html = 0x2
            };

            virtual void OnEventLoad();

            bool SetTextValue(const char* pnewText, bool html, bool notifyVariable = false);
            GeomDataType& UpdateAndGetGeomData(GeomDataType* pgeomData, bool force);
            bool IsHtml() const { return (Flags & Flags_Html) != 0; }

            TextFieldDef* pDef;                 // d8
            Render::Text::DocView* pDocument;   // e0
            char TextFieldData[0x14];
            unsigned Flags;                     // fc
        };

        // src: PC_PDB_2019 0x142295d90
        void TextField::OnEventLoad()
        {
            // The text is set here rather than in the constructor: the instance name is not known before.
            if (pDef->DefaultText.GetLength() > 0)
                SetTextValue(pDef->DefaultText.ToCStr(), IsHtml());
            else
                SetTextValue("", IsHtml());
            pDocument->Format();

            InteractiveObject::OnEventLoad();

            if (!pGeomData)
            {
#ifdef __clang__
                // Matrix2x4::SetIdentity uses aligned stores at offsets 0x20 and 0x30.
                alignas(16)
#endif
                GeomDataType geomData;
                UpdateAndGetGeomData(&geomData, true);
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_TextField_OnEventLoad

// @f4 0x142298620  Scaleform/gfx/GFx_TextField.cpp:2370
namespace ns_Scaleform_GFx_TextField_SetHeight {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_TextField.cpp, TextField::SetHeight
// src: PC_PDB_2019 0x142298620
namespace Scaleform {

typedef double Double;

struct RectF
{
    float x1, y1, x2, y2;
};

namespace Render {
namespace Text {

class DocView
{
public:
    const RectF& GetViewRect();
    void SetViewRect(const RectF& rect, unsigned ut);
};

}
}

namespace GFx {

extern "C" void* Scaleform_GFx_DisplayObjectBase_GetRenderNode(void* pthis);
extern "C" void  Scaleform_Render_TreeText_NotifyLayoutChanged(void* p);

class TextField
{
public:
    virtual void SetHeight(Double height);

private:
    char                        pad0[208];
    void*                       pDef;
    Render::Text::DocView*      pDocument;
    char                        pad1[20];
    unsigned long               Flags;
};

static inline Double PixelsToTwips(Double pixels)
{
    return pixels * 20.0;
}

void TextField::SetHeight(Double height)
{
    float newHeight = float(PixelsToTwips(height));
    const RectF& src = pDocument->GetViewRect();
    RectF viewRect;
    float y1 = src.y1;
    float x2 = src.x2;
    viewRect.x1 = src.x1;
    viewRect.y1 = y1;
    viewRect.x2 = x2;
    viewRect.y2 = newHeight + y1;
    pDocument->SetViewRect(viewRect, 1);
    Flags |= 0x2000;
    Scaleform_Render_TreeText_NotifyLayoutChanged(Scaleform_GFx_DisplayObjectBase_GetRenderNode(this));
}

}
}
}   // namespace ns_Scaleform_GFx_TextField_SetHeight

// @f4 0x142299830  Scaleform/gfx/GFx_TextField.cpp:2443
namespace ns_Scaleform_GFx_TextField_SetText {
// Scaleform stand-in declarations (not in include/ yet). Layouts match PC_PDB_2019
// and the Scaleform::MemoryHeapPT vftable at 0x142eb9a40.

namespace Scaleform
{
typedef size_t      UPInt;
typedef __int64     SInt64;

struct MemoryHeap_AllocInfo;

class MemoryHeap;

// Root heap pointer (initialized at run time by CreateRootHeapMH).
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// Scaleform::MemoryHeap virtual table layout: Free at slot 12 (0x60), AllocAutoHeap at slot 14 (0x70).
class MemoryHeap
{
public:
    virtual void            slot00();
    virtual void            slot01();
    virtual void            slot02();
    virtual void            slot03();
    virtual void            slot04();
    virtual void            slot05();
    virtual void            slot06();
    virtual void            slot07();
    virtual void            slot08();
    virtual void            slot09();
    virtual void            slot10();
    virtual void            slot11();
    virtual void            Free(void* ptr);
    virtual void*           LookupAndDispatchGlobal(void* heapPtr, UPInt size, UPInt align);
    virtual void*           AllocAutoHeap(const void* ownerAddr, UPInt size, const MemoryHeap_AllocInfo* pallocInfo);
};

UPInt SFwcslen(const wchar_t* str);

namespace UTF8Util
{
    void EncodeString(char* pdest, const wchar_t* pcharStr, SInt64 length = -1);
}

namespace GFx
{
class TextFieldDef;
class ResourceBinding;

// Base class of TextField (0xD8 bytes in PC_PDB_2019).
class InteractiveObject
{
public:
    virtual ~InteractiveObject();
    unsigned char           unk08[0xD0];
};

// Display-list text field (0x148 bytes in PC_PDB_2019).
class TextField : public InteractiveObject
{
public:
    // src: PC_PDB_2019 0x142299830
    void                    SetText(const wchar_t* pnewText, bool reqHtml);
    bool                    SetTextValue(const char* ptext, bool reqHtml, bool fontChanged = true);

    enum FlagConstants
    {
        Flags_HTML          = 0x00000002
    };

    TextFieldDef*           pDef;                  // 0xD8  Ptr<TextFieldDef>
    void*                   pDocument;             // 0xE0  Ptr<Render::Text::DocView>
    ResourceBinding*        pBinding;              // 0xE8
    void*                   pFilters;              // 0xF0  Ptr<Render::FilterSet>
    int                     Alignment;             // 0xF8  TextFieldDef::alignment
    unsigned long           Flags;                 // 0xFC
    void*                   OriginalTextValue;     // 0x100 StringLH
    void*                   pCSSData[2];           // 0x108 AutoPtr<CSSHolderBase>
    void*                   pShadow;               // 0x118
    void*                   pImageDescAssoc;       // 0x120
    unsigned int            FocusedControllerIdx;  // 0x128
    unsigned int            unk12C;
    void*                   TextDocListener[3];    // 0x130
};

// src: PC_PDB_2019 0x142299830
void TextField::SetText(const wchar_t* pnewText, bool reqHtml)
{
    // Q14: extracting the HTML bit into a bool local produces the shr/and/test sequence and single store.
    const bool isHtml = (Flags & Flags_HTML) != 0;
    if (reqHtml)
    {
        if (!isHtml)
            Flags |= Flags_HTML;
    }
    else
    {
        if (isHtml)
            Flags &= ~Flags_HTML;
    }

    // Q14: routing reqHtml through an indexed local keeps the compiler from reserving home slot 3 under /GS
    // while folding back into r14b, matching the game's [rsp+0x18]/[rsp+0x20] home-slot saves and epilogue.
    bool htmlArg;
    (&htmlArg)[0] = reqHtml;

    UPInt textLen = SFwcslen(pnewText);
    UPInt buffLen = textLen * 3 + 1;
    char stackBuff[512];
    char* pbuff;
    if (buffLen <= sizeof(stackBuff))
        pbuff = stackBuff;
    else
        pbuff = (char*)Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, buffLen, 0);

    UTF8Util::EncodeString(pbuff, pnewText);
    SetTextValue(pbuff, htmlArg);

    if (textLen >= sizeof(stackBuff))
        Scaleform_Memory_pGlobalHeap->Free(pbuff);
}
}
}
}   // namespace ns_Scaleform_GFx_TextField_SetText

// @f4 0x14229a360  Scaleform/gfx/GFx_TextField.cpp:2361
namespace ns_Scaleform_GFx_TextField_SetWidth {
namespace Scaleform {

namespace GFx { class TextField; }

namespace Render {

template <class T>
class Rect
{
public:
    T x1, y1, x2, y2;
};

class TreeNode {};

class TreeText : public TreeNode
{
public:
    void NotifyLayoutChanged();
};

namespace Text {

class DocView
{
public:
    enum UseType { UseExternally = 1 };
    const Rect<float>& GetViewRect();
protected:
    void SetViewRect(const Rect<float>& rect, UseType where);
    friend class GFx::TextField;
};

}

}

namespace GFx {

class DisplayObjectBase
{
public:
    virtual void vf0();
    Render::TreeNode* GetRenderNode() const;
};

class InteractiveObject : public DisplayObjectBase
{
public:
    char pad[0xe0 - 8];
};

class TextField : public InteractiveObject
{
public:
    virtual void SetWidth(double width);

    Render::Text::DocView* pDocument;       // 0xe0
    char pad[0xfc - 0xe8];
    unsigned long Flags;                    // 0xfc
};

// src: PC_PDB_2019 0x14229a360
void TextField::SetWidth(double width)
{
    const Render::Rect<float>& cur = pDocument->GetViewRect();
    float top = cur.y1;
    float left = cur.x1;
    float bottom = cur.y2;
    Render::Rect<float> viewRect;
    viewRect.y1 = top;
    viewRect.x1 = left;
    viewRect.y2 = bottom;
    viewRect.x2 = left + (float)(width * 20.0);
    pDocument->SetViewRect(viewRect, Render::Text::DocView::UseExternally);
    Flags |= 0x2000;
    ((Render::TreeText*)GetRenderNode())->NotifyLayoutChanged();
}

}
}
}   // namespace ns_Scaleform_GFx_TextField_SetWidth

// @f4 0x14229ac60  Scaleform/gfx/GFx_TextField.cpp:456
namespace ns_Scaleform_GFx_TextField_UpdateTransform3D {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_TextField.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14229ac60
extern "C" void* memcpy(void* dst, const void* src, size_t count);
extern "C" void* memset(void* dst, int value, size_t count);
extern "C" float sinf(float x);
extern "C" float cosf(float x);

namespace Scaleform {
typedef unsigned char       UInt8;
typedef short               SInt16;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
}
namespace Scaleform {
    typedef double  Double;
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
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform {
template<class T>
class AtomicValueBase
{
};
}
namespace Scaleform {
template<class T>
struct ListNode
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
class   WeakPtrProxy;
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
protected:
    mutable int    RefCount;
public:
     virtual ~RefCountNTSImplCore();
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
class RefCountWeakSupportImpl : public RefCountNTSImpl
{
protected:
    mutable WeakPtrProxy*   pWeakProxy;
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
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline C* operator -> ()  const        { return pObject; }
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
}
namespace Scaleform {
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
}
namespace Scaleform { namespace GFx {
class InteractiveObject;
}}
namespace Scaleform {
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
public:
    T   x;
    T   y;
    inline Point(T x2, T y2)           { SetPoint(x2,y2); }
    inline void SetPoint(T x2, T y2)           { x=x2; y=y2; }
};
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
    inline Point<T> TopLeft() const       { return Point<T>(x1, y1); }
};
typedef Point<float> PointF;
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
template<>
class Matrix2x4Data<float>
{
public:
    static const unsigned Rows = 2;
    __declspec(align(16)) float M[Rows][4];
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
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    public:
        static Matrix3x4    Scaleform_Render_Matrix3x4_float_Identity;
        enum NoInitType { NoInit };
        Matrix3x4(NoInitType) {  }
        Matrix3x4()                              { SetIdentity(); }
        Matrix3x4(const Matrix3x4 &mat)          { *this = mat;  }
        Matrix3x4(const Matrix3x4 &m1, const Matrix3x4 &m2)     { MultiplyMatrix(m1, m2); }
         bool IsValid() const;
        void Set(const T *pVals, int count) { ((void)0); memcpy(M, pVals, count*sizeof(T));   }
        void Set(const Matrix3x4 &mat)      { Set(&mat.M[0][0], 12); }
         void SetIdentity();
        void Clear()                        {  memset(M, 0, sizeof(M)); }
        static inline Matrix3x4<T> Scaling(T sX, T sY, T sZ);
        static inline Matrix3x4<T> Translation(T tX, T tY, T tZ);
         void MultiplyMatrix(const Matrix3x4 &m1, const Matrix3x4 &m2);
        inline const Matrix3x4&            operator =  (const Matrix3x4 &m)
        {
            Set(m);
            return *this;
        }
        inline static Matrix3x4<T> RotationX(T angleRad);
        inline static Matrix3x4<T> RotationY(T angleRad);
        inline static Matrix3x4<T> RotationZ(T angleRad);
    };
    template<typename T>
    inline void Matrix3x4<T>::SetIdentity()
    {
        Clear();
        M[0][0] = 1;
        M[1][1] = 1;
        M[2][2] = 1;
    }
    template<typename T>
    inline Matrix3x4<T> Matrix3x4<T>::RotationX(T angle)
    {
        Matrix3x4<T> mat;
        T c = cosf((float)angle);
        T s = sinf((float)angle);
        mat.M[0][0] = 1.0f;
        mat.M[1][0] = 0.0f;
        mat.M[2][0] = 0.0f;
        mat.M[0][1] = 0.0f;
        mat.M[1][1] = c;
        mat.M[2][1] = s;
        mat.M[0][2] = 0.0f;
        mat.M[1][2] = -s;
        mat.M[2][2] = c;
        return mat;
    }
    template<typename T>
    inline Matrix3x4<T> Matrix3x4<T>::RotationY(T angle)
    {
        Matrix3x4<T> mat;
        T c = cosf((float)angle);
        T s = sinf((float)angle);
        mat.M[0][0] = c;
        mat.M[1][0] = 0.0f;
        mat.M[2][0] = -s;
        mat.M[0][1] = 0.0f;
        mat.M[1][1] = 1;
        mat.M[2][1] = 0.0f;
        mat.M[0][2] = s;
        mat.M[1][2] = 0.0f;
        mat.M[2][2] = c;
        return mat;
    }
    template<typename T>
    inline Matrix3x4<T> Matrix3x4<T>::RotationZ(T angle)
    {
        Matrix3x4<T> mat;
        T c = cosf((float)angle);
        T s = sinf((float)angle);
        mat.M[0][0] = c;
        mat.M[1][0] = s;
        mat.M[2][0] = 0.0f;
        mat.M[0][1] = -s;
        mat.M[1][1] = c;
        mat.M[2][1] = 0.0f;
        mat.M[0][2] = 0.0f;
        mat.M[1][2] = 0.0f;
        mat.M[2][2] = 1.0f;
        return mat;
    }
    template<typename T>
    inline Matrix3x4<T> Matrix3x4<T>::Translation(T tX, T tY, T tZ)
    {
        Matrix3x4<T> mat;
        mat.M[0][3] = tX;
        mat.M[1][3] = tY;
        mat.M[2][3] = tZ;
        return mat;
    }
    template<typename T>
    inline Matrix3x4<T> Matrix3x4<T>::Scaling(T sX, T sY, T sZ)
    {
        Matrix3x4<T> mat;
        mat.M[0][0] = sX;
        mat.M[1][1] = sY;
        mat.M[2][2] = sZ;
        return mat;
    }
    typedef Matrix3x4<float> Matrix3F;
    template<>
    class Matrix3x4Data<float>
    {
    public:
        static const unsigned Rows = 3;
        __declspec(align(16)) float M[Rows][4];
    };
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix4x4Data
{
};
template <typename T>
class Matrix4x4 : public Matrix4x4Data<T>
{
};
}}
namespace Scaleform {
namespace GFx {
using Render::Matrix2F;
using Render::Matrix3F;
}}
namespace Scaleform { namespace GFx {
class ResourceId
{
};
class FileTypeConstants
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
};
}}
namespace Scaleform {
namespace GFx {
class MovieDefImpl;
class CharacterDef : public Resource
{
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
protected:
    virtual bool    IsVerboseActionErrors() const   ;
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    template <class C> class DisplayHandle;
}
    using ContextImpl::Context;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry
{
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
};
}}}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry
{
};
class TreeContainer : public TreeNode
{
};
}}
namespace Scaleform { namespace Render {
class Filter : public RefCountBase<Filter, Stat_Default_Mem>
{
};
}}
namespace Scaleform { namespace Render {
class MeshProvider
{
};
}}
namespace Scaleform {
namespace GFx {
class ASMovieRootBase;
}}
namespace Scaleform {
namespace GFx {
class AvmDisplayObjBase
{
};
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, StatMV_MovieClip_Mem>,
                          public LogBase<DisplayObjectBase>
{
public:
    typedef Matrix2F                    Matrix;
    struct GeomDataType : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
        int     X, Y;
        Double  XScale, YScale;
        Double  Rotation;
        Matrix  OrigMatrix;
        Double  Z;
        Double  ZScale;
        Double  XRotation, YRotation;
    };
    struct IndirectTransformDataType : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
    struct PerspectiveDataType : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
protected:
    virtual Ptr<Render::TreeNode>   CreateRenderNode(Render::Context& context) const =0;
public:
    virtual const Matrix&   GetMatrix() const;
    virtual void            SetMatrix(const Matrix& m);
    virtual const Matrix3F& GetMatrix3D() const;
    virtual void            SetMatrix3D(const Matrix3F& m);
public:
protected:
    ASMovieRootBase*        pASRoot;
    ResourceId              Id;
    int                     Depth;
    unsigned                CreateFrame;
    union
    {
        InteractiveObject*  pParent;
        DisplayObjectBase*  pParentChar;
    };
    mutable float           LastHitTestX;
    mutable Ptr<Render::TreeNode> pRenNode;
    GeomDataType*           pGeomData;
    PerspectiveDataType*    pPerspectiveData;
    IndirectTransformDataType* pIndXFormData;
    UInt8                   AvmObjOffset;
};
class CharacterHandle : public NewOverrideBase<StatMV_MovieClip_Mem>
{
};
class DisplayObject : public DisplayObjectBase
{
protected:
    mutable Ptr<CharacterHandle>    pNameHandle;
    union
    {
        DisplayObject*              pMaskCharacter;
        DisplayObject*              pMaskOwner;
    };
    struct ScrollRectInfo : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
    ScrollRectInfo*                 pScrollRect;
    UInt16                          Flags;
};
}}
namespace Scaleform { namespace GFx {
class InteractiveObject : public DisplayObject
{
public:
    InteractiveObject*  pPlayNext;
    InteractiveObject*  pPlayPrev;
    union
    {
        InteractiveObject* pPlayNextOpt;
        InteractiveObject* pNextUnloaded;
    };
    InteractiveObject*  pPlayPrevOpt;
protected:
    Ptr<MovieDefImpl>               pDefImpl;
    UInt32      Flags;
    SInt16      TabIndex;
    UInt16      FocusGroupMask;
    UInt8       RollOverCnt;
public:
    void                    (__cdecl *pDisplayCallback)(void*);
    void*                   DisplayCallbackUserPtr;
};
}}
namespace Scaleform {
namespace GFx {
struct TextFieldDef : public CharacterDef
{
};
}}
namespace Scaleform {
namespace Render {
namespace Text {
class EditorKitBase : public RefCountBase<EditorKitBase, StatRender_Text_Mem>
{
};
class DocView : public RefCountBase<DocView, StatRender_Text_Mem>
{
public:
    const RectF& GetViewRect();
};
}}}
namespace Scaleform {
namespace GFx {
namespace Text {
using namespace Render::Text;
}}}
namespace Scaleform {
namespace GFx {
class TextField : public InteractiveObject
{
protected:
    Ptr<TextFieldDef>   pDef;
    Ptr<Text::DocView>  pDocument;
public:
    virtual void            UpdateTransform3D();
};
}}
namespace Scaleform {
namespace GFx {
void TextField::UpdateTransform3D()
{
    Matrix3F rotXMat(Matrix3F::NoInit), transMat(Matrix3F::NoInit), scaleMat(Matrix3F::NoInit), rotYMat(Matrix3F::NoInit), rotZMat(Matrix3F::NoInit);
    Render::PointF topLeftOffset = pDocument->GetViewRect().TopLeft();
    transMat = Matrix3F::Translation((float)pGeomData->X - topLeftOffset.x, (float)pGeomData->Y - topLeftOffset.y,(float)pGeomData->Z);
    scaleMat = Matrix3F::Scaling((float)pGeomData->XScale/100.f, (float)pGeomData->YScale/100.f, (float)pGeomData->ZScale/100.f);
    rotXMat = pGeomData->XRotation != 0.0 ? Matrix3F::RotationX((float)(double(pGeomData->XRotation)*((double(3.14159265358979323846)))/(double(180.0)))) : Matrix3F::Scaleform_Render_Matrix3x4_float_Identity;
    rotYMat = pGeomData->YRotation != 0.0 ? Matrix3F::RotationY((float)(double(pGeomData->YRotation)*((double(3.14159265358979323846)))/(double(180.0)))) : Matrix3F::Scaleform_Render_Matrix3x4_float_Identity;
    rotZMat =  pGeomData->Rotation != 0.0 ? Matrix3F::RotationZ((float)(double(pGeomData->Rotation)*((double(3.14159265358979323846)))/(double(180.0))))  : Matrix3F::Scaleform_Render_Matrix3x4_float_Identity;
    Matrix3F m(transMat, Matrix3F(Matrix3F(rotZMat, rotYMat), Matrix3F(rotXMat, scaleMat)));
    if (m.IsValid())
        SetMatrix3D(m);
}
}}
}   // namespace ns_Scaleform_GFx_TextField_UpdateTransform3D
