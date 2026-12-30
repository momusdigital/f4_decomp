// src: Scaleform GFx 4.3.28, Src/Render/Render_TreeShape.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421e20f0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
}
namespace Scaleform {
template<class T>
class AtomicValueBase
{
};
template<class T>
class AtomicPtr : public AtomicValueBase<T*>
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
class MemoryHeap;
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
class SysAllocBase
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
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
public:
    typedef typename ArrayData::ValueType       ValueType;
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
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
template<class C, int Stat>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline Ptr() : pObject(0)
    { }
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    inline operator C* () const            { return pObject; }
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
}}
namespace Scaleform { namespace Render {
class TreeCacheNode;
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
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
    static TreeCacheNode*    badRenderData() { return (TreeCacheNode*)0xbad; }
public:
    inline const EntryData* GetDisplayDataBase() const;
    inline TreeCacheNode* GetRenderDataClean() const
    { return (pRenderer != badRenderData()) ? pRenderer : 0; }
};
class EntryData
{
public:
    virtual ~EntryData();
public:
    UInt16      Flags;
};
class RenderNotify
{
};
class EntryRef
{
    EntryPage* pPage;
    unsigned   Index;
public:
    inline EntryRef(const Entry* pentry);
    inline EntryData*       GetDisplayData() const;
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
    EntryData*      GetCleanData(unsigned index)        { return (EntryData*)(((UPInt)pData[index]) & ~(UPInt)1); }
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
    typedef ContextImpl::EntryData      EntryData;
};
const EntryData* Entry::GetDisplayDataBase() const
{
    return EntryRef(this).GetDisplayData();
}
EntryRef::EntryRef(const Entry* pentry)
{
    pPage = (EntryPage*)( ((UPInt)pentry) & ~(UPInt)(EntryPageAllocAlign-1) );
    Index = unsigned(pentry - &pPage->Entries[0]);
}
EntryData* EntryRef::GetDisplayData() const
{
    return pPage->pDisplaySnapshotPage->GetCleanData(Index);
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
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
public:
    inline Rect(const Rect<T> &rc)                         { SetRect(rc); }
    inline void SetRect(T l, T t, T r, T b)                      { x1=l; y1=t; x2=r; y2=b; }
    inline void SetRect(const Rect<T> &rc)                       { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
    inline const Rect<T>& operator =  (const Rect<T> &r)   { SetRect(r); return *this; }
};
template <class T>
class RectRef : public Rect<T>, public RefCountBase<Rect<T>, Stat_Default_Mem>
{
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
    inline Matrix2x4();
    inline void        SetMatrix(const Matrix2x4 &m);
     void     SetIdentity();
     Matrix2x4&  Append        (const Matrix2x4& m);
    inline const Matrix2x4&            operator =  (const Matrix2x4 &m)
	{
		SetMatrix(m);
		return *this;
	}
};
template<typename T>
inline Matrix2x4<T>::Matrix2x4()
{
    SetIdentity();
}
template<typename T>
inline void    Matrix2x4<T>::SetMatrix(const Matrix2x4<T> &m)
{
    M[0][0] = m.M[0][0];
    M[0][1] = m.M[0][1];
    M[0][2] = m.M[0][2];
    M[0][3] = m.M[0][3];
    M[1][0] = m.M[1][0];
    M[1][1] = m.M[1][1];
    M[1][2] = m.M[1][2];
    M[1][3] = m.M[1][3];
}
template<typename T>
void    Matrix2x4<T>::SetIdentity()
{
    M[0][0] = 1.0f;
    M[0][1] = 0.0f;
    M[0][2] = 0.0f;
    M[0][3] = 0.0f;
    M[1][0] = 0.0f;
    M[1][1] = 1.0f;
    M[1][2] = 0.0f;
    M[1][3] = 0.0f;
}
typedef Matrix2x4<float> Matrix2F;
template<>
class Matrix2x4Data<float>
{
public:
    static const unsigned Rows = 2;
    __declspec(align(16)) float M[Rows][4];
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
class Image;
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
class Image : public ImageBase
{
};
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
protected:
    struct ArrayData
    {
    };
    union {
        Interface* pInterface;
        UPInt      ArraySize;
    };
    union {
        void*      pData;
        UPInt      DataValue;
        ArrayData* pArray;
    };
};
class State : public StateData
{
public:
    void*      GetData() const      { return pData; }
};
class StateBag : private StateData
{
public:
    const State* GetState(StateType type) const;
    template<class S>
    const S*     GetState() const
    {
        return static_cast<const S*>(GetState(S::GetType_Static()));
    }
};
}}
namespace Scaleform { namespace Render {
enum StrokeStyleFlags
{
    StrokeFlag_StrokeHinting  = 0x0001,
    StrokeScaling_Normal      = 0x0000,
    StrokeScaling_Horizontal  = 0x0002,
    StrokeScaling_Vertical    = 0x0004,
    StrokeScaling_None        = 0x0006,
    StrokeScaling_Mask        = 0x0006,
    StrokeFlag_ComplexFill    = 0x0008,
    StrokeJoin_Round          = 0x0000,
    StrokeJoin_Bevel          = 0x0010,
    StrokeJoin_Miter          = 0x0020,
    StrokeJoin_Mask           = 0x0030,
    StrokeCap_Round           = 0x0000,
    StrokeCap_None            = 0x0040,
    StrokeCap_Square          = 0x0080,
    StrokeCap_Mask            = 0x00C0,
    StrokeEndCap_Round        = 0x0000,
    StrokeEndCap_None         = 0x0100,
    StrokeEndCap_Square       = 0x0200,
    StrokeEndCap_Mask         = 0x0300
};
struct ComplexFill : public RefCountBase<ComplexFill, StatRender_TreeCache_Mem>
{
};
struct DashArray : public RefCountBase<DashArray, StatRender_TreeCache_Mem>
{
};
struct StrokeStyleType
{
    float               Width;
    float               Units;
    unsigned            Flags;
    float               Miter;
    UInt32              Color;
    Ptr<ComplexFill>    pFill;
    Ptr<DashArray>      pDashes;
};
class ShapeDataInterface : public RefCountBase<ShapeDataInterface, StatRender_TreeCache_Mem>
{
};
}}
namespace Scaleform { namespace Render {
struct Scale9GridRect : public RefCountBase<Scale9GridRect, StatRender_TreeCache_Mem>
{
    RectF Scale9;
};
}}
namespace Scaleform { namespace Render {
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
class TreeNode;
class OrigScale9ParentState : public State
{
public:
    static StateType GetType_Static() { return State_OrigScale9Parent; }
    TreeNode *GetNode() const    { return (TreeNode*)pData; }
};
class OrigNodeBoundsState : public State
{
public:
    static StateType GetType_Static() { return State_OrigNodeBounds; }
    const RectFRef* GetBounds() const
    { return (const RectFRef*)GetData(); }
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
        template<class S>
        const S* GetState() const   { return States.GetState<S>(); }
        const Matrix2F &M2D() const { return *(Matrix2F *)(void*)&M34; }
    };
      inline const NodeData* GetDisplayData() const { return (const NodeData*)Entry::GetDisplayDataBase(); }
};
}}
namespace Scaleform { namespace Render {
namespace MatrixPoolImpl {
    class MatrixPool;
}
}}
namespace Scaleform { namespace Render {
class Renderer2DImpl;
struct MeshStagingNode : public ListNode<MeshStagingNode>
{
};
struct Scale9GridData : public RefCountBase<Scale9GridData, Stat_Default_Mem>
{
    RectF           S9Rect;
    RectF           Bounds;
    Matrix2F        ShapeMtx;
    Matrix2F        Scale9Mtx;
    Matrix2F        ViewMtx;
    void MakeMeshKey(float* keyData) const;
};
class MeshProvider
{
public:
    virtual ~MeshProvider() ;
};
class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, Stat_Default_Mem>,
    public MeshProvider
{
};
class MeshBase : public RefCountBase<MeshBase, StatRender_MeshCacheMgmt_Mem>, public MeshStagingNode
{
};
}}
namespace Scaleform { namespace Render {
class MeshKeySet;
class MeshKey : public ListNode<MeshKey>
{
public:
    enum KeyFlags
    {
        KF_Fill          = 0x0001,
        KF_Stroke        = 0x0002,
        KF_StrokeHinted  = 0x0003,
        KF_KeyTypeMask   = 0x0007,
        KF_Scale9Grid    = 0x0010,
        KF_NormalStroke  = 0x0020,
        KF_EdgeAA        = 0x0040,
        KF_Mask          = 0x0080,
        KF_GradientMorph = 0x0100,
        KF_Degenerate    = 0x8000
    };
    static unsigned GetKeySize(unsigned flags);
    static bool     CalcMatrixKey(const Matrix2F& m, float* key, Matrix2F* m2);
};
class MeshKeySetHandle
{
    friend class MeshKeyManager;
    AtomicPtr<MeshKeyManager> pManager;
    MeshKeySet* pKeySet;
};
class MeshProvider_KeySupport : public MeshProvider_RCImpl
{
    MeshKeySetHandle hKeySet;
};
}}
namespace Scaleform { namespace Render {
struct MorphShapeData : public RefCountBase<MorphShapeData, StatRender_TreeCache_Mem>
{
};
class ShapeMeshProvider : public MeshProvider_KeySupport
{
public:
    enum I9gType
    {
        I9gNone,
        I9gNormalSlice,
        I9gMergedSlice
    };
    struct DrawLayerType
    {
        unsigned StartPos;
        unsigned StartFill;
        unsigned FillCount;
        unsigned StrokeStyle;
        I9gType  Image9GridType;
    };
    void     GetStrokeStyle(unsigned idx, StrokeStyleType* , float morphRatiop) const;
    unsigned GetLayerStroke(unsigned drawLayer) const { return DrawLayers[drawLayer].StrokeStyle; }
    bool     HasGradientMorph() const { return GradientMorph; }
private:
    ArrayLH_POD<DrawLayerType>  DrawLayers;
    ArrayLH_POD<unsigned>       FillToStyleTable;
    Ptr<ShapeDataInterface>     pShapeData;
    Ptr<MorphShapeData>         pMorphData;
    RectF                       IdentityBounds;
    bool                        GradientMorph;
};
}}
namespace Scaleform { namespace Render {
class TreeShape : public TreeNode
{
public:
    class NodeData : public ContextData_ImplMixin<NodeData, TreeNode::NodeData>
    {
    public:
        Ptr<ShapeMeshProvider> pMeshProvider;
    };
};
}}
namespace Scaleform { namespace Render {
class TreeCacheRoot;
class BundleEntry;
}}
namespace Scaleform { namespace Render {
class CacheEffectChain
{
};
}}
namespace Scaleform { namespace Render {
typedef Matrix2F Matrix;
class HALNotify : public ListNode<HALNotify>
{
};
}}
namespace Scaleform { namespace Render {
class TreeCacheNode : public ListNode<TreeCacheNode>,
                      public NewOverrideBase<StatRender_TreeCache_Mem>
{
public:
    TreeCacheRoot*          pRoot;
    TreeNode*               pNode;
    Renderer2DImpl*         pRenderer2D;
    TreeCacheNode*          pParent;
    CacheEffectChain        Effects;
private:
    TreeCacheNode*          pMask;
public:
    UInt16                  Depth;
private:
    UInt16                  Flags;
public:
    virtual ~TreeCacheNode();
    unsigned    GetFlags() const { return Flags; }
    typedef TreeNode::NodeData NodeData;
    inline TreeNode*       GetNode() const     { return pNode; }
    inline const NodeData* GetNodeData() const { return GetNode()->GetDisplayData(); }
    TreeCacheNode*      GetParent() const            { return pParent; }
};
class TreeCacheContainer : public TreeCacheNode
{
};
class TreeCacheMeshBase : public TreeCacheNode
{
};
}}
namespace Scaleform { namespace Render {
class TreeCacheShapeLayer : public TreeCacheMeshBase
{
public:
    bool    HasParentShapeCache() const { return pNode == 0; }
    const TreeShape::NodeData* GetShapeNodeData() const
    {
        TreeNode* node = HasParentShapeCache() ? GetParent()->pNode : pNode;
        return (const TreeShape::NodeData*)node->GetDisplayData();
    }
    ShapeMeshProvider* GetMeshProvider() const
    {
        return GetShapeNodeData()->pMeshProvider;
    }
private:
    unsigned   calcMeshKey(const ShapeMeshProvider* pmeshProvider,
                           const Matrix& m, unsigned drawLayer, float* keyData,
                           Scale9GridData* s9g, float morphRatio) const;
};
unsigned TreeCacheShapeLayer::calcMeshKey(const ShapeMeshProvider* pmeshProvider,
                                          const Matrix& m, unsigned drawLayer, float* keyData,
                                          Scale9GridData* s9g, float morphRatio) const
{
    unsigned flags = MeshKey::KF_Fill;
    if (GetFlags() & NF_PartOfScale9)
    {
        const TreeCacheNode* thisNode = this;
        if (HasParentShapeCache())
            thisNode = GetParent();
        Matrix2F shapeMtx;
        while(thisNode)
        {
            const NodeData* nd = thisNode->GetNodeData();
            const OrigScale9ParentState* orig = nd->GetState<OrigScale9ParentState>();
            const TreeNode* nd2 = orig ? orig->GetNode() : 0;
            const TreeCacheNode* ndc = nd2 ? nd2->GetRenderDataClean() : 0;
            const Scale9State* s9 = nd->GetState<Scale9State>();
            if (s9)
            {
                s9g->S9Rect    = s9->GetRect();
                s9g->Bounds    = nd->AproxLocalBounds;
                s9g->ShapeMtx  = shapeMtx;
                s9g->Scale9Mtx = nd->M2D();
                s9g->ViewMtx   = m;
                const OrigNodeBoundsState* boundsState = nd->GetState<OrigNodeBoundsState>();
                if (boundsState)
                    s9g->Bounds = *boundsState->GetBounds();
                else
                    s9g->Bounds = nd->AproxLocalBounds;
                flags |= MeshKey::KF_Scale9Grid;
                break;
            }
            shapeMtx.Append(nd->M2D());
            thisNode = ndc ? ndc : thisNode->GetParent();
        }
    }
    bool validKey = true;
    if (flags & MeshKey::KF_Scale9Grid)
    {
        s9g->MakeMeshKey(keyData);
    }
    else
    {
        validKey = MeshKey::CalcMatrixKey(m, keyData, 0);
        unsigned strokeStyle = pmeshProvider->GetLayerStroke(drawLayer);
        if (strokeStyle)
        {
            flags = MeshKey::KF_Stroke;
            StrokeStyleType ss;
            pmeshProvider->GetStrokeStyle(strokeStyle, &ss, 0);
            if (ss.Flags & StrokeFlag_StrokeHinting)
                flags = MeshKey::KF_StrokeHinted;
            if ((ss.Flags & StrokeScaling_Mask) == StrokeScaling_Normal)
                flags |= MeshKey::KF_NormalStroke;
        }
    }
    if (!validKey)
        flags |= MeshKey::KF_Degenerate;
    if (GetMeshProvider()->HasGradientMorph())
        flags |= MeshKey::KF_GradientMorph;
    keyData[MeshKey::GetKeySize(flags) - 1] = morphRatio;
    return flags;
}
}}
