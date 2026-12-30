// src: Scaleform GFx 4.3.28, Src/Render/Render_CacheEffect.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14244e620
extern "C" void* memset(void* dst, int value, size_t count);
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
    unsigned    StatId;
    AllocInfo(unsigned statId, const char*, unsigned) : StatId(statId)
    { }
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
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
    virtual void*   AllocAutoHeap(const void *thisPtr, UPInt size,
                                  const AllocInfo* info = 0) = 0;
    virtual void*   AllocAutoHeap(const void *thisPtr, UPInt size, UPInt align,
                                  const AllocInfo* info = 0) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *Scaleform_Memory_pGlobalHeap;
    static void* __stdcall AllocAutoHeap(const void *p, UPInt size, const AllocInfo& info)              { return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
public:
       void* operator new(UPInt sz, Scaleform::MemAddressPtr adr) { void *p = Scaleform::Memory::AllocAutoHeap(adr, sz, Scaleform::AllocInfo(Stat,"c:\\users\\chaosen3\\f4decomp\\ext\\scaleform_gfx_4328\\src\\kernel\\SF_Memory.h",228)); return p; }              void operator delete(void *p, Scaleform::MemAddressPtr) ;
};
}
namespace Scaleform {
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
};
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
};
typedef Rect<float>  RectF;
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
template <typename T>
class Matrix4x4Ref: public Matrix4x4<T>, public RefCountBase<Matrix4x4<T>, Stat_Default_Mem>
{
};
typedef Matrix4x4<float>    Matrix4F;
}}
namespace Scaleform { namespace Render {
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
        Has_Cxform_T0_3D    = Has_Cxform | Has_T0 | Has_3D,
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
    inline void      Release();
};
class DataHeader : public HMatrixConstants
{
public:
    EntryHandle* pHandle;
    unsigned RefCount;
    void   Release();
};
inline void      EntryHandle::Release()             { pHeader->Release(); }
class HMatrix : public HMatrixConstants
{
    EntryHandle *pHandle;
    static EntryHandle NullHandle;
public:
    // Clang can inline effect construction before the temporary releases its handle.
    HMatrix(const HMatrix& other) : pHandle(other.pHandle)
    {
        if (pHandle != &NullHandle)
            ++pHandle->pHeader->RefCount;
    }
    ~HMatrix()
    {
        if (pHandle != &NullHandle)
            pHandle->Release();
    }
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
}}
namespace Scaleform { namespace Render {
class StateData
{
};
class State : public StateData
{
};
}}
namespace Scaleform { namespace Render {
enum SortKeyMaskType
{
    SortKeyMask_Push,
    SortKeyMask_End,
    SortKeyMask_Pop,
    SortKeyMask_Item_Count
};
typedef void* SortKeyData;
struct SortKeyInterface
{
};
class SortKey
{
protected:
    SortKeyInterface* pImpl;
    SortKeyData       Data;
public:
    SortKey(SortKeyMaskType maskType);
};
class BundleEntry
{
    friend class Bundle;
private:
    BundleEntry*  pNextPattern;
public:
    BundleEntry*  pChain;
    UInt16        ChainHeight;
    SortKey       Key;
    Ptr<Bundle>   pBundle;
    bool          Removed;
    TreeCacheNode* pSourceNode;
    inline BundleEntry(TreeCacheNode* node, const SortKey& key);
};
}}
namespace Scaleform { namespace Render {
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
enum MaskEffectState
{
    MES_NoMask,
    MES_Culled,
    MES_Combinable,
    MES_Entry_Count
};
class MaskEffect : public CacheEffect
{
public:
    MaskEffect(TreeCacheNode* node,
               const MaskEffectState mes, const HMatrix& areaMatrix,
               CacheEffect* next);
    BundleEntry     StartEntry, EndEntry, PopEntry;
    MaskEffectState MES;
    HMatrix         BoundsMatrix;
    static CacheEffect*    Create(TreeCacheNode*, const State*, CacheEffect* next);
};
}}
namespace Scaleform { namespace Render {
class TreeCacheNode : public ListNode<TreeCacheNode>,
                      public NewOverrideBase<StatRender_TreeCache_Mem>
{
public:
    MatrixPool&           GetMatrixPool() const;
    MaskEffectState calcMaskBounds(RectF* maskBounds, Matrix2F* boundAreaMatrix,
                                   const Matrix3F& viewMatrix, const Matrix4F& viewProjMatrix);
    void            CalcViewMatrix(Matrix3F* pviewMatrix, Matrix4F *pviewProj) const;
};
}}
namespace Scaleform { namespace Render {
MaskEffect::MaskEffect(TreeCacheNode* node,
                       const MaskEffectState mes, const HMatrix& areaMatrix,
                       CacheEffect* next)
: CacheEffect(next),
  StartEntry(node, SortKey(SortKeyMask_Push)),
  EndEntry(node, SortKey(SortKeyMask_End)),
  PopEntry(node, SortKey(SortKeyMask_Pop)),
  MES(mes), BoundsMatrix(areaMatrix)
{
}
CacheEffect* MaskEffect::Create(TreeCacheNode* node, const State*, CacheEffect* next)
{
    RectF       maskBounds;
    Matrix2F    maskAreaMatrix;
    Matrix3F    viewMatrix;
    Matrix4F    viewProjMatrix;
    node->CalcViewMatrix(&viewMatrix, &viewProjMatrix);
    MaskEffectState mes = node->calcMaskBounds(&maskBounds, &maskAreaMatrix,
                                               viewMatrix, viewProjMatrix);
    HMatrix     m = node->GetMatrixPool().CreateMatrix(maskAreaMatrix);
    return new((Scaleform::MemAddressPtr)(node)) MaskEffect(node, mes, m, next);
}
}}
