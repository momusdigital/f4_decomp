#include "f4_common.h"

namespace Scaleform
{
class MemoryHeap
{
public:
    struct HeapDesc;
    struct LimitHandler;
    struct AllocInfo;
    class SysAllocPaged;

    virtual ~MemoryHeap();
    virtual void CreateArena(size_t arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(size_t arena) = 0;
    virtual bool ArenaIsEmpty(size_t arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(size_t newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void ReleaseOnFree(void* ptr) = 0;
    virtual void* Alloc(size_t size, const AllocInfo* info = 0) = 0;
};

class Memory
{
public:
    static MemoryHeap* pGlobalHeap;
};

class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();

    volatile int RefCount;
};

class RefCountVImpl : public RefCountImplCore
{
public:
    void AddRef();
    void Release();

    void* operator new(size_t size) { return Memory::pGlobalHeap->Alloc(size); }
    void operator delete(void* p);
};

template <class C>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    Ptr<C>& operator=(C& robj)
    {
        if (pObject)
            pObject->Release();
        pObject = &robj;
        return *this;
    }

    operator C*() const { return pObject; }
    C* operator->() const { return pObject; }

protected:
    C* pObject;
};

namespace Render
{
class VertexOutput
{
public:
    virtual ~VertexOutput();
};

template <class T>
class Rect
{
public:
    T x1, y1, x2, y2;
};

template <class T>
class __declspec(align(16)) Matrix2x4Data
{
public:
    T M[2][4];
};

template <class T>
class Matrix2x4 : public Matrix2x4Data<T>
{
public:
    Matrix2x4() { SetIdentity(); }

    void SetIdentity()
    {
        this->M[0][0] = 1;
        this->M[0][1] = 0;
        this->M[0][2] = 0;
        this->M[0][3] = 0;
        this->M[1][0] = 0;
        this->M[1][1] = 1;
        this->M[1][2] = 0;
        this->M[1][3] = 0;
    }
};

typedef Matrix2x4<float> Matrix2F;
typedef Rect<float> RectF;

struct Scale9GridData : public RefCountVImpl
{
    RectF S9Rect;
    RectF Bounds;
    Matrix2F ShapeMtx;
    Matrix2F Scale9Mtx;
    Matrix2F ViewMtx;
};

struct Scale9GridInfo : public RefCountVImpl
{
    Scale9GridInfo(const Scale9GridData* s9g, const Matrix2F& viewMtx);

    RectF Scale9;
    Matrix2F S9gMatrix;
    Matrix2F ShapeMatrix;
    RectF Bounds;
    RectF ResultingGrid;
    Matrix2F InverseMatrix;
    Matrix2F ResultingMatrices[9];
};

class MeshProvider;

class MeshBase : public RefCountVImpl
{
public:
    unsigned GetLayer() const { return Layer; }

    void* pStagingVTable;
    void* pStagingPrev;
    void* pStagingNext;
    size_t StagingBufferSize;
    size_t StagingBufferOffset;
    size_t StagingBufferIndexOffset;
    unsigned PinCount;
    unsigned VertexCount;
    unsigned IndexCount;
    class Renderer2DImpl* pRenderer2D;
    Ptr<MeshProvider> pProvider;
    Ptr<Scale9GridData> pScale9Grid;
    Matrix2F ViewMatrix;
    float MorphRatio;
    unsigned Layer;
    unsigned MGFlags;
};

class MeshProvider
{
public:
    virtual bool GetData(MeshBase* mesh, VertexOutput* verOut, unsigned meshGenFlags) = 0;
};

class MeshProvider_RCImpl : public RefCountVImpl, public MeshProvider
{
};

class MeshKeyManager;
class MeshKeySet;

class MeshKeySetHandle
{
public:
    MeshKeyManager* pManager;
    MeshKeySet* pKeySet;
};

class MeshProvider_KeySupport : public MeshProvider_RCImpl
{
public:
    MeshKeySetHandle hKeySet;
};

template <class T>
class ArrayLH_POD
{
public:
    T& operator[](size_t i) { return Data[i]; }

    T* Data;
    size_t Size;
    size_t Policy;
};

class ShapeMeshProvider : public MeshProvider_KeySupport
{
public:
    enum I9gType
    {
        I9G_None,
        I9G_Image
    };

    struct DrawLayerType
    {
        unsigned StartPos;
        unsigned StartFill;
        unsigned FillCount;
        unsigned StrokeStyle;
        I9gType Image9GridType;
    };

    virtual bool GetData(MeshBase* mesh, VertexOutput* verOut, unsigned meshGenFlags);

private:
    bool generateImage9Grid(Scale9GridInfo* s9g, MeshBase* mesh, VertexOutput* verOut, unsigned drawLayer);
    bool tessellateFill(const Scale9GridInfo* s9g, unsigned drawLayer, MeshBase* mesh, VertexOutput* verOut,
                        unsigned meshGenFlags);
    bool tessellateStroke(const Scale9GridInfo* s9g, unsigned strokeStyle, unsigned drawLayer, MeshBase* mesh,
                          VertexOutput* verOut, unsigned meshGenFlags);

    ArrayLH_POD<DrawLayerType> DrawLayers;
};

// src: PC_PDB_2019 0x1421d7260
bool ShapeMeshProvider::GetData(MeshBase* mesh, VertexOutput* verOut, unsigned meshGenFlags)
{
    struct DrawRequest
    {
        unsigned drawLayer;
        unsigned meshGenFlags;

        DrawRequest(unsigned layer, unsigned flags) : drawLayer(layer), meshGenFlags(flags) {}
    };

    const DrawRequest request(mesh->GetLayer(), meshGenFlags);
    Ptr<Scale9GridInfo> s9g;

    if (mesh->pScale9Grid && DrawLayers[request.drawLayer].Image9GridType != I9G_None)
    {
        s9g = *new Scale9GridInfo(mesh->pScale9Grid, Matrix2F());
        return generateImage9Grid(s9g, mesh, verOut, request.drawLayer);
    }

    if (mesh->pScale9Grid)
        s9g = *new Scale9GridInfo(mesh->pScale9Grid, mesh->pScale9Grid->ViewMtx);

    unsigned strokeStyle = DrawLayers[request.drawLayer].StrokeStyle;
    if (strokeStyle == 0)
        return tessellateFill(s9g, request.drawLayer, mesh, verOut, request.meshGenFlags);
    return tessellateStroke(s9g, strokeStyle, request.drawLayer, mesh, verOut, request.meshGenFlags);
}
} // namespace Render
} // namespace Scaleform
