// Functions of Scaleform/gfx/GFx_PlayerImpl in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x1420faf90  Scaleform/gfx/GFx_PlayerImpl.h:229
namespace ns_Scaleform_GFx_AutoTabSortFunctor_operator_call {
// src: PC_PDB_2019 0x1420faf90 (function name, parameter and local names)
// src: PDB 1.10.155 (class, struct, member and method names, layouts, base classes, virtual slots, template arguments)
namespace Scaleform
{
    namespace Alg
    {
        // src: PDB 1.10.155 (Abs)
        template <typename Number>
        inline const Number Abs(const Number value)
        {
            return (value >= 0) ? value : -value;
        }
    }

    namespace Render
    {
        template <class T> struct RectData;
        template <class T> class Rect;
        template <class T> class Point;
        template <class T> class Matrix2x4Data;
        template <class T> class Matrix2x4;

        // src: PDB 1.10.155 (members, constructor)
        template <>
        class Point<float>
        {
        public:
            Point(float xPos, float yPos) : x(xPos), y(yPos) {}

            float x;
            float y;
        };

        // src: PDB 1.10.155 (members)
        template <>
        struct RectData<float>
        {
            float x1;
            float y1;
            float x2;
            float y2;
        };

        // src: PDB 1.10.155 (base, constructor, HCenter, VCenter, Center)
        template <>
        class Rect<float> : public RectData<float>
        {
        public:
            Rect() {}

            float HCenter() const { return (x2 + x1) / 2; }
            float VCenter() const { return (y2 + y1) / 2; }
            Point<float> Center() const { return Point<float>(HCenter(), VCenter()); }
        };

        // src: PDB 1.10.155 (member; 16-byte alignment as the library declares it)
        template <>
        class Matrix2x4Data<float>
        {
        public:
            __declspec(align(16)) float M[2][4];
        };

        // src: PDB 1.10.155 (base, constructor, SetIdentity, both EncloseTransform forms)
        template <>
        class Matrix2x4<float> : public Matrix2x4Data<float>
        {
        public:
            Matrix2x4() { SetIdentity(); }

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

            void EncloseTransform(Rect<float>* bounds, const Rect<float>& area) const;

            Rect<float> EncloseTransform(const Rect<float>& area) const
            {
                Rect<float> bounds;
                EncloseTransform(&bounds, area);
                return bounds;
            }
        };
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (the destructor in slot 0, the Matrix type, both GetLevelMatrix forms)
        class DisplayObjectBase
        {
        public:
            typedef Render::Matrix2x4<float> Matrix;

            virtual ~DisplayObjectBase();

            void GetLevelMatrix(Matrix* matrix) const;
            Matrix GetLevelMatrix() const
            {
                Matrix matrix;
                GetLevelMatrix(&matrix);
                return matrix;
            }
        };

        // src: PDB 1.10.155 (base)
        class DisplayObject : public DisplayObjectBase
        {
        };

        // src: PDB 1.10.155 (base, virtual slot 93); the slots this function does not call are named by their vtable
        // offsets
        class InteractiveObject : public DisplayObject
        {
        public:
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
            virtual void unknown060();
            virtual void unknown068();
            virtual void unknown070();
            virtual void unknown078();
            virtual void unknown080();
            virtual void unknown088();
            virtual void unknown090();
            virtual void unknown098();
            virtual void unknown0a0();
            virtual void unknown0a8();
            virtual void unknown0b0();
            virtual void unknown0b8();
            virtual void unknown0c0();
            virtual void unknown0c8();
            virtual void unknown0d0();
            virtual void unknown0d8();
            virtual void unknown0e0();
            virtual void unknown0e8();
            virtual void unknown0f0();
            virtual void unknown0f8();
            virtual void unknown100();
            virtual void unknown108();
            virtual void unknown110();
            virtual void unknown118();
            virtual void unknown120();
            virtual void unknown128();
            virtual void unknown130();
            virtual void unknown138();
            virtual void unknown140();
            virtual void unknown148();
            virtual void unknown150();
            virtual void unknown158();
            virtual void unknown160();
            virtual void unknown168();
            virtual void unknown170();
            virtual void unknown178();
            virtual void unknown180();
            virtual void unknown188();
            virtual void unknown190();
            virtual void unknown198();
            virtual void unknown1a0();
            virtual void unknown1a8();
            virtual void unknown1b0();
            virtual void unknown1b8();
            virtual void unknown1c0();
            virtual void unknown1c8();
            virtual void unknown1d0();
            virtual void unknown1d8();
            virtual void unknown1e0();
            virtual void unknown1e8();
            virtual void unknown1f0();
            virtual void unknown1f8();
            virtual void unknown200();
            virtual void unknown208();
            virtual void unknown210();
            virtual void unknown218();
            virtual void unknown220();
            virtual void unknown228();
            virtual void unknown230();
            virtual void unknown238();
            virtual void unknown240();
            virtual void unknown248();
            virtual void unknown250();
            virtual void unknown258();
            virtual void unknown260();
            virtual void unknown268();
            virtual void unknown270();
            virtual void unknown278();
            virtual void unknown280();
            virtual void unknown288();
            virtual void unknown290();
            virtual void unknown298();
            virtual void unknown2a0();
            virtual void unknown2a8();
            virtual void unknown2b0();
            virtual void unknown2b8();
            virtual void unknown2c0();
            virtual void unknown2c8();
            virtual void unknown2d0();
            virtual void unknown2d8();
            virtual void unknown2e0();
            virtual Render::Rect<float> GetFocusRect() const;
        };

        // src: PDB 1.10.155 (class, operator())
        class AutoTabSortFunctor
        {
        public:
            bool operator()(const InteractiveObject* a, const InteractiveObject* b) const;
        };

        // The order of tab stops when none are set: by rows from the top (bounds whose top edges, bottom edges or
        // centres lie within 20 of each other share a row), and within a row from the left.
        bool AutoTabSortFunctor::operator()(const InteractiveObject* a, const InteractiveObject* b) const
        {
            DisplayObjectBase::Matrix ma = a->GetLevelMatrix();
            DisplayObjectBase::Matrix mb = b->GetLevelMatrix();
            Render::Rect<float> aRect = ma.EncloseTransform(a->GetFocusRect());
            Render::Rect<float> bRect = mb.EncloseTransform(b->GetFocusRect());

            Render::Point<float> midpointA = aRect.Center();
            Render::Point<float> midpointB = bRect.Center();

            if (Alg::Abs(aRect.y1 - bRect.y1) <= 20.0f || Alg::Abs(aRect.y2 - bRect.y2) <= 20.0f ||
                Alg::Abs(midpointA.y - midpointB.y) <= 20.0f)
            {
                return midpointA.x < midpointB.x;
            }
            return midpointA.y < midpointB.y;
        }
    }
}
}   // namespace ns_Scaleform_GFx_AutoTabSortFunctor_operator_call

// @f4 0x1420fd8c0  Scaleform/render/Render_Matrix3x4.h:227
extern uint64_t security_cookie;
extern void Scaleform_Render_Matrix3x4_float_MultiplyMatrix(uint64_t, uint64_t, uint64_t);

void Scaleform_Render_Matrix3x4_float_Append_GFx_PlayerImpl(uint32_t *self,uint64_t matrixA)
{
  uint8_t buffer68 [32];
  uint32_t frame48[12];
  uint64_t frame18;

  frame18 = security_cookie ^ (uint64_t)buffer68;
  frame48[0] = *self;
  frame48[1] = self[1];
  frame48[2] = self[2];
  frame48[3] = self[3];
  frame48[4] = self[4];
  frame48[5] = self[5];
  frame48[6] = self[6];
  frame48[7] = self[7];
  frame48[8] = self[8];
  frame48[9] = self[9];
  frame48[10] = self[10];
  frame48[11] = self[0xb];
  Scaleform_Render_Matrix3x4_float_MultiplyMatrix((uint64_t)(self), (uint64_t)(matrixA), (uint64_t)(frame48));
  return;
}

// @f4 0x1420fd950  Scaleform/render/Render_Matrix3x4.h:233
extern uint64_t security_cookie;
extern void Scaleform_Render_Matrix3x4_float_MultiplyMatrix_Matrix2x4_2(uint64_t, uint64_t, uint64_t);

void Scaleform_Render_Matrix3x4_float_Append_Matrix2x4(uint32_t *self,uint64_t matrixA)
{
  uint8_t buffer68 [32];
  uint32_t frame48[12];
  uint64_t frame18;

  frame18 = security_cookie ^ (uint64_t)buffer68;
  frame48[0] = *self;
  frame48[1] = self[1];
  frame48[2] = self[2];
  frame48[3] = self[3];
  frame48[4] = self[4];
  frame48[5] = self[5];
  frame48[6] = self[6];
  frame48[7] = self[7];
  frame48[8] = self[8];
  frame48[9] = self[9];
  frame48[10] = self[10];
  frame48[11] = self[0xb];
  Scaleform_Render_Matrix3x4_float_MultiplyMatrix_Matrix2x4_2((uint64_t)(self), (uint64_t)(matrixA), (uint64_t)(frame48));
  return;
}

// @f4 0x1420fdad0  Scaleform/gfx/GFx_PlayerImpl.cpp:1758
namespace ns_Scaleform_GFx_MovieImpl_Capture {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_PlayerImpl.cpp, MovieImpl::Capture;
//      Render/Render_Matrix2x4.h, Render/Render_Matrix3x4.h (Matrix2x4/Matrix3x4 inline members)
// src: PC_PDB_2019 0x1420fdad0

typedef unsigned __int64 UPInt;
typedef unsigned __int64 UInt64;
typedef unsigned long UInt32;
typedef unsigned char UInt8;
typedef unsigned short UInt16;

extern "C" void* memmove(void*, const void*, UPInt);
extern "C" void* memset(void*, int, UPInt);
extern "C" void* memcpy(void*, const void*, UPInt);

namespace Scaleform {

class RefCountVImpl {
public:
    virtual ~RefCountVImpl();
    int RefCount;
    void AddRef();
    void Release();
};

class RefCountNTSImpl {
public:
    virtual ~RefCountNTSImpl();
    mutable int RefCount;
    void Release() const;
};

template<class C>
class Ptr {
public:
    C* pObject;
    Ptr() : pObject(0) { }
    Ptr(C& robj) : pObject(&robj) { }
    ~Ptr() { if (pObject) pObject->Release(); }
    Ptr<C>& operator=(C& robj)
    {
        if (pObject) pObject->Release();
        pObject = &robj;
        return *this;
    }
    Ptr<C>& operator=(C* p)
    {
        if (p) p->AddRef();
        if (pObject) pObject->Release();
        pObject = p;
        return *this;
    }
    C* operator->() const { return pObject; }
    C* GetPtr() const { return pObject; }
    operator C*() const { return pObject; }
};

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
public:
    typedef T ValueType;
    const ValueType* GetFirst() const { return Root.pNext; }
          ValueType* GetFirst()       { return Root.pNext; }
    bool IsNull(const ValueType* p) const
    {
        return p == (const ValueType*)&Root;
    }
private:
    ListNode<B> Root;
};

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template<class T, int SID>
struct AllocatorLH {
    static void Destruct(T* pobj) { pobj->~T(); }
    static void CopyArrayForward(T* dst, const T* src, UPInt count)
    {
        memmove(dst, src, count * sizeof(T));
    }
};

template<class T, int SID>
struct AllocatorDH {
};

template<class T, class A, class P>
struct ArrayDataBase {
    T* Data;
    UPInt Size;
    P Policy;
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);
};

template<class T, class A, class P>
struct ArrayData : public ArrayDataBase<T, A, P> {
    typedef ArrayDataBase<T, A, P> BaseType;
    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        (void)oldSize;
    }
};

template<class T, class A, class P>
struct ArrayDataDH : public ArrayDataBase<T, A, P> {
    typedef ArrayDataBase<T, A, P> BaseType;
    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(pHeap, newSize);
        (void)oldSize;
    }
    const void* pHeap;
};

template<class T, int SID, class P = ArrayDefaultPolicy>
class ArrayLH {
public:
    typedef AllocatorLH<T, SID> AllocatorType;
    ArrayData<T, AllocatorLH<T, SID>, P> Data;

    UPInt GetSize() const { return Data.Size; }
    T& operator[](UPInt index) { return Data.Data[index]; }
    const T& operator[](UPInt index) const { return Data.Data[index]; }
    void Clear() { Data.Resize(0); }
    void RemoveAt(UPInt index)
    {
        if (Data.Size == 1)
        {
            Clear();
        }
        else
        {
            AllocatorType::Destruct(Data.Data + index);
            AllocatorType::CopyArrayForward(
                Data.Data + index,
                Data.Data + index + 1,
                Data.Size - 1 - index);
            --Data.Size;
        }
    }
};

template<class T, int SID, class P = ArrayDefaultPolicy>
class ArrayDH {
public:
    ArrayDataDH<T, AllocatorDH<T, SID>, P> Data;
    UPInt GetSize() const { return Data.Size; }
    void Resize(UPInt newSize) { Data.Resize(newSize); }
};

class Timer {
public:
    static UInt64 GetProfileTicks();
};

namespace Alg {
template <typename T> inline const T Min(const T a, const T b)
{ return (a < b) ? a : b; }
}

namespace Render {

template<typename T> class Matrix3x4;

template <typename T>
class Matrix2x4Data
{
public:
    static const unsigned Rows = 2;
    T   M[Rows][4];
};

template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
 public:
    using Matrix2x4Data<T>::M;

    inline Matrix2x4();
    inline Matrix2x4(const Matrix2x4 &m);

    inline void        SetMatrix(const Matrix2x4 &m);
    void     SetIdentity();
    void     SetInverse(const Matrix2x4& m);
    Matrix2x4&  Prepend       (const Matrix2x4& m);
    inline Matrix2x4&      Invert();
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
Matrix2x4<T>&  Matrix2x4<T>::Prepend(const Matrix2x4<T>& m)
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

template<typename T> class Matrix3x4Data
{
public:
    static const unsigned Rows = 3;
    __declspec(align(16)) T M[Rows][4];
};

template<typename T> class Matrix3x4 : public Matrix3x4Data<T>
{
public:
    using Matrix3x4Data<T>::M;
    typedef Matrix3x4 Matrix3F;

    Matrix3x4()                              { SetIdentity(); }
    inline Matrix3x4(
        T v1, T v2, T v3, T v4,
        T v5, T v6, T v7, T v8,
        T v9, T v10, T v11, T v12
        )
    {
        M[0][0] = v1;
        M[0][1] = v2;
        M[0][2] = v3;
        M[0][3] = v4;

        M[1][0] = v5;
        M[1][1] = v6;
        M[1][2] = v7;
        M[1][3] = v8;

        M[2][0] = v9;
        M[2][1] = v10;
        M[2][2] = v11;
        M[2][3] = v12;
    }
    Matrix3x4(const Matrix3x4 &mat)          { *this = mat;  }

    void Set(const T *pVals, int count) { memcpy(M, pVals, count*sizeof(T));   }
    void Set(const Matrix3x4 &mat)      { Set(&mat.M[0][0], 12); }
    void SetIdentity();
    void Clear()                        {  memset(M, 0, sizeof(M)); }

    void MultiplyMatrix(const Matrix3F& m1, const Matrix3F& m2);
    void MultiplyMatrix(const Matrix2x4<T>& m1, const Matrix3F& m2);

    void Prepend(const Matrix3x4 &matrixA)
    {
        Matrix3x4 matrixThis = *this;
        MultiplyMatrix(matrixThis, matrixA);
    }
    void Append(const Matrix3x4 &matrixA)
    {
        Matrix3x4 matrixThis = *this;
        MultiplyMatrix(matrixA, matrixThis);
    }
    void Append(const Matrix2x4<T> &matrixA)
    {
        Matrix3x4 matrixThis = *this;
        MultiplyMatrix(matrixA, matrixThis);
    }
    inline const Matrix3x4&            operator =  (const Matrix3x4 &m)
    {
        Set(m);
        return *this;
    }
    inline Matrix3x4<T> GetInverse() const;
    T&   Tx() { return M[0][3]; }
    T&   Ty() { return M[1][3]; }
    T&   Tz() { return M[2][3]; }
    T    Tx() const { return M[0][3]; }
    T    Ty() const { return M[1][3]; }
    T    Tz() const { return M[2][3]; }
    void  Invert()                          { *this = GetInverse(); }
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
    inline Matrix3x4<T> Matrix3x4<T>::GetInverse() const
    {
        T m00 = M[0][0], m01 = M[0][1], m02 = M[0][2], m03 = M[0][3];
        T m10 = M[1][0], m11 = M[1][1], m12 = M[1][2], m13 = M[1][3];
        T m20 = M[2][0], m21 = M[2][1], m22 = M[2][2], m23 = M[2][3];
        T m30 = 0, m31 = 0, m32 = 0, m33 = 1;

        T v0 = m20 * m31 - m21 * m30;
        T v1 = m20 * m32 - m22 * m30;
        T v2 = m20 * m33 - m23 * m30;
        T v3 = m21 * m32 - m22 * m31;
        T v4 = m21 * m33 - m23 * m31;
        T v5 = m22 * m33 - m23 * m32;

        T t00 = + (v5 * m11 - v4 * m12 + v3 * m13);
        T t10 = - (v5 * m10 - v2 * m12 + v1 * m13);
        T t20 = + (v4 * m10 - v2 * m11 + v0 * m13);
        T t30 = - (v3 * m10 - v1 * m11 + v0 * m12);

        T det = (t00 * m00 + t10 * m01 + t20 * m02 + t30 * m03);
        if (det == 0)
        {
            // Not invertible - this happens sometimes (ie. sample6.Swf)
            // Arbitrary fallback, set to identity and negate translation
            Matrix3x4<T> tmp;   // identity
            tmp.Tx() = -Tx();
            tmp.Ty() = -Ty();
            tmp.Tz() = -Tz();
            return tmp;
        }
        T invDet = 1 / det;

        T d00 = t00 * invDet;
        T d10 = t10 * invDet;
        T d20 = t20 * invDet;
//        T d30 = t30 * invDet;

        T d01 = - (v5 * m01 - v4 * m02 + v3 * m03) * invDet;
        T d11 = + (v5 * m00 - v2 * m02 + v1 * m03) * invDet;
        T d21 = - (v4 * m00 - v2 * m01 + v0 * m03) * invDet;
//        T d31 = + (v3 * m00 - v1 * m01 + v0 * m02) * invDet;

        v0 = m10 * m31 - m11 * m30;
        v1 = m10 * m32 - m12 * m30;
        v2 = m10 * m33 - m13 * m30;
        v3 = m11 * m32 - m12 * m31;
        v4 = m11 * m33 - m13 * m31;
        v5 = m12 * m33 - m13 * m32;

        T d02 = + (v5 * m01 - v4 * m02 + v3 * m03) * invDet;
        T d12 = - (v5 * m00 - v2 * m02 + v1 * m03) * invDet;
        T d22 = + (v4 * m00 - v2 * m01 + v0 * m03) * invDet;
//        T d32 = - (v3 * m00 - v1 * m01 + v0 * m02) * invDet;

        v0 = m21 * m10 - m20 * m11;
        v1 = m22 * m10 - m20 * m12;
        v2 = m23 * m10 - m20 * m13;
        v3 = m22 * m11 - m21 * m12;
        v4 = m23 * m11 - m21 * m13;
        v5 = m23 * m12 - m22 * m13;

        T d03 = - (v5 * m01 - v4 * m02 + v3 * m03) * invDet;
        T d13 = + (v5 * m00 - v2 * m02 + v1 * m03) * invDet;
        T d23 = - (v4 * m00 - v2 * m01 + v0 * m03) * invDet;
//        T d33 = + (v3 * m00 - v1 * m01 + v0 * m02) * invDet;

        return Matrix3x4<T>(
            d00, d01, d02, d03,
            d10, d11, d12, d13,
            d20, d21, d22, d23
            );
    }

    //////////////////////////////////////////////////////////////////////////
    // ** End Inline Implementation
    //////////////////////////////////////////////////////////////////////////


typedef Matrix3x4<float> Matrix3F;

namespace ContextImpl {

class EntryData
{
public:
    virtual ~EntryData() {}
protected:
    char   Pad0[2];
    UInt16 Flags;
    char   Pad1[4];
};

class NodeData : public EntryData
{
    Matrix3F M34;
public:
    bool Is3D() const { return (Flags & 0x200) != 0; }
    const Matrix2F& M2D() const { return *(Matrix2F*)(void*)&M34; }
    const Matrix3F& M3D() const { return M34; }
};

class EntryChange
{
public:
    void*    pNode;
    unsigned ChangeBits;
};

class SnapshotPage
{
public:
    char       Pad[0x28];
    EntryData* pData[1];
};

class Entry
{
protected:
    EntryChange* pChange;
    UPInt        RefCount;
    void*        pNative;
    void*        pRenderer;
    Entry*       pParent;
    void*        PNodePrev;
    void*        PNodeNext;
public:
    EntryChange* GetChange() const { return pChange; }
    Entry*       GetParent() const { return pParent; }
    inline const EntryData* GetReadOnlyDataBase() const;
};

class EntryPage
{
public:
    char          Pad0[0x20];
    SnapshotPage* pSnapshotPage;
    char          Pad1[0x10];
    Entry         Entries[1];
};

class EntryRef
{
    EntryPage* pPage;
    unsigned   Index;
public:
    inline EntryRef(const Entry* pentry)
    {
        pPage = (EntryPage*)( ((UPInt)pentry) & ~(UPInt)(4096-1) );
        Index = unsigned(pentry - &pPage->Entries[0]);
    }
    EntryData* GetData() const
    {
        return pPage->pSnapshotPage->pData[Index];
    }
};

const EntryData* Entry::GetReadOnlyDataBase() const
{
    return EntryRef(this).GetData();
}

class Context
{
public:
    bool Scaleform_Render_ContextImpl_Context_HasChanges() const;
    bool HasChanges() const { return Scaleform_Render_ContextImpl_Context_HasChanges(); }
    bool Capture();
private:
    char Pad[0x110];
};

}

class TreeNode : public ContextImpl::Entry
{
public:
    typedef ContextImpl::NodeData NodeData;

    bool HasChanges(unsigned cb) const
    {
        if (GetChange())
            return (GetChange()->ChangeBits & cb) != 0;
        return false;
    }
    TreeNode* GetParent() const { return static_cast<TreeNode*>(ContextImpl::Entry::GetParent()); }
    const NodeData* GetReadOnlyData() const { return (const NodeData*)Entry::GetReadOnlyDataBase(); }
    const Matrix2F&   M2D() const { return GetReadOnlyData()->M2D(); }
    const Matrix3F&   M3D() const { return GetReadOnlyData()->M3D(); }
    bool Is3D() const { return GetReadOnlyData()->Is3D(); }
    void SetMatrix(const Matrix2F& m);
    void SetMatrix3D(const Matrix3F& m);
};

class TreeRoot : public TreeNode {};

}

namespace GFx {

using Render::Matrix2F;
using Render::Matrix3F;
using Render::TreeNode;
using Render::TreeRoot;

template<int mask> inline void G_SetFlag(UInt32& flags, bool b)
{
    if (b) flags |= mask; else flags &= ~mask;
}
template<int mask> inline bool G_IsFlagSet(UInt32 flags)
{
    return (flags & mask) != 0;
}

class Log : public RefCountVImpl {
public:
    static Log* Scaleform_Log_GetGlobalLog();
    static Log* GetGlobalLog() { return Scaleform_Log_GetGlobalLog(); }
};

class State : public RefCountVImpl {
public:
    enum StateType { State_None };
    StateType SType;
};

class UserEventHandler : public State {};
class FSCommandHandler : public State {};
class ExternalInterface : public State {};
class ActionControl : public State {
public:
    enum ActionControlFlags
    {
        Action_Verbose              = 0x01,
        Action_ErrorSuppress        = 0x02,
        Action_LogRootFilenames     = 0x04,
        Action_LogChildFilenames    = 0x08,
        Action_LongFilenames        = 0x10
    };
    unsigned ActionFlags;
    unsigned GetActionFlags() const { return ActionFlags; }
};
class LogState : public State {
public:
    void*    pLogBaseVt;
    Ptr<Log> pLog;
    Log*     GetLog() const { return pLog ? pLog.GetPtr() : Log::GetGlobalLog(); }
};
class FontLib : public State {};
class FontMap : public State {};
class FontProvider : public State {};
class Translator : public State {};

class StateBag {
public:
    virtual ~StateBag();
    virtual void s01();
    virtual void s02();
    virtual void s03();
    virtual void GetStatesAddRef(State** pstates, const State::StateType* pstateTypes, unsigned count) const;
};

class StateBagImpl {
public:
    void*    pVt;
    int      RefCount;
    StateBag Bag;
    void GetStatesAddRef(State** pstates, const State::StateType* pstateTypes, unsigned count) const
    { Bag.GetStatesAddRef(pstates, pstateTypes, count); }
};

class FontManagerStates {
public:
    UInt8 CheckStateChange(FontLib* pfl, FontMap* pfm, FontProvider* pfp, Translator* ptr);
};

class FontManager {
public:
    virtual ~FontManager();
    virtual void f01();
    virtual void f02();
    virtual void CleanCache();
};

class MovieBindProcess {
public:
    char     Pad[0xf4];
    UInt32   BytesLoaded;
};

class MovieDefImpl {
public:
    virtual ~MovieDefImpl();
    virtual void f01();
    virtual void f02();
    virtual void f03();
    virtual void f04();
    virtual unsigned GetLoadingFrame() const;
    virtual void f06();
    virtual void f07();
    virtual void f08();
    virtual float GetFrameRate() const;
    char              Pad[0x30];
    MovieBindProcess* pBindData;
    UInt32 GetBytesLoaded() const { return pBindData->BytesLoaded; }
    void AddRef();
    void Release();
};

class MovieDefRootNode : public ListNode<MovieDefRootNode>
{
public:
    virtual ~MovieDefRootNode();
    unsigned         SpriteRefCount;
    MovieDefImpl*    pDefImpl;
    unsigned         LoadingFrame;
    UInt32           BytesLoaded;
    bool             ImportFlag;
    Ptr<FontManager> pFontManager;
};

class DisplayObjectBase
{
public:
    struct IndirectTransformDataType
    {
        Matrix3F OrigTransformMatrix;
        bool     IsOrig3D;
    };
    TreeNode* GetRenderNode() const;
    const IndirectTransformDataType* GetIndirectTransformData() const { return pIndXFormData; }
private:
    char                       Pad[0x60];
    IndirectTransformDataType* pIndXFormData;
};

class InteractiveObject : public RefCountNTSImpl
{
public:
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void v074();
    virtual void OnEventUnload();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void SetStateChangeFlags(UInt8 flags);
    virtual void v080();
    virtual void v081();
    virtual void v082();
    virtual void v083();
    virtual void v084();
    virtual void v085();
    virtual void v086();
    virtual void v087();
    virtual void v088();
    virtual void v089();
    virtual void v090();
    virtual void v091();
    virtual void v092();
    virtual void v093();
    virtual void v094();
    virtual void v095();
    virtual void v096();
    virtual void v097();
    virtual void v098();
    virtual void v099();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual unsigned GetLoadingFrame() const;
    virtual void ExecuteFrame0Events();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual bool RemoveDisplayObject(DisplayObjectBase* ch);

    char               Pad[0x28];
    InteractiveObject* pParent;
    char               Pad2[0x60];
    InteractiveObject* pNextUnloaded;
    InteractiveObject* GetParent() const { return pParent; }
};

class DisplayObjContainer : public InteractiveObject {};

class ASIntervalTimerIntf : public RefCountVImpl {
public:
    virtual void i01();
    virtual void Invoke(class MovieImpl* proot, float frameTime);
    virtual bool IsActive() const;
    virtual void Clear();
    virtual void i05();
    virtual UInt64 GetNextInvokeTime() const;
};

class ASMovieRootBase
{
public:
    virtual ~ASMovieRootBase() {}
    virtual void Pad1() = 0;
    virtual void AdvanceFrame(bool nextFrame) = 0;
    virtual void Pad3() = 0;
    virtual void Pad4() = 0;
    virtual void Pad5() = 0;
    virtual void Pad6() = 0;
    virtual void DoActions() = 0;
    virtual void Pad8() = 0;
    virtual void Pad9() = 0;
    virtual void Pad10() = 0;
    virtual void SuspendGC(bool) = 0;
};

class DrawingContextBase { public: virtual ~DrawingContextBase(); int RefCount; };
class DrawingContext : public DrawingContextBase, public ListNode<DrawingContext>
{
public:
    char     Pad[0xcc - 0x20];
    UInt8    States;
    enum { State_Dirty = 0x80 };
    bool    IsDirty() const { return (States & State_Dirty) != 0; }
    void UpdateRenderNode();
};

struct FocusGroupDescr
{
    void*                              FocusRectNode;
    ArrayDH<Ptr<InteractiveObject>, 327> TabableArray;
    void*                              LastFocused;
    void*                              ModalClip;
    UInt32                             LastFocusKeyCode;
    char                               Pad[0x50 - 0x3c];
    bool                               FocusRectShown;
    enum
    {
        TabableArray_Initialized        = 0x1,
        TabableArray_WithFocusEnabled   = 0x2
    };
    UInt8                              TabableArrayStatus;
    char                               Pad2[0xe];
    void ResetTabableArray()
    {
        if (TabableArrayStatus & TabableArray_Initialized)
        {
            TabableArray.Resize(0);
            TabableArrayStatus = 0;
        }
    }
};

class MovieImpl
{
public:
    enum FlagsType
    {
        Flag_CachedLogFlag          = 0x00000002,
        Flag_VerboseAction          = 0x00000004,
        Flag_LogRootFilenames       = 0x00000008,
        Flag_LogChildFilenames      = 0x00000010,
        Flag_LogLongFilenames       = 0x00000020,
        Flag_SuppressActionErrors   = 0x00000040,
        Flag_NeedMouseUpdate        = 0x00000080,
        Flag_LevelClipsChanged      = 0x00000100,
        Flag_AdvanceCalled          = 0x00000200,
        Flag_HasChanges             = 0x00000400,
        Flag_Paused                 = 0x00100000
    };
    enum Flags2Type
    {
        Flag2_RegisteredFontsChanged = 0x00000002
    };

    struct LevelInfo {
        int Level;
        Ptr<DisplayObjContainer> pSprite;
    };

    struct IndirectTransPair
    {
        Ptr<TreeNode>               TransformParent;
        Ptr<DisplayObjectBase>      Obj;
        void*                       OriginalParent;
        mutable int                 OrigParentDepth;
    };

    virtual ~MovieImpl();
    virtual float Advance(float deltaT, unsigned frameCatchUpCount, bool capture);
    virtual void Capture(bool onChangeOnly = true);

    void ProcessMovieDefToKillList();
    void ProcessInput();
    void ProcessLoadQueue();
    void ProcessUnloadQueue()
    {
        if (pUnloadListHead)
        {
            InteractiveObject* pnextCh = 0;
            for (InteractiveObject* pcurCh = pUnloadListHead; pcurCh; pcurCh = pnextCh)
            {
                pnextCh = pcurCh->pNextUnloaded;
                pcurCh->pNextUnloaded = 0;
                pcurCh->OnEventUnload();

                InteractiveObject* pparent = pcurCh->GetParent();
                if (pparent)
                    pparent->RemoveDisplayObject((DisplayObjectBase*)pcurCh);

                pcurCh->Release();
            }
            pUnloadListHead = 0;
        }
    }
    void AdvanceFrame(bool nextFrame, float framePos);
    bool AreRegisteredFontsChanged() const { return G_IsFlagSet<Flag2_RegisteredFontsChanged>(Flags2); }
    void UpdateAllRenderNodes()
    {
        UpdateAllDrawingContexts();
        if (FocusRectChanged)
            UpdateFocusRectRenderNodes();
    }
    void UpdateAllDrawingContexts()
    {
        DrawingContext* curDC = DrawingContextList.GetFirst();
        for (; !DrawingContextList.IsNull(curDC); curDC = curDC->pNext)
        {
            if (curDC->IsDirty())
            {
                curDC->UpdateRenderNode();
            }
        }
    }
    void ResetTabableArrays()
    {
        for (unsigned i = 0; i < FocusGroupsCnt; ++i)
        {
            FocusGroups[i].ResetTabableArray();
        }
    }
protected:
    void UpdateFocusRectRenderNodes();
public:

    char                            Pad08[0x10];
    ASMovieRootBase*                pASMovieRoot;
    char                            Pad20[0x28];
    Ptr<MovieDefImpl>               pMainMovieDef;
    InteractiveObject*              pMainMovie;
    ArrayLH<LevelInfo, 327>         MovieLevels;
    List<MovieDefRootNode>          RootMovieDefNodes;
    StateBagImpl*                   pStateBag;
    Ptr<TreeRoot>                   pRenderRoot;
    char                            Pad90[0x220 - 0x90];
    Ptr<Log>                        pCachedLog;
    Ptr<UserEventHandler>           pUserEventHandler;
    Ptr<FSCommandHandler>           pFSCommandHandler;
    Ptr<ExternalInterface>          pExtIntfHandler;
    FontManagerStates*              pFontManagerStates;
    char                            Pad248[0x8];
    UInt64                          TimeElapsed;
    float                           TimeRemainder;
    float                           FrameTime;
    unsigned                        ForceFrameCatchUp;
    char                            Pad264[0x2928 - 0x264];
    ArrayLH<Ptr<ASIntervalTimerIntf>, 327> IntervalTimers;
    char                            Pad2940[0x10];
    FocusGroupDescr                 FocusGroups[16];
    unsigned                        FocusGroupsCnt;
    char                            FocusGroupIndexes[16];
    bool                            FocusRectChanged;
    char                            Pad2f65[0x2f78 - 0x2f65];
    InteractiveObject*              pUnloadListHead;
    UInt32                          Flags;
    UInt32                          Flags2;
    char                            Pad2f88[0x2fb0 - 0x2f88];
    List<DrawingContext>            DrawingContextList;
    void*                           MovieDefKillListData;
    UPInt                           MovieDefKillListSize;
    char                            Pad2fd0[0x2fe0 - 0x2fd0];
    Render::ContextImpl::Context    RenderContext;
    char                            PreviouslyCaptured;
    char                            Pad30f1[0x3128 - 0x30f1];
    IndirectTransPair*              IndirectTransformPairsData;
    UPInt                           IndirectTransformPairsSize;
};


void MovieImpl::Capture(bool onChangeOnly)
{
    if (!onChangeOnly || RenderContext.HasChanges() || MovieDefKillListSize != 0)
    {
        if (IndirectTransformPairsSize)
        {
            for (UPInt i = 0, n = IndirectTransformPairsSize; i < n; ++i)
            {
                const IndirectTransPair& p = IndirectTransformPairsData[i];

                TreeNode* node = p.Obj->GetRenderNode();

                const unsigned CHBITS = 0x80040181u;

                bool changed = node->HasChanges(CHBITS);
                if (!changed)
                {
                    TreeNode* cur;
                    int depth = 0;
                    for (cur = p.TransformParent; cur && cur != pRenderRoot; cur = cur->GetParent(), ++depth)
                    {
                        if (cur->HasChanges(CHBITS))
                        {
                            changed = true;
                            break;
                        }
                    }
                    if (depth != p.OrigParentDepth)
                    {
                        changed = true;
                        p.OrigParentDepth = depth;
                    }
                    else if (!changed)
                    {
                        for (cur = node->GetParent() ; cur && cur != pRenderRoot; cur = cur->GetParent())
                        {
                            if (cur->HasChanges(CHBITS))
                            {
                                changed = true;
                                break;
                            }
                        }
                    }
                }

                if (changed)
                {
                    const DisplayObjectBase::IndirectTransformDataType* ixf =
                        p.Obj->GetIndirectTransformData();
                    Matrix3F revm(ixf->OrigTransformMatrix);
                    bool _3d = ixf->IsOrig3D;
                    for (TreeNode* cur = p.TransformParent; cur && cur != pRenderRoot; cur = cur->GetParent())
                    {
                        if (cur->Is3D())
                        {
                            revm.Append(cur->M3D());
                            _3d = true;
                        }
                        else
                            revm.Append(cur->M2D());
                    }

                    Matrix3F wm;
                    for (TreeNode* cur = node->GetParent() ; cur && cur != pRenderRoot; cur = cur->GetParent())
                    {
                        if (cur->Is3D())
                        {
                            wm.Append(cur->M3D());
                            _3d = true;
                        }
                        else
                            wm.Append(cur->M2D());
                    }
                    if (_3d)
                    {
                        wm.Invert();
                        wm.Prepend(revm);
                        node->SetMatrix3D(wm);
                    }
                    else
                    {
                        Matrix2F& revm2 = *(Matrix2F*)(void*)&revm;
                        Matrix2F& wm2 = *(Matrix2F*)(void*)&wm;
                        wm2.Invert();
                        wm2.Prepend(revm2);
                        node->SetMatrix(wm2);
                    }
                }
            }
        }

        G_SetFlag<Flag_HasChanges>(Flags,
            (G_IsFlagSet<Flag_HasChanges>(Flags) || RenderContext.HasChanges()));

        pASMovieRoot->SuspendGC(true);
        RenderContext.Capture();
        pASMovieRoot->SuspendGC(false);

        PreviouslyCaptured = 1;
    }
    else if (PreviouslyCaptured > 0)
    {
        pASMovieRoot->SuspendGC(true);
        RenderContext.Capture();
        pASMovieRoot->SuspendGC(false);

        --PreviouslyCaptured;
    }
}

}}
}   // namespace ns_Scaleform_GFx_MovieImpl_Capture

// @f4 0x1421001b0  Scaleform/gfx/GFx_PlayerImpl.cpp:4869
namespace ns_Scaleform_GFx_MovieImpl_GetASTimerMs {
extern const char str_timer[];
extern const unsigned char Scaleform_String_InitStruct_vftable[];

struct MemoryHeap
{
    virtual void h0() {}
    virtual void h1() {}
    virtual void h2() {}
    virtual void h3() {}
    virtual void h4() {}
    virtual void h5() {}
    virtual void h6() {}
    virtual void h7() {}
    virtual void h8() {}
    virtual void h9() {}
    virtual void h10() {}
    virtual void h11() {}
    virtual void free(void* data) {}
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

extern "C" void Scaleform_RefCountImpl_Release(void*);
extern "C" unsigned __int64 Scaleform_Timer_GetTicks();
extern "C" void Scaleform_String_ctor_SF_String_2(void*);
extern "C" void Scaleform_LongFormatter_ctor_uint64(void*, unsigned __int64);
extern "C" void Scaleform_Formatter_dtor(void*);
extern "C" void Scaleform_LongFormatter_Convert(void*);
extern "C" __int64 strtoui64(__int64, int, int);

struct ScaleStringData
{
    char pad00[8];
    long refCount;
    char chars;
};

struct ScaleString
{
    ScaleStringData* data;
};

struct State;

struct StateVtbl
{
    char pad00[8];
    void (*setTimerText)(State*, const char*, ScaleString*);
    void (*setTimerValue)(State*, const char*, char*);
};

struct State
{
    StateVtbl* vptr;
    char pad08[0x10];
    int mode;
};

struct StateBagVtbl
{
    char pad00[0x18];
    State* (*getStateAddRef)(void*, unsigned int);
};

struct StateBag
{
    StateBagVtbl* vptr;

    State* getStateAddRef(unsigned int index)
    {
        return vptr->getStateAddRef(this, index);
    }
};

struct MovieImpl
{
    char pad00[0x10];
    StateBag stateBag;
    char pad18[0x2900];
    unsigned __int64 startTickMs;
};

struct FormatterVtbl
{
    char pad00[0x60];
    void (*freeHeap)(void*);
};

struct LongFormatter
{
    void* vptr;
    char pad08[0x10];
    void* initVtable;
    char pad20[8];
    char* valueStr;
    char pad30[0x28];
};

struct StatePtr
{
    State* p;
};

unsigned __int64 Scaleform_GFx_MovieImpl_GetASTimerMs(MovieImpl* movie) // src: PC_PDB_2019 0x1421001b0
{
    StatePtr state = { movie->stateBag.getStateAddRef(34) };
    if ( state.p != 0 )
    {
        Scaleform_RefCountImpl_Release(state.p);
        if ( state.p->mode == 0 )
        {
            unsigned __int64 elapsed = Scaleform_Timer_GetTicks() / 1000 - movie->startTickMs;
            LongFormatter f;
            Scaleform_LongFormatter_ctor_uint64(&f, elapsed);
            Scaleform_LongFormatter_Convert(&f);
            state.p->vptr->setTimerValue(state.p, str_timer, f.valueStr);
            f.initVtable = (void*)Scaleform_String_InitStruct_vftable;
            Scaleform_Formatter_dtor(&f);
            return elapsed;
        }

        ScaleString tstr;
        Scaleform_String_ctor_SF_String_2(&tstr);
        state.p->vptr->setTimerText(state.p, str_timer, &tstr);
        unsigned __int64 result = (unsigned __int64)strtoui64(
            (__int64)((char*)((uintptr_t)tstr.data & ~(uintptr_t)3) + 0xc), 0, 10);
        ScaleStringData* data = (ScaleStringData*)((uintptr_t)tstr.data & ~(uintptr_t)3);
        unsigned __int64 savedResult = result;
        if ( _InterlockedDecrement(&data->refCount) == 0 )
        {
            Scaleform_Memory_pGlobalHeap->free(data);
            return savedResult;
        }
        return result;
    }
    return Scaleform_Timer_GetTicks() / 1000 - movie->startTickMs;
}
}   // namespace ns_Scaleform_GFx_MovieImpl_GetASTimerMs

// @f4 0x1421019e0  Scaleform/gfx/GFx_PlayerImpl.cpp:1332
namespace ns_Scaleform_GFx_MovieImpl_GetTopMostEntity {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_PlayerImpl.cpp, MovieImpl::GetTopMostEntity
// src: PC_PDB_2019 0x1421019e0

namespace Scaleform {

typedef size_t UPInt;

template<class C>
class Ptr {
public:
    C* pObject;
    C* GetPtr() const { return pObject; }
    C* operator->() const { return pObject; }
    operator C*() const { return pObject; }
};

namespace Render {

template<class T>
class Point {
public:
    T x, y;
    Point() { }
    Point(T x1, T y1) : x(x1), y(y1) { }
};
typedef Point<float> PointF;

template<class T>
class Rect {
public:
    T x1, y1, x2, y2;
    T Width() const { return x2 - x1; }
    T Height() const { return y2 - y1; }
};

template<class T>
class Matrix2x4 {
public:
    __declspec(align(16)) T M[2][4];
    Matrix2x4() { SetIdentity(); }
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
    void Scaleform_Render_Matrix2x4_float_TransformByInverse_AS3_All_2(Point<T>* result, const Point<T>& p) const;
    inline void TransformByInverse(Point<T>* result, const Point<T>& p) const { Scaleform_Render_Matrix2x4_float_TransformByInverse_AS3_All_2(result, p); }
    inline Point<T> TransformByInverse(const Point<T>& p) const
    {
        Point<T> pt;
        TransformByInverse(&pt, p);
        return pt;
    }
};
typedef Matrix2x4<float> Matrix2F;

template<class T>
class Matrix3x4 {
public:
    __declspec(align(16)) T M[3][4];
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
class Matrix4x4 {
public:
    __declspec(align(16)) T M[4][4];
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
    void SetNormalizedScreenCoords(float nsx, float nsy) { Sx = nsx; Sy = -nsy; }
    void SetView(const Matrix3F& mView) { MatView = mView; }
    void SetProjection(const Matrix4F& mProj) { MatProj = mProj; }
private:
    float Sx, Sy;
    float LastX, LastY;
    Matrix4F MatProj;
    Matrix3F MatView;
    Matrix3F MatWorld;
    Matrix4F MatInvProj;
};

}

namespace GFx {

class InteractiveObject;

class DisplayObjectBase {
public:
    struct TopMostDescr {
        InteractiveObject* pResult;
        Render::PointF LocalPt;
        const InteractiveObject* pIgnoreMC;
        const DisplayObjectBase* pHitArea;
        unsigned ControllerIdx;
        bool TestAll;
        TopMostDescr() : pIgnoreMC(0), pHitArea(0), ControllerIdx(0), TestAll(false) { }
    };
    enum TopMostResult {
        TopMost_Found = 1,
        TopMost_FoundNothing = 2,
        TopMost_Continue = 3
    };

    virtual ~DisplayObjectBase();
    virtual void d01(); virtual void d02(); virtual void d03(); virtual void d04();
    virtual void d05(); virtual void d06(); virtual void d07(); virtual void d08();
    virtual void d09(); virtual void d0a(); virtual void d0b(); virtual void d0c();
    virtual void d0d(); virtual void d0e(); virtual void d0f(); virtual void d10();
    virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14();
    virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18();
    virtual void d19(); virtual void d1a(); virtual void d1b(); virtual void d1c();
    virtual void d1d(); virtual void d1e(); virtual void d1f(); virtual void d20();
    virtual void d21(); virtual void d22(); virtual void d23(); virtual void d24();
    virtual void d25(); virtual void d26(); virtual void d27(); virtual void d28();
    virtual void d29(); virtual void d2a(); virtual void d2b(); virtual void d2c();
    virtual void d2d(); virtual void d2e(); virtual void d2f(); virtual void d30();
    virtual void d31(); virtual void d32(); virtual void d33(); virtual void d34();
    virtual void d35(); virtual void d36(); virtual void d37(); virtual void d38();
    virtual void d39(); virtual void d3a(); virtual void d3b(); virtual void d3c();
    virtual void d3d(); virtual void d3e(); virtual void d3f();
    virtual TopMostResult GetTopMostMouseEntity(const Render::PointF& pt, TopMostDescr* pdescr);

    char pad[0x30];
    DisplayObjectBase* pParent;

    DisplayObjectBase* GetParent() const { return pParent; }
    void Scaleform_GFx_DisplayObjectBase_GetWorldMatrix(Render::Matrix2F* pmat) const;
    void GetWorldMatrix(Render::Matrix2F* pmat) const { Scaleform_GFx_DisplayObjectBase_GetWorldMatrix(pmat); }
    Render::Matrix2F GetWorldMatrix() const { Render::Matrix2F m; GetWorldMatrix(&m); return m; }
};

class InteractiveObject : public DisplayObjectBase { };

struct MovieBase { virtual ~MovieBase(); };
class MovieImpl : public MovieBase {
public:
    struct LevelInfo {
        int Level;
        Ptr<InteractiveObject> pSprite;
    };
    template<class T>
    struct Arr {
        T* Data;
        UPInt Size;
        UPInt Capacity;
        UPInt GetSize() const { return Size; }
        T& operator[](UPInt i) { return Data[i]; }
    };

    virtual ~MovieImpl();
    virtual void m01(); virtual void m02(); virtual void m03(); virtual void m04();
    virtual void m05(); virtual void m06(); virtual void m07(); virtual void m08();
    virtual void m09(); virtual void m0a(); virtual void m0b(); virtual void m0c();
    virtual void m0d(); virtual void m0e(); virtual void m0f(); virtual void m10();
    virtual void m11(); virtual void m12(); virtual void m13(); virtual void m14();
    virtual void m15(); virtual void m16(); virtual void m17(); virtual void m18();
    virtual void m19(); virtual void m1a(); virtual void m1b(); virtual void m1c();
    virtual void m1d(); virtual void m1e(); virtual void m1f(); virtual void m20();
    virtual void m21(); virtual void m22(); virtual void m23(); virtual void m24();
    virtual void m25(); virtual void m26(); virtual void m27(); virtual void m28();
    virtual void m29(); virtual void m2a(); virtual void m2b(); virtual void m2c();
    virtual void m2d(); virtual void m2e(); virtual void m2f(); virtual void m30();
    virtual void m31(); virtual void m32(); virtual void m33(); virtual void m34();
    virtual void m35(); virtual void m36(); virtual void m37(); virtual void m38();
    virtual void m39(); virtual void m3a(); virtual void m3b();
    virtual void GetViewMatrix3D(Render::Matrix3F* pmat);
    virtual void m3d();
    virtual void GetProjectionMatrix3D(Render::Matrix4F* pmat);

    char pad0[0x50];
    Arr<LevelInfo> MovieLevels;
    char pad1[0x70];
    float ViewOffsetX, ViewOffsetY;
    char pad2[8];
    Render::Rect<float> VisibleFrameRect;
    char pad3[0x30];
    Render::ScreenToWorld ScreenToWorld;
    char pad4[0x2900 - 0x130 - sizeof(Render::ScreenToWorld)];
    Arr<Ptr<DisplayObjectBase> > TopmostLevelCharacters;

    void SetNormalizedScreenCoords(const Render::PointF& mousePos)
    {
        float nsx = 2.f * ((mousePos.x - ViewOffsetX * 20.0f) / VisibleFrameRect.Width()) - 1.0f;
        float nsy = 2.f * ((mousePos.y - ViewOffsetY * 20.0f) / VisibleFrameRect.Height()) - 1.0f;
        ScreenToWorld.SetNormalizedScreenCoords(nsx, nsy);
    }

    InteractiveObject* GetTopMostEntity(const Render::PointF& mousePos, unsigned controllerIdx,
                                        bool testAll, const InteractiveObject* ignoreMC);
};

static_assert(offsetof(MovieImpl, TopmostLevelCharacters) == 0x2900, "mouse hit-test list offset");
InteractiveObject* MovieImpl::GetTopMostEntity(const Render::PointF& mousePos, unsigned controllerIdx,
                                               bool testAll, const InteractiveObject* ignoreMC)
{
    SetNormalizedScreenCoords(mousePos);
    Render::Matrix4F proj;
    GetProjectionMatrix3D(&proj);
    ScreenToWorld.SetProjection(proj);
    Render::Matrix3F view;
    GetViewMatrix3D(&view);
    ScreenToWorld.SetView(view);

    InteractiveObject* ptopMouseCharacter = 0;
    for (int i = (int)TopmostLevelCharacters.GetSize() - 1; i >= 0; --i)
    {
        DisplayObjectBase* pch = TopmostLevelCharacters[i];
        if (!pch->GetParent())
            continue;

        Render::Matrix2F matrix(pch->GetParent()->GetWorldMatrix());
        Render::PointF pp = matrix.TransformByInverse(mousePos);

        DisplayObjectBase::TopMostDescr descr;
        descr.pIgnoreMC = ignoreMC;
        descr.TestAll = testAll;
        descr.ControllerIdx = controllerIdx;
        if (pch->GetTopMostMouseEntity(pp, &descr) == DisplayObjectBase::TopMost_Found)
        {
            ptopMouseCharacter = descr.pResult;
            break;
        }
    }
    if (!ptopMouseCharacter)
    {
        for (int movieIndex = (int)MovieLevels.GetSize(); movieIndex > 0; movieIndex--)
        {
            InteractiveObject* pmovie = MovieLevels[movieIndex - 1].pSprite;
            DisplayObjectBase::TopMostDescr descr;
            descr.pIgnoreMC = ignoreMC;
            descr.TestAll = testAll;
            descr.ControllerIdx = controllerIdx;
            if (pmovie->GetTopMostMouseEntity(mousePos, &descr) == DisplayObjectBase::TopMost_Found)
            {
                ptopMouseCharacter = descr.pResult;
                break;
            }
        }
    }
    return ptopMouseCharacter;
}

}}
}   // namespace ns_Scaleform_GFx_MovieImpl_GetTopMostEntity

// @f4 0x1421029d0  Scaleform/gfx/GFx_PlayerImpl.cpp:3266
namespace ns_Scaleform_GFx_MovieImpl_HitTest {
extern const __m128 xmm_0000000000000000000000003f800000, xmm_00000000000000003f80000000000000;
extern void Scaleform_GFx_DisplayObjectBase_TransformPointToLocal(const void *, void *, const void *, bool,
                          const void *);
namespace Scaleform {
namespace Render {
template <class T> class Point {
public:
  T x, y;
  Point() {}
  Point(float x, float y) : x(x), y(y) {}
};
template <class T> class Rect {
public:
  float x1, y1, x2, y2;
  bool contains(const Point<T> &p) const {
    return x2 >= p.x && p.x >= x1 && y2 >= p.y && p.y >= y1;
  }
};
template <class T> class Matrix2x4 {
public:
  void TransformByInverse(Point<T> *, const Point<T> &) const;
  __m128 rows[2];
  Matrix2x4() {
    rows[0] = xmm_0000000000000000000000003f800000;
    rows[1] = xmm_00000000000000003f80000000000000;
  }
};
} // namespace Render
namespace GFx {
typedef Render::Point<float> Point;
typedef Render::Rect<float> Rect;
typedef Render::Matrix2x4<float> Matrix;
class Movie {
public:
  enum HitTestType { Bounds, Shape, Button, ShapeNoInvisible };
};
struct InteractiveObject;
struct TopMostDescr {
  InteractiveObject *pResult;
  Point LocalPt;
  InteractiveObject *pIgnoreMC;
  void *pHitArea;
  unsigned ControllerIdx;
  bool TestAll;
  TopMostDescr(unsigned idx) : pIgnoreMC(0), pHitArea(0), TestAll(false) {
    ControllerIdx = idx;
  }
};
struct AvmInteractive {
  struct Methods {
    void *previous[12];
    bool (*actsAsButton)(AvmInteractive *);
  } *methods;
};
struct AvmObject {
  struct Methods {
    void *previous;
    AvmInteractive *(*asInteractiveObject)(AvmObject *);
  } *methods;
};
struct InteractiveObject {
  struct Methods {
    void *base[14];
    bool (*has3D)(InteractiveObject *);
    void *beforeBounds[46];
    Rect *(*bounds)(InteractiveObject *, Rect *, const Matrix &);
    void *rectBounds;
    bool (*pointTestLocal)(InteractiveObject *, const Point &, unsigned char);
    int (*getTopMost)(InteractiveObject *, const Point &, TopMostDescr &);
  } *methods;
  char baseState[48];
  InteractiveObject *pParent;
  char displayState[45];
  unsigned char AvmObjOffset;
  AvmObject *getAvm() {
    return reinterpret_cast<AvmObject *>(reinterpret_cast<unsigned *>(this) +
                                         AvmObjOffset);
  }
};
class MovieImpl : public Movie {
  char movieState[16];
  struct MovieRoot {
    char baseState[32];
    unsigned char AVMVersion;
  } *pASMovieRoot;
  char rootState[56];
  struct LevelInfo {
    int level;
    InteractiveObject *movie;
  };
  struct {
    LevelInfo *Data;
    size_t Size, Capacity;
  } MovieLevels;
  char viewState[112];
  float ViewOffsetX, ViewOffsetY;
  char viewModes[8];
  Rect VisibleFrameRect, SafeRect;
  Matrix ViewportMatrix;
  struct {
    float Sx, Sy;
    void Set(float a, float b) {
      Sx = a;
      Sy = -b;
    }
  } ScreenToWorld;

public:
  virtual bool HitTest(float, float, Movie::HitTestType, unsigned);
};
// src: PC_PDB_2019 0x1421029d0
bool MovieImpl::HitTest(float x, float y, HitTestType testCond,
                        unsigned controllerIdx) {
  Point ptMv(x, y), pt;
  ViewportMatrix.TransformByInverse(&pt, ptMv);
  ScreenToWorld.Set((pt.x - ViewOffsetX * 20.0f) /
                            (VisibleFrameRect.x2 - VisibleFrameRect.x1) * 2.0f -
                        1.0f,
                    (pt.y - ViewOffsetY * 20.0f) /
                            (VisibleFrameRect.y2 - VisibleFrameRect.y1) * 2.0f -
                        1.0f);
  for (unsigned i = static_cast<unsigned>(MovieLevels.Size); i;) {
    InteractiveObject *movie = MovieLevels.Data[--i].movie;
    Rect movieLocalBounds;
    movie->methods->bounds(movie, &movieLocalBounds, Matrix());
    Scaleform_GFx_DisplayObjectBase_TransformPointToLocal(movie, &ptMv, &pt, false, 0);
    if (!movieLocalBounds.contains(ptMv) && !movie->methods->has3D(movie))
      continue;
    switch (testCond) {
    case Bounds:
      if (movie->methods->pointTestLocal(movie, ptMv, 0))
        return true;
      break;
    case Shape:
      if (movie->methods->pointTestLocal(movie, ptMv, 1))
        return true;
      break;
    case ShapeNoInvisible:
      if (movie->methods->pointTestLocal(movie, ptMv, 3))
        return true;
      break;
    case Button: {
      TopMostDescr descr(controllerIdx);
      if (pASMovieRoot->AVMVersion == 1) {
        if (movie->methods->getTopMost(movie, ptMv, descr) == 1)
          return true;
      } else {
        descr.TestAll = true;
        if (movie->methods->getTopMost(movie, ptMv, descr) == 1)
          for (InteractiveObject *obj = descr.pResult; obj; obj = obj->pParent)
            if (obj->AvmObjOffset) {
              AvmObject *avm = obj->getAvm();
              AvmInteractive *interactive =
                  avm->methods->asInteractiveObject(avm);
              if (interactive->methods->actsAsButton(interactive))
                return true;
            }
      }
      break;
    }
    }
  }
  return false;
}
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_MovieImpl_HitTest

// @f4 0x142102c50  Scaleform/gfx/GFx_PlayerImpl.cpp:930
namespace ns_Scaleform_GFx_MovieImpl_DragState_InitCenterDelta {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_PlayerImpl.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142102c50
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef char                SInt8;
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned long       UInt32;
typedef unsigned __int64    UInt64;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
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
namespace Scaleform { namespace Render {
class Color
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
    T &Tx()     { return M[0][3]; }
    const T &Ty()   const   { return M[1][3]; }
    inline void        SetMatrix(const Matrix2x4 &m);
     void     SetIdentity();
     void     SetInverse(const Matrix2x4& m);
    inline Matrix2x4&      Invert();
     void		Transform(Point<T>* result, const Point<T>& p) const;
     void     TransformByInverse(Point<T>* result, const Point<T>& p) const;
    inline const Matrix2x4&            operator =  (const Matrix2x4 &m)
	{
		SetMatrix(m);
		return *this;
	}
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
namespace Scaleform {
class Log : public RefCountBase<Log, Stat_Default_Mem>
{
};
}
namespace Scaleform {
class AmpStats;
}
namespace Scaleform { namespace Render {
class Image;
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
}}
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
namespace Scaleform { namespace GFx {
class InteractiveObject;
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    public:
        static const unsigned Rows = 3;
        T   M[Rows][4];
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
    typedef Matrix3x4<float> Matrix3F;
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
}}
namespace Scaleform {
namespace GFx {
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class UserEventHandler : public State
{
};
class FSCommandHandler : public State
{
};
class StateBag : public FileTypeConstants
{
protected:
    virtual StateBag* GetStateBagImpl() const ;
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
    template <class C, class B> class ContextData_ImplMixin;
    template <class C> class DisplayHandle;
    template<class C> struct NonlocalCloneArg;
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
class ExternalInterface : public State
{
};
typedef Render::DisplayHandle<Render::TreeRoot> MovieDisplayHandle;
class Movie : public RefCountBase<Movie, StatMV_Other_Mem>, public StateBag
{
public:
    Ptr<ASMovieRootBase> pASMovieRoot;
    enum AlignType
    {
        Align_Center,
        Align_TopCenter,
        Align_BottomCenter,
        Align_CenterLeft,
        Align_CenterRight,
        Align_TopLeft,
        Align_TopRight,
        Align_BottomLeft,
        Align_BottomRight
    };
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
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, StatMV_MovieClip_Mem>,
                          public LogBase<DisplayObjectBase>
{
public:
    typedef Matrix2F                    Matrix;
protected:
    virtual Ptr<Render::TreeNode>   CreateRenderNode(Render::Context& context) const =0;
public:
    InteractiveObject*      GetParent() const                   { return pParent; }
    virtual const Matrix&   GetMatrix() const;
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
};
class DisplayObject : public DisplayObjectBase
{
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
};
}}
namespace Scaleform { namespace GFx {
class FontManagerStates : public RefCountBaseNTS<FontManagerStates, StatMV_Other_Mem>, public StateBag
{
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
namespace Scaleform { namespace Render {
class ScreenToWorld
{
private:
    float Sx, Sy;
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
    class DragState
    {
    public:
        InteractiveObject*  pCharacter;
        InteractiveObject*  pTopmostEntity;
        bool                LockCenter;
        PointF              BoundLT;
        PointF              BoundRB;
        PointF              CenterDelta;
        unsigned            MouseIndex;
        void InitCenterDelta(bool lockCenter, unsigned mouseIndex = 0);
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
    float                       PixelScale;
    float                       ViewScaleX, ViewScaleY;
    AlignType                   ViewAlignment;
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
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform { namespace GFx {
void MovieImpl::DragState::InitCenterDelta(bool lockCenter, unsigned mouseIndex)
{
    LockCenter = lockCenter;
    MouseIndex = mouseIndex;
    if (!LockCenter)
    {
        typedef Matrix2F   Matrix;
        Matrix          parentWorldMat;
        InteractiveObject*   pchar = pCharacter;
        if (pchar->GetParent())
            parentWorldMat = pchar->GetParent()->GetWorldMatrix();
        const MouseState* pmouseState = pchar->GetMovieImpl()->GetMouseState(mouseIndex);
        PointF worldMouse(pmouseState->GetLastPosition());
        PointF parentMouse;
        parentWorldMat.TransformByInverse(&parentMouse, worldMouse);
        Matrix  local = pchar->GetMatrix();
        CenterDelta.x = local.Tx() - parentMouse.x;
        CenterDelta.y = local.Ty() - parentMouse.y;
    }
}
}}
}   // namespace ns_Scaleform_GFx_MovieImpl_DragState_InitCenterDelta

// @f4 0x142103c20  Scaleform/gfx/GFx_PlayerImpl.cpp:5858
namespace ns_Scaleform_GFx_MovieImpl_MakeAreaVisible {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_PlayerImpl.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142103c20
extern "C" double sqrt(double x);
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned long       UInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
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
class RefCountWeakSupportImpl : public RefCountNTSImpl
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
protected:
    C   *pObject;
public:
    inline C* operator -> ()  const        { return pObject; }
};
}
namespace Scaleform { namespace Alg {
template <typename T> inline const T Min(const T a, const T b)
    { return (a < b) ? a : b; }
}}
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
namespace Scaleform { namespace Render {
class Color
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
    inline Point(T x2, T y2)           { SetPoint(x2,y2); }
    inline void SetPoint(T x2, T y2)           { x=x2; y=y2; }
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
public:
    inline Rect( )                                         { SetRect(0, 0, 0, 0); }
    inline Rect(T left, T top, T right, T bottom)          { SetRect(left, top, right, bottom); }
    inline void SetRect(T l, T t, T r, T b)                      { x1=l; y1=t; x2=r; y2=b; }
    inline T Width() const     { return x2-x1; }
    inline T Height() const    { return y2-y1; }
    inline T Area() const  { return Width()*Height(); }
    inline bool Contains(const Rect<T> &r) const      { return ((x2>=r.x2)&&(y2>=r.y2)&&(x1<=r.x1)&&(y1<=r.y1)); }
};
typedef Point<float> PointF;
typedef Rect<float>  RectF;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
    float y1, x2, y2;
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
     Matrix2x4&  Prepend       (const Matrix2x4& m);
    inline Matrix2x4&  AppendScaling (T scale);
    inline Matrix2x4&  AppendScaling (T sx, T sy);
    inline Matrix2x4&  AppendTranslation (T sx, T sy);
     void     EncloseTransform(Rect<T> *pr, const Rect<T>& r) const;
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
inline Matrix2x4<T>&      Matrix2x4<T>::AppendScaling (T sx, T sy)
{
    M[0][0] *= sx;
    M[0][1] *= sx;
    M[0][2] *= sx;
    M[0][3] *= sx;
    M[1][0] *= sy;
    M[1][1] *= sy;
    M[1][2] *= sy;
    M[1][3] *= sy;
    return *this;
}
template<typename T>
inline Matrix2x4<T>&      Matrix2x4<T>::AppendScaling (T scale)
{
    return AppendScaling (scale, scale);
}
template<typename T>
inline Matrix2x4<T>&      Matrix2x4<T>::AppendTranslation (T dx, T dy)
{
    M[0][3] += dx;
    M[1][3] += dy;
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
Matrix2x4<T>&  Matrix2x4<T>::Prepend(const Matrix2x4<T>& m)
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
namespace Scaleform {
class AmpStats;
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
namespace Scaleform { namespace GFx {
class InteractiveObject;
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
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
template <typename T> T PixelsToTwips(T x) { return T((x) * T(20.)); }
inline RectF PixelsToTwips(const RectF& x)
{
    return RectF(PixelsToTwips(x.x1),  PixelsToTwips(x.y1),
                 PixelsToTwips(x.x2),  PixelsToTwips(x.y2));
}
}}
namespace Scaleform {
namespace GFx {
using Render::RectF;
using Render::Matrix2F;
}}
namespace Scaleform { namespace GFx {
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
}}
namespace Scaleform {
namespace GFx {
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class StateBag : public FileTypeConstants
{
protected:
    virtual StateBag* GetStateBagImpl() const ;
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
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
class EntryData
{
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
    typedef ContextImpl::EntryData      EntryData;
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
public:
    void            SetMatrix(const Matrix2F& m);
};
class TreeContainer : public TreeNode
{
};
class TreeRoot : public TreeContainer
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
class MovieDef : public Resource, public StateBag
{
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
    enum AlignType
    {
        Align_Center,
        Align_TopCenter,
        Align_BottomCenter,
        Align_CenterLeft,
        Align_CenterRight,
        Align_TopLeft,
        Align_TopRight,
        Align_BottomLeft,
        Align_BottomRight
    };
    enum
    {
        MAVF_DontScaleDown = 0x1,
        MAVF_ScaleUp50     = 0x2,
        MAVF_LeftTopToZero = 0x4
    };
};
}}
namespace Scaleform {
namespace GFx {
class LoadQueueEntry;
class MovieDefRootNode;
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
class MouseState
{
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
    LoadQueueEntry*     pLoadQueueHead;
    UInt32              LastLoadQueueEntryCnt;
    Ptr<AmpStats> AdvanceStats;
    virtual void        MakeAreaVisible(const Render::RectF& screenRect,
                                        const Render::RectF& box,
                                        UInt32 flags = 0);
    void                ResetViewportMatrix();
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
    float                       PixelScale;
    float                       ViewScaleX, ViewScaleY;
    AlignType                   ViewAlignment;
    RectF                       VisibleFrameRect;
    RectF                       SafeRect;
    Matrix                      ViewportMatrix;
};
}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform { namespace GFx {
void MovieImpl::MakeAreaVisible(const Render::RectF& screenRect,
                                const Render::RectF& box,
                                UInt32 flags)
{
    if (!screenRect.Contains(box))
    {
        Render::Matrix2F vpm;
        ResetViewportMatrix();
        vpm.SetInverse(ViewportMatrix);
        RectF rectInStage;
        vpm.EncloseTransform(&rectInStage, screenRect);
        RectF boxInStage = PixelsToTwips(box);
        double scaleX = 1.0, scaleY = 1.0;
        if (!(flags & MAVF_DontScaleDown))
        {
            if (boxInStage.Width() > rectInStage.Width())
                scaleX = double(rectInStage.Width())/boxInStage.Width();
            if (boxInStage.Height() > rectInStage.Height())
                scaleY = double(rectInStage.Height())/boxInStage.Height();
        }
        if ((flags & MAVF_ScaleUp50) && scaleX == 1.0 && scaleY == 1.0)
        {
            double scrA = rectInStage.Area();
            if (boxInStage.Area() * 2 < scrA)
            {
                double an = scrA/(100/50);
                double r = double(boxInStage.Width()) / boxInStage.Height();
                double wn = sqrt(an * r);
                double hn = an / wn;
                scaleX = wn / boxInStage.Width();
                scaleY = hn / boxInStage.Height();
                if (boxInStage.Width()*scaleX > rectInStage.Width())
                    scaleX = double(rectInStage.Width())/boxInStage.Width();
                if (boxInStage.Height()*scaleY > rectInStage.Height())
                    scaleY = double(rectInStage.Height())/boxInStage.Height();
            }
        }
        Render::Matrix2F delta;
        delta.AppendTranslation(-boxInStage.x1, -boxInStage.y1);
        delta.AppendScaling(float(Alg::Min(scaleX, scaleY)));
        delta.AppendTranslation(boxInStage.x1, boxInStage.y1);
        RectF r;
        delta.EncloseTransform(&r, boxInStage);
        Render::PointF vec(0,0);
        if (r.x1 > rectInStage.x2 || r.x2 < rectInStage.x1 ||
            r.x2 > rectInStage.x2 || r.x1 < rectInStage.x1)
        {
            if (!(flags & MAVF_LeftTopToZero))
                vec.x = (r.x1 + r.Width() / 2) - (rectInStage.x2 - rectInStage.Width() / 2);
            else
                vec.x = r.x1 - rectInStage.x1;
        }
        if (r.y1 > rectInStage.y2 || r.y2 < rectInStage.y1 ||
            r.y2 > rectInStage.y2 || r.y1 < rectInStage.y1)
        {
            if (!(flags & MAVF_LeftTopToZero))
                vec.y = (r.y1 + r.Height() / 2) - (rectInStage.y2 - rectInStage.Height() / 2);
            else
                vec.y = r.y1 - rectInStage.y1;
        }
        delta.AppendTranslation(-vec.x, -vec.y);
        ViewportMatrix.Prepend(delta);
        pRenderRoot->SetMatrix(ViewportMatrix);
    }
}
}}
}   // namespace ns_Scaleform_GFx_MovieImpl_MakeAreaVisible

// @f4 0x142104bf0  Scaleform/render/Render_Matrix3x4.h:215
extern uint64_t security_cookie;
extern void Scaleform_Render_Matrix3x4_float_MultiplyMatrix(uint64_t, uint64_t, uint64_t);

void Scaleform_Render_Matrix3x4_float_Prepend_GFx_PlayerImpl(uint32_t *self,uint64_t matrixA)
{
  uint8_t buffer68 [32];
  uint32_t frame48[12];
  uint64_t frame18;

  frame18 = security_cookie ^ (uint64_t)buffer68;
  frame48[0] = *self;
  frame48[1] = self[1];
  frame48[2] = self[2];
  frame48[3] = self[3];
  frame48[4] = self[4];
  frame48[5] = self[5];
  frame48[6] = self[6];
  frame48[7] = self[7];
  frame48[8] = self[8];
  frame48[9] = self[9];
  frame48[10] = self[10];
  frame48[11] = self[0xb];
  Scaleform_Render_Matrix3x4_float_MultiplyMatrix((uint64_t)(self), (uint64_t)(frame48), (uint64_t)(matrixA));
  return;
}

// @f4 0x14210b1b0  Scaleform/gfx/GFx_PlayerImpl.cpp:4895
namespace ns_Scaleform_GFx_MovieImpl_TranslateToScreen_Point {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_PlayerImpl.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14210b1b0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned long       UInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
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
class RefCountWeakSupportImpl : public RefCountNTSImpl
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
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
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
namespace Scaleform { namespace Render {
class Color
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
    inline explicit Point(T value)     { SetPoint(value); }
    inline Point(T x2, T y2)           { SetPoint(x2,y2); }
    inline Point(const Point<T> &pt)   { SetPoint(pt); }
    inline void SetPoint(T val)                { x=y=val; }
    inline void SetPoint(T x2, T y2)           { x=x2; y=y2; }
    inline void SetPoint(const Point<T> &pt)   { SetPoint(pt.x, pt.y); }
    inline const Point<T>   operator * (const Point<T> &pt) const { return Point<T>(x*pt.x, y*pt.y); }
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
     Matrix2x4&  Prepend       (const Matrix2x4& m);
     void		Transform(Point<T>* result, const Point<T>& p) const;
    inline Point<T>		Transform(const Point<T>& p) const;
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
inline Point<T> Matrix2x4<T>::Transform(const Point<T>& p) const
{
    Point<T> pt;
    Transform(&pt, p);
    return pt;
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
Matrix2x4<T>&  Matrix2x4<T>::Prepend(const Matrix2x4<T>& m)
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
template<typename T>
void    Matrix2x4<T>::Transform(Point<T>* result, const Point<T>& p) const
{
    result->x = M[0][0] * p.x + M[0][1] * p.y + M[0][3];
    result->y = M[1][0] * p.x + M[1][1] * p.y + M[1][3];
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
namespace Scaleform {
class AmpStats;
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
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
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
namespace Scaleform { namespace Render {
template <typename T> T PixelsToTwips(T x) { return T((x) * T(20.)); }
}}
namespace Scaleform {
namespace GFx {
using Render::RectF;
using Render::PointF;
using Render::Matrix2F;
}}
namespace Scaleform { namespace GFx {
class FileTypeConstants
{
};
}}
namespace Scaleform {
namespace GFx {
class MovieDefImpl;
}}
namespace Scaleform {
namespace GFx {
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class StateBag : public FileTypeConstants
{
protected:
    virtual StateBag* GetStateBagImpl() const ;
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
    template <class C> class DisplayHandle;
    template<class C> struct NonlocalCloneArg;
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
struct MeshStagingNode : public ListNode<MeshStagingNode>
{
};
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
    enum AlignType
    {
        Align_Center,
        Align_TopCenter,
        Align_BottomCenter,
        Align_CenterLeft,
        Align_CenterRight,
        Align_TopLeft,
        Align_TopRight,
        Align_BottomLeft,
        Align_BottomRight
    };
};
}}
namespace Scaleform {
namespace GFx {
class LoadQueueEntry;
class MovieDefRootNode;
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
public:
    void                    GetWorldMatrix(Matrix *pmat) const;
    Matrix                  GetWorldMatrix() const              { Matrix m; GetWorldMatrix(&m); return m; }
};
class DisplayObject : public DisplayObjectBase
{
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
};
}}
namespace Scaleform { namespace GFx {
class MouseState
{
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
    LoadQueueEntry*     pLoadQueueHead;
    UInt32              LastLoadQueueEntryCnt;
    Ptr<AmpStats> AdvanceStats;
public:
    virtual PointF      TranslateToScreen(const PointF& p, Matrix2F* puserMatrix = 0);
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
    float                       PixelScale;
    float                       ViewScaleX, ViewScaleY;
    AlignType                   ViewAlignment;
    RectF                       VisibleFrameRect;
    RectF                       SafeRect;
    Matrix                      ViewportMatrix;
};
}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform { namespace GFx {
PointF MovieImpl::TranslateToScreen(const PointF& p, Matrix2F* puserMatrix)
{
    Matrix2F worldMatrix   = pMainMovie->GetWorldMatrix();
    Matrix2F mat           = ViewportMatrix;
    if (puserMatrix)
        mat.Prepend(*puserMatrix);
    mat.Prepend(worldMatrix);
    return mat.Transform(PixelsToTwips(p));
}
}}
}   // namespace ns_Scaleform_GFx_MovieImpl_TranslateToScreen_Point

// @f4 0x14210b430  Scaleform/gfx/GFx_PlayerImpl.cpp:4906
namespace ns_Scaleform_GFx_MovieImpl_TranslateToScreen_Rect {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_PlayerImpl.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14210b430
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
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
class RefCountWeakSupportImpl : public RefCountNTSImpl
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
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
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
namespace Scaleform { namespace Render {
template <class T>
class Point
{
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
    enum NoInitType { NoInit };
    inline Rect(NoInitType)                                { }
    inline Rect(T left, T top, T right, T bottom)          { SetRect(left, top, right, bottom); }
    inline void SetRect(T l, T t, T r, T b)                      { x1=l; y1=t; x2=r; y2=b; }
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
 public:
    inline Matrix2x4();
    inline Matrix2x4(const Matrix2x4 &m);
    inline void        SetMatrix(const Matrix2x4 &m);
     void     SetIdentity();
     Matrix2x4&  Prepend       (const Matrix2x4& m);
     void     EncloseTransform(Rect<T> *pr, const Rect<T>& r) const;
    Rect<T>            EncloseTransform(const Rect<T>& r) const;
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
inline Rect<T>  Matrix2x4<T>::EncloseTransform(const Rect<T>& r) const
{
    Rect<T> d(Rect<T>::NoInit);
    EncloseTransform(&d, r);
    return d;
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
Matrix2x4<T>&  Matrix2x4<T>::Prepend(const Matrix2x4<T>& m)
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
namespace Scaleform {
class AmpStats;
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
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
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
namespace Scaleform { namespace Render {
template <typename T> T PixelsToTwips(T x) { return T((x) * T(20.)); }
inline RectF PixelsToTwips(const RectF& x)
{
    return RectF(PixelsToTwips(x.x1),  PixelsToTwips(x.y1),
                 PixelsToTwips(x.x2),  PixelsToTwips(x.y2));
}
}}
namespace Scaleform {
namespace GFx {
using Render::RectF;
using Render::Matrix2F;
}}
namespace Scaleform { namespace GFx {
class FileTypeConstants
{
};
}}
namespace Scaleform {
namespace GFx {
class MovieDefImpl;
}}
namespace Scaleform {
namespace GFx {
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class StateBag : public FileTypeConstants
{
protected:
    virtual StateBag* GetStateBagImpl() const ;
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
    template <class C> class DisplayHandle;
    template<class C> struct NonlocalCloneArg;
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
struct MeshStagingNode : public ListNode<MeshStagingNode>
{
};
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
    enum ValueTypeControl
    {
        VTC_ConvertBit      = 0x80,
        VTC_ManagedBit      = 0x40,
        VTC_OrphanedBit     = 0x20,
        VTC_TypeMask        = VTC_ConvertBit | 0x0F,
    };
    class ObjectInterface : public NewOverrideBase<StatMV_Other_Mem>
    {
    };
};
typedef Render::DisplayHandle<Render::TreeRoot> MovieDisplayHandle;
class Movie : public RefCountBase<Movie, StatMV_Other_Mem>, public StateBag
{
public:
    Ptr<ASMovieRootBase> pASMovieRoot;
    enum AlignType
    {
        Align_Center,
        Align_TopCenter,
        Align_BottomCenter,
        Align_CenterLeft,
        Align_CenterRight,
        Align_TopLeft,
        Align_TopRight,
        Align_BottomLeft,
        Align_BottomRight
    };
};
}}
namespace Scaleform {
namespace GFx {
class LoadQueueEntry;
class MovieDefRootNode;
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
public:
    void                    GetWorldMatrix(Matrix *pmat) const;
    Matrix                  GetWorldMatrix() const              { Matrix m; GetWorldMatrix(&m); return m; }
};
class DisplayObject : public DisplayObjectBase
{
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
};
}}
namespace Scaleform { namespace GFx {
class MouseState
{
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
    LoadQueueEntry*     pLoadQueueHead;
    UInt32              LastLoadQueueEntryCnt;
    Ptr<AmpStats> AdvanceStats;
public:
    virtual RectF       TranslateToScreen(const RectF& p, Matrix2F* puserMatrix = 0);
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
    float                       PixelScale;
    float                       ViewScaleX, ViewScaleY;
    AlignType                   ViewAlignment;
    RectF                       VisibleFrameRect;
    RectF                       SafeRect;
    Matrix                      ViewportMatrix;
};
}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform { namespace GFx {
RectF  MovieImpl::TranslateToScreen(const RectF& r, Matrix2F* puserMatrix)
{
    Matrix2F worldMatrix   = pMainMovie->GetWorldMatrix();
    Matrix2F mat           = ViewportMatrix;
    if (puserMatrix)
        mat.Prepend(*puserMatrix);
    mat.Prepend(worldMatrix);
    return mat.EncloseTransform(PixelsToTwips(r));
}
}}
}   // namespace ns_Scaleform_GFx_MovieImpl_TranslateToScreen_Rect
