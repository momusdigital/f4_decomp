#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSTEventSink.h"
#include "MemoryManager.h"
#include "Setting.h"
#include <intrin.h>
#include <memory>
#include <new>

// src: PC_PDB_2019 0x140b35430 (function name, parameter names arFlashObject and apMemberName, the local SubObjectsInit)
// src: PDB 1.10.155 (class, struct, union, enumeration, enumerator, member, method and template argument names and the layouts of
// the stand-in types)

// The engine's global allocation, through its memory manager
// src: PC_PDB_2019 0x1400030d0 (the parameter aSize)
inline void* operator new(size_t aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PC_PDB_2019 0x140003110 (the parameter apPtr)
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

namespace Scaleform
{
struct AllocInfo;
class SysAllocPaged;

// src: PDB 1.10.155 (struct, the intrusive list node base of the heap; its two link unions are one gap)
template <class Owner>
struct ListNode
{
    unsigned char unknown000[0x10];
};

// src: PDB 1.10.155 (class, base and its slots up to Free)
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc;
    struct LimitHandler;
    virtual ~MemoryHeap();
    virtual void CreateArena(size_t, SysAllocPaged*) = 0;
    virtual void DestroyArena(size_t) = 0;
    virtual bool ArenaIsEmpty(size_t) = 0;
    virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&) = 0;
    virtual void SetLimitHandler(LimitHandler*) = 0;
    virtual void SetLimit(size_t) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(size_t, const AllocInfo* = 0) = 0;
    virtual void* Alloc(size_t, size_t, const AllocInfo* = 0) = 0;
    virtual void* Realloc(void*, size_t) = 0;
    virtual void Free(void*) = 0;
};

extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap (src: PDB 1.10.155; no map name)

// src: PDB 1.10.155 (Free)
class Memory
{
public:
    static void Free(void* block) { DAT_146577eb0->Free(block); }
};

// src: PDB 1.10.155 (class template; its new and delete operators are left out)
template <int Tag>
class NewOverrideBase
{
};

// src: PDB 1.10.155 (struct, the base of the raw atomic operations)
struct AtomicOpsRawBase
{
};

// src: PDB 1.10.155 (struct, base, the four-byte exchange-add)
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    static long ExchangeAdd_NoSync(volatile long* target, long amount) { return _InterlockedExchangeAdd(target, amount); }
};

// src: PDB 1.10.155 (struct template, base)
template <class Ops4>
struct AtomicOpsRaw_DefImpl : public Ops4
{
};

// src: PDB 1.10.155 (struct template, the raw operations by size)
template <int Bytes>
struct AtomicOpsRaw;

// src: PDB 1.10.155 (struct, base)
template <>
struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
{
};

// src: PDB 1.10.155 (class template, the exchange-add through the union of the value and the raw word)
template <class Elem>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(Elem)> RawOps;
    union Overlay
    {
        Elem typed;
        long raw;
    };

public:
    static Elem ExchangeAdd_NoSync(volatile Elem* target, Elem amount)
    {
        Overlay cell;
        cell.typed = amount;
        cell.raw = RawOps::ExchangeAdd_NoSync(target, cell.raw);
        return cell.typed;
    }
};

// src: PDB 1.10.155 (class, the data pointer with the heap-type bits, the data union, the data descriptor and its release; the constructors are out of line)
class String
{
protected:
    struct DataDesc
    {
        size_t Size;
        volatile long RefCount;
        char Data[1];
        void Release()
        {
            if ((AtomicOps<long>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                Memory::Free(this);
        }
    };
    union
    {
        DataDesc* pData;
        unsigned __int64 HeapTypeBits;
    };
    // the data pointer without the heap-type bits, read and masked through the class's data union
    union DataDescUnion
    {
        DataDesc* pData;
        unsigned __int64 HeapTypeBits;
    };
    DataDesc* GetData() const
    {
        DataDescUnion bits;
        bits.pData = pData;
        bits.HeapTypeBits = bits.HeapTypeBits & ~static_cast<unsigned __int64>(3);
        return bits.pData;
    }

public:
    String();
    String(const char*, const char*, const char*);
    ~String() { GetData()->Release(); }
    const char* ToCStr() const { return GetData()->Data; }
};

// src: PDB 1.10.155 (struct, member Capacity)
struct ArrayDefaultPolicy
{
private:
    size_t Capacity;
};

// src: PDB 1.10.155 (class template, the global-heap array allocator: Free, which skips a null block)
template <int StatTag>
class AllocatorBaseGH
{
public:
    static void Free(void* block)
    {
        if (block)
            Memory::Free(block);
    }
};

// src: PDB 1.10.155 (class template, the construction and destruction of class elements: DestructArray, the last element first)
template <class Elem>
class ConstructorCPP
{
public:
    static void DestructArray(Elem* last, size_t howMany)
    {
        last += howMany - 1;
        for (size_t n = 0; n < howMany; ++n, --last)
            last->~Elem();
    }
};

// src: PDB 1.10.155 (struct template, bases)
template <class Elem, int StatTag>
struct AllocatorGH_CPP : AllocatorBaseGH<StatTag>, ConstructorCPP<Elem>
{
};

// src: PDB 1.10.155 (struct template, members Data, Size and Policy, the destructor)
template <class Elem, class AllocType, class PolicyType>
struct ArrayDataBase
{
    ~ArrayDataBase()
    {
        AllocType::DestructArray(Data, Size);
        AllocType::Free(Data);
    }

    Elem* Data;
    size_t Size;
    PolicyType Policy;
};

// src: PDB 1.10.155 (struct template, base)
template <class Elem, class AllocType, class PolicyType>
struct ArrayData : ArrayDataBase<Elem, AllocType, PolicyType>
{
};

// src: PDB 1.10.155 (class template, member Data)
template <class DataType>
class ArrayBase
{
protected:
    DataType Data;
};

// src: PDB 1.10.155 (class template, base; the statistics tag 2 is the default)
template <class Elem, int StatTag = 2, class PolicyType = ArrayDefaultPolicy>
class ArrayCPP : public ArrayBase<ArrayData<Elem, AllocatorGH_CPP<Elem, StatTag>, PolicyType> >
{
};

namespace Render
{
// src: PDB 1.10.155 (enumeration; only its first enumerator is written)
enum EdgeAAMode
{
    EdgeAA_Inherit = 0
};

// src: PDB 1.10.155 (class template, the matrix data)
template <class Num>
class Matrix3x4Data;

// src: PDB 1.10.155 (explicit specialization for float: the rows, aligned to 16 bytes)
template <>
class Matrix3x4Data<float>
{
public:
    __declspec(align(16)) float M[3][4];
};

// src: PDB 1.10.155 (class template, base)
template <class Num>
class Matrix3x4 : public Matrix3x4Data<Num>
{
};

// src: PDB 1.10.155 (class template, the matrix data)
template <class Num>
class Matrix4x4Data;

// src: PDB 1.10.155 (explicit specialization for float: the rows, aligned to 16 bytes)
template <>
class Matrix4x4Data<float>
{
public:
    __declspec(align(16)) float M[4][4];
};

// src: PDB 1.10.155 (class template, base)
template <class Num>
class Matrix4x4 : public Matrix4x4Data<Num>
{
};
}

namespace GFx
{
class MovieImpl;

// src: PDB 1.10.155 (class Value: the script value, its layout, the display properties and the members the code uses)
class Value
{
public:
    // src: PDB 1.10.155 (class, its layout, the setters the code uses and the flag setter); the library forces each of these inline
    class DisplayInfo
    {
    public:
        enum Flags
        {
            V_x = 0x01,
            V_y = 0x02,
            V_rotation = 0x04,
            V_alpha = 0x20,
            V_visible = 0x40
        };

        __forceinline void SetX(double adX)
        {
            SetFlags(V_x);
            X = adX;
        }
        __forceinline void SetY(double adY)
        {
            SetFlags(V_y);
            Y = adY;
        }
        __forceinline void SetRotation(double adDegrees)
        {
            SetFlags(V_rotation);
            Rotation = adDegrees;
        }
        __forceinline void SetAlpha(double adAlpha)
        {
            SetFlags(V_alpha);
            Alpha = adAlpha;
        }
        __forceinline void SetVisible(bool abVisible)
        {
            SetFlags(V_visible);
            Visible = abVisible;
        }

    private:
        double X;
        double Y;
        double Rotation;
        double XScale;
        double YScale;
        double Alpha;
        double Z;
        double XRotation;
        double YRotation;
        double ZScale;
        double FOV;
        Render::Matrix3x4<float> ViewMatrix3D;
        Render::Matrix4x4<float> ProjectionMatrix3D;
        Render::EdgeAAMode EdgeAAMode;
        unsigned short VarsSet;
        bool Visible;

        __forceinline void SetFlags(unsigned int auiFlags) { VarsSet |= auiFlags; }
    };

protected:
    enum ValueTypeControl
    {
        VTC_ManagedBit = 0x40
    };

    // src: PDB 1.10.155 (class, base, the virtual destructor, ObjectRelease and the owning movie)
    class ObjectInterface : public NewOverrideBase<327>
    {
        friend class MovieImpl;

    public:
        virtual ~ObjectInterface() {}
        void ObjectRelease(Value* apValue, void* apData);

    protected:
        MovieImpl* pMovieRoot;
    };

public:
    enum ValueType
    {
        VT_Undefined = 0x00
    };

    ~Value()
    {
        if (IsManagedValue()) ReleaseManagedValue();
        Type = VT_Undefined;
    }

protected:
    union ValueUnion
    {
        double NValue;
        void* pData;
    };

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    unsigned __int64 DataAux;

    __forceinline bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }
};

// src: PDB 1.10.155 (struct, members Key and mValue)
struct MemberValue
{
    String Key;
    Value mValue;
};

// src: PDB 1.10.155 (class, base)
class MemberValueSet : public ArrayCPP<MemberValue>
{
};
}
}

// The shared header BSFixedString.h declares no members yet: its destructor is written here.
namespace BSStringPool
{
class Entry;
}

// src: PDB 1.10.155 (class, member pData, the destructor and the assignment from a C string)
class BSFixedStringCS
{
public:
    ~BSFixedStringCS();
    BSFixedStringCS& operator<<(const char* apString);

private:
    BSStringPool::Entry* pData;
};

// src: PDB 1.10.155 (class template over the shared allocator and base: the element type, the constructor with a first
// capacity, the destructor, operator[], GetLast, the one-argument Add, Clear, AddUninitialized, ConstructItems,
// DestructItems and InitialReserve)
template <class Elem, class Store>
class BSTArray : protected Store, public BSTArrayBase
{
public:
    typedef Elem value_type;

    BSTArray(unsigned int auiCapacity) { InitialReserve(auiCapacity); }

    ~BSTArray() { Clear(true); }

    Elem& operator[](unsigned int auiIndex) { return static_cast<Elem*>(this->QBuffer())[auiIndex]; }

    Elem& GetLast() { return (*this)[size - 1]; }

    // the member template that builds the new element in place from one argument
    template <class NewItem>
    unsigned int Add(NewItem aArg)
    {
        const unsigned int uiIndex = AddUninitialized();
        if (uiIndex != 0xffffffff) ConstructItems(uiIndex, 1, aArg);
        return uiIndex;
    }

    void Clear(bool abFreeMemory)
    {
        if (this->QBuffer())
        {
            DestructItems(0, size);
            if (abFreeMemory) this->Deallocate();
            size = 0;
        }
    }

private:
    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<Store>(this), this->QAllocSize(), sizeof(Elem));
    }

    template <class NewItem>
    void ConstructItems(unsigned int auiFirst, unsigned int auiCount, NewItem aArg)
    {
        Elem* pItem = &(*this)[auiFirst];
        for (unsigned int uiDone = 0; uiDone < auiCount; ++uiDone)
        {
            new (pItem) Elem(aArg);
            ++pItem;
        }
    }

    void DestructItems(unsigned int auiFirst, unsigned int auiCount)
    {
        Elem* pItem = &(*this)[auiFirst];
        for (unsigned int uiDone = 0; uiDone < auiCount; ++uiDone)
        {
            pItem->~Elem();
            ++pItem;
        }
    }

    bool InitialReserve(unsigned int auiCapacity)
    {
        return BSTArrayBase::InitialReserve(BSTArrayAllocatorFunctor<Store>(this), auiCapacity, sizeof(Elem));
    }
};

// src: PDB 1.10.155 (enumeration)
enum POWER_ARMOR_HUD_VISIBILITY_RULE : int;

// src: PDB 1.10.155 (class, member ModeString)
class HUDModeType
{
private:
    BSFixedString ModeString;
};

// src: PDB 1.10.155 (class, members)
class HUDModes
{
private:
    BSTArray<HUDModeType, BSTArrayHeapAllocator> ValidHUDModesA;
    POWER_ARMOR_HUD_VISIBILITY_RULE ePowerArmorHUDVisibilityRule;
    bool bCanBeVisible;
};

// src: PDB 1.10.155 (struct; its members are left out)
struct HUDModeInitParams;

// src: PDB 1.10.155 (class, members)
class CountdownTimer
{
    unsigned __int64 StartTime;
    unsigned __int64 EndTime;
    bool IsActive;
};

// src: PDB 1.10.155 (class template, members)
template <class Num>
class NiRect
{
public:
    Num m_left;
    Num m_right;
    Num m_top;
    Num m_bottom;
};

// src: PDB 1.10.155 (class, members)
class NiColorA
{
public:
    float r;
    float g;
    float b;
    float a;
};

// src: PDB 1.10.155 (struct, members)
struct UIShaderColors
{
    NiRect<float> BackgroundQuad;
    NiColorA BackgroundColor;
    NiColorA ColorMultipliers;
    float ColorBrightness;
    int EnabledStates;
};

class BSGFxFunctionBase;
struct ApplyColorUpdateEvent;
enum HUDColorTypes : int;
enum BackgroundColorTypes : int;

// src: PDB 1.10.155 (class, member)
class UsesBSGFXFunctionHandler
{
private:
    BSTArray<std::unique_ptr<BSGFxFunctionBase>, BSTArrayHeapAllocator> pFunctionsA;
};

// src: PDB 1.10.155 (class, bases, GetMember)
class BSGFxObject : protected Scaleform::GFx::Value, public UsesBSGFXFunctionHandler
{
public:
    // src: PC_PDB_2019 0x1420f0dc0
    Scaleform::GFx::Value GetMember(const char* apMemberName) const;
};

// src: PDB 1.10.155 (class, base, the nested structs, the constructor from a value, the virtual destructor, the member
// template AddChild, members)
class BSGFxDisplayObject : public BSGFxObject
{
public:
    // src: PDB 1.10.155 (struct, members, the default constructor)
    struct DisplayObjectInit
    {
        // src: PC_PDB_2019 0x14210cf40
        DisplayObjectInit();

        Scaleform::GFx::Value::DisplayInfo initDisplayInfo;
        BSFixedStringCS symbolName;
        BSFixedStringCS instanceName;
        int depth;
        Scaleform::GFx::MemberValueSet initArgs;
    };

    // src: PC_PDB_2019 0x14210d1c0
    BSGFxDisplayObject(const Scaleform::GFx::Value& arFlashObject);
    // src: PC_PDB_2019 0x14210d590
    virtual ~BSGFxDisplayObject();

    // src: PC_PDB_2019 0x140b35e50 (the parameter names arArray and arInit); a child built from the init data, kept in
    // the array that owns it
    template <class ChildArray, class ChildInit>
    typename ChildArray::value_type::element_type& AddChild(ChildArray& arArray, const ChildInit& arInit)
    {
        arArray.Add(new typename ChildArray::value_type::element_type(*this, arInit));
        return *arArray.GetLast();
    }

private:
    BSGFxDisplayObject* const pParentDisplayObject;

    // src: PDB 1.10.155 (struct, members)
    struct InitialDisplayState
    {
        float OriginalWidth;
        float OriginalHeight;
    };

    InitialDisplayState InitialState;
};

// src: PDB 1.10.155 (class, bases, the constructor from a parent and init data, the virtual destructor, members)
class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent>
{
public:
    // src: PC_PDB_2019 0x1420f16d0
    virtual ~BSGFxShaderFXTarget();
    // src: PC_PDB_2019 0x1420f1ad0
    BSGFxShaderFXTarget(BSGFxDisplayObject& arParentObject, const BSGFxDisplayObject::DisplayObjectInit& arObjectInit);

private:
    UIShaderColors ShaderFX;

protected:
    BSTArray<BSGFxShaderFXTarget*, BSTArrayHeapAllocator> ShaderFXObjectsA;

private:
    HUDColorTypes eHUDColorType;
    BackgroundColorTypes eBackgroundColorType;
};

// src: PDB 1.10.155 (class, base, the constructor, EnableWidgetDisplay, SetDisplayWarningColor, members)
class HUDComponentBase : public BSGFxShaderFXTarget
{
public:
    // src: PC_PDB_2019 0x140a22a70
    HUDComponentBase(const Scaleform::GFx::Value& arFlashObject, const char* apMemberName, const HUDModeInitParams& arInitParams);
    // HUDComponentBase::EnableWidgetDisplay (src: PDB 1.10.155): the shared map has no name at this address.
    void FUN_140a22cc0();

    enum FADE_STATE : int;

protected:
    // src: PC_PDB_2019 0x140a22e20
    void SetDisplayWarningColor(bool abDisplayWarningColor);

private:
    CountdownTimer FadeOutTimer;
    HUDModes ValidHUDModes;
    float fFadePerSecond;
    FADE_STATE eFadeState;
    bool bFlashElementsRegistered;
    bool bWidgetDisplayEnabled;
    bool DisplayWarningColor;
};

namespace nsHUDModes
{
// nsHUDModes::QDirectionalHitIndicatorsModesA (src: PDB 1.10.155): the shared map has no name at this address.
const HUDModeInitParams& FUN_140a4f760();
}

// HUDNamespace::iMaxDirectionalHitIndicators (src: PDB 1.10.155), the most hit indicators shown at once: the shared map
// has no name for the setting, so it is bound by its address.
extern SettingT<INISettingCollection> DAT_14377dd18;

// src: PDB 1.10.155 (class, base, the nested class of one indicator, the constructor, member)
class FlashDirectionalHitIndicators : public HUDComponentBase
{
public:
    FlashDirectionalHitIndicators(const Scaleform::GFx::Value& arFlashObject, const char* apMemberName);

private:
    // src: PDB 1.10.155 (class, base, the constructor, member)
    class SingleDirectionalHitIndicator : public BSGFxShaderFXTarget
    {
    public:
        SingleDirectionalHitIndicator(BSGFxDisplayObject& arParentObject, const BSGFxDisplayObject::DisplayObjectInit& arObjectInit);

    private:
        BSGFxDisplayObject Arc_mc;
    };

    BSTArray<std::unique_ptr<SingleDirectionalHitIndicator>, BSTArrayHeapAllocator> DirectionalHitIndicatorsA;
};

// src: PC_PDB_2019 0x140b35430
FlashDirectionalHitIndicators::FlashDirectionalHitIndicators(const Scaleform::GFx::Value& arFlashObject, const char* apMemberName)
    : HUDComponentBase(arFlashObject, apMemberName, nsHUDModes::FUN_140a4f760()),
      DirectionalHitIndicatorsA(DAT_14377dd18.uValue.i)
{
    FUN_140a22cc0();
    SetDisplayWarningColor(true);

    // one display object per indicator, hidden and unturned at the origin until a hit shows it
    BSGFxDisplayObject::DisplayObjectInit SubObjectsInit;
    SubObjectsInit.symbolName << "DirectionalHitIndicator";
    SubObjectsInit.initDisplayInfo.SetAlpha(100.0);
    SubObjectsInit.initDisplayInfo.SetVisible(false);
    SubObjectsInit.initDisplayInfo.SetRotation(0.0);
    SubObjectsInit.initDisplayInfo.SetX(0.0);
    SubObjectsInit.initDisplayInfo.SetY(0.0);

    for (unsigned int uiIndicator = 0; uiIndicator < static_cast<unsigned int>(DAT_14377dd18.uValue.i); ++uiIndicator)
    {
        AddChild(DirectionalHitIndicatorsA, SubObjectsInit);
        ShaderFXObjectsA.Add(DirectionalHitIndicatorsA.GetLast().get());
    }
}

// src: PC_PDB_2019 0x140b358f0 (the parameter names arParentObject and arObjectInit)
// @f4-second-body 0x140b358f0
FlashDirectionalHitIndicators::SingleDirectionalHitIndicator::SingleDirectionalHitIndicator(BSGFxDisplayObject& arParentObject,
                                                                                            const BSGFxDisplayObject::DisplayObjectInit& arObjectInit)
    : BSGFxShaderFXTarget(arParentObject, arObjectInit), Arc_mc(GetMember("Arc_mc"))
{
}
