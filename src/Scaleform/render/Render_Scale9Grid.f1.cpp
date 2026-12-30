// Functions of Scaleform/render/Render_Scale9Grid in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142368740  Scaleform/kernel/sf_alg.h:171
namespace ns_Scaleform_Alg_QuickSortSliced_ArrayStaticBuffPOD {
namespace Scaleform {
namespace Alg {
struct TmpVertexType {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};
struct ArrayStaticBuffPOD_TmpVertex {
    uint8_t unk00[0x378];
    TmpVertexType* Data;
    TmpVertexType& operator[](size_t i) { return Data[i]; }
};

template <class T>
static __forceinline void Swap(T& a, T& b) {
    T temp = a;
    a = b;
    b = temp;
}

// src: PC_PDB_2019 0x142368740
void QuickSortSliced(
    ArrayStaticBuffPOD_TmpVertex& arr,
    size_t start,
    size_t end,
    bool (*less)(const TmpVertexType&, const TmpVertexType&)) {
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
}   // namespace ns_Scaleform_Alg_QuickSortSliced_ArrayStaticBuffPOD

// @f4 0x142368bf0  Scaleform/render/Render_Scale9Grid.cpp:61
namespace ns_Scaleform_Render_Scale9GridInfo_ctor_Rect {
// src: PC_PDB_2019 0x142368bf0
// Scaleform::Render::Scale9GridInfo::Scale9GridInfo, from
// Scaleform/Render/Render_Scale9Grid.cpp.

namespace Scaleform {

// The object's reference-counted head: vtable pointer followed by the
// reference count. The class vtable itself is installed by name below.
extern char Scaleform_Render_Scale9GridInfo_vftable[];

class RefCountImplCore
{
public:
    volatile int RefCount;

    RefCountImplCore() : RefCount(1) { }
    virtual ~RefCountImplCore();
};

class Scale9GridInfoBase : public RefCountImplCore
{
public:
    Scale9GridInfoBase()
    {
        *(void**)this = Scaleform_Render_Scale9GridInfo_vftable;
    }
};

namespace Render {

template <typename T>
class RectData
{
public:
    T x1, y1, x2, y2;
};

template <typename T>
class Rect : public RectData<T>
{
public:
    inline Rect()                                         { SetRect(0, 0, 0, 0); }
    inline Rect(const Rect<T>& rc)                        { SetRect(rc); }
    inline void SetRect(T l, T t, T r, T b)               { x1 = l; y1 = t; x2 = r; y2 = b; }
    inline void SetRect(const Rect<T>& rc)                { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
    inline const Rect<T>& operator=(const Rect<T>& rc)    { SetRect(rc); return *this; }
};

template <typename T>
class Matrix2x4Data
{
public:
    static const unsigned Rows = 2;
    T M[Rows][4];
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

    inline Matrix2x4()                                    { SetIdentity(); }
    inline Matrix2x4(const Matrix2x4<T>& m)               { SetMatrix(m); }

    inline void SetIdentity()
    {
        M[0][0] = 1.0f; M[0][1] = 0.0f; M[0][2] = 0.0f; M[0][3] = 0.0f;
        M[1][0] = 0.0f; M[1][1] = 1.0f; M[1][2] = 0.0f; M[1][3] = 0.0f;
    }

    inline void SetMatrix(const Matrix2x4<T>& m)
    {
        M[0][0] = m.M[0][0]; M[0][1] = m.M[0][1]; M[0][2] = m.M[0][2]; M[0][3] = m.M[0][3];
        M[1][0] = m.M[1][0]; M[1][1] = m.M[1][1]; M[1][2] = m.M[1][2]; M[1][3] = m.M[1][3];
    }

    inline const Matrix2x4<T>& operator=(const Matrix2x4<T>& m)
    {
        SetMatrix(m);
        return *this;
    }

    void SetInverse(const Matrix2x4& m);

    inline Matrix2x4<T> GetInverse() const
    {
        Matrix2x4<T> m;
        m.SetInverse(*this);
        return m;
    }

    Matrix2x4<T>& Append(const Matrix2x4& m);
};

typedef Matrix2x4<float> Matrix2F;
typedef Rect<float>      RectF;

class __declspec(novtable) Scale9GridInfo : public Scale9GridInfoBase
{
public:
    RectF     Scale9;
    Matrix2F  S9gMatrix;
    Matrix2F  ShapeMatrix;
    RectF     Bounds;

    RectF     ResultingGrid;
    Matrix2F  InverseMatrix;
    Matrix2F  ResultingMatrices[9];

    __declspec(nothrow) Scale9GridInfo(const RectF& s9Rect, const Matrix2F& s9gMtx,
                                       const Matrix2F& shapeMtx, const RectF& bounds);

    void Compute();
};

Scale9GridInfo::Scale9GridInfo(const RectF& s9Rect,
                               const Matrix2F& s9gMtx,
                               const Matrix2F& shapeMtx,
                               const RectF& bounds)
{
    Scale9 = s9Rect;
    S9gMatrix  = s9gMtx;
    ShapeMatrix = shapeMtx;
    Bounds = bounds;

    InverseMatrix = S9gMatrix.GetInverse();
    InverseMatrix.Append(ShapeMatrix.GetInverse());

    Compute();
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_Scale9GridInfo_ctor_Rect

// @f4 0x142368fb0  Scaleform/render/Render_Scale9Grid.cpp:75
namespace ns_Scaleform_Render_Scale9GridInfo_ctor_Scale9GridData {
// src: PC_PDB_2019 0x142368fb0
// Scaleform::Render::Scale9GridInfo::Scale9GridInfo, from
// Scaleform/Render/Render_Scale9Grid.cpp.

namespace Scaleform {

// The object's reference-counted head: vtable pointer followed by the
// reference count. The class vtable itself is installed by name below.
extern char Scaleform_Render_Scale9GridInfo_vftable[];

class RefCountImplCore
{
public:
    volatile int RefCount;

    RefCountImplCore() : RefCount(1) { }
    virtual ~RefCountImplCore();
};

class Scale9GridInfoBase : public RefCountImplCore
{
public:
    Scale9GridInfoBase()
    {
        *(void**)this = Scaleform_Render_Scale9GridInfo_vftable;
    }
};

namespace Render {

template <typename T>
class RectData
{
public:
    T x1, y1, x2, y2;
};

template <typename T>
class Rect : public RectData<T>
{
public:
    inline Rect()                                         { SetRect(0, 0, 0, 0); }
    inline Rect(const Rect<T>& rc)                        { SetRect(rc); }
    inline void SetRect(T l, T t, T r, T b)               { x1 = l; y1 = t; x2 = r; y2 = b; }
    inline void SetRect(const Rect<T>& rc)                { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
    inline const Rect<T>& operator=(const Rect<T>& rc)    { SetRect(rc); return *this; }
};

template <typename T>
class Matrix2x4Data
{
public:
    static const unsigned Rows = 2;
    T M[Rows][4];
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

    inline Matrix2x4()                                    { SetIdentity(); }
    inline Matrix2x4(const Matrix2x4<T>& m)               { SetMatrix(m); }

    inline void SetIdentity()
    {
        M[0][0] = 1.0f; M[0][1] = 0.0f; M[0][2] = 0.0f; M[0][3] = 0.0f;
        M[1][0] = 0.0f; M[1][1] = 1.0f; M[1][2] = 0.0f; M[1][3] = 0.0f;
    }

    inline void SetMatrix(const Matrix2x4<T>& m)
    {
        M[0][0] = m.M[0][0]; M[0][1] = m.M[0][1]; M[0][2] = m.M[0][2]; M[0][3] = m.M[0][3];
        M[1][0] = m.M[1][0]; M[1][1] = m.M[1][1]; M[1][2] = m.M[1][2]; M[1][3] = m.M[1][3];
    }

    inline const Matrix2x4<T>& operator=(const Matrix2x4<T>& m)
    {
        SetMatrix(m);
        return *this;
    }

    void SetInverse(const Matrix2x4& m);

    inline Matrix2x4<T> GetInverse() const
    {
        Matrix2x4<T> m;
        m.SetInverse(*this);
        return m;
    }

    Matrix2x4<T>& Append(const Matrix2x4& m);
};

typedef Matrix2x4<float> Matrix2F;
typedef Rect<float>      RectF;

// The stored scale-nine description the constructor copies from.
class Scale9GridData
{
public:
    uint64_t unk00;
    uint64_t unk08;
    RectF    S9Rect;
    RectF    Bounds;
    Matrix2F ShapeMtx;
    Matrix2F Scale9Mtx;
    Matrix2F ViewMtx;
};

class __declspec(novtable) Scale9GridInfo : public Scale9GridInfoBase
{
public:
    RectF     Scale9;
    Matrix2F  S9gMatrix;
    Matrix2F  ShapeMatrix;
    RectF     Bounds;

    RectF     ResultingGrid;
    Matrix2F  InverseMatrix;
    Matrix2F  ResultingMatrices[9];

    __declspec(nothrow) Scale9GridInfo(const RectF& s9Rect, const Matrix2F& s9gMtx,
                                       const Matrix2F& shapeMtx, const RectF& bounds);
    __declspec(nothrow) Scale9GridInfo(const Scale9GridData* s9g, const Matrix2F& viewMtx);

    void Compute();
};

Scale9GridInfo::Scale9GridInfo(const Scale9GridData* s9g, const Matrix2F& viewMtx)
{
    Scale9       = s9g->S9Rect;
    S9gMatrix    = s9g->Scale9Mtx;
    ShapeMatrix  = s9g->ShapeMtx;
    Bounds       = s9g->Bounds;

    InverseMatrix = S9gMatrix.GetInverse();
    InverseMatrix.Append(ShapeMatrix.GetInverse());
    InverseMatrix.Append(viewMtx);

    Compute();
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_Scale9GridInfo_ctor_Scale9GridData
