#include "f4_common.h"

extern bool warned_Render_HAL;
extern bool warned_Render_HAL_2;

namespace Scaleform
{
typedef size_t UPInt;

class String
{
public:
    String(const char* data);
    String(const String& src);
    ~String();

    void* pData;
};

template <int MinCapacity = 0, int Granularity = 4, bool NeverShrink = false>
struct ArrayConstPolicy
{
    UPInt Capacity;
};

template <class T, int SID>
struct AllocatorLH
{
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData
{
    typedef T ValueType;

    void Resize(UPInt newSize);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class ArrayDataType>
class ArrayBase
{
public:
    UPInt GetSize() const { return Data.Size; }
    void Resize(UPInt newSize) { Data.Resize(newSize); }
    typename ArrayDataType::ValueType& operator[](UPInt index) { return Data.Data[index]; }
    const typename ArrayDataType::ValueType& operator[](UPInt index) const { return Data.Data[index]; }

    ArrayDataType Data;
};

template <class T, int SID = 2, class SizePolicy = ArrayConstPolicy<> >
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};

template <class T>
class Rect
{
public:
    Rect& operator=(const Rect& r)
    {
        SetRect(r.x1, r.y1, r.x2, r.y2);
        return *this;
    }

    void SetRect(T l, T t, T r, T b)
    {
        x1 = l;
        y1 = t;
        x2 = r;
        y2 = b;
    }

    T x1, y1, x2, y2;
};

void Scaleform_RefCountImpl_AddRef(void* object);
void Scaleform_RefCountImpl_Release(void* object);

template <class C>
class Ptr
{
public:
    Ptr& operator=(C* p)
    {
        if (p) {
            Scaleform_RefCountImpl_AddRef(p);
        }
        if (pObject) {
            Scaleform_RefCountImpl_Release(pObject);
        }
        pObject = p;
        return *this;
    }

    C* pObject;
};

namespace Render
{
class HMatrix
{
public:
    void* pHandle;
};

class MaskPrimitive
{
public:
    const HMatrix* GetMaskAreaMatrices() const { return &MaskAreas.Data.Data[0]; }
    UPInt GetMaskCount() const { return MaskAreas.Data.Size; }

    char pad00[0x18];
    struct
    {
        struct
        {
            HMatrix* Data;
            UPInt Size;
        } Data;
    } MaskAreas;  // 18
};

class RenderEvent
{
public:
    virtual ~RenderEvent();
    virtual void VirtualFunction01();
    virtual void Begin(String eventName);
    virtual void End();
};

enum DepthStencilMode
{
    DepthStencil_Invalid,
    DepthStencil_Disabled,
    DepthStencil_StencilClear,
    DepthStencil_StencilClearHigher,
    DepthStencil_StencilIncrementEqual,
    DepthStencil_StencilTestLessEqual,
    DepthStencil_DepthWrite,
    DepthStencil_DepthTestEqual,
    DepthStencil_Count
};

class HAL
{
public:
    enum EventType
    {
        Event_Mask = 6,
    };

    enum HALStateFlags
    {
        HS_InDisplay = 0x08,
        HS_ViewValid = 0x20,
        HS_DrawingMask = 0x40,
    };

    struct MaskStackEntry
    {
        Ptr<MaskPrimitive> pPrimitive;  // 00
        bool OldViewportValid;          // 08
        Rect<int> OldViewRect;          // 0C
    };

    virtual ~HAL();
    virtual void VirtualFunction01();
    virtual void VirtualFunction02();
    virtual void VirtualFunction03();
    virtual void VirtualFunction04();
    virtual void VirtualFunction05();
    virtual void VirtualFunction06();
    virtual void VirtualFunction07();
    virtual void VirtualFunction08();
    virtual void VirtualFunction09();
    virtual void VirtualFunction0A();
    virtual void VirtualFunction0B();
    virtual void VirtualFunction0C();
    virtual void VirtualFunction0D();
    virtual void VirtualFunction0E();
    virtual void VirtualFunction0F();
    virtual void VirtualFunction10();
    virtual void VirtualFunction11();
    virtual void VirtualFunction12();
    virtual void VirtualFunction13();
    virtual void VirtualFunction14();
    virtual void VirtualFunction15();
    virtual void VirtualFunction16();
    virtual void VirtualFunction17();
    virtual void VirtualFunction18();
    virtual void VirtualFunction19();
    virtual void VirtualFunction1A();
    virtual void VirtualFunction1B();
    virtual void VirtualFunction1C();
    virtual void VirtualFunction1D();
    virtual void VirtualFunction1E();
    virtual void VirtualFunction1F();
    virtual void VirtualFunction20();
    virtual void VirtualFunction21();
    virtual void VirtualFunction22();
    virtual void VirtualFunction23();
    virtual void VirtualFunction24();
    virtual void VirtualFunction25();
    virtual void VirtualFunction26();
    virtual void VirtualFunction27();
    virtual void VirtualFunction28();
    virtual void VirtualFunction29();
    virtual void VirtualFunction2A();
    virtual void VirtualFunction2B();
    virtual void VirtualFunction2C();
    virtual void VirtualFunction2D();
    virtual void VirtualFunction2E();
    virtual void VirtualFunction2F();
    virtual void VirtualFunction30();
    virtual void VirtualFunction31();
    virtual void VirtualFunction32();
    virtual void VirtualFunction33();
    virtual void VirtualFunction34();
    virtual void VirtualFunction35();
    virtual void VirtualFunction36();
    virtual void VirtualFunction37();
    virtual void VirtualFunction38();
    virtual void VirtualFunction39();
    virtual void VirtualFunction3A();
    virtual void VirtualFunction3B();
    virtual RenderEvent& GetEvent(EventType type);  // 1E0
    virtual void VirtualFunction3D();
    virtual void VirtualFunction3E();
    virtual void VirtualFunction3F();
    virtual void VirtualFunction40();
    virtual void VirtualFunction41();
    virtual void VirtualFunction42();
    virtual void VirtualFunction43();
    virtual void VirtualFunction44();
    virtual void VirtualFunction45();
    virtual void VirtualFunction46();
    virtual void VirtualFunction47();
    virtual void VirtualFunction48();
    virtual void VirtualFunction49();
    virtual void VirtualFunction4A();
    virtual void VirtualFunction4B();
    virtual void VirtualFunction4C();
    virtual void VirtualFunction4D();
    virtual void applyDepthStencilMode(DepthStencilMode mode, unsigned stencilRef);  // 270
    virtual bool checkMaskBufferCaps();  // 278
    virtual void VirtualFunction50();
    virtual void drawMaskClearRectangles(const HMatrix* matrices, UPInt count);  // 288
    virtual void VirtualFunction52();
    virtual void VirtualFunction53();
    virtual void applyBatchMode(unsigned mode);  // 2A0
    virtual void PushMask_BeginSubmit(MaskPrimitive* prim);

    char pad08[0x10 - 0x08];
    unsigned HALState;  // 10
    char pad14[0x54 - 0x14];
    unsigned AccumulatedMasks;  // 54
    char pad58[0x231 - 0x58];
    bool StencilAvailable;      // 231
    bool MultiBitStencil;       // 232
    bool DepthBufferAvailable;  // 233
    char pad234[0x23C - 0x234];
    unsigned CurrentBatchMode;  // 23C
    char pad240[0x258 - 0x240];
    ArrayLH<MaskStackEntry, 2, ArrayConstPolicy<0, 8, true> > MaskStack;  // 258
    unsigned MaskStackTop;  // 270
    char pad274[0x31C - 0x274];
    Rect<int> ViewRect;  // 31C
};

// src: PC_PDB_2019 0x142334630
void HAL::PushMask_BeginSubmit(MaskPrimitive* prim)
{
    if (!(HALState & HS_InDisplay)) {
        return;
    }
    if (!checkMaskBufferCaps()) {
        return;
    }

    GetEvent(Event_Mask).Begin(__FUNCTION__);

    if (CurrentBatchMode != 0) {
        applyBatchMode(0);
        CurrentBatchMode = 0;
    }

    bool viewportValid = (HALState & HS_ViewValid) != 0;

    // Erase the previous mask if it existed above the current stack top.
    if (MaskStackTop && (MaskStack.GetSize() > MaskStackTop) && viewportValid && StencilAvailable && MultiBitStencil) {
        applyDepthStencilMode(DepthStencil_StencilClearHigher, MaskStackTop);
        MaskPrimitive* erasePrim = MaskStack[MaskStackTop].pPrimitive.pObject;
        drawMaskClearRectangles(erasePrim->GetMaskAreaMatrices(), erasePrim->GetMaskCount());
    }

    MaskStack.Resize(MaskStackTop + 1);
    MaskStackEntry& e = MaskStack[MaskStackTop];
    e.pPrimitive = prim;
    e.OldViewportValid = viewportValid;
    e.OldViewRect = ViewRect;
    MaskStackTop++;

    HALState |= HS_DrawingMask;

    if (MaskStackTop == 1 && viewportValid) {
        // Clear the stencil buffer, or the depth buffer when there is no stencil.
        if (StencilAvailable) {
            applyDepthStencilMode(DepthStencil_StencilClear, 0);
        } else {
            applyDepthStencilMode(DepthStencil_DepthWrite, 0);
        }
        drawMaskClearRectangles(prim->GetMaskAreaMatrices(), prim->GetMaskCount());
    }

    if (StencilAvailable) {
        if (MultiBitStencil) {
            applyDepthStencilMode(DepthStencil_StencilIncrementEqual, MaskStackTop - 1);
        } else {
            applyDepthStencilMode(DepthStencil_StencilClear, 1);
            if (!warned_Render_HAL) {
                warned_Render_HAL = (MaskStackTop == 1);
            }
        }
    } else if (DepthBufferAvailable) {
        applyDepthStencilMode(DepthStencil_DepthWrite, 0);
        if (!warned_Render_HAL_2) {
            warned_Render_HAL_2 = (MaskStackTop == 1);
        }
    }

    ++AccumulatedMasks;
}

}  // namespace Render
}  // namespace Scaleform
