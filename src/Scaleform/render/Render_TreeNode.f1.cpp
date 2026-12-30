// Functions of Scaleform/render/Render_TreeNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1421ce010  Scaleform/render/Render_TreeNode.h:248
namespace ns_Scaleform_Render_TreeNode_GetScale9Grid {
// src: PC_PDB_2019 0x1421ce010 (function name)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (class template, members x1, y1, x2, y2)
        template <class T>
        class RectData
        {
        public:
            T x1, y1, x2, y2;
        };

        // The float specialization keeps the first member 16-byte aligned: the library declares this alignment
        // (its SIMD build option, which the game has), here written as the plain MSVC keyword.
        template <>
        class RectData<float>
        {
        public:
            __declspec(align(16)) float x1;
            float y1, x2, y2;
        };

        // src: PDB 1.10.155 (class template, constructors from a value and by copy, SetRect)
        template <class T>
        class Rect : public RectData<T>
        {
        public:
            explicit Rect(T val) { SetRect(val, val); }
            Rect(const Rect<T>& rc) { SetRect(rc); }

            void SetRect(T w, T h) { SetRect(0, 0, w, h); }
            void SetRect(T l, T t, T r, T b)
            {
                this->x1 = l;
                this->y1 = t;
                this->x2 = r;
                this->y2 = b;
            }
            void SetRect(const Rect<T>& rc) { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
        };

        typedef Rect<float> RectF;

        // src: PDB 1.10.155 (enumeration; only the value this function uses)
        enum StateType
        {
            State_Scale9 = 2
        };

        // src: PDB 1.10.155 (class, member pData)
        class State
        {
        public:
            void* GetData() const { return pData; }

            unsigned char unknown000[8];
            void* pData;
        };

        // src: PDB 1.10.155 (class, member Scale9 of the grid data)
        struct Scale9GridRect
        {
            unsigned char unknown000[0x10];
            RectF Scale9;
        };

        // src: PDB 1.10.155 (class, GetType_Static, GetRect)
        class Scale9State : public State
        {
        public:
            static StateType GetType_Static() { return State_Scale9; }

            RectF GetRect() const
            {
                Scale9GridRect* sgrect = (Scale9GridRect*)GetData();
                return sgrect->Scale9;
            }
        };

        // src: PDB 1.10.155 (class, GetState)
        class StateBag
        {
        public:
            const State* GetState(StateType state) const;

            template <class StateKind>
            const StateKind* GetState() const
            {
                return static_cast<const StateKind*>(GetState(StateKind::GetType_Static()));
            }

            unsigned char unknown000[8];
        };

        namespace ContextImpl
        {
            struct EntryData
            {
                unsigned char unknown000[0x40];
                StateBag States;
            };

            struct SnapshotPage
            {
                unsigned char unknown000[0x28];
                EntryData* pData[72];
            };

            struct EntryPage;

            // src: PDB 1.10.155 (class)
            class Entry
            {
            public:
                const EntryData* GetReadOnlyDataBase() const;

                unsigned char unknown000[0x38];
            };

            struct EntryPage
            {
                unsigned char unknown000[0x20];
                SnapshotPage* pSnapshotPage;
                unsigned char unknown028[0x10];
                Entry Entries[72];
            };

            inline const EntryData* Entry::GetReadOnlyDataBase() const
            {
                EntryPage* page = (EntryPage*)(((size_t)this) & ~(size_t)0xfff);
                unsigned index = unsigned(this - &page->Entries[0]);
                return page->pSnapshotPage->pData[index];
            }
        }

        // src: PDB 1.10.155 (class, base Entry, GetState, GetScale9Grid)
        class TreeNode : public ContextImpl::Entry
        {
        public:
            RectF GetScale9Grid() const;
        };

        RectF TreeNode::GetScale9Grid() const
        {
            const Scale9State* state = GetReadOnlyDataBase()->States.GetState<Scale9State>();
            return state ? state->GetRect() : RectF(0);
        }
    }
}
}   // namespace ns_Scaleform_Render_TreeNode_GetScale9Grid

// @f4 0x1421ce6b0  Scaleform/render/Render_TreeNode.cpp:930
namespace ns_Scaleform_Render_TreeContainer_NodeData_PropagateUp {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TreeNode.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421ce6b0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef unsigned short      UInt16;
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
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
}
namespace Scaleform {
struct AllocInfo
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
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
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
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
public:
       void* operator new(UPInt sz, Scaleform::MemAddressPtr adr) ;              void operator delete(void *p, Scaleform::MemAddressPtr) ;
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C>
class Ptr
{
public:
    inline Ptr(C &robj) ;
    inline C* GetPtr() const               ;
    inline operator C* () const            ;
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorMov
{
};
}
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
enum EdgeAAMode
{
    EdgeAA_Inherit = 0x0000,
    EdgeAA_On      = 0x0004,
    EdgeAA_Off     = 0x0008,
    EdgeAA_Disable = 0x000C
};
enum TreeNodeFlags
{
    NF_Visible              = 0x0001,
    NF_HasMask              = 0x0010,
    NF_MaskNode             = 0x0020,
    NF_3D                   = 0x0200,
    NF_HasFilter            = 0x0400,
    NF_HasViewMatrix3D      = 0x0800,
    NF_HasProjectionMatrix3D= 0x1000,
    NF_HasOrigScale9Parent  = 0x2000,
    NF_3DChild              = 0x4000,
    NF_EdgeAA_Inherit   = EdgeAA_Inherit,
    NF_EdgeAA_On        = EdgeAA_On,
    NF_EdgeAA_Off       = EdgeAA_Off,
    NF_EdgeAA_Disable   = EdgeAA_Disable,
    NF_EdgeAA_Mask      = 0x000C,
    NF_Culled           = 0x0002,
    NF_PartOfMask       = 0x0040,
    NF_PartOfScale9     = 0x0080,
    NF_PartOf3D         = 0x0100,
    NF_PartOfFilter     = 0x0200,
    NF_ExpandedBounds   = 0x0400,
    NF_TreeNode_Mask    = NF_Visible | NF_HasMask | NF_MaskNode | NF_3D | NF_EdgeAA_Mask | NF_HasFilter |
                          NF_HasViewMatrix3D | NF_HasProjectionMatrix3D | NF_HasOrigScale9Parent | NF_3DChild,
    NF_CacheNode_Mask   = NF_TreeNode_Mask |
                          NF_Culled | NF_PartOfMask | NF_PartOfScale9 | NF_ExpandedBounds | NF_3D |
                          NF_HasOrigScale9Parent | NF_PartOf3D | NF_PartOfFilter
};
enum TreeChangeConstants
{
    Change_Context_NewNode  = 0x80000000,
    Change_Context_Mask     = Change_Context_NewNode,
    Change_Matrix           = 0x00000001,
    Change_CxForm           = 0x00000002,
    Change_Visible          = 0x00000004,
    Change_AproxBounds      = 0x00000008,
    Change_MorphRatio       = 0x00000010,
    Change_EdgeAAMode       = 0x00000020,
    Change_IsMask           = 0x00000080,
    Change_ChildInsert      = 0x00000100,
    Change_ChildRemove      = 0x00000200,
    Change_Shape            = 0x00000400,
    Change_TextLayout       = Change_Shape,
    Change_Viewport         = 0x00001000,
    Change_3D               = 0x00002000,
    Change_Node_Mask        = 0x0000FFFF,
    Change_State_Scale9             = 0x00010000,
    Change_State_BlendMode          = 0x00020000,
    Change_State_MaskNode           = 0x00040000,
    Change_State_ViewMatrix3D       = 0x00080000,
    Change_State_ProjectionMatrix3D = 0x00100000,
    Change_State_Filter             = 0x00200000,
    Change_State_UserData           = 0x00400000,
    Change_State_Mask               = 0x00FF0000,
    Change_State_Effect_Mask= Change_State_BlendMode | Change_State_MaskNode | Change_State_Filter |
                              Change_State_ViewMatrix3D | Change_State_ProjectionMatrix3D | Change_State_UserData,
    Change_HandleChanges_Mask = Change_ChildInsert | Change_ChildRemove | Change_EdgeAAMode |
                                Change_Shape | Change_TextLayout | Change_MorphRatio | Change_3D | Change_Viewport,
    Update_Pattern          = 0x01000000,
    Update_PatternBounds    = 0x02000000,
    Update_Pattern_Mask     = 0x03000000,
    Update_InList           = 0x80000000
};
}}
namespace Scaleform { namespace Render {
class TreeCacheNode;
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
    template<class C> struct NonlocalCloneArg;
}
    using ContextImpl::Context;
    using ContextImpl::ContextData_ImplMixin;
    using ContextImpl::NonlocalCloneArg;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
struct EntryPage;
struct SnapshotPage;
class EntryData;
class EntryChange;
class Entry
{
protected:
    friend class Snapshot;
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
    struct PropagateNode : public ListNode<PropagateNode>
    {
    };
    PropagateNode   PNode;
protected:
    EntryData*      getWritableData(unsigned changeBits);
public:
    inline const EntryData* GetReadOnlyDataBase() const;
    inline EntryChange* GetChange() const           { return pChange; }
};
class EntryData
{
public:
    virtual void        Destroy()                            = 0;
protected:
    UInt16      Type;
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
    unsigned        UseCount;
    Snapshot*       pSnapshot;
    SnapshotPage*   pSnapshotPage;
    SnapshotPage*   pDisplaySnapshotPage;
    SnapshotPage*   pTempPage;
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
    EntryPage*      pEntryPage;
    SnapshotPage*   pOlderSnapshotPage;
    SnapshotPage*   pNewerSnapshotPage;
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
class Cxform
{
public:
    __declspec(align(16)) float M[2][4];
};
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
public:
    enum NoInitType { NoInit };
    inline Rect( )                                         { SetRect(0, 0, 0, 0); }
    inline Rect(NoInitType)                                { }
    inline void SetRect(T l, T t, T r, T b)                      { x1=l; y1=t; x2=r; y2=b; }
    inline void SetRect(const Rect<T> &rc)                       { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
    inline bool IsEmpty() const    { return (x1 >= x2) || (y1 >= y2); }
    inline void UnionRect(Rect<T> *pdest, const Rect<T> &r) const;
    inline const Rect<T>& operator =  (const Rect<T> &r)   { SetRect(r); return *this; }
    inline bool operator != (const Rect<T> &r) const       { return ((x1!=r.x1)||(x2!=r.x2)||(y1!=r.y1)||(y2!=r.y2) ); }
};
template <class T>
inline void    Rect<T>::UnionRect(Rect<T> *pdest, const Rect<T> &r) const
{
    pdest->x1 = (x1>r.x1) ? r.x1 : x1;
    pdest->x2 = (x2>r.x2) ? x2   : r.x2;
    pdest->y1 = (y1>r.y1) ? r.y1 : y1;
    pdest->y2 = (y2>r.y2) ? y2   : r.y2;
}
template <class T>
class RectRef : public Rect<T>, public RefCountBase<Rect<T>, Stat_Default_Mem>
{
public:
    inline void operator = (const Rect<T> &r)
    {
        x1 = r.x1;
        y1 = r.y1;
        x2 = r.x2;
        y2 = r.y2;
    }
};
typedef Rect<float>  RectF;
typedef RectRef<float>  RectFRef;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
    float y1, x2, y2;
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
 public:
     void     EncloseTransform(Rect<T> *pr, const Rect<T>& r) const;
    Rect<T>            EncloseTransform(const Rect<T>& r) const;
};
template<typename T>
inline Rect<T>  Matrix2x4<T>::EncloseTransform(const Rect<T>& r) const
{
    Rect<T> d(Rect<T>::NoInit);
    EncloseTransform(&d, r);
    return d;
}
typedef Matrix2x4<float> Matrix2F;
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    public:
        static const unsigned Rows = 3;
        T   M[Rows][4];
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    public:
         void      EncloseTransform(Rect<T> *pr, const Rect<T>& r) const;
         Rect<T>   EncloseTransform(const Rect<T>& r) const { Rect<T> d(Rect<T>::NoInit); EncloseTransform(&d, r); return d; }
    };
    template <typename T>
    class Matrix3x4Ref: public Matrix3x4<T>, public RefCountBase<Matrix3x4<T>, Stat_Default_Mem>
    {
    };
    typedef Matrix3x4<float> Matrix3F;
}}
namespace Scaleform { namespace Render {
enum StateType
{
    State_None,
    State_BlendMode,
    State_Scale9,
    State_Filter,
    State_MaskNode,
    State_ViewMatrix3D,
    State_ProjectionMatrix3D,
    State_UserData,
    State_OrigScale9Parent,
    State_Internal_MaskOwner,
    State_OrigNodeBounds,
    State_Type_Count
};
class StateData
{
public:
    class Interface
    {
    };
    class Interface_RefCountImpl : public Interface
    {
    };
};
class State : public StateData
{
};
class StateBag : private StateData
{
public:
    void         SetState(Interface* i, RefCountImpl* data) ;
    bool         RemoveState(StateType type);
};
}}
namespace Scaleform { namespace Render {
class OrigNodeBoundsState : public State
{
public:
    static Interface InterfaceImpl;
};
}}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry
{
public:
    class NodeData : public Context::EntryData
    {
    private:
        Matrix3F    M34;
    public:
        StateBag    States;
        Cxform      Cx;
        RectF    AproxLocalBounds;
        RectF    AproxParentBounds;
        bool expandByFilterBounds(RectF* bounds, bool boundsEmpty) const;
        void updateOriginalBoundState(const RectF& bounds);
        bool  IsVisible() const     { return (Flags & NF_Visible) != 0; }
        bool  Is3D() const          { return (Flags & NF_3D) != 0; }
        template<class S>
        const S* GetState() const   ;
        const Matrix2F &M2D() const { return *(Matrix2F *)(void*)&M34; }
        const Matrix3F &M3D() const { return M34; }
    };
     inline const NodeData* GetReadOnlyData() const { return (const NodeData*)Entry::GetReadOnlyDataBase(); }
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
        TreeNode*       pNodes[FirstNodeSize];
    };
    union  {
        TreeNode*  pNodes[FixedStoreSize];
        UPInt      pData[FixedStoreSize];
    };
    static bool       hasArrayDataBit(UPInt data)  { return (data & 1) != 0; }
    static ArrayData* toArrayData(UPInt data)      { return (ArrayData*)(data & ~(UPInt)1); }
    bool        hasArrayData() const  { return hasArrayDataBit(pData[0]); }
    ArrayData*  getArrayData() const  { return toArrayData(pData[0]); }
    void       setCapacity(UPInt capacity) { pData[1] = capacity; }
public:
    UPInt GetSize() const
    {
        if (!pNodes[0])
            return 0;
        if (hasArrayData())
            return getArrayData()->Size;
        return pNodes[1] ? 2 : 1;
    }
    TreeNode*const* GetMultipleAt(UPInt index) const;
    void        SignalFrameCapture()
    {
        if (hasArrayData())
            setCapacity(0);
    }
};
class TreeContainer : public TreeNode
{
public:
    class NodeData : public ContextData_ImplMixin<NodeData, TreeNode::NodeData>
    {
    public:
        TreeNodeArray Children;
        virtual bool        PropagateUp(Entry* entry) const;
    };
    inline NodeData* GetWritableData(unsigned cb) { return (NodeData*)Entry::getWritableData(cb); }
};
}}
namespace Scaleform { namespace Render {
// @f4-second-body 0x1421d0470
void TreeNode::NodeData::updateOriginalBoundState(const RectF& bounds)
{
    if (AproxLocalBounds != bounds)
    {
        Ptr<RectFRef> orgBoundsRef = *new((Scaleform::MemAddressPtr)(this)) RectFRef();
        *orgBoundsRef = bounds;
        States.SetState(&OrigNodeBoundsState::InterfaceImpl, orgBoundsRef.GetPtr());
    }
    else if (GetState<OrigNodeBoundsState>())
    {
        States.RemoveState(State_OrigNodeBounds);
    }
}
TreeNode*const* TreeNodeArray::GetMultipleAt(UPInt index) const
{
    TreeNode*const* nodes;
    if (!pNodes[0])
    {
        if (index == 0)
            return 0;
    }
    if (hasArrayData())
    {
        ArrayData* data = getArrayData();
        nodes = data->pNodes;
    }
    else
    {
        nodes = pNodes;
    }
    return nodes + index;
}
bool TreeContainer::NodeData::PropagateUp(Context::Entry* entry) const
{
    TreeContainer* pc = (TreeContainer*)entry;
    UPInt           count = Children.GetSize();
    TreeNode*const* nodes = Children.GetMultipleAt(0);
    RectF   bounds, orgBounds, parentBounds;
    bool    boundsEmpty = true;
    for (UPInt i = 0; i< count; i++)
    {
        TreeNode* child = nodes[i];
        const TreeNode::NodeData* childData = child->GetReadOnlyData();
        if (childData->IsVisible() && !childData->AproxParentBounds.IsEmpty())
        {
            if (boundsEmpty)
            {
                bounds = childData->AproxParentBounds;
                boundsEmpty = false;
            }
            else
            {
                bounds.UnionRect(&bounds, childData->AproxParentBounds);
            }
        }
    }
    if (!boundsEmpty)
    {
        orgBounds = bounds;
        boundsEmpty = expandByFilterBounds(&bounds, false );
        if ( !Is3D() )
        {
            parentBounds = M2D().EncloseTransform(bounds);
        }
        else
        {
            parentBounds = M3D().EncloseTransform(bounds);
        }
    }
    if ((bounds != AproxLocalBounds) || (parentBounds != AproxParentBounds))
    {
        NodeData* wdata = pc->GetWritableData(Change_AproxBounds | Change_Matrix);
        wdata->AproxLocalBounds = bounds;
        wdata->AproxParentBounds= parentBounds;
        wdata->updateOriginalBoundState(orgBounds);
        if (pc->GetChange())
            wdata->Children.SignalFrameCapture();
        return IsVisible();
    }
    else
    {
        if (pc->GetChange())
            pc->GetWritableData(0)->Children.SignalFrameCapture();
    }
    return false;
}
}}
}   // namespace ns_Scaleform_Render_TreeContainer_NodeData_PropagateUp
