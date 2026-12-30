#include "f4_common.h"
#include <string.h>

// src: PC_PDB_2019 0x14224f7a0 (function name, parameter names, the locals matrix, matF, r, color and a)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
// src: PDB 1.10.155 (struct)
struct AllocInfo;

// src: PDB 1.10.155 (class and its first slots)
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(size_t, void*) = 0;
    virtual void DestroyArena(size_t) = 0;
    virtual bool ArenaIsEmpty(size_t) = 0;
    virtual MemoryHeap* CreateHeap(const char*, const void*) = 0;
    virtual void SetLimitHandler(void*) = 0;
    virtual void SetLimit(size_t) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(size_t, const AllocInfo* = 0) = 0;
    virtual void* Alloc(size_t, size_t, const AllocInfo* = 0) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

// src: PDB 1.10.155 (Alloc)
class Memory
{
public:
    static void* Alloc(size_t byteCount) { return Scaleform_Memory_pGlobalHeap->Alloc(byteCount); }
};

// src: PDB 1.10.155 (class template)
template <int Tag>
class NewOverrideBase
{
};

template <class Picked>
class Pickable;

// src: PDB 1.10.155 (class template, member pObject, the assignment from a new object, the accessors); the library
// declares every member forced inline, written here as the plain keyword
template <class Elem>
class Ptr
{
public:
    __forceinline const Ptr& operator=(Elem& target)
    {
        if (pObject)
            pObject->Release();
        pObject = &target;
        return *this;
    }
    __forceinline Elem* operator->() const { return pObject; }
    __forceinline operator Elem*() const { return pObject; }

private:
    Elem* pObject;
};

// src: PDB 1.10.155 (class, the reference count with its virtual destructor)
class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();

protected:
    volatile int RefCount;
};

// src: PDB 1.10.155 (class, base, Release, out of line)
class RefCountImpl : public RefCountImplCore
{
public:
    void Release();
};

// src: PDB 1.10.155 (class template, base, the allocating operator new)
template <class ParentT, int StatTag>
class RefCountBaseStatImpl : public ParentT
{
public:
    // from the global heap, as the library's class allocation does it
    static void* operator new(size_t byteCount)
    {
        void* block = Memory::Alloc(byteCount);
        return block;
    }
};

// src: PDB 1.10.155 (class template, base)
template <class Subject, int StatTag>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatTag>
{
};

namespace Alg
{
// src: PDB 1.10.155 (function templates Min, Max and Clamp); the library forces them inline
template <class Num>
__forceinline const Num Min(const Num first, const Num second)
{
    return (first < second) ? first : second;
}

// src: PDB 1.10.155 (function name)
template <class Num>
__forceinline const Num Max(const Num first, const Num second)
{
    return (second < first) ? first : second;
}

// src: PDB 1.10.155 (function name)
template <class Num>
__forceinline const Num Clamp(const Num value, const Num low, const Num high)
{
    return Max<Num>(low, Min<Num>(value, high));
}
}

namespace Render
{
// src: PDB 1.10.155 (class template, member)
template <class Coord>
class Matrix2x4Data
{
public:
    Coord M[2][4];
};

// src: PDB 1.10.155 (member; 16-byte alignment as the library declares it)
template <>
class Matrix2x4Data<float>
{
public:
    __declspec(align(16)) float M[2][4];
};

// src: PDB 1.10.155 (class template, base, the identity constructor, the element accessors, SetMatrix, SetIdentity,
// SetInverse, GetInverse, operator=, Prepend, AppendScaling, AppendTranslation)
template <class Coord>
class Matrix2x4 : public Matrix2x4Data<Coord>
{
public:
    inline Matrix2x4();

    Coord& Sx() { return this->M[0][0]; }
    Coord& Shx() { return this->M[0][1]; }
    Coord& Tx() { return this->M[0][3]; }
    Coord& Shy() { return this->M[1][0]; }
    Coord& Sy() { return this->M[1][1]; }
    Coord& Ty() { return this->M[1][3]; }

    const Coord& Sx() const { return this->M[0][0]; }
    const Coord& Shx() const { return this->M[0][1]; }
    const Coord& Tx() const { return this->M[0][3]; }
    const Coord& Shy() const { return this->M[1][0]; }
    const Coord& Sy() const { return this->M[1][1]; }
    const Coord& Ty() const { return this->M[1][3]; }

    inline void SetMatrix(const Matrix2x4& source);
    void SetIdentity();
    void SetInverse(const Matrix2x4& source);
    inline Matrix2x4 GetInverse() const;

    inline const Matrix2x4& operator=(const Matrix2x4& source)
    {
        SetMatrix(source);
        return *this;
    }

    Matrix2x4& Prepend(const Matrix2x4& source);
    inline Matrix2x4& AppendScaling(Coord scaleX, Coord scaleY);
    inline Matrix2x4& AppendScaling(Coord factor);
    inline Matrix2x4& AppendTranslation(Coord offsetX, Coord offsetY);
};

// the library defines these after the class template
// src: PDB 1.10.155 (function name)
template <class Coord>
inline Matrix2x4<Coord>::Matrix2x4()
{
    SetIdentity();
}

// src: PDB 1.10.155 (function name)
template <class Coord>
inline void Matrix2x4<Coord>::SetMatrix(const Matrix2x4<Coord>& source)
{
    this->M[0][0] = source.M[0][0];
    this->M[0][1] = source.M[0][1];
    this->M[0][2] = source.M[0][2];
    this->M[0][3] = source.M[0][3];
    this->M[1][0] = source.M[1][0];
    this->M[1][1] = source.M[1][1];
    this->M[1][2] = source.M[1][2];
    this->M[1][3] = source.M[1][3];
}

// src: PC_PDB_2019 0x1421d7b60 (function name)
template <class Coord>
inline Matrix2x4<Coord> Matrix2x4<Coord>::GetInverse() const
{
    Matrix2x4<Coord> inverse;
    inverse.SetInverse(*this);
    return inverse;
}

// src: PC_PDB_2019 0x142080610 (function name)
template <class Coord>
inline Matrix2x4<Coord>& Matrix2x4<Coord>::AppendScaling(Coord scaleX, Coord scaleY)
{
    this->M[0][0] *= scaleX;
    this->M[0][1] *= scaleX;
    this->M[0][2] *= scaleX;
    this->M[0][3] *= scaleX;
    this->M[1][0] *= scaleY;
    this->M[1][1] *= scaleY;
    this->M[1][2] *= scaleY;
    this->M[1][3] *= scaleY;
    return *this;
}

// src: PDB 1.10.155 (function name)
template <class Coord>
inline Matrix2x4<Coord>& Matrix2x4<Coord>::AppendScaling(Coord factor)
{
    return AppendScaling(factor, factor);
}

// src: PC_PDB_2019 0x142080680 (function name)
template <class Coord>
inline Matrix2x4<Coord>& Matrix2x4<Coord>::AppendTranslation(Coord offsetX, Coord offsetY)
{
    this->M[0][3] += offsetX;
    this->M[1][3] += offsetY;
    return *this;
}

// src: PDB 1.10.155 (function name)
// the identity: ones on the diagonal
template <class Coord>
void Matrix2x4<Coord>::SetIdentity()
{
    this->M[0][0] = 1.0f;
    this->M[0][1] = 0.0f;
    this->M[0][2] = 0.0f;
    this->M[0][3] = 0.0f;
    this->M[1][0] = 0.0f;
    this->M[1][1] = 1.0f;
    this->M[1][2] = 0.0f;
    this->M[1][3] = 0.0f;
}


// src: PC_PDB_2019 0x1420cfec0 (function name)
// a matrix that cannot be inverted gives the identity with the translation negated
template <class Coord>
void Matrix2x4<Coord>::SetInverse(const Matrix2x4& source)
{
    // the rotation and scale part first
    Coord determinant = source.M[0][0] * source.M[1][1] - source.M[0][1] * source.M[1][0];
    if (determinant == 0.0f)
    {
        SetIdentity();
        this->M[0][3] = -source.M[0][3];
        this->M[1][3] = -source.M[1][3];
    }
    else
    {
        Coord inverseDet = 1.0f / determinant;
        this->M[0][0] = source.M[1][1] * inverseDet;
        this->M[1][1] = source.M[0][0] * inverseDet;
        this->M[0][1] = -source.M[0][1] * inverseDet;
        this->M[1][0] = -source.M[1][0] * inverseDet;

        this->M[0][3] = -(this->M[0][0] * source.M[0][3] + this->M[0][1] * source.M[1][3]);
        this->M[1][3] = -(this->M[1][0] * source.M[0][3] + this->M[1][1] * source.M[1][3]);
    }
}

// src: PDB 1.10.155 (function template): twenty twips to a pixel
template <class Num>
Num PixelsToTwips(Num pixels)
{
    return Num((pixels) * Num(20.));
}

// src: PDB 1.10.155 (enumeration)
enum GradientType
{
    GradientLinear,
    GradientRadial,
    GradientFocalPoint
};

// src: PDB 1.10.155 (class, the channel struct and the raw value in their union, the constructor from a raw value,
// SetColor, operator=)
class Color
{
public:
    struct Rgb32
    {
        unsigned char Blue;
        unsigned char Green;
        unsigned char Red;
        unsigned char Alpha;
    };

    union
    {
        Rgb32 Channels;
        unsigned long Raw;
    };

    inline Color(unsigned long bits) { SetColor(bits); }
    inline void SetColor(unsigned long bits) { Raw = bits; }
    inline const Color& operator=(const Color& other)
    {
        Raw = other.Raw;
        return *this;
    }
};

// src: PDB 1.10.155 (class, members)
class GradientRecord
{
public:
    unsigned char Ratio;
    Color ColorV;
};

// src: PDB 1.10.155 (class, base, members, the constructor, SetFocalRatio, At)
class GradientData : public RefCountBase<GradientData, 257>
{
public:
    GradientData(GradientType, unsigned short, bool);

    void SetFocalRatio(float focal) { FocalRatio = focal; }

    GradientRecord& At(unsigned int position) { return pRecords[position]; }

private:
    bool LinearRGB;
    unsigned char Type;
    unsigned short RecordCount;
    GradientRecord* pRecords;
    float FocalRatio;
    const GradientData* pMorphTo;
};

class Image;

// src: PDB 1.10.155 (struct, base, members pImage, pGradient and ImageMatrix); the members after the matrix are left
// out
struct ComplexFill : public RefCountBase<ComplexFill, 71>
{
    Ptr<Image> pImage;
    Ptr<GradientData> pGradient;
    Matrix2x4<float> ImageMatrix;
};
}

namespace GFx
{
namespace NumberUtil
{
bool IsNaN(double);
}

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

// src: PDB 1.10.155 (class, base, the constructor from a node)
class ASConstString : protected ASStringNodeHolder
{
public:
    explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}
};

// src: PDB 1.10.155 (class, base, the constructor from a node, the destructor, operator== and operator!= with a C
// string)
class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    bool operator==(const char* text) const { return strcmp(pNode->pData, text) == 0; }
    bool operator!=(const char* text) const { return !operator==(text); }
};

namespace AS3
{
class Value;
class Object;
class Traits;
class VM;
class VMAppDomain;
class WeakProxy;
class ASRefCountCollector;
class STPtr;

template <int Id>
class RefCountCollector;

template <class Pointee>
class APtr;

namespace Instances
{
namespace fl
{
class Namespace;
}
}

// src: PDB 1.10.155 (class template, member pObject, operator*)
template <class Pointee>
class SPtr
{
public:
    Pointee& operator*() const { return *pObject; }

private:
    mutable Pointee* pObject;
};

// src: PDB 1.10.155 (class template, base, member RefCount, the first slots); the collector links before the count
// are one gap; the access and friend lines are the library's
template <int Id>
class RefCountBaseGC : public NewOverrideBase<Id>
{
    friend class RefCountCollector<Id>;
    friend class ASRefCountCollector;
    friend class Value;
    friend class STPtr;
    template <class Pointee>
    friend class SPtr;
    template <class Pointee>
    friend class APtr;
    template <class Picked>
    friend class Scaleform::Pickable;

private:
    unsigned char unknown008[0x18];
    mutable unsigned long RefCount;

    virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;

protected:
    virtual ~RefCountBaseGC();
    virtual void Finalize_GC();
};

// src: PDB 1.10.155 (class, base)
class GASRefCountBase : public RefCountBaseGC<328>
{
};

// src: PDB 1.10.155 (class, member Result, the constructors, the destructor, DoNotCheck)
class CheckResult
{
public:
    CheckResult(bool result) : Result(result) {}
    CheckResult(const CheckResult& other) : Result(other.Result) {}
    ~CheckResult() {}

    void DoNotCheck() const {}

private:
    bool Result;
};

// src: PDB 1.10.155 (class, members Flags, Bonus and value, the kind enumerators, GetKind, IsObject, AsNumber,
// GetObjectA, AsString, Convert2Number, Convert2UInt32)
class Value
{
public:
    enum KindType
    {
        kUndefined = 0,
        kBoolean = 1,
        kInt = 2,
        kUInt = 3,
        kNumber = 4,
        kThunk = 5,
        kMethodInd = 6,
        kVTableInd = 7,
        kInstanceTraits = 8,
        kClassTraits = 9,
        kString = 10,
        kNamespace = 11,
        kObject = 12,
        kClass = 13,
        kFunction = 14,
        kThunkFunction = 15,
        kThunkClosure = 16,
        kVTableIndClosure = 17
    };

    // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

    static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }
    bool IsObject() const { return IsObject(GetKind()); }

    double AsNumber() const { return value; }
    Object* GetObjectA() const { return value.VS._1.VObj; }
    ASString AsString() const { return ASString(value); }

    CheckResult Convert2Number(double& converted) const;
    CheckResult Convert2UInt32(unsigned long& converted) const;

private:
    // src: PDB 1.10.155 (union Extra, member pWeakProxy)
    union Extra
    {
        WeakProxy* pWeakProxy;
    };

    // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU with its conversions)
    union V1U
    {
        ASStringNode* VStr;
        Object* VObj;
        Instances::fl::Namespace* VNs;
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
        operator ASStringNode*() const { return VS._1.VStr; }
        operator double() const { return VNumber; }

        double VNumber;
        VStruct VS;
    };

    unsigned long Flags;
    Extra Bonus;
    VU value;
};

// src: PDB 1.10.155 (enumeration and the enumerator of the array type)
enum BuiltinTraitsType
{
    Traits_Array = 7
};

// src: PDB 1.10.155 (class, base, members Flags, TraitsType and pVM, GetTraitsType, IsClassTraits, GetVM); the members
// between are gaps; the class-traits flag is bit 5 (a literal, the PDB lacks the enumerator)
class Traits : public GASRefCountBase
{
public:
    BuiltinTraitsType GetTraitsType() const { return TraitsType; }
    bool IsClassTraits() const { return (Flags & 0x20) != 0; }
    VM& GetVM() const { return *pVM; }

    unsigned char unknown028[0x48];
    mutable __int64 Flags;
    BuiltinTraitsType TraitsType;
    unsigned char unknown07c[4];
    VM* pVM;
};

// src: PDB 1.10.155 (class, base, member pTraits, GetTraits in both forms, GetVM, GetTraitsType); the members after
// pTraits are one gap
class Object : public GASRefCountBase
{
public:
    const Traits& GetTraits() const { return *pTraits; }
    Traits& GetTraits() { return *pTraits; }

    VM& GetVM() const;
    BuiltinTraitsType GetTraitsType() const;

private:
    SPtr<Traits> pTraits;
    unsigned char unknown030[0x10];
};

// the library defines these after the traits class
// src: PDB 1.10.155 (function name)
inline BuiltinTraitsType Object::GetTraitsType() const
{
    return GetTraits().GetTraitsType();
}

// src: PDB 1.10.155 (function name)
inline VM& Object::GetVM() const
{
    return GetTraits().GetVM();
}

// src: PDB 1.10.155 (class, base)
class Instance : public Object
{
};

// src: PDB 1.10.155 (class, member CurrentDomain, the ErrorID enumerator, Error with its members and constructor,
// IsOfType, ThrowArgumentError, GetCurrentAppDomain); the members before CurrentDomain are one gap
class VM
{
public:
    enum ErrorID
    {
        eInvalidEnumError = 2008
    };

    class Error
    {
    public:
        Error(ErrorID, VM&);

    private:
        ErrorID ID;
        ASString Message;
    };

    bool IsOfType(const Value&, const char*, VMAppDomain&);

    void ThrowArgumentError(const Error&);   // VM::ThrowArgumentError (src: PDB 1.10.155)

    VMAppDomain& GetCurrentAppDomain() const { return *CurrentDomain; }

private:
    unsigned char unknown000[0x1a0];
    SPtr<VMAppDomain> CurrentDomain;
};

namespace Impl
{
// src: PDB 1.10.155 (class, member Length, At, GetSize); the members after the length are left out
class SparseArray
{
public:
    const Value& At(unsigned __int64 position) const;
    unsigned __int64 GetSize() const { return Length; }

private:
    unsigned __int64 Length;
};
}

namespace Instances
{
namespace fl
{
// src: PDB 1.10.155 (class, base)
class Object : public Instance
{
};

// src: PDB 1.10.155 (class, base, member SA, At, GetSize); the library forces both accessors inline
class Array : public Object
{
public:
    __forceinline const Value& At(unsigned __int64 position) const { return SA.At(position); }
    __forceinline unsigned __int64 GetSize() const { return SA.GetSize(); }

private:
    Impl::SparseArray SA;
};
}

namespace fl_geom
{
// src: PDB 1.10.155 (class, base, GetMatrix)
class Matrix : public fl::Object
{
public:
    Render::Matrix2x4<double> GetMatrix() const;
};
}

namespace fl_display
{
// src: PDB 1.10.155 (class, base, AcquirePath, CreateGradientHelper); its members are left out
class Graphics : public fl::Object
{
protected:
    void AcquirePath(bool);
    void CreateGradientHelper(unsigned int argc, const Value* const argv, Render::ComplexFill* complexFill);
};

// src: PC_PDB_2019 0x14224f7a0
// ActionScript's gradient fill set-up, shared by beginGradientFill and lineGradientStyle: the type ("linear" or
// "radial"), the colors, alphas and ratios arrays, then the optional matrix, spread method, interpolation method and
// focal point ratio. It builds the fill's gradient data from the global heap, one record per color, and sets the
// fill's image matrix to the inverse of the gradient box in twips over the 32768-unit gradient square.
void Graphics::CreateGradientHelper(unsigned int argc, const Value* const argv, Render::ComplexFill* complexFill)
{
    if (argc < 4)
        return;
    // the type: a String
    ASString fillKind(argv[0].AsString());
    if (fillKind != "linear" && fillKind != "radial")
    {
        GetVM().ThrowArgumentError(VM::Error(VM::eInvalidEnumError, GetVM()));
        return;
    }
    // the colors: an Array
    if (!argv[1].IsObject() ||
        argv[1].GetObjectA()->GetTraitsType() != Traits_Array ||
        argv[1].GetObjectA()->GetTraits().IsClassTraits())
        return;
    Instances::fl::Array* colorList = static_cast<Instances::fl::Array*>(argv[1].GetObjectA());
    // the alphas: an Array
    if (!argv[2].IsObject() ||
        argv[2].GetObjectA()->GetTraitsType() != Traits_Array ||
        argv[2].GetObjectA()->GetTraits().IsClassTraits())
        return;
    Instances::fl::Array* alphaList = static_cast<Instances::fl::Array*>(argv[2].GetObjectA());
    // the ratios: an Array
    if (!argv[3].IsObject() ||
        argv[3].GetObjectA()->GetTraitsType() != Traits_Array ||
        argv[3].GetObjectA()->GetTraits().IsClassTraits())
        return;
    Instances::fl::Array* ratioList = static_cast<Instances::fl::Array*>(argv[3].GetObjectA());
    // the matrix: a Matrix, else the identity
    Render::Matrix2x4<double> matrix;
    if (argc > 4 && GetVM().IsOfType(argv[4], "flash.geom.Matrix", GetVM().GetCurrentAppDomain()))
    {
        matrix = static_cast<Instances::fl_geom::Matrix*>(argv[4].GetObjectA())->GetMatrix();
    }

    bool useLinearRGB = false;
    float focalRatio = 0;
    if (argc > 5)
    {
        // the spread method: a String, read and not used
        ASString spreadName(argv[5].AsString());
        if (argc > 6)
        {
            // the interpolation method: a String
            useLinearRGB = argv[6].AsString() == "linearRGB";
            if (argc > 7)
            {
                // the focal point ratio: a Number, kept within -1 and 1
                focalRatio = (float)argv[7].AsNumber();
                if (NumberUtil::IsNaN(focalRatio))
                    focalRatio = 0;
                else if (focalRatio < -1) focalRatio = -1;
                else if (focalRatio > 1) focalRatio = 1;
            }
        }
    }

    // the gradient itself
    Render::GradientType gradientKind = Render::GradientLinear;
    if (fillKind == "radial")
    {
        gradientKind = Render::GradientRadial;
        if (focalRatio != 0)
            gradientKind = Render::GradientFocalPoint;
    }
    // from the global heap: the gradient data is a key in the resource library
    complexFill->pGradient = *new Render::GradientData(gradientKind, (unsigned short)colorList->GetSize(), useLinearRGB);

    if (complexFill->pGradient)
    {
        complexFill->pGradient->SetFocalRatio(focalRatio);

        for (unsigned __int64 index = 0; index < colorList->GetSize(); index++)
        {
            unsigned long color;
            colorList->At(index).Convert2UInt32(color).DoNotCheck();
            unsigned int packed = (unsigned int)(color | 0xFF000000);

            double a;
            alphaList->At(index).Convert2Number(a).DoNotCheck();
            unsigned int alphaBits = Alg::Clamp<unsigned int>((unsigned int)(a * 255.0), 0, 255);
            packed &= 0xFFFFFF;
            packed |= alphaBits << 24;

            double r;
            ratioList->At(index).Convert2Number(r).DoNotCheck();
            float ratioValue = (float)r;
            ratioValue = Alg::Clamp(ratioValue, 0.0f, 255.0f);

            Render::GradientRecord& entry = complexFill->pGradient->At(static_cast<unsigned int>(index));
            entry.Ratio = (unsigned char)ratioValue;
            entry.ColorV = packed;
        }

        AcquirePath(true);
        Render::Matrix2x4<float> matF;
        matF.Sx() = (float)matrix.Sx();
        matF.Shy() = (float)matrix.Shy();
        matF.Shx() = (float)matrix.Shx();
        matF.Sy() = (float)matrix.Sy();
        matF.Tx() = (float)Render::PixelsToTwips(matrix.Tx());
        matF.Ty() = (float)Render::PixelsToTwips(matrix.Ty());
        complexFill->ImageMatrix.SetIdentity();

        if (gradientKind == Render::GradientLinear)
        {
            complexFill->ImageMatrix.AppendScaling(1.0f / 32768.F);
            complexFill->ImageMatrix.AppendTranslation(0.5F, 0.F);
        }
        else
        {
            complexFill->ImageMatrix.AppendScaling(1.0f / 32768.F);
            complexFill->ImageMatrix.AppendTranslation(0.5F, 0.5F);
            // the gradient square is 32768 units on a side, centred on the origin
        }
        complexFill->ImageMatrix.Prepend(matF.GetInverse());
    }
}
}
}
}
}
}
