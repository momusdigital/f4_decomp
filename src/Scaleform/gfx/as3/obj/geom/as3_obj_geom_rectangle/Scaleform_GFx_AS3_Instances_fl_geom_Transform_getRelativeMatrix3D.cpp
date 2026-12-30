#include "f4_common.h"
#include <string.h>

// src: PC_PDB_2019 0x1423cfa50 (function name, parameter names, locals matCur, pmatrix3D, argv, mat4, matRelTo and relMat)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
template <class T>
class Ptr
{
public:
    T* pObject;
};

namespace Render
{
template <class T>
class Matrix4x4;

// src: PDB 1.10.155 (class template Matrix3x4, its data base, the constructors from nothing, from a pair of matrices and from another matrix, the assignment, Set, SetIdentity, MultiplyMatrix, GetInverse)
template <class T>
class Matrix3x4Data
{
public:
    T M[3][4];
};

template <>
class Matrix3x4Data<float>
{
public:
    __declspec(align(16)) float M[3][4];
};

template <class T>
class Matrix3x4 : public Matrix3x4Data<T>
{
public:
    using Matrix3x4Data<T>::M;

    Matrix3x4() { SetIdentity(); }
    Matrix3x4(const Matrix3x4& m1, const Matrix3x4& m2) { MultiplyMatrix(m1, m2); }
    Matrix3x4(const Matrix3x4& mat) { *this = mat; }

    const Matrix3x4& operator=(const Matrix3x4& m)
    {
        Set(m);
        return *this;
    }

    void Set(const T* pVals, int count) { memcpy(M, pVals, count * sizeof(T)); }
    void Set(const Matrix3x4& mat) { Set(&mat.M[0][0], 12); }

    void SetIdentity()
    {
        memset(M, 0, sizeof(M));
        M[0][0] = 1;
        M[1][1] = 1;
        M[2][2] = 1;
    }

    void MultiplyMatrix(const Matrix3x4& m1, const Matrix3x4& m2);
    Matrix3x4 GetInverse() const;
};

// src: PDB 1.10.155 (class template Matrix4x4, its data base, Data, the constructor from a 3x4 matrix)
template <class T>
class Matrix4x4Data
{
public:
    T M[4][4];
};

template <>
class Matrix4x4Data<float>
{
public:
    __declspec(align(16)) float M[4][4];
};

template <class T>
class Matrix4x4 : public Matrix4x4Data<T>
{
public:
    using Matrix4x4Data<T>::M;

    Matrix4x4(const Matrix3x4<T>& m)
    {
        M[0][0] = m.M[0][0];
        M[0][1] = m.M[0][1];
        M[0][2] = m.M[0][2];
        M[0][3] = m.M[0][3];

        M[1][0] = m.M[1][0];
        M[1][1] = m.M[1][1];
        M[1][2] = m.M[1][2];
        M[1][3] = m.M[1][3];

        M[2][0] = m.M[2][0];
        M[2][1] = m.M[2][1];
        M[2][2] = m.M[2][2];
        M[2][3] = m.M[2][3];

        M[3][0] = 0;
        M[3][1] = 0;
        M[3][2] = 0;
        M[3][3] = 1;
    }

    T* Data() { return reinterpret_cast<T*>(M); }
    T operator[](int i) { return Data()[i]; }
};
}

namespace GFx
{
class ASStringManager;

// src: PDB 1.10.155 (struct, members, AddRef, Release, ReleaseNode)
struct ASStringNode
{
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
        {
            ReleaseNode();
        }
    }
    void ReleaseNode();

    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned long RefCount;
    unsigned long HashFlags;
    unsigned int Size;
};

// src: PDB 1.10.155 (struct, member pNode)
struct ASStringNodeHolder
{
    ASStringNodeHolder(ASStringNode* node = 0) : pNode(node) {}

    ASStringNode* pNode;
};

// src: PDB 1.10.155 (class, base, GetNode)
class ASConstString : protected ASStringNodeHolder
{
public:
    explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}

    ASStringNode* GetNode() const { return pNode; }
};

// src: PDB 1.10.155 (class, base, the constructors from a node and from another string, the destructor)
class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
    ASString(const ASString& other) : ASConstString(other.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }
};

// src: PDB 1.10.155 (class, the virtual destructor, GetWorldMatrix3D)
class DisplayObjectBase
{
public:
    virtual ~DisplayObjectBase();
    void GetWorldMatrix3D(Render::Matrix3x4<float>* pmat) const;
};

// src: PDB 1.10.155 (class, base)
class DisplayObject : public DisplayObjectBase
{
};

namespace AS3
{
class Traits;

template <int Id>
class RefCountCollector;

// src: PDB 1.10.155 (class template, base, member RefCount, the first three virtual slots, Increment, Decrement,
// SetState, IsRefCntZero, AddRef, Release, ReleaseInternal); the reference count is the low 22 bits, the state bits
// are 28 to 30 and the to-be-finalized flag is 0x400000 (literals, the PDB lacks the enumerators); the collector
// links before it are one gap
template <int Id>
class RefCountBaseGC
{
public:
    enum States
    {
        State_InUse = 0
    };

    virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
    virtual ~RefCountBaseGC();
    virtual void Finalize_GC();

    void AddRef() const
    {
        Increment();
        SetState(State_InUse);
        RefCount &= ~0x400000u;
    }

    void Release() const
    {
        if (IsRefCntZero())
            return;

        Decrement();
        ReleaseInternal();
    }

private:
    bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
    void Increment() const { ++RefCount; }
    void Decrement() const { --RefCount; }
    void ReleaseInternal() const;
    void SetState(States state) const { RefCount = (RefCount & ~(7u << 28)) | ((static_cast<unsigned long>(state) & 7u) << 28); }

    unsigned char unknown008[0x18];
    mutable unsigned long RefCount;
};

// src: PDB 1.10.155 (class, base)
class GASRefCountBase : public RefCountBaseGC<328>
{
};

// src: PDB 1.10.155 (class template, member pObject, the constructor from a pointer, the destructor, the assignment,
// GetPtr, AddRef, Release); a pointer with its low bit set holds no reference
template <class T>
class SPtr
{
public:
    SPtr(T* v = 0) : pObject(v) { AddRef(); }
    ~SPtr() { Release(); }

    const SPtr& operator=(const SPtr& other)
    {
        if (&other != this)
        {
            other.AddRef();
            Release();
            pObject = other.pObject;
        }
        return *this;
    }

    T* GetPtr() const { return pObject; }

private:
    void AddRef() const
    {
        if (pObject)
            pObject->AddRef();
    }

    void Release()
    {
        if (pObject)
        {
            if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
            else
                pObject->Release();
        }
    }

public:
    T* pObject;
};

// src: PDB 1.10.155 (class, member pWeakProxy of the extra word)
class WeakProxy;
class Object;

// src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructor from nothing, the destructor, the kind
// enumerators, GetKind, SetKind, Assign from a number, the weak-reference and kind helpers, Release,
// ReleaseInternal, ReleaseWeakRef)
class Value
{
public:
    enum KindType
    {
        kUndefined = 0,
        kNumber = 4,
        kClassTraits = 9
    };

    Value() : Flags(0), Bonus() {}
    ~Value() { Release(); }

    // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

    void Assign(double v)
    {
        Release();
        SetKind(kNumber);
        value = v;
    }

private:
    // src: PDB 1.10.155 (union Extra, member pWeakProxy)
    union Extra
    {
        Extra() : pWeakProxy(0) {}
        WeakProxy* pWeakProxy;
    };

    // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU with its constructor from a number)
    union V1U
    {
        ASStringNode* VStr;
        Object* VObj;
    };

    union V2U
    {
        Object* VObj;
        const Traits* pTraits;
    };

    struct VStruct
    {
        V1U _1;
        V2U _2;
    };

    union VU
    {
        VU() {}
        VU(double v) { VNumber = v; }

        double VNumber;
        VStruct VS;
    };

    bool IsRefCounted() const { return GetKind() > kClassTraits; }
    bool IsWeakRef() const { return (Flags & 0x200) != 0; }

    void SetKind(KindType v) { Flags = (Flags & ~0x1fu) | static_cast<unsigned long>(v); }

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

    unsigned long Flags;
    Extra Bonus;
    VU value;
};

// src: PDB 1.10.155 (class, the error type with its constructor, ThrowUninitializedError (the map's name for the call the PDB names ThrowTypeError)); the members are gaps
class VM
{
public:
    // src: PDB 1.10.155 (enumeration, the null-pointer error)
    enum ErrorID
    {
        eNullPointerError = 0x7d7
    };

    // src: PDB 1.10.155 (class, members ID and Message, the constructor)
    class Error
    {
    public:
        Error(ErrorID id, VM& vm);

        ErrorID ID;
        ASString Message;
    };

    void ThrowUninitializedError(const Error& e);

private:
    unsigned char unknown000[0x2d0];
};

// src: PDB 1.10.155 (class, base, member pVM, GetVM); the members before it are one gap
class Traits : public GASRefCountBase
{
public:
    VM& GetVM() const { return *pVM; }

private:
    unsigned char unknown028[0x58];
    VM* pVM;
};

// src: PDB 1.10.155 (class, base, member pTraits, GetVM); the dynamic attributes and the user data pointer are one gap
class Object : public GASRefCountBase
{
public:
    VM& GetVM() const { return pTraits.GetPtr()->GetVM(); }

    SPtr<Traits> pTraits;

private:
    unsigned char unknown030[0x10];
};

// src: PDB 1.10.155 (class, base, member Matrix3DClass, _constructInstance); the members around it are gaps
class Class : public Object
{
};

class ASVM : public VM
{
public:
    // makes an instance of the class from the arguments; the result slot is an object pointer of the instance's own type
    template <class T>
    bool ConstructInstance(SPtr<T>& pobj, Object* classObj, unsigned argc = 0, const Value* argv = 0)
    {
        return _constructInstance(reinterpret_cast<SPtr<Object>&>(pobj), classObj, argc, argv);
    }

    unsigned char unknown2d0[0x20];
    SPtr<Class> Matrix3DClass;

private:
    bool _constructInstance(SPtr<Object>& pobj, Object* classObj, unsigned argc, const Value* argv);
};

namespace Instances
{
namespace fl
{
// src: PDB 1.10.155 (class, base)
class Object : public AS3::Object
{
};
}

namespace fl_display
{
// src: PDB 1.10.155 (class, base, members pLoaderInfo and pDispObj, the virtual slots after the base's three, named by their offset, then CreateStageObject)
class DisplayObject : public AS3::Object
{
public:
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
    virtual GFx::DisplayObject* CreateStageObject();

private:
    unsigned char unknown040_[0x20];

public:
    Ptr<GFx::DisplayObject> pDispObj;
};
}

namespace fl_geom
{
// src: PDB 1.10.155 (class, base, members mat4 and pDispObj)
class Matrix3D : public fl::Object
{
public:
    double mat4[16];
    GFx::DisplayObject* pDispObj;
};

// src: PDB 1.10.155 (class, base, member pDispObj, getRelativeMatrix3D)
class Transform : public fl::Object
{
public:
    void getRelativeMatrix3D(SPtr<Matrix3D>& result, fl_display::DisplayObject* relativeTo);

    GFx::DisplayObject* pDispObj;
};

// written after the Scaleform GFx 4.3 source: a missing display object throws the null-pointer error; one without a
// stage object gets it created. The matrix of this transform's object and that of the other one are taken in world
// space, the first expressed relative to the second (the product of the second's inverse and the first), widened to
// four rows, and handed as sixteen numbers to the constructor of a Matrix3D object, which is then tied to this
// transform's display object and returned in the result
void Transform::getRelativeMatrix3D(SPtr<Matrix3D>& result, fl_display::DisplayObject* relativeTo)
{
    if (!relativeTo)
    {
        return GetVM().ThrowUninitializedError(VM::Error(VM::eNullPointerError, GetVM()));
    }

    if (!relativeTo->pDispObj.pObject)
        relativeTo->CreateStageObject();

    ASVM& asvm = static_cast<ASVM&>(GetVM());
    SPtr<Matrix3D> pmatrix3D;
    Value argv[16];

    Render::Matrix3x4<float> matCur;
    pDispObj->GetWorldMatrix3D(&matCur);

    Render::Matrix3x4<float> matRelTo;
    relativeTo->pDispObj.pObject->GetWorldMatrix3D(&matRelTo);

    Render::Matrix3x4<float> relMat(matRelTo.GetInverse(), matCur);
    Render::Matrix4x4<float> mat4(relMat);

    for (int i = 0; i < 16; ++i)
        argv[i].Assign(mat4[i]);

    if (asvm.ConstructInstance(pmatrix3D, asvm.Matrix3DClass.GetPtr(), 16, argv))
        pmatrix3D.GetPtr()->pDispObj = pDispObj;

    result = pmatrix3D;
}
}
}
}
}
}
