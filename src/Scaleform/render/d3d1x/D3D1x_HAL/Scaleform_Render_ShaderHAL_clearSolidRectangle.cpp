// src: Scaleform GFx 4.3.28, Src/Render/Render_ShaderHAL.h:1132 (ShaderHAL::clearSolidRectangle) via Src/Render/D3D1x/D3D1x_HAL.cpp, preprocessed text reduced by tools/sfreduce
// Note: volatile is copied from the library's own declaration: RefCount (Kernel/SF_RefCount.h:70), DataDesc::RefCount (Kernel/SF_String.h:82), InterlockTPtr (Kernel/SF_Atomic.h:166), PT (Kernel/SF_Atomic.h:699); parameters volatile T* / volatile C* as SF_Atomic.h:171, 713.
// src: PC_PDB_2019 0x142152b70 (module D3D1x_HAL.obj); layout sizes from the PDB (FragShader 0x80 x 1287, VertexShader 0x78 x 507, HAL without FullSceneBlendTarget/CacheablePrepStart)
// Game changes versus 4.3.28: no SU_gradtex (25 uniforms); RenderEvent::Begin and ScopedRenderEvent take Scaleform::String by value (Kernel/SF_String.h:60-181).
//  String::DataDesc::Release is inline in the SDK (Kernel/SF_String.h:99-103) and calls AtomicOps<SInt32>::ExchangeAdd_NoSync (Kernel/SF_Atomic.h:171 raw Win32 impl, :713 AtomicOps wrapper);
//  it frees through the global heap pointer Scaleform_Memory_pGlobalHeap (Memory::Free, SF_Memory.h:~140; MemoryHeap virtual order SF_MemoryHeap.h:301-414). SetUniform/SetUniform0/SetMatrix as in Render_Shader.h:104-182.
//  Only device left: explicit template instantiation at the end (owner-approved 2026-12-05). Scaleform_Memory_pGlobalHeap name is ours.
#include <d3d11_1.h>
#include <intrin.h>
namespace Scaleform {
typedef size_t              UPInt;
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
  };
  union {
  };
};
template<class T, class B = T> class List
{
public:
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
public:
};
class RefCountImpl : public RefCountImplCore
{
public:
};
class RefCountVImpl : public RefCountImplCore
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
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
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
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
public:
};
template<class T>
class ConstructorPOD
{
public:
};
template<class T>
class ConstructorMov
{
public:
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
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
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
public:
};
}
namespace Scaleform {
typedef void* ThreadId;
}
namespace Scaleform {
template<class T, int PageSize, class Allocator> class ListAllocBase
{
public:
private:
  struct PageType
  {
  };
  struct NodeType
  {
  };
protected:
public:
private:
  PageType*   FirstPage;
  PageType*   LastPage;
  unsigned    NumElementsInPage;
  NodeType*   FirstEmptySlot;
  void*       pHeapOrPtr;
};
template<class T, int PageSize=127, int SID=Stat_Default_Mem>
class ListAllocLH_POD :
  public ListAllocBase<T, PageSize, AllocatorLH_POD<T, SID> >
{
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
  };
  union
  {
    Rgb32   Channels;
    UInt32  Raw;
  };
  inline Color(const Color &c)                                              { SetColor(c); }
  inline Color(UInt32 raw32)                                                ;
  inline void            SetColor(const Color &c)                            { Raw = c.Raw; }
  inline void            GetRGBFloat  (float *pr, float *pg, float *pb) const;
  inline void            GetRGBAFloat (float *pr, float *pg, float *pb, float *pa) const;
  inline void            GetRGBAFloat (float *prgba) const;
  inline void            GetAlphaFloat(float *pa) const;
  inline UByte           GetAlpha() const        ;
  inline UByte           GetRed  () const        { return Channels.Red;  }
  inline UByte           GetGreen() const        { return Channels.Green; }
  inline UByte           GetBlue () const        { return Channels.Blue; }
};
inline void        Color::GetRGBAFloat(float *pr, float *pg, float *pb, float *pa) const
{
  GetRGBFloat(pr, pg, pb);
  GetAlphaFloat(pa);
}
inline void        Color::GetRGBAFloat(float *prgba) const
{
  GetRGBAFloat(&prgba[0], &prgba[1], &prgba[2], &prgba[3]);
}
inline void        Color::GetRGBFloat(float *pr, float *pg, float *pb) const
{
  *pr = GetRed()==0   ? 0 : GetRed()   / float(255);
  *pg = GetGreen()==0 ? 0 : GetGreen() / float(255);
  *pb = GetBlue()==0  ? 0 : GetBlue()  / float(255);
}
inline void        Color::GetAlphaFloat(float *pa) const
{
  *pa = GetAlpha()==0 ? 0 : GetAlpha() / float(255);
}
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
template<class C, int ItemsPerPage>
class PagedItemBuffer
{
public:
  struct Page
  {
  };
private:
  Page*   pPages;
  Page*   pLast;
public:
};
template<class C>
class StrideArray
{
public:
};
template<class KeyElement, class T,
int KeyPageCount = 8, int ValuePageCount = 8>
class MultiKeyCollection
{
  struct ValueItem
  {
  };
  typedef PagedItemBuffer<KeyElement, KeyPageCount>  KeyBufferType;
  typedef PagedItemBuffer<ValueItem, ValuePageCount> ValueBufferType;
  KeyBufferType   KeyBuffer;
  ValueBufferType ValueBuffer;
public:
};
}}
namespace Scaleform {
template<class C>
class FixedSizeHash
{
public:
};
template<class C, class HashF = FixedSizeHash<C>,
    class AltHashF = HashF,
    class Allocator = AllocatorGH<C>,
    class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
public:
private:
};
template<class C, class HashF = FixedSizeHash<C>,
    class AltHashF = HashF,
    class Allocator = AllocatorGH<C>,
    class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
public:
};
template<class C, class U, class HashF>
struct HashNode
{
  struct NodeHashF
  {
  };
  struct NodeAltHashF
  {
  };
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
public:
};
template<class C, class U,
    class HashF = FixedSizeHash<C>,
    class Allocator = AllocatorGH<C>,
    class HashNode = Scaleform::HashNode<C,U,HashF>,
    class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
    class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
      typename HashNode::NodeAltHashF, Allocator,
      Entry> >
class Hash
{
public:
public:
};
template<class C, class U,
    class HashF = FixedSizeHash<C>,
    int SID = Stat_Default_Mem,
    class HashNode = Scaleform::HashNode<C,U,HashF>,
    class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
  : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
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
  private:
  };
  typedef Matrix3x4<float> Matrix3F;
}}
namespace Scaleform { namespace Render {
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
private:
};
typedef Matrix4x4<float>    Matrix4F;
}}
namespace Scaleform { namespace Render {
class Cxform
{
public:
};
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
public:
protected:
public:
};
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
public:
};
class Image : public ImageBase
{
protected:
public:
};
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
class StateData
{
public:
protected:
};
class State : public StateData
{
public:
};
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
class UserDataState : public State
{
public:
  struct Data : RefCountBase<Data, Stat_Default_Mem>
  {
  };
};
}}
namespace Scaleform { namespace Render {
class RenderBuffer : public NewOverrideBase<StatRender_TextureManager_Mem>, public RefCountVImpl
{
public:
protected:
};
class RenderTarget : public RenderBuffer
{
public:
protected:
};
class RenderBufferManager : public RefCountBase<RenderBufferManager, StatRender_TextureManager_Mem>
{
public:
};
}}
namespace Scaleform { namespace Render {
class FenceImpl
{
  friend class RenderSync;
public:
protected:
};
}}
namespace Scaleform { namespace Render {
class DrawableImage : public Image, public ListNode<DrawableImage>
{
  friend struct DICommand;
public:
protected:
private:
};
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
struct PrimitiveFillData
{
};
class PrimitiveFill : public RefCountBaseNTS<PrimitiveFill, StatRender_TreeCache_Mem>
{
protected:
public:
  static bool         HasTexture(PrimitiveFillType type);
};
class CacheBase
{
public:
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
class RenderQueueItem
{
public:
  class Interface
  {
  public:
  };
protected:
};
class Primitive : public RefCountBase<Primitive, StatRender_RenderPipeline_Mem>,
         public RenderQueueItem::Interface
{
public:
protected:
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
protected:
public:
};
class ComplexMesh : public MeshBase
{
public:
private:
};
class MaskPrimitive : public RefCountBase<MaskPrimitive, StatRender_RenderPipeline_Mem>,
           public RenderQueueItem::Interface
{
public:
private:
};
class CacheablePrimitive : public RefCountBase<CacheablePrimitive, StatRender_RenderPipeline_Mem>,
             public RenderQueueItem::Interface
{
public:
protected:
};
class FilterPrimitive : public CacheablePrimitive
{
public:
protected:
private:
};
class BlendPrimitive : public CacheablePrimitive
{
public:
private:
};
}}
namespace Scaleform { namespace Render {
class BundleIterator;
}}
namespace Scaleform { namespace Render {
class MeshCacheConfig
{
public:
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
struct RQPrepareBuffer
{
  enum { BufferSize = sizeof(void*) * 24 };
private:
};
struct RQEmitBuffer
{
  enum { BufferSize = sizeof(void*) * 8 };
private:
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
    UByte           PrepareItemBufferBytes[RQPrepareBuffer::BufferSize];
  };
  union {
    UByte         EmitItemBufferBytes[RQEmitBuffer::BufferSize];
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
class StereoImplBase : public RefCountBase<StereoImplBase, Stat_Default_Mem>
{
protected:
public:
};
class MatrixState : public RefCountBase<MatrixState, StatRender_Mem>
{
public:
  Matrix2F            View2D;
  Matrix3F            View3D;
  Matrix4F            Proj3D;
  mutable Matrix4F    Proj3DLeft;
  mutable Matrix4F    Proj3DRight;
  Matrix2F            User;
  Matrix2F            User3D;
  Matrix2F            Orient2D;
  Matrix4F            Orient3D;
  Rect<int>           ViewRectOriginal;
  mutable Rect<int>   ViewRect;
  mutable Matrix2F    UserView;
protected:
};
class HALNotify : public ListNode<HALNotify>
{
public:
};
struct HALInitParams
{
};
class BeginDisplayData : public ListNode<BeginDisplayData>
{
public:
};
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
  void                  applyBlendMode(BlendMode mode, bool sourceAc = false, bool forceAc = false);
  void                  applyBlendMode(const HALBlendState& state);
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
protected:
  virtual void drawScreenQuad() = 0;
  unsigned                 HALState;
  List<HALNotify>          NotifyList;
  Ptr<MatrixState>         Matrices;
  ProfileViews             Profiler;
  Stats                    AccumulatedStats;
  UInt32                   VMCFlags;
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
  void applyRasterMode(RasterModeType mode);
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
  void SetMatrix(const Shader& sd, unsigned var, const Matrix2F &m, unsigned index = 0, unsigned batch = 0)
  {
    const float *rows = &m.M[0][0];
	    SetUniform(sd, var, rows, 8, index*2, batch);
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
};
class ShaderManager : public StaticShaderManager<ShaderDesc, VertexShaderDesc, Uniform, ShaderInterface, Texture>
{
public:
  typedef Uniform UniformType;
private:
  FragShader                      StaticFShaders[FragShaderDesc::FSI_Count];
  VertexShader                    StaticVShaders[VertexShaderDesc::VSI_Count];
  Ptr<ID3D11Device>             pDevice;
  ShaderDesc::ShaderVersion       ShaderModel;
};
}}}
namespace Scaleform { namespace Render {
template <class ShaderManagerType, class ShaderInterfaceType>
class ShaderHAL : public HAL
{
public:
  typename ShaderManagerType::Shader Shader;
  ShaderManagerType            SManager;
  ShaderInterfaceType          ShaderData;
protected:
  virtual void clearSolidRectangle(const Rect<int>& r, Color color, bool blend);
  VertexFormat* MappedXY16iAlphaTexture[PrimitiveBatch::DP_DrawableCount];
  VertexFormat* MappedXY16iAlphaSolid[PrimitiveBatch::DP_DrawableCount];
};
template<class ShaderManagerType, class ShaderInterfaceType>
inline void ShaderHAL<ShaderManagerType, ShaderInterfaceType>::clearSolidRectangle(const Rect<int>& r, Color color, bool blend)
{
  ScopedRenderEvent GPUEvent(GetEvent(Event_Clear), "HAL::clearSolidRectangle");
  applyRasterMode(RasterMode_Solid);
  HALBlendState previousState = CurrentBlendState;
  if (blend)
  {
    applyBlendMode(Blend_Normal, false, true);
  }
  else
  {
    applyBlendMode(Blend_OverwriteAll);
  }
  color = Profiler.GetClearColor(color);
  float colorf[4];
  color.GetRGBAFloat(colorf);
  Matrix2F m((float)r.Width(), 0.0f, (float)r.x1,
    0.0f, (float)r.Height(), (float)r.y1);
  Matrix2F  mvp(m, Matrices->UserView);
  unsigned fillflags = 0;
  const typename ShaderManagerType::Shader& pso = SManager.SetFill(PrimFill_SolidColor, fillflags, PrimitiveBatch::DP_Batch,
    MappedXY16iAlphaSolid[PrimitiveBatch::DP_Batch], &ShaderData);
  ShaderData.SetMatrix(pso, ShaderManagerType::UniformType::SU_mvp, mvp);
  ShaderData.SetUniform(pso, ShaderManagerType::UniformType::SU_cxmul, colorf, 4);
  ShaderData.Finish(1);
  drawScreenQuad();
  applyBlendMode(previousState);
  applyRasterMode(CurrentSceneRasterMode);
}
}}
template void Scaleform::Render::ShaderHAL<Scaleform::Render::D3D1x::ShaderManager, Scaleform::Render::D3D1x::ShaderInterface>::clearSolidRectangle(const Scaleform::Render::Rect<int>&, Scaleform::Render::Color, bool);
