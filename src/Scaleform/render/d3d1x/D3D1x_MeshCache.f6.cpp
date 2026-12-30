// Functions of Scaleform/render/d3d1x/D3D1x_MeshCache in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142338b50  Scaleform/render/d3d1x/D3D1x_MeshCache.cpp:549
// src: Scaleform GFx 4.3.28, Src/Render/D3D1x/D3D1x_MeshCache.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142338b50

namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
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
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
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
    C   *pObject;
public:
    inline operator C* () const            { return pObject; }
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
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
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
class AllocAddr
{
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
class Color
{
public:
    struct Rgb32
    {
    };
    union
    {
        Rgb32   Channels;
        UInt32  Raw;
    };
};
}}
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
public:
    const C* GetBuffer() const   { return (Size > InternalSize) ? AD.pData : (const C*)Raw; }
    const C& operator []  (UPInt index) const { return GetBuffer()[index]; }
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
class HAL;
}}
namespace Scaleform { namespace Render {
enum ImageTarget
{
    ImageTarget_Any       = 0,
    ImageTarget_X360      = 0x2000,
    ImageTarget_PS3       = 0x3000,
    ImageTarget_Wii       = 0x4000,
    ImageTarget_3DS       = 0x5000,
    ImageTarget_PSVita    = 0x6000,
    ImageTarget_WiiU      = 0x7000,
    ImageTarget_Adreno    = 0x8000,
    ImageTarget_DX11      = 0x9000,
    ImageTarget_Orbis     = 0xA000,
    ImageTarget_Mask      = 0xF000
};
enum ImageStorage
{
    ImageStorage_Linear   = 0,
    ImageStorage_Swizzle  = 0x10000,
    ImageStorage_Tile     = 0x20000,
    ImageStorage_Mask     = 0x30000
};
class Image;
class Texture : public RefCountBase<Texture, StatRender_TextureManager_Mem>, public ListNode<Texture>
{
};
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
struct ImageFillMode
{
};
}}
namespace Scaleform { namespace Render {
struct VertexFormat
{
    unsigned          Size;
};
void ConvertVertices_Buffered(const VertexFormat& sourceFormat, void* psource,
                              const VertexFormat& destFormat, void* pdest,
                              unsigned count, void** pargumentData = 0);
void ConvertIndices(UInt16* pdest, UInt16* psource, unsigned count, UInt16 delta);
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
    Matrix2F VertexMatrix;
    bool     LargeMesh;
    enum MeshUseStatus GetUseStatus() const;
};
enum PrimitiveFillType
{
    PrimFill_None,
    PrimFill_Mask,
    PrimFill_SolidColor,
    PrimFill_VColor,
    PrimFill_VColor_EAlpha,
    PrimFill_Texture,
    PrimFill_Texture_EAlpha,
    PrimFill_Texture_VColor,
    PrimFill_Texture_VColor_EAlpha,
    PrimFill_2Texture,
    PrimFill_2Texture_EAlpha,
    PrimFill_UVTexture,
    PrimFill_UVTextureAlpha_VColor,
    PrimFill_UVTextureDFAlpha_VColor,
    PrimFill_Type_Count
};
struct PrimitiveFillData
{
    PrimitiveFillType Type;
    Color             SolidColor;
    ImageFillMode     FillModes[2];
    Ptr<Texture>      Textures[2];
    const VertexFormat* pFormat;
};
class PrimitiveFill : public RefCountBaseNTS<PrimitiveFill, StatRender_TreeCache_Mem>
{
protected:
    const PrimitiveFillData Data;
public:
    const VertexFormat* GetVertexFormat() const             { return Data.pFormat; }
};
class CacheBase
{
public:
    virtual ~CacheBase() ;
    virtual void UnlockBuffers() = 0;
};
class RQCacheInterface
{
};
class RenderQueueProcessor;
class MeshCache;
class RenderQueueItem
{
public:
    class Interface
    {
    public:
        virtual void             EmitToHAL(RenderQueueItem&, RenderQueueProcessor&) ;
    };
};
class Primitive : public RefCountBase<Primitive, StatRender_RenderPipeline_Mem>,
                  public RenderQueueItem::Interface
{
public:
    HAL*                    pHAL;
    Ptr<PrimitiveFill>      pFill;
    PrimitiveFill*       GetFill() const { return pFill; }
    const VertexFormat*  GetVertexFormat() const { return GetFill()->GetVertexFormat(); }
};
struct MeshCacheItemUseNode : public ListNode<MeshCacheItemUseNode>
{
    MeshCacheItem* pMeshItem;
    void        SetMeshItem(MeshCacheItem* p);
};
class PrimitiveBatch : public ListNode<PrimitiveBatch>
{
public:
    enum BatchType
    {
        DP_Single,
        DP_Batch,
        DP_Instanced,
        DP_Virtual,
        DP_Failed,
        DP_None,
        DP_DrawableCount = DP_Instanced+1,
    };
    MeshCacheItemUseNode MeshNode;
    BatchType            Type;
    const VertexFormat*  pFormat;
    bool                 LargeMesh;
protected:
    Primitive*  pPrimitive;
public:
    Primitive*  GetPrimitive() const   { return pPrimitive; }
    void        SetCacheItem(MeshCacheItem* p)  { MeshNode.SetMeshItem(p); }
    void            CalcMeshSizes(unsigned* ptotalVertices, unsigned *ptotalIndices);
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
typedef UInt16      IndexType;
class MeshCacheItem : public ListNode<MeshCacheItem>
{
public:
    enum MeshType
    {
        Mesh_Regular,
        Mesh_Complex,
        Mesh_Destroyed,
    };
    struct MeshBaseContent
    {
        StrideArray<MeshBase*> Meshes;
        unsigned  GetMeshCount() const          { return (unsigned) Meshes.GetSize(); }
    };
    struct MeshContent : public MeshBaseContent
    {
        Mesh* operator[] (unsigned i) const { return (Mesh*)Meshes[i]; }
        bool IsLargeMesh() const { return  GetMeshCount() && (*this)[0]->LargeMesh; }
    };
    class HashFunctor
    {
    };
};
class MeshStagingBuffer
{
    UByte*  pBuffer;
public:
    UByte*  GetBuffer() const { return pBuffer; }
};
class MeshBuffer : public ListNode<MeshBuffer>, public NewOverrideBase<Stat_Default_Mem>
{
};
class MeshCache : public CacheBase, public MeshCacheConfig
{
public:
    MemoryHeap*         pHeap;
    RQCacheInterface*   pRQCaches;
    MeshCacheParams     Params;
    MeshStagingBuffer   StagingBuffer;
    enum QueueMode
    {
        QM_WaitForFences,
        QM_ExtendLocks
    };
    class StagingBufferPrep
    {
        MeshCache*                   pCache;
        MeshCacheItem::MeshContent&  MC;
        bool                         CanCopyData;
        bool                       PinnedFlagArray[256];
    public:
        StagingBufferPrep(MeshCache* cache,
                          MeshCacheItem::MeshContent &mc,
                          const VertexFormat* format,
                          bool canCopyData);
        void GenerateMeshes(MeshCacheItem * skipBatch = 0);
        ~StagingBufferPrep();
    };
    virtual QueueMode GetQueueMode() const ;
    virtual void    BeginFrame() ;
    virtual void    EndFrame()      = 0;
    virtual bool      LockBuffers() ;
    virtual bool      AreBuffersLocked() const ;
    virtual MeshUseStatus GetItemUseStatus(const MeshCacheItem* item);
    virtual UPInt   Evict(MeshCacheItem* p, AllocAddr* pallocator = 0, MeshBase* pskipMesh = 0) = 0;
    virtual bool    PreparePrimitive(PrimitiveBatch* pbatch,
                                     MeshCacheItem::MeshContent &mc, bool waitForCache) = 0;
    virtual bool    SetLargeMeshVertices(MeshCacheItem* pcacheItem,
                                         const VertexFormat* pSourceFormat, UPInt vertexOffset,
                                         UByte* pvertices, unsigned vertexCount,
                                         const VertexFormat* pDestFormat, UByte* pdest);
    virtual bool    SetLargeMeshIndices( MeshCacheItem* pcacheItem,
                                         const VertexFormat* pSourceFormat, UPInt indexOffset,
                                         const UInt16* pindices, unsigned indexCount,
                                         const VertexFormat* pDestFormat, UByte* pdestIndex);
    struct MeshResult
    {
        enum ResultType
        {
            Success_Staging          = 0x0,
            Success_LargeMesh        = 0x1,
            Fail_Staging_NoBuffer    = 0x2,
            Fail_LargeMesh_NeedCache = 0x3,
            Fail_LargeMesh_TooBig    = 0x5,
            Fail_LargeMesh_ThisFrame = 0x7,
            Fail_General             = 0x6
        };
        MeshResult(ResultType val) : Value(val) { }
        bool operator == (const MeshResult& other) { return Value == other.Value; }
        bool Succeded() const       { return Value <= Success_LargeMesh; }
        ResultType Value;
    };
    MeshResult       GenerateMesh(Mesh* mesh,
                                  const VertexFormat* sourceFormat,
                                  const VertexFormat* singleFormat,
                                  const VertexFormat* batchFormat,
                                  bool waitForCache);
    enum AllocResult
    {
        Alloc_Fail,
        Alloc_Fail_TooBig,
        Alloc_Fail_ThisFrame,
        Alloc_Success,
        Alloc_StateError
    };
    virtual AllocResult AllocCacheItem(MeshCacheItem** pdata,
                                      UByte** pvertexDataStart, IndexType** pindexDataStart,
                                      MeshCacheItem::MeshType meshType,
                                      MeshCacheItem::MeshBaseContent &mc,
                                      UPInt vertexBufferSize,
                                      unsigned vertexCount, unsigned indexCount,
                                      bool waitForCache,
                                      const VertexFormat* pDestFormat) = 0;
};
}}
namespace Scaleform { namespace Render { namespace D3D1x {
class VertexBuffer;
class IndexBuffer;
template<class Buffer>
class MeshBufferSetImpl
{
};
class MeshCache : public Render::MeshCache
{
public:
    virtual bool    PreparePrimitive(PrimitiveBatch* pbatch,
                                     MeshCacheItem::MeshContent &mc, bool waitForCache);
};
}}}
namespace Scaleform { namespace Render { namespace D3D1x {
bool MeshCache::PreparePrimitive(PrimitiveBatch* pbatch,
                                 MeshCacheItem::MeshContent &mc,
                                 bool waitForCache)
{;
    Primitive* prim = pbatch->GetPrimitive();
    if (mc.IsLargeMesh())
    {
        MeshResult mr = GenerateMesh(mc[0], prim->GetVertexFormat(),
                                     pbatch->pFormat, 0, waitForCache);
        if (mr.Succeded())
            pbatch->SetCacheItem(mc[0]->CacheItems[0]);
        if (mr == MeshResult::Fail_LargeMesh_NeedCache)
            return false;
        return true;
    }
    StagingBufferPrep   meshPrep(this, mc, prim->GetVertexFormat(), false);
    unsigned totalVertexCount, totalIndexCount;
    pbatch->CalcMeshSizes(&totalVertexCount, &totalIndexCount);
    Render::MeshCacheItem* batchData = 0;
    unsigned       destVertexSize = pbatch->pFormat->Size;
    UByte*         pvertexDataStart;
    IndexType*     pindexDataStart;
    AllocResult    allocResult;
    allocResult = AllocCacheItem(&batchData, &pvertexDataStart, &pindexDataStart,
                                MeshCacheItem::Mesh_Regular, mc,
                                totalVertexCount * destVertexSize,
                                totalVertexCount, totalIndexCount, waitForCache, 0);
    if (allocResult != Alloc_Success)
    {
        return (allocResult == Alloc_Fail) ? false : true;
    }
    pbatch->SetCacheItem(batchData);
    meshPrep.GenerateMeshes(batchData);
    UByte*      pstagingBuffer   = StagingBuffer.GetBuffer();
    const VertexFormat* pvf      = prim->GetVertexFormat();
    const VertexFormat* pdvf     = pbatch->pFormat;
    unsigned    i;
    unsigned    indexStart = 0;
    for(i = 0; i< mc.GetMeshCount(); i++)
    {
        Mesh* pmesh = mc[i];
        void*   convertArgArray[1] = { &i };
        ConvertVertices_Buffered(*pvf, pstagingBuffer + pmesh->StagingBufferOffset,
                                 *pdvf, pvertexDataStart,
                                 pmesh->VertexCount, &convertArgArray[0]);
        ConvertIndices(pindexDataStart,
                       (IndexType*)(pstagingBuffer + pmesh->StagingBufferIndexOffset),
                       pmesh->IndexCount, (IndexType)indexStart);
        pvertexDataStart += pmesh->VertexCount * destVertexSize;
        pindexDataStart  += pmesh->IndexCount;
        indexStart       += pmesh->VertexCount;
    }
    return true;
}
}}}
