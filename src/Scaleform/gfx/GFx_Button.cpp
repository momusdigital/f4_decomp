// Functions of Scaleform/gfx/GFx_Button in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>

// @f4 0x142273400  Scaleform/gfx/GFx_InteractiveObject.h:340
namespace ns_Scaleform_GFx_InteractiveObject_ModifyOptimizedPlayListLocal_Button {
struct InteractiveObject
{
    uint8_t pad0[0x6a];
    unsigned char m6a; // +0x6a
    uint8_t pad6b[0x4d];
    unsigned int mFlags; // +0xb8
    void ModifyOptimizedPlayListLocal();
};

int Scaleform_GFx_InteractiveObject_AddToOptimizedPlayList(void*);

void InteractiveObject::ModifyOptimizedPlayListLocal()
{
    unsigned int flags = mFlags;
    unsigned char isOptimized;
    if (((uint8_t)(flags >> 21) & 1) != 0)
    {
        if (((uint8_t)(flags >> 22) & 1) != 0)
        {
            goto L_shared;
        }
        isOptimized = 1;
    }
    else
    {
    L_shared: ;
        isOptimized = 0;
    }
    if ((flags & 0xc) == 0)
    {
        uint8_t stateBits = m6a;
        stateBits >>= 6;
        stateBits = (uint8_t)~stateBits;
        if ((stateBits & 1) != 0)
        {
            switch ((int)(isOptimized == 0))
            {
            case 1:
                Scaleform_GFx_InteractiveObject_AddToOptimizedPlayList(this);
                break;
            case -1:
                mFlags = mFlags | 0x400000u;
                break;
            }
            return;
        }
    }
    if (isOptimized != 0)
    {
        mFlags = mFlags | 0x400000u;
    }
}
}   // namespace ns_Scaleform_GFx_InteractiveObject_ModifyOptimizedPlayListLocal_Button

// @f4 0x142273460  Scaleform/kernel/sf_array.h:430
namespace ns_Scaleform_ArrayBase_ctor_Button {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};


Object* Scaleform_ArrayBase_ctor_Button(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_ArrayBase_ctor_Button

// @f4 0x142273480  Scaleform/kernel/sf_array.h:219
namespace ns_Scaleform_ArrayData_ctor_Button {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};


Object* Scaleform_ArrayData_ctor_Button(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_ArrayData_ctor_Button

// @f4 0x1422734a0  Scaleform/kernel/sf_array.h:88
namespace ns_Scaleform_ArrayDataBase_ctor_Button {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};


Object* Scaleform_ArrayDataBase_ctor_Button(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_ArrayDataBase_ctor_Button

// @f4 0x1422734c0  Scaleform/kernel/sf_array.h:873
namespace ns_Scaleform_ArrayLH_ctor_Button {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};


Object* Scaleform_ArrayLH_ctor_Button(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_ArrayLH_ctor_Button

// @f4 0x1422736c0  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_Button {
// src: PC_PDB_2019 0x1422736c0
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Free(void* p);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
	class RefCountNTSImpl
	{
	public:
		void Release() const;
	};
}

struct Elem
{
	Scaleform::RefCountNTSImpl* m_p;
	char m_pad[8];

	~Elem()
	{
		if (m_p != 0)
			m_p->Release();
	}
};

class Array
{
public:
	Elem* m_pData;
	unsigned __int64 m_uiSize;

	~Array();
};

// src: PC_PDB_2019 0x1422736c0
Array::~Array()
{
	Elem* pData = m_pData;
	unsigned __int64 uiCount = m_uiSize;
	Elem* p = &pData[uiCount - 1];
	if (uiCount != 0)
	{
		do
		{
			p->~Elem();
			--p;
		} while (--uiCount != 0);
	}

	MemoryHeap& mgr = *Scaleform_Memory_pGlobalHeap;
	mgr.Free(m_pData);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_Button

// @f4 0x142273840
namespace ns_Scaleform_GFx_Button_scalar_deleting_dtor {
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
void Scaleform_GFx_Button_dtor(void*, int);

void* Scaleform_GFx_Button_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_Button_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_Button_scalar_deleting_dtor

// @f4 0x142273880  Scaleform/gfx/GFx_Button.cpp:778
namespace ns_Scaleform_GFx_Button_AdvanceFrame {
namespace Scaleform {
class String;

namespace GFx {
class AvmInteractiveObjBase;
class AvmTextFieldBase;
class AvmButtonBase;
class AvmDisplayObjContainerBase;
class AvmSpriteBase;

class EventId {
public:
    enum IdCode { Event_EnterFrame = 2 };

    explicit EventId(IdCode id)
        : Id(id), WcharCode(0), KeyCode(0), AsciiCode(0)
    {
    }

private:
    IdCode Id;
    unsigned int WcharCode;
    unsigned int KeyCode;
    unsigned char AsciiCode;
    union PointerState {
        struct Components {
            unsigned char ButtonId;
            unsigned char ControllerIndex;
            unsigned char KeyModifiers;
            unsigned char RollOverCount;
        };

        PointerState()
        {
            Values.ButtonId = 0;
            Values.ControllerIndex = 0xff;
            Values.KeyModifiers = 0;
            Values.RollOverCount = 0;
        }

        Components Values;
        unsigned int Packed;
    } Pointer;
};

class AvmCharacterBase {
public:
    virtual ~AvmCharacterBase();
    virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase();
    virtual AvmTextFieldBase* ToAvmTextFieldBase();
    virtual AvmButtonBase* ToAvmButtonBase();
    virtual AvmDisplayObjContainerBase* ToAvmDisplayObjContainerBase();
    virtual AvmSpriteBase* ToAvmSpriteBase();
    virtual const char* GetAbsolutePath(String* path) const;
    virtual bool HasEventHandler(const EventId& event) const;
    virtual bool OnEvent(const EventId& event);
};

class AvmButtonBase : public AvmCharacterBase {};

class Button {
public:
    virtual void AdvanceFrame(bool nextFrame, float framePos);

private:
    AvmCharacterBase* GetAvmObj()
    {
        return reinterpret_cast<AvmCharacterBase*>(reinterpret_cast<unsigned char*>(this) +
                                                  AvmObjOffset * sizeof(unsigned int));
    }

    unsigned char interactiveObjectData[0x65];
    unsigned char AvmObjOffset;
};

// src: PC_PDB_2019 0x142273880
void Button::AdvanceFrame(bool nextFrame, float)
{
    if (nextFrame && AvmObjOffset) {
        const EventId event(EventId::Event_EnterFrame);
        GetAvmObj()->ToAvmButtonBase()->OnEvent(event);
    }
}
}
}
}   // namespace ns_Scaleform_GFx_Button_AdvanceFrame

// @f4 0x1422738d0  Scaleform/gfx/GFx_Button.cpp:794
namespace ns_Scaleform_GFx_Button_CheckAdvanceStatus {
struct Button
{
    uint8_t unk00[0x6a];
    uint8_t flags6a;
    uint8_t unk6b[0xb8 - 0x6b];
    uint8_t flagsb8;
};

int Scaleform_GFx_Button_CheckAdvanceStatus(Button* object, bool playingNow)
{
    int result = 0;

    if ((object->flagsb8 & 0xc) == 0)
    {
        uint8_t bit = (uint8_t)(object->flags6a >> 6);
        if ((uint8_t)~bit & 1)
        {
            result = (playingNow == 0) ? 1 : 0;
            return result;
        }
    }

    if (playingNow != 0)
        result = -1;

    return result;
}
}   // namespace ns_Scaleform_GFx_Button_CheckAdvanceStatus

// @f4 0x142273900  Scaleform/kernel/sf_array.h:457
void Scaleform_ArrayDataBase_ResizeNoConstruct_Button(void*, void*, int);

void Scaleform_ArrayBase_Clear_Button(void* apArg1)
{
    Scaleform_ArrayDataBase_ResizeNoConstruct_Button(apArg1, apArg1, 0);
}

// @f4 0x142273910  Scaleform/gfx/GFx_Button.cpp:664
namespace ns_Scaleform_GFx_Button_ClearRenderTreeForState {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_Button.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142273910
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
public:
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform { namespace GFx {
enum StatMovieData
{
    StatMD_Default = StatGroup_GFxMovieData,
    StatMD_Mem,
      StatMD_CharDefs_Mem,
      StatMD_ShapeData_Mem,
      StatMD_Tags_Mem,
      StatMD_Fonts_Mem,
      StatMD_Images_Mem,
      StatMD_ASBinaryData_Mem,
      StatMD_Other_Mem,
    StatMD_Time,
      StatMD_Load_Tks,
      StatMD_Bind_Tks
};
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
namespace Scaleform { namespace GFx {
class InteractiveObject;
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
}}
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
struct Scale9Grid : public NewOverrideBase<StatMD_CharDefs_Mem>
{
};
class CharacterDef : public Resource
{
};
}}
namespace Scaleform {
namespace GFx {
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class StateBag : public FileTypeConstants
{
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
public:
    virtual ~LogBase () ;
};
}}
namespace Scaleform { namespace Render {
class TreeCacheNode;
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
    template <class C> class DisplayHandle;
    template<class C> struct NonlocalCloneArg;
}
    using ContextImpl::Context;
    using ContextImpl::ContextData_ImplMixin;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
struct EntryPage;
struct SnapshotPage;
class EntryData;
class EntryChange;
class Entry
{
protected:
    union {
        Entry*      pPrev;
        EntryChange*pChange;
    };
    union {
        Entry*      pNext;
        UPInt       RefCount;
    };
    EntryData*      pNative;
    TreeCacheNode*  pRenderer;
    Entry*          pParent;
public:
    inline const EntryData* GetReadOnlyDataBase() const;
    inline Entry*       GetParent() const { return pParent; }
};
class EntryData
{
public:
    UInt16      Flags;
};
class EntryRef
{
    EntryPage* pPage;
    unsigned   Index;
public:
    inline EntryRef(const Entry* pentry);
    inline EntryData*       GetData() const;
};
struct EntryPageBase : public ListNode<EntryPageBase>
{
    SnapshotPage*   pSnapshotPage;
};
enum {
    EntryPageAllocAlign = 0x1000,
    EntryPageAllocSize  = 0x1000 - sizeof(void*),
    PageEntryCount      = (EntryPageAllocSize - sizeof(EntryPageBase)) / sizeof(Entry)
};
struct EntryPage : public EntryPageBase
{
    Entry           Entries[PageEntryCount];
};
struct SnapshotPage : public ListNode<SnapshotPage>
{
    EntryData*      pData[PageEntryCount];
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
    typedef ContextImpl::EntryData      EntryData;
};
const EntryData* Entry::GetReadOnlyDataBase() const
{
    return EntryRef(this).GetData();
}
EntryRef::EntryRef(const Entry* pentry)
{
    pPage = (EntryPage*)( ((UPInt)pentry) & ~(UPInt)(EntryPageAllocAlign-1) );
    Index = unsigned(pentry - &pPage->Entries[0]);
}
EntryData* EntryRef::GetData() const
{
    return pPage->pSnapshotPage->pData[Index];
}
template <class C, class B>
class ContextData_ImplMixin : public B
{
};
}}}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry
{
public:
    class NodeData : public Context::EntryData
    {
    };
    inline TreeNode*  GetParent() const;
};
class TreeNodeArray
{
public:
    enum {
        FixedStoreSize = 2,
        FirstNodeSize  = 2,
        RoundMultiple  = 4,
        RoundMask      = RoundMultiple-1
    };
    struct ArrayData
    {
        int    RefCount;
        UPInt           Size;
    };
    union  {
        TreeNode*  pNodes[FixedStoreSize];
        UPInt      pData[FixedStoreSize];
    };
    static bool       hasArrayDataBit(UPInt data)  { return (data & 1) != 0; }
    static ArrayData* toArrayData(UPInt data)      { return (ArrayData*)(data & ~(UPInt)1); }
    bool        hasArrayData() const  { return hasArrayDataBit(pData[0]); }
    ArrayData*  getArrayData() const  { return toArrayData(pData[0]); }
public:
    UPInt GetSize() const
    {
        if (!pNodes[0])
            return 0;
        if (hasArrayData())
            return getArrayData()->Size;
        return pNodes[1] ? 2 : 1;
    }
};
class TreeContainer : public TreeNode
{
public:
    class NodeData : public ContextData_ImplMixin<NodeData, TreeNode::NodeData>
    {
    public:
        TreeNodeArray Children;
    };
     inline const NodeData* GetReadOnlyData() const { return (const NodeData*)Entry::GetReadOnlyDataBase(); }
    void        Remove(UPInt index, UPInt count);
    UPInt       GetSize() const
    {
        return GetReadOnlyData()->Children.GetSize();
    }
};
inline TreeNode* TreeNode::GetParent() const
{
    return static_cast<TreeNode*>(Context::Entry::GetParent());
}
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
public:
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
namespace Scaleform {
namespace GFx {
class ExecuteTag
{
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
class ButtonDef : public CharacterDef
{
};
}}
namespace Scaleform { namespace GFx {
class Button : public InteractiveObject
{
public:
    enum ButtonState
    {
        Up,
        Over,
        Down,
        Hit,
        StatesCount
    };
    struct CharToRec
    {
    };
    typedef ArrayLH<CharToRec>  StateCharArray;
protected:
    ButtonDef*                          pDef;
    struct StateCharacters
    {
        Ptr<Render::TreeContainer> pRenNode;
        StateCharArray             Characters;
    }                                   States[StatesCount];
public:
    void                    ClearRenderTreeForState(ButtonState state);
};
}}
namespace Scaleform { namespace GFx {
void Button::ClearRenderTreeForState(ButtonState state)
{
    if (States[state].pRenNode)
    {
        States[state].pRenNode->Remove(0, States[state].pRenNode->GetSize());
        if (States[state].pRenNode->GetParent())
        {
            GetRenderContainer()->Remove(0, 1);
        }
    }
}
}}
}   // namespace ns_Scaleform_GFx_Button_ClearRenderTreeForState

// @f4 0x142273980  Scaleform/gfx/GFx_Button.cpp:697
namespace ns_Scaleform_GFx_Button_CreateCharacters {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct AvmButtonBase
{
    virtual void unknown000() = 0;
    virtual void ToAvmInteractiveObjBase() = 0;
    virtual void ToAvmSpriteBase() = 0;
    virtual void ToAvmButttonBase() = 0;
    virtual void ToAvmTextFieldBase() = 0;
    virtual void ToAvmDispContainerBase() = 0;
    virtual void GetAbsolutePath() = 0;
    virtual void HasEventHandler() = 0;
    virtual void OnEvent() = 0;
    virtual void OnEventLoad() = 0;
    virtual void OnEventUnload() = 0;
    virtual void OnUnloading() = 0;
    virtual void ActsAsButton() = 0;
    virtual void GetCursorType() = 0;
    virtual void CloneInternalData() = 0;
    virtual void CopyPhysicalProperties() = 0;
    virtual void OnFocus() = 0;
    virtual void OnGettingKeyboardFocus() = 0;
    virtual void OnKeyEvent() = 0;
    virtual void OnLosingKeyboardFocus() = 0;
    virtual void IsFocusEnabled() = 0;
    virtual void IsTabable() = 0;
    virtual void CreateCharacters() = 0;
};

struct AvmDisplayObjBase
{
    virtual void unknown000() = 0;
    virtual void ToAvmInteractiveObjBase() = 0;
    virtual void ToAvmSpriteBase() = 0;
    virtual AvmButtonBase* unknown018() = 0;
};

struct Button
{
    uint8_t unknown000[16][4];
    uint8_t OnEvent[0x2d];
    uint8_t unknown06d;
    void CreateCharacters();
};

void Button::CreateCharacters()
{
    if (unknown06d)
    {
        AvmDisplayObjBase* character = (AvmDisplayObjBase*)&unknown000[unknown06d];
        AvmButtonBase* state = character->unknown018();
        state->CreateCharacters();
    }
}
}   // namespace ns_Scaleform_GFx_Button_CreateCharacters

// @f4 0x1422739b0  Scaleform/gfx/GFx_Button.cpp:879
namespace ns_Scaleform_GFx_Button_CreateStateRenderContainer {
// src: PC_PDB_2019 0x1422739b0

namespace Scaleform {
    template <class T>
    class Ptr {
    public:
        T* pObject;

        Ptr() : pObject(nullptr) {}
        Ptr(const Ptr& rhs) : pObject(rhs.pObject) {}
        Ptr(T* ptr) : pObject(ptr) {}
    };

    class MemoryHeap {
    public:
        virtual ~MemoryHeap();
        virtual void CreateArena();
        virtual void DestroyArena();
        virtual bool ArenaIsEmpty();
        virtual MemoryHeap* CreateHeap();
        virtual void SetLimitHandler();
        virtual void SetLimit();
        virtual void AddRef();
        virtual void Release();
        virtual void* AllocAligned(unsigned __int64 size, unsigned __int64 align, const void* allocInfo);
        virtual void* Alloc(unsigned __int64 size, const void* allocInfo);
    };

    namespace Render {
        namespace ContextImpl {
            struct Context {
                Scaleform::MemoryHeap* pHeap;
            };

            struct Entry {
                char pad00[8];
                unsigned __int64 RefCount;
            };
        }

        namespace TreeNode {
            struct NodeData {
                const unsigned char* virtualTable;
                char pad08[0x88];
            };
        }

        struct TreeNodeArray {
            unsigned __int64 pData[2];
        };

        class TreeContainer : public ContextImpl::Entry {
        public:
            struct NodeData : TreeNode::NodeData {
                TreeNodeArray Children;
            };
        };
    }

    namespace GFx {
        class DisplayObjectBase {
        public:
            char pad00[216];
        };

        class InteractiveObject : public DisplayObjectBase {
        };

        class ButtonDef;

        class Button : public InteractiveObject {
        public:
            enum ButtonState {
                Up = 0,
                Over = 1,
                Down = 2,
                HitTest = 3
            };

            ButtonDef* pDef;

            struct StateCharacters {
                Scaleform::Ptr<Scaleform::Render::TreeContainer> pRenNode;
                char pad08[24];
            };

            StateCharacters States[4];
            int LastMouseFlags;
            int mMouseFlags;
            int MouseState;

            Scaleform::Ptr<Scaleform::Render::TreeContainer> CreateStateRenderContainer(ButtonState buttonState);
        };
    }
}

extern "C" Scaleform::Render::ContextImpl::Context* Scaleform_GFx_DisplayObjectBase_GetRenderContext(Scaleform::GFx::DisplayObjectBase* displayObj);
extern "C" void* Scaleform_Render_ContextImpl_Context_createEntryHelper(Scaleform::Render::ContextImpl::Context* context, void* nodeData);
extern "C" void Scaleform_Render_ContextImpl_Entry_destroyHelper(Scaleform::Render::ContextImpl::Entry* entry);
extern "C" void Scaleform_Render_TreeNode_NodeData_ctor_EntryData(Scaleform::Render::TreeNode::NodeData* nodeData, int type);
extern "C" const unsigned char Scaleform_Render_TreeContainer_NodeData_vftable[];

Scaleform::Ptr<Scaleform::Render::TreeContainer> Scaleform::GFx::Button::CreateStateRenderContainer(ButtonState buttonState)
{
    Scaleform::Render::ContextImpl::Context* renderContext = Scaleform_GFx_DisplayObjectBase_GetRenderContext(this);
    Scaleform::Render::TreeContainer::NodeData* nodeData = (Scaleform::Render::TreeContainer::NodeData*)renderContext->pHeap->Alloc(160, nullptr);
    if (nodeData) {
        Scaleform_Render_TreeNode_NodeData_ctor_EntryData(nodeData, 2);
        nodeData->virtualTable = reinterpret_cast<const unsigned char*>(&Scaleform_Render_TreeContainer_NodeData_vftable);
        nodeData->Children.pData[1] = 0;
        nodeData->Children.pData[0] = 0;
    }
    Scaleform::Render::TreeContainer* entry = (Scaleform::Render::TreeContainer*)Scaleform_Render_ContextImpl_Context_createEntryHelper(renderContext, nodeData);

    Scaleform::Render::TreeContainer* pOld = this->States[buttonState].pRenNode.pObject;
    if (pOld) {
        if (--pOld->RefCount == 0) {
            Scaleform_Render_ContextImpl_Entry_destroyHelper(pOld);
        }
    }

    this->States[buttonState].pRenNode.pObject = entry;
    if (entry) {
        ++entry->RefCount;
    }

    return this->States[buttonState].pRenNode;
}
}   // namespace ns_Scaleform_GFx_Button_CreateStateRenderContainer

// @f4 0x142273a90  Scaleform/gfx/GFx_Button.cpp:405
namespace ns_Scaleform_GFx_Button_GetBounds {
namespace Scaleform {
namespace Render {

// Rectangle corners: (x1, y1) is the upper-left, (x2, y2) the lower-right one.
template <class T>
class RectData
{
public:
    T   x1;
    T   y1;
    T   x2;
    T   y2;

    RectData() : x1(0), y1(0), x2(0), y2(0) {}
};

template <class T>
class Rect : public RectData<T>
{
public:
    Rect() {}

    Rect(const RectData<T>& r)
    {
        x1 = r.x1;
        x2 = r.x2;
        y1 = r.y1;
        y2 = r.y2;
    }

    Rect<T>& operator=(const Rect<T>& r)
    {
        x1 = r.x1;
        y1 = r.y1;
        x2 = r.x2;
        y2 = r.y2;
        return *this;
    }

    // True when both corners are the same point, so the rectangle covers nothing.
    bool IsDegenerate() const
    {
        return x2 == x1 && y2 == y1;
    }

    // Smallest rectangle holding both this one and r.
    Rect<T> Union(const Rect<T>& r) const
    {
        Rect<T> u;
        u.x1 = x1 > r.x1 ? r.x1 : x1;
        u.x2 = x2 > r.x2 ? x2 : r.x2;
        u.y1 = y1 > r.y1 ? r.y1 : y1;
        u.y2 = y2 > r.y2 ? y2 : r.y2;
        return u;
    }
};

// Affine 2x4 matrix, two rows of four.
template <class T>
class Matrix2x4Data
{
public:
    T   M[2][4];
};

template <class T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};

} // namespace Render
} // namespace Scaleform

namespace Scaleform {
namespace GFx {

class ButtonRecord
{
public:
    enum MouseStateType
    {
        MouseState_Up = 0,
        MouseState_Down = 1,
        MouseState_Over = 2
    };
};

// The interactive object a button derives from; its own members are not needed here.
class InteractiveObject
{
public:
    virtual ~InteractiveObject();

private:
    char    Reserved[0xD8];
};

// One entry of a state's record list: the record drawn, in the order the state lists them.
class ButtonStateRecord
{
public:
    ButtonRecord*   pRecord;
    ButtonRecord*   pReserved;
};

class Button : public InteractiveObject
{
public:
    // The records drawn for one mouse state.
    class StateCharacters
    {
    public:
        void*               pUnused;
        ButtonStateRecord*  pRecords;
        uintptr_t           NumRecords;
        uintptr_t           Reserved;
    };

    virtual Scaleform::Render::Rect<float> GetBounds(
        const Scaleform::Render::Matrix2x4<float>& transform) const;

    // Bounds of one record, in the coordinate space the transform maps into.
    Scaleform::Render::RectData<float> GetBoundsOfRecord(
        const Scaleform::Render::Matrix2x4<float>& transform, ButtonRecord* precord) const;

private:
    StateCharacters             States[4];      // Up, Over, Down and the last state
    int                         LastMouseFlags;
    int                         mMouseFlags;
    ButtonRecord::MouseStateType MouseState;
};

// src: PC_PDB_2019 0x142273a90
Scaleform::Render::Rect<float> Button::GetBounds(
    const Scaleform::Render::Matrix2x4<float>& transform) const
{
    bool                            haveBounds = false;
    Scaleform::Render::Rect<float>  bounds;

    // The state characters are kept in the order Up, Over, Down.
    int state = 0;
    switch (MouseState)
    {
    case ButtonRecord::MouseState_Up:
        state = 0;
        break;
    case ButtonRecord::MouseState_Down:
        state = 2;
        break;
    case ButtonRecord::MouseState_Over:
        state = 1;
        break;
    }

    for (uintptr_t i = 0; i < States[state].NumRecords; i++)
    {
        ButtonRecord* const precord = States[state].pRecords[i].pRecord;

        Scaleform::Render::Rect<float> r = GetBoundsOfRecord(transform, precord);
        if (r.IsDegenerate())
            continue;

        if (!haveBounds)
        {
            bounds = r;
            haveBounds = true;
        }
        else
            bounds = bounds.Union(r);
    }

    return bounds;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_Button_GetBounds

// @f4 0x142273da0  Scaleform/gfx/GFx_Button.cpp:472
namespace ns_Scaleform_GFx_Button_GetBoundsOfState {
// src: PC_PDB_2019 0x142273da0 (function name, class names)
// src: PDB 1.10.155 (members, parameter and helper names, layouts, base classes, template arguments, enum type)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, conversion to a plain pointer)
    template <class T>
    class Ptr
    {
    public:
        operator T*() const { return pObject; }

        T* pObject;
    };

    // src: PDB 1.10.155 (members, GetSize, operator[])
    template <class T>
    class ArrayLH
    {
    public:
        unsigned __int64 GetSize() const { return Size; }
        const T& operator[](unsigned __int64 index) const { return Data[index]; }

        T* Data;
        unsigned __int64 Size;
        unsigned __int64 Policy;
    };

    namespace Render
    {
        template <class T> class Matrix2x4;

        // src: PDB 1.10.155 (members, constructors, IsNull, Union, UnionRect, SetRect)
        template <class T>
        class Rect
        {
        public:
            Rect() {}
            explicit Rect(T value) { SetRect(0, 0, value, value); }
            Rect(T minX, T minY, T maxX, T maxY) { SetRect(minX, minY, maxX, maxY); }

            Rect(const Rect<T>& other) { SetRect(other.x1, other.y1, other.x2, other.y2); }

            Rect<T>& operator=(const Rect<T>& other)
            {
                SetRect(other.x1, other.y1, other.x2, other.y2);
                return *this;
            }

            void SetRect(T minX, T minY, T maxX, T maxY)
            {
                x1 = minX;
                y1 = minY;
                x2 = maxX;
                y2 = maxY;
            }

            bool IsNull() const { return x2 == x1 && y2 == y1; }

            // the smallest rectangle around both
            void UnionRect(Rect<T>* dest, const Rect<T>& other) const
            {
                dest->x1 = (x1 > other.x1) ? other.x1 : x1;
                dest->x2 = (x2 > other.x2) ? x2 : other.x2;
                dest->y1 = (y1 > other.y1) ? other.y1 : y1;
                dest->y2 = (y2 > other.y2) ? y2 : other.y2;
            }

            Rect<T>& Union(const Rect<T>& other)
            {
                Rect<T> both;
                UnionRect(&both, other);
                SetRect(both.x1, both.y1, both.x2, both.y2);
                return *this;
            }

            T x1;
            T y1;
            T x2;
            T y2;
        };
    }

    namespace GFx
    {
        class DisplayObjectBase;
        class ButtonRecord;
        class ButtonDef;

        // src: PDB 1.10.155 (size)
        class InteractiveObject
        {
        public:
            uint8_t unknown000[0xd8];
        };

        // src: PDB 1.10.155 (base, members, nested types, ButtonState, GetBoundsOfRecord, GetBoundsOfState)
        class Button : public InteractiveObject
        {
        public:
            enum ButtonState
            {
            };

            // src: PDB 1.10.155 (members)
            struct CharToRec
            {
                Ptr<DisplayObjectBase> Char;
                const ButtonRecord* Record;
            };

            // src: PDB 1.10.155 (members)
            struct StateCharacters
            {
                uint8_t unknown000[0x8];
                ArrayLH<CharToRec> Characters;
            };

            Render::Rect<float> GetBoundsOfRecord(const Render::Matrix2x4<float>& transform, DisplayObjectBase* child) const;
            Render::Rect<float> GetBoundsOfState(const Render::Matrix2x4<float>& transform, ButtonState state) const;

            ButtonDef* pDef;
            StateCharacters States[4];
            uint8_t unknown160[0x10];
        };

        // the union of the non-empty bounds of the state's characters
        Render::Rect<float> Button::GetBoundsOfState(const Render::Matrix2x4<float>& transform, ButtonState state) const
        {
            Render::Rect<float> total(0.0f);
            Render::Rect<float> part;
            const ArrayLH<CharToRec>& list = States[state].Characters;
            for (unsigned __int64 index = 0; index < list.GetSize(); ++index)
            {
                DisplayObjectBase* child = list[index].Char;
                part = GetBoundsOfRecord(transform, child);
                if (!part.IsNull())
                {
                    if (total.IsNull())
                    {
                        total = part;
                    }
                    else
                    {
                        total.Union(part);
                    }
                }
            }
            return total;
        }
    }
}
}   // namespace ns_Scaleform_GFx_Button_GetBoundsOfState

// @f4 0x142273f00  Scaleform/gfx/GFx_Button.cpp:866
namespace ns_Scaleform_GFx_Button_GetButtonState {
// src: PC_PDB_2019 0x142273f00

namespace Scaleform
{
namespace GFx
{
class ButtonRecord
{
public:
    enum MouseState
    {
        Mouse_Up = 0,
        Mouse_Down = 1,
        Mouse_Over = 2
    };
};

class Button
{
public:
    enum ButtonState
    {
        State_Up = 0,
        State_Over = 1,
        State_Down = 2
    };

    static ButtonState GetButtonState(ButtonRecord::MouseState mouseState);
};

Button::ButtonState Button::GetButtonState(ButtonRecord::MouseState mouseState)
{
    switch (mouseState)
    {
    case ButtonRecord::Mouse_Up:
        return State_Up;
    case ButtonRecord::Mouse_Down:
        return State_Down;
    case ButtonRecord::Mouse_Over:
        return State_Over;
    default:
        return State_Up;
    }
}
}
}
}   // namespace ns_Scaleform_GFx_Button_GetButtonState

// @f4 0x142273f20  Scaleform/gfx/GFx_Button.h:127
namespace ns_Scaleform_GFx_Button_GetCharacterDef {
struct Button;

struct Button
{
    uint8_t pad0[0xd8];
    void* md8; // +0xd8
};


void* Scaleform_GFx_Button_GetCharacterDef(Button* apArg1)
{
    return apArg1->md8;
}
}   // namespace ns_Scaleform_GFx_Button_GetCharacterDef

// @f4 0x142273f30  Scaleform/gfx/GFx_Button.h:196
struct Element
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Container
{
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
    uint64_t unkd8;
    Element elements[3];
};

Element* Scaleform_GFx_Button_GetCharacters_ButtonRecord(Container* container, int index)
{
    int slot = 0;
    if (index != 0)
    {
        switch (index)
        {
        case 1:
            slot = 2;
            break;
        case 2:
            slot = 1;
            break;
        }
    }
    return &container->elements[slot];
}

// @f4 0x1422742c0  Scaleform/gfx/GFx_Button.cpp:437
namespace ns_Scaleform_GFx_Button_GetRectBounds {
namespace Scaleform {
namespace Render {

// Rectangle corners: (x1, y1) is the upper-left, (x2, y2) the lower-right one.
template <class T>
class RectData
{
public:
    T   x1;
    T   y1;
    T   x2;
    T   y2;

    RectData() : x1(0), y1(0), x2(0), y2(0) {}
};

template <class T>
class Rect : public RectData<T>
{
public:
    Rect() {}

    Rect(const RectData<T>& r)
    {
        x1 = r.x1;
        x2 = r.x2;
        y1 = r.y1;
        y2 = r.y2;
    }

    Rect<T>& operator=(const Rect<T>& r)
    {
        x1 = r.x1;
        y1 = r.y1;
        x2 = r.x2;
        y2 = r.y2;
        return *this;
    }

    // True when both corners are the same point, so the rectangle covers nothing.
    bool IsDegenerate() const
    {
        return x2 == x1 && y2 == y1;
    }

    // Smallest rectangle holding both this one and r.
    Rect<T> Union(const Rect<T>& r) const
    {
        Rect<T> u;
        u.x1 = x1 > r.x1 ? r.x1 : x1;
        u.x2 = x2 > r.x2 ? x2 : r.x2;
        u.y1 = y1 > r.y1 ? r.y1 : y1;
        u.y2 = y2 > r.y2 ? y2 : r.y2;
        return u;
    }
};

// Affine 2x4 matrix, two rows of four.
template <class T>
class Matrix2x4Data
{
public:
    T   M[2][4];
};

template <class T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};

} // namespace Render
} // namespace Scaleform

namespace Scaleform {
namespace GFx {

class ButtonRecord
{
public:
    enum MouseStateType
    {
        MouseState_Up = 0,
        MouseState_Down = 1,
        MouseState_Over = 2
    };
};

// The interactive object a button derives from; its own members are not needed here.
class InteractiveObject
{
public:
    virtual ~InteractiveObject();

private:
    char    Reserved[0xD8];
};

// One entry of a state's record list: the record drawn, in the order the state lists them.
class ButtonStateRecord
{
public:
    ButtonRecord*   pRecord;
    ButtonRecord*   pReserved;
};

class Button : public InteractiveObject
{
public:
    // The records drawn for one mouse state.
    class StateCharacters
    {
    public:
        void*               pUnused;
        ButtonStateRecord*  pRecords;
        uintptr_t           NumRecords;
        uintptr_t           Reserved;
    };

    virtual Scaleform::Render::Rect<float> GetRectBounds(
        const Scaleform::Render::Matrix2x4<float>& transform) const;

    // Bounds of one record, in the coordinate space the transform maps into.
    Scaleform::Render::RectData<float> GetRectBounds(
        const Scaleform::Render::Matrix2x4<float>& transform, ButtonRecord* precord) const;

private:
    StateCharacters             States[4];      // Up, Over, Down and the last state
    int                         LastMouseFlags;
    int                         mMouseFlags;
    ButtonRecord::MouseStateType MouseState;
};

// src: PC_PDB_2019 0x1422742c0
Scaleform::Render::Rect<float> Button::GetRectBounds(
    const Scaleform::Render::Matrix2x4<float>& transform) const
{
    bool                            haveBounds = false;
    Scaleform::Render::Rect<float>  bounds;

    // The state characters are kept in the order Up, Over, Down.
    int state = 0;
    switch (MouseState)
    {
    case ButtonRecord::MouseState_Up:
        state = 0;
        break;
    case ButtonRecord::MouseState_Down:
        state = 2;
        break;
    case ButtonRecord::MouseState_Over:
        state = 1;
        break;
    }

    for (uintptr_t i = 0; i < States[state].NumRecords; i++)
    {
        ButtonRecord* const precord = States[state].pRecords[i].pRecord;

        Scaleform::Render::Rect<float> r = GetRectBounds(transform, precord);
        if (r.IsDegenerate())
            continue;

        if (!haveBounds)
        {
            bounds = r;
            haveBounds = true;
        }
        else
            bounds = bounds.Union(r);
    }

    return bounds;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_Button_GetRectBounds

// @f4 0x142274480  Scaleform/gfx/GFx_Button.cpp:331
namespace ns_Scaleform_GFx_Button_GetTopMostMouseEntity {
// src: PC_PDB_2019 0x142274480 (function name, class names)
// src: PDB 1.10.155 (members, parameter names, layouts, base classes, enums, virtual slots)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (members)
        template <class Coord>
        class Point
        {
        public:
            void SetPoint(Coord newX, Coord newY)
            {
                x = newX;
                y = newY;
            }
            void SetPoint(const Point<Coord>& other) { SetPoint(other.x, other.y); }
            const Point<Coord>& operator=(const Point<Coord>& other)
            {
                SetPoint(other);
                return *this;
            }

            Coord x;
            Coord y;
        };

        class TreeContainer;

        // src: PDB 1.10.155 (template only; declared, not used here)
        template <class Coord>
        class Matrix2x4;
    }

    // src: PDB 1.10.155 (member, conversion)
    template <class Pointee>
    class Ptr
    {
    public:
        operator Pointee*() const { return pObject; }

        Pointee* pObject;
    };

    // src: PDB 1.10.155 (members of the array data, GetSize, operator[])
    template <class Elem>
    class ArrayLH
    {
    public:
        size_t GetSize() const { return Size; }
        const Elem& operator[](size_t index) const { return Data[index]; }

        Elem* Data;
        size_t Size;
        size_t Policy;
    };

    namespace GFx
    {
        class MovieImpl;
        class InteractiveObject;
        class DisplayObject;
        class ButtonRecord;
        class ButtonDef;

        // src: PDB 1.10.155 (member, GetMovieImpl)
        class ASMovieRootBase
        {
        public:
            MovieImpl* GetMovieImpl() const { return pMovieImpl; }

            uint8_t unknown000[0x10];
            MovieImpl* pMovieImpl;
        };

        // src: PDB 1.10.155 (members, enums, virtual slots 59, 63 and 64; the rest are unnamed placeholders)
        class DisplayObjectBase
        {
        public:
            enum TopMostResult
            {
                TopMost_Found = 1,
                TopMost_FoundNothing = 2,
                TopMost_Continue = 3
            };

            enum HitTestMask
            {
                HitTest_TestShape = 1,
                HitTest_IgnoreInvisible = 2
            };

            struct TopMostDescr
            {
                InteractiveObject* pResult;
                Render::Point<float> LocalPt;
                const InteractiveObject* pIgnoreMC;
                const DisplayObject* pHitArea;
                unsigned int ControllerIdx;
                bool TestAll;
            };

            virtual ~DisplayObjectBase();
            virtual void unknownSlot008();
            virtual void unknownSlot010();
            virtual void unknownSlot018();
            virtual void unknownSlot020();
            virtual void unknownSlot028();
            virtual void unknownSlot030();
            virtual void unknownSlot038();
            virtual void unknownSlot040();
            virtual void unknownSlot048();
            virtual void unknownSlot050();
            virtual void unknownSlot058();
            virtual void unknownSlot060();
            virtual void unknownSlot068();
            virtual void unknownSlot070();
            virtual void unknownSlot078();
            virtual void unknownSlot080();
            virtual void unknownSlot088();
            virtual void unknownSlot090();
            virtual void unknownSlot098();
            virtual void unknownSlot0a0();
            virtual void unknownSlot0a8();
            virtual void unknownSlot0b0();
            virtual void unknownSlot0b8();
            virtual void unknownSlot0c0();
            virtual void unknownSlot0c8();
            virtual void unknownSlot0d0();
            virtual void unknownSlot0d8();
            virtual void unknownSlot0e0();
            virtual void unknownSlot0e8();
            virtual void unknownSlot0f0();
            virtual void unknownSlot0f8();
            virtual void unknownSlot100();
            virtual void unknownSlot108();
            virtual void unknownSlot110();
            virtual void unknownSlot118();
            virtual void unknownSlot120();
            virtual void unknownSlot128();
            virtual void unknownSlot130();
            virtual void unknownSlot138();
            virtual void unknownSlot140();
            virtual void unknownSlot148();
            virtual void unknownSlot150();
            virtual void unknownSlot158();
            virtual void unknownSlot160();
            virtual void unknownSlot168();
            virtual void unknownSlot170();
            virtual void unknownSlot178();
            virtual void unknownSlot180();
            virtual void unknownSlot188();
            virtual void unknownSlot190();
            virtual void unknownSlot198();
            virtual void unknownSlot1a0();
            virtual void unknownSlot1a8();
            virtual void unknownSlot1b0();
            virtual void unknownSlot1b8();
            virtual void unknownSlot1c0();
            virtual void unknownSlot1c8();
            virtual void unknownSlot1d0();
            virtual bool GetVisible() const;
            virtual void unknownSlot1e0();
            virtual void unknownSlot1e8();
            virtual void unknownSlot1f0();
            virtual bool PointTestLocal(const Render::Point<float>& point, unsigned char mask) const;
            virtual TopMostResult GetTopMostMouseEntity(const Render::Point<float>& pt, TopMostDescr* pdescr);

            MovieImpl* GetMovieImpl() const { return pASRoot->GetMovieImpl(); }

            void TransformPointToLocal(Render::Point<float>* result, const Render::Point<float>& point, bool parentSpace = true,
                                       const Render::Matrix2x4<float>* matrix = 0) const;

            uint8_t unknown008[0x18];
            ASMovieRootBase* pASRoot;
        };

        // src: PDB 1.10.155 (base, TransformPointToLocalAndCheckBounds)
        class DisplayObject : public DisplayObjectBase
        {
        public:
            bool TransformPointToLocalAndCheckBounds(Render::Point<float>* result, const Render::Point<float>& point,
                                                     bool parentSpace = true,
                                                     const Render::Matrix2x4<float>* matrix = 0) const;
        };

        // src: PDB 1.10.155 (base, virtual slot 85; the slots before it are unnamed placeholders)
        class InteractiveObject : public DisplayObject
        {
        public:
            virtual void unknownSlot208();
            virtual void unknownSlot210();
            virtual void unknownSlot218();
            virtual void unknownSlot220();
            virtual void unknownSlot228();
            virtual void unknownSlot230();
            virtual void unknownSlot238();
            virtual void unknownSlot240();
            virtual void unknownSlot248();
            virtual void unknownSlot250();
            virtual void unknownSlot258();
            virtual void unknownSlot260();
            virtual void unknownSlot268();
            virtual void unknownSlot270();
            virtual void unknownSlot278();
            virtual void unknownSlot280();
            virtual void unknownSlot288();
            virtual void unknownSlot290();
            virtual void unknownSlot298();
            virtual void unknownSlot2a0();
            virtual bool IsFocusAllowed(MovieImpl* movie, unsigned int controller);

            uint8_t unknown028[0xb0];
        };

        // src: PDB 1.10.155 (base, members, nested types, GetTopMostMouseEntity)
        class Button : public InteractiveObject
        {
        public:
            enum ButtonState
            {
                Up,
                Over,
                Down,
                Hit
            };

            struct CharToRec
            {
                Ptr<DisplayObjectBase> Char;
                const ButtonRecord* Record;
            };

            struct StateCharacters
            {
                Ptr<Render::TreeContainer> pRenNode;
                ArrayLH<CharToRec> Characters;
            };

            TopMostResult GetTopMostMouseEntity(const Render::Point<float>& pt, TopMostDescr* pdescr) override;

            ButtonDef* pDef;
            StateCharacters States[4];
        };

        DisplayObjectBase::TopMostResult Button::GetTopMostMouseEntity(const Render::Point<float>& pt, TopMostDescr* pdescr)
        {
            pdescr->pResult = 0;
            if (!GetVisible())
            {
                return TopMost_FoundNothing;
            }
            if (pdescr->pIgnoreMC == this)
            {
                return TopMost_FoundNothing;
            }
            if (!IsFocusAllowed(GetMovieImpl(), pdescr->ControllerIdx))
            {
                return TopMost_FoundNothing;
            }

            Render::Point<float> p;
            if (!TransformPointToLocalAndCheckBounds(&p, pt))
            {
                return TopMost_FoundNothing;
            }

            const ArrayLH<CharToRec>& hitChars = States[Hit].Characters;
            for (size_t i = 0; i < hitChars.GetSize(); ++i)
            {
                DisplayObjectBase* child = hitChars[i].Char;
                if (child)
                {
                    Render::Point<float> subp;
                    child->TransformPointToLocal(&subp, p);
                    if (child->PointTestLocal(subp, HitTest_TestShape))
                    {
                        pdescr->pResult = this;
                        return TopMost_Found;
                    }
                }
            }
            pdescr->LocalPt = p;
            return TopMost_Continue;
        }
    }
}
}   // namespace ns_Scaleform_GFx_Button_GetTopMostMouseEntity

// @f4 0x1422745a0  Scaleform/gfx/GFx_Button.h:120
// src: PC_PDB_2019 0x1422745a0
// Scaleform::GFx::Button::GetType returns the CharacterDefType enum value 6.
int Scaleform_GFx_Button_GetType()
{
    return 6;
}

// @f4 0x1422745b0  Scaleform/gfx/GFx_Button.cpp:277
namespace ns_Scaleform_GFx_Button_OnEventLoad {
typedef uint64_t (*Callback1R)(uint64_t);
typedef void (*Callback1V)(uint64_t);
extern void Scaleform_GFx_InteractiveObject_OnEventLoad(void);

void Scaleform_GFx_Button_OnEventLoad(int64_t self)
{
  uint8_t value1;
  int64_t *value2;

  Scaleform_GFx_InteractiveObject_OnEventLoad();
  value1 = *(uint8_t *)(self + 0x6d);
  if (value1 == 0) {
    return;
  }
  value2 = (int64_t *)
           ((Callback1R)(*(uint64_t *)(*(int64_t *)(self + (uint64_t)value1 * 4) + 0x18)))((uint64_t)(self + (uint64_t)value1 * 4));
                     ((Callback1V)(*(uint64_t *)(*value2 + 0xb0)))((uint64_t)(value2));
  return;
}
}   // namespace ns_Scaleform_GFx_Button_OnEventLoad

// @f4 0x1422745f0  Scaleform/gfx/GFx_Button.cpp:283
extern void Scaleform_GFx_InteractiveObject_OnEventUnload(uint64_t);
extern void Scaleform_GFx_Button_UnloadCharactersForState(uint64_t, uint64_t);

void Scaleform_GFx_Button_OnEventUnload(int64_t self)
{
  *(uint16_t *)(self + 0x6a) = *(uint16_t *)(self + 0x6a) | 0x1000;
  Scaleform_GFx_Button_UnloadCharactersForState((uint64_t)(self), (uint64_t)(0));
  Scaleform_GFx_Button_UnloadCharactersForState((uint64_t)(self), (uint64_t)(1));
  Scaleform_GFx_Button_UnloadCharactersForState((uint64_t)(self), (uint64_t)(2));
  Scaleform_GFx_Button_UnloadCharactersForState((uint64_t)(self), (uint64_t)(3));
  Scaleform_GFx_InteractiveObject_OnEventUnload((uint64_t)(self));
  return;
}

// @f4 0x142274640  Scaleform/gfx/GFx_Button.cpp:517
namespace ns_Scaleform_GFx_Button_OnGettingKeyboardFocus {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx {

enum FocusMovedType
{
    FocusMovedType_Moved = 2
};

struct Args
{
    uint64_t unknown000;
    uint32_t unknown008;
    uint8_t unknown00c;
    uint8_t unknown00d[3];
    uint8_t unknown010;
    uint8_t unknown011;
    uint8_t unknown012;
    uint8_t unknown013;
};

class Button
{
public:
    virtual void unknown000();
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
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320(Args* args);
};

} }

void Scaleform_GFx_Button_OnGettingKeyboardFocus(Scaleform::GFx::Button* object, uint32_t controllerIdx, Scaleform::GFx::FocusMovedType fmt)
{
    if (fmt != Scaleform::GFx::FocusMovedType_Moved)
        return;
    Scaleform::GFx::Args args;
    args.unknown000 = 0x2000;
    args.unknown008 = 9;
    args.unknown00c = 0;
    args.unknown010 = 0;
    args.unknown011 = (uint8_t)controllerIdx;
    args.unknown012 = 0;
    args.unknown013 = 0;
    object->unknown320(&args);
}
}   // namespace ns_Scaleform_GFx_Button_OnGettingKeyboardFocus

// @f4 0x142274850  Scaleform/gfx/GFx_Button.cpp:524
namespace ns_Scaleform_GFx_Button_OnLosingKeyboardFocus {
struct Args
{
    uint64_t unk00;
    uint32_t unk08;
    uint8_t unk0c;
    uint8_t unk0d;
    uint8_t unk0e;
    uint8_t unk0f;
    uint8_t unk10;
    uint8_t index;
    uint8_t unk12;
    uint8_t unk12_hi;
};

struct ASMovieRootBase
{
    uint64_t unk00;
    uint64_t unk08;
    uint8_t* entries;
};

struct Button
{
    virtual void unk000();
    virtual void unk008();
    virtual void unk010();
    virtual void unk018();
    virtual void unk020();
    virtual void unk028();
    virtual void unk030();
    virtual void unk038();
    virtual void unk040();
    virtual void unk048();
    virtual void unk050();
    virtual void unk058();
    virtual void unk060();
    virtual void unk068();
    virtual void unk070();
    virtual void unk078();
    virtual void unk080();
    virtual void unk088();
    virtual void unk090();
    virtual void unk098();
    virtual void unk0a0();
    virtual void unk0a8();
    virtual void unk0b0();
    virtual void unk0b8();
    virtual void unk0c0();
    virtual void unk0c8();
    virtual void unk0d0();
    virtual void unk0d8();
    virtual void unk0e0();
    virtual void unk0e8();
    virtual void unk0f0();
    virtual void unk0f8();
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
    virtual void unk1d8();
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
    virtual void unk300();
    virtual void unk308();
    virtual void unk310();
    virtual void unk318();
    virtual void unk320(Args& args);

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    ASMovieRootBase* table;
};

bool Scaleform_GFx_Button_OnLosingKeyboardFocus(Button* subject, void*, uint32_t controllerIdx)
{
    uint8_t* entries = subject->table->entries;
    uint64_t value = entries[(uint64_t)controllerIdx + 0x2f54];
    value += 0x6f;
    if (entries[value * 96] != 0)
    {
        Args args;
        args.unk00 = 0x4000;
        args.unk08 = 9;
        args.unk0c = 0;
        args.unk10 = 0;
        args.unk12 = 0x0; args.unk12_hi = 0x0;
        args.index = (uint8_t)controllerIdx;
        subject->unk320(args);
    }
    return true;
}
}   // namespace ns_Scaleform_GFx_Button_OnLosingKeyboardFocus

// @f4 0x1422748c0  Scaleform/gfx/GFx_Button.cpp:544
namespace ns_Scaleform_GFx_Button_OnMouseEvent {
// src: PC_PDB_2019 0x1422748c0 (function name, parameter name)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types; the gaps and virtual slots are named by offset)
namespace Scaleform
{
    namespace GFx
    {
        // src: PDB 1.10.155 (flag helpers of the library, three-way flags)
        template <unsigned bitPos>
        inline int G_Get3WayFlag(unsigned long value)
        {
            unsigned long v = ((value >> bitPos) & 3);
            return (v == 3) ? -1 : int(v);
        }

        template <unsigned bitPos>
        inline bool G_Is3WayFlagTrue(unsigned long value)
        {
            return G_Get3WayFlag<bitPos>(value) == 1;
        }

        // src: PDB 1.10.155 (class, members ButtonsState, PrevButtonsState)
        struct MouseState
        {
            enum
            {
                MouseButton_Left = 1
            };

            unsigned GetButtonsState() const { return ButtonsState; }
            unsigned GetPrevButtonsState() const { return PrevButtonsState; }

            unsigned char unknown000[0x30];
            unsigned ButtonsState;
            unsigned PrevButtonsState;
            unsigned char unknown038[0x18];
        };

        // src: PDB 1.10.155 (enumerations of the library)
        enum
        {
            Flag_DisableFocusRolloverBit = 28
        };

        // src: PDB 1.10.155 (class, members mMouseState, Flags)
        class MovieImpl
        {
        public:
            const MouseState* GetMouseState(unsigned mouseIndex) const
            {
                if (mouseIndex >= 1)
                    return 0;
                return &mMouseState[mouseIndex];
            }

            bool IsDisableFocusRolloverEvent() const
            {
                return G_Is3WayFlagTrue<Flag_DisableFocusRolloverBit>(Flags);
            }

            unsigned char unknown000[0x21d0];
            MouseState mMouseState[1];
            unsigned char unknown2220[0x2f80 - 0x2220];
            unsigned long Flags;
        };

        // src: PDB 1.10.155 (class, member pMovieImpl)
        class ASMovieRootBase
        {
        public:
            unsigned char unknown000[0x10];
            MovieImpl* pMovieImpl;
        };

        // src: PDB 1.10.155 (struct, members Id, KeyCode, RollOverCnt, MouseIndex)
        struct EventId
        {
            enum IdCode
            {
                Event_MouseDown = 0x000010,
                Event_MouseUp = 0x000020,
                Event_Press = 0x000400,
                Event_Release = 0x000800,
                Event_ReleaseOutside = 0x001000,
                Event_RollOver = 0x002000,
                Event_RollOut = 0x004000,
                Event_DragOver = 0x008000,
                Event_DragOut = 0x010000
            };

            unsigned long Id;
            unsigned char unknown004[4];
            unsigned long KeyCode;
            unsigned char unknown00c[4];
            unsigned char RollOverCnt;
            char MouseIndex;
        };

        // src: PDB 1.10.155 (class, the button's mouse event handler of the script object; earlier slots are the object's own)
        class AvmButtonBase
        {
        public:
            virtual void unknown000();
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
            virtual bool OnMouseEvent(const EventId& evt);
        };

        // src: PDB 1.10.155 (class, the script object interface; ToAvmButttonBase is its third virtual)
        class AvmDisplayObjBase
        {
        public:
            virtual void unknown000();
            virtual void unknown008();
            virtual void unknown010();
            virtual AvmButtonBase* ToAvmButttonBase();
        };

        // src: PDB 1.10.155 (class, base members of the display object)
        class DisplayObjectBase
        {
        public:
            enum
            {
                Mask_Unloaded = 0x10,
                Mask_Unloading = 0x1000
            };

            MovieImpl* GetMovieImpl() const { return pASRoot->pMovieImpl; }
            bool IsUnloaded() const { return (Flags & Mask_Unloaded) != 0; }
            bool IsUnloadQueuedUp() const { return (Depth < -1); }
            bool IsUnloading() const { return (Flags & Mask_Unloading) != 0 || IsUnloadQueuedUp(); }
            bool HasAvmObject() const { return AvmObjOffset != 0; }
            AvmDisplayObjBase* GetAvmObjImpl()
            {
                return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned*>(this) + AvmObjOffset);
            }

            virtual void unknown000();

            unsigned char unknown008[0x18];
            ASMovieRootBase* pASRoot;
            unsigned char unknown028[4];
            int Depth;
            unsigned char unknown030[0x6a - 0x30];
            unsigned short Flags;
            unsigned char BlendMode;
            unsigned char AvmObjOffset;
        };

        // src: PDB 1.10.155 (class, base of the button; the flags member of the interactive object)
        class InteractiveObject : public DisplayObjectBase
        {
        public:
            bool GetTrackAsMenu() const { return (Flags2 & 0x4000) != 0; }

            unsigned char unknown070[0xb8 - 0x70];
            unsigned long Flags2;
            unsigned char unknown0bc[0x168 - 0xbc];
        };

        // src: PDB 1.10.155 (enumeration of the button record)
        struct ButtonRecord
        {
            enum MouseState
            {
                MouseUp,
                MouseDown,
                MouseOver
            };
        };

        // src: PDB 1.10.155 (class, base InteractiveObject, member MouseState, SwitchState, OnMouseEvent)
        class Button : public InteractiveObject
        {
        public:
            virtual bool OnMouseEvent(const EventId& evt);
            void SwitchState();
            AvmButtonBase* GetAvmButton() { return GetAvmObjImpl()->ToAvmButttonBase(); }

            ButtonRecord::MouseState MouseState;
        };

        bool Button::OnMouseEvent(const EventId& evt)
        {
            if (IsUnloading() || IsUnloaded())
                return false;
            bool handlerFound = false;

            if (evt.RollOverCnt == 0)
            {
                const GFx::MouseState& ms = *GetMovieImpl()->GetMouseState(evt.MouseIndex);

                switch (evt.Id)
                {
                case EventId::Event_RollOut:
                case EventId::Event_ReleaseOutside:
                    MouseState = ButtonRecord::MouseUp;
                    break;

                case EventId::Event_MouseUp:
                case EventId::Event_Release:
                    MouseState = ButtonRecord::MouseOver;
                    break;
                case EventId::Event_RollOver:
                    if (GetTrackAsMenu() && (ms.GetPrevButtonsState() & GFx::MouseState::MouseButton_Left))
                        MouseState = ButtonRecord::MouseDown;
                    else if (!(ms.GetButtonsState() & GFx::MouseState::MouseButton_Left))
                        MouseState = ButtonRecord::MouseOver;
                    else
                        return false;
                    break;
                case EventId::Event_DragOut:
                    if (GetTrackAsMenu())
                        MouseState = ButtonRecord::MouseUp;
                    else
                        MouseState = ButtonRecord::MouseOver;
                    break;

                case EventId::Event_MouseDown:
                case EventId::Event_Press:
                case EventId::Event_DragOver:
                    MouseState = ButtonRecord::MouseDown;
                    break;

                default:
                    break;
                }

                SwitchState();
            }

            if (GetMovieImpl()->IsDisableFocusRolloverEvent() &&
                (evt.Id == EventId::Event_RollOver || evt.Id == EventId::Event_RollOut) &&
                evt.KeyCode != 0)
                return handlerFound;

            if (HasAvmObject())
                handlerFound = GetAvmButton()->OnMouseEvent(evt);
            return handlerFound;
        }
    }
}
}   // namespace ns_Scaleform_GFx_Button_OnMouseEvent

// @f4 0x142274c60  Scaleform/gfx/GFx_Button.cpp:532
namespace ns_Scaleform_GFx_Button_PropagateMouseEvent {
struct EventId;
struct Button;

struct EventId
{
    int Id; // +0x0
    uint8_t pad4[0xd];
    signed char ControllerIndex; // +0x11
};

struct Button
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
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72(EventId*);
};

void Scaleform_GFx_InteractiveObject_DoMouseDrag(void*, int);

void Scaleform_GFx_Button_PropagateMouseEvent(Button* apArg1, EventId* evt)
{
    if (evt->Id == 8)
    {
        Scaleform_GFx_InteractiveObject_DoMouseDrag(apArg1, evt->ControllerIndex);
    }
    apArg1->vf72(evt);
}
}   // namespace ns_Scaleform_GFx_Button_PropagateMouseEvent

// @f4 0x142274ca0  Scaleform/gfx/GFx_Button.cpp:173
namespace ns_Scaleform_GFx_Button_PropagateNoAdvanceGlobalFlag {
struct MovieImpl
{
    uint8_t pad0[0x10];
    void* m10;
};

struct InteractiveObject
{
    virtual void vf0();
    uint8_t pad8[0x62];
    uint16_t m6a;
    uint8_t pad6c[0x4c];
    uint32_t m_flags;
};

struct CharEntry
{
    InteractiveObject* pChar;
    void* m8;
};

struct StateCharacters
{
    void* m0;
    CharEntry* Data;
    uint64_t Size;
    uint64_t Capacity;
};

struct Button
{
    uint8_t pad0[0x20];
    MovieImpl* m20;
    uint8_t pad28[0x90];
    uint32_t m_flags;
    uint8_t padbc[0x24];
    StateCharacters States[4];
};

void Scaleform_GFx_InteractiveObject_AddToOptimizedPlayList(InteractiveObject* pChar);

typedef void (*VoidFn)(InteractiveObject*);
typedef int (*IntBoolFn)(InteractiveObject*, bool);

void Scaleform_GFx_Button_PropagateNoAdvanceGlobalFlag(Button* self)
{
    uint8_t bNoAdvance = (uint8_t)((self->m_flags >> 3) & 1);
    if (self->m20->m10 != 0)
    {
        for (int stateIdx = 0; stateIdx < 4; ++stateIdx)
        {
            StateCharacters* state = &self->States[stateIdx];
            for (uint64_t i = 0; i < state->Size; ++i)
            {
                InteractiveObject* ch = state->Data[i].pChar;
                if (ch != 0)
                {
                    InteractiveObject* pchar = ((uint8_t)(ch->m6a >> 7) & 1) ? ch : 0;
                    if (pchar != 0)
                    {
                        if (((uint8_t)(self->m_flags >> 3) & 1) || bNoAdvance)
                        {
                            pchar->m_flags |= 8;
                        }
                        else
                        {
                            pchar->m_flags &= ~8u;
                        }
                        (*(VoidFn*)(*(uintptr_t*)pchar + 0x340))(pchar);
                        int res = (*(IntBoolFn*)(*(uintptr_t*)pchar + 0x338))(
                            pchar,
                            ((uint8_t)(pchar->m_flags >> 0x15) & 1) != 0 && ((uint8_t)(pchar->m_flags >> 0x16) & 1) == 0);
                        switch (res)
                        {
                        case 1:
                            Scaleform_GFx_InteractiveObject_AddToOptimizedPlayList(pchar);
                            break;
                        case -1:
                            pchar->m_flags |= 0x400000;
                            break;
                        }
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_Button_PropagateNoAdvanceGlobalFlag

// @f4 0x142274de0  Scaleform/gfx/GFx_Button.cpp:199
namespace ns_Scaleform_GFx_Button_PropagateNoAdvanceLocalFlag {
// src: PC_PDB_2019 0x142274de0 (function name, class names)
// src: PDB 1.10.155 (members, helper names, layouts, base classes, enum values, virtual slots, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (members, GetSize, operator[])
    template <class T, int Id, class Policy>
    class ArrayLH
    {
    public:
        unsigned __int64 GetSize() const { return Size; }
        const T& operator[](unsigned __int64 index) const { return Data[index]; }

        T* Data;
        unsigned __int64 Size;
        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (member, GetPtr)
    template <class T>
    class Ptr
    {
    public:
        T* GetPtr() const { return pObject; }

        T* pObject;
    };

    // src: PDB 1.10.155 (class)
    struct ArrayDefaultPolicy
    {
    };

    namespace GFx
    {
        class InteractiveObject;
        class MovieImpl;

        // src: PDB 1.10.155 (members, GetMovieImpl)
        class ASMovieRootBase
        {
        public:
            MovieImpl* GetMovieImpl() const { return pMovieImpl; }

            uint8_t unknown000[0x10];
            MovieImpl* pMovieImpl;
        };

        // src: PDB 1.10.155 (members, Mask_InteractiveObject, GetMovieImpl, IsInteractiveObject, CharToInteractiveObject)
        class DisplayObjectBase
        {
        public:
            enum FlagMasks
            {
                Mask_InteractiveObject = 0x80
            };

            virtual ~DisplayObjectBase();

            bool IsInteractiveObject() const { return (Flags & Mask_InteractiveObject) != 0; }
            inline InteractiveObject* CharToInteractiveObject();
            MovieImpl* GetMovieImpl() const { return pASRoot->GetMovieImpl(); }

            uint8_t unknown008[0x18];
            ASMovieRootBase* pASRoot;
            uint8_t unknown028[0x42];
            unsigned short Flags;
            uint8_t unknown06c[0x4];
        };

        // src: PDB 1.10.155 (base, layout)
        class DisplayObject : public DisplayObjectBase
        {
        public:
            uint8_t unknown070[0x20];
        };

        // src: PDB 1.10.155 (base, slots, members, flag masks and their helpers, ModifyOptimizedPlayList)
        class InteractiveObject : public DisplayObject
        {
        public:
            enum FlagMasks
            {
                Mask_NoAdvanceLocal = 0x4,
                Mask_OptAdvList = 0x200000,
                Mask_MarkedToRemoveFromOptAdvList = 0x400000
            };

            virtual void unknownVirtual008();
            virtual void unknownVirtual010();
            virtual void unknownVirtual018();
            virtual void unknownVirtual020();
            virtual void unknownVirtual028();
            virtual void unknownVirtual030();
            virtual void unknownVirtual038();
            virtual void unknownVirtual040();
            virtual void unknownVirtual048();
            virtual void unknownVirtual050();
            virtual void unknownVirtual058();
            virtual void unknownVirtual060();
            virtual void unknownVirtual068();
            virtual void unknownVirtual070();
            virtual void unknownVirtual078();
            virtual void unknownVirtual080();
            virtual void unknownVirtual088();
            virtual void unknownVirtual090();
            virtual void unknownVirtual098();
            virtual void unknownVirtual0a0();
            virtual void unknownVirtual0a8();
            virtual void unknownVirtual0b0();
            virtual void unknownVirtual0b8();
            virtual void unknownVirtual0c0();
            virtual void unknownVirtual0c8();
            virtual void unknownVirtual0d0();
            virtual void unknownVirtual0d8();
            virtual void unknownVirtual0e0();
            virtual void unknownVirtual0e8();
            virtual void unknownVirtual0f0();
            virtual void unknownVirtual0f8();
            virtual void unknownVirtual100();
            virtual void unknownVirtual108();
            virtual void unknownVirtual110();
            virtual void unknownVirtual118();
            virtual void unknownVirtual120();
            virtual void unknownVirtual128();
            virtual void unknownVirtual130();
            virtual void unknownVirtual138();
            virtual void unknownVirtual140();
            virtual void unknownVirtual148();
            virtual void unknownVirtual150();
            virtual void unknownVirtual158();
            virtual void unknownVirtual160();
            virtual void unknownVirtual168();
            virtual void unknownVirtual170();
            virtual void unknownVirtual178();
            virtual void unknownVirtual180();
            virtual void unknownVirtual188();
            virtual void unknownVirtual190();
            virtual void unknownVirtual198();
            virtual void unknownVirtual1a0();
            virtual void unknownVirtual1a8();
            virtual void unknownVirtual1b0();
            virtual void unknownVirtual1b8();
            virtual void unknownVirtual1c0();
            virtual void unknownVirtual1c8();
            virtual void unknownVirtual1d0();
            virtual void unknownVirtual1d8();
            virtual void unknownVirtual1e0();
            virtual void unknownVirtual1e8();
            virtual void unknownVirtual1f0();
            virtual void unknownVirtual1f8();
            virtual void unknownVirtual200();
            virtual void unknownVirtual208();
            virtual void unknownVirtual210();
            virtual void unknownVirtual218();
            virtual void unknownVirtual220();
            virtual void unknownVirtual228();
            virtual void unknownVirtual230();
            virtual void unknownVirtual238();
            virtual void unknownVirtual240();
            virtual void unknownVirtual248();
            virtual void unknownVirtual250();
            virtual void unknownVirtual258();
            virtual void unknownVirtual260();
            virtual void unknownVirtual268();
            virtual void unknownVirtual270();
            virtual void unknownVirtual278();
            virtual void unknownVirtual280();
            virtual void unknownVirtual288();
            virtual void unknownVirtual290();
            virtual void unknownVirtual298();
            virtual void unknownVirtual2a0();
            virtual void unknownVirtual2a8();
            virtual void unknownVirtual2b0();
            virtual void unknownVirtual2b8();
            virtual void unknownVirtual2c0();
            virtual void unknownVirtual2c8();
            virtual void unknownVirtual2d0();
            virtual void unknownVirtual2d8();
            virtual void unknownVirtual2e0();
            virtual void unknownVirtual2e8();
            virtual void unknownVirtual2f0();
            virtual void unknownVirtual2f8();
            virtual void unknownVirtual300();
            virtual void unknownVirtual308();
            virtual void unknownVirtual310();
            virtual void unknownVirtual318();
            virtual void unknownVirtual320();
            virtual void unknownVirtual328();
            virtual void unknownVirtual330();
            virtual int CheckAdvanceStatus(bool);
            virtual void PropagateNoAdvanceGlobalFlag();
            virtual void PropagateNoAdvanceLocalFlag();

            void SetNoAdvanceLocalFlag(bool value)
            {
                if (value)
                {
                    Flags |= Mask_NoAdvanceLocal;
                }
                else
                {
                    Flags &= ~Mask_NoAdvanceLocal;
                }
            }
            bool IsNoAdvanceLocalFlagSet() const { return (Flags & Mask_NoAdvanceLocal) != 0; }
            bool IsOptAdvListFlagSet() const { return (Flags & Mask_OptAdvList) != 0; }
            void MarkToRemoveFromOptimizedPlayList() { Flags |= Mask_MarkedToRemoveFromOptAdvList; }
            bool IsMarkedToRemoveFromOptimizedPlayList() const { return (Flags & Mask_MarkedToRemoveFromOptAdvList) != 0; }

            void AddToOptimizedPlayList();

            // the node joins the optimized list (1) or is marked to leave it (-1)
            void ModifyOptimizedPlayList()
            {
                switch (CheckAdvanceStatus(IsOptAdvListFlagSet() && !IsMarkedToRemoveFromOptimizedPlayList()))
                {
                case 1:
                    AddToOptimizedPlayList();
                    break;
                case -1:
                    MarkToRemoveFromOptimizedPlayList();
                    break;
                }
            }

            uint8_t unknown090[0x28];
            unsigned long Flags;
            uint8_t unknown0bc[0x1c];
        };

        InteractiveObject* DisplayObjectBase::CharToInteractiveObject()
        {
            return IsInteractiveObject() ? static_cast<InteractiveObject*>(this) : 0;
        }

        // src: PDB 1.10.155 (StateCharacters, CharToRec, members, layout)
        class Button : public InteractiveObject
        {
        public:
            struct CharToRec
            {
                Ptr<DisplayObjectBase> Char;
                const void* Record;
            };

            struct StateCharacters
            {
                void* pRenNode;
                ArrayLH<CharToRec, 2, ArrayDefaultPolicy> Characters;
            };

            virtual void PropagateNoAdvanceLocalFlag();

            void* pDef;
            StateCharacters States[4];
            uint8_t unknown160[0x10];
        };

        void Button::PropagateNoAdvanceLocalFlag()
        {
            // every state's characters inherit this button's local no-advance state
            bool localValue = IsNoAdvanceLocalFlagSet();
            if (!GetMovieImpl())
            {
                return;
            }

            for (unsigned __int64 state = 0; state < sizeof(States) / sizeof(States[0]); ++state)
            {
                const ArrayLH<CharToRec, 2, ArrayDefaultPolicy>& characters = States[state].Characters;
                for (unsigned __int64 i = 0; i < characters.GetSize(); ++i)
                {
                    DisplayObjectBase* object = characters[i].Char.GetPtr();
                    if (!object)
                    {
                        continue;
                    }
                    InteractiveObject* child = object->CharToInteractiveObject();
                    if (child)
                    {
                        child->SetNoAdvanceLocalFlag(IsNoAdvanceLocalFlagSet() || localValue);
                        child->PropagateNoAdvanceLocalFlag();
                        child->ModifyOptimizedPlayList();
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_Button_PropagateNoAdvanceLocalFlag

// @f4 0x142275040  Scaleform/gfx/GFx_Button.cpp:677
namespace ns_Scaleform_GFx_Button_RemoveDisplayObject {
extern "C" void Scaleform_RefCountNTSImpl_Release(void*);

namespace Scaleform {
namespace Render {
class TreeContainer;
class TreeNode {
public:
    char pad_00[0x20];
    TreeContainer* pParent;
};
class TreeContainer : public TreeNode {
public:
    size_t GetSize() const;
    void Remove(unsigned __int64, unsigned __int64);
};
}

namespace GFx {
class DisplayObjectBase {
public:
    char pad_v[0x6a];
    unsigned char Flags;
    char pad_tail[5];
};

class InteractiveObject : public DisplayObjectBase {
public:
    char pad_io[0xd8 - 0x70];
};

typedef void (*PFN)(DisplayObjectBase*);

class ButtonDef;

class Button : public InteractiveObject {
public:
    struct Entry {
        DisplayObjectBase* p;
        char pad[8];
    };
    struct StateCharacters {
        Entry* m_entries;
        size_t m_count;
        char pad[16];
    };

    ButtonDef* pDef;
    StateCharacters States[4];
    int LastMouseFlags;
    int mMouseFlags;
    int MouseState;

    // src: PC_PDB_2019 0x142275040
    virtual void RemoveDisplayObject(DisplayObjectBase* chToRemove);
};
}
}

void Scaleform::GFx::Button::RemoveDisplayObject(Scaleform::GFx::DisplayObjectBase* chToRemove)
{
    size_t z = 0;
    StateCharacters* sc = States;
    for (size_t n = 4; n; --n, ++sc) {
        size_t i = z;
        if (i >= sc->m_count) continue;
        size_t off = z;
        do {
            DisplayObjectBase* ch = *(DisplayObjectBase**)((char*)*((Entry**)&sc->m_entries) + off);
            if (ch) {
                unsigned char f = ch->Flags;
                unsigned char s = f >> 7;
                unsigned char* q = &s;
                DisplayObjectBase* match = ((*q) & 1) ? ch : 0;
                if (match == chToRemove) {
                    PFN* vt = *(PFN**)match;
                    vt[0x258 / 8](match);
                    DisplayObjectBase** slot = (DisplayObjectBase**)((char*)*((Entry**)&sc->m_entries) + off);
                    if (*slot) Scaleform_RefCountNTSImpl_Release(*slot);
                    *slot = 0;
                }
            }
            ++i;
            off += 0x10;
        } while (i < sc->m_count);
    }
}
}   // namespace ns_Scaleform_GFx_Button_RemoveDisplayObject

// @f4 0x142275100  Scaleform/gfx/GFx_Button.cpp:243
namespace ns_Scaleform_GFx_Button_Restart {
struct DisplayObjectBase;

struct Entry
{
    DisplayObjectBase* pCharacter;
    void* unk8;
};

struct StateGroup
{
    Entry* data;
    unsigned __int64 size;
};

struct DisplayObjectBase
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
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
};

struct Button
{
    void Restart();
};

void Button::Restart()
{
    *(uint32_t*)(this + 0x160) = 0;
    *(uint32_t*)(this + 0x164) = 0;
    *(uint32_t*)(this + 0x168) = 0;
    *((uint8_t*)this + 0xc0) = 0;

    StateGroup* group = (StateGroup*)(this + 0xe8);
    for (__int64 outer = 4; outer != 0; outer--)
    {
        for (unsigned __int64 i = 0; i < group->size; i++)
        {
            DisplayObjectBase* c = group->data[i].pCharacter;
            if (c != 0)
            {
                c->vf70();
            }
        }
        group = (StateGroup*)((uint8_t*)group + 0x20);
    }
}
}   // namespace ns_Scaleform_GFx_Button_Restart

// @f4 0x142275270  Scaleform/gfx/GFx_Button.cpp:710
namespace ns_Scaleform_GFx_Button_SetStateChangeFlags {
struct DisplayObjectBase {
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
    virtual void unk1d8();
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
    virtual void unk278(uint8_t flag);
};

struct Slot {
    DisplayObjectBase* entry;
    uint64_t unk08;
};

struct Group {
    Slot* slots;
    uint64_t count;
    uint64_t unk10;
    uint64_t unk18;
};

struct Button {
    uint8_t unk00[0xb8];
    uint32_t flags;
    uint8_t unkBC[0x2c];
    Group groups[4];
};

void Scaleform_GFx_Button_SetStateChangeFlags(Button* owner, uint8_t flag)
{
    owner->flags = (owner->flags & 0xfff0ffff) | ((flag & 0xf) << 16);

    for (int g = 0; g < 4; ++g)
    {
        Group* group = &owner->groups[g];
        for (uint64_t i = 0; i < group->count; ++i)
        {
            DisplayObjectBase* entry = group->slots[i].entry;
            if (entry)
                entry->unk278(flag);
        }
    }
}
}   // namespace ns_Scaleform_GFx_Button_SetStateChangeFlags

// @f4 0x142275310  Scaleform/gfx/GFx_Button.cpp:225
namespace ns_Scaleform_GFx_Button_SetVisible {
namespace Scaleform { namespace GFx {

class MovieImpl
{
public:
    char pad00[0x2f80];
    unsigned long Flags;        // 0x2f80
    bool IsAdvanceAllowedFlag() const { return (Flags >> 11) & 1; }
};

struct MovieRoot
{
    char pad00[0x10];
    MovieImpl* pMovie;          // 0x10
};

class DisplayObjectBase
{
public:
    virtual void v000();
protected:
    void SetVisibleFlag(bool visible);
};

class InteractiveObject;

class DisplayObjContainer;

class Button;

class InteractiveObject : public DisplayObjectBase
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
    virtual void v00a();
    virtual void v00b();
    virtual void v00c();
    virtual void v00d();
    virtual void v00e();
    virtual void v00f();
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
    virtual void v01a();
    virtual void v01b();
    virtual void v01c();
    virtual void v01d();
    virtual void v01e();
    virtual void v01f();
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
    virtual void v02a();
    virtual void v02b();
    virtual void v02c();
    virtual void v02d();
    virtual void v02e();
    virtual void v02f();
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
    virtual void v03a();
    virtual void v03b();
    virtual void v03c();
    virtual void v03d();
    virtual void v03e();
    virtual void v03f();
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
    virtual void v04a();
    virtual void v04b();
    virtual void v04c();
    virtual void v04d();
    virtual void v04e();
    virtual void v04f();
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
    virtual void v05a();
    virtual void v05b();
    virtual void v05c();
    virtual void v05d();
    virtual void v05e();
    virtual void v05f();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void ParentVisibilityChanged();   // 0x340
    template <class T> void ModifyOptimizedPlayListLocal();

    bool IsNoAdvanceLocal() const { return (Flags >> 3) & 1; }
    void SetNoAdvanceLocal(bool b)
    {
        if (b)
            Flags |= 0x8;
        else
            Flags &= ~0x8u;
    }

    char pad08[0x20 - 0x08];
    MovieRoot* pRoot;           // 0x20
    char pad28[0x38 - 0x28];
    InteractiveObject* pParent; // 0x38
    char pad40[0xb8 - 0x40];
    unsigned long Flags;        // 0xb8
};

class Button : public InteractiveObject
{
public:
    // src: PC_PDB_2019 0x142275310
    virtual void SetVisible(bool visible);
};

void Button::SetVisible(bool visible)
{
    SetVisibleFlag(visible);
    MovieImpl* pMovie = pRoot->pMovie;
    if (pMovie)
    {
        bool noAdvance = !visible && pMovie->IsAdvanceAllowedFlag();
        if (noAdvance != IsNoAdvanceLocal())
        {
            SetNoAdvanceLocal(noAdvance);
            ModifyOptimizedPlayListLocal<Button>();
            if (pParent && !pParent->IsNoAdvanceLocal())
                ParentVisibilityChanged();
        }
    }
}

}}
}   // namespace ns_Scaleform_GFx_Button_SetVisible

// @f4 0x1422753b0  Scaleform/gfx/GFx_Button.cpp:703
namespace ns_Scaleform_GFx_Button_SwitchState {
struct AvmButtonBase
{
    virtual void unk00();
    virtual void ToAvmInteractiveObjBase();
    virtual void ToAvmSpriteBase();
    virtual void ToAvmButttonBase();
    virtual void ToAvmTextFieldBase();
    virtual void ToAvmDispContainerBase();
    virtual void GetAbsolutePath();
    virtual void HasEventHandler();
    virtual void OnEvent();
    virtual void OnEventLoad();
    virtual void OnEventUnload();
    virtual void OnUnloading();
    virtual void ActsAsButton();
    virtual void GetCursorType();
    virtual void CloneInternalData();
    virtual void CopyPhysicalProperties();
    virtual void OnFocus();
    virtual void OnGettingKeyboardFocus();
    virtual void OnKeyEvent();
    virtual void OnLosingKeyboardFocus();
    virtual void IsFocusEnabled();
    virtual void IsTabable();
    virtual void CreateCharacters();
    virtual void OnMouseEvent();
    virtual void OnButtonKeyEvent();
    virtual void SwitchState(uint32_t value);
};

struct AvmDisplayObjBase
{
    virtual void unk00();
    virtual void ToAvmInteractiveObjBase();
    virtual void ToAvmSpriteBase();
    virtual AvmButtonBase *ToAvmButttonBase();
};

struct Button
{
    uint8_t unk00[0x6d];
    uint8_t index;
    uint8_t unk6e[0x168 - 0x6e];
    uint32_t value;
    void SwitchState();
};

void Button::SwitchState()
{
    uint8_t index = this->index;
    if (index)
    {
        uint64_t slotIndex = index;
        AvmDisplayObjBase *object = (AvmDisplayObjBase *)((uint8_t *)this + slotIndex * 4);
        AvmButtonBase *result = object->ToAvmButttonBase();
        result->SwitchState(value);
    }
}
}   // namespace ns_Scaleform_GFx_Button_SwitchState

// @f4 0x1422753f0  Scaleform/gfx/GFx_Button.cpp:640
namespace ns_Scaleform_GFx_Button_UnloadCharactersForState {
extern "C" {
void Scaleform_ArrayDataBase_ResizeNoConstruct_Button(void* self, void* array, unsigned __int64 newSize);
void Scaleform_RefCountNTSImpl_Release(void* pObject);
void Scaleform_Render_TreeContainer_Remove(void* container, int index, unsigned __int64 count);
}

namespace Scaleform {
namespace GFx {

struct DisplayObjectVtbl
{
    void* slots0[0x228 / 8];
    void* (__fastcall* GetRenderContainer)(void* object);  // +0x228
    void* slots1[(0x250 - 0x230) / 8];
    bool (__fastcall* IsCharacter)(void* object);          // +0x250
    void (__fastcall* UnloadCharacter)(void* object);      // +0x258
};

struct DisplayObjectBase
{
    char pad0[0x6a];
    unsigned short flags;  // +0x6a

};

struct CharToRec
{
    DisplayObjectBase* pObject;
    char pad0[8];
};

struct ArrayData
{
    CharToRec* Data;
    unsigned __int64 Size;
};

struct TreeNode
{
    char pad0[0x20];
    void* field20;
};

struct NodeInfo
{
    char pad0[0x90];
    void* flag;     // +0x90
    void* field98;  // +0x98
};

struct StateCharacters
{
    TreeNode* field0;  // +0x00
    ArrayData Characters;  // +0x08
    char pad0[8];
};

class Button
{
public:
    enum ButtonState : int
    {
        ButtonUp = 0,
        ButtonOver = 1,
        ButtonDown = 2,
        ButtonDisabled = 3
    };

    void UnloadCharactersForState(ButtonState state);

    char pad0[0xe0];
    StateCharacters States[4];
};

void Button::UnloadCharactersForState(ButtonState state)  // src: PC_PDB_2019 0x1422753f0
{
    unsigned __int64 v2 = 0;
    unsigned __int64 count = 0;
    ArrayData* characters = &this->States[state].Characters;

    if (characters->Size > 0)
    {
        __int64 offset = 0;
        do
        {
            DisplayObjectBase* object = *(DisplayObjectBase**)((char*)characters->Data + offset);
            DisplayObjectBase* candidate = (((unsigned char)((unsigned int)object->flags >> 7)) & 1) ? object : nullptr;
            if (candidate != nullptr && ((DisplayObjectVtbl*)*(void**)object)->IsCharacter(object))
                ((DisplayObjectVtbl*)*(void**)object)->UnloadCharacter(object);

            CharToRec* data = characters->Data;
            DisplayObjectBase* old = *(DisplayObjectBase**)((char*)data + offset);
            if (old != nullptr)
                Scaleform_RefCountNTSImpl_Release(old);
            *(void**)((char*)data + offset) = nullptr;
            ++count;
            offset += 0x10;
        } while (count < characters->Size);
    }

    Scaleform_ArrayDataBase_ResizeNoConstruct_Button(characters, characters, 0);

    TreeNode* node = this->States[state].field0;
    if (node != nullptr)
    {
        unsigned __int64 page = (unsigned __int64)node & 0xFFFFFFFFFFFFF000ull;
        void* base = *(void**)(page + 0x20);
        unsigned int slot = (unsigned int)(((__int64)((unsigned __int64)node - page - 56)) / 56);
        NodeInfo* info = *(NodeInfo**)((char*)base + (size_t)slot * 8 + 0x28);
        void* flag = info->flag;
        if (flag != nullptr)
        {
            if (((unsigned __int64)flag & 1) != 0)
                v2 = *(unsigned __int64*)(((unsigned __int64)flag & ~1ull) + 8);
            else
            {
                v2 = (info->field98 != nullptr) ? 1 : 0;
                ++v2;
            }
        }
        Scaleform_Render_TreeContainer_Remove(node, 0, v2);
        if (this->States[state].field0->field20 != nullptr)
        {
            void* render = ((DisplayObjectVtbl*)*(void**)this)->GetRenderContainer(this);
            Scaleform_Render_TreeContainer_Remove(render, 0, 1);
        }
    }
}

}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_Button_UnloadCharactersForState

// @f4 0x142b21310  Scaleform/kernel/SF_RefCount.h:402
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Scaleform_Render_Matrix3x4_float_Identity;

// Sets the global matrix to identity.
void init_Scaleform_Render_Matrix3x4_float_Identity_GFx_Button()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.entry[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[2][2] = 1.0f;
}
