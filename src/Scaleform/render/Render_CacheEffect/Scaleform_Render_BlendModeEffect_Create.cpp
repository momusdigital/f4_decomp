// src: Scaleform GFx 4.3.28, Src/Render/Render_CacheEffect.cpp, BlendModeEffect::Create
// src: Scaleform GFx 4.3.28, Src/Render/Render_TreeCacheNode.h, TreeCacheNode::GetNodeData
// src: Scaleform GFx 4.3.28, Src/Render/Render_TreeNode.h, TreeNode::GetDisplayData, NodeData::Cx
// src: Scaleform GFx 4.3.28, Src/Render/Render_Context.h, EntryRef::GetDisplayData, SnapshotPage::GetCleanData
// src: PC_PDB_2019 0x14244e0f0
extern "C" void* memset(void* dst, int value, size_t count);

bool IsInValueSet2_7_13_14(unsigned);

namespace Scaleform {
typedef size_t              UPInt;
typedef unsigned char       UInt8;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;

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

class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};

struct AllocInfo
{
    unsigned    StatId;
    AllocInfo(unsigned statId, const char*, unsigned) : StatId(statId)
    { }
};

class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
    virtual void*   AllocAutoHeap(const void *thisPtr, UPInt size,
                                  const AllocInfo* info = 0) = 0;
    virtual void*   AllocAutoHeap(const void *thisPtr, UPInt size, UPInt align,
                                  const AllocInfo* info = 0) = 0;
};

class Memory
{
public:
    static MemoryHeap *pGlobalHeap;
    static void* __stdcall AllocAutoHeap(const void *p, UPInt size, const AllocInfo& info)              { return pGlobalHeap->AllocAutoHeap(p, size, &info); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
public:
       void* operator new(UPInt sz, Scaleform::MemAddressPtr adr) { void *p = Scaleform::Memory::AllocAutoHeap(adr, sz, Scaleform::AllocInfo(Stat,__FILE__,__LINE__)); return p; }              void operator delete(void *p, Scaleform::MemAddressPtr) ;
};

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
public:
    virtual ~RefCountNTSImpl();
    mutable unsigned RefCount;
    void AddRef() const { ++RefCount; }
    void Release() const;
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
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C* pObject;
public:
    Ptr() : pObject(0) {}
    Ptr(C* pobj)
    {
        if (pobj) pobj->AddRef();
        pObject = pobj;
    }
    Ptr(const Ptr<C>& src)
    {
        if (src.pObject) src.pObject->AddRef();
        pObject = src.pObject;
    }
    ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    void Clear()
    {
        if (pObject) pObject->Release();
        pObject = 0;
    }
    operator C*() const { return pObject; }
    C* operator->() const { return pObject; }
};
}

namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
public:
    inline Rect( )                                         { SetRect(0, 0, 0, 0); }
    inline void SetRect(T l, T t, T r, T b)                      { x1=l; y1=t; x2=r; y2=b; }
    inline void SetRect(T w, T h)                                { SetRect(0, 0, w, h); }
};
typedef Rect<float>  RectF;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
    float y1, x2, y2;
};

template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
 public:
    inline Matrix2x4();
     void     SetIdentity();
};
template<typename T>
inline Matrix2x4<T>::Matrix2x4()
{
    SetIdentity();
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
        Matrix3x4()                              { SetIdentity(); }
         void SetIdentity();
        void Clear()                        {  memset(M, 0, sizeof(M)); }
    };
    template<typename T>
    inline void Matrix3x4<T>::SetIdentity()
    {
        Clear();
        M[0][0] = 1;
        M[1][1] = 1;
        M[2][2] = 1;
    }
    typedef Matrix3x4<float> Matrix3F;

template <typename T>
class Matrix4x4Data
{
public:
    static const unsigned Rows = 4;
    T   M[Rows][4];
};
template <typename T>
class Matrix4x4 : public Matrix4x4Data<T>
{
public:
    Matrix4x4()                              { SetIdentity(); }
     void SetIdentity();
    void Clear()                        {  memset(M, 0, sizeof(M)); }
};
template<typename T>
inline void Matrix4x4<T>::SetIdentity()
{
    Clear();
    M[0][0] = 1;
    M[1][1] = 1;
    M[2][2] = 1;
    M[3][3] = 1;
}
typedef Matrix4x4<float>    Matrix4F;

class Cxform
{
public:
    __declspec(align(16)) float M[2][4];
    Cxform();
};

namespace MatrixPoolImpl {
    class HMatrix;
    class MatrixPool;
}
    using MatrixPoolImpl::HMatrix;
    using MatrixPoolImpl::MatrixPool;
}}

namespace Scaleform { namespace Render { namespace MatrixPoolImpl {
class  DataHeader;
class HMatrixConstants
{
public:
    enum ElementIndex
    {
        Element_Cxform      = 0,
        Element_T0          = 1,
        Element_T1          = 2,
        Element_UserData    = 3,
        Element_Matrix      = 4,
        Element_Last_Index  = Element_Matrix
    };
    enum FormatBits
    {
        Has_Cxform          = 1 << Element_Cxform,
        Has_T0              = 1 << Element_T0,
        Has_T1              = 1 << Element_T1,
        Has_UserData        = 1 << Element_UserData,
        Has_3D              = 1 << Element_Matrix,
        Has_2D              = 0,
        Has_T0_T1           = Has_T0 | Has_T1,
        Has_Cxform_T0       = Has_Cxform | Has_T0,
        Has_Cxform_T0_T1    = Has_Cxform | Has_T0 | Has_T1,
        Has_Cxform_3D       = Has_Cxform | Has_3D,
        Has_Cxform_T0_3D    = Has_Cxform | Has_T0 | Has_T1 | Has_3D,
        Has_Cxform_T0_T1_3D = Has_Cxform | Has_T0 | Has_T1 | Has_3D,
    };
    enum {
        Has_TableSize = 1 << Element_Last_Index,
        Has_TableMask = Has_TableSize - 1
    };
    struct ElementsInfo
    {
    };
};
struct EntryHandle
{
    union {
        DataHeader*  pHeader;
        EntryHandle* pNext;
    };
    inline void      AddRef();
    inline void      Release();
};
class DataHeader : public HMatrixConstants
{
public:
    EntryHandle* pHandle;
    unsigned     RefCount;
    void   AddRef() { RefCount++; }
    void   Release();
};
inline void      EntryHandle::AddRef()              { pHeader->AddRef(); }
inline void      EntryHandle::Release()             { pHeader->Release(); }
class HMatrix : public HMatrixConstants
{
    EntryHandle *pHandle;
    static EntryHandle NullHandle;
public:
    HMatrix(const HMatrix& other) : pHandle(other.pHandle)
    {
        if (pHandle != &NullHandle)
            pHandle->AddRef();
    }
    ~HMatrix()
    {
        if (pHandle != &NullHandle)
            pHandle->Release();
    }
    void            SetCxform(const Cxform& m);
};
class MatrixPool : public RefCountBase<MatrixPool, StatRender_MatrixPool_Mem>,
                   public HMatrixConstants
{
public:
    HMatrix  CreateMatrix(const Matrix2F& m, unsigned formatBits = Has_2D);
};
}}}

namespace Scaleform { namespace Render {
class TreeCacheNode;
class StateData
{
protected:
    union {
        void*   pInterface;
        UPInt   ArraySize;
    };
    union {
        void*   pData;
        UPInt   DataValue;
    };
};
class StateBag : private StateData
{
};
class State : public StateData
{
};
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
class BlendState : public State
{
public:
    BlendMode GetBlendMode() const    { return (BlendMode)DataValue; }
    static bool IsTargetAllocationNeededForBlendMode(BlendMode mode)
    {
        return IsInValueSet2_7_13_14(mode);
    }
};
}}

namespace Scaleform { namespace Render { namespace ContextImpl {
class EntryData
{
public:
    enum EntryType
    {
        ET_Base,
        ET_Root,
        ET_Container,
        ET_Shape,
        ET_Mesh,
        ET_Text
    };
    virtual ~EntryData() ;
protected:
    UInt16      Type;
public:
    UInt16      Flags;
};
class Entry;
struct EntryPage;
struct SnapshotPage;
class Snapshot;
class Entry
{
protected:
    union {
        Entry*      pPrev;
        void*       pChange;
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
public:
    inline const EntryData* GetDisplayDataBase() const;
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

class EntryRef
{
    EntryPage* pPage;
    unsigned   Index;
public:
    inline EntryRef(const Entry* pentry)
    {
        pPage = (EntryPage*)( ((UPInt)pentry) & ~(UPInt)(EntryPageAllocAlign-1) );
        Index = unsigned(pentry - &pPage->Entries[0]);
    }
    inline EntryData*       GetDisplayData() const
    {
        return pPage->pDisplaySnapshotPage->GetCleanData(Index);
    }
};

inline const EntryData* Entry::GetDisplayDataBase() const
{
    return EntryRef(this).GetDisplayData();
}
}}}

namespace Scaleform { namespace Render {
class TreeNode : public ContextImpl::Entry
{
public:
    class NodeData : public ContextImpl::EntryData
    {
        Matrix3F    M34;
    public:
        StateBag    States;
        Cxform      Cx;
    };
    inline const NodeData* GetDisplayData() const   { return (const NodeData*)ContextImpl::Entry::GetDisplayDataBase(); }
};
}}

namespace Scaleform { namespace Render {
enum SortKeyType
{
    SortKey_None,
    SortKey_PrimitiveFill,
    SortKey_MeshProvider,
    SortKey_Text,
    SortKey_MaskStart,
    SortKey_MaskEnd,
    SortKey_BlendModeStart,
    SortKey_BlendModeEnd,
    SortKey_FilterStart,
    SortKey_FilterEnd,
    SortKey_ViewMatrix3DStart,
    SortKey_ViewMatrix3DEnd,
    SortKey_ProjectionMatrix3DStart,
    SortKey_ProjectionMatrix3DEnd,
    SortKey_UserDataStart,
    SortKey_UserDataEnd,
};
typedef void* SortKeyData;
struct SortKeyInterface
{
    SortKeyType Type;
    unsigned    Flags;

    virtual ~SortKeyInterface() {}
    virtual void AddRef(SortKeyData) {}
    virtual void Release(SortKeyData) {}
};
class SortKey
{
protected:
    SortKeyInterface* pImpl;
    SortKeyData       Data;

    void addRef() const  { pImpl->AddRef(Data); }
    void release() const { pImpl->Release(Data); }
public:
    SortKey(const SortKey& src) : pImpl(src.pImpl), Data(src.Data) { addRef(); }
    ~SortKey() { release(); }
    SortKey(SortKeyType blendKeyType, BlendMode mode);
};
class BundleEntry;
class Bundle : public RefCountNTSImpl
{
public:
    void RemoveEntry(BundleEntry* entry);
};
class BundleEntry
{
    friend class Bundle;
private:
    BundleEntry*  pNextPattern;
public:
    BundleEntry*  pChain;
    UInt16        ChainHeight;
    UInt16        IndexHint;
    SortKey       Key;
    Ptr<Bundle>   pBundle;
    bool          Removed;
    TreeCacheNode* pSourceNode;
    inline BundleEntry(TreeCacheNode* node, const SortKey& key);
};

inline BundleEntry::BundleEntry(TreeCacheNode* node, const SortKey& key)
    : pNextPattern(0), pChain(0), ChainHeight(0), IndexHint(0),
      Key(key), pSourceNode(node)
{
    Removed = false;
}
class CacheEffect : public NewOverrideBase<StatRender_TreeCache_Mem>
{
protected:
    CacheEffect* pNext;
    UInt32       Length;
public:
    CacheEffect(CacheEffect* next)
       :  pNext(next), Length(0)
    { }
    virtual ~CacheEffect() ;
};
class BlendModeEffect : public CacheEffect
{
public:
    BlendModeEffect(TreeCacheNode* node, const HMatrix& m, const BlendState& state, CacheEffect* next);
    BundleEntry             StartEntry, EndEntry;
    HMatrix                 BoundsMatrix;
    static CacheEffect* Create(TreeCacheNode*, const State*, CacheEffect* next);
};
class CacheEffectChain
{
    CacheEffect* pEffect;
};
}}

namespace Scaleform { namespace Render {
class TreeCacheNode : public ListNode<TreeCacheNode>
{
public:
    virtual ~TreeCacheNode() ;
    TreeCacheNode*          pRoot;
    TreeNode*               pNode;
    void*                   pRenderer2D;
    TreeCacheNode*          pParent;
    CacheEffectChain        Effects;
private:
    TreeCacheNode*          pMask;
public:
    UInt16                  Depth;
private:
    UInt16                  Flags;
public:
    enum CacheableBoundResult
    {
        CacheableBoundResult_CompletelyClipped,
        CacheableBoundResult_PartiallyClipped,
        CacheableBoundResult_FullyVisible
    };
    typedef TreeNode::NodeData NodeData;
    inline TreeNode*       GetNode() const     { return pNode; }
    inline const NodeData* GetNodeData() const { return GetNode()->GetDisplayData(); }
    MatrixPool&           GetMatrixPool() const;
    CacheableBoundResult calcCacheableBounds(RectF* returnBounds, Matrix2F* boundAreaMatrix,
                                       const Matrix3F& viewMatrix, const Matrix4F& viewProjMatrix,
                                       RectF* cullRect = 0);
    void            CalcViewMatrix(Matrix3F* pviewMatrix, Matrix4F *pviewProj) const;
};
}}

namespace Scaleform { namespace Render {
// @f4-second-body 0x14244e7f0
BlendModeEffect::BlendModeEffect(TreeCacheNode* node, const HMatrix& m, const BlendState& state, CacheEffect* next)
:   CacheEffect(next),
    StartEntry(node, SortKey(SortKey_BlendModeStart, state.GetBlendMode())),
    EndEntry(node, SortKey(SortKey_BlendModeEnd, BlendState::IsTargetAllocationNeededForBlendMode(state.GetBlendMode()) ? Blend_Invalid : Blend_Count)),
    BoundsMatrix(m)
{
}

CacheEffect* BlendModeEffect::Create(TreeCacheNode* node, const State* stateArg, CacheEffect* next)
{
    Matrix3F    viewMatrix;
    Matrix4F    viewProjMatrix;
    Matrix2F    areaMatrix;
    RectF       blendBounds;
    node->CalcViewMatrix(&viewMatrix, &viewProjMatrix);
    if (!node->calcCacheableBounds(&blendBounds, &areaMatrix, viewMatrix, viewProjMatrix ))
    {
        blendBounds.SetRect(0,0);
        areaMatrix.SetIdentity();
    }
    HMatrix     m = node->GetMatrixPool().CreateMatrix(areaMatrix);
    const TreeNode::NodeData* nodeData = node->GetNodeData();
    m.SetCxform(nodeData->Cx);
    return new((Scaleform::MemAddressPtr)(node)) BlendModeEffect(node, m, *(BlendState*)stateArg, next);
}
}}
