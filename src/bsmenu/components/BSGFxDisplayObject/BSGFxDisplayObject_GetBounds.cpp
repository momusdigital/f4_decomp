#include "Scaleform_GFx_Value.h"
#include "BSTArray_inst.h"
#include <xmmintrin.h>
#include <memory>
#include "types/BSGFxFunctionBase.h"

namespace Scaleform
{
namespace GFx
{
class Value::ObjectInterface
{
  public:
    bool Invoke(void*, Value*, const char*, const Value*, size_t, bool);
    void ObjectRelease(Value*, void*);
};
}
}
template <class T> class NiRect
{
  public:
    T m_left, m_right, m_top, m_bottom;
    NiRect(T left, T right, T top, T bottom) : m_left(left), m_right(right), m_top(top), m_bottom(bottom) {}
};

namespace Scaleform
{
namespace Render
{
template <class T> class Rect
{
  public:
    T x1, y1, x2, y2;
    void Scale(T factor)
    {
        x1 *= factor;
        y1 *= factor;
        x2 *= factor;
        y2 *= factor;
    }
};
template <class T> class __declspec(align(16)) Matrix2x4
{
  public:
    T M[2][4];

    enum NoInit
    {
        NoInitValue
    };
    Matrix2x4(NoInit) { _mm_prefetch(reinterpret_cast<const char*>(this), _MM_HINT_T1); }

    Matrix2x4()
    {
        M[0][0] = 1;
        M[0][1] = 0;
        M[0][2] = 0;
        M[0][3] = 0;
        M[1][0] = 0;
        M[1][1] = 1;
        M[1][2] = 0;
        M[1][3] = 0;
    }

    Matrix2x4(const Matrix2x4& other)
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

    void SetInverse(const Matrix2x4&);
    void EncloseTransform(Rect<T>*, const Rect<T>&) const;

    void Prepend(const Matrix2x4& m)
    {
        const Matrix2x4 src(*this);
        M[0][0] = src.M[0][0] * m.M[0][0] + src.M[0][1] * m.M[1][0];
        M[1][0] = src.M[1][0] * m.M[0][0] + src.M[1][1] * m.M[1][0];
        M[0][1] = src.M[0][0] * m.M[0][1] + src.M[0][1] * m.M[1][1];
        M[1][1] = src.M[1][0] * m.M[0][1] + src.M[1][1] * m.M[1][1];
        M[0][2] = M[1][2] = 0;
        M[0][3] += src.M[0][0] * m.M[0][3] + src.M[0][1] * m.M[1][3];
        M[1][3] += src.M[1][0] * m.M[0][3] + src.M[1][1] * m.M[1][3];
    }
};
}
namespace GFx
{
typedef Render::Matrix2x4<float> Matrix;
typedef Render::Rect<float> Rect;
class DisplayObjectBase
{
  public:
    // Slot 61 receives the result rectangle and the transform by address.
    struct Methods
    {
        void* beforeBounds[61];
        Rect* (*GetBounds)(const DisplayObjectBase*, Rect*, const Matrix&);
    }* methods;
    void GetWorldMatrix(Matrix*) const;
};
struct DisplayObjectHandle
{
    unsigned char objectState[0x60];
    DisplayObjectBase* pDisplayObject;
};

}
}
typedef Scaleform::GFx::Value Value;
typedef Scaleform::GFx::Matrix Matrix;
typedef Scaleform::GFx::Rect Rect;
typedef Scaleform::GFx::DisplayObjectBase DisplayObjectBase;
extern const Matrix Scaleform_Render_Matrix2x4_float_Identity;
extern const float real_3d4ccccd;
// Value assignment takes the address of the callback argument followed by the source value.
extern const Value& Scaleform_GFx_Value_operator_assign(Value*, const Value&);
struct ScopedValue : Value
{
    ScopedValue()
    {
        pObjectInterface = 0;
        Type = VT_Undefined;
    }
    bool IsManaged() const { return (Type & VTC_ManagedBit) != 0; }
    ~ScopedValue()
    {
        if (IsManaged())
        {
            pObjectInterface->ObjectRelease(this, mValue.pData);
            pObjectInterface = 0;
        }
        Type = VT_Undefined;
    }
};
typedef BSTArray<std::unique_ptr<BSGFxFunctionBase>, BSTArrayHeapAllocator> Functions;
// Cleanup receives the address of the function array before the value releases its object.
extern void BSTArray_dtor_BSGFxFunctionBase(Functions*);
class UsesBSGFXFunctionHandler
{
    Functions pFunctionsA;

  public:
    ~UsesBSGFXFunctionHandler() { BSTArray_dtor_BSGFxFunctionBase(&pFunctionsA); }
};

class BSGFxObject : public ScopedValue, public UsesBSGFXFunctionHandler
{
  public:
    BSGFxObject();
    // This const call passes a fresh value as the third argument, then reads its display handle.
    bool GetMember(const char*, Value*) const;
    DisplayObjectBase* GetDisplayObject() const
    {
        return static_cast<Scaleform::GFx::DisplayObjectHandle*>(mValue.pData)->pDisplayObject;
    }
};

class BSGFxDisplayObject : public BSGFxObject
{
    BSGFxDisplayObject* pParentDisplayObject;
    struct InitialDisplayState
    {
        uint64_t bits;
        InitialDisplayState() : bits(0) {}
    };
    InitialDisplayState InitialState;

  public:
    BSGFxDisplayObject() : pParentDisplayObject(0), InitialState() {}
    virtual __forceinline ~BSGFxDisplayObject()
    {
        BSGFxDisplayObject* parent = pParentDisplayObject;
        if (parent)
        {
            ScopedValue result, argument;
            Scaleform_GFx_Value_operator_assign(&argument, *this);
            parent->pObjectInterface->Invoke(parent->mValue.pData, &result, "removeChild", &argument, 1,
                                             (parent->Type & Value::VTC_TypeMask) == Value::VT_DisplayObject);
        }
    }

  protected:
    NiRect<float> GetBounds(const char* apTargetCoordinateSpace) const;
};

// src: PC_PDB_2019 0x14210d7e0
NiRect<float> BSGFxDisplayObject::GetBounds(const char* apTargetCoordinateSpace) const
{
    BSGFxDisplayObject gfxTargetCoordSpace;
    GetMember(apTargetCoordinateSpace, &gfxTargetCoordSpace);
    DisplayObjectBase* object = GetDisplayObject();
    DisplayObjectBase* target = gfxTargetCoordSpace.GetDisplayObject();
    // A missing or identical target skips both world transforms and leaves the matrix unwritten.
    Matrix matrix(Matrix::NoInitValue);
    if (target && target != object)
    {
        Matrix targetMatrixC;
        target->GetWorldMatrix(&targetMatrixC);
        Matrix thisMatrixC;
        object->GetWorldMatrix(&thisMatrixC);
        matrix.SetInverse(targetMatrixC);
        matrix.Prepend(thisMatrixC);
    }
    Rect bounds;
    object->methods->GetBounds(object, &bounds, Scaleform_Render_Matrix2x4_float_Identity);
    matrix.EncloseTransform(&bounds, bounds);
    bounds.Scale(real_3d4ccccd);
    return NiRect<float>(bounds.x1, bounds.x2, bounds.y1, bounds.y2);
}
