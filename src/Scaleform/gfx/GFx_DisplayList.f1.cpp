// Functions of Scaleform/gfx/GFx_DisplayList in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142205a10  Scaleform/gfx/GFx_DisplayList.cpp:1305
namespace ns_Scaleform_GFx_DisplayList_GetBounds {
// src: PC_PDB_2019 0x142205a10
// Scaleform::GFx::DisplayList::GetBounds, from Scaleform/GFx/GFx_DisplayList.cpp.

typedef size_t UPInt;

namespace Scaleform {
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
    inline explicit Rect(T val)                           { SetRect(val, val); }
    inline Rect(const Rect<T>& rc)                        { SetRect(rc); }
    inline Rect(T l, T t, T r, T b)                       { SetRect(l, t, r, b); }
    inline void SetRect(T l, T t, T r, T b)               { x1 = l; y1 = t; x2 = r; y2 = b; }
    inline void SetRect(T w, T h)                         { SetRect(0, 0, w, h); }
    inline void SetRect(const Rect<T>& rc)                { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
    inline bool IsEmpty() const                           { return (x1 >= x2) || (y1 >= y2); }

    inline void UnionRect(Rect<T>* pdest, const Rect<T>& rc) const
    {
        pdest->x1 = (x1 > rc.x1) ? rc.x1 : x1;
        pdest->x2 = (x2 > rc.x2) ? x2 : rc.x2;
        pdest->y1 = (y1 > rc.y1) ? rc.y1 : y1;
        pdest->y2 = (y2 > rc.y2) ? y2 : rc.y2;
    }

    inline Rect<T>& Union(T l, T t, T r, T b)
    {
        Rect<T> ur;
        UnionRect(&ur, Rect<T>(l, t, r, b));
        SetRect(ur);
        return *this;
    }

    inline Rect<T>& Union(const Rect<T>& rc)              { return Union(rc.x1, rc.y1, rc.x2, rc.y2); }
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

    inline const Matrix2x4<T>& operator*=(const Matrix2x4<T>& m)
    {
        return Prepend(m);
    }

    inline Matrix2x4(const Matrix2x4<T>& m)                { SetMatrix(m); }

    inline Matrix2x4<T>& Prepend(const Matrix2x4<T>& m)
    {
        Matrix2x4<T> t = *this;
        M[0][0] = t.M[0][0] * m.M[0][0] + t.M[0][1] * m.M[1][0];
        M[1][0] = t.M[1][0] * m.M[0][0] + t.M[1][1] * m.M[1][0];
        M[0][1] = t.M[0][0] * m.M[0][1] + t.M[0][1] * m.M[1][1];
        M[1][1] = t.M[1][0] * m.M[0][1] + t.M[1][1] * m.M[1][1];
        M[0][2] = M[1][2] = 0;
        M[0][3] = t.M[0][0] * m.M[0][3] + t.M[0][1] * m.M[1][3] + t.M[0][3];
        M[1][3] = t.M[1][0] * m.M[0][3] + t.M[1][1] * m.M[1][3] + t.M[1][3];
        return *this;
    }
};

typedef Matrix2x4<float> Matrix2F;
typedef Rect<float>      RectF;

} // namespace Render

namespace GFx {

using Render::Matrix2F;
using Render::RectF;

// Display objects are polymorphic; the two methods this file calls sit at
// fixed slots of the object's vtable.
class DisplayObjectBase
{
public:
    virtual ~DisplayObjectBase();
    virtual void Unused1();
    virtual const Matrix2F& GetMatrix() const;
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual void Unused33();
    virtual void Unused34();
    virtual void Unused35();
    virtual void Unused36();
    virtual void Unused37();
    virtual void Unused38();
    virtual void Unused39();
    virtual void Unused40();
    virtual void Unused41();
    virtual void Unused42();
    virtual void Unused43();
    virtual void Unused44();
    virtual void Unused45();
    virtual void Unused46();
    virtual void Unused47();
    virtual void Unused48();
    virtual void Unused49();
    virtual void Unused50();
    virtual void Unused51();
    virtual void Unused52();
    virtual void Unused53();
    virtual void Unused54();
    virtual void Unused55();
    virtual void Unused56();
    virtual void Unused57();
    virtual void Unused58();
    virtual void Unused59();
    virtual void Unused60();
    virtual RectF GetBounds(const Matrix2F& transform) const;
};

template <typename T>
class ArrayLH
{
public:
    T*    pData;
    UPInt Size;
    UPInt Capacity;

    UPInt       GetSize() const                 { return Size; }
    const T&    operator[](UPInt i) const       { return pData[i]; }
};

class DisplayList
{
public:
    struct DisplayEntry
    {
        DisplayObjectBase* pCharacter;
        unsigned           TreeIndex;
        unsigned           MaskTreeIndex;

        DisplayObjectBase* GetDisplayObject() const { return pCharacter; }
    };

    UPInt GetCount() const                         { return DisplayObjectArray.GetSize(); }
    DisplayObjectBase* GetDisplayObject(UPInt i) const
    {
        return DisplayObjectArray[i].GetDisplayObject();
    }

    RectF GetBounds(const Matrix2F& transform) const;

private:
    ArrayLH<DisplayEntry> DisplayObjectArray;
    void*                 DepthToIndexMap;
    void*                 pCachedChar;
    unsigned short        ModId;
    unsigned char         Flags;
};

RectF DisplayList::GetBounds(const Matrix2F& transform) const
{
    DisplayObjectBase* ch;
    UPInt              i, n = GetCount();
    RectF              r(0);
    RectF              tempRect;
    Matrix2F           m;

    for (i = 0; i < n; i++)
    {
        ch = GetDisplayObject(i);
        if (ch != NULL)
        {
            // Build transform to target.
            m = transform;
            m *= ch->GetMatrix();
            // Get bounds transformed by matrix.
            tempRect = ch->GetBounds(m);

            if (!tempRect.IsEmpty())
            {
                if (!r.IsEmpty())
                    r.Union(tempRect);
                else
                    r = tempRect;
            }
        }
    }
    return r;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_DisplayList_GetBounds

// @f4 0x1422061b0  Scaleform/gfx/GFx_DisplayList.cpp:1341
namespace ns_Scaleform_GFx_DisplayList_GetRectBounds {
// src: PC_PDB_2019 0x1422061b0
// Scaleform::GFx::DisplayList::GetRectBounds, from Scaleform/GFx/GFx_DisplayList.cpp.

typedef size_t UPInt;

namespace Scaleform {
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
    inline explicit Rect(T val)                           { SetRect(val, val); }
    inline Rect(const Rect<T>& rc)                        { SetRect(rc); }
    inline Rect(T l, T t, T r, T b)                       { SetRect(l, t, r, b); }
    inline void SetRect(T l, T t, T r, T b)               { x1 = l; y1 = t; x2 = r; y2 = b; }
    inline void SetRect(T w, T h)                         { SetRect(0, 0, w, h); }
    inline void SetRect(const Rect<T>& rc)                { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
    inline bool IsEmpty() const                           { return (x1 >= x2) || (y1 >= y2); }

    inline void UnionRect(Rect<T>* pdest, const Rect<T>& rc) const
    {
        pdest->x1 = (x1 > rc.x1) ? rc.x1 : x1;
        pdest->x2 = (x2 > rc.x2) ? x2 : rc.x2;
        pdest->y1 = (y1 > rc.y1) ? rc.y1 : y1;
        pdest->y2 = (y2 > rc.y2) ? y2 : rc.y2;
    }

    inline Rect<T>& Union(T l, T t, T r, T b)
    {
        Rect<T> ur;
        UnionRect(&ur, Rect<T>(l, t, r, b));
        SetRect(ur);
        return *this;
    }

    inline Rect<T>& Union(const Rect<T>& rc)              { return Union(rc.x1, rc.y1, rc.x2, rc.y2); }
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

    inline const Matrix2x4<T>& operator*=(const Matrix2x4<T>& m)
    {
        return Prepend(m);
    }

    inline Matrix2x4(const Matrix2x4<T>& m)                { SetMatrix(m); }

    inline Matrix2x4<T>& Prepend(const Matrix2x4<T>& m)
    {
        Matrix2x4<T> t = *this;
        M[0][0] = t.M[0][0] * m.M[0][0] + t.M[0][1] * m.M[1][0];
        M[1][0] = t.M[1][0] * m.M[0][0] + t.M[1][1] * m.M[1][0];
        M[0][1] = t.M[0][0] * m.M[0][1] + t.M[0][1] * m.M[1][1];
        M[1][1] = t.M[1][0] * m.M[0][1] + t.M[1][1] * m.M[1][1];
        M[0][2] = M[1][2] = 0;
        M[0][3] = t.M[0][0] * m.M[0][3] + t.M[0][1] * m.M[1][3] + t.M[0][3];
        M[1][3] = t.M[1][0] * m.M[0][3] + t.M[1][1] * m.M[1][3] + t.M[1][3];
        return *this;
    }
};

typedef Matrix2x4<float> Matrix2F;
typedef Rect<float>      RectF;

} // namespace Render

namespace GFx {

using Render::Matrix2F;
using Render::RectF;

// Display objects are polymorphic; the two methods this file calls sit at
// fixed slots of the object's vtable.
class DisplayObjectBase
{
public:
    virtual ~DisplayObjectBase();
    virtual void Unused1();
    virtual const Matrix2F& GetMatrix() const;
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual void Unused33();
    virtual void Unused34();
    virtual void Unused35();
    virtual void Unused36();
    virtual void Unused37();
    virtual void Unused38();
    virtual void Unused39();
    virtual void Unused40();
    virtual void Unused41();
    virtual void Unused42();
    virtual void Unused43();
    virtual void Unused44();
    virtual void Unused45();
    virtual void Unused46();
    virtual void Unused47();
    virtual void Unused48();
    virtual void Unused49();
    virtual void Unused50();
    virtual void Unused51();
    virtual void Unused52();
    virtual void Unused53();
    virtual void Unused54();
    virtual void Unused55();
    virtual void Unused56();
    virtual void Unused57();
    virtual void Unused58();
    virtual void Unused59();
    virtual void Unused60();
    virtual RectF GetBounds(const Matrix2F& transform) const;
    virtual RectF GetRectBounds(const Matrix2F& transform) const;
};

template <typename T>
class ArrayLH
{
public:
    T*    pData;
    UPInt Size;
    UPInt Capacity;

    UPInt       GetSize() const                 { return Size; }
    const T&    operator[](UPInt i) const       { return pData[i]; }
};

class DisplayList
{
public:
    struct DisplayEntry
    {
        DisplayObjectBase* pCharacter;
        unsigned           TreeIndex;
        unsigned           MaskTreeIndex;

        DisplayObjectBase* GetDisplayObject() const { return pCharacter; }
    };

    UPInt GetCount() const                         { return DisplayObjectArray.GetSize(); }
    DisplayObjectBase* GetDisplayObject(UPInt i) const
    {
        return DisplayObjectArray[i].GetDisplayObject();
    }

    RectF GetRectBounds(const Matrix2F& transform) const;

private:
    ArrayLH<DisplayEntry> DisplayObjectArray;
    void*                 DepthToIndexMap;
    void*                 pCachedChar;
    unsigned short        ModId;
    unsigned char         Flags;
};

RectF DisplayList::GetRectBounds(const Matrix2F& transform) const
{
    DisplayObjectBase* ch;
    UPInt              i, n = GetCount();
    RectF              r(0);
    RectF              tempRect;
    Matrix2F           m;

    for (i = 0; i < n; i++)
    {
        ch = GetDisplayObject(i);
        if (ch != NULL)
        {
            // Build transform to target.
            m = transform;
            m *= ch->GetMatrix();
            // Get bounds transformed by matrix.
            tempRect = ch->GetRectBounds(m);

            if (!tempRect.IsEmpty())
            {
                if (!r.IsEmpty())
                    r.Union(tempRect);
                else
                    r = tempRect;
            }
        }
    }
    return r;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_DisplayList_GetRectBounds
