// src: Scaleform GFx 4.3.28, Src/Render/Render_TreeCacheNode.cpp:1386, TreeCacheContainer::BuildChildPattern
#include <stddef.h>
#include <emmintrin.h>

extern unsigned int BuildPatternCount; // src: Render/Render_TreeCacheNode.cpp:29 (BuildPatternCount)

namespace Scaleform {

typedef unsigned char       UInt8;
typedef unsigned char       UByte;
typedef unsigned short      UInt16;
typedef unsigned int        UInt32;
typedef unsigned __int64    UPInt;

enum StatBasicValues
{
    StatGroup_Default = 0,
    StatGroup_Core    = 16,
    Stat_Mem          = StatGroup_Default + 1,
    Stat_Default_Mem  = Stat_Mem + 1,
};

enum GStatRenderer
{
    StatRender_Default = 1 << 6,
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

// src: Kernel/SF_List.h:35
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

// src: Kernel/SF_List.h:126
template<class T, class B = T> class List
{
public:
    typedef T ValueType;

    ValueType* GetFirst()       { return Root.pNext; }
    bool IsNull (const ValueType* p) const { return p == (const T*)(const B*)&Root; }

private:
    ListNode<B> Root;
};

template<int Stat>
class NewOverrideBase
{
};

// src: Kernel/SF_MemoryHeap.h:301 (virtual order; Free is slot 12)
class MemoryHeap
{
public:
    virtual void* v00();
    virtual void* v01();
    virtual void* v02();
    virtual void* v03();
    virtual void* v04();
    virtual void* v05();
    virtual void* v06();
    virtual void* v07();
    virtual void* v08();
    virtual void* v09();
    virtual void* Alloc(UPInt size, const void* info = 0);
    virtual void* v11();
    virtual void  Free(void* ptr);
};

} // Scaleform

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap; // src: Scaleform::Memory::pGlobalHeap, Kernel/SF_Memory.h:107

namespace Scaleform {

// src: Kernel/SF_Memory.h:151 (Memory::Free -> pGlobalHeap->Free)
class Memory
{
public:
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

class RefCountImplCore
{
protected:
    volatile int RefCount; // src: Kernel/SF_RefCount.h:70
public:
    RefCountImplCore() : RefCount(1) { }
    virtual ~RefCountImplCore();
    int GetRefCount() const { return RefCount; }
};

class RefCountImpl : public RefCountImplCore
{
public:
    void AddRef();
    void Release();
};

template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};

template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};

// src: Kernel/SF_RefCount.h:364 (Ptr)
template<class C>
class Ptr
{
protected:
    C* pObject;
public:
    Ptr() : pObject(0) { }
    ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    C* GetPtr() const { return pObject; }
};

} // Scaleform

namespace Scaleform { namespace Render {

class TreeCacheNode;
class TreeCacheRoot;

// src: Render/Render_Constants.h:33
enum EdgeAAMode
{
    EdgeAA_Inherit = 0x0000,
    EdgeAA_On      = 0x0004,
    EdgeAA_Off     = 0x0008,
    EdgeAA_Disable = 0x000C
};

// src: Render/Render_Constants.h:49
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

// src: Render/Render_TreeCacheNode.h:70
enum TransformFlags
{
    TF_None             = 0,
    TF_Matrix           = 0x00000001,
    TF_Cxform           = 0x00000002,
    TF_NeedCull         = 0x00000010,
    TF_CullCxform       = 0x00000020,
    TF_Has2D            = 0x00000040,
    TF_Has3D            = 0x00000080,
    TF_ParentCacheable  = 0x00000100,
    TF_ForceRecache     = 0x00000200,
    TF_ParentLayerBlend = 0x00000400,
    TF_Matrix_Cxform   = TF_Matrix | TF_Cxform,
    TF_Matrix_NeedCull = TF_Matrix | TF_NeedCull,
    TF_Cxform_NeedCull = TF_Cxform | TF_NeedCull,
    TF_Matrix_Cxform_NeedCull = TF_Matrix_Cxform | TF_NeedCull,
    TF_NeedCull_CullCxform = TF_NeedCull | TF_CullCxform,
    TF_Matrix_Cxform_CullCxform   = TF_Matrix | TF_Cxform | TF_CullCxform,
    TF_Matrix_NeedCull_CullCxform = TF_Matrix | TF_NeedCull | TF_CullCxform,
    TF_Cxform_NeedCull_CullCxform = TF_Cxform | TF_NeedCull | TF_CullCxform,
    TF_Matrix_Cxform_NeedCull_CullCxform = TF_Matrix_Cxform | TF_NeedCull | TF_CullCxform
};

struct TransformArgs;

}} // Scaleform::Render

namespace Scaleform { namespace Render { namespace ContextImpl {

// src: Render/Render_Context.h:610 (Entry and its page/snapshot plumbing)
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
public:
    inline const EntryData* GetDisplayDataBase() const;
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

}}} // Scaleform::Render::ContextImpl

namespace Scaleform { namespace Render {

namespace Context {
    typedef ContextImpl::Entry      Entry;
    typedef ContextImpl::EntryData  EntryData;
}

// src: Render/Render_Types2D.h:336
template <class T>
class RectData
{
public:
    T x1, y1, x2, y2;
};

template <class T>
class Rect : public RectData<T>
{
public:
    using RectData<T>::x1;
    using RectData<T>::y1;
    using RectData<T>::x2;
    using RectData<T>::y2;

    inline Rect( )                                         { SetRect(0, 0, 0, 0); }
    inline Rect(const Rect<T> &rc)                         { SetRect(rc); }
    inline Rect(T left, T top, T right, T bottom)          { SetRect(left, top, right, bottom); }

    inline void SetRect(T l, T t, T r, T b)                      { x1=l; y1=t; x2=r; y2=b; }
    inline void SetRect(const Rect<T> &rc)                       { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }

    inline bool IsEmpty() const    { return (x1 >= x2) || (y1 >= y2); }

    inline void UnionRect(Rect<T> *pdest, const Rect<T> &r) const;

    inline const Rect<T>& operator =  (const Rect<T> &r)   { SetRect(r); return *this; }
    inline bool operator == (const Rect<T> &r) const       { return ((x1==r.x1)&&(x2==r.x2)&&(y1==r.y1)&&(y2==r.y2) ); }
    inline bool operator != (const Rect<T> &r) const       { return ((x1!=r.x1)||(x2!=r.x2)||(y1!=r.y1)||(y2!=r.y2) ); }
};

typedef Rect<float>  RectF;

// src: Render/Render_Types2D.h:759
template <class T>
inline void Rect<T>::UnionRect(Rect<T> *pdest, const Rect<T> &r) const
{
    pdest->x1 = (x1>r.x1) ? r.x1 : x1;
    pdest->x2 = (x2>r.x2) ? x2   : r.x2;
    pdest->y1 = (y1>r.y1) ? r.y1 : y1;
    pdest->y2 = (y2>r.y2) ? y2   : r.y2;
}

// src: Render/Render_Types2D.h:830
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
    float y1, x2, y2;
};

// src: Kernel/SF_String.h:60
class String
{
protected:
    struct DataDesc
    {
        UPInt         Size;
        volatile int  RefCount;
        char          Data[1];
    };
    union
    {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
public:
    String();
};

// src: Kernel/SF_String.h:426
class StringLH : public String
{
public:
    StringLH();
};

// src: Render/Render_StateBag.h:35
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

class State;
class StateBag;

// src: Render/Render_StateBag.h:57
class StateData
{
    friend class State;
    friend class StateBag;

public:
    class Interface
    {
        StateType   Type;
    public:
        Interface(StateType type);
        virtual ~Interface();
        inline StateType GetType() const { return Type; }
        enum RefBehaviour
        {
            Ref_All,
            Ref_NoTreeNode,
            Ref_ReleaseTreeNodeOnly
        };
        virtual void     AddRef(void*, RefBehaviour) = 0;
        virtual void     Release(void*, RefBehaviour) = 0;
    };

protected:
    union {
        Interface* pInterface;
        UPInt      ArraySize;
    };
    union {
        void*      pData;
        UPInt      DataValue;
    };

    Interface* getInterface() const        { return (Interface*) (ArraySize & ~(UPInt)1); }
public:
    void*      GetData() const      { return pData; }
};

// src: Render/Render_StateBag.h:187
class State : public StateData
{
public:
    Interface* GetInterface() const { return getInterface(); }
};

// src: Render/Render_StateBag.h:229
class StateBag : private StateData
{
public:
    StateBag() : StateData() { }

    const State* GetState(StateType type) const;

    template<class S>
    const S*     GetState() const
    {
        return static_cast<const S*>(GetState(S::GetType_Static()));
    }
};

// src: Render/Render_States.h:159
class UserDataState : public State
{
public:
    struct Data : RefCountBase<Data, Stat_Default_Mem>
    {
        enum DataFlags
        {
            Data_String     = 0x01,
            Data_Float      = 0x02,
            Data_Batching   = 0x04
        };
        StringLH RendererString;
        float    RendererFloat;
        bool     BatchingDisabled;
        unsigned Flags;
    };
    static StateType GetType_Static() { return State_UserData; }

    Data *GetUserData() const    { return (Data*)(RefCountBase<Data, Stat_Default_Mem>*)GetData(); }
};

// src: Render/Render_Matrix2x4.h:85
template <typename T>
class Matrix2x4Data
{
};

template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
public:
    void              SetInverse(const Matrix2x4& m);
    Matrix2x4&        Append(const Matrix2x4& m);
    void              EncloseTransform(Rect<T> *pr, const Rect<T>& r) const;
    Rect<T>           EncloseTransform(const Rect<T>& r) const;
};

typedef Matrix2x4<float> Matrix2F;
// src: Render/Render_HAL.h:43
typedef Matrix2F Matrix;

// src: Render/Render_Viewport.h:40 (fields the mask-bounds helper reads)
class Viewport
{
public:
    int      BufferWidth, BufferHeight;
    int      Left, Top;
    int      Width, Height;
    int      ScissorLeft,  ScissorTop;
    int      ScissorWidth, ScissorHeight;
    unsigned Flags;
    enum
    {
        View_IsRenderTexture    = 1,
        View_AlphaComposite     = 2,
        View_UseScissorRect     = 4,
        View_NoSetState         = 8,
        View_Orientation_Normal = 0x00,
        View_Orientation_R90    = 0x10,
        View_Orientation_180    = 0x20,
        View_Orientation_L90    = 0x30,
        View_Orientation_Mask   = 0x30,
        View_Stereo_SplitV      = 0x40,
        View_Stereo_SplitH      = 0x80,
        View_Stereo_AnySplit    = 0xc0,
        View_RenderTextureAlpha = View_IsRenderTexture|View_AlphaComposite,
        View_HalfPixelOffset    = 0x100,
        View_NoClear            = 0x200
    };
    template< typename T >
    static RectF ScaleToViewport( T left, T top, T width, T height, RectF & bounds )
    {
        RectF viewportBounds;
        viewportBounds.x1 = scaleX((int)left, (int)width,  bounds.x1);
        viewportBounds.y1 = scaleY((int)top,  (int)height, bounds.y2);
        viewportBounds.x2 = scaleX((int)left, (int)width,  bounds.x2);
        viewportBounds.y2 = scaleY((int)top,  (int)height, bounds.y1);
        return viewportBounds;
    }
    static float scaleX(int left, int width, float x)
    {
        (left);
        return width * (x+1) / 2.f;
    }
    static float scaleY(int top, int height, float y)
    {
        (top);
        return height * (-y+1) / 2.f;
    }
};

// src: Render/Render_Matrix4x4.h:494 (the dead local in calcChildMaskBounds)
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
    void Clear()
    {
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++)
                M[i][j] = 0;
    }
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

// src: Render/Render_CxForm.h:25
class Cxform
{
public:
    __declspec(align(16)) float   M[2][4];
};

// src: Render/Render_TreeNode.h:40
class TreeNode : public Context::Entry
{
public:
    // src: Render/Render_TreeNode.h:44
    class NodeData : public Context::EntryData
    {
    private:
        struct Matrix3x4Storage
        {
            float M[3][4];
        };
        Matrix3x4Storage M34;

    public:
        StateBag    States;
        Cxform      Cx;
        RectF       AproxLocalBounds;
        RectF       AproxParentBounds;

        unsigned GetFlags() const   { return Flags; }
        bool     Is3D() const       { return (Flags & NF_3D) != 0; }

        template<class S>
        const S* GetState() const   { return States.GetState<S>(); }

        const Matrix2F &M2D() const { return *(Matrix2F *)(void*)&M34; }
    };

    inline const NodeData* GetDisplayData() const { return (const NodeData*)Entry::GetDisplayDataBase(); }
};

// src: Render/Render_TreeNode.h:490
class TreeContainer : public TreeNode
{
public:
    class NodeData : public TreeNode::NodeData
    {
    };
    inline const NodeData* GetDisplayData() const { return (const NodeData*)Entry::GetDisplayDataBase(); }
};

typedef void* SortKeyData;
class SortKey;
class BundleEntry;
class BundleIterator;
class Renderer2DImpl;

// src: Render/Render_Bundle.h:96
enum SortKeyFlags
{
    SKF_RangeStart          = 0x1000,
    SKF_MatchNoOverlap      = 0x2000,
    SKF_MatchSingleOverlap  = 0x4000,
    SKF_MatchNever          = 0x8000,
};

// src: Render/Render_Bundle.h:104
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
    SortKey_ViewMatrix3DStart,
    SortKey_ViewMatrix3DEnd,
    SortKey_ProjectionMatrix3DStart,
    SortKey_ProjectionMatrix3DEnd,
    SortKey_UserDataStart,
    SortKey_UserDataEnd,
};

// src: Render/Render_Bundle.h:149
enum SortKeyTransition
{
    SKT_Skip,
    SKT_Replace,
    SKT_End
};

// src: Render/Render_Bundle.h:159
struct SortKeyInterface
{
    SortKeyType Type;
    unsigned    Flags;

    virtual ~SortKeyInterface() {}

    virtual void AddRef(SortKeyData) { }
    virtual void Release(SortKeyData) { }
    virtual SortKeyTransition GetRangeTransition(SortKeyData, const SortKey&) { return SKT_Skip; }
    virtual bool UpdateBundleEntry(SortKeyData, BundleEntry*, TreeCacheRoot*, Renderer2DImpl*, const BundleIterator&) { return false; }
    virtual void DrawBundleEntry(SortKeyData, BundleEntry*, Renderer2DImpl*) { }

    SortKeyInterface(SortKeyType type, unsigned flags = 0) : Type(type), Flags(flags) { }

    static SortKeyInterface NullInterface;
};

class BundleEntryRange;
class BundleEntryRangeMatcher;
class Bundle;
class CacheEffect;

}} // Scaleform::Render

namespace Scaleform { namespace Render {

// src: Render/Render_Bundle.h:190
class SortKey
{
protected:
    SortKeyInterface* pImpl;
    SortKeyData       Data;

public:
    unsigned    GetFlags() const { return pImpl->Flags; }

    // src: Render/Render_Bundle.h:274
    bool MatchSingleItemOverlap(const SortKey& other)
    {
        if (GetFlags() & SKF_MatchNever)
            return false;
        return (Data == other.Data) && (pImpl == other.pImpl) && (GetFlags() & SKF_MatchSingleOverlap);
    }
};

// src: Render/Render_Bundle.h:316
class BundleEntry
{
    friend class BundleEntryRange;
    friend class BundleEntryRangeMatcher;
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
};

// src: Render/Render_Bundle.h:398
enum BundleRangeType
{
    Range_Empty   = 0,
    Range_Invalid = 0x80000000
};

// src: Render/Render_Bundle.h:409
class BundleEntryRange
{
    friend class BundleEntryRangeMatcher;
    BundleEntry*  pFirst;
    BundleEntry*  pLast;
    UInt32        Length;
public:

    BundleEntryRange(BundleRangeType rangeType)
        : pFirst(0), pLast(0), Length((UInt32)rangeType)
    { }

    void Clear(BundleRangeType rangeType)
    {
        pFirst = pLast = 0;
        Length = (UInt32)rangeType;
    }

    bool IsEmpty() const { return pFirst == 0; }

    unsigned     GetLength() const  { return (unsigned)(Length & ~Range_Invalid); }
    SortKey&     GetFirstKey() const { return pFirst->Key; }

    void Append(BundleEntryRange& next)
    {
        if (next.IsEmpty())
            return;

        if (!IsEmpty())
            pLast->pNextPattern = next.pFirst;
        else
            pFirst = next.pFirst;
        pLast = next.pLast;
        Length += next.Length;
    }
};

enum {
    Bundle_MergeLengthLimit = 8
};

// src: Render/Render_Bundle.h:487
class BundleEntryRangeMatcher : public BundleEntryRange
{
    mutable BundleEntry* pLastEntries[Bundle_MergeLengthLimit];
    mutable UPInt        LastEntryCount;

public:
    BundleEntryRangeMatcher(BundleRangeType rangeType)
        : BundleEntryRange(rangeType), LastEntryCount(0) { }

    void operator = (const BundleEntryRange& other)
    {
        BundleEntryRange::operator = (other);
        LastEntryCount = 0;
    }

    bool Match(BundleEntryRange& other, unsigned *mergeDepth = 0) const;

    void MergeMatchingChains(BundleEntryRange& other, unsigned mergeDepth)
    {
        Match(other, &mergeDepth);
    }
};

class Bundle : public RefCountBase<Bundle, StatRender_RenderPipeline_Mem>
{
};

class Renderer2DImpl;

}} // Scaleform::Render

// src: Kernel/SF_SIMD_SSE.h:40
namespace Scaleform { namespace SIMD {
    typedef __m128 Vector4f;
    class InstructionSet
    {
    public:
        static Vector4f LoadAligned( const float * p )
        {
            return _mm_load_ps(p);
        }
        template <int f0, int f1, int f2, int f3>
        static Vector4f Shuffle( Vector4f r0, Vector4f r1 )
        {
            return _mm_shuffle_ps(r0, r1, _MM_SHUFFLE(f3, f2, f1, f0));
        }
        // src: Kernel/SF_SIMD_SSE.h:108
        template< unsigned int i0, unsigned int i1, unsigned int i2, unsigned int i3 >
        static Vector4f Constant( )
        {
            static const __m128i v = _mm_set_epi32(i3, i2, i1, i0);
            return *(Vector4f*)&v;
        }
        // src: Kernel/SF_SIMD_SSE.h:208
        static Vector4f And( Vector4f r0, Vector4f r1 )
        {
            return _mm_and_ps( r0, r1 );
        }
        // src: Kernel/SF_SIMD_SSE.h:214
        static Vector4f Or( Vector4f r0, Vector4f r1 )
        {
            return _mm_or_ps( r0, r1 );
        }
        // src: Kernel/SF_SIMD_SSE.h:220
        static Vector4f CompareGE( Vector4f r0, Vector4f r1 )
        {
            return _mm_cmpge_ps(r0, r1);
        }
        // src: Kernel/SF_SIMD_SSE.h:233
        static bool CompareEQ_All( Vector4f r0, Vector4f r1 )
        {
            Vector4f result = _mm_cmpeq_ps(r0,r1);
            return (_mm_movemask_ps(result) & 0xF) == 0xF;
        }
    };
    typedef InstructionSet IS;
}}

namespace Scaleform { namespace Render {

// src: Render/Render_TreeCacheNode.h:665
struct Rect2F
{
    SIMD::Vector4f r0;
    SIMD::Vector4f r1;
};

// src: Render/Render_TreeCacheNode.h:594
template<class C>
class FixedSizeArray
{
protected:
    enum { DefSize = 32 };
    UByte DataReserve[(sizeof(C))*DefSize + 16];
    UPInt Size;
    UPInt Reserve;
    C*    pData;

    bool grow(UPInt reserve);

public:
    FixedSizeArray(): Size(0), Reserve(DefSize)
    {
        pData = (C*)((reinterpret_cast<UPInt>(DataReserve) + 15) & ~15);
    }
    ~FixedSizeArray()
    {
        Clear();
        if (pData != (C*)((reinterpret_cast<UPInt>(DataReserve) + 15) & ~15))
            Memory::Free(pData);
    }

    UPInt GetSize() const { return Size; }

    C& operator [] (UPInt index)             { return pData[index]; }
    const C& operator [] (UPInt index) const { return pData[index]; }

    void Clear()
    {
        for (UPInt i = 0; i<Size; i++)
            (operator [] (Size-1)).~C();
        Size = 0;
    }
};

// src: Render/Render_TreeCacheNode.h:671
class FixedSizeArrayRect2F : private FixedSizeArray<Rect2F>
{
    bool HalfRect;
public:
    FixedSizeArrayRect2F() : FixedSizeArray<Rect2F>(), HalfRect(false) { }
    void PushBack(const RectF& r);
    bool Intersects(const RectF& bounds);
    void Clear();
};

typedef FixedSizeArrayRect2F FixedSizeArrayRectFImpl;

// src: Render/Render_CacheEffect.h:81
class CacheEffectChain
{
    CacheEffect* pEffect;
public:
    CacheEffectChain() : pEffect(0) { }
};

// src: Render/Render_TreeCacheNode.h:215
// Keep the list links at +8 and avoid padding from empty base classes.
struct CacheNodeVptr { virtual ~CacheNodeVptr(); };
class TreeCacheNode : public CacheNodeVptr, public ListNode<TreeCacheNode>   // a base, not members: List::IsNull converts to it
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
    unsigned                UpdateFlags;
    TreeCacheNode*          pNextUpdate;
    RectF                   SortParentBounds;

public:
    virtual ~TreeCacheNode();

    unsigned    GetFlags() const { return Flags; }
    void        SetFlags(unsigned flags)
    {
        Flags = (UInt16) flags;
    }

    inline bool HasMask() const    { return pMask != 0; }

    typedef TreeNode::NodeData NodeData;
    inline TreeNode*       GetNode() const     { return pNode; }
    inline const NodeData* GetNodeData() const { return GetNode()->GetDisplayData(); }
    inline TreeCacheNode*  GetParent() const   { return pParent; }

    void            CalcViewMatrix(Matrix2F* pviewMatrix) const;
    bool            calcChildMaskBounds(RectF *bounds, TreeCacheNode *child);

    virtual void    HandleChanges(unsigned changeBits) = 0;
    virtual void    UpdateChildSubtree(const TreeNode::NodeData*, UInt16 depth);
    virtual void    HandleRemoveNode();
    virtual void    UpdateTransform(const TreeNode::NodeData* pdata,
                                    const TransformArgs& t, TransformFlags flags) = 0;
    virtual void    propagateMaskFlag(unsigned partOfMask);
    virtual void    propagateScale9Flag(unsigned partOfScale9);
    virtual void    propagateEdgeAA(EdgeAAMode parentEdgeAA);
    virtual void    propagate3DFlag(unsigned parent3D);
    virtual void    UpdateBundlePattern(unsigned flags);
    // src: Render/Render_TreeCacheNode.h:391
    virtual bool    GetPatternChain(BundleEntryRange* range, unsigned flags)
    {
        (void)flags;
        range->Clear(Range_Empty);
        return false;
    }
    virtual bool    IsPatternChainValid() const;
    virtual void    forceUpdateImages();
};
static_assert(offsetof(TreeCacheNode, pNode) == 0x20, "node offset");
static_assert(offsetof(TreeCacheNode, UpdateFlags) == 0x4c, "flags offset");

// src: Render/Render_TreeCacheNode.h:412
class TreeCacheContainer : public TreeCacheNode
{
public:
    List<TreeCacheNode> Children;
    BundleEntryRange CachedChildPattern;

    enum
    {
        Pattern_DisableMatch = 0x1,
    };
    // src: Render/Render_TreeCacheNode.h:429
    typedef TreeContainer::NodeData NodeData;
    inline TreeContainer*  GetNode() const { return (TreeContainer*)pNode; }
    inline const NodeData* GetNodeData() const { return GetNode()->GetDisplayData(); }

    void            BuildChildPattern(BundleEntryRange* pattern, unsigned flags);
};

// src: Render/Render_TreeNode.h:556
class TreeRoot : public TreeNode
{
public:
    class NodeData : public TreeNode::NodeData
    {
    public:
        Viewport VP;
    };
    inline const NodeData* GetDisplayData() const { return (const NodeData*)Entry::GetDisplayDataBase(); }
};

// src: Render/Render_TreeCacheNode.h:462
class TreeCacheRoot : public TreeCacheContainer
{
public:
    typedef TreeRoot::NodeData NodeData;
    inline TreeRoot*       GetNode() const { return (TreeRoot*)pNode; }
    inline const NodeData* GetNodeData() const { return GetNode()->GetDisplayData(); }
};

}} // Scaleform::Render

namespace Scaleform { namespace Render {

// @f4-second-body 0x142363fb0
// src: Render/Render_TreeCacheNode.cpp:513
bool TreeCacheNode::calcChildMaskBounds(RectF *bounds, TreeCacheNode* child)
{
    TreeCacheNode*            maskNodeCache= child->pMask;
    const TreeNode::NodeData* maskNodeData = maskNodeCache->GetNodeData();
    if (maskNodeData->AproxParentBounds.IsEmpty())
        return false;
    bool has3d = maskNodeData->Is3D();
    TreeCacheNode * pparent = this;
    Matrix4F viewproj;
    while ( pparent && !has3d )
    {
        has3d |= pparent->GetNodeData()->Is3D();
        pparent = pparent->GetParent();
    }
    if ( has3d )
    {
        const Viewport & vp = pRoot->GetNodeData()->VP;
        RectF fullVP(-1,-1,1,1);
        switch(vp.Flags & Viewport::View_Orientation_Mask)
        {
            default:
                *bounds = Viewport::ScaleToViewport(vp.Left, vp.Top, vp.Width, vp.Height, fullVP);
                break;
            case Viewport::View_Orientation_L90:
            case Viewport::View_Orientation_R90:
                *bounds = Viewport::ScaleToViewport(vp.Left, vp.Top, vp.Height, vp.Width, fullVP);
                break;
        }
        return true;
    }
    const TreeNode::NodeData* childData = child->GetNodeData();
    Matrix m(maskNodeData->M2D());
    if (maskNodeCache->GetParent() != this)
    {
        if (maskNodeCache->GetParent() == child)
            m.Append(childData->M2D());
        else
        {
            maskNodeCache->CalcViewMatrix(&m);
            Matrix m2, m3;
            CalcViewMatrix(&m3);
            m2.SetInverse(m3);
            m.Append(m3);
        }
    }
    *bounds = m.EncloseTransform(maskNodeData->AproxLocalBounds);
    return true;
}

// src: Render/Render_TreeCacheNode.cpp:1300
void FixedSizeArrayRect2F::PushBack(const RectF& r)
{
    using namespace Scaleform::SIMD;
    if (HalfRect)
    {
        Rect2F& t = pData[Size-1];
        Vector4f r0 = IS::LoadAligned(&r.x1);
        t.r0 = IS::Shuffle<0, 1, 0, 1>(t.r0, r0);
        t.r1 = IS::Shuffle<0, 1, 2, 3>(t.r1, r0);
        HalfRect = false;
    }
    else
    {
        if (Size == Reserve)
            grow(Size * 2);
        Rect2F& t = pData[Size];
        Size++;

        Vector4f r0 = IS::LoadAligned(&r.x1);
        t.r0 = IS::Shuffle<0, 1, 2, 3>(r0, t.r0);
        t.r1 = IS::Shuffle<2, 3, 2, 3>(r0, t.r1);
        HalfRect = true;
    }
}

// @f4-second-body 0x142361c50
// src: Render/Render_TreeCacheNode.cpp:1328
bool FixedSizeArrayRect2F::Intersects(const RectF& bounds)
{
    using namespace Scaleform::SIMD;
    if (!bounds.IsEmpty())
    {
        static Vector4f c0000 = IS::Constant<0,0,0,0>();
        static Vector4f c1100 = IS::Constant<0xFFFFFFFF,0xFFFFFFFF,0,0>();
        static Vector4f c0011 = IS::Constant<0,0,0xFFFFFFFF,0xFFFFFFFF>();

        Vector4f bound_y2x2y1x1 = IS::LoadAligned(&bounds.x1);
        Vector4f b_y1x1y1x1 = IS::Shuffle<0,1,0,1>(bound_y2x2y1x1, bound_y2x2y1x1);
        Vector4f b_y2x2y2x2 = IS::Shuffle<2,3,2,3>(bound_y2x2y1x1, bound_y2x2y1x1);

        UPInt i = 0;
        UPInt count = GetSize();
        if (HalfRect)
            count--;

        for (; i<count; i++)
        {
            Rect2F* pr = &operator[](i);
            Vector4f r1_y1x1_r0_y1x1 = pr->r0;
            Vector4f r1_y2x2_r0_y2x2 = pr->r1;

            Vector4f compare0 = IS::CompareGE(r1_y1x1_r0_y1x1, b_y2x2y2x2);
            Vector4f compare1 = IS::CompareGE(b_y1x1y1x1, r1_y2x2_r0_y2x2);
            Vector4f compare2 = IS::Or(compare0, compare1);

            if ( IS::CompareEQ_All( IS::And(compare2, c1100), c0000) ||
                 IS::CompareEQ_All( IS::And(compare2, c0011), c0000) )
            {
                return true;
            }
        }

        if (HalfRect)
        {
            Rect2F* pr = &operator[](i);
            Vector4f r1_y1x1_r0_y1x1 = pr->r0;
            Vector4f r1_y2x2_r0_y2x2 = pr->r1;

            Vector4f compare0 = IS::CompareGE(r1_y1x1_r0_y1x1, b_y2x2y2x2);
            Vector4f compare1 = IS::CompareGE(b_y1x1y1x1, r1_y2x2_r0_y2x2);
            Vector4f compare2 = IS::Or(compare0, compare1);
            if ( IS::CompareEQ_All( IS::And(compare2, c1100), c0000) )
                return true;
        }
    }
    return false;
}

// src: Render/Render_TreeCacheNode.cpp:1379
void FixedSizeArrayRect2F::Clear()
{
    FixedSizeArray<Rect2F>::Clear();
    HalfRect = false;
}

// src: Render/Render_TreeCacheNode.cpp:1386
void TreeCacheContainer::BuildChildPattern(BundleEntryRange* pattern, unsigned flags)
{
    FixedSizeArrayRectFImpl prevRects;

    unsigned childIndex = 0;

    pattern->Clear(Range_Empty);
    BundleEntryRangeMatcher prevPattern(Range_Empty);
    bool             expandBounds = false;
    RectF            expandedBounds;

    const UserDataState*   userData = GetNodeData()->GetState<UserDataState>();
    if (userData)
    {
        UserDataState::Data* data = userData->GetUserData();
        flags |= ((data->Flags & UserDataState::Data::Data_Batching) && data->BatchingDisabled) ? Pattern_DisableMatch : 0;
    }
    bool             disableMatch = (flags & Pattern_DisableMatch) == Pattern_DisableMatch;

    TreeCacheNode* child = Children.GetFirst();
    for (; !Children.IsNull(child); child = child->pNext, childIndex++)
    {
        BundleEntryRange childPattern(Range_Empty);
        if (!child->GetPatternChain(&childPattern, flags))
            continue;

        if ( childPattern.GetLength() > Bundle_MergeLengthLimit)
        {
            pattern->Append(prevPattern);
            pattern->Append(childPattern);
            prevPattern.Clear(Range_Empty);
            prevRects.Clear();
            continue;
        }

        RectF bounds;
        bool  match = false;

        if (child->pNode)
        {
            bounds = child->SortParentBounds;
        }

        if (child->GetFlags() & (NF_ExpandedBounds|NF_HasMask))
        {
            if (child->HasMask())
            {
                RectF maskBounds;
                if (calcChildMaskBounds(&maskBounds, child))
                {
                    if (expandBounds)
                        expandedBounds = maskBounds;
                    else
                    {
                        expandBounds = true;
                        expandedBounds.UnionRect(&expandedBounds, maskBounds);
                    }
                    if (!bounds.IsEmpty())
                        bounds.UnionRect(&bounds, maskBounds);
                    else
                        bounds = maskBounds;
                }
            }

            if (expandBounds)
                expandedBounds = bounds;
            else
            {
                expandBounds = true;
                expandedBounds.UnionRect(&expandedBounds, bounds);
            }
        }

        if (!prevPattern.IsEmpty() && !disableMatch)
        {
            bool child3D = (child->GetFlags() & NF_3D) != 0;
            bool matchAllowed = !child3D && !prevRects.Intersects(bounds);

            if (matchAllowed)
            {
                match = prevPattern.Match(childPattern);
            }
            else if (!child3D)
            {
                if ((prevPattern.GetLength() == 1) && (childPattern.GetLength() == 1) &&
                    (prevPattern.GetFirstKey().MatchSingleItemOverlap(childPattern.GetFirstKey())))
                    match = true;
            }
        }

        if (match)
        {
            prevPattern.MergeMatchingChains(childPattern, Depth);
        }
        else
        {
            pattern->Append(prevPattern);
            prevPattern = childPattern;
            prevRects.Clear();
        }

        if (!bounds.IsEmpty())
            prevRects.PushBack(bounds);
    }

    pattern->Append(prevPattern);

    if (expandBounds)
    {
        const TreeNode::NodeData* data = pNode->GetDisplayData();
        if (!data->AproxLocalBounds.IsEmpty())
            expandedBounds.UnionRect(&expandedBounds, data->AproxLocalBounds);
        data->M2D().EncloseTransform(&expandedBounds, expandedBounds);

        if (expandedBounds != SortParentBounds)
        {
            SortParentBounds = expandedBounds;
            SetFlags(GetFlags()|NF_ExpandedBounds);
        }
    }

    BuildPatternCount++;
}

}} // Scaleform::Render
