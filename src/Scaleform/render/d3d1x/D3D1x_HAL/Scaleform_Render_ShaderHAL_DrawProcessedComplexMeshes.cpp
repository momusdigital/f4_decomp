// src: Scaleform GFx 4.3.28, Src/Render/Render_ShaderHAL.h:812 (ShaderHAL::DrawProcessedComplexMeshes) via Src/Render/D3D1x/D3D1x_HAL.cpp, preprocessed text reduced by tools/sfreduce (framework adapted from the verified profilerDrawCacheablePrimArea donor 0x1421554a0 in the same TU)
// Note: volatile is copied from the library's own declaration: RefCount (Kernel/SF_RefCount.h:70), DataDesc::RefCount (Kernel/SF_String.h:82), InterlockTPtr (Kernel/SF_Atomic.h:166), PT (Kernel/SF_Atomic.h:699); parameters volatile T* / volatile C* as SF_Atomic.h:171, 713.
// src: PC_PDB_2019 0x14214a860 (module D3D1x_HAL.obj); layout sizes from the PDB (FragShader 0x80 x 1287, VertexShader 0x78 x 507, HAL without FullSceneBlendTarget/CacheablePrepStart)
// Game changes versus 4.3.28: no SU_gradtex (25 uniforms); RenderEvent::Begin and ScopedRenderEvent take Scaleform::String by value (Kernel/SF_String.h:60-181).
//  String::DataDesc::Release is inline in the SDK (Kernel/SF_String.h:99-103) and calls AtomicOps<SInt32>::ExchangeAdd_NoSync (Kernel/SF_Atomic.h:171 raw Win32 impl, :713 AtomicOps wrapper);
//  it frees through the global heap pointer Scaleform_Memory_pGlobalHeap (Memory::Free, SF_Memory.h:~140; MemoryHeap virtual order SF_MemoryHeap.h:301-414). SetUniform/SetUniform0/SetMatrix as in Render_Shader.h:104-182.
//  Only device left: explicit template instantiation at the end (owner-approved 2026-12-05). Scaleform_Memory_pGlobalHeap name is ours.
//  DrawProcessedComplexMeshes: checkState/pmesh return precedes ScopedRenderEvent; no GetProfileFlag test; the fr setVertexArray call is after Finish at ShaderHAL slot 89 (setLinearStreamSource 91, setInstancedStreamSource 92, drawPrimitive 93, drawIndexedPrimitive 94, drawIndexedInstanced 95 in the game vtable); PrimitiveFill::IsSolid calls IsIndexAtMostTwo; RequiresBlend binds to the PDB name LocalPrimitiveFillData.
#include <d3d11_1.h>
#include <intrin.h>
bool IsIndexAtMostTwo(unsigned index);
namespace Scaleform {
typedef size_t              UPInt;
typedef unsigned short      UInt16;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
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

  void    RemoveNode()
  {
    pPrev->pNext = pNext;
    pNext->pPrev = pPrev;
    pPrev = reinterpret_cast<T*>(~UPInt(0));
    pNext = reinterpret_cast<T*>(~UPInt(0));
  }
};
template<class T, class B = T> class List
{
public:
  void PushFront(B* p)
  {
    p->pNext          =  Root.pNext;
    p->pPrev          = (B*)&Root;
    Root.pNext->pPrev =  p;
    Root.pNext        =  p;
  }
private:
  ListNode<B> Root;
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
  struct AllocInfo;
  struct LimitHandler;
  struct SysAllocPaged;
  virtual ~MemoryHeap() ;
  virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
  virtual void DestroyArena(UPInt arena) = 0;
  virtual bool ArenaIsEmpty(UPInt arena) = 0;
  virtual MemoryHeap* CreateHeap(const char* name, UPInt minGranularity, UPInt limit) = 0;
  virtual void    SetLimitHandler(LimitHandler* handler) = 0;
  virtual void    SetLimit(UPInt newLimit) = 0;
  virtual void    AddRef() = 0;
  virtual void    Release() = 0;
  virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
  virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
  virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
  virtual void    Free(void* ptr) = 0;
protected:
public:
protected:
};
}
namespace Scaleform {
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
class Memory
{
public:
  static void __stdcall Free(void *p)           { Scaleform_Memory_pGlobalHeap->Free(p); }
};
template<int Stat>
class NewOverrideBase
{
public:
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
  volatile int    RefCount;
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
public:
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
public:
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
public:
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
public:
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
public:
};
template<class C>
class Ptr
{
protected:
  C   *pObject;
public:
  __forceinline C* operator -> ()  const        { return pObject; }
  C* GetPtr() const { return pObject; }
  operator C* () const { return pObject; }
  const Ptr<C>& operator = (C *psrc)
  {
    if (psrc) psrc->AddRef();
    if (pObject) pObject->Release();
    pObject = psrc;
    return *this;
  }
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
public:
};
template<class T>
class ConstructorMov
{
public:
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
template<int MinCapacity=0, int Granularity=4, bool NeverShrink=false>
struct ArrayConstPolicy
{
private:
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
protected:
  ArrayData   Data;
};
struct ArrayDefaultPolicy
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
public:
  const T& operator[](UPInt index) const { return this->Data.Data[index]; }
};
}
namespace Scaleform {
typedef void* ThreadId;
}
namespace Scaleform {
// Reduced framework: the game's ListAllocBase layout is 40 bytes; the member using it is never accessed here.
template<class T, int PageSize=127, int SID=Stat_Default_Mem>
class ListAllocLH_POD
{
  char pad_000[40];
public:
};
}
namespace Scaleform { namespace Render {
template <class T>
class Size
{
public:
};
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
  inline T Width() const     { return x2-x1; }
  inline T Height() const    { return y2-y1; }
};
typedef Rect<float>  RectF;
}}
namespace Scaleform { namespace Render {
class Color
{
public:
  struct Rgb32
  {
    UByte   Blue;
    UByte   Green;
    UByte   Red;
    UByte   Alpha;
  };
  union
  {
    Rgb32   Channels;
    UInt32  Raw;
  };
  inline Color(const Color &c)                                              { SetColor(c); }
  inline Color(UInt32 raw32)                                                ;
  inline void            SetColor(const Color &c)                            { Raw = c.Raw; }
  inline UByte           GetAlpha() const        { return Channels.Alpha; }
  inline UByte           GetRed  () const        { return Channels.Red;  }
  inline UByte           GetGreen() const        { return Channels.Green; }
  inline UByte           GetBlue () const        { return Channels.Blue; }
};
inline Color::Color(UInt32 raw32) { Raw = raw32; }
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
public:
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
public:
  inline Matrix2x4(const Matrix2x4 &m0, const Matrix2x4 &m1) { SetToAppend(m0, m1); }
  inline Matrix2x4(T v0_Sx, T v1_ShX, T v2_Tx, T v3_Shy, T v4_Sy, T v5_Ty);
  inline void        SetMatrix(T v0_Sx, T v1_ShX, T v2_Tx, T v3_Shy, T v4_Sy, T v5_Ty);
  void     SetToAppend(const Matrix2x4& m0, const Matrix2x4& m1);
private:
};
template<typename T>
inline Matrix2x4<T>::Matrix2x4(T v0, T v1, T v2, T v3, T v4, T v5)
{
  SetMatrix(v0,v1,v2,v3,v4,v5);
}
template<typename T>
inline void    Matrix2x4<T>::SetMatrix(T v0_Sx, T v1_ShX, T v2_Tx, T v3_Shy, T v4_Sy, T v5_Ty)
{
  M[0][0] = v0_Sx;
  M[0][1] = v1_ShX;
  M[0][2] = 0;
  M[0][3] = v2_Tx;
  M[1][0] = v3_Shy;
  M[1][1] = v4_Sy;
  M[1][2] = 0;
  M[1][3] = v5_Ty;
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
struct VertexElement
{
};
struct VertexFormat
{
};
}}
namespace Scaleform { namespace Render {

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
// Reduced framework: the game's MultiKeyCollection layout here is two 16-byte page buffers; never accessed by this function.
template<class KeyElement, class T,
int KeyPageCount = 8, int ValuePageCount = 8>
class MultiKeyCollection
{
  char pad_000[32];
public:
};
}}
namespace Scaleform {
// Reduced framework: HashLH and its bases are empty in the reduced text; the member using it is never accessed here.
template<class C, class U>
class HashLH
{
public:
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
  template <typename T>
  class Matrix3x4Data;
  template <typename T>
  class Matrix3x4;
  typedef Matrix3x4<float> Matrix3F;
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix4x4Data;
template <typename T>
class Matrix4x4;
typedef Matrix4x4<float>    Matrix4F;
}}
namespace Scaleform { namespace Render {
class Cxform
{
public:
  __declspec(align(16)) float   M[2][4];

  bool    operator == (const Cxform& x) const;
  bool    RequiresBlend() const
  {
    return M[0][3] < 1.0f;
  }
};
extern const Cxform Scaleform_Render_Cxform_Identity;
}}
namespace Scaleform { namespace Render {
namespace MatrixPoolImpl {
  class HMatrix;
}
  using MatrixPoolImpl::HMatrix;
}}
namespace Scaleform { namespace Render {
class TextureManager;
class HAL;
class ThreadCommandQueue
{
public:
};
}}
namespace Scaleform { namespace Render {
typedef Size<UInt32> ImageSize;
class Image;
class Texture : public RefCountBase<Texture, StatRender_TextureManager_Mem>, public ListNode<Texture>
{
  unsigned char pad_020[0x1d];
  UByte         StageCount;
public:
  UByte GetTextureStageCount() const { return StageCount; }
protected:
public:
};
class Image;
}}
namespace Scaleform { namespace Render {
class Viewport
{
public:
  int      BufferWidth, BufferHeight;
  int      Left, Top;
  int      Width, Height;
  int      ScissorLeft,  ScissorTop;
  int      ScissorWidth, ScissorHeight;
  unsigned Flags;
};
}}
namespace Scaleform { namespace Render {
class StateData;
class State;
}}
namespace Scaleform { namespace Render {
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
class UserDataState
{
public:
  struct Data;
};
}}
namespace Scaleform { namespace Render {
class RenderBuffer;
class RenderTarget;
class RenderBufferManager;
}}
namespace Scaleform { namespace Render {
class FenceImpl;
class RenderSync;
class Fence
{
public:
  void AddRef() { RefCount++; }
  void Release();
private:
  union
  {
    FenceImpl* Data;
    RenderSync*  RSContext;
  };
  UInt16 RefCount;
  UInt8  HasData;
};
class RenderSync
{
public:
  Fence* InsertFence();
};
}}
namespace Scaleform { namespace Render {
class DrawableImage;
struct DICommand;
}}
namespace Scaleform { namespace Render {
class Renderer2DImpl;
struct MeshStagingNode : public ListNode<MeshStagingNode>
{
};
class MeshBase : public RefCountBase<MeshBase, StatRender_MeshCacheMgmt_Mem>, public MeshStagingNode
{
public:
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
enum PrimitiveFillFlags
{
  FF_Multiply     = 0x01,
  FF_Invert       = 0x02,
  FF_AlphaWrite   = 0x04,
  FF_Cxform       = 0x08,
  FF_3DProjection = 0x10,
  FF_Blending     = 0x20,
  FF_BlendMask    = FF_Multiply | FF_Invert,
};
struct ImageFillMode
{
  UByte Fill;
  ImageFillMode() : Fill(0) { }
  ImageFillMode(const ImageFillMode& s) : Fill(s.Fill) { }
  void operator = (const ImageFillMode& s) { Fill = s.Fill; }
};
class PrimitiveFill;
}}
struct LocalPrimitiveFillData
{
  Scaleform::Render::PrimitiveFillType Type;
  Scaleform::Render::Color             SolidColor;
  Scaleform::Render::ImageFillMode     FillModes[2];
  unsigned char                        pad_00a[6];
  Scaleform::Ptr<Scaleform::Render::Texture> Textures[2];
  const Scaleform::Render::VertexFormat* pFormat;

  Scaleform::UByte   GetTextureCount() const
  {
    if (Type >= Scaleform::Render::PrimFill_Texture)
      return (Type == Scaleform::Render::PrimFill_2Texture || Type == Scaleform::Render::PrimFill_2Texture_EAlpha) ? 2 : 1;
    return 0;
  }
  bool RequiresBlend() const;
};
namespace Scaleform { namespace Render {
typedef ::LocalPrimitiveFillData PrimitiveFillData;
class PrimitiveFill : public RefCountBaseNTS<PrimitiveFill, StatRender_TreeCache_Mem>
{
protected:
  const LocalPrimitiveFillData Data;
public:
  PrimitiveFillType   GetType() const                     { return Data.Type; }
  Color               GetSolidColor() const               { return Data.SolidColor; }
  Texture*            GetTexture(unsigned index = 0) const    { return Data.Textures[index].GetPtr(); }
  ImageFillMode       GetFillMode(unsigned index = 0) const   { return Data.FillModes[index]; }
  UByte               GetTextureCount() const             { return Data.GetTextureCount(); }
  bool                RequiresBlend() const               { return Data.RequiresBlend(); }
  static bool         IsSolid(PrimitiveFillType type)     { return IsIndexAtMostTwo(type); }
  static bool         HasTexture(PrimitiveFillType type);
};
class CacheBase
{
public:
  virtual ~CacheBase();
  virtual void UnlockBuffers() = 0;
};
enum CacheType
{
  Cache_Mesh  = 0,
  Cache_Glyph = 1,
  Cache_Count
};
class RQCacheInterface
{
public:
private:
  CacheBase*  pCaches[Cache_Count];
  unsigned    LockFlags;
};
class RenderQueueItem;
class Primitive;
class PrimitiveBatch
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
protected:
public:
};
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
class MeshCacheListSet;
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
  MeshType        Type;
  List<MeshCacheItem> PrimitiveBatches;
  unsigned        HashKey;
  unsigned        MeshCount;
  MeshBase**      pMeshes;
  UPInt           AllocSize;
  unsigned        VertexCount;
  unsigned        IndexCount;
  Ptr<Fence>      GPUFence;
  void            MoveToCacheListFront(MeshCacheListType list);
};
class MeshCacheListSet
{
  struct ListSlot : public List<MeshCacheItem>
  {
    UPInt Size;
  };
  void*      pCache;
  ListSlot   Slots[MCL_ItemCount];
public:
  void    PushFront(MeshCacheListType type, MeshCacheItem* p)
  {
    p->ListType = type;
    Slots[type].PushFront(p);
    Slots[type].Size += p->AllocSize;
  }
  void    RemoveNode(MeshCacheItem* p)
  {
    p->RemoveNode();
    Slots[p->ListType].Size -= p->AllocSize;
  }
};
inline void MeshCacheItem::MoveToCacheListFront(MeshCacheListType list)
{
  pCacheList->RemoveNode(this);
  pCacheList->PushFront(list, this);
}
class ComplexMesh : public MeshBase
{
public:
  struct FillRecord
  {
    Ptr<PrimitiveFill>  pFill;
    const VertexFormat* pFormats[2];
    unsigned            IndexOffset;
    unsigned            IndexCount;
    UPInt               VertexByteOffset;
    unsigned            VertexCount;
    unsigned            FillMatrixIndex[2];
    unsigned            MergeFlags;
  };
  const FillRecord* GetFillRecords() const   { return FillRecordsData; }
  unsigned          GetFillRecordCount() const { return FillRecordsSize; }
  const Matrix2F*   GetFillMatrixCache() const { return FillMatrixCacheData; }
  MeshCacheItem*    GetCacheItem() const       { return pCacheMeshItem; }
  const Matrix2F&   GetVertexMatrix() const    { return VertexMatrix; }
private:
  unsigned char     pad_020[0x98];
  MeshCacheItem*    pCacheMeshItem;
  bool              AllocTooBig;
  unsigned char     pad_0c1[0x0f];
  Matrix2F          VertexMatrix;
  const FillRecord* FillRecordsData;
  unsigned          FillRecordsSize;
  unsigned char     pad_0fc[0x0c];
  const Matrix2F*   FillMatrixCacheData;
};
class MaskPrimitive;
extern const unsigned char Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[];
extern const unsigned char Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable_0_Offsets_4[];
namespace MatrixPoolImpl {
class DataHeader;
struct EntryHandle
{
  union
  {
    DataHeader*  pHeader;
    EntryHandle* pNext;
  };
  Matrix2F* GetMatrixPtr();
  Cxform*   GetCxformPtr();
  bool      FormatHasElement(int index) const;
};
class DataHeader
{
public:
  EntryHandle* pHandle;
  UInt32       RefCount;
  short        DataPageOffset;
  UByte        UnitSize;
  UByte        Format;
  Matrix2F*    GetMatrixPtr()
  {
    return (Matrix2F*)((this + 16) + Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable_0_Offsets_4[(Format & 15) * 5] * 16);
  }
  Cxform*    GetCxformPtr()
  {
    return (Cxform*)(((UByte*)this + 16) + Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[(Format & 15) * 5] * 16);
  }
  bool FormatHasElement(int index)
  {
    return (Format & (1 << index)) != 0;
  }
};
inline Matrix2F* EntryHandle::GetMatrixPtr() { return pHeader->GetMatrixPtr(); }
inline Cxform*   EntryHandle::GetCxformPtr()        { return pHeader->GetCxformPtr(); }
inline bool      EntryHandle::FormatHasElement(int index) const { return pHeader->FormatHasElement(index); }
class HMatrix
{
  EntryHandle* pHandle;
public:
  const Matrix2F& GetMatrix2D() const { return *pHandle->GetMatrixPtr(); }
  const Cxform&   GetCxform() const
  {
    if (!pHandle->FormatHasElement(0))
      return Scaleform_Render_Cxform_Identity;
    return *pHandle->GetCxformPtr();
  }
  bool Has3D() const { return (pHandle->pHeader->Format & (1 << 4)) != 0; }
};
}
using MatrixPoolImpl::HMatrix;
class CacheablePrimitive;
class FilterPrimitive;
class BlendPrimitive;
}}
namespace Scaleform { namespace Render {
class BundleIterator;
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
  virtual ~MeshCacheConfig();
  virtual bool    SetParams(const MeshCacheParams& params) = 0;
  virtual const MeshCacheParams& GetParams() const = 0;
  virtual void    ClearCache() = 0;
};
}}
namespace Scaleform { namespace Render {
class MeshCache : public CacheBase, public MeshCacheConfig
{
public:
  enum QueueMode
  {
    QM_WaitForFences,
    QM_ExtendLocks
  };
protected:
};
}}
namespace Scaleform { namespace Render {
class RenderQueue
{
  unsigned          QueueSize;
  RenderQueueItem*  pQueue;
  unsigned          QueueHead, QueueTail;
  bool              HeadReserved;
public:
  class Iterator
  {
    RenderQueue *pQueue;
    unsigned    QueuePos;
  public:
  };
};
class RenderQueueProcessor
{
public:
  enum QueueProcessFilter
  {
    QPF_All,
    QPF_CacheableOnly,
  };
private:
  HAL*                    pHAL;
  RQCacheInterface        Caches;
  RenderQueue&            Queue;
  MeshCache::QueueMode    QueueMode;
	QueueProcessFilter      QueuePrepareFilter;
	QueueProcessFilter      QueueEmitFilter;
  RenderQueue::Iterator   CurrentItem;
  union {
    UByte           PrepareItemBufferBytes[sizeof(void*) * 24];
  };
  union {
    UByte         EmitItemBufferBytes[sizeof(void*) * 8];
  };
};
}}
namespace Scaleform { namespace Render {
enum EventType
{
  Event_InitHAL,
  Event_Frame,
  Event_Scene,
  Event_BeginScene,
  Event_Display,
  Event_Clear,
  Event_Mask,
  Event_PopMask,
  Event_MaskClear,
  Event_DrawPrimitive,
  Event_DrawComplex,
  Event_RenderTarget,
  Event_Filter,
  Event_ApplyBlend,
  Event_ApplyDepthStencil,
  Event_DrawableImage,
  Event_DICxform,
  Event_DICompare,
  Event_DICopyPixels,
  Event_DIMerge,
  Event_DIPaletteMap,
  Event_DIThreshold,
  Event_DICopyback,
  Event_Count
};
}}
namespace Scaleform {
typedef int SInt32;
struct AtomicOpsRaw_4ByteImpl
{
  typedef LONG T;
  typedef volatile T* InterlockTPtr;
  inline static T     ExchangeAdd_NoSync(volatile T* p, T val)         { return InterlockedExchangeAdd((InterlockTPtr)p, val); }
};
template<int size>
struct AtomicOpsRaw { };
template<>
struct AtomicOpsRaw<4> : public AtomicOpsRaw_4ByteImpl { };
template<class C>
class AtomicOps
{
  typedef AtomicOpsRaw<sizeof(C)>       Ops;
  typedef typename Ops::T               T;
  typedef volatile typename Ops::T*     PT;
  union C2T_union { C c; T t; };
public:
  inline static C     ExchangeAdd_NoSync(volatile C* p, C val)        { C2T_union u; u.c = val; u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t); return u.c; }
};
}
namespace Scaleform {
class String
{
protected:
  struct DataDesc
  {
    UPInt   Size;
    volatile SInt32 RefCount;
    void    Release()
    {
      if ((AtomicOps<SInt32>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
        Memory::Free(this);
    }
  };
  union {
    DataDesc* pData;
  };
  typedef union {
    DataDesc* pData;
    UPInt     HeapTypeBits;
  } DataDescUnion;
  inline DataDesc*   GetData() const
  {
    DataDescUnion u;
    u.pData    = pData;
    u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)3);
    return u.pData;
  }
public:
  String(const char* data);
  String(const String& src);
  ~String()
  {
    GetData()->Release();
  }
};
}
namespace Scaleform { namespace Render {
class RenderEvent
{
public:
  virtual ~RenderEvent()                 ;
  virtual bool GetListenerStatus() const ;
  virtual void Begin( String eventName );
  virtual void End()            ;
};
class ScopedRenderEvent
{
public:
  ScopedRenderEvent(RenderEvent& evt, String eventName, bool trigger = true) : EventObj(evt)
  {
    if ( trigger )
      EventObj.Begin(eventName);
  }
  ~ScopedRenderEvent()
  {
    EventObj.End();
  }
private:
  RenderEvent& EventObj;
};
}}
namespace Scaleform { namespace Render {
enum DrawModeType
{
  DrawMode_Fill,
  DrawMode_Mask,
  DrawMode_CachedPrim,
  DrawMode_Clear,
  DrawMode_Count
};
enum ProfilerUniform
{
  ProfileUniform_TextureSize,
  ProfileUniform_TextureMips
};
enum ProfilerModes
{
  Profile_None,
  Profile_Overdraw,
  Profile_Batch,
  Profile_Blending,
  Profile_TextureDensity,
  Profile_Count,
  Profile_All = 0xFFFFFFFF,
};
class ProfileModifier : public NewOverrideBase<StatRender_Mem>
{
public:
  virtual BlendMode           GetBlendMode(DrawModeType, BlendMode mode) const                     ;
protected:
  unsigned FillFlags;
};
class ProfileViews : public NewOverrideBase<StatRender_Mem>
{
public:
  virtual ~ProfileViews()
  ;
  ProfilerModes        GetProfileMode() const                        { return Profile_None; }
  virtual DrawModeType GetDrawMode() const                           ;
  virtual void         SetDrawMode(DrawModeType mode)                ;
  virtual bool         IsFilterCachingEnabled() const                ;
  virtual bool         IsBlendCachingEnabled() const                 ;
  virtual const ProfileModifier&  GetCurrentProfileModifier() const                       ;
  virtual ProfileModifier&        GetCurrentProfileModifier()                             ;
  virtual Color                   GetClearColor(Color c) const                   ;
  virtual BlendMode               GetBlendMode(BlendMode mode) const             ;
  virtual PrimitiveFillType       GetFillType(PrimitiveFillType fill) const      ;
  virtual Color                   GetColor(Color color) const                    ;
  virtual bool                    IsCxformChanged() const                        ;
  virtual Cxform                  GetCxform(const Cxform& cx) const              ;
  virtual void                    SetFillFlags(unsigned flags)                   ;
  virtual void                    SetBatch(HAL* phal, ComplexMesh* prim, unsigned index) ;
protected:
  ProfileModifier         PMDefault;
};
}}
namespace Scaleform { namespace Render {
enum DisplayPass
{
  Display_Prepass =   0x0001,
  Display_Final   =   0x0002,
  Display_All     =   0x0003
};
}}
namespace Scaleform { namespace Render {
typedef Matrix2F Matrix;
enum StereoDisplay
{
  StereoCenter,
  StereoLeft,
  StereoRight
};
struct StereoParams
{
};
class StereoImplBase;
class MatrixState;
class HALNotify;
struct HALInitParams;
class BeginDisplayData;
class HAL : public RefCountBase<HAL, StatRender_Mem>
{
public:
  struct Stats
  {
    unsigned Primitives;
    unsigned Meshes;
    unsigned Triangles;
    unsigned Masks;
    unsigned RTChanges;
    unsigned Filters;
  };
protected:
  virtual bool initHAL(const HALInitParams& params);
  virtual void initMatrices();
  virtual bool shutdownHAL();
public:
  virtual bool        IsInitialized() const ;
  virtual bool        BeginFrame();
  virtual void        EndFrame();
  virtual void        FinishFrame();
  virtual void        Flush();
  virtual bool        BeginScene();
  virtual bool        EndScene();
  virtual void        beginDisplay(BeginDisplayData* data);
  virtual void        endDisplay();
  virtual void        SetUserMatrix(const Matrix& m) ;
  virtual void        SetUserMatrix(const Matrix2F& user, const Matrix2F& user3D) ;
  virtual void        CalcHWViewMatrix(unsigned vpFlags, Matrix* pmatrix, const Rect<int>& viewRect, int dx, int dy);
  virtual Matrix2F    GetOrientationMatrix() const ;
  virtual void        updateViewport() = 0;
  virtual void        clearSolidRectangle(const Rect<int>& r, Color color, bool blend) = 0;
  virtual RenderBufferManager* GetRenderBufferManager() const ;
  virtual RenderTarget* GetDefaultRenderTarget();
  virtual RenderTarget* CreateRenderTarget(Texture* texture, bool needsStencil) = 0;
  virtual RenderTarget* CreateTempRenderTarget(const ImageSize& size, bool needsStencil) = 0;
  virtual bool    SetRenderTarget(RenderTarget* target, bool setState = 1) = 0;
  virtual void    PushRenderTarget(const RectF& frameRect, RenderTarget* prt, unsigned flags = 0, Color clearColor = 0) = 0;
  virtual void    PopRenderTarget(unsigned flags = 0) = 0;
  virtual bool    createDefaultRenderBuffer() = 0;
  virtual void    destroyRenderBuffers();
  virtual PrimitiveFill*  CreatePrimitiveFill(const PrimitiveFillData& data);
  virtual bool        IsPrepassRequired() const ;
  virtual void        SetDisplayPass(DisplayPass pass) ;
  virtual DisplayPass GetDisplayPass() const ;
  virtual void        DrawBundleEntries(BundleIterator ibundles, Renderer2DImpl* r2d);
  virtual void        Draw(const RenderQueueItem& item);
  virtual void        DrawProcessedPrimitive(Primitive* pprimitive,
                       PrimitiveBatch* pstart, PrimitiveBatch *pend) = 0;
  virtual void        DrawProcessedComplexMeshes(ComplexMesh* p,
                         const StrideArray<HMatrix> &matrices) = 0;
  virtual void        PushMask_BeginSubmit(MaskPrimitive* primitive);
  virtual void        EndMaskSubmit();
  virtual void        PopMask();
  struct HALBlendState
  {
    BlendMode Mode;
    bool      SourceAc;
  };
  virtual void          PushBlendMode(BlendPrimitive* prim);
  virtual void          PopBlendMode();
  virtual void          applyBlendModeEnable(bool enabled);
protected:
  virtual void          applyBlendModeImpl(BlendMode mode, bool sourceAc = false, bool forceAc = false) = 0;
  virtual void          applyBlendModeEnableImpl(bool enabled) ;
  virtual bool          shouldRenderTargetBlend(const BlendPrimitive*) const ;
public:
  enum DepthStencilMode
  {
    DepthStencil_Invalid,
    DepthStencil_Disabled,
    DepthStencil_StencilClear,
    DepthStencil_StencilClearHigher,
    DepthStencil_StencilIncrementEqual,
    DepthStencil_StencilTestLessEqual,
    DepthStencil_DepthWrite,
    DepthStencil_DepthTestEqual,
    DepthStencil_Count
  };
  enum RasterModeType
  {
    RasterMode_Solid,
    RasterMode_Wireframe,
    RasterMode_Point,
    RasterMode_Count,
    RasterMode_Default = RasterMode_Solid
  };
  virtual bool IsRasterModeSupported(RasterModeType mode) const   ;
public:
  virtual void        PrepareCacheable(CacheablePrimitive*, bool unprepare);
  struct FilterStackEntry;
  virtual void        PushFilters(FilterPrimitive*);
  virtual void        PopFilters();
  virtual void        drawUncachedFilter(const FilterStackEntry&)  ;
  virtual void        drawCachedFilter(FilterPrimitive*)           ;
  virtual unsigned    DrawableCommandGetFlags(const DICommand* pcmd) const;
  virtual void        DrawableCxform( Texture** tex, const Matrix2F* texgen, const Cxform* cx)
            ;
  virtual void        DrawableCompare( Texture** tex, const Matrix2F* texgen)
            ;
  virtual void        DrawableCopyChannel( Texture** tex, const Matrix2F* texgen, const Matrix4F* cxmul )
            ;
  virtual void        DrawableMerge( Texture** tex, const Matrix2F* texgen, const Matrix4F* cxmul )
            ;
  virtual void        DrawableCopyPixels( Texture** tex, const Matrix2F* texgen, const Matrix2F& mvp,
                      bool mergeAlpha, bool destAlpha )
            ;
  virtual void        DrawablePaletteMap( Texture** tex, const Matrix2F* texgen, const Matrix2F& mvp,
                      unsigned channelMask, const UInt32* values)
            ;
  virtual void        DrawableCopyback( Render::Texture* tex, const Matrix2F& mvp, const Matrix2F& texgen, unsigned flagMask = 0xFFFFFFFF )
            ;
  virtual void        GetStats(Stats* pstats, bool clear = true);
  virtual RenderEvent& GetEvent(EventType);
  virtual TextureManager*           GetTextureManager() const = 0;
  virtual class MeshCache&          GetMeshCache() = 0;
  virtual RQCacheInterface&         GetRQCacheInterface() ;
  virtual RenderQueueProcessor&     GetRQProcessor()      ;
  virtual RenderSync*               GetRenderSync() ;
  virtual void     MapVertexFormat(PrimitiveFillType fill, const VertexFormat* sourceFormat,
                  const VertexFormat** single,
                  const VertexFormat** batch, const VertexFormat** instanced, unsigned meshType) = 0;
  virtual unsigned GetMaximumBatchCount(Primitive* prim) = 0;
  virtual void SetStereoImpl(StereoImplBase* simpl)
  ;
  virtual void SetStereoParams(StereoParams sParams)
  ;
  virtual void SetStereoDisplay(StereoDisplay sDisplay, bool setstate = 0)
  ;
  virtual float GetViewportScaling() const ;
  virtual void PushUserData(const UserDataState::Data* data);
  virtual void PopUserData();
protected:
public:
  virtual bool shouldRenderFilters(const FilterPrimitive*) const ;
public:
  enum HALStateFlags
  {
    HS_ModeSet          = 0x00001,
    HS_InFrame          = 0x00002,
    HS_InScene          = 0x00004,
    HS_InDisplay        = 0x00008,
    HS_InRenderTarget   = 0x00010,
    HS_ViewValid        = 0x00020,
    HS_DrawingMask      = 0x00040,
    HS_DrawingFilter    = 0x00080,
    HS_InCachedFilter   = 0x00100,
    HS_InCachedBlend    = 0x00200,
    HS_SceneInDisplay   = 0x00400,
    HS_BlendTarget      = 0x00800,
    HS_InCachedTarget   = HS_InCachedFilter | HS_InCachedBlend,
    HS_DeviceValid      = 0x01000,
    HS_ReadyForReset    = 0x02000,
  };
protected:
  // HAL::checkState_EmitWarnings (Render_HAL.h:714) has no entry in the shared symbol map at 0x142336020.
  void                  checkState_EmitWarnings(unsigned stateFlags, const char* funcName);
  bool                  checkState(unsigned stateFlags, const char* funcName)
  {
    if ((HALState & stateFlags) != stateFlags)
    {
      checkState_EmitWarnings(stateFlags, funcName);
      return false;
    }
    return true;
  }
public:
 protected:
  virtual void          vf_075();
  virtual void vf_076();
  virtual void vf_077();
  virtual void vf_078();
  virtual void vf_079();
  virtual void vf_080();
  virtual void vf_081();
  virtual void vf_082();
  virtual void vf_083();
  virtual void drawScreenQuad() = 0;
  virtual void profilerApplyUniform(ProfilerUniform uniform, unsigned components, float* values);
  virtual void profilerDrawCacheablePrimArea(const CacheablePrimitive* prim);
  unsigned                 HALState;
  DisplayPass              CurrentPass;
  List<HALNotify>          NotifyList;
  Ptr<MatrixState>         Matrices;
  ProfileViews             Profiler;
  Stats                    AccumulatedStats;
  UInt32                   VMCFlags;
  UInt32                   FillFlags;
  ThreadId                 RenderThreadID;
  MemoryHeap*              pHeap;
  ThreadCommandQueue*      pRTCommandQueue;
  RenderQueue              Queue;
  Ptr<RenderBufferManager> pRenderBufferManager;
  RenderQueueProcessor     QueueProcessor;
  typedef ArrayConstPolicy<0, 8, true> NeverShrinkPolicy;
  typedef ArrayLH<Matrix3F, Stat_Default_Mem, NeverShrinkPolicy> ViewMatrix3DStackType;
  ViewMatrix3DStackType ViewMatrix3DStack;
  typedef ArrayLH<Matrix4F, Stat_Default_Mem, NeverShrinkPolicy> ProjectionMatrix3DStackType;
  ProjectionMatrix3DStackType ProjectionMatrix3DStack;
  HALBlendState CurrentBlendState;
  DepthStencilMode            CurrentDepthStencilState;
  unsigned                    CurrentStencilRef;
  bool                        StencilChecked;
  RasterModeType NextSceneRasterMode;
  RasterModeType CurrentSceneRasterMode;
public:
  struct BlendStackEntry
  {
  };
  typedef ArrayLH<BlendStackEntry, Stat_Default_Mem, NeverShrinkPolicy> BlendStackType;
  BlendStackType  BlendModeStack;
  struct MaskStackEntry
  {
  };
  typedef ArrayLH<MaskStackEntry, Stat_Default_Mem, NeverShrinkPolicy> MaskStackType;
  MaskStackType   MaskStack;
  unsigned        MaskStackTop;
  struct RenderTargetEntry
  {
  };
  typedef ArrayLH<RenderTargetEntry, Stat_Default_Mem, NeverShrinkPolicy> RenderTargetStackType;
  RenderTargetStackType RenderTargetStack;
  typedef ArrayLH<FilterStackEntry, Stat_Default_Mem, NeverShrinkPolicy> FilterStackType;
  FilterStackType FilterStack;
  int CacheableIndex;
  typedef ListAllocLH_POD<BeginDisplayData> BeginDisplayDataType;
  BeginDisplayDataType BeginDisplayDataList;
  typedef ArrayLH<const UserDataState::Data*, Stat_Default_Mem, NeverShrinkPolicy> UserDataStackType;
  UserDataStackType UserDataStack;
  Viewport                 VP;
  Rect<int>                ViewRect;
};
}}
namespace Scaleform { namespace Render { namespace D3D1x {
struct Uniform
{
  enum UniformType
  {
    SU_alphatex,
    SU_boundColor,
    SU_compx,
    SU_compy,
    SU_cxadd,
    SU_cxmul,
    SU_cxmul1,
    SU_dsttex,
    SU_fsize,
    SU_mapScale,
    SU_maptex,
    SU_mipLevels,
    SU_mvp,
    SU_offset,
    SU_scale,
    SU_scolor,
    SU_scolor2,
    SU_srctex,
    SU_srctexscale,
    SU_tex,
    SU_texgen,
    SU_texscale,
    SU_textureDims,
    SU_vfmuniforms,
    SU_vfuniforms,
    SU_Count,
    SU_VertexSize = 1036,
    SU_FragSize = 52,
    SU_GeometrySize = 0,
    SU_HullSize = 0,
    SU_DomainSize = 0,
    SU_ComputeSize = 0,
    SU_TotalSize = SU_VertexSize + SU_FragSize + SU_GeometrySize + SU_HullSize + SU_DomainSize + SU_ComputeSize,
  };
};
struct UniformVar
{
  short         Location;
  short         ShadowOffset;
  unsigned char ElementSize;
  short         Size;
  unsigned char ElementCount;
  unsigned char BatchSize;
};
struct BatchVar
{
  signed char   Array;
  signed char   Offset;
  unsigned char Size;
};
struct ShaderDesc
{
  enum ShaderVersion
  {
    ShaderVersion_D3D1xFL91,
    ShaderVersion_D3D1xFL93,
    ShaderVersion_D3D1xFL10X,
    ShaderVersion_D3D1xFL11X,
    ShaderVersion_Count,
    ShaderVersion_Default = ShaderVersion_D3D1xFL91
  };
  enum ShaderType
  {
    ST_None = 0,
    ST_base_Batch = 2,
    ST_base_Instanced = 4,
    ST_base_Position3d = 8,
    ST_base_Cxform = 16,
    ST_base_CxformAc = 256,
    ST_base_Mul = 1,
    ST_base_Inv = 64,
    ST_base_TexDensity = 128,
    ST_TexTG = 1,
    ST_TexTGEAlpha = 33,
    ST_TexTGTexTG = 513,
    ST_TexTGTexTGEAlpha = 545,
    ST_TexTGVertex = 1025,
    ST_TexTGVertexEAlpha = 1057,
    ST_Vertex = 65537,
    ST_VertexEAlpha = 65569,
    ST_Solid = 131072,
    ST_Text = 133120,
    ST_TexUV = 135168
  };
};
struct VertexShaderDesc
{
  enum ShaderIndex
  {
    VSI_Count = 507
  };
  ShaderDesc::ShaderType      Type;
  ShaderDesc::ShaderVersion   Version;
  unsigned                    Flags;
  const BYTE *     pBinary;
  int              BinarySize;
  const UniformVar*          Uniforms;
  const BatchVar*            BatchUniforms;
};
struct FragShaderDesc
{
  enum ShaderIndex
  {
    FSI_Count = 1287
  };
  ShaderDesc::ShaderType      Type;
  ShaderDesc::ShaderVersion   Version;
  unsigned                    Flags;
  const BYTE *     pBinary;
  int              BinarySize;
  const UniformVar*          Uniforms;
  const BatchVar*            BatchUniforms;
};
}}}
namespace Scaleform { namespace Render {
template<typename Uniforms, typename Shader>
class ShaderInterfaceBase
{
protected:
  float    UniformData[Uniforms::SU_TotalSize];
  bool     UniformSet[Uniforms::SU_Count];
  Texture* Textures[4];
  bool     PrimitiveOpen;
public:
  void BeginPrimitive()
  {
    ((void)0);
    if (PrimitiveOpen)
      return;
    PrimitiveOpen = true;
  	memset(UniformSet, 0, sizeof(UniformSet));
    memset(Textures, 0, sizeof(Textures));
  }
  void SetUniform0(const Shader& sd, unsigned var, const float* v, unsigned n, unsigned index = 0, unsigned batch = 0)
  {
	    ((void)0); (batch);
    if (sd->pVDesc->Uniforms[var].Size)
    {
      ((void)0);
  	    memcpy(UniformData + sd->pVDesc->Uniforms[var].ShadowOffset +
         sd->pVDesc->Uniforms[var].ElementSize * index, v, n * sizeof(float));
    }
    if (sd->pFDesc->Uniforms[var].Size)
    {
      ((void)0);
      memcpy(UniformData + sd->pFDesc->Uniforms[var].ShadowOffset +
         sd->pFDesc->Uniforms[var].ElementSize * index, v, n * sizeof(float));
    }
	    UniformSet[var] = 1;
  }
  void SetUniform(const Shader& sd, unsigned var, const float* v, unsigned n, unsigned index = 0, unsigned batch = 0)
  {
    if (sd->pVDesc->BatchUniforms[var].Offset >= 0)
	    {
	        unsigned bvar = sd->pVDesc->BatchUniforms[var].Array;
	        SetUniform0(sd, sd->pVDesc->BatchUniforms[var].Array, v, n,
			    batch * sd->pVDesc->Uniforms[bvar].BatchSize + sd->pVDesc->BatchUniforms[var].Offset + index);
	    }
    else if (sd->pFDesc->BatchUniforms[var].Offset >= 0)
    {
      unsigned bvar = sd->pFDesc->BatchUniforms[var].Array;
      SetUniform0(sd, sd->pFDesc->BatchUniforms[var].Array, v, n,
        batch * sd->pFDesc->Uniforms[bvar].BatchSize + sd->pFDesc->BatchUniforms[var].Offset + index);
    }
	    else
	        SetUniform0(sd, var, v, n, index, batch);
  }
  __forceinline void SetColor(const Shader& sd, unsigned var, Color c, unsigned index = 0, unsigned batch = 0)
  {
    const float mult  = 1.0f / 255.0f;
    float rgba[4] =
    {
      c.GetRed() * mult,  c.GetGreen() * mult,
      c.GetBlue() * mult, c.GetAlpha() * mult
    };
    SetUniform(sd, var, rgba, 4, index, batch);
  }
  void SetMatrix(const Shader& sd, unsigned var, const Matrix2F &m, unsigned index = 0, unsigned batch = 0)
  {
    const float *rows = &m.M[0][0];
	    SetUniform(sd, var, rows, 8, index*2, batch);
  }
  void SetMatrix(const Shader& sd, unsigned var, const Matrix2F &m1, const HMatrix &m2, const MatrixState* Matrices, unsigned index = 0, unsigned batch = 0);
  void SetCxform(const Shader& sd, const Cxform & cx, unsigned index = 0, unsigned batch = 0)
  {
    const float (*rows)[4] = &cx.M[0];
    SetUniform(sd, Uniforms::SU_cxmul, rows[0], 4, index, batch);
    SetUniform(sd, Uniforms::SU_cxadd, rows[1], 4, index, batch);
  }
};
struct SourceFormatHash
{
};
struct ResultFormat
{
};
template<typename ShaderDesc, typename VShaderDesc,
    class Uniforms, class ShaderInterface, class NativeTexture>
class StaticShaderManager
{
public:
  typedef typename ShaderDesc::ShaderType         ShaderType;
  typedef typename ShaderInterface::Shader        Shader;
protected:
  MultiKeyCollection<VertexElement, VertexFormat, 32>    VFormats;
  ProfileViews*                                          Profiler;
public:
  virtual ~StaticShaderManager() ;
  ShaderType StaticShaderForFill (PrimitiveFillType fill, unsigned& fillflags, unsigned batchType)
  {
    unsigned shader = ShaderDesc::ST_None;
    switch (fill)
    {
    default:
    case PrimFill_None:
    case PrimFill_Mask:
    case PrimFill_SolidColor:
      shader = ShaderDesc::ST_Solid;
      fillflags &= ~FF_Cxform;
      break;
    case PrimFill_VColor:
      shader = ShaderDesc::ST_Vertex;
      break;
    case PrimFill_VColor_EAlpha:
      shader = ShaderDesc::ST_VertexEAlpha;
      break;
    case PrimFill_Texture:
      shader = ShaderDesc::ST_TexTG;
      break;
    case PrimFill_Texture_EAlpha:
      shader = ShaderDesc::ST_TexTGEAlpha;
      break;
    case PrimFill_Texture_VColor:
      shader = ShaderDesc::ST_TexTGVertex;
      break;
    case PrimFill_Texture_VColor_EAlpha:
      shader = ShaderDesc::ST_TexTGVertexEAlpha;
      break;
    case PrimFill_2Texture:
      shader = ShaderDesc::ST_TexTGTexTG;
      break;
    case PrimFill_2Texture_EAlpha:
      shader = ShaderDesc::ST_TexTGTexTGEAlpha;
      break;
    case PrimFill_UVTexture:
      shader = ShaderDesc::ST_TexUV;
      break;
    case PrimFill_UVTextureAlpha_VColor:
      shader = ShaderDesc::ST_Text;
      fillflags |= FF_Cxform;
      break;
    }
    if (Profiler->GetProfileMode() == Profile_TextureDensity)
    {
      if (PrimitiveFill::HasTexture(fill))
      {
        fillflags &= ~(FF_Cxform|FF_BlendMask);
        shader += ShaderDesc::ST_base_TexDensity;
      }
    }
    if (shader != ShaderDesc::ST_Text)
    {
      if ((fillflags & (FF_AlphaWrite|FF_Cxform)) == (FF_AlphaWrite|FF_Cxform))
        shader += ShaderDesc::ST_base_CxformAc;
      else if ((fillflags & FF_Cxform))
        shader += ShaderDesc::ST_base_Cxform;
    }
    switch(batchType)
    {
    case PrimitiveBatch::DP_Batch:
      shader += ShaderDesc::ST_base_Batch;
      break;
    case PrimitiveBatch::DP_Instanced:
      shader += ShaderDesc::ST_base_Instanced;
      break;
    default: break;
    }
    if (fillflags & FF_Multiply)
      shader += ShaderDesc::ST_base_Mul;
    if (fillflags & FF_Invert)
      shader += ShaderDesc::ST_base_Inv;
    if (fillflags & FF_3DProjection)
      shader += ShaderDesc::ST_base_Position3d;
    return (ShaderType)shader;
  }
  HashLH<SourceFormatHash, ResultFormat>  VertexFormatComputedHash;
  const Shader& SetFill(PrimitiveFillType fillType, unsigned& fillFlags, unsigned batchType, const VertexFormat* pvf, ShaderInterface* psi)
  {
    ShaderType shader = StaticShaderForFill(fillType, fillFlags, batchType);
    psi->SetStaticShader(shader, pvf);
    psi->BeginPrimitive();
    return psi->GetCurrentShaders();
  }
};
}}
namespace Scaleform { namespace Render { namespace D3D1x {
struct VertexShader
{
  const VertexShaderDesc*             pDesc;
  Ptr<ID3D11VertexShader>           pProg;
  int                                 UniformOffset[Uniform::SU_Count];
};
struct FragShader
{
  const FragShaderDesc*       pDesc;
  Ptr<ID3D11PixelShader>    pProg;
  UPInt                       Offset;
  int                         UniformOffset[Uniform::SU_Count];
};
struct ShaderPair
{
  const VertexShader*     pVS;
  const VertexShaderDesc* pVDesc;
  const FragShader*       pFS;
  const FragShaderDesc*   pFDesc;
  const VertexFormat*     pVFormat;
  const ShaderPair* operator->() const { return this; }
};
class Texture : public Render::Texture
{
public:
};
class ShaderInterface : public ShaderInterfaceBase<Uniform,ShaderPair>
{
  HAL*                            pHal;
  ShaderPair                      CurShaders;
  ID3D11VertexShader*           pLastVS;
  ID3D11PixelShader*            pLastFS;
  ID3D11InputLayout*            pLastDecl;
public:
  typedef const ShaderPair Shader;
  const Shader&       GetCurrentShaders() const { return CurShaders; }
  bool                SetStaticShader(ShaderDesc::ShaderType shader, const VertexFormat* pvf);
  void                Finish(unsigned meshCount);
  void                SetTexture(Shader, unsigned var, Render::Texture* ptexture, ImageFillMode fm, unsigned stage = 0);
};
class ShaderManager : public StaticShaderManager<ShaderDesc, VertexShaderDesc, Uniform, ShaderInterface, Texture>
{
public:
  bool HasInstancingSupport() const;
  typedef Uniform UniformType;
private:
  FragShader                      StaticFShaders[FragShaderDesc::FSI_Count];
  VertexShader                    StaticVShaders[VertexShaderDesc::VSI_Count];
  Ptr<ID3D11Device>             pDevice;
  ShaderDesc::ShaderVersion       ShaderModel;
};
}}}
namespace Scaleform { namespace Alg {
template<class T>
inline T Min(T a, T b) { return a < b ? a : b; }
}}
namespace Scaleform { namespace Render {
class MeshCacheItem;
template <class ShaderManagerType, class ShaderInterfaceType>
class ShaderHAL : public HAL
{
public:
  typename ShaderManagerType::Shader Shader;
  ShaderManagerType            SManager;
  ShaderInterfaceType          ShaderData;
  virtual void DrawProcessedComplexMeshes(ComplexMesh* p, const StrideArray<HMatrix> &matrices);
protected:
  virtual void setBatchUnitSquareVertexStream() = 0;
  virtual void setBatchUnitSquareVertexStreamPerDraw() { }
  virtual UPInt setVertexArray(PrimitiveBatch* pbatch, MeshCacheItem* pmesh) = 0;
  virtual UPInt setVertexArray(const ComplexMesh::FillRecord& fr, unsigned formatIndex, MeshCacheItem* pmesh) = 0;
  virtual void setLinearStreamSource(PrimitiveBatch::BatchType batchType) { }
  virtual void setInstancedStreamSource(UPInt instances, UPInt indexCount) { }
  virtual void drawPrimitive(unsigned indexCount, unsigned meshCount) = 0;
  virtual void drawIndexedPrimitive(unsigned indexCount, unsigned vertexCount, unsigned meshCount, UPInt indexPtr, UPInt vertexOffset) = 0;
  virtual void drawIndexedInstanced(unsigned indexCount, unsigned vertexCount, unsigned meshCount, UPInt indexPtr, UPInt vertexOffset) = 0;
  virtual void clearSolidRectangle(const Rect<int>& r, Color color, bool blend);
  virtual void profilerDrawCacheablePrimArea(const CacheablePrimitive* prim);
  virtual void profilerApplyUniform(ProfilerUniform uniform, unsigned components, float* values);
  VertexFormat* MappedXY16iAlphaTexture[PrimitiveBatch::DP_DrawableCount];
  VertexFormat* MappedXY16iAlphaSolid[PrimitiveBatch::DP_DrawableCount];
};
template<class ShaderManagerType, class ShaderInterfaceType>
inline void ShaderHAL<ShaderManagerType, ShaderInterfaceType>::DrawProcessedComplexMeshes(ComplexMesh* complexMesh,
                                                                                          const StrideArray<HMatrix>& matrices)
{
    MeshCacheItem* pmesh = (MeshCacheItem*)complexMesh->GetCacheItem();
    if (!checkState(HS_InDisplay, "HAL::DrawProcessedComplexMeshes") || !pmesh)
        return;
    ScopedRenderEvent GPUEvent(GetEvent(Event_DrawComplex), "HAL::DrawProcessedComplexMeshes");

    typedef ComplexMesh::FillRecord   FillRecord;
    typedef PrimitiveBatch::BatchType BatchType;

    const FillRecord* fillRecords = complexMesh->GetFillRecords();
    unsigned    fillCount     = complexMesh->GetFillRecordCount();
    unsigned    instanceCount = (unsigned)matrices.GetSize();
    BatchType   batchType = PrimitiveBatch::DP_Single;
    unsigned    formatIndex;
    unsigned    maxDrawCount = 1;
    unsigned    vertexBaseIndex = 0;
    UPInt       indexBufferOffset;

    const Matrix2F* textureMatrices = complexMesh->GetFillMatrixCache();
    for (unsigned fillIndex = 0; fillIndex < fillCount; fillIndex++)
    {
        const FillRecord& fr = fillRecords[fillIndex];

        if (instanceCount > 1 && SManager.HasInstancingSupport() && fr.pFormats[1] != 0)
        {
            maxDrawCount = Alg::Min(instanceCount, GetMeshCache().GetParams().MaxBatchInstances);
            batchType = PrimitiveBatch::DP_Instanced;
            formatIndex = 1;
        }
        else
        {
            batchType = PrimitiveBatch::DP_Single;
            formatIndex = 0;
            setLinearStreamSource(batchType);
        }

        unsigned fillFlags = FillFlags;
        unsigned startIndex = 0;
        if (instanceCount > 0)
        {
            const HMatrix& hm = matrices[0];
            fillFlags |= hm.Has3D() ? FF_3DProjection : 0;

            for (unsigned i = 0; i < instanceCount; i++)
            {
                const HMatrix& hm = matrices[startIndex + i];
                Cxform finalCx = Profiler.GetCxform(hm.GetCxform());
                if (!(finalCx == Scaleform_Render_Cxform_Identity))
                    fillFlags |= FF_Cxform;
                if (finalCx.RequiresBlend())
                    fillFlags |= FF_Blending;
            }
        }

        PrimitiveFillType fillType = Profiler.GetFillType(fr.pFill->GetType());
        const typename ShaderManagerType::Shader& pso = SManager.SetFill(fillType, fillFlags, batchType, fr.pFormats[formatIndex], &ShaderData);

        Profiler.SetBatch(this, complexMesh, fillIndex);

        bool blend = ((fillFlags & FF_Blending) != 0 || fr.pFill->RequiresBlend());
        applyBlendModeEnable(blend);
        Profiler.SetFillFlags(fillFlags);

        UByte textureCount = fr.pFill->GetTextureCount();
        bool solid = PrimitiveFill::IsSolid(fillType);

        for (unsigned i = 0; i < instanceCount; i++)
        {
            const HMatrix& hm = matrices[startIndex + i];

            ShaderData.SetMatrix(pso, ShaderManagerType::UniformType::SU_mvp, complexMesh->GetVertexMatrix(), hm, Matrices, 0, i%maxDrawCount);
            if (solid)
            {
                ShaderData.SetColor(pso, ShaderManagerType::UniformType::SU_cxmul, Profiler.GetColor(fr.pFill->GetSolidColor()), 0, i%maxDrawCount);
                textureCount = 0;
            }
            else if (fillFlags & FF_Cxform)
                ShaderData.SetCxform(pso, Profiler.GetCxform(hm.GetCxform()), 0, i%maxDrawCount);

            for (unsigned tm = 0, stage = 0; tm < textureCount; tm++)
            {
                ShaderData.SetMatrix(pso, ShaderManagerType::UniformType::SU_texgen, textureMatrices[fr.FillMatrixIndex[tm]], tm, i%maxDrawCount);
                Texture* ptex = (Texture*)fr.pFill->GetTexture(tm);
                ShaderData.SetTexture(pso, ShaderManagerType::UniformType::SU_tex, ptex, fr.pFill->GetFillMode(tm), stage);
                stage += ptex->GetTextureStageCount();
            }

            bool lastPrimitive = (i == instanceCount-1);
            if (batchType != PrimitiveBatch::DP_Instanced)
            {
                ShaderData.Finish(1);
                indexBufferOffset = setVertexArray(fr, formatIndex, pmesh);
                drawIndexedPrimitive(fr.IndexCount, fr.VertexCount, 1, fr.IndexOffset + indexBufferOffset, vertexBaseIndex);
                AccumulatedStats.Primitives++;
                if (!lastPrimitive)
                    ShaderData.BeginPrimitive();
            }
            else if (((i+1) % maxDrawCount == 0 && i != 0) || lastPrimitive)
            {
                unsigned drawCount = maxDrawCount;
                if (lastPrimitive && (i+1) % maxDrawCount != 0)
                    drawCount = (i+1) % maxDrawCount;
                setInstancedStreamSource(drawCount, fr.IndexCount);
                ShaderData.Finish(drawCount);
                indexBufferOffset = setVertexArray(fr, formatIndex, pmesh);
                drawIndexedInstanced(fr.IndexCount, fr.VertexCount, drawCount, fr.IndexOffset + indexBufferOffset, vertexBaseIndex);
                AccumulatedStats.Primitives++;
                if (!lastPrimitive)
                    ShaderData.BeginPrimitive();
            }
        }
    }

    if (GetRenderSync())
        pmesh->GPUFence = GetRenderSync()->InsertFence();
    pmesh->MoveToCacheListFront(MCL_ThisFrame);
}
}}
template void Scaleform::Render::ShaderHAL<Scaleform::Render::D3D1x::ShaderManager, Scaleform::Render::D3D1x::ShaderInterface>::DrawProcessedComplexMeshes(Scaleform::Render::ComplexMesh*, const Scaleform::Render::StrideArray<Scaleform::Render::HMatrix>&);
