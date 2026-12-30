// src: Scaleform GFx 4.3.28, Src/Render/Render_HAL.cpp, HAL::PopBlendMode
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_Array.h, SF_Allocator.h, SF_RefCount.h
// src: PC_PDB_2019 0x1423336a0
#include "f4_common.h"

inline void* operator new(size_t, void* p) { return p; }
inline void operator delete(void*, void*) {}

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned char UByte;

class RefCountVImpl {
public:
    virtual ~RefCountVImpl();
    int RefCount;
    void AddRef();
    void Release();
};

template<class C> class Ptr
{
protected:
    C* pObject;
public:
    Ptr() : pObject(0) {}
    Ptr(const Ptr<C>& src)
    {
        if (src.pObject) src.pObject->AddRef();
        pObject = src.pObject;
    }
    ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    C* operator->() const { return pObject; }
};

template<class T> class ConstructorMov
{
public:
    static void Construct(void* p) { ::new(p) T; }
    static void ConstructArray(void* p, UPInt count)
    {
        UByte* pdata = (UByte*)p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

template<int SID> class AllocatorBaseLH {};

template<class T, int SID> struct AllocatorLH : AllocatorBaseLH<SID>, ConstructorMov<T> {};

template<int MinCapacity, int Granularity, bool NeverShrink>
struct ArrayConstPolicy
{
    UPInt Capacity;
};

template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);
    T*          Data;
    UPInt       Size;
    SizePolicy  Policy;
};

template<class T, class Allocator, class SizePolicy> struct ArrayData :
    ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;
    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
};

template<class T, int SID, class SizePolicy>
class ArrayLH
{
public:
    typedef ArrayData<T, AllocatorLH<T, SID>, SizePolicy> DataType;
    DataType Data;
    UPInt GetSize() const { return Data.Size; }
    T& At(UPInt index) { return Data.Data[index]; }
    T& Back() { return At(Data.Size - 1); }
    void PopBack(UPInt count = 1) { Data.Resize(Data.Size - count); }
};

typedef ArrayConstPolicy<0, 8, true> NeverShrinkPolicy;

namespace Render {

enum BlendMode { Blend_None, Blend_Normal };

class BlendPrimitive : public RefCountVImpl {
public:
    UPInt Pad10[8];
    BlendMode Mode;
    BlendMode GetBlendMode() const { return Mode; }
};

class RenderTarget {
public:
    virtual ~RenderTarget();
    virtual void AddRef();
    virtual void Release();
};

class HAL {
public:
    virtual ~HAL();
    UPInt Pad08;
    enum { HS_InDisplay = 0x8, HS_InRenderTarget = 0x10 };
    unsigned HALState;
    char Pad14[0x240 - 0x14];

    struct BlendStackEntry
    {
        Ptr<BlendPrimitive> pPrimitive;
        Ptr<RenderTarget>   pRenderTarget;
        Ptr<RenderTarget>   pLayerAlpha;
        bool                LayerAlphaCleared;
        bool                NoLayerParent;
    };
    typedef ArrayLH<BlendStackEntry, 2, NeverShrinkPolicy> BlendStackType;
    BlendStackType BlendModeStack;

    void applyBlendMode(BlendMode mode, bool sourceAc, bool forceAc);
    BlendMode getLastBlendModeOrDefault() const
    {
        if (BlendModeStack.GetSize() >= 1)
            return const_cast<BlendStackType&>(BlendModeStack).Back().pPrimitive->GetBlendMode();
        return Blend_Normal;
    }
    virtual void PopBlendMode();
};

void HAL::PopBlendMode()
{
    if (!(HALState & HS_InDisplay))
        return;

    BlendStackEntry e = BlendModeStack.Back();
    BlendModeStack.PopBack();

    applyBlendMode(getLastBlendModeOrDefault(), false, (HALState & HS_InRenderTarget) != 0);
}

}}
