// src: Scaleform GFx 4.3.28, Src/Render/Render_MeshCache.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14243cbe0
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
}
inline void*   operator new        (Scaleform::UPInt n, void *ptr)   { return ptr; (n); }
inline void    operator delete     (void *ptr, void *ptr2)           ;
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
template<class T, class B = T> class List
{
public:
    typedef T ValueType;
    void Clear()
    {
        Root.pNext = Root.pPrev = (ValueType*)&Root;
    }
    void PushFront(ValueType* p)
    {
        p->pNext          =  Root.pNext;
        p->pPrev          = (ValueType*)&Root;
        Root.pNext->pPrev =  p;
        Root.pNext        =  p;
    }
private:
    ListNode<B> Root;
};
}
namespace Scaleform {
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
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
};
}
namespace Scaleform {
class Memory
{
public:
    static void* __stdcall AllocInHeap(MemoryHeap* heap, UPInt size)                                       { return heap->Alloc(size); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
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
};
class RefCountVImpl : public RefCountImplCore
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
    inline void    NullWithoutRelease()
    {
        pObject = 0;
    }
};
}
namespace Scaleform {
template <class T, class S>
inline T*  ConstructAlt(void *p, const S& source)
{
    return ::new(p) T(source);
}
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
template<class C, class HashF>
class HashsetCachedEntry
{
public:
    SPInt       NextInChain;
    C           Value;
    HashsetCachedEntry(const C& key, SPInt next)
        : NextInChain(next), Value(key) { }
    bool    IsEmpty() const          ;
    UPInt   GetCachedHash(UPInt maskValue) const  ;
    void    SetCachedHash(UPInt hashValue)        ;
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
public:
    template<class CRef>
    inline void Add(void* pmemAddr, const CRef& key)
    {
        UPInt hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }
    void CheckExpand(void* pmemAddr);
private:
    template<class CRef>
    void add(void* pmemAddr, const CRef& key, UPInt hashValue)
    {
        CheckExpand(pmemAddr);
        hashValue &= pTable->SizeMask;
        pTable->EntryCount++;
        SPInt   index        = hashValue;
        Entry*  naturalEntry = &(E(index));
        if (naturalEntry->IsEmpty())
        {
            new (naturalEntry) Entry(key, -1);
        }
        else
        {
            SPInt blankIndex = index;
            do {
                blankIndex = (blankIndex + 1) & pTable->SizeMask;
            } while(!E(blankIndex).IsEmpty());
            Entry*  blankEntry = &E(blankIndex);
            if (naturalEntry->GetCachedHash(pTable->SizeMask) == (UPInt)index)
            {
                new (blankEntry) Entry(*naturalEntry);
                naturalEntry->Value       = key;
                naturalEntry->NextInChain = blankIndex;
            }
            else
            {
                SPInt collidedIndex = naturalEntry->GetCachedHash(pTable->SizeMask);
                for (;;)
                {
                    Entry*  e = &E(collidedIndex);
                    if (e->NextInChain == index)
                    {
                        new (blankEntry) Entry(*naturalEntry);
                        e->NextInChain = blankIndex;
                        break;
                    }
                    collidedIndex = e->NextInChain;
                }
                naturalEntry->Value       = key;
                naturalEntry->NextInChain = -1;
            }
        }
        naturalEntry->SetCachedHash(hashValue);
    }
    Entry& E(UPInt index);
    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };
    TableType*  pTable;
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> BaseType;
    template<class CRef>
    inline void Add(const CRef& key)
    {
        BaseType::Add(this, key);
    }
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetLH : public HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, Entry>
{
};
}
namespace Scaleform {
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
}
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
template<class C, int InternalSize = 2>
class ArrayReserveLH_Mov
{
    UPInt   Size;
    struct  AllocData
    {
        C*      pData;
    };
    union {
        AllocData AD;
        UByte     Raw[InternalSize * sizeof(C)];
    };
    C* insertSpot(UPInt index);
public:
    bool    Add(const C& val)
    {
        C* p = insertSpot(Size);
        if (p)
        {
            ConstructAlt<C>(p, val);
            return true;
        }
        return false;
    }
    bool    Add_NoDuplicate(const C& val)
    {
        C* pbuffer = GetBuffer();
        for (UPInt i=0; i< Size; i++)
            if (pbuffer[i] == val)
                return false;
        return Add(val);
    }
    C*       GetBuffer()         { return (Size > InternalSize) ? AD.pData : (C*)Raw; }
};
template<class C>
class StrideArray
{
    C*      pData;
    UPInt   Size;
    UPInt   StrideSize;
public:
    UPInt   GetSize() const { return Size; }
    const C& operator[] (UPInt index) const
    {
        return *(const C*)(((const UByte*)pData) + index * StrideSize);
    }
};
}}
namespace Scaleform { namespace Render {
class PrimitiveFillManager;
}}
namespace Scaleform { namespace Render {
class Fence
{
};
}}
namespace Scaleform { namespace Render {
class Renderer2DImpl;
class MeshCacheItem;
struct MeshStagingNode : public ListNode<MeshStagingNode>
{
    UPInt       StagingBufferSize;
    UPInt       StagingBufferOffset;
    UPInt       StagingBufferIndexOffset;
    unsigned    PinCount;
    unsigned    VertexCount;
    unsigned    IndexCount;
    virtual ~MeshStagingNode() ;
};
struct Scale9GridData : public RefCountBase<Scale9GridData, Stat_Default_Mem>
{
};
class MeshProvider
{
};
class MeshBase : public RefCountBase<MeshBase, StatRender_MeshCacheMgmt_Mem>, public MeshStagingNode
{
    Renderer2DImpl* pRenderer2D;
    Ptr<MeshProvider>   pProvider;
    Ptr<Scale9GridData> pScale9Grid;
    Matrix2F    ViewMatrix;
    float       MorphRatio;
    unsigned    Layer;
    unsigned    MGFlags;
};
class Mesh : public MeshBase
{
public:
    ArrayReserveLH_Mov<MeshCacheItem*> CacheItems;
};
class CacheBase
{
public:
    virtual void UnlockBuffers() = 0;
};
class RQCacheInterface
{
};
class MeshCache;
class RenderQueueItem
{
};
struct MeshCacheItemUseNode : public ListNode<MeshCacheItemUseNode>
{
};
class ComplexMesh : public MeshBase
{
    friend class MeshCacheItem;
    struct UpdateNode : public ListNode<UpdateNode>
    {
    } UpdateListNode;
private:
    PrimitiveFillManager* pFillManager;
    MeshCacheItem*      pCacheMeshItem;
};
}}
namespace Scaleform { namespace Render {
struct MeshCacheParams
{
    UPInt    MemReserve;
    UPInt    MemLimit;
    UPInt    MemGranularity;
    UPInt    LRUTailSize;
    UPInt    StagingBufferSize;
    UPInt    VBLockEvictSizeLimit;
    unsigned MaxBatchInstances;
    unsigned InstancingThreshold;
    unsigned NoBatchVerticesSizeThreshold;
    unsigned MaxVerticesSizeInBatch;
    unsigned MaxIndicesInBatch;
};
class MeshCacheConfig
{
public:
    virtual const MeshCacheParams& GetParams() const = 0;
};
}}
namespace Scaleform { namespace Render {
enum MeshCacheListType
{
    MCL_Uncached,
    MCL_InFlight,
    MCL_ThisFrame,
    MCL_PrevFrame,
    MCL_LRUTail,
    MCL_PendingFree,
    MCL_ItemCount
};
class MeshCacheItem : public ListNode<MeshCacheItem>
{
    friend class MeshCacheListSet;
    MeshCacheListSet*   pCacheList;
    MeshCacheListType   ListType;
public:
    enum MeshType
    {
        Mesh_Regular,
        Mesh_Complex,
        Mesh_Destroyed,
    };
    MeshType   Type;
    List<MeshCacheItemUseNode> PrimitiveBatches;
    unsigned   HashKey;
    unsigned   MeshCount;
    MeshBase** pMeshes;
    UPInt       AllocSize;
    unsigned    VertexCount;
    unsigned    IndexCount;
    Ptr<Fence>  GPUFence;
    struct MeshBaseContent;
    static MeshCacheItem*  Create(MeshType type,
                                  MeshCacheListSet* pcacheList, UPInt classSize,
                                  MeshBaseContent& content, UPInt allocSize,
                                  unsigned vertexCount, unsigned indexCount);
    struct MeshBaseContent
    {
        StrideArray<MeshBase*> Meshes;
        unsigned   HashKey;
        unsigned  GetMeshCount() const          { return (unsigned) Meshes.GetSize(); }
        MeshBase* operator[] (unsigned i) const { return Meshes[i]; }
    };
    class HashFunctor
    {
    public:
        UPInt operator()(MeshCacheItem* pdata) const { return pdata->HashKey; }
    };
};
class  MeshCacheListSet
{
public:
    struct ListSlot : public List<MeshCacheItem>
    {
        UPInt Size;
    };
private:
    MeshCache*   pCache;
    ListSlot     Slots[MCL_ItemCount];
public:
    void    PushFront(MeshCacheListType type, MeshCacheItem* p)
    {
        p->ListType = type;
        Slots[type].PushFront(p);
        Slots[type].Size += p->AllocSize;
    }
    inline MeshCache* GetCache() const                         { return pCache; }
};
class MeshStagingBuffer
{
    UByte*  pBuffer;
    UPInt   BufferSize;
    UPInt   TotalPinnedSize;
    UPInt   PinSizeLimit;
    List<MeshStagingNode>  MeshList;
};
class MeshCache : public CacheBase, public MeshCacheConfig
{
public:
    typedef HashSetLH<MeshCacheItem*,
                      MeshCacheItem::HashFunctor> CacheItemHashType;
    MemoryHeap*         pHeap;
    RQCacheInterface*   pRQCaches;
    MeshCacheParams     Params;
    MeshStagingBuffer   StagingBuffer;
    CacheItemHashType   BatchCacheItemHash;
};
}}
namespace Scaleform { namespace Render {
MeshCacheItem*  MeshCacheItem::Create(
                    MeshCacheItem::MeshType type,
                    MeshCacheListSet* pcacheList, UPInt classSize,
                    MeshBaseContent& content,
                    UPInt allocSize,
                    unsigned vertexCount, unsigned indexCount)
{
    classSize = (classSize + sizeof(UPInt)-1) & ~(sizeof(UPInt)-1);
    const unsigned meshCount = content.GetMeshCount();
    MeshCache*     pcache = pcacheList->GetCache();
    MeshCacheItem* p = (MeshCacheItem*)
        Scaleform::Memory::AllocInHeap((pcache->pHeap),(classSize + meshCount * sizeof(MeshBase*)));
    if (!p) return 0;
    p->Type         = type;
    p->pCacheList   = pcacheList;
    p->HashKey      = content.HashKey;
    p->MeshCount    = meshCount;
    p->pMeshes      = (MeshBase**)(((UPInt)p) + classSize);
    for (unsigned i = 0; i < meshCount; i++)
        p->pMeshes[i] = content[i];
    p->PrimitiveBatches.Clear();
    p->AllocSize     = allocSize;
    p->VertexCount   = vertexCount;
    p->IndexCount    = indexCount;
    p->GPUFence.NullWithoutRelease();
    if (type == Mesh_Regular)
    {
        for (unsigned i=0; i< meshCount; i++)
            ((Mesh*)content[i])->CacheItems.Add_NoDuplicate(p);
        pcache->BatchCacheItemHash.Add(p);
    }
    else
    {
        ((ComplexMesh*)p->pMeshes[0])->pCacheMeshItem = p;
    }
    pcacheList->PushFront(MCL_Uncached, p);
    return p;
}
}}
