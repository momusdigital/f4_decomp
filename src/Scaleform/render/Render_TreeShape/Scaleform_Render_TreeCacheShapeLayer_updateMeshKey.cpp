// src: Scaleform GFx 4.3.28, Src/Render/Render_TreeShape.cpp, TreeCacheShapeLayer::updateMeshKey
// src: PC_PDB_2019 0x1421e2d30
// Note: volatile is copied from the library's own declaration: RefCount (Kernel/SF_RefCount.h:70).
// Note: __forceinline is the library's own SF_INLINE (Kernel/SF_Types.h:388) on operator= (Kernel/SF_RefCount.h:457).
#include "f4_common.h"

namespace Scaleform {

typedef size_t         UPInt;
typedef unsigned char  UInt8;
typedef unsigned short UInt16;
typedef unsigned long  UInt32;

enum StatBasicValues
{
    StatGroup_Default  = 0,
    StatGroup_Core     = 16,
    Stat_Mem           = StatGroup_Default + 1,
    Stat_Default_Mem   = Stat_Mem + 1
};

enum StatGroup
{
    StatGroup_Renderer = 1 << 6
};

enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
    StatRender_MeshStaging_Mem,
    StatRender_RenderPipeline_Mem,
    StatRender_MeshCacheMgmt_Mem,
    StatRender_Context_Mem,
    StatRender_NodeData_Mem,
    StatRender_TreeCache_Mem
};

class SysAllocBase {};
class SysAllocPaged : public SysAllocBase {};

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

struct AllocInfo
{
    unsigned StatId;
    AllocInfo(unsigned statId, const char*, unsigned) : StatId(statId) {}
};

class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc {};
    struct LimitHandler {};
protected:
    virtual ~MemoryHeap();
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(UPInt newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void* Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void  Free(void* ptr) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
};

class Memory
{
public:
    static MemoryHeap* Scaleform_Memory_pGlobalHeap;
    static void* __stdcall AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
    {
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info);
    }
};

struct MemAddressStub {};
typedef MemAddressStub* MemAddressPtr;

class RefCountImplCore
{
protected:
    volatile int RefCount; // src: Scaleform GFx 4.3.28, Src/Kernel/SF_RefCount.h:70
public:
    inline RefCountImplCore() : RefCount(1) {}
    virtual ~RefCountImplCore();
};

class RefCountImpl : public RefCountImplCore
{
public:
    void Release();
};

template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
public:
    void* operator new(UPInt sz, MemAddressPtr adr)
    {
        return Memory::AllocAutoHeap(adr, sz, AllocInfo(StatType, __FILE__, __LINE__));
    }
    void operator delete(void* p, MemAddressPtr);
};

template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};

template<class C>
class Ptr
{
protected:
    C* pObject;
public:
    inline Ptr() : pObject(0) {}
    inline Ptr(C& robj) : pObject(&robj) {}
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    __forceinline const Ptr<C>& operator = (C& src) // src: Scaleform GFx 4.3.28, Src/Kernel/SF_Types.h:388, SF_RefCount.h:457
    {
        if (pObject) pObject->Release();
        pObject = &src;
        return *this;
    }
    inline C* operator -> () const { return pObject; }
    inline operator C* () const { return pObject; }
};

namespace Render {

template<class T>
class RectData
{
};

template<>
class RectData<float>
{
public:
    float x1, y1, x2, y2;
};

template<class T>
class Rect : public RectData<T>
{
public:
    enum NoInitType { NoInit };
    inline Rect(NoInitType) {}
    inline Rect(const Rect<T>& rc);
};
typedef Rect<float> RectF;

template<typename T>
class Matrix2x4Data
{
};

template<>
class Matrix2x4Data<float>
{
public:
    static const unsigned Rows = 2;
    __declspec(align(16)) float M[Rows][4];
};

template<typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
public:
    enum NoInitType { NoInit };
    inline Matrix2x4(NoInitType) {}
};
typedef Matrix2x4<float> Matrix2F;
typedef Matrix2F Matrix;

struct ToleranceParams
{
    char pad[0x48];
};

class Renderer2DImpl;
class PrimitiveFillManager;

struct Scale9GridData : public RefCountBase<Scale9GridData, Stat_Default_Mem>
{
    RectF    S9Rect;
    RectF    Bounds;
    Matrix2F ShapeMtx;
    Matrix2F Scale9Mtx;
    Matrix2F ViewMtx;

    Scale9GridData()
        : S9Rect(RectF::NoInit), Bounds(RectF::NoInit),
          ShapeMtx(Matrix2F::NoInit), Scale9Mtx(Matrix2F::NoInit), ViewMtx(Matrix2F::NoInit)
    {}
    Scale9GridData(const Scale9GridData& s);
};

class MeshProvider
{
public:
    virtual ~MeshProvider();
};

class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, Stat_Default_Mem>,
                            public MeshProvider
{
};

class MeshProvider_KeySupport : public MeshProvider_RCImpl
{
    char pad[0x10];
};

class ShapeMeshProvider : public MeshProvider_KeySupport
{
};

class MeshKeySet : public ListNode<MeshKeySet>, public MeshProvider
{
};

struct MeshStagingNode : public ListNode<MeshStagingNode>
{
    UPInt    StagingBufferSize;
    UPInt    StagingBufferOffset;
    UPInt    StagingBufferIndexOffset;
    unsigned PinCount;
    unsigned VertexCount;
    unsigned IndexCount;
    virtual void OnStagingNodeEvict();
};

class MeshBase : public RefCountBase<MeshBase, StatRender_MeshCacheMgmt_Mem>, public MeshStagingNode
{
    char pad[0x50];
public:
    void SetScale9Grid(Scale9GridData* s9g);
};

enum MeshGenFlags
{
    Mesh_EdgeAA = 0x0001,
    Mesh_Mask   = 0x0002,
    Mesh_Scale9 = 0x0008
};

class Mesh : public MeshBase
{
public:
    Mesh(Renderer2DImpl* prenderer, MeshProvider* pdataProvider,
         const Matrix2F& viewMatrix, float morphRatio = 0,
         unsigned layer = 0, unsigned meshGenFlags = 0);
    char pad[0xf0 - 0xa0];
};

class ComplexMesh : public MeshBase
{
public:
    ComplexMesh(Renderer2DImpl* renderer, MeshProvider* meshProvider,
                PrimitiveFillManager* fillManager,
                const Matrix2F& viewMatrix, float morphRatio = 0,
                unsigned layer = 0, unsigned meshGenFlags = 0);
    char pad[0x140 - 0xa0];
};

class MeshKey : public ListNode<MeshKey>
{
public:
    enum { MaxKeySize = 20 };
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

    bool Match(unsigned layer, unsigned flags, const float* keyData, const ToleranceParams& cfg) const;
    void Release();
    MeshKeySet* GetKeySet() const { return pKeySet; }

    MeshKeySet*   pKeySet;
    Ptr<MeshBase> pMesh;
};

class MeshKeyManager : public RefCountBase<MeshKeyManager, StatRender_Mem>
{
public:
    MeshKey* CreateMatchingKey(MeshProvider_KeySupport* provider,
                               unsigned layer, unsigned flags,
                               const float* keyData, const ToleranceParams& cfg);
    MeshKey* CreateMatchingKey(MeshKeySet* keySet,
                               unsigned layer, unsigned flags,
                               const float* keyData, const ToleranceParams& cfg);
};

class PrimitiveFillManager : public RefCountBase<PrimitiveFillManager, StatRender_TreeCache_Mem>
{
    char pad[0x28 - 0x10];
};

class Renderer2DImpl
{
    char                 pad0[0xcd8];
    ToleranceParams      Tolerances;
    PrimitiveFillManager FillManager;
    char                 padMPool[0xdd0 - 0xd48];
    Ptr<MeshKeyManager>  pMeshKeyManager;
public:
    MeshKeyManager*        GetMeshKeyManager() const { return pMeshKeyManager; }
    const ToleranceParams& GetToleranceParams() const { return Tolerances; }
    PrimitiveFillManager&  GetPrimitiveFillManager() { return FillManager; }
};

class TreeCacheNode : public ListNode<TreeCacheNode>
{
public:
    virtual ~TreeCacheNode();
    char pad[0x70 - 0x18];
};

class TreeCacheMeshBase : public TreeCacheNode
{
public:
    char padMeshBase[0xb8 - 0x70];
};

class TreeCacheShapeLayer : public TreeCacheMeshBase
{
private:
    unsigned getLayer() const { return Layer; }
    unsigned calcMeshKey(const ShapeMeshProvider* pmeshProvider,
                         const Matrix& m, unsigned drawLayer, float* keyData,
                         Scale9GridData* s9g, float morphRatio) const;
    bool updateMeshKey(Renderer2DImpl* r2D, ShapeMeshProvider* provider, float morphRatio,
                       const Matrix& viewMatrix, unsigned meshGenFlags,
                       unsigned* meshKeyFlags = 0);

    Ptr<MeshKey> pMeshKey;
    void*        pGradient;
    bool         ComplexShape;
    unsigned     Layer;
};

bool TreeCacheShapeLayer::updateMeshKey(Renderer2DImpl* r2D, ShapeMeshProvider* provider,
                                        float morphRatio, const Matrix& viewMatrix,
                                        unsigned meshGenFlags, unsigned* meshKeyFlags)
{
    __declspec(align(16)) float keyData[MeshKey::MaxKeySize];

    const ToleranceParams& cfg = r2D->GetToleranceParams();
    unsigned drawLayer = getLayer();
    unsigned f2 = 0;
    if (meshGenFlags & Mesh_EdgeAA) f2 |= MeshKey::KF_EdgeAA;
    if (meshGenFlags & Mesh_Mask)   f2 |= MeshKey::KF_Mask;

    Scale9GridData s9g;

    unsigned flags = calcMeshKey(provider, viewMatrix, drawLayer, keyData, &s9g, morphRatio) | f2;
    if (meshKeyFlags)
        *meshKeyFlags = flags;

    MeshKeyManager* mkmanager = r2D->GetMeshKeyManager();
    MeshKey*        newKey;

    if (pMeshKey)
    {
        if (pMeshKey->Match(drawLayer, flags, keyData, cfg))
            return false;
        newKey = mkmanager->CreateMatchingKey(pMeshKey->GetKeySet(), drawLayer, flags, keyData, cfg);
    }
    else
    {
        newKey = mkmanager->CreateMatchingKey(provider, drawLayer, flags, keyData, cfg);
    }

    if (!newKey)
        return false;

    if (!newKey->pMesh)
    {
        Ptr<MeshBase> pmesh;
        if (ComplexShape)
        {
            newKey->pMesh = *new((MemAddressPtr)(this))
                ComplexMesh(r2D, newKey->GetKeySet(), &r2D->GetPrimitiveFillManager(),
                            viewMatrix, morphRatio, drawLayer, meshGenFlags);
        }
        else
        {
            newKey->pMesh = *new((MemAddressPtr)(this))
                Mesh(r2D, newKey->GetKeySet(), viewMatrix, morphRatio, drawLayer, meshGenFlags);
        }

        if (!newKey->pMesh)
        {
            newKey->Release();
            return false;
        }

        if (flags & MeshKey::KF_Scale9Grid)
        {
            Ptr<Scale9GridData> p = *new((MemAddressPtr)(this)) Scale9GridData(s9g);
            newKey->pMesh->SetScale9Grid(p);
        }
    }

    pMeshKey = *newKey;
    return true;
}

}}
