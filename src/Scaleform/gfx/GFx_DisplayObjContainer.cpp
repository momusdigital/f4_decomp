// Functions of Scaleform/gfx/GFx_DisplayObjContainer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <string.h>
#include "shared/ObjectSlot.h"
#include "shared/Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object.h"

// @f4 0x142208720  Scaleform/kernel/SF_RefCount.h:402
void Scaleform_RefCountImpl_AddRef(void* object);

ObjectSlot* Scaleform_Ptr_Scaleform_AmpMovieObjectDesc_ctor(ObjectSlot* destination, ObjectSlot* source)
{
    void* object = source->object;
    if (object)
        Scaleform_RefCountImpl_AddRef(object);
    destination->object = source->object;
    return destination;
}

// @f4 0x142208760  Scaleform/gfx/GFx_DisplayObjContainer.cpp:33
namespace ns_Scaleform_GFx_DisplayObjContainer_ctor {
struct Base;
struct Member;

// A 4-byte handle with a user copy, so it is passed by address.  src: reasoned name
struct Handle {
    uint32_t value;
    Handle(const Handle& other) : value(other.value) {}
};

void Scaleform_GFx_InteractiveObject_ctor(Base* base, void* a, void* b, void* c, Handle handle) throw();
void Scaleform_GFx_DisplayList_ctor(Member* member) throw();

// src: reasoned name
extern void* Scaleform_GFx_DisplayObjContainer_vftable_RefCountBaseWeakSupport[];
extern void* Scaleform_GFx_DisplayObjContainer_vftable_LogBase[];

// src: reasoned name
struct Base {
    void** vtable;
    char unknown008[0x10];
    void** vtable2;
    char unknown020[0x4a];
    uint16_t flags;
    char unknown06c[0xd8 - 0x6c];
    Base(void* a, void* b, void* c, Handle handle) { Scaleform_GFx_InteractiveObject_ctor(this, a, b, c, handle); }
};

// src: reasoned name
struct Head : Base {
    Head(void* a, void* b, void* c, const Handle& handle) : Base(a, b, c, handle)
    {
        vtable = Scaleform_GFx_DisplayObjContainer_vftable_RefCountBaseWeakSupport;
        vtable2 = Scaleform_GFx_DisplayObjContainer_vftable_LogBase;
    }
};

// src: reasoned name
struct Member {
    char unknown000[0x30];
    Member() { Scaleform_GFx_DisplayList_ctor(this); }
};

// src: reasoned name
struct Object : Head {
    Member member;
    void* unknown108;

    Object(void* a, void* b, void* c, const Handle& handle);
};

Object::Object(void* pbindingDefImpl, void* pasRoot, void* pparent, const Handle& id)
    : Head(pbindingDefImpl, pasRoot, pparent, id), unknown108(0)
{
    flags |= 0x200;
}
}   // namespace ns_Scaleform_GFx_DisplayObjContainer_ctor

// @f4 0x1422087f0  Scaleform/gfx/GFx_DisplayList.h:251
namespace ns_Scaleform_GFx_DisplayList_dtor {
struct DisplayList;
struct DepthToIndexContainer;
struct MemoryHeap;

struct DisplayList
{
    uint8_t pad0[0x18];
    DepthToIndexContainer* m18; // +0x18
};

struct DepthToIndexContainer
{
    void* Array_Data_Data; // +0x0
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_ArrayDataBase_dtor_DisplayEntry(DisplayList*);

void Scaleform_GFx_DisplayList_dtor(DisplayList* apArg1)
{
    void* value2 = apArg1->m18;
    if (apArg1->m18 != 0)
    {
        void* value = apArg1->m18;
        Scaleform_Memory_pGlobalHeap->vf12(apArg1->m18->Array_Data_Data);
        Scaleform_Memory_pGlobalHeap->vf12(value);
        value2 = value;
    }
    Scaleform_ArrayDataBase_dtor_DisplayEntry(apArg1);
}
}   // namespace ns_Scaleform_GFx_DisplayList_dtor

// @f4 0x142208840  Scaleform/gfx/GFx_DisplayObjContainer.cpp:38
namespace ns_Scaleform_GFx_DisplayObjContainer_dtor {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint8_t Scaleform_GFx_DisplayObjContainer_vftable_RefCountBaseWeakSupport[];
extern uint8_t Scaleform_GFx_DisplayObjContainer_vftable_LogBase[];
extern int64_t * Scaleform_Memory_pGlobalHeap;
extern void Scaleform_GFx_DisplayObjectBase_SetDirtyFlag(uint64_t);
extern void Scaleform_GFx_InteractiveObject_dtor(uint64_t);
extern void Scaleform_ArrayDataBase_dtor_DisplayEntry(uint64_t);
extern void Scaleform_GFx_DisplayList_Clear(uint64_t, uint64_t);

void Scaleform_GFx_DisplayObjContainer_dtor(uint64_t *self)
{
  int *value1;
  int64_t value2;
  uint64_t *value3;

  *self = reinterpret_cast<uint64_t>(Scaleform_GFx_DisplayObjContainer_vftable_RefCountBaseWeakSupport);
  self[3] = reinterpret_cast<uint64_t>(Scaleform_GFx_DisplayObjContainer_vftable_LogBase);
  if (self[0x21] != 0) {
    value1 = (int *)(self[0x21] + 0x18);
    *value1 = *value1 + -1;
    value2 = self[0x21];
    if (*(int *)(value2 + 0x18) == 0) {
      *(uint64_t *)(*(int64_t *)(value2 + 8) + 0x10) = *(uint64_t *)(value2 + 0x10);
      *(uint64_t *)(*(int64_t *)(value2 + 0x10) + 8) = *(uint64_t *)(value2 + 8);
      value3 = (uint64_t *)self[0x21];
      if (value3 != (uint64_t *)0x0) {
        ((Callback2V)(*(uint64_t *)*value3))((uint64_t)(value3), (uint64_t)(1));
      }
    }
  }
  Scaleform_GFx_DisplayList_Clear((uint64_t)(self + 0x1b), (uint64_t)(self));
  Scaleform_GFx_DisplayObjectBase_SetDirtyFlag((uint64_t)(self));
  value3 = (uint64_t *)self[0x1e];
  if (value3 != (uint64_t *)0x0) {
    ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(*value3));
    ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(value3));
  }
  Scaleform_ArrayDataBase_dtor_DisplayEntry((uint64_t)(self + 0x1b));
  Scaleform_GFx_InteractiveObject_dtor((uint64_t)(self));
  return;
}
}   // namespace ns_Scaleform_GFx_DisplayObjContainer_dtor

// @f4 0x142208940  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_GFx_FontManager_operator_assign {
namespace Scaleform {
class RefCountVImpl { public: virtual ~RefCountVImpl(); void Scaleform_RefCountImpl_Release(); /* Release */ };
template <class C>
class Ptr {
public:
    const Ptr<C>& operator=(C& robj) {
        if (pObject)
            pObject->Scaleform_RefCountImpl_Release();
        pObject = &robj;
        return *this;
    }
    C* pObject;
};
namespace GFx { class FontManager : public RefCountVImpl {}; }
}

using namespace Scaleform;

// src: PC_PDB_2019 0x142208940
template const Ptr<GFx::FontManager>& Ptr<GFx::FontManager>::operator=(GFx::FontManager& robj);
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_FontManager_operator_assign

// @f4 0x1422089d0
namespace ns_Scaleform_GFx_DisplayList_DepthToIndexContainer_scalar_deleting_dtor {
struct MemoryHeap;
struct DepthToIndexContainer;

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

struct DepthToIndexContainer
{
    void* Array_Data_Data; // +0x0
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void* Scaleform_GFx_DisplayList_DepthToIndexContainer_scalar_deleting_dtor(DepthToIndexContainer* apArg1, int apArg2)
{
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->Array_Data_Data);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_DisplayList_DepthToIndexContainer_scalar_deleting_dtor

// @f4 0x142208a20
namespace ns_Scaleform_GFx_DisplayObjContainer_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_DisplayObjContainer_dtor(void*, int);

void* Scaleform_GFx_DisplayObjContainer_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_DisplayObjContainer_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_DisplayObjContainer_scalar_deleting_dtor

// @f4 0x142208bd0  Scaleform/gfx/GFx_DisplayObjContainer.cpp:295
namespace ns_Scaleform_GFx_DisplayObjContainer_CalcDisplayListHitTestMaskArray {
namespace Scaleform {

struct ArrayDefaultPolicy {};

template <class T, int SID>
struct AllocatorGH {};

template <class T, class Allocator, class Policy>
class ArrayDataBase {
public:
    void Reserve(void const* poldAddr, uint64_t newCapacity);
};

template <class T, int SID, class Policy>
class Array : public ArrayDataBase<T, AllocatorGH<T, SID>, Policy> {
public:
    T*       pData;
    uint64_t Size;
    uint64_t Capacity;
};

namespace Render {

template <class T>
class Point {
public:
    T x;
    T y;
};

template <class T>
class Matrix2x4 {
public:
    void TransformByInverse(Point<T>* pout, Point<T> const& pt) const;

    float M[2][4];
};

}

namespace GFx {

class DisplayObjectBase;

struct DisplayListEntry {
    DisplayObjectBase* pObject;
    uint64_t           Unused08;
};

class DisplayObjectBase {
public:
    virtual void UnusedV00();
    virtual void UnusedV01();
    virtual Render::Matrix2x4<float>* GetMatrix();
    virtual void UnusedA03();
    virtual void UnusedA04();
    virtual void UnusedA05();
    virtual void UnusedA06();
    virtual void UnusedA07();
    virtual void UnusedA08();
    virtual void UnusedA09();
    virtual void UnusedA10();
    virtual void UnusedA11();
    virtual void UnusedA12();
    virtual void UnusedA13();
    virtual void UnusedA14();
    virtual void UnusedA15();
    virtual void UnusedA16();
    virtual void UnusedA17();
    virtual void UnusedA18();
    virtual void UnusedA19();
    virtual void UnusedA20();
    virtual void UnusedA21();
    virtual void UnusedA22();
    virtual void UnusedA23();
    virtual void UnusedA24();
    virtual void UnusedA25();
    virtual void UnusedA26();
    virtual void UnusedA27();
    virtual void UnusedA28();
    virtual void UnusedA29();
    virtual void UnusedA30();
    virtual void UnusedA31();
    virtual void UnusedA32();
    virtual void UnusedA33();
    virtual void UnusedA34();
    virtual void UnusedA35();
    virtual void UnusedA36();
    virtual void UnusedA37();
    virtual void UnusedA38();
    virtual void UnusedA39();
    virtual void UnusedA40();
    virtual void UnusedA41();
    virtual void UnusedA42();
    virtual void UnusedA43();
    virtual void UnusedA44();
    virtual void UnusedA45();
    virtual void UnusedA46();
    virtual void UnusedA47();
    virtual void UnusedA48();
    virtual void UnusedA49();
    virtual void UnusedA50();
    virtual void UnusedA51();
    virtual void UnusedA52();
    virtual void UnusedA53();
    virtual void UnusedA54();
    virtual void UnusedA55();
    virtual void UnusedA56();
    virtual void UnusedA57();
    virtual void UnusedA58();
    virtual void UnusedA59();
    virtual void UnusedA60();
    virtual void UnusedA61();
    virtual void UnusedA62();
    virtual unsigned char HitTest(Render::Point<float>* ppt, bool testShape);

    uint8_t  UnusedData08[0x24];
    int32_t  Depth;
    uint8_t  UnusedData30[0x38];
    uint16_t Mask;
};

class DisplayList {
public:
    DisplayListEntry* pEntry;
    uint64_t          Size;
    uint64_t          Capacity;
    uint8_t           Unused18[0x18];
};

class DisplayObjContainer {
public:
    // src: PC_PDB_2019 0x142208bd0
    void CalcDisplayListHitTestMaskArray(Array<unsigned char, 2, ArrayDefaultPolicy>* phitTest,
                                         Render::Point<float> const& pt, bool testShape) const;

    uint8_t     Unused00[0xd8];
    DisplayList mDisplayList;
    void*       pRootNode;
};

}
}

// src: PC_PDB_2019 0x142208bd0
void Scaleform::GFx::DisplayObjContainer::CalcDisplayListHitTestMaskArray(
        Scaleform::Array<unsigned char, 2, Scaleform::ArrayDefaultPolicy>* phitTest,
        Scaleform::Render::Point<float> const& pt, bool testShape) const
{
    uint64_t n = mDisplayList.Size;
    uint64_t i = 0;

    if (!n)
        return;

    do
    {
        DisplayObjectBase* m = mDisplayList.pEntry[i].pObject;
        if (m->Mask > 0)
        {
            if (!phitTest->Size)
            {
                if (n > phitTest->Capacity)
                    phitTest->Reserve(phitTest, n + (n >> 2));
                uint64_t* psz = &phitTest->Size;
                *psz = n;
                memset(phitTest->pData, 1, *psz);
            }
            Render::Matrix2x4<float>  mtx;
            Render::Matrix2x4<float>* __restrict pmat = m->GetMatrix();
            mtx.M[0][0] = pmat->M[0][0];
            mtx.M[0][1] = pmat->M[0][1];
            mtx.M[0][2] = pmat->M[0][2];
            mtx.M[0][3] = pmat->M[0][3];
            mtx.M[1][0] = pmat->M[1][0];
            mtx.M[1][1] = pmat->M[1][1];
            mtx.M[1][2] = pmat->M[1][2];
            mtx.M[1][3] = pmat->M[1][3];

            Render::Point<float> ptLocal;
            mtx.TransformByInverse(&ptLocal, pt);

            unsigned char* phitData = phitTest->pData;
            unsigned char* pslot = phitData + i;
            *pslot = m->HitTest(&ptLocal, true);

            uint64_t j;
            for (j = i + 1; j < n; ++j)
            {
                DisplayObjectBase* p = mDisplayList.pEntry[j].pObject;
                if (p && p->Depth > (int)m->Mask)
                    break;
                phitTest->pData[j] = phitTest->pData[i];
            }
            i = j - 1;
        }
        ++i;
    } while (i < n);
}
}   // namespace ns_Scaleform_GFx_DisplayObjContainer_CalcDisplayListHitTestMaskArray

// @f4 0x142208d80  Scaleform/kernel/sf_allocator.h:326
namespace ns_Scaleform_ConstructorMov_Construct_AmpMovieObjectDesc {
void Scaleform_RefCountImpl_AddRef(void* value);

struct ReferenceHolder
{
    void* unknown000;
};

void Scaleform_ConstructorMov_Construct_AmpMovieObjectDesc(ReferenceHolder* p, ReferenceHolder* source)
{
    if (p == NULL)
        return;
    void* value = source->unknown000;
    if (value != NULL)
        Scaleform_RefCountImpl_AddRef(value);
    p->unknown000 = source->unknown000;
}
}   // namespace ns_Scaleform_ConstructorMov_Construct_AmpMovieObjectDesc

// @f4 0x142208dc0  Scaleform/gfx/GFx_DisplayObjContainer.cpp:704
namespace ns_Scaleform_GFx_DisplayObjContainer_Contains {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_DisplayObjContainer.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142208dc0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef short               SInt16;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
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
template<class T>
struct ListNode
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
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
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
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform { namespace GFx {
class InteractiveObject;
}}
namespace Scaleform { namespace Render {
class FilterSet;
}}
namespace Scaleform { namespace GFx {
class ResourceId
{
};
}}
namespace Scaleform { namespace Render { namespace Text {
class WordWrapHelper
{
};
}}}
namespace Scaleform {
namespace GFx {
class MovieDefImpl;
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
}
    using ContextImpl::Context;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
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
class TreeNode : public Context::Entry
{
};
}}
namespace Scaleform {
namespace GFx {
class DisplayObjContainer;
class ASMovieRootBase : public RefCountBase<ASMovieRootBase, StatMV_Other_Mem>
{
};
}}
namespace Scaleform {
namespace GFx {
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, StatMV_MovieClip_Mem>,
                          public LogBase<DisplayObjectBase>
{
public:
    struct GeomDataType : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
    struct IndirectTransformDataType : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
    struct PerspectiveDataType : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
protected:
    enum FlagMasks
    {
        Mask_Scale9GridExists   = 0x01,
        Mask_TopmostLevel       = 0x02,
        Mask_HitTestNegative    = 0x04,
        Mask_HitTestPositive    = 0x08,
        Mask_HitTest            = Mask_HitTestNegative | Mask_HitTestPositive,
        Mask_Unloaded           = 0x10,
        Mask_JustLoaded         = 0x20,
        Mask_MarkedForRemove    = 0x40,
        Mask_InteractiveObject  = 0x80,
        Mask_ScriptableObject   = 0x100,
        Mask_DisplayObjContainer= 0x200,
        Mask_Sprite             = 0x400,
        Mask_MovieClip          = 0x800,
        Mask_Unloading          = 0x1000,
        Mask_Loaded             = 0x2000,
        Mask_Visible            = 0x4000,
        Mask_IndirectTransform  = 0x8000
    };
public:
    InteractiveObject*      GetParent() const                   { return pParent; }
public:
    bool                        IsDisplayObjContainer() const
    {
        return (Flags & Mask_DisplayObjContainer) != 0;
    }
    DisplayObjContainer*        CharToDisplayObjContainer();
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
    mutable float           LastHitTestX;
    mutable Ptr<Render::TreeNode> pRenNode;
    GeomDataType*           pGeomData;
    PerspectiveDataType*    pPerspectiveData;
    IndirectTransformDataType* pIndXFormData;
    UInt16                  ClipDepth;
    mutable UInt16          Flags;
};
class CharacterHandle : public NewOverrideBase<StatMV_MovieClip_Mem>
{
};
class DisplayObject : public DisplayObjectBase
{
protected:
    mutable Ptr<CharacterHandle>    pNameHandle;
    union
    {
        DisplayObject*              pMaskCharacter;
        DisplayObject*              pMaskOwner;
    };
    struct ScrollRectInfo : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
    ScrollRectInfo*                 pScrollRect;
    UInt16                          Flags;
};
}}
namespace Scaleform { namespace GFx {
class InteractiveObject : public DisplayObject
{
public:
    InteractiveObject*  pPlayNext;
    InteractiveObject*  pPlayPrev;
    union
    {
        InteractiveObject* pPlayNextOpt;
        InteractiveObject* pNextUnloaded;
    };
    InteractiveObject*  pPlayPrevOpt;
protected:
    Ptr<MovieDefImpl>               pDefImpl;
    UInt32      Flags;
    SInt16      TabIndex;
    UInt16      FocusGroupMask;
    UInt8       RollOverCnt;
public:
    void                    (__cdecl *pDisplayCallback)(void*);
    void*                   DisplayCallbackUserPtr;
};
}}
namespace Scaleform { namespace GFx {
class DisplayList : public NewOverrideBase<StatMV_MovieClip_Mem>
{
public:
    class DisplayEntry
    {
    private:
        DisplayObjectBase*          pCharacter;
    public:
        unsigned                    TreeIndex;
    public:
        DisplayObjectBase* GetDisplayObject() const
        {
            return pCharacter;
        }
    };
private:
    ArrayLH<DisplayEntry>  DisplayObjectArray;
public:
    UPInt           GetCount() const        { return DisplayObjectArray.GetSize(); }
    DisplayObjectBase*  GetDisplayObject(UPInt index) const  { return DisplayObjectArray[index].GetDisplayObject(); }
};
}}
namespace Scaleform { namespace GFx {
class DisplayObjContainer : public InteractiveObject
{
protected:
    DisplayList         mDisplayList;
public:
    bool                Contains(DisplayObjectBase* ch) const;
};
inline
DisplayObjContainer* DisplayObjectBase::CharToDisplayObjContainer()
{
    return IsDisplayObjContainer() ? static_cast<DisplayObjContainer*>(this) : 0;
}
}}
namespace Scaleform { namespace GFx {
bool DisplayObjContainer::Contains(DisplayObjectBase* ch) const
{
    if (this == ch)
        return true;
    if (ch && ch->GetParent() == this)
        return true;
    for (UPInt i = 0, n = mDisplayList.GetCount(); i < n; ++i)
    {
        DisplayObjectBase* pch = mDisplayList.GetDisplayObject(i);
        DisplayObjContainer* cont = pch->CharToDisplayObjContainer();
        if (cont && cont->Contains(ch))
            return true;
    }
    return false;
}
}}
}   // namespace ns_Scaleform_GFx_DisplayObjContainer_Contains

// @f4 0x142209000  Scaleform/gfx/GFx_DisplayObjContainer.cpp:698
namespace ns_Scaleform_GFx_DisplayObjContainer_FillTabableArray {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx {

struct InteractiveObject
{
    struct FillTabableParams
    {
        uint8_t unknown000[1];
    };

    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual InteractiveObject* unknown028();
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
    virtual void unknown0b0(FillTabableParams* params);
};

struct DisplayObjContainer
{
    uint32_t slots[1];
    uint8_t unknown004[0x69];
    uint8_t tabIndex;
};

}}

void Scaleform_GFx_DisplayObjContainer_FillTabableArray(Scaleform::GFx::DisplayObjContainer* object,
                   Scaleform::GFx::InteractiveObject::FillTabableParams* params)
{
    uint8_t count = object->tabIndex;
    if (count == 0)
        return;
    Scaleform::GFx::InteractiveObject* parent =
        ((Scaleform::GFx::InteractiveObject*)&object->slots[count])->unknown028();
    parent->unknown0b0(params);
}
}   // namespace ns_Scaleform_GFx_DisplayObjContainer_FillTabableArray

// @f4 0x142209040  Scaleform/gfx/GFx_DisplayObjContainer.cpp:99
namespace ns_Scaleform_GFx_DisplayObjContainer_FindRootNode {
// src: PC_PDB_2019 0x142209040

namespace Scaleform {
namespace GFx {

class MovieDefRootNode;

class DisplayObject
{
public:
    unsigned char mObject[0x38];   // 0x00
    DisplayObject* pParent;        // 0x38
};

class InteractiveObject : public DisplayObject
{
public:
    unsigned char mInteractive[0x2a];   // 0x40
    unsigned short Flags;               // 0x6a
};

class DisplayList
{
public:
    unsigned char mList[0x30];
};

class DisplayObjContainer : public InteractiveObject
{
public:
    MovieDefRootNode* FindRootNode() const;

    unsigned char mContainer[0x68];   // 0x70
    DisplayList mDisplayList;         // 0xd8
    MovieDefRootNode* pRootNode;      // 0x108
};

MovieDefRootNode* DisplayObjContainer::FindRootNode() const
{
    const DisplayObjContainer* p = this;

    while (p)
    {
        bool bRoot = (p->Flags >> 9) & 1;
        const DisplayObjContainer* pRoot = bRoot ? p : 0;
        if (pRoot && pRoot->pRootNode)
            return pRoot->pRootNode;
        p = (const DisplayObjContainer*)p->pParent;
    }
    return 0;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_DisplayObjContainer_FindRootNode

// @f4 0x142209080  Scaleform/gfx/GFx_DisplayObjContainer.cpp:825
namespace ns_Scaleform_GFx_DisplayObjContainer_ForceShutdown {
struct DisplayObjContainer;

struct DisplayObjContainer
{
    uint8_t pad0[0xd8];
    unsigned char md8; // +0xd8
};

void Scaleform_GFx_DisplayList_Clear(void*, void*);

void Scaleform_GFx_DisplayObjContainer_ForceShutdown(DisplayObjContainer* apArg1)
{
    Scaleform_GFx_DisplayList_Clear(&apArg1->md8, apArg1);
}
}   // namespace ns_Scaleform_GFx_DisplayObjContainer_ForceShutdown

// @f4 0x142209090  Scaleform/gfx/GFx_DisplayObjContainer.h:178
namespace ns_Scaleform_GFx_DisplayObjContainer_GetAvmDispContainer {
// src: PC_PDB_2019 0x142209090

namespace Scaleform
{
namespace GFx
{
class AvmDisplayObjContainerBase;

class DisplayObjContainer
{
public:
    virtual void reserved0();
    virtual void reserved1();
    virtual void reserved2();
    virtual void reserved3();
    virtual void reserved4();

    virtual AvmDisplayObjContainerBase* GetAvmDispContainer();

private:
    unsigned char m_state[0x65];
    unsigned char m_dispatchSlot;
};
}
}

Scaleform::GFx::AvmDisplayObjContainerBase* Scaleform::GFx::DisplayObjContainer::GetAvmDispContainer()
{
    DisplayObjContainer* target = (DisplayObjContainer*)((char*)this + 4 * (size_t)m_dispatchSlot);
    return target->GetAvmDispContainer();
}
}   // namespace ns_Scaleform_GFx_DisplayObjContainer_GetAvmDispContainer

// @f4 0x1422090a0  Scaleform/kernel/sf_array.h:100
uint64_t Scaleform_ArrayDataBase_GetCapacity_AmpMovieObjectDesc(Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object *object)
{
    return object->unk10;
}

// @f4 0x1422090b0  Scaleform/gfx/GFx_DisplayObjContainer.cpp:236
extern uint64_t Scaleform_GFx_DisplayList_GetDisplayIndex(uint64_t);

uint64_t Scaleform_GFx_DisplayObjContainer_GetCharacterAtDepth(int64_t self)
{
  int64_t displayIndex;

  displayIndex = Scaleform_GFx_DisplayList_GetDisplayIndex((uint64_t)((int64_t *)(self + 0xd8)));
  if (displayIndex == -1) {
    return 0;
  }
  return *(uint64_t *)(*(int64_t *)(self + 0xd8) + displayIndex * 0x10);
}

// @f4 0x1422090f0  Scaleform/gfx/GFx_DisplayObjContainer.cpp:221
struct Table
{
    uint8_t unk00[0xd8];
    void** items;
    uint64_t count;
};

void* Scaleform_GFx_DisplayObjContainer_GetChildAt(const Table* table, uint32_t index)
{
    uint64_t i = index;
    if (i >= table->count)
        return 0;
    return table->items[i * 2];
}

// @f4 0x1422092b0  Scaleform/gfx/GFx_DisplayObjContainer.cpp:721
namespace ns_Scaleform_GFx_DisplayObjContainer_GetFontManager {
struct Object
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
};

struct Intermediate
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
};

struct Result
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
};

struct Dispatch
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unkA0();
    virtual void unkA8();
    virtual void unkB0();
    virtual void unkB8();
    virtual void unkC0();
    virtual void unkC8();
    virtual void unkD0();
    virtual void unkD8();
    virtual void unkE0();
    virtual void unkE8();
    virtual void unkF0();
    virtual void unkF8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1A0();
    virtual void unk1A8();
    virtual void unk1B0();
    virtual void unk1B8();
    virtual void unk1C0();
    virtual void unk1C8();
    virtual void unk1D0();
    virtual void unk1D8();
    virtual void unk1E0();
    virtual void unk1E8();
    virtual void unk1F0();
    virtual void unk1F8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    void* result;
};

struct Holder
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    void* unkC8;
    void* unkD0;
    void* unkD8;
    void* unkE0;
    void* unkE8;
    void* unkF0;
    void* unkF8;
    void* unk100;
    void* primary;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    void* unk198;
    void* unk1A0;
    void* unk1A8;
    void* unk1B0;
    void* unk1B8;
    void* unk1C0;
    void* unk1C8;
    void* unk1D0;
    void* unk1D8;
    void* unk1E0;
    void* unk1E8;
    void* unk1F0;
    void* unk1F8;
    void* unk200;
    void* unk208;
    void* unk210;
    void* unk218;
    void* unk220;
    void* unk228;
    void* unk230;
    void* unk238;
    void* unk240;
    void* unk248;
    void* unk250;
    void* unk258;
    void* unk260;
    void* unk268;
    void* unk270;
    void* unk278;
    void* unk280;
    void* unk288;
    void* unk290;
    void* unk298;
    void* unk2A0;
    void* unk2A8;
    void* unk2B0;
    void* unk2B8;
    void* unk2C0;
    void* unk2C8;
    void* unk2D0;
    void* unk2D8;
    void* unk2E0;
    void* unk2E8;
    void* unk2F0;
    void* unk2F8;
    void* unk300;
    void* unk308;
    void* unk310;
    void* unk318;
    void* unk320;
    void* unk328;
    void* unk330;
    void* unk338;
    void* unk340;
    void* unk348;
    void* unk350;
    void* unk358;
    void* unk360;
    void* unk368;
    void* unk370;
    void* unk378;
    void* unk380;
    void* unk388;
    void* unk390;
    void* unk398;
    void* unk3A0;
    void* unk3A8;
    void* unk3B0;
    void* unk3B8;
    void* unk3C0;
    void* unk3C8;
    void* unk3D0;
    void* unk3D8;
    void* unk3E0;
    void* unk3E8;
    void* unk3F0;
    void* unk3F8;
    void* unk400;
    void* unk408;
    void* unk410;
    void* unk418;
    void* unk420;
    void* unk428;
    void* unk430;
    void* unk438;
    void* unk440;
    void* unk448;
    void* unk450;
    void* unk458;
    void* unk460;
    void* unk468;
    void* unk470;
    void* unk478;
    void* unk480;
    void* unk488;
    void* unk490;
    void* unk498;
    void* unk4A0;
    void* unk4A8;
    void* unk4B0;
    void* unk4B8;
    void* unk4C0;
    void* unk4C8;
    void* unk4D0;
    void* unk4D8;
    void* unk4E0;
    void* unk4E8;
    void* unk4F0;
    void* unk4F8;
    void* unk500;
    void* unk508;
    void* unk510;
    void* unk518;
    void* unk520;
    void* unk528;
    void* unk530;
    void* unk538;
    void* unk540;
    void* unk548;
    void* unk550;
    void* unk558;
    void* unk560;
    void* unk568;
    void* unk570;
    void* unk578;
    void* unk580;
    void* unk588;
    void* unk590;
    void* unk598;
    void* unk5A0;
    void* unk5A8;
    void* unk5B0;
    void* unk5B8;
    void* unk5C0;
    void* unk5C8;
    void* unk5D0;
    void* unk5D8;
    void* unk5E0;
    void* unk5E8;
    void* unk5F0;
    void* unk5F8;
    void* unk600;
    void* unk608;
    void* unk610;
    void* unk618;
    void* unk620;
    void* unk628;
    void* unk630;
    void* unk638;
    void* unk640;
    void* unk648;
    void* unk650;
    void* unk658;
    void* unk660;
    void* unk668;
    void* unk670;
    void* unk678;
    void* unk680;
    void* unk688;
    void* unk690;
    void* unk698;
    void* unk6A0;
    void* unk6A8;
    void* unk6B0;
    void* unk6B8;
    void* unk6C0;
    void* unk6C8;
    void* unk6D0;
    void* unk6D8;
    void* unk6E0;
    void* unk6E8;
    void* unk6F0;
    void* unk6F8;
    void* unk700;
    void* unk708;
    void* unk710;
    void* unk718;
    void* unk720;
    void* unk728;
    void* unk730;
    void* unk738;
    void* unk740;
    void* unk748;
    void* unk750;
    void* unk758;
    void* unk760;
    void* unk768;
    void* unk770;
    void* unk778;
    void* unk780;
    void* unk788;
    void* unk790;
    void* unk798;
    void* unk7A0;
    void* unk7A8;
    void* unk7B0;
    void* unk7B8;
    void* unk7C0;
    void* unk7C8;
    void* unk7D0;
    void* unk7D8;
    void* unk7E0;
    void* unk7E8;
    void* unk7F0;
    void* unk7F8;
    void* unk800;
    void* unk808;
    void* unk810;
    void* unk818;
    void* unk820;
    void* unk828;
    void* unk830;
    void* unk838;
    void* unk840;
    void* unk848;
    void* unk850;
    void* unk858;
    void* unk860;
    void* unk868;
    void* unk870;
    void* unk878;
    void* unk880;
    void* unk888;
    void* unk890;
    void* unk898;
    void* unk8A0;
    void* unk8A8;
    void* unk8B0;
    void* unk8B8;
    void* unk8C0;
    void* unk8C8;
    void* unk8D0;
    void* unk8D8;
    void* unk8E0;
    void* unk8E8;
    void* unk8F0;
    void* unk8F8;
    void* unk900;
    void* unk908;
    void* unk910;
    void* unk918;
    void* unk920;
    void* unk928;
    void* unk930;
    void* unk938;
    void* unk940;
    void* unk948;
    void* unk950;
    void* unk958;
    void* unk960;
    void* unk968;
    void* unk970;
    void* unk978;
    void* unk980;
    void* unk988;
    void* unk990;
    void* unk998;
    void* unk9A0;
    void* unk9A8;
    void* unk9B0;
    void* unk9B8;
    void* unk9C0;
    void* unk9C8;
    void* unk9D0;
    void* unk9D8;
    void* unk9E0;
    void* unk9E8;
    void* unk9F0;
    void* unk9F8;
    void* unkA00;
    void* unkA08;
    void* unkA10;
    void* unkA18;
    void* unkA20;
    void* unkA28;
    void* unkA30;
    void* unkA38;
    void* unkA40;
    void* unkA48;
    void* unkA50;
    void* unkA58;
    void* unkA60;
    void* unkA68;
    void* unkA70;
    void* unkA78;
    void* unkA80;
    void* unkA88;
    void* unkA90;
    void* unkA98;
    void* unkAA0;
    void* unkAA8;
    void* unkAB0;
    void* unkAB8;
    void* unkAC0;
    void* unkAC8;
    void* unkAD0;
    void* unkAD8;
    void* unkAE0;
    void* unkAE8;
    void* unkAF0;
    void* unkAF8;
    void* unkB00;
    void* unkB08;
    void* unkB10;
    void* unkB18;
    void* unkB20;
    void* unkB28;
    void* unkB30;
    void* unkB38;
    void* unkB40;
    void* unkB48;
    void* unkB50;
    void* unkB58;
    void* unkB60;
    void* unkB68;
    void* unkB70;
    void* unkB78;
    void* unkB80;
    void* unkB88;
    void* unkB90;
    void* unkB98;
    void* unkBA0;
    void* unkBA8;
    void* unkBB0;
    void* unkBB8;
    void* unkBC0;
    void* unkBC8;
    void* unkBD0;
    void* unkBD8;
    void* unkBE0;
    void* unkBE8;
    void* unkBF0;
    void* unkBF8;
    void* unkC00;
    void* unkC08;
    void* unkC10;
    void* unkC18;
    void* unkC20;
    void* unkC28;
    void* unkC30;
    void* unkC38;
    void* unkC40;
    void* unkC48;
    void* unkC50;
    void* unkC58;
    void* unkC60;
    void* unkC68;
    void* unkC70;
    void* unkC78;
    void* unkC80;
    void* unkC88;
    void* unkC90;
    void* unkC98;
    void* unkCA0;
    void* unkCA8;
    void* unkCB0;
    void* unkCB8;
    void* unkCC0;
    void* unkCC8;
    void* unkCD0;
    void* unkCD8;
    void* unkCE0;
    void* unkCE8;
    void* unkCF0;
    void* unkCF8;
    void* unkD00;
    void* unkD08;
    void* unkD10;
    void* unkD18;
    void* unkD20;
    void* unkD28;
    void* unkD30;
    void* unkD38;
    void* unkD40;
    void* unkD48;
    void* unkD50;
    void* unkD58;
    void* unkD60;
    void* unkD68;
    void* unkD70;
    void* unkD78;
    void* unkD80;
    void* unkD88;
    void* unkD90;
    void* unkD98;
    void* unkDA0;
    void* unkDA8;
    void* unkDB0;
    void* unkDB8;
    void* unkDC0;
    void* unkDC8;
    void* unkDD0;
    void* unkDD8;
    void* unkDE0;
    void* unkDE8;
    void* unkDF0;
    void* unkDF8;
    void* unkE00;
    void* unkE08;
    void* unkE10;
    void* unkE18;
    void* unkE20;
    void* unkE28;
    void* unkE30;
    void* unkE38;
    void* unkE40;
    void* unkE48;
    void* unkE50;
    void* unkE58;
    void* unkE60;
    void* unkE68;
    void* unkE70;
    void* unkE78;
    void* unkE80;
    void* unkE88;
    void* unkE90;
    void* unkE98;
    void* unkEA0;
    void* unkEA8;
    void* unkEB0;
    void* unkEB8;
    void* unkEC0;
    void* unkEC8;
    void* unkED0;
    void* unkED8;
    void* unkEE0;
    void* unkEE8;
    void* unkEF0;
    void* unkEF8;
    void* unkF00;
    void* unkF08;
    void* unkF10;
    void* unkF18;
    void* unkF20;
    void* unkF28;
    void* unkF30;
    void* unkF38;
    void* unkF40;
    void* unkF48;
    void* unkF50;
    void* unkF58;
    void* unkF60;
    void* unkF68;
    void* unkF70;
    void* unkF78;
    void* unkF80;
    void* unkF88;
    void* unkF90;
    void* unkF98;
    void* unkFA0;
    void* unkFA8;
    void* unkFB0;
    void* unkFB8;
    void* unkFC0;
    void* unkFC8;
    void* unkFD0;
    void* unkFD8;
    void* unkFE0;
    void* unkFE8;
    void* unkFF0;
    void* unkFF8;
};

void* Scaleform_GFx_DisplayObjContainer_GetFontManager(Holder* holder)
{
    Object* primary = (Object*)holder->primary;
    if (primary != 0)
        return (primary)->unk38;

    void* dispatch = holder->unk38;
    if (dispatch == 0)
    {
        Intermediate* intermediate = (Intermediate*)holder->unk20;
        Holder* next = (Holder*)intermediate->unk10;
        Intermediate* target = (Intermediate*)next->unk78;
        return target->unk38;
    }

    Dispatch* object = (Dispatch*)dispatch;
    void (**vtable)(Dispatch*);
    vtable = *(void (***)(Dispatch*))object;
    return ((void* (*)(Dispatch*))vtable[0x43])(object);
}
}   // namespace ns_Scaleform_GFx_DisplayObjContainer_GetFontManager

// @f4 0x1422092f0  Scaleform/gfx/GFx_DisplayObjContainer.cpp:230
namespace ns_Scaleform_GFx_DisplayObjContainer_GetIdAtDepth {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_DisplayObjContainer.cpp, DisplayObjContainer::GetIdAtDepth
// src: PC_PDB_2019 0x1422092f0

namespace Scaleform {
namespace GFx {

typedef size_t UPInt;
const UPInt SF_MAX_UPINT = ~(UPInt)0;

class DisplayObjectBase;

class ResourceId {
public:
    unsigned long Id;
    ResourceId() : Id(0x40000) {}
    ResourceId(const ResourceId& src) : Id(src.Id) {}
};

class DisplayEntry {
public:
    DisplayObjectBase* pObject;
    uint64_t unk08;
    DisplayObjectBase* GetDisplayObject() const { return pObject; }
};

class DisplayList {
public:
    DisplayEntry* DisplayObjectArray;
    UPInt GetDisplayIndex(int depth) const;   // Scaleform_GFx_DisplayList_GetDisplayIndex
    DisplayObjectBase* GetDisplayObject(UPInt index) const { return DisplayObjectArray[index].GetDisplayObject(); }
};

class DisplayObjectBase {
public:
    uint64_t unk00, unk08, unk10, unk18, unk20;
    ResourceId Id;
    ResourceId GetId() const { return Id; }
};

class DisplayObjContainer {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    DisplayObjectBase* GetCharacterAtDepth(int depth)
    {
        DisplayList* plist = &mDisplayList;
        UPInt index = plist->GetDisplayIndex(depth);
        if (index == SF_MAX_UPINT)
            return 0;
        return plist->GetDisplayObject(index);
    }
    ResourceId GetIdAtDepth(int depth);
    DisplayList mDisplayList;
};

}  // namespace GFx
}  // namespace Scaleform

Scaleform::GFx::ResourceId Scaleform::GFx::DisplayObjContainer::GetIdAtDepth(int depth)
{
    DisplayObjectBase* pch = GetCharacterAtDepth(depth);
    return pch ? pch->GetId() : ResourceId();
}
}   // namespace ns_Scaleform_GFx_DisplayObjContainer_GetIdAtDepth

// @f4 0x142209cc0  Scaleform/gfx/GFx_DisplayObjContainer.cpp:831
namespace ns_Scaleform_GFx_DisplayObjContainer_Has3D {
namespace Scaleform { namespace GFx {

struct NodeData
{
    char pad[0xa];
    unsigned short Flags;       // 0x0a
    bool Is3D() const { return (Flags >> 9) & 1; }
};

struct NodeEntry
{
    char data[56];
};

struct NodePage
{
    char pad00[0x20];
    NodeData** pTable;          // 0x20
    char pad28[0x38 - 0x28];
    NodeEntry Entries[1];       // 0x38
};

class DisplayObject
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d();
    virtual bool Has3D();       // 0x70
};

struct DisplayEntry
{
    DisplayObject* pObject;
    void* pad;
};

class DisplayObjContainer : public DisplayObject
{
public:
    virtual bool Has3D();

    char pad[0x48 - 8];
    NodeEntry* pNode;           // 0x48
    char pad50[0xd8 - 0x50];
    DisplayEntry* pEntries;     // 0xd8
    unsigned __int64 Count;     // 0xe0
};

// src: PC_PDB_2019 0x142209cc0
bool DisplayObjContainer::Has3D()
{
    if (pNode)
    {
        NodePage* page = (NodePage*)((unsigned __int64)pNode & ~0xfffULL);
        unsigned index = (unsigned)(pNode - page->Entries);
        if (page->pTable[(unsigned __int64)index + 5]->Is3D())
            return true;
    }
    unsigned __int64 count = Count;
    for (unsigned __int64 i = 0; i < count; ++i)
    {
        DisplayObject* child = pEntries[i].pObject;
        if (child && child->Has3D())
            return true;
    }
    return false;
}

} }
}   // namespace ns_Scaleform_GFx_DisplayObjContainer_Has3D

// @f4 0x142209dc0  Scaleform/gfx/GFx_DisplayObjContainer.cpp:137
namespace ns_Scaleform_GFx_DisplayObjContainer_MoveDisplayObject {
struct DisplayObjContainer;

struct DisplayObjContainer
{
    uint8_t pad0[0xd8];
    unsigned char md8; // +0xd8
    void MoveDisplayObject(void* apArg2);
};

void Scaleform_GFx_DisplayObjectBase_SetDirtyFlag(void*);
void Scaleform_GFx_DisplayList_MoveDisplayObject(void*, void*, void*);

void DisplayObjContainer::MoveDisplayObject(void* pos)
{
    Scaleform_GFx_DisplayList_MoveDisplayObject(&md8, this, pos);
    Scaleform_GFx_DisplayObjectBase_SetDirtyFlag(this);
}
}   // namespace ns_Scaleform_GFx_DisplayObjContainer_MoveDisplayObject

// @f4 0x142209df0  Scaleform/gfx/GFx_DisplayObjContainer.cpp:117
namespace ns_Scaleform_GFx_DisplayObjContainer_OnInsertionAsLevel {
namespace Scaleform { namespace GFx {

class MovieNode {
public:
    virtual void Dummy0();
    virtual void Dummy1();
    virtual void Dummy2();
    virtual void Dummy3();
    virtual void Dummy4();
    virtual void Dummy5();
    virtual void Dummy6();
    virtual void Dummy7();
    virtual void Dummy8();
    virtual void Dummy9();
    virtual void Dummy10();
    virtual void Dummy11();
    virtual void Dummy12();
    virtual void Dummy13();
    virtual void Dummy14();
    virtual void Dummy15();
    virtual void Dummy16();
    virtual void Dummy17();
    virtual void Dummy18();
    virtual void Dummy19();
    virtual void Dummy20();
    virtual void Dummy21();
    virtual void Dummy22();
    virtual void Dummy23();
    virtual void Dummy24();
    virtual void Dummy25();
    virtual void Dummy26();
    virtual void Dummy27();
    virtual void Dummy28();
    virtual void Dummy29();
    virtual void Dummy30();
    virtual void Dummy31();
    virtual void Dummy32();
    virtual void Dummy33();
    virtual void Dummy34();
    virtual void Dummy35();
    virtual void Dummy36();
    virtual void Dummy37();
    virtual void Dummy38();
    virtual void Dummy39();
    virtual void Dummy40();
    virtual void Dummy41();
    virtual void Dummy42();
    virtual void Dummy43();
    virtual void Dummy44();
    virtual void Dummy45();
    virtual void Dummy46();
    virtual void Dummy47();
    virtual void Dummy48();
    virtual void Dummy49();
    virtual void Dummy50();
    virtual void Dummy51();
    virtual void Dummy52();
    virtual void Dummy53();
    virtual void Dummy54();
    virtual void Dummy55();
    virtual void Dummy56();
    virtual void Dummy57();
    virtual void Dummy58();
    virtual void Dummy59();
    virtual void Dummy60();
    virtual void Dummy61();
    virtual void Dummy62();
    virtual void Dummy63();
    virtual void Dummy64();
    virtual void Dummy65();
    virtual void Dummy66();
    virtual void Dummy67();
    virtual void Dummy68();
    virtual void Dummy69();
    virtual void Dummy70();
    virtual void Dummy71();
    virtual void Dummy72();
    virtual void Dummy73();
    virtual void Dummy74();
    virtual void Dummy75();
    virtual void Dummy76();
    virtual void Dummy77();
    virtual void Dummy78();
    virtual void Dummy79();
    virtual void Dummy80();
    virtual void Dummy81();
    virtual void Dummy82();
    virtual void Dummy83();
    virtual void Dummy84();
    virtual void Dummy85();
    virtual void Dummy86();
    virtual void Dummy87();
    virtual bool CheckFlag();                   // 0x2c0
};

struct MovieLink {
    char pad00[0x50];
    MovieNode* pMovie;                // 0x50
};

struct MovieOwner {
    char pad00[0x10];
    MovieLink* pLink;                 // 0x10
};

class InteractiveObject {
public:
    virtual void Dummy0();
    virtual void Dummy1();
    virtual void Dummy2();
    virtual void Dummy3();
    virtual void Dummy4();
    virtual void Dummy5();
    virtual void Dummy6();
    virtual void Dummy7();
    virtual void Dummy8();
    virtual void Dummy9();
    virtual void Dummy10();
    virtual void Dummy11();
    virtual void Dummy12();
    virtual void Dummy13();
    virtual void Dummy14();
    virtual void Dummy15();
    virtual void Dummy16();
    virtual void Dummy17();
    virtual void Dummy18();
    virtual void Dummy19();
    virtual void Dummy20();
    virtual void Dummy21();
    virtual void Dummy22();
    virtual void Dummy23();
    virtual void Dummy24();
    virtual void Dummy25();
    virtual void Dummy26();
    virtual void Dummy27();
    virtual void Dummy28();
    virtual void Dummy29();
    virtual void Dummy30();
    virtual void Dummy31();
    virtual void Dummy32();
    virtual void Dummy33();
    virtual void Dummy34();
    virtual void Dummy35();
    virtual void Dummy36();
    virtual void Dummy37();
    virtual void Dummy38();
    virtual void Dummy39();
    virtual void Dummy40();
    virtual void Dummy41();
    virtual void Dummy42();
    virtual void Dummy43();
    virtual void Dummy44();
    virtual void Dummy45();
    virtual void Dummy46();
    virtual void Dummy47();
    virtual void Dummy48();
    virtual void Dummy49();
    virtual void Dummy50();
    virtual void Dummy51();
    virtual void Dummy52();
    virtual void Dummy53();
    virtual void Dummy54();
    virtual void Dummy55();
    virtual void Dummy56();
    virtual void Dummy57();
    virtual void Dummy58();
    virtual void Dummy59();
    virtual void Dummy60();
    virtual void Dummy61();
    virtual void Dummy62();
    virtual void Dummy63();
    virtual void Dummy64();
    virtual void Dummy65();
    virtual void Dummy66();
    virtual void Dummy67();
    virtual void Dummy68();
    virtual void Dummy69();
    virtual void Dummy70();
    virtual void Dummy71();
    virtual void Dummy72();
    virtual void Dummy73();
    virtual void Dummy74();
    virtual void Dummy75();
    virtual void Dummy76();
    virtual void Dummy77();
    virtual void Dummy78();
    virtual void Dummy79();
    virtual void Dummy80();
    virtual void Dummy81();
    virtual void Dummy82();
    virtual void Dummy83();
    virtual void Dummy84();
    virtual void Dummy85();
    virtual void Dummy86();
    virtual void Dummy87();
    virtual void Dummy88();
    virtual void Dummy89();
    virtual void Dummy90();
    virtual void Dummy91();
    virtual void Dummy92();
    virtual void Dummy93();
    virtual void Dummy94();
    virtual void Dummy95();
    virtual void Dummy96();
    virtual void Dummy97();
    virtual void Dummy98();
    virtual void Dummy99();
    virtual void Dummy100();
    virtual void Dummy101();
    virtual void Dummy102();
    virtual int GetPlayListMode(bool flag);     // 0x338
    void AddToOptimizedPlayList();

    char pad08[0x18];
    MovieOwner* pOwner;               // 0x20
    char pad28[0xb8 - 0x28];
    uint32_t Flags;                             // 0xb8
    char padbc[2];
    uint16_t LastIndex;                         // 0xbe

    bool GetFlagA() const { return (Flags >> 21) & 1; }
    bool GetFlagB() const { return (Flags >> 22) & 1; }
};

namespace AS3 { void Scaleform_GFx_InteractiveObject_AddToPlayList(InteractiveObject* object); }

class DisplayObjContainer : public InteractiveObject {
public:
    virtual void OnInsertionAsLevel(int level);
};

// src: PC_PDB_2019 0x142209df0
void DisplayObjContainer::OnInsertionAsLevel(int level)
{
    if (level == 0)
    {
        Flags |= 0x180;
    }
    else if (level > 0)
    {
        MovieNode* movie = pOwner->pLink->pMovie;
        if (movie)
        {
            if (movie->CheckFlag())
            {
                Flags |= 0x180;
            }
            else
            {
                Flags &= ~0x80;
                Flags |= 0x100;
            }
        }
    }
    AS3::Scaleform_GFx_InteractiveObject_AddToPlayList(this);
    int mode = GetPlayListMode((GetFlagA() && !GetFlagB()));
    switch (mode)
    {
    case -1:
        Flags |= 0x400000;
        break;
    case 1:
        AddToOptimizedPlayList();
        break;
    }
    LastIndex = 0xffff;
}

}}
}   // namespace ns_Scaleform_GFx_DisplayObjContainer_OnInsertionAsLevel

// @f4 0x14220a340  Scaleform/gfx/GFx_DisplayObjContainer.cpp:659
namespace ns_Scaleform_GFx_DisplayObjContainer_PropagateFocusGroupMask {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_DisplayObjContainer.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14220a340
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef short               SInt16;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
}
namespace Scaleform {
    typedef double  Double;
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
template<class T>
struct ListNode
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
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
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
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform { namespace GFx {
class EventId;
class InteractiveObject;
}}
namespace Scaleform { namespace GFx {
class ASString;
}}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
};
template <class T>
class RectData
{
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
};
typedef Matrix2x4<float> Matrix2F;
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix4x4;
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
typedef Matrix4x4<float>    Matrix4F;
}}
namespace Scaleform {
namespace GFx {
using Render::RectF;
using Render::PointF;
using Render::Matrix2F;
using Render::Matrix3F;
using Render::Matrix4F;
enum FocusMovedType
{
    GFx_FocusMovedByMouse     = 1,
    GFx_FocusMovedByKeyboard  = 2,
    GFx_FocusMovedByAS        = 3
};
}}
namespace Scaleform {
class Log : public RefCountBase<Log, Stat_Default_Mem>
{
};
}
namespace Scaleform {
namespace GFx {
    class MovieImpl;
}
}
namespace Scaleform { namespace Render {
class FilterSet;
enum BlendMode
{
    Blend_None          = 0,
    Blend_Normal        = 1,
    Blend_Layer         = 2,
    Blend_Multiply      = 3,
    Blend_Screen        = 4,
    Blend_Lighten       = 5,
    Blend_Darken        = 6,
    Blend_Difference    = 7,
    Blend_Add           = 8,
    Blend_Subtract      = 9,
    Blend_Invert        = 10,
    Blend_Alpha         = 11,
    Blend_Erase         = 12,
    Blend_Overlay       = 13,
    Blend_HardLight     = 14,
    Blend_Overwrite,
    Blend_OverwriteAll,
    Blend_FullAdditive,
    Blend_FilterBlend,
    Blend_Ignore,
    Blend_Count,
    Blend_Invalid,
};
}}
namespace Scaleform { namespace GFx {
class ResourceId
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
};
}}
namespace Scaleform {
namespace GFx {
class MovieDefImpl;
class CharacterDef : public Resource
{
public:
    enum CharacterDefType
    {
        Unknown,
        Shape,
        MovieData,
        Sprite,
        TextField,
        StaticText,
        Button,
        Video,
        Bitmap,
        EmptySprite
    };
};
}}
namespace Scaleform {
namespace GFx {
class State :  public RefCountBase<State, Stat_Default_Mem>
{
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
}
    using ContextImpl::Context;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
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
class TreeNode : public Context::Entry
{
};
class TreeContainer : public TreeNode
{
};
}}
namespace Scaleform {
namespace GFx {
class ASMovieRootBase : public RefCountBase<ASMovieRootBase, StatMV_Other_Mem>
{
};
}}
namespace Scaleform {
namespace GFx {
using Render::FilterSet;
class FontManager;
class DrawingContext;
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, StatMV_MovieClip_Mem>,
                          public LogBase<DisplayObjectBase>
{
public:
    typedef Matrix2F                    Matrix;
    typedef Render::BlendMode           BlendType;
    struct GeomDataType : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
    struct IndirectTransformDataType : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
    struct PerspectiveDataType : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
protected:
    enum FlagMasks
    {
        Mask_Scale9GridExists   = 0x01,
        Mask_TopmostLevel       = 0x02,
        Mask_HitTestNegative    = 0x04,
        Mask_HitTestPositive    = 0x08,
        Mask_HitTest            = Mask_HitTestNegative | Mask_HitTestPositive,
        Mask_Unloaded           = 0x10,
        Mask_JustLoaded         = 0x20,
        Mask_MarkedForRemove    = 0x40,
        Mask_InteractiveObject  = 0x80,
        Mask_ScriptableObject   = 0x100,
        Mask_DisplayObjContainer= 0x200,
        Mask_Sprite             = 0x400,
        Mask_MovieClip          = 0x800,
        Mask_Unloading          = 0x1000,
        Mask_Loaded             = 0x2000,
        Mask_Visible            = 0x4000,
        Mask_IndirectTransform  = 0x8000
    };
    virtual Ptr<Render::TreeNode>   CreateRenderNode(Render::Context& context) const =0;
public:
    virtual const Matrix&   GetMatrix() const;
    virtual void            SetMatrix(const Matrix& m);
    virtual const Matrix3F& GetMatrix3D() const;
    virtual void            SetMatrix3D(const Matrix3F& m);
    virtual bool            GetProjectionMatrix3D(Matrix4F *m, bool bInherit=false) const;
    virtual void            SetProjectionMatrix3D(const Matrix4F& m);
    virtual void            ClearProjectionMatrix3D();
    virtual bool            GetViewMatrix3D(Matrix3F *m, bool bInherit=false) const;
    virtual void            SetViewMatrix3D(const Matrix3F& m);
    virtual void            ClearViewMatrix3D();
    virtual void            UpdateViewAndPerspective();
    virtual void            UpdateTransform3D();
    virtual bool            Has3D() ;
	virtual BlendType       GetBlendMode() const;
	virtual void            SetBlendMode(BlendType blend);
    virtual float           GetRatio() const ;
    virtual void            SetRatio(float)  ;
    virtual void            SetScale9Grid(const RectF& rect);
    virtual void            PropagateScale9GridExists() ;
    virtual void            SetX(Double x);
    virtual Double          GetX() const;
    virtual void            SetY(Double y);
    virtual Double          GetY() const;
    virtual void            SetZ(Double yz);
    virtual Double          GetZ() const;
    virtual void            SetXScale(Double xscale);
    virtual Double          GetXScale() const;
    virtual void            SetYScale(Double yscale);
    virtual Double          GetYScale() const;
    virtual void            SetZScale(Double zscale);
    virtual Double          GetZScale() const;
    virtual void            SetRotation(Double rotation);
    virtual Double          GetRotation() const;
    virtual void            SetXRotation(Double xrotation);
    virtual Double          GetXRotation() const;
    virtual void            SetYRotation(Double yrotation);
    virtual Double          GetYRotation() const;
    virtual void            SetFOV(Double fovdeg);
    virtual Double          GetFOV() const;
    virtual void            SetFocalLength(Double focalLength);
    virtual Double          GetFocalLength() const;
    virtual void            SetProjectionCenter(PointF projCenter);
    virtual PointF          GetProjectionCenter() const;
    virtual void            SetWidth(Double width);
    virtual Double          GetWidth() const;
    virtual void            SetHeight(Double height);
    virtual Double          GetHeight() const;
    virtual Double          GetMouseX() const ;
    virtual Double          GetMouseY() const ;
    virtual bool            GetAcceptAnimMoves() const          ;
    virtual bool            GetContinueAnimationFlag() const    ;
    virtual void            SetAcceptAnimMoves(bool accept)     ;
    virtual bool            GetCacheAsBitmap() const;
    virtual void            SetCacheAsBitmap(bool enable);
    virtual void            SetFilters(const FilterSet* filters);
    virtual const FilterSet*GetFilters() const;
    virtual void            SetVisible(bool visible)            ;
    virtual bool            GetVisible() const                  ;
    virtual void            ForceShutdown () ;
    virtual RectF           GetBounds(const Matrix &t) const     ;
    virtual RectF           GetRectBounds(const Matrix &t) const ;
    virtual bool            PointTestLocal(const Render::PointF &pt, UInt8 hitTestMask = 0) const;
    struct TopMostDescr
    {
    };
    enum TopMostResult
    {
        TopMost_Found           = 1,
        TopMost_FoundNothing    = 2,
        TopMost_Continue        = 3
    };
    virtual TopMostResult       GetTopMostMouseEntity(const Render::PointF &pt, TopMostDescr* pdescr);
    virtual CharacterDef*   GetCharacterDef() const            = 0;
    virtual MovieDefImpl*   GetResourceMovieDef() const ;
    virtual FontManager*    GetFontManager() const      ;
    virtual InteractiveObject* GetTopParent(bool ignoreLockRoot = false) const;
    virtual Render::TreeContainer* GetRenderContainer() ;
    virtual void            Restart()                               ;
    virtual void            AdvanceFrame(bool nextFrame, float framePos = 0.0f);
    virtual bool            OnEvent(const EventId& ) ;
    virtual void            OnEventLoad()               ;
    virtual bool            OnUnloading();
public:
    virtual Log*            GetLog() const;
    virtual bool            IsVerboseAction() const;
    bool                        IsInteractiveObject() const
    {
        return (Flags & Mask_InteractiveObject) != 0;
    }
    InteractiveObject*          CharToInteractiveObject();
    virtual bool                IsUsedAsMask() const ;
    virtual void SetStateChangeFlags(UInt8 flags) ;
    virtual UInt8 GetStateChangeFlags() const ;
    virtual CharacterDef::CharacterDefType GetType() const ;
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
    mutable float           LastHitTestX;
    mutable Ptr<Render::TreeNode> pRenNode;
    GeomDataType*           pGeomData;
    PerspectiveDataType*    pPerspectiveData;
    IndirectTransformDataType* pIndXFormData;
    UInt16                  ClipDepth;
    mutable UInt16          Flags;
};
class CharacterHandle : public NewOverrideBase<StatMV_MovieClip_Mem>
{
};
class DisplayObject : public DisplayObjectBase
{
protected:
    mutable Ptr<CharacterHandle>    pNameHandle;
    union
    {
        DisplayObject*              pMaskCharacter;
        DisplayObject*              pMaskOwner;
    };
    struct ScrollRectInfo : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
    ScrollRectInfo*                 pScrollRect;
    UInt16                          Flags;
    virtual ASString        CreateNewInstanceName() const;
public:
    virtual DrawingContext* GetDrawingContext() ;
};
}}
namespace Scaleform { namespace GFx {
class InteractiveObject : public DisplayObject
{
    friend class DisplayObjContainer;
public:
    InteractiveObject*  pPlayNext;
    InteractiveObject*  pPlayPrev;
    union
    {
        InteractiveObject* pPlayNextOpt;
        InteractiveObject* pNextUnloaded;
    };
    InteractiveObject*  pPlayPrevOpt;
protected:
    Ptr<MovieDefImpl>               pDefImpl;
    UInt32      Flags;
    SInt16      TabIndex;
    UInt16      FocusGroupMask;
    UInt8       RollOverCnt;
public:
    virtual bool   IsFocusAllowed(MovieImpl* proot, unsigned controllerIdx) const;
    virtual bool   IsFocusAllowed(MovieImpl* proot, unsigned controllerIdx);
public:
    void                    (__cdecl *pDisplayCallback)(void*);
    void*                   DisplayCallbackUserPtr;
public:
    virtual bool            IsTabable() const;
    virtual bool            IsFocusRectEnabled() const;
    virtual bool            IsFocusEnabled(FocusMovedType = GFx_FocusMovedByKeyboard) const;
    virtual void            OnEventUnload();
    enum FocusEventType
    {
        KillFocus,
        SetFocus
    };
    virtual void            OnFocus(FocusEventType event,
        InteractiveObject* oldOrNewFocusCh, unsigned controllerIdx, FocusMovedType fmt);
    virtual void            OnGettingKeyboardFocus(unsigned controllerIdx, FocusMovedType) ;
    virtual bool            OnLosingKeyboardFocus
        (InteractiveObject* newFocusCh, unsigned controllerIdx, FocusMovedType fmt = GFx_FocusMovedByKeyboard);
    virtual RectF           GetFocusRect() const;
    virtual void            CloneInternalData(const InteractiveObject* src);
    virtual void            SetPause(bool pause)    ;
    virtual bool            OnKeyEvent(const EventId& id, int* pkeyMask);
    virtual bool            OnCharEvent(UInt32 wcharCode, unsigned controllerIdx);
    virtual bool            OnMouseWheelEvent(int mwDelta);
    virtual void            PropagateMouseEvent(const EventId& id);
    virtual bool            OnMouseEvent(const EventId& id)     ;
    virtual void            PropagateKeyEvent(const EventId& id, int* pkeyMask);
    virtual void            SetDisplayCallback(void (__cdecl * callback)(void*), void* userPtr);
    virtual void            DoDisplayCallback();
    virtual int             CheckAdvanceStatus(bool playingNow) ;
    virtual void            PropagateNoAdvanceGlobalFlag() ;
    virtual void            PropagateNoAdvanceLocalFlag() ;
    virtual void            PropagateFocusGroupMask(unsigned mask)
    {
        FocusGroupMask = (UInt16)mask;
    }
};
inline
InteractiveObject* DisplayObjectBase::CharToInteractiveObject()
{
    return IsInteractiveObject() ? static_cast<InteractiveObject*>(this) : 0;
}
}}
namespace Scaleform { namespace GFx {
class DisplayList : public NewOverrideBase<StatMV_MovieClip_Mem>
{
public:
    class DisplayEntry
    {
    private:
        DisplayObjectBase*          pCharacter;
    public:
        unsigned                    TreeIndex;
    public:
        DisplayObjectBase* GetDisplayObject() const
        {
            return pCharacter;
        }
    };
private:
    ArrayLH<DisplayEntry>  DisplayObjectArray;
public:
    UPInt           GetCount() const        { return DisplayObjectArray.GetSize(); }
    DisplayObjectBase*  GetDisplayObject(UPInt index) const  { return DisplayObjectArray[index].GetDisplayObject(); }
};
}}
namespace Scaleform { namespace GFx {
class DisplayObjContainer : public InteractiveObject
{
protected:
    DisplayList         mDisplayList;
public:
    virtual void        PropagateFocusGroupMask(unsigned mask);
};
}}
namespace Scaleform { namespace GFx {
void DisplayObjContainer::PropagateFocusGroupMask(unsigned mask)
{
    InteractiveObject::PropagateFocusGroupMask(mask);
    for (UPInt i = 0, n = mDisplayList.GetCount(); i < n; ++i)
    {
        InteractiveObject* ch = mDisplayList.GetDisplayObject(i)->CharToInteractiveObject();
        if (ch)
        {
            ch->FocusGroupMask = (UInt16)mask;
            ch->PropagateFocusGroupMask(mask);
        }
    }
}
}}
}   // namespace ns_Scaleform_GFx_DisplayObjContainer_PropagateFocusGroupMask

// @f4 0x14220a3d0  Scaleform/gfx/GFx_DisplayObjContainer.cpp:278
namespace ns_Scaleform_GFx_DisplayObjContainer_PropagateKeyEvent {
struct CountedPtr;

struct DisplayObjContainer;

void Scaleform_GFx_DisplayList_PropagateKeyEvent(void* self, void* arg1, void* arg2);
void Scaleform_RefCountNTSImpl_Release(CountedPtr*);

struct DisplayObjContainer {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual bool unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual void unk270();
    virtual void unk278();
    virtual void unk280();
    virtual void unk288();
    virtual void unk290();
    virtual void unk298();
    virtual void unk2a0();
    virtual void unk2a8();
    virtual void unk2b0();
    virtual void unk2b8();
    virtual void unk2c0();
    virtual void unk2c8();
    virtual void unk2d0();
    virtual void unk2d8();
    virtual void unk2e0();
    virtual void unk2e8();
    virtual void unk2f0();
    virtual void unk2f8();
    virtual void unk300(void* arg1, void* arg2);

    long refCount;
    char unk0C[0xCC];
    char subD8[0x228];
};

void Scaleform_GFx_DisplayObjContainer_PropagateKeyEvent(DisplayObjContainer* self, void* id, void* pkeyMask)
{
    if (self)
        ++self->refCount;

    if (self->unk1d8())
    {
        Scaleform_GFx_DisplayList_PropagateKeyEvent(self->subD8, id, pkeyMask);
        self->unk300(id, pkeyMask);
    }

    Scaleform_RefCountNTSImpl_Release((CountedPtr*)self);
}
}   // namespace ns_Scaleform_GFx_DisplayObjContainer_PropagateKeyEvent

// @f4 0x14220a440  Scaleform/gfx/GFx_DisplayObjContainer.cpp:255
namespace ns_Scaleform_GFx_DisplayObjContainer_PropagateMouseEvent {
struct EventId
{
    int32_t Id;
    uint8_t unk04[0x0d];
    int8_t ControllerIndex;
};

struct MovieImpl
{
    uint8_t unk00[0x2220];
    uint32_t MouseCursorCount;
};

struct ASMovieRootBase
{
    uint8_t unk00[0x10];
    MovieImpl* sub;
};

struct Result
{
    virtual void unk00();
    virtual void ToAvmInteractiveObjBase();
    virtual void ToAvmSpriteBase();
    virtual void ToAvmButttonBase();
    virtual void ToAvmTextFieldBase();
    virtual void ToAvmDispContainerBase();
    virtual void GetAbsolutePath();
    virtual void HasEventHandler();
    virtual void process(EventId* data);
};

struct AvmDisplayObjBase
{
    virtual void unk00();
    virtual void ToAvmInteractiveObjBase();
    virtual void ToAvmSpriteBase();
    virtual void ToAvmButttonBase();
    virtual void ToAvmTextFieldBase();
    virtual Result* getResult();
};

struct DisplayObjContainer
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual bool shouldProcess();

    int32_t counter;
    uint8_t unk0c[0x14];
    ASMovieRootBase* subHolder;
    uint8_t fill28[0x45];
    uint8_t stateIndex;
    uint8_t unk6e[0x6a];
    uint8_t contextD8[1];
};

void Scaleform_GFx_InteractiveObject_DoMouseDrag(DisplayObjContainer* object, int value, MovieImpl* sub);
void Scaleform_GFx_DisplayList_PropagateMouseEvent(uint8_t* context, EventId* data);
void* Scaleform_RefCountNTSImpl_Release(DisplayObjContainer* object);

void* Scaleform_GFx_DisplayObjContainer_PropagateMouseEvent(DisplayObjContainer* object, EventId* id)
{
    if (object)
        ++object->counter;

    if (id->Id == 8)
    {
        MovieImpl* sub = object->subHolder->sub;
        if (sub->MouseCursorCount > 0u)
            Scaleform_GFx_InteractiveObject_DoMouseDrag(object, static_cast<int>(id->ControllerIndex), sub);
    }

    if (object->shouldProcess())
    {
        Scaleform_GFx_DisplayList_PropagateMouseEvent(object->contextD8, id);

        uint8_t index = object->stateIndex;
        if (index)
        {
            uint32_t* slots = reinterpret_cast<uint32_t*>(object);
            AvmDisplayObjBase* handler = reinterpret_cast<AvmDisplayObjBase*>(slots + index);
            Result* result = handler->getResult();
            result->process(id);
        }
    }

    return Scaleform_RefCountNTSImpl_Release(object);
}
}   // namespace ns_Scaleform_GFx_DisplayObjContainer_PropagateMouseEvent

// @f4 0x14220a5a0  Scaleform/kernel/sf_array.h:503
namespace ns_Scaleform_ArrayBase_PushBack_AmpMovieObjectDesc {
struct Object
{
    void** items;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_AmpMovieObjectDesc(Object* object, Object* target, uint64_t count);
void Scaleform_RefCountImpl_AddRef(void* source);

void Scaleform_ArrayBase_PushBack_AmpMovieObjectDesc(Object* object, void* const& val)
{
    Scaleform_ArrayDataBase_ResizeNoConstruct_AmpMovieObjectDesc(object, object, object->count + 1);
    void** last = &object->items[object->count - 1];
    if (last != NULL)
    {
        if (val != NULL)
            Scaleform_RefCountImpl_AddRef(val);
        *last = val;
    }
}
}   // namespace ns_Scaleform_ArrayBase_PushBack_AmpMovieObjectDesc

// @f4 0x14220a600  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_AmpMovieObjectDesc {
struct Object
{
    void** items;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_AmpMovieObjectDesc(Object* object, Object* target, uint64_t count);
void Scaleform_RefCountImpl_AddRef(void* source);

void Scaleform_ArrayData_PushBack_AmpMovieObjectDesc(Object* object, void* const& val)
{
    Scaleform_ArrayDataBase_ResizeNoConstruct_AmpMovieObjectDesc(object, object, object->count + 1);
    void** last = &object->items[object->count - 1];
    if (last != NULL)
    {
        if (val != NULL)
            Scaleform_RefCountImpl_AddRef(val);
        *last = val;
    }
}
}   // namespace ns_Scaleform_ArrayData_PushBack_AmpMovieObjectDesc

// @f4 0x14220a6a0  Scaleform/gfx/GFx_DisplayObjContainer.cpp:204
namespace ns_Scaleform_GFx_DisplayObjContainer_RemoveDisplayObject_int {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object;
struct DisplayObjContainer;

struct Object
{
    int m0; // +0x0
};

struct DisplayObjContainer
{
    void RemoveDisplayObject(int depth, Object* id);
    uint8_t pad0[0xd8];
    unsigned char md8; // +0xd8
};

void Scaleform_GFx_DisplayObjectBase_SetDirtyFlag(void*);
void Scaleform_GFx_DisplayList_RemoveDisplayObject_int(void*, void*, int, void*);

// src: PC_PDB_2019 0x14220a6a0
void DisplayObjContainer::RemoveDisplayObject(int depth, Object* id)
{
    {
        int tmp;
        tmp = id->m0;
        Scaleform_GFx_DisplayList_RemoveDisplayObject_int(&this->md8, this, depth, &tmp);
    }
    Scaleform_GFx_DisplayObjectBase_SetDirtyFlag(this);
}
}   // namespace ns_Scaleform_GFx_DisplayObjContainer_RemoveDisplayObject_int

// @f4 0x14220a6e0  Scaleform/gfx/GFx_DisplayObjContainer.cpp:211
namespace ns_Scaleform_GFx_DisplayObjContainer_RemoveDisplayObject_DisplayObjectBase {
struct DisplayObjContainer;

struct DisplayObjContainer
{
    uint8_t pad0[0xd8];
    unsigned char md8; // +0xd8
};

void* Scaleform_GFx_DisplayList_FindDisplayIndex_DisplayObjectBase(void*);
void Scaleform_GFx_DisplayList_RemoveEntryAtIndex(void*, void*, void*);

void Scaleform_GFx_DisplayObjContainer_RemoveDisplayObject_DisplayObjectBase(DisplayObjContainer* apArg1)
{
    void* result = Scaleform_GFx_DisplayList_FindDisplayIndex_DisplayObjectBase(&apArg1->md8);
    if ((__int64)result >= 0)
    {
        Scaleform_GFx_DisplayList_RemoveEntryAtIndex(&apArg1->md8, apArg1, result);
    }
}
}   // namespace ns_Scaleform_GFx_DisplayObjContainer_RemoveDisplayObject_DisplayObjectBase

// @f4 0x14220a720  Scaleform/gfx/GFx_DisplayObjContainer.cpp:179
namespace ns_Scaleform_GFx_DisplayObjContainer_ReplaceDisplayObject {
// src: PC_PDB_2019 0x14220a720
namespace Scaleform {
namespace GFx {

class CharPosInfo;
class DisplayObjectBase;
class DisplayObject;

struct ASStringNode
{
    char pad[0x20];
    unsigned int Size;
};

class ASString
{
public:
    ASStringNode* pNode;
    bool IsEmpty() const { return pNode->Size == 0; }
};

class ASMovieRootBase
{
public:
    struct VTable
    {
        void* slots[40];
        void (*Slot40)(ASMovieRootBase* self, DisplayObjectBase* ch); // +0x140
    };
    VTable* vtbl;
};

class DisplayObjectBase
{
public:
    void* vtbl;
    char pad08[0x18];
    ASMovieRootBase* pASRoot; // +0x20
    char pad28[0x42];
    volatile unsigned char FlagsLo; // +0x6a
    unsigned char FlagsHi;    // +0x6b

    bool IsDisplayObject() const { return (FlagsHi & 1) != 0; }
    bool IsFlag7() const { unsigned char f = FlagsLo >> 7; return f & 1; }
    DisplayObject* CharToDisplayObject_Unsafe() { return (DisplayObject*)this; }
    void SetDirtyFlag();
};

class DisplayObject : public DisplayObjectBase
{
public:
    void SetName(const ASString& name);
};

class DisplayList
{
public:
    void ReplaceDisplayObject(DisplayObjectBase* powner, const CharPosInfo& pos, DisplayObjectBase* ch);
};

class DisplayObjContainer : public DisplayObjectBase
{
public:
    char pad70[0x68];
    DisplayList mDisplayList; // +0xd8

    void ReplaceDisplayObject(const CharPosInfo& pos, DisplayObjectBase* ch, const ASString& name);
};

void DisplayObjContainer::ReplaceDisplayObject(const CharPosInfo& pos, DisplayObjectBase* ch, const ASString& name)
{
    if (!name.IsEmpty() && IsDisplayObject())
        ch->CharToDisplayObject_Unsafe()->SetName(name);
    mDisplayList.ReplaceDisplayObject(this, pos, ch);
    if (!name.IsEmpty() && ch->IsFlag7())
        pASRoot->vtbl->Slot40(pASRoot, ch);
    SetDirtyFlag();
}

}
}
}   // namespace ns_Scaleform_GFx_DisplayObjContainer_ReplaceDisplayObject

// @f4 0x14220a7b0  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_AmpMovieObjectDesc {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void Virtual10();
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
class AmpMovieObjectDesc;
}

namespace Scaleform {
template <class C>
class Ptr
{
    C* pObject;
};
}

namespace Scaleform {
// src: PC_PDB_2019 0x14220a7b0
template <>
void ArrayDataBase<Scaleform::Ptr<Scaleform::AmpMovieObjectDesc>, AllocatorLH<Scaleform::Ptr<Scaleform::AmpMovieObjectDesc>, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::Ptr<Scaleform::AmpMovieObjectDesc>, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::Ptr<Scaleform::AmpMovieObjectDesc>*)Allocator::Realloc(Data, sizeof(Scaleform::Ptr<Scaleform::AmpMovieObjectDesc>) * newCapacity);
        } else {
            Data = (Scaleform::Ptr<Scaleform::AmpMovieObjectDesc>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Ptr<Scaleform::AmpMovieObjectDesc>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_AmpMovieObjectDesc

// @f4 0x14220a860  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_uchar_AllocatorGH {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;


    template<class T, int SID>
    struct AllocatorGH
    {
        static void Construct(void* p, const T& source)
        {
            ::new (p) T(source);
        }

        static void ConstructArray(void* p, UPInt count)
        {
            T* pdata = static_cast<T*>(p);
            for (UPInt i = 0; i < count; ++i)
                ::new (pdata + i) T;
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x14220a860
        void Resize(UPInt newSize)
        {
            UPInt oldSize = this->Size;
            BaseType::ResizeNoConstruct(this, newSize);
            if (newSize > oldSize)
                Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
        }
    };

    template void ArrayData<unsigned char, AllocatorGH<unsigned char, 2>, ArrayDefaultPolicy>::Resize(UPInt newSize);
}
}   // namespace ns_Scaleform_ArrayData_Resize_uchar_AllocatorGH

// @f4 0x14220a8e0  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_AmpMovieObjectDesc {
namespace Scaleform {

typedef unsigned __int64 UPInt;

template <class T, int Stat>
struct AllocatorLH
{
};

struct ArrayDefaultPolicy
{
    UPInt Capacity;
    UPInt GetCapacity() const { return Capacity; }
};

class AmpMovieObjectDesc;
}
void Scaleform_RefCountImpl_Release(Scaleform::AmpMovieObjectDesc* p);
namespace Scaleform {
class AmpMovieObjectDesc
{
};

template <class T>
class Ptr
{
public:
    T* pObject;
    ~Ptr() { if (pObject) Scaleform_RefCountImpl_Release(pObject); }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    T* Data;
    UPInt Size;
    SizePolicy Policy;

    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);
};

// src: PC_PDB_2019 0x14220a8e0
template <>
void ArrayDataBase<Ptr<AmpMovieObjectDesc>, AllocatorLH<Ptr<AmpMovieObjectDesc>, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
{
    UPInt oldSize = Size;
    if (newSize < oldSize)
    {
        UPInt count = oldSize - newSize;
        Ptr<AmpMovieObjectDesc>* p = Data + newSize + count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~Ptr();
        if (newSize < (Policy.GetCapacity() >> 1))
            Reserve(pheapAddr, newSize);
    }
    else if (newSize > Policy.GetCapacity())
    {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}


}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_AmpMovieObjectDesc

// @f4 0x14220aaa0  Scaleform/gfx/GFx_DisplayObjContainer.cpp:733
namespace ns_Scaleform_GFx_DisplayObjContainer_SetStateChangeFlags {
namespace Scaleform { namespace GFx {
class DisplayObjectBase {
public:
    virtual ~DisplayObjectBase();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void v2d();
    virtual void v2e();
    virtual void v2f();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v3a();
    virtual void v3b();
    virtual void v3c();
    virtual void v3d();
    virtual void v3e();
    virtual void v3f();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v4a();
    virtual void v4b();
    virtual void v4c();
    virtual void v4d();
    virtual void v4e();
    virtual void SetStateChangeFlags(unsigned char flags);   // 278
};
class DisplayList {
public:
    struct DisplayEntry {
        DisplayObjectBase* GetDisplayObject() const { return pCharacter; }
        DisplayObjectBase* pCharacter;
        uint64_t unk08;
    };
    unsigned long long GetCount() const { return Size; }
    DisplayObjectBase* GetDisplayObject(unsigned long long index) const { return Data[index].GetDisplayObject(); }
    DisplayEntry* Data;           // 00
    unsigned long long Size;      // 08
};
class InteractiveObject : public DisplayObjectBase {
public:
    virtual void SetStateChangeFlags(unsigned char flags) {
        Flags &= ~0xF0000u;
        Flags |= (flags & 0xFu) << 16;
    }
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint32_t Flags;   // b8
    uint32_t unkbc;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
};
class DisplayObjContainer : public InteractiveObject {
public:
    virtual void SetStateChangeFlags(unsigned char flags);
    DisplayList mDisplayList;   // d8
};
}}

using namespace Scaleform::GFx;

// src: PC_PDB_2019 0x14220aaa0
void DisplayObjContainer::SetStateChangeFlags(unsigned char flags) {
    InteractiveObject::SetStateChangeFlags(flags);
    unsigned long long n = mDisplayList.GetCount();
    for (unsigned long long i = 0; i < n; ++i)
        mDisplayList.GetDisplayObject(i)->SetStateChangeFlags(flags);
}
}   // namespace ns_Scaleform_GFx_DisplayObjContainer_SetStateChangeFlags

// @f4 0x14220ab20  Scaleform/gfx/GFx_DisplayObjContainer.cpp:846
void Scaleform_GFx_DisplayObjectBase_UpdateViewAndPerspective(void* self);

class Item
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
};

struct ItemArray
{
    uint8_t unk000[0xd8];
    Item** items;
    uint64_t count;
};

void Scaleform_GFx_DisplayObjContainer_UpdateViewAndPerspective(ItemArray* self)
{
    Scaleform_GFx_DisplayObjectBase_UpdateViewAndPerspective(self);

    uint64_t count = self->count;
    if (count != 0)
    {
        uint64_t offset = 0;
        do
        {
            Item* item = *(Item**)((uint8_t*)self->items + offset);
            if (item != 0)
                item->unk60();
            offset += 0x10;
            --count;
        } while (count != 0);
    }
}

// @f4 0x142b1b0c0  Scaleform/kernel/sf_array.h:100
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Scaleform_Render_Matrix3x4_float_Identity;

// Sets the global matrix to identity.
void init_Scaleform_Render_Matrix3x4_float_Identity_GFx_DisplayObjContainer()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.entry[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[2][2] = 1.0f;
}
