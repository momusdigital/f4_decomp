// Functions of Scaleform/render/Render_TreeNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x1421cc140  Scaleform/kernel/sf_allocator.h:80
namespace ns_Scaleform_ConstructAlt_TreeContainer_ContextImpl {
namespace Scaleform {

typedef size_t UPInt;

template <class T, class S>
inline T* ConstructAlt(void* p, const S& source)
{
    return ::new (p) T(source);
}

namespace Render {

namespace ContextImpl {

template <class C>
struct NonlocalCloneArg
{
    const C* pC;

    NonlocalCloneArg(const C& c) : pC(&c) {}
    NonlocalCloneArg(const NonlocalCloneArg& src) : pC(src.pC) {}
};

}

class TreeNodeArray
{
public:
    TreeNodeArray() { pData[0] = pData[1] = 0; }

    UPInt pData[2];
};

class TreeNode
{
public:
    class NodeData
    {
    public:
        NodeData(ContextImpl::NonlocalCloneArg<NodeData> src);
        virtual ~NodeData();

        char nodeState[0x88];
    };
};

class TreeContainer : public TreeNode
{
public:
    class NodeData : public TreeNode::NodeData
    {
    public:
        NodeData(ContextImpl::NonlocalCloneArg<NodeData> src)
            : TreeNode::NodeData(ContextImpl::NonlocalCloneArg<TreeNode::NodeData>(*src.pC))
        {
        }
        virtual ~NodeData();

        TreeNodeArray Children;
    };
};

}

// src: PC_PDB_2019 0x1421cc140
template Render::TreeContainer::NodeData* ConstructAlt<Render::TreeContainer::NodeData, Render::ContextImpl::NonlocalCloneArg<Render::TreeContainer::NodeData> >(
    void* p, const Render::ContextImpl::NonlocalCloneArg<Render::TreeContainer::NodeData>& source);

}
}   // namespace ns_Scaleform_ConstructAlt_TreeContainer_ContextImpl

// @f4 0x1421cef00  Scaleform/render/Render_TreeNode.cpp:404
namespace ns_Scaleform_Render_TreeNode_SetFilters {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TreeNode.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421cef00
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
public:
     void    Release();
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
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline Ptr(C &robj) : pObject(&robj)
    { }
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    inline operator C* () const            { return pObject; }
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
        bool IsAdded() const { return pPrev != 0;}
    };
    PropagateNode   PNode;
    void            addToPropagateImpl();
protected:
    EntryData*      getWritableData(unsigned changeBits);
public:
    inline const EntryData* GetReadOnlyDataBase() const;
    inline void         AddToPropagate() { if (!PNode.IsAdded()) addToPropagateImpl(); }
};
class EntryData
{
public:
    virtual ~EntryData();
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
}}}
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
    public:
        enum RefBehaviour
        {
            Ref_All,
            Ref_NoTreeNode,
            Ref_ReleaseTreeNodeOnly
        };
        virtual void     AddRef(void*, RefBehaviour) = 0;
    };
    class Interface_RefCountImpl : public Interface
    {
    public:
        virtual void AddRef(void* data, RefBehaviour);
    };
};
class State : public StateData
{
};
class StateBag : private StateData
{
public:
    void         SetStateVoid(Interface* i, void* data);
    void         SetState(Interface* i, RefCountImpl* data) { SetStateVoid(i, data); }
    bool         RemoveState(StateType type);
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix4x4Data
{
};
template <typename T>
class Matrix4x4 : public Matrix4x4Data<T>
{
};
template <typename T>
class Matrix4x4Ref: public Matrix4x4<T>, public RefCountBase<Matrix4x4<T>, Stat_Default_Mem>
{
};
}}
namespace Scaleform { namespace Render {
class FilterSet;
class FilterState : public State
{
public:
    typedef State::Interface_RefCountImpl Interface;
    static Interface Scaleform_Render_FilterState_InterfaceImpl;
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
        bool  HasFilter() const     { return (Flags & NF_HasFilter) != 0; }
    };
    inline NodeData* GetWritableData(unsigned cb) { return (NodeData*)Entry::getWritableData(cb); } inline const NodeData* GetReadOnlyData() const { return (const NodeData*)Entry::GetReadOnlyDataBase(); }
    void              SetFilters(const FilterSet* filters);
};
}}
namespace Scaleform { namespace Render {
class FilterSet : public RefCountBase<FilterSet, Stat_Default_Mem>
{
public:
    unsigned      GetFilterCount() const;
    FilterSet*    Clone(bool deepCopy = true, MemoryHeap *heap = 0) const;
};
}}
namespace Scaleform { namespace Render {
void TreeNode::SetFilters(const FilterSet* filters)
{
    if ( filters && filters->GetFilterCount() > 0 )
    {
        Ptr<FilterSet> set = *filters->Clone();
        NodeData* pdata = GetWritableData(Change_State_Filter|Change_CxForm);
        pdata->States.SetState(&FilterState::Scaleform_Render_FilterState_InterfaceImpl, set);
        pdata->Flags |= NF_HasFilter;
    }
    else if ( GetReadOnlyData()->HasFilter() )
    {
        NodeData* pdata = GetWritableData(Change_State_Filter|Change_CxForm);
        pdata->States.RemoveState(State_Filter);
        pdata->Flags &= ~NF_HasFilter;
    }
    else
    {
        return;
    }
    AddToPropagate();
}
}}
}   // namespace ns_Scaleform_Render_TreeNode_SetFilters

// @f4 0x1421cf560  Scaleform/render/Render_TreeNode.cpp:527
#pragma push_macro("SF_NOVTABLE")
namespace ns_Scaleform_Render_TreeNode_SetRendererFloat {
#define SF_NOVTABLE __declspec(novtable)

// Scaleform::Render::UserDataState::Data vftable (unnamed in the symbol map)
extern const void* const Scaleform_Render_UserDataState_Data_vftable[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    struct AllocInfo
    {
        AllocInfo(unsigned statId) : StatId(statId) {}

        unsigned StatId;
    };

    // stand-in: only the auto-heap allocation (slot 14) is reached here
    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void vf60();
        virtual void vf68();
        virtual void* AllocAutoHeap(const void* paddr, UPInt size, const AllocInfo* pinfo);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class SF_NOVTABLE RefCountVImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    // stand-in for RefCountBase<C, Stat>: the derived vftable is unnamed, so it is stored here by hand
    template <class C, int Stat>
    class SF_NOVTABLE RefCountBase : public RefCountVImpl
    {
    public:
        RefCountBase(const void* const* vt) { *reinterpret_cast<const void* const**>(this) = vt; }
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        Ptr& operator=(C* p)
        {
            if (p)
                p->AddRef();
            if (pObject)
                pObject->Release();
            pObject = p;
            return *this;
        }

        Ptr& operator=(C& p)
        {
            if (pObject)
                pObject->Release();
            pObject = &p;
            return *this;
        }

        C* operator->() const { return pObject; }
        C* GetPtr() const { return pObject; }

        C* pObject;
    };

    class StringLH
    {
    public:
        StringLH();

        void* pData;
    };

    namespace Render
    {
        enum StateType
        {
            State_UserData = 7
        };

        class StateData
        {
        public:
            class Interface
            {
            };
        };

        class State
        {
        public:
            StateData::Interface* pInterface;
            void* pData;
        };

        class StateBag
        {
        public:
            const State* GetState(StateType state) const;
            void SetStateVoid(StateData::Interface* pi, void* data);

            void* pData;
        };

        class UserDataState
        {
        public:
            class SF_NOVTABLE Data : public RefCountBase<Data, 2>
            {
            public:
                enum
                {
                    Data_RendererFloat = 2
                };

                Data() : RefCountBase<Data, 2>(Scaleform_Render_UserDataState_Data_vftable), RendererFloat(0), RendererMatrixSet(false), Flags(0)
                {
                }

                StringLH StringVal;
                float RendererFloat;
                bool RendererMatrixSet;
                unsigned Flags;
            };
        };

        class ContextImpl
        {
        public:
            class EntryPage;

            class EntryData
            {
            public:
                void* unk00;
                void* unk08;
                void* unk10;
                void* unk18;
                void* unk20;
                void* unk28;
                void* unk30;
                void* unk38;
                StateBag States;
            };

            class SnapshotPage
            {
            public:
                void* unk00;
                void* unk08;
                void* unk10;
                void* unk18;
                void* unk20;
                EntryData* pData[1];
            };

            class Entry
            {
            public:
                EntryPage* GetEntryPage() const;
                const EntryData* getReadOnlyDataBase() const;

            protected:
                EntryData* getWritableData(unsigned changeBits);

                void* unk00;
                void* unk08;
                void* unk10;
                void* unk18;
                void* unk20;
                void* unk28;
                void* unk30;
            };

            class EntryPage
            {
            public:
                void* unk00;
                void* unk08;
                void* unk10;
                void* unk18;
                SnapshotPage* pSnapshotPage;
                void* unk28;
                void* unk30;
                Entry Entries[1];
            };
        };

        inline ContextImpl::EntryPage* ContextImpl::Entry::GetEntryPage() const
        {
            return (EntryPage*)((UPInt)this & ~(UPInt)0xfff);
        }

        struct EntryRef
        {
            EntryRef(ContextImpl::EntryPage* page, unsigned index) : pPage(page), Index(index) {}
            const ContextImpl::EntryData* Get() const;

            ContextImpl::EntryPage* pPage;
            unsigned Index;
        };

        inline const ContextImpl::EntryData* GetEntryData(const EntryRef& ref)
        {
            return ref.pPage->pSnapshotPage->pData[ref.Index];
        }

        inline const ContextImpl::EntryData* EntryRef::Get() const
        {
            return pPage->pSnapshotPage->pData[Index];
        }

        inline const ContextImpl::EntryData* ContextImpl::Entry::getReadOnlyDataBase() const
        {
            EntryPage* page = GetEntryPage();
            return EntryRef(page, (unsigned)(this - page->Entries)).Get();
        }

        class TreeNode : public ContextImpl::Entry
        {
        public:
            typedef ContextImpl::EntryData NodeData;

            enum
            {
                Change_State_UserData = 0x400000
            };

            NodeData* GetWritableData(unsigned changeBits) { return getWritableData(changeBits); }
            const NodeData* GetReadOnlyData() const { return getReadOnlyDataBase(); }

            template <class S>
            const S* GetState() const
            {
                return (const S*)GetReadOnlyData()->States.GetState(State_UserData);
            }

            void SetRendererFloat(float f);
        };
    }
}

// Scaleform::Render::UserDataState::InterfaceImpl
extern Scaleform::Render::StateData::Interface Scaleform_Render_UserDataState_InterfaceImpl;

namespace Scaleform
{
    namespace Render
    {
        // src: PC_PDB_2019 0x1421cf560
        void TreeNode::SetRendererFloat(float f)
        {
            NodeData* pdata = GetWritableData(Change_State_UserData);
            Ptr<UserDataState::Data> data;
            const State* pstate = GetState<State>();
            if (pstate)
                data = (UserDataState::Data*)pstate->pData;
            else
                data = *new (Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, sizeof(UserDataState::Data), &AllocInfo(2))) UserDataState::Data;
            data->Flags |= UserDataState::Data::Data_RendererFloat;
            data->RendererFloat = f;
            pdata->States.SetStateVoid(&Scaleform_Render_UserDataState_InterfaceImpl, data.GetPtr());
        }
    }
}
}   // namespace ns_Scaleform_Render_TreeNode_SetRendererFloat
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x1421cf690  Scaleform/render/Render_TreeNode.cpp:498
namespace ns_Scaleform_Render_TreeNode_SetRendererString {
extern const void* const Scaleform_Render_UserDataState_Data_vftable[];

namespace Scaleform
{
    struct AllocInfo
    {
        unsigned int StatId;
    };

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void vf60();
        virtual void vf68();
        virtual void* AllocAutoHeap(const void* pthis, size_t size, const AllocInfo* info);
    };

    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        volatile int RefCount;

        RefCountImplCore() : RefCount(1) {}
    };

    class RefCountVImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    class String
    {
    public:
        uint64_t heapTypeBits;

        void operator=(const char* str);
    };

    class StringLH : public String
    {
    public:
        StringLH();
        using String::operator=;
    };

    namespace Render
    {
        namespace StateData
        {
            class Interface;
        }

        enum StateType
        {
            State_UserData = 7
        };

        class State
        {
        public:
            StateData::Interface* pInterface;
            void* pData;
        };

        class StateBag
        {
        public:
            const State* GetState(StateType type) const;
            void SetStateVoid(StateData::Interface* pinterface, void* pdata);
        };

        struct UserDataStateBase
        {
            RefCountImplCore core;

            UserDataStateBase()
            {
                *reinterpret_cast<const void* const**>(this) = Scaleform_Render_UserDataState_Data_vftable;
            }
        };

        struct UserDataStateData : public UserDataStateBase
        {
            StringLH RendererString;
            float RendererFloat;
            bool DisableBatching;
            uint8_t pad1D;
            uint16_t pad1E;
            unsigned int Flags;

            UserDataStateData()
                : RendererString()
                , RendererFloat(0.0f)
                , DisableBatching(false)
                , Flags(0)
            {
            }

            static void* operator new(size_t size, const void* pthis);
            static void operator delete(void*, const void*) {}
        };

        namespace ContextImpl
        {
            class EntryData
            {
            public:
                uint64_t unk00, unk08, unk10, unk18;
                uint64_t unk20, unk28, unk30, unk38;
                StateBag States;
            };

            struct SnapshotPage
            {
                uint64_t unk00, unk08, unk10, unk18, unk20;
                EntryData* pData[1];
            };

            struct EntryPageBase
            {
                uint64_t unk00, unk08, unk10, unk18;
                SnapshotPage* pDisplayPage;
                uint64_t unk28, unk30;
            };

            class Entry;

            struct EntryPos
            {
                EntryPageBase* pPage;
                unsigned int Index;

                EntryPos(const Entry* pentry);

                const EntryData* GetDisplayData() const
                {
                    return pPage->pDisplayPage->pData[Index];
                }
            };

            class Entry
            {
            public:
                uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30;

                const EntryData* GetReadOnlyData() const
                {
                    const EntryPos& pos = EntryPos(this);
                    return pos.GetDisplayData();
                }

            protected:
                EntryData* getWritableData(unsigned int changeBits);
            };

            inline EntryPos::EntryPos(const Entry* pentry)
            {
                pPage = reinterpret_cast<EntryPageBase*>(
                    reinterpret_cast<uintptr_t>(pentry) & ~static_cast<uintptr_t>(0xFFF));
                const Entry* entries = reinterpret_cast<const Entry*>(pPage + 1);
                Index = static_cast<unsigned int>(pentry - entries);
            }
        }

        class TreeNode : public ContextImpl::Entry
        {
        public:
            const State* GetState(StateType type) const
            {
                return GetReadOnlyData()->States.GetState(type);
            }

            void SetRendererString(const char* str);
        };
    }
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern Scaleform::Render::StateData::Interface Scaleform_Render_UserDataState_InterfaceImpl;

inline void* Scaleform::Render::UserDataStateData::operator new(size_t size, const void* pthis)
{
    Scaleform::AllocInfo info;
    info.StatId = 2;
    return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pthis, size, &info);
}

// src: PC_PDB_2019 0x1421cf690
void Scaleform::Render::TreeNode::SetRendererString(const char* str)
{
    ContextImpl::EntryData* pwrite = getWritableData(0x400000);
    const State* pstate = GetState(State_UserData);
    UserDataStateData* pdata;
    if (pstate)
    {
        pdata = static_cast<UserDataStateData*>(pstate->pData);
        if (pdata)
        {
            reinterpret_cast<RefCountVImpl*>(pdata)->AddRef();
        }
    }
    else
    {
        pdata = new (this) UserDataStateData();
    }

    pdata->RendererString = str;
    pdata->Flags |= 1;
    pwrite->States.SetStateVoid(&Scaleform_Render_UserDataState_InterfaceImpl, pdata);
    reinterpret_cast<RefCountVImpl*>(pdata)->Release();
}
}   // namespace ns_Scaleform_Render_TreeNode_SetRendererString
