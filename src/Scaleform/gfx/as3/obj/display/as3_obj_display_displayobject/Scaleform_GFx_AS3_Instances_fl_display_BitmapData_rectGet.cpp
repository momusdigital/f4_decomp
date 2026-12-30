#include "f4_common.h"

namespace Scaleform {

typedef double Double;
typedef int SInt32;
typedef unsigned int UInt32;

namespace Alg {

// Rounds to the nearest integer, halves away from zero.
inline SInt32 IRound(Double v)
{
    return (v > 0.0) ? SInt32(v + 0.5) : SInt32(v - 0.5);
}

}

namespace GFx {
namespace AS3 {

class Object;
class VM;

template <class T>
class SPtr
{
public:
    T* pObject;
};

class Value
{
public:
    typedef Double Number;

    enum KindType
    {
        kUndefined = 0,
        kNumber = 4,
        kThunk = 9
    };

    enum
    {
        kKindMask = 0x1F,
        kWeakRef = 0x200
    };

    union V1U
    {
        Number VNumber;
        void* VPtr;
    };

    union V2U
    {
        void* VPtr;
    };

    struct VU
    {
        V1U _1;
        V2U _2;

        VU() {}
        VU(Number v) { _1.VNumber = v; }
    };

    Value() : Flags(kUndefined), Bonus(0) {}
    ~Value() { Release(); }

    void SetKind(KindType k) { Flags = (Flags & ~kKindMask) | k; }
    void SetNumber(Number v)
    {
        Release();
        value = VU(v);
        SetKind(kNumber);
    }

    KindType GetKind() const { return (KindType)(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kThunk; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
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

private:
    void ReleaseWeakRef();
    void ReleaseInternal();

    UInt32 Flags;
    void* Bonus;    // weak proxy
    VU value;
};

namespace Instances {
namespace fl { class Namespace; class GlobalObject; class GlobalObjectCPP; }
namespace fl_geom { class Rectangle; }
}

namespace InstanceTraits {
class Traits;
class Function;
namespace fl { class GlobalObject; }
}

namespace ClassTraits {
class ClassClass;
class Function;
namespace fl { class Object; class Namespace; class Boolean; class Number; class int_; class uint; class String; class Array; class QName; class Catch; class Domain; }
namespace fl_vec { class Vector; class Vector_int; class Vector_uint; class Vector_double; class Vector_String; }
namespace fl_system { class ApplicationDomain; }
}

template<int Stat>
class RefCountBaseGC
{
public:
    virtual ~RefCountBaseGC();

private:
    uintptr_t CollectorAndFlags; // Tagged collector pointer.
    RefCountBaseGC* Next;
    RefCountBaseGC* Prev;
    unsigned RefCount; // Count and collector flags share this word.
};

typedef RefCountBaseGC<328> GASRefCountBase;

class Slots
{
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
};

class Class;

class Traits : public GASRefCountBase, public Slots
{
public:
    VM& GetVM() const { return *pVM; }

private:
    uint64_t FirstOwnSlotInd;
    uint64_t FixedValueSlotNumber;
    UInt32 MemSize;
    __int64 Flags;
    int TraitsType;
    VM* pVM;
};

class Object : public GASRefCountBase
{
public:
    Traits& GetTraits() const { return *pTraits.pObject; }
    VM& GetVM() const { return GetTraits().GetVM(); }

private:
    SPtr<Traits> pTraits;
    void* DynAttrs;          // a HashLH: one pointer
    void* pUserDataHolder;
};

class Class : public Object
{
};

class MemoryHeap;
struct ArrayDefaultPolicy { uint64_t Capacity; };

template<class T, int Stat, class Policy>
class ArrayLH_POD
{
    T* Data;
    uint64_t Size;
    Policy SizePolicy;
};

template<class T, int Stat, class Policy>
class ArrayLH : public ArrayLH_POD<T, Stat, Policy> {};

template<class T, int Stat, class Policy>
class ArrayDH : public ArrayLH_POD<T, Stat, Policy>
{
    MemoryHeap* pHeap;
};

template<class T, int Stat> struct AllocatorPagedCC {};
template<class T, int Shift, int Increment, int Stat>
class ArrayPagedCC
{
    AllocatorPagedCC<T, Stat> Allocator;
    uint64_t Size;
    uint64_t NumPages;
    uint64_t MaxPages;
    T** Pages;
    T DefaultValue;
};

class VMAbcFile;
class VMAppDomain;
class StringManager;
class FlashUI;
class ASRefCountCollector;
class XMLSupport;

class ValueStack
{
    struct Page;
    Value* Top;
    Value* Base;
    Page* CurrentPage;
    Page* uiUnknown18; // meaning unknown
};

class ValueRegisterFile
{
    struct Page;
    unsigned short Size;
    Value* Registers;
    unsigned uiUnknown10; // meaning unknown
    Page* CurrentPage;
    Page* uiUnknown20; // meaning unknown
};

class CallFrame
{
    bool uiUnknown00; // meaning unknown
    bool uiUnknown01; // meaning unknown
    uint64_t SavedScopeSize;
    uint64_t uiUnknown10; // meaning unknown
    ValueRegisterFile* Registers;
    MemoryHeap* Heap;
    VMAbcFile* File;
    int MethodBodyIndex;
    const ArrayDH<Value, 2, ArrayDefaultPolicy>* SavedScope;
    uintptr_t uiUnknown40; // meaning unknown
    ArrayDH<Value, 2, ArrayDefaultPolicy>* ScopeStack;
    Value* SavedTop;
    void* uiUnknown58; // meaning unknown
    Value* SavedBase;
    Value Invoker;
};

class VM
{
public:
    virtual ~VM();

private:
    struct GCGuard { ASRefCountCollector* Collector; };
    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager& StringManagerRef;
    GCGuard GC;
    FlashUI& UI;
    int InInitializer;
    MemoryHeap* MHeap;
    SPtr<XMLSupport> XMLSupport_;
    ValueStack OpStack;
    ValueRegisterFile RegisterFile;
    ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStack;
    bool HandleException;
    Value ExceptionObj;
    ArrayLH<Instances::fl::GlobalObject*, 2, ArrayDefaultPolicy> GlobalObjects;
    ArrayPagedCC<CallFrame, 6, 64, 329> CallStack;
    SPtr<VMAppDomain> SystemDomain;
    SPtr<VMAppDomain> CurrentDomain;
    SPtr<Instances::fl::Namespace> PublicNamespace;
    SPtr<Instances::fl::Namespace> AS3Namespace;
    SPtr<Instances::fl::Namespace> VectorNamespace;
    SPtr<Instances::fl::Namespace> ProxyNamespace;
    SPtr<Instances::fl::Namespace> XMLNamespace;
    SPtr<ClassTraits::ClassClass> TraitsClassClass;
    SPtr<ClassTraits::fl::Object> TraitsObject;
    SPtr<ClassTraits::fl::Namespace> TraitsNamespace;
    SPtr<ClassTraits::Function> TraitsFunction;
    SPtr<ClassTraits::fl::Boolean> TraitsBoolean;
    SPtr<ClassTraits::fl::Number> TraitsNumber;
    SPtr<ClassTraits::fl::int_> TraitsInt;
    SPtr<ClassTraits::fl::uint> TraitsUint;
    SPtr<ClassTraits::fl::String> TraitsString;
    SPtr<ClassTraits::fl::Array> TraitsArray;
    SPtr<ClassTraits::fl::QName> TraitsQName;
    SPtr<ClassTraits::fl::Catch> TraitsCatch;
    SPtr<ClassTraits::fl_vec::Vector> TraitsVector;
    SPtr<ClassTraits::fl_vec::Vector_int> TraitsVector_int;
    SPtr<ClassTraits::fl_vec::Vector_uint> TraitsVector_uint;
    SPtr<ClassTraits::fl_vec::Vector_double> TraitsVector_Number;
    SPtr<ClassTraits::fl_vec::Vector_String> TraitsVector_String;
    SPtr<ClassTraits::fl_system::ApplicationDomain> TraitsApplicationDomain;
    SPtr<ClassTraits::fl::Domain> TraitsDomain;
    SPtr<InstanceTraits::Traits> TraitsNull;
    SPtr<InstanceTraits::Traits> TraitsVoid;
    SPtr<InstanceTraits::Function> NoFunctionTraits;
    SPtr<Instances::fl::Namespace> DefXMLNamespace;
    SPtr<InstanceTraits::fl::GlobalObject> TraitaGlobalObject;
    SPtr<Instances::fl::GlobalObjectCPP> GlobalObject;
    Value GlobalObjectValue;
    ArrayLH_POD<VMAbcFile*, 329, ArrayDefaultPolicy> VMAbcFilesWeak;
};

class ASVM : public VM
{
public:
    // guessed name: public wrapper of the private _constructInstance
    template <class T>
    bool ConstructInstance(SPtr<T>& result, Object* _class, unsigned argc, const Value* argv)
    {
        return _constructInstance(reinterpret_cast<SPtr<Object>&>(result), _class, argc, argv);
    }

private:
    bool _constructInstance(SPtr<Object>& result, Object* _class, unsigned argc, const Value* argv);

public:
    uint64_t uiUnknown2D0;   // meaning unknown
    uint64_t uiUnknown2D8;   // meaning unknown
    uint64_t uiUnknown2E0;   // meaning unknown
    uint64_t uiUnknown2E8;   // meaning unknown
    uint64_t uiUnknown2F0;   // meaning unknown
    uint64_t uiUnknown2F8;   // meaning unknown
    uint64_t uiUnknown300;   // meaning unknown
    uint64_t uiUnknown308;   // meaning unknown
    uint64_t uiUnknown310;   // meaning unknown
    uint64_t uiUnknown318;   // meaning unknown
    uint64_t uiUnknown320;   // meaning unknown
    uint64_t uiUnknown328;   // meaning unknown
    uint64_t uiUnknown330;   // meaning unknown
    uint64_t uiUnknown338;   // meaning unknown
    uint64_t uiUnknown340;   // meaning unknown
    uint64_t uiUnknown348;   // meaning unknown
    uint64_t uiUnknown350;   // meaning unknown
    uint64_t uiUnknown358;   // meaning unknown
    uint64_t uiUnknown360;   // meaning unknown
    uint64_t uiUnknown368;   // meaning unknown
    uint64_t uiUnknown370;   // meaning unknown
    uint64_t uiUnknown378;   // meaning unknown
    uint64_t uiUnknown380;   // meaning unknown
    uint64_t uiUnknown388;   // meaning unknown
    uint64_t uiUnknown390;   // meaning unknown
    SPtr<Class> RectangleClass;    // guessed name: the class used to build fl_geom::Rectangle
};

namespace Instances {

namespace fl {
class Object : public AS3::Object
{
};
}

namespace fl_display {

class BitmapData : public fl::Object
{
public:
    void rectGet(SPtr<fl_geom::Rectangle>& result);

    void* pImageResource;
    void* pImage;
    void* pDefImpl;
    UInt32 Width;
    UInt32 Height;
};

// src: PC_PDB_2019 0x142261d50
void BitmapData::rectGet(SPtr<fl_geom::Rectangle>& result)
{
    Value argv[4];
    argv[0].SetNumber(Alg::IRound(0));
    argv[1].SetNumber(Alg::IRound(0));
    argv[2].SetNumber(Alg::IRound(Width));
    argv[3].SetNumber(Alg::IRound(Height));
    ASVM& vm = static_cast<ASVM&>(GetVM());
    vm.ConstructInstance(result, vm.RectangleClass.pObject, 4, argv);
}

}
}
}
}
}
