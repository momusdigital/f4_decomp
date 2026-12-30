#include "f4_common.h"
#define BSTARRAY_SPECIAL_MEMBERS
#include "BSTArray.h"
#include "Setting.h"
#include <intrin.h>
#include <memory>
#include <new>
#include "BSTEventSink.h"
#include "types/HUDModeInitParams.h"
#include "types/ApplyColorUpdateEvent.h"

extern SettingT<INISettingCollection> HUDNamespace_iMaxExplosiveIndicators;   // iMaxExplosiveIndicators:Interface

extern char MemoryManager_Instance_cbuffer[];          // cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void* Allocate(size_t uiSize, unsigned int uiAlignment, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

// The game's global new: its heap, no failure check (same body as the game's own copy at 0x1400030d0).
inline void* __cdecl operator new(size_t uiSize)
{
    return MemoryManager::GetSingleton().Allocate(uiSize, 0, false);
}

namespace BSStringPool { class Entry; }

class BSFixedStringCS
{
public:
    BSFixedStringCS();
    ~BSFixedStringCS();
    BSFixedStringCS& operator<<(const char* apString);

private:
    BSStringPool::Entry* pData;
};

namespace Scaleform {

class MemoryHeap
{
public:
    virtual void UnknownVirtual00();  // placeholder slots, not used here
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58();
    virtual void Free(void* p);
};

namespace Memory {
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;  // the global Scaleform heap
}

class String
{
public:
    struct DataDesc
    {
        void Release()
        {
            if (_InterlockedDecrement(&RefCount) == 0)
                Memory::Scaleform_Memory_pGlobalHeap->Free(this);
        }

        unsigned __int64         Size;      // the top bit is a flag
        volatile long RefCount;
    };

    ~String() { GetData()->Release(); }

    DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(uiDataBits & ~static_cast<unsigned __int64>(3)); }

private:
    unsigned __int64 uiDataBits;   // data pointer, heap type in the low two bits
};

// Same loop as the game's copy for MemberValue (0x140a08eb0): last element first.
template<class T>
struct ConstructorCPP
{
    static void DestructArray(T* apObjects, unsigned __int64 auiCount)
    {
        T* pObject = apObjects + auiCount - 1;
        for (unsigned __int64 i = 0; i < auiCount; ++i, --pObject)
            pObject->~T();
    }
};

struct ArrayDefaultPolicy { unsigned __int64 uiCapacity; };

template<class T>
class ArrayLH
{
public:
    ~ArrayLH()
    {
        ConstructorCPP<T>::DestructArray(Data, Size);
        if (Data)
            Memory::Scaleform_Memory_pGlobalHeap->Free(Data);
    }

    T*                 Data;
    unsigned __int64              Size;
    ArrayDefaultPolicy kPolicy;
};

namespace Render {
template<class T> class Matrix3x4 { public: T M[3][4]; };   // the real matrix storage; class name is a guess
template<class T> class __declspec(align(16)) Matrix4x4 { public: T M[4][4]; };   // the real matrix storage; 16-byte aligned (DisplayInfo is 0xe0 bytes)
}

namespace GFx {

class Value
{
public:
    enum ValueType { TypeUndefined = 0, ManagedFlag = 0x40 };

    class ObjectInterface
    {
    public:
        void ObjectRelease(Value* apValue, void* apData);
    };

    // The display properties sent with SetDisplayInfo; only the fields with their bit in usSetFlags are applied.
    class DisplayInfo
    {
    public:
        // Bits of usSetFlags, one per field (names are guesses).
        enum
        {
            FlagPosX = 0x1,
            FlagPosY = 0x2,
            FlagRotation = 0x4,
            FlagAlpha = 0x20,
            FlagVisible = 0x40
        };

        double dPosX;                           // name is a guess
        double dPosY;                           // name is a guess
        double dRotation;                       // name is a guess
        double dUnknown18;                      // meaning unknown
        double dUnknown20;                      // meaning unknown
        double dAlpha;                          // percent; name is a guess
        double dUnknown30;                      // meaning unknown
        double dUnknown38;                      // meaning unknown
        double dUnknown40;                      // meaning unknown
        double dUnknown48;                      // meaning unknown
        double dFieldOfView;                    // written by SetFOV
        double dUnknown58;                      // meaning unknown
        Render::Matrix3x4<float> kViewMatrix;   // name is a guess; identity in DisplayObjectInit()
        Render::Matrix4x4<float> kProjectionMatrix;  // written by SetProjectionMatrix3D
        unsigned int uiUnknownD0;               // meaning unknown
        unsigned short usSetFlags;              // name is a guess; tested by IsFlagSet
        bool bVisible;                          // name is a guess
    };

    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = TypeUndefined;
    }

protected:
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

private:
    bool IsManagedValue() const { return (Type & ManagedFlag) != 0; }
    union ValueUnion { void* pData; };

    ObjectInterface*  pObjectInterface;
    ValueType         Type;
    ValueUnion        mValue;
    unsigned __int64  DataAux;
};

// One named initial member value for AttachMovie (game destructor 0x140a08610).
struct MemberValue
{
    String sName;   // name is a guess
    Value  kValue;  // name is a guess
};

}  // namespace GFx
}  // namespace Scaleform

class BSGFxObject
{
public:
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
};

class BSGFxDisplayObject : public BSGFxObject
{
public:
    // How a child clip is attached (read by CreateChildDisplayObject, 0x14210d4d0).
    struct DisplayObjectInit
    {
        DisplayObjectInit();

        Scaleform::GFx::Value::DisplayInfo DisplayInfo;   // name is a guess
        BSFixedStringCS SymbolName;                       // AttachMovie symbol; name is a guess
        BSFixedStringCS InstanceName;                     // AttachMovie instance name; name is a guess
        int iDepth;                                       // AttachMovie depth; name is a guess
        Scaleform::ArrayLH<Scaleform::GFx::MemberValue> InitialMembers;  // AttachMovie initial members; name is a guess
    };

    virtual ~BSGFxDisplayObject();

    // Builds a child of this clip, keeps it in arChildren and returns it.
    template<class ArrayT, class InitT>
    typename ArrayT::value_type::element_type& AddChild(ArrayT& arChildren, const InitT& arInit)
    {
        typedef typename ArrayT::value_type::element_type ChildT;
        arChildren.Add(new ChildT(*this, arInit));
        return *arChildren[arChildren.size - 1];
    }

    BSGFxDisplayObject* pParentDisplayObject;
    uint64_t InitialState;   // BSGFxDisplayObject::InitialDisplayState, layout unknown
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef T value_type;
    typedef BSTArrayAllocatorFunctor<Allocator> Functor;

    explicit BSTArray(uint32_t auiReserve)
    {
        InitialReserve(Functor(this), auiReserve, sizeof(T));
    }
    ~BSTArray();

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }

    template<class U>
    uint32_t Add(U&& aItem)
    {
        uint32_t uiIndex = AddUninitialized(Functor(this), this->capacity, sizeof(T));
        if (uiIndex != uint32_t(-1))
            new (static_cast<T*>(this->data) + uiIndex) T(std::forward<U>(aItem));
        return uiIndex;
    }
};


class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent>
{
public:
    BSGFxShaderFXTarget(BSGFxDisplayObject& arParent, const DisplayObjectInit& arInit);

    uint64_t ShaderFX;           // UIShaderColors (+0x58, 56 bytes), layout unknown
    uint64_t uiUnknown60;        // rest of ShaderFX, meaning unknown
    uint64_t uiUnknown68;        // rest of ShaderFX, meaning unknown
    uint64_t uiUnknown70;        // rest of ShaderFX, meaning unknown
    uint64_t uiUnknown78;        // rest of ShaderFX, meaning unknown
    uint64_t uiUnknown80;        // rest of ShaderFX, meaning unknown
    uint64_t uiUnknown88;        // rest of ShaderFX, meaning unknown
    BSTArray<BSGFxShaderFXTarget*> ShaderFXObjectsA;
    int eHUDColorType;
    int eBackgroundColorType;
};

const HUDModeInitParams& nsHUDModes_QExplosiveIndicatorsModesA();   // nsHUDModes::QExplosiveAmmoTextModesA

class HUDComponentBase : public BSGFxShaderFXTarget
{
public:
    HUDComponentBase(const Scaleform::GFx::Value& arFlashObject, const char* apMemberName, const HUDModeInitParams& arModes);

protected:
    void SetDisplayWarningColor(bool abWarning);

public:
    uint64_t uiUnknownB0;   // meaning unknown
    uint64_t uiUnknownB8;   // meaning unknown
    uint64_t uiUnknownC0;   // meaning unknown
    uint64_t uiUnknownC8;   // meaning unknown
    uint64_t uiUnknownD0;   // meaning unknown
    uint64_t uiUnknownD8;   // meaning unknown
    uint64_t uiUnknownE0;   // meaning unknown
    uint64_t uiUnknownE8;   // meaning unknown
    uint64_t uiUnknownF0;   // meaning unknown
};

// HUDComponentBase::DisableWidgetDisplay: two overloads, not bound in the symbol map.
void HUDComponentBase_EnableWidgetDisplay(HUDComponentBase* component);

class FlashExplosiveIndicators : public HUDComponentBase
{
public:
    class SingleExplosiveIndicator : public BSGFxShaderFXTarget
    {
    public:
        SingleExplosiveIndicator(BSGFxDisplayObject& arParent, const DisplayObjectInit& arInit);

        BSGFxDisplayObject GrenadeIcon_mc;   // named from the Flash member it wraps
        BSGFxDisplayObject CarIcon_mc;       // named from the Flash member it wraps
        BSGFxDisplayObject MineIcon_mc;      // named from the Flash member it wraps
        BSGFxDisplayObject Arrow_mc;         // named from the Flash member it wraps
    };

    FlashExplosiveIndicators(const Scaleform::GFx::Value& arFlashObject, const char* apMemberName);
    virtual ~FlashExplosiveIndicators();

private:
    BSTArray<std::unique_ptr<SingleExplosiveIndicator>, BSTArrayHeapAllocator> ExplosiveIndicatorsA;
};

// src: PC_PDB_2019 0x140b34ca0
FlashExplosiveIndicators::FlashExplosiveIndicators(const Scaleform::GFx::Value& arFlashObject, const char* apMemberName)
    : HUDComponentBase(arFlashObject, apMemberName, nsHUDModes_QExplosiveIndicatorsModesA()),
      ExplosiveIndicatorsA(HUDNamespace_iMaxExplosiveIndicators.uValue.u)
{
    HUDComponentBase_EnableWidgetDisplay(this);
    SetDisplayWarningColor(true);

    DisplayObjectInit SubObjectsInit;
    SubObjectsInit.SymbolName << "ExplosiveIndicator";
    SubObjectsInit.DisplayInfo.usSetFlags |= Scaleform::GFx::Value::DisplayInfo::FlagAlpha;
    SubObjectsInit.DisplayInfo.dAlpha = 100.0;
    SubObjectsInit.DisplayInfo.usSetFlags |= Scaleform::GFx::Value::DisplayInfo::FlagVisible;
    SubObjectsInit.DisplayInfo.bVisible = false;
    SubObjectsInit.DisplayInfo.usSetFlags |= Scaleform::GFx::Value::DisplayInfo::FlagRotation;
    SubObjectsInit.DisplayInfo.dRotation = 0.0;
    SubObjectsInit.DisplayInfo.usSetFlags |= Scaleform::GFx::Value::DisplayInfo::FlagPosX;
    SubObjectsInit.DisplayInfo.dPosX = 0.0;
    SubObjectsInit.DisplayInfo.usSetFlags |= Scaleform::GFx::Value::DisplayInfo::FlagPosY;
    SubObjectsInit.DisplayInfo.dPosY = 0.0;
    for (uint32_t i = 0; i < HUDNamespace_iMaxExplosiveIndicators.uValue.u; ++i)
        ShaderFXObjectsA.Add(&AddChild(ExplosiveIndicatorsA, SubObjectsInit));
}
