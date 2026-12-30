// Functions of Scaleform/render/d3d1x/D3D1x_MeshCache in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <d3d11_1.h>
#include <new>

// @f4 0x142336d10  Scaleform/render/d3d1x/D3D1x_MeshCache.cpp:54
namespace ns_Scaleform_Render_D3D1x_MeshCache_ctor {
// src: Scaleform GFx 4.3.28, Src/Render/D3D1x/D3D1x_MeshCache.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142336d10

namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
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
template<class T, class B = T> class List
{
public:
    typedef T ValueType;
    List()
    {
        Root.pNext = Root.pPrev = (ValueType*)&Root;
    }
private:
    ListNode<B> Root;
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
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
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
    C   *pObject;
public:
    inline Ptr() : pObject(0)
    { }
    inline Ptr(C *pobj)
    {
        if (pobj) pobj->AddRef();
        pObject = pobj;
    }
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
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
private:
    UPInt Capacity;
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ArrayDataBase()
        : Data(0), Size(0), Policy() {}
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
namespace Scaleform {
template<class C, class HashF>
class HashsetCachedEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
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
template<class T, class Accessor> class RadixTree
{
public:
    T*  Root;
};
template<class T, class Accessor> class RadixTreeMulti
{
};
}
namespace Scaleform {
struct AllocAddrNode : ListNode<AllocAddrNode>
{
};
class AllocAddr
{
    typedef AllocAddrNode FreeNode;
public:
    struct SizeAccessor
    {
    };
    struct AddrAccessor
    {
    };
public:
    AllocAddr(MemoryHeap* nodeHeap);
private:
    typedef RadixTreeMulti<FreeNode, SizeAccessor>   SizeTreeType;
    typedef RadixTree     <FreeNode, AddrAccessor>   AddrTreeType;
    MemoryHeap*     pNodeHeap;
    SizeTreeType    SizeTree;
    AddrTreeType    AddrTree;
};
}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix4x4Data
{
};
}}
namespace Scaleform { namespace Render {
template<class C>
class StrideArray
{
};
}}
namespace Scaleform { namespace Render {
struct MeshStagingNode : public ListNode<MeshStagingNode>
{
};
class MeshBase : public RefCountBase<MeshBase, StatRender_MeshCacheMgmt_Mem>, public MeshStagingNode
{
};
class Mesh : public MeshBase
{
};
class CacheBase
{
public:
    virtual ~CacheBase() ;
};
class RQCacheInterface
{
};
class MeshCache;
class RenderQueueItem
{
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
public:
    class HashFunctor
    {
    };
};
class  MeshCacheListSet
{
public:
    struct ListSlot : public List<MeshCacheItem>
    {
        UPInt Size;
        ListSlot() : Size(0) { }
    };
private:
    MeshCache*   pCache;
    ListSlot     Slots[MCL_ItemCount];
public:
    MeshCacheListSet(MeshCache* pcache) : pCache(pcache) { }
};
class MeshStagingBuffer
{
    UByte*  pBuffer;
    UPInt   BufferSize;
    UPInt   TotalPinnedSize;
    UPInt   PinSizeLimit;
    List<MeshStagingNode>  MeshList;
};
class MeshBuffer : public ListNode<MeshBuffer>, public NewOverrideBase<Stat_Default_Mem>
{
public:
    enum AllocType
    {
        AT_None,
        AT_Reserve,
        AT_Chunk,
        AT_Direct
    };
    virtual ~MeshBuffer() ;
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
    MeshCache(MemoryHeap* pheap,
              const MeshCacheParams& params);
};
}}
namespace Scaleform { namespace Render { namespace D3D1x {
class VertexBuffer;
class IndexBuffer;
class ShaderManager;
class MeshBuffer : public Render::MeshBuffer
{
public:
    struct LockList
    {
        MeshBuffer *pFirst;
        LockList() : pFirst(0) { }
    };
};
class MeshBufferSet
{
public:
    typedef MeshBuffer::AllocType AllocType;
    ArrayLH<MeshBuffer*>  Buffers;
    AllocAddr             Allocator;
    UPInt                 Granularity;
    UPInt                 TotalSize;
    MeshBufferSet(MemoryHeap* pheap, UPInt granularity)
        : Allocator(pheap), Granularity(granularity),  TotalSize(0)
    { }
    inline UPInt        GetGranularity() const  { return Granularity; }
    virtual MeshBuffer* CreateBuffer(UPInt size, AllocType type, unsigned arena,
                                     MemoryHeap* pheap, ID3D11Device* pdevice) = 0;
};
template<class Buffer>
class MeshBufferSetImpl : public MeshBufferSet
{
public:
    MeshBufferSetImpl(MemoryHeap* pheap, UPInt granularity)
        : MeshBufferSet(pheap, granularity)
    { }
    virtual MeshBuffer* CreateBuffer(UPInt size, AllocType type, unsigned arena,
                                     MemoryHeap* pheap, ID3D11Device* pdevice);
};
typedef MeshBufferSetImpl<VertexBuffer> VertexBufferSet;
typedef MeshBufferSetImpl<IndexBuffer>  IndexBufferSet;
class MeshCache : public Render::MeshCache
{
    Ptr<ID3D11Device>         pDevice;
    Ptr<ID3D11DeviceContext>  pDeviceContext;
    ShaderManager*              pShaderManager;
    MeshCacheListSet            CacheList;
    VertexBufferSet             VertexBuffers;
    IndexBufferSet              IndexBuffers;
    bool                        Locked;
    UPInt                       VBSizeEvictedInLock;
    MeshBuffer::LockList        LockedBuffers;
    List<Render::MeshBuffer>    ChunkBuffers;
    List<Render::MeshBuffer>    PendingDestructionBuffers;
    Ptr<ID3D11Buffer> pMaskEraseBatchVertexBuffer;
    inline MeshCache* getThis() { return this; }
public:
    MeshCache(MemoryHeap* pheap,
              const MeshCacheParams& params);
};
}}}
namespace Scaleform { namespace Render { namespace D3D1x {
inline UPInt calcVBGranularity(UPInt granularity)
{
    return (((granularity >> 4) * 5) / 9) << 4;
}
inline UPInt calcIBGranularity(UPInt granularity, UPInt vbGranularity)
{
    return (((granularity >> 4) - (vbGranularity >> 4)) << 4);
}
MeshCache::MeshCache(MemoryHeap* pheap,
                     const MeshCacheParams& params)
 : Render::MeshCache(pheap, params),
   pDevice(0), CacheList(getThis()),
   VertexBuffers(pheap, calcVBGranularity(params.MemGranularity)),
   IndexBuffers(pheap, calcIBGranularity(params.MemGranularity,
                                         VertexBuffers.GetGranularity())),
   Locked(false), VBSizeEvictedInLock(0)
{
}
}}}
}   // namespace ns_Scaleform_Render_D3D1x_MeshCache_ctor

// @f4 0x142337c90  Scaleform/render/d3d1x/D3D1x_MeshCache.h:291
namespace ns_Scaleform_Render_D3D1x_MeshBufferImpl_Create_IndexBuffer {
struct ID3D11Buffer;
struct ID3D11Device;
struct ID3D11DeviceContext;
struct D3D11_MAPPED_SUBRESOURCE {
    void* pData;
    unsigned RowPitch, DepthPitch;
};

namespace Scaleform {
class SysAllocPaged;
struct AllocInfo;
class MemoryHeap {
public:
    struct HeapDesc;
    class LimitHandler;
    virtual ~MemoryHeap();
    virtual void CreateArena(size_t, SysAllocPaged*);
    virtual void DestroyArena(size_t);
    virtual bool ArenaIsEmpty(size_t);
    virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&);
    virtual void SetLimitHandler(LimitHandler*);
    virtual void SetLimit(size_t);
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(size_t, const AllocInfo*);
    virtual void* Alloc(size_t, size_t, const AllocInfo*);
};
class AllocAddr {
    MemoryHeap* pNodeHeap;
    struct AllocAddrNode* SizeTreeRoot;
    struct AllocAddrNode* AddrTreeRoot;
};
template<class T, int Stat> struct AllocatorLH;
struct ArrayDefaultPolicy { size_t Capacity; };
template<class T, class Allocator, class Policy>
class ArrayDataBase {
public:
    T* Data;
    size_t Size;
    Policy PolicyData;
    void Reserve(const void*, size_t);

};
namespace Render {
namespace D3D1x {
class IndexBuffer;
struct IndexBufferVTable {
    void* (*deletingDestructor)(IndexBuffer*, unsigned);
    bool (*allocBuffer)(IndexBuffer*, ID3D11Device*);
};
}
class MeshBuffer {
public:
    enum AllocType { AT_None, AT_Reserve, AT_Chunk, AT_Direct };
    const D3D1x::IndexBufferVTable* vtable;
    MeshBuffer* pPrev;
    MeshBuffer* pNext;
    unsigned Arena;
    AllocType Type;
    size_t Size;
    void* pData;
    MeshBuffer(size_t size, AllocType type, unsigned arena)
        : Arena(arena), Type(type), Size(size), pData(0) {}
};
namespace D3D1x {
class MeshBuffer : public Render::MeshBuffer {
public:
    enum BufferType { Buffer_Vertex, Buffer_Index };
    size_t Index;
    MeshBuffer* pNextLock;
    MeshBuffer(size_t size, AllocType type, unsigned arena)
        : Render::MeshBuffer(size, type, arena) {}
};
class MeshBufferSet {
public:
    virtual ~MeshBufferSet();
    ArrayDataBase<MeshBuffer*, AllocatorLH<MeshBuffer*, 2>, ArrayDefaultPolicy> Buffers;
    AllocAddr Allocator;
    size_t Granularity, TotalSize;
};
template<class Buffer, class Derived> class MeshBufferImpl : public MeshBuffer {
public:
    Buffer* pBuffer;
    D3D11_MAPPED_SUBRESOURCE MappedBuffer;
    MeshBufferImpl(size_t size, AllocType type, unsigned arena)
        : MeshBuffer(size, type, arena), pBuffer(0) {}
    static Derived* Create(size_t, AllocType, unsigned, MemoryHeap*, ID3D11Device*, MeshBufferSet&);
};
extern const IndexBufferVTable Scaleform_Render_D3D1x_IndexBuffer_vftable;
class IndexBuffer : public MeshBufferImpl<ID3D11Buffer, IndexBuffer> {
public:
    IndexBuffer(size_t size, AllocType type, unsigned arena)
        : MeshBufferImpl(size, type, arena) { vtable = &Scaleform_Render_D3D1x_IndexBuffer_vftable; }
    static void operator delete(void*, MemoryHeap*);
    static void* operator new(size_t bytes, MemoryHeap* heap) {
        return heap->Alloc(bytes, 0);
    }
};
}}}
extern void Scaleform_AllocAddr_AddSegment(Scaleform::AllocAddr*, size_t, size_t);

namespace Scaleform { namespace Render { namespace D3D1x {
// src: PC_PDB_2019 0x142337c90
template<> IndexBuffer* MeshBufferImpl<ID3D11Buffer, IndexBuffer>::Create(
    size_t size, AllocType type, unsigned arena, MemoryHeap* pheap,
    ID3D11Device* pdevice, MeshBufferSet& mbs)
{
    size_t index = 0;
    while (index < mbs.Buffers.Size && mbs.Buffers.Data[index])
        ++index;
    if (index == 256)
        return 0;

    size = (size + 15) & ~size_t(15);
    IndexBuffer* buffer = new (pheap) IndexBuffer(size, type, arena);
    if (!buffer)
        return 0;
    if (!buffer->vtable->allocBuffer(buffer, pdevice)) {
        buffer->vtable->deletingDestructor(buffer, 1);
        return 0;
    }
    buffer->Index = index;
    Scaleform_AllocAddr_AddSegment(&mbs.Allocator, index << 24, size >> 4);
    mbs.TotalSize += size;
    if (index == mbs.Buffers.Size) {
        auto& buffers = mbs.Buffers;
        size_t count = buffers.Size + 1;
        if (count < buffers.Size) {
            if (count < buffers.PolicyData.Capacity / 2)
                buffers.Reserve(&buffers, count);
        } else if (count > buffers.PolicyData.Capacity) {
            buffers.Reserve(&buffers, count + count / 4);
        }
        buffers.Size = count;
        new (buffers.Data + (count - 1)) MeshBuffer*(buffer);
    } else
        mbs.Buffers.Data[index] = buffer;
    return buffer;
}
}}}
}   // namespace ns_Scaleform_Render_D3D1x_MeshBufferImpl_Create_IndexBuffer

// @f4 0x142337e00  Scaleform/render/d3d1x/D3D1x_MeshCache.h:291
namespace ns_Scaleform_Render_D3D1x_MeshBufferImpl_Create_VertexBuffer {
struct ID3D11Buffer;
struct ID3D11Device;
struct ID3D11DeviceContext;
struct D3D11_MAPPED_SUBRESOURCE {
    void* pData;
    unsigned RowPitch, DepthPitch;
};

namespace Scaleform {
class SysAllocPaged;
struct AllocInfo;
class MemoryHeap {
public:
    struct HeapDesc;
    class LimitHandler;
    virtual ~MemoryHeap();
    virtual void CreateArena(size_t, SysAllocPaged*);
    virtual void DestroyArena(size_t);
    virtual bool ArenaIsEmpty(size_t);
    virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&);
    virtual void SetLimitHandler(LimitHandler*);
    virtual void SetLimit(size_t);
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(size_t, const AllocInfo*);
    virtual void* Alloc(size_t, size_t, const AllocInfo*);
};
class AllocAddr {
    MemoryHeap* pNodeHeap;
    struct AllocAddrNode* SizeTreeRoot;
    struct AllocAddrNode* AddrTreeRoot;
};
template<class T, int Stat> struct AllocatorLH;
struct ArrayDefaultPolicy { size_t Capacity; };
template<class T, class Allocator, class Policy>
class ArrayDataBase {
public:
    T* Data;
    size_t Size;
    Policy PolicyData;
    void Reserve(const void*, size_t);

};
namespace Render {
namespace D3D1x {
class VertexBuffer;
struct VertexBufferVTable {
    void* (*deletingDestructor)(VertexBuffer*, unsigned);
    bool (*allocBuffer)(VertexBuffer*, ID3D11Device*);
};
}
class MeshBuffer {
public:
    enum AllocType { AT_None, AT_Reserve, AT_Chunk, AT_Direct };
    const D3D1x::VertexBufferVTable* vtable;
    MeshBuffer* pPrev;
    MeshBuffer* pNext;
    unsigned Arena;
    AllocType Type;
    size_t Size;
    void* pData;
    MeshBuffer(size_t size, AllocType type, unsigned arena)
        : Arena(arena), Type(type), Size(size), pData(0) {}
};
namespace D3D1x {
class MeshBuffer : public Render::MeshBuffer {
public:
    enum BufferType { Buffer_Vertex, Buffer_Index };
    size_t Index;
    MeshBuffer* pNextLock;
    MeshBuffer(size_t size, AllocType type, unsigned arena)
        : Render::MeshBuffer(size, type, arena) {}
};
class MeshBufferSet {
public:
    virtual ~MeshBufferSet();
    ArrayDataBase<MeshBuffer*, AllocatorLH<MeshBuffer*, 2>, ArrayDefaultPolicy> Buffers;
    AllocAddr Allocator;
    size_t Granularity, TotalSize;
};
template<class Buffer, class Derived> class MeshBufferImpl : public MeshBuffer {
public:
    Buffer* pBuffer;
    D3D11_MAPPED_SUBRESOURCE MappedBuffer;
    MeshBufferImpl(size_t size, AllocType type, unsigned arena)
        : MeshBuffer(size, type, arena), pBuffer(0) {}
    static Derived* Create(size_t, AllocType, unsigned, MemoryHeap*, ID3D11Device*, MeshBufferSet&);
};
extern const VertexBufferVTable Scaleform_Render_D3D1x_VertexBuffer_vftable;
class VertexBuffer : public MeshBufferImpl<ID3D11Buffer, VertexBuffer> {
public:
    VertexBuffer(size_t size, AllocType type, unsigned arena)
        : MeshBufferImpl(size, type, arena) { vtable = &Scaleform_Render_D3D1x_VertexBuffer_vftable; }
    static void operator delete(void*, MemoryHeap*);
    static void* operator new(size_t bytes, MemoryHeap* heap) {
        return heap->Alloc(bytes, 0);
    }
};
}}}
extern void Scaleform_AllocAddr_AddSegment(Scaleform::AllocAddr*, size_t, size_t);

namespace Scaleform { namespace Render { namespace D3D1x {
// src: PC_PDB_2019 0x142337e00
template<> VertexBuffer* MeshBufferImpl<ID3D11Buffer, VertexBuffer>::Create(
    size_t size, AllocType type, unsigned arena, MemoryHeap* pheap,
    ID3D11Device* pdevice, MeshBufferSet& mbs)
{
    size_t index = 0;
    while (index < mbs.Buffers.Size && mbs.Buffers.Data[index])
        ++index;
    if (index == 256)
        return 0;

    size = (size + 15) & ~size_t(15);
    VertexBuffer* buffer = new (pheap) VertexBuffer(size, type, arena);
    if (!buffer)
        return 0;
    if (!buffer->vtable->allocBuffer(buffer, pdevice)) {
        buffer->vtable->deletingDestructor(buffer, 1);
        return 0;
    }
    buffer->Index = index;
    Scaleform_AllocAddr_AddSegment(&mbs.Allocator, index << 24, size >> 4);
    mbs.TotalSize += size;
    if (index == mbs.Buffers.Size) {
        auto& buffers = mbs.Buffers;
        size_t count = buffers.Size + 1;
        if (count < buffers.Size) {
            if (count < buffers.PolicyData.Capacity / 2)
                buffers.Reserve(&buffers, count);
        } else if (count > buffers.PolicyData.Capacity) {
            buffers.Reserve(&buffers, count + count / 4);
        }
        buffers.Size = count;
        new (buffers.Data + (count - 1)) MeshBuffer*(buffer);
    } else
        mbs.Buffers.Data[index] = buffer;
    return buffer;
}
}}}
}   // namespace ns_Scaleform_Render_D3D1x_MeshBufferImpl_Create_VertexBuffer
