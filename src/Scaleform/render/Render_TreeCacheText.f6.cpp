// Functions of Scaleform/render/Render_TreeCacheText in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <new>

// @f4 0x142457c10  Scaleform/render/Render_TreeCacheText.cpp:116
namespace Scaleform {
class RefCountVImpl {
    unsigned RefCount;

public:
    virtual ~RefCountVImpl();
    void AddRef();
    void Release();
};

template <class T> class Ptr {
    T* pObject;

public:
    T* operator->() const { return pObject; }
    bool IsNull() const { return pObject == nullptr; }
    void Pick(T* object)
    {
        if (pObject)
            pObject->Release();
        pObject = object;
    }
    const Ptr& operator=(const Ptr& other)
    {
        T* object = other.pObject;
        if (object)
            object->AddRef();
        if (pObject)
            pObject->Release();
        pObject = object;
        return *this;
    }
};

class SysAllocPaged;
class MemoryHeap {
public:
    struct HeapDesc;
    struct AllocInfo {
        unsigned StatId;
        explicit AllocInfo(unsigned statId) : StatId(statId) {}
    };
    class LimitHandler;

    virtual ~MemoryHeap();
    virtual void CreateArena(size_t arena, SysAllocPaged* allocator);
    virtual void DestroyArena(size_t arena);
    virtual bool ArenaIsEmpty(size_t arena);
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc);
    virtual void SetLimitHandler(LimitHandler* handler);
    virtual void SetLimit(size_t limit);
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(size_t size, const AllocInfo* info);
    virtual void* Alloc(size_t size, size_t alignment, const AllocInfo* info);
    virtual void* Realloc(void* allocation, size_t size);
    virtual void Free(void* allocation);
    virtual void HeapSlot13();
    virtual void* AllocAutoHeap(const void* address, size_t size, const AllocInfo* info);
};
extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Render {
class Renderer2DImpl;
class MeshProvider;
class Bundle;
class TreeCacheRoot;
struct ToleranceParams;

template <class T> class Rect {
public:
    T x1, y1, x2, y2;

    Rect(const Rect& bounds) : x1(bounds.x1), y1(bounds.y1), x2(bounds.x2), y2(bounds.y2) {}
    void SetRect(T left, T top, T right, T bottom)
    {
        x1 = left;
        y1 = top;
        x2 = right;
        y2 = bottom;
    }
};

template <class T> class Matrix2x4 {
public:
    T M[2][4];

    enum NoInitType { NoInit };
    explicit Matrix2x4(NoInitType) {}

    void SetMatrix(const Matrix2x4& other)
    {
        M[0][0] = other.M[0][0];
        M[0][1] = other.M[0][1];
        M[0][2] = other.M[0][2];
        M[0][3] = other.M[0][3];
        M[1][0] = other.M[1][0];
        M[1][1] = other.M[1][1];
        M[1][2] = other.M[1][2];
        M[1][3] = other.M[1][3];
    }

    void SetScale(T scaleX, T scaleY)
    {
        M[0][1] = M[0][2] = 0;
        M[0][0] = scaleX;
        M[1][1] = scaleY;
        M[0][3] = M[1][0] = 0;
        M[1][2] = M[1][3] = 0;
    }

    bool IsFreeRotation(T epsilon) const;
};

template <class T> class Matrix3x4 {
    __declspec(align(16)) T M[3][4];
};

template <class T> class Matrix4x4 {
    __declspec(align(16)) T M[4][4];

public:
    Matrix4x4()
    {
        memset(M, 0, sizeof(M));
        M[0][0] = 1;
        M[1][1] = 1;
        M[2][2] = 1;
        M[3][3] = 1;
    }
    void MultiplyMatrix(const Matrix4x4& projection, const Matrix3x4<T>& transform);
};
extern "C" const Matrix3x4<float> Scaleform_Render_Matrix3x4_float_Identity;

class Viewport {
public:
    int BufferWidth, BufferHeight, Left, Top, Width, Height;
    int ScissorLeft, ScissorTop, ScissorWidth, ScissorHeight;
    unsigned Flags;

    Viewport()
    {
        BufferWidth = BufferHeight = 0;
        Left = Top = 0;
        Width = Height = 1;
        ScissorWidth = ScissorHeight = 0;
        ScissorLeft = ScissorTop = 0;
        Flags = 0;
    }
};

namespace MatrixPoolImpl {
class DataHeader;
struct EntryHandle {
    DataHeader* pHeader;
};
extern "C" EntryHandle Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle;

struct ElementsInfo {
    unsigned char CxformOffset, Texture0Offset, Texture1Offset, UserDataOffset, MatrixOffset;
};
extern "C" const ElementsInfo Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[16];

class DataHeader {
    EntryHandle* pHandle;
    unsigned RefCount;
    short DataPageOffset;
    unsigned char UnitCount;
    unsigned char Format;

public:
    bool Is3D() const { return (Format & 0x10) != 0; }
    void AddRef() { ++RefCount; }
    void Release();

    template <class T> const T& GetMatrix() const
    {
        return *reinterpret_cast<const T*>(reinterpret_cast<const char*>(this + 1) +
            (Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[Format & 0xf].MatrixOffset << 4));
    }
};

class HMatrix {
    EntryHandle* pHandle;

public:
    HMatrix(const HMatrix& other) : pHandle(other.pHandle)
    {
        if (pHandle != &Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle)
            pHandle->pHeader->AddRef();
    }
    ~HMatrix()
    {
        if (pHandle != &Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle)
            pHandle->pHeader->Release();
    }
    const DataHeader* GetDataHeader() const { return pHandle->pHeader; }
    bool Is3D() const { return pHandle->pHeader->Is3D(); }
    const Matrix2x4<float>& GetMatrix2D() const { return pHandle->pHeader->GetMatrix<Matrix2x4<float> >(); }
    const Matrix3x4<float>& GetMatrix3D() const
    {
        if (!Is3D())
            return Scaleform_Render_Matrix3x4_float_Identity;
        return GetDataHeader()->GetMatrix<Matrix3x4<float> >();
    }
    void SetMatrix2D(const Matrix2x4<float>& matrix);
};
}
using MatrixPoolImpl::HMatrix;

enum TransformFlags {
    TF_Matrix = 0x01,
    TF_NeedCull = 0x20
};

struct TransformArgs {
    Rect<float> CullRect;
    const Matrix4x4<float>& GetViewProj() const;
};

namespace ContextImpl {
class EntryData;
struct EntryPage;

class Entry {
    char EntryState[0x38];

public:
    const EntryData* GetDisplayData() const;
};

struct EntryDataPage {
    char PageState[0x28];
    uintptr_t Entries[(4096 - 0x38) / sizeof(Entry)];
};

struct EntryPage {
    char PageState[0x28];
    EntryDataPage* pDisplayPage;
    char PageEnd[8];
    Entry Entries[(4096 - 0x38) / sizeof(Entry)];
};

inline const EntryData* Entry::GetDisplayData() const
{
    const EntryPage* page = reinterpret_cast<const EntryPage*>(reinterpret_cast<uintptr_t>(this) & ~uintptr_t(4095));
    const unsigned index = static_cast<unsigned>((reinterpret_cast<const char*>(this) -
        reinterpret_cast<const char*>(page->Entries)) / ptrdiff_t(sizeof(Entry)));
    return reinterpret_cast<const EntryData*>(page->pDisplayPage->Entries[index] & ~uintptr_t(1));
}
}

struct TextFieldParam {
    enum { SnapToPixel = 1 };
    char GlyphParam[0xc];
    unsigned char Flags;
};
class TextLayout {
    char RefCountState[0x10];

public:
    TextFieldParam Param;
};

class TreeNode : public ContextImpl::Entry {
public:
    class NodeData {
        char NodeState[0x80];

    public:
        Rect<float> ApproxLocalBounds;
    };

    const NodeData* GetDisplayData() const
    {
        return reinterpret_cast<const NodeData*>(ContextImpl::Entry::GetDisplayData());
    }
};

class TreeText : public TreeNode {
public:
    class NodeData : public TreeNode::NodeData {
        void* pDocView;

    public:
        const TextLayout* pLayout;
    };
};

class TreeRoot : public TreeNode {
public:
    class NodeData : public TreeNode::NodeData {
        char RootState[0x10];

    public:
        Viewport VP;
    };
};

class BundleEntry {
    char SortData[0x28];

public:
    Bundle* pBundle;

private:
    char ChainState[0x10];
};

class Bundle {
public:
    virtual ~Bundle();
    virtual void UpdateMesh();
    virtual void InsertEntry();
    virtual void RemoveEntry(BundleEntry* entry);
};

enum EdgeAAMode : int;
class TreeCacheNode {
    TreeCacheNode* pPrev;
    TreeCacheNode* pNext;

public:
    virtual ~TreeCacheNode();
    virtual void HandleChanges(unsigned changes);
    virtual void UpdateChildSubtree(const TreeNode::NodeData* data, unsigned short depth);
    virtual void HandleRemoveNode();
    virtual void UpdateTransform(const TreeNode::NodeData* data, const TransformArgs& args, TransformFlags flags);
    virtual void propagateMaskFlag(unsigned flags);
    virtual void propagateScale9Flag(unsigned flags);
    virtual void propagateEdgeAA(EdgeAAMode mode);
    virtual void propagate3DFlag(unsigned flags);
    virtual void UpdateBundlePattern(unsigned flags);
    virtual bool GetPatternChain();
    virtual bool IsPatternChainValid() const;
    virtual void UpdateSortKey();

    TransformFlags updateCulling(const TreeNode::NodeData* data, const TransformArgs& args,
                                 Rect<float>* cullRect, TransformFlags flags);

protected:
    enum { CF_EdgeAA_Mask = 0xc, CF_EdgeAA_On = 4, CF_PartOfMask = 0x40, CF_PartOfScale9 = 0x80,
           CF_HasExpandedBounds = 0x400 };
    TreeCacheRoot* pRoot;
    TreeNode* pNode;
    Renderer2DImpl* pRenderer;
    TreeCacheNode* pParent;
    char CacheState[0x10];
    unsigned short Depth;
    unsigned short Flags;
    unsigned UpdateFlags;
    TreeCacheNode* pNextUpdate;
    char BoundsState[8];
    Rect<float> SortParentBounds;
};

class TreeCacheRoot : public TreeCacheNode {
public:
    const TreeRoot::NodeData* GetRootData() const
    {
        return static_cast<const TreeRoot::NodeData*>(pNode->GetDisplayData());
    }
};

class TreeCacheMeshBase : public TreeCacheNode {
protected:
    virtual void ComputeFinalMatrix(const TransformArgs& args, TransformFlags flags);
    BundleEntry SorterShape;
    HMatrix M;
};

class Mesh : public RefCountVImpl {
    char MeshState[0xe0];

public:
    Mesh(Renderer2DImpl* renderer, MeshProvider* provider, const Matrix2x4<float>& matrix,
         float morphRatio, unsigned layer, unsigned flags);

    void* operator new(size_t size, const void* owner, unsigned stat)
    {
        const MemoryHeap::AllocInfo info(stat);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(owner, size, &info);
    }
    void operator delete(void* allocation, const void*, unsigned)
    {
        Scaleform_Memory_pGlobalHeap->Free(allocation);
    }
};

class MeshKey {
    char ListLinks[0x10];

public:
    enum { MaxKeySize = 20 };
    MeshProvider* pKeySet;
    Ptr<Mesh> pMesh;

    bool Match(unsigned layer, unsigned flags, const float* key, const ToleranceParams& tolerance) const;
    MeshProvider* GetMeshProvider() const { return pKeySet; }
    void Release();
};
class MeshProvider_KeySupport;
class MeshKeyManager {
public:
    MeshKey* CreateMatchingKey(MeshProvider_KeySupport* provider, unsigned layer, unsigned flags,
                               const float* key, const ToleranceParams& tolerance);
};

struct ToleranceParams {
    char Parameters[0xf8];
};
class Renderer2DImpl {
    char RendererState[0xcd8];

public:
    ToleranceParams Tolerances;
    MeshKeyManager* pMeshKeyManager;
};

enum TextLayerType { TextLayer_VectorGlyph = 8, TextLayer_MaskedVectorGlyph = 12 };
struct TextMeshEntry {
    char EntryState[0x28];
};
struct TextMeshLayer {
    TextLayerType Type;
    unsigned Start, Count;
    Ptr<Mesh> pMesh;
    Ptr<MeshKey> pMeshKey;
    MeshProvider_KeySupport* pShape;
    HMatrix M;
    void* pFill;
    float SizeScale;
};

class MeshProvider {
public:
    virtual ~MeshProvider();
    virtual void AddRef();
    virtual void Release();
    virtual bool GetData();
    virtual void OnEvict();
    virtual void GetIdentityBounds();
    virtual void GetBounds();
    virtual void GetCorrectBounds();
    virtual bool HitTestShape();
    virtual unsigned GetLayerCount() const;
};

class TextMeshProvider : public MeshProvider {
    char MeshProviderState[0x18];
    unsigned Flags;
    char GlyphState[0x24];
    TextMeshEntry* Entries;
    char EntryArrayState[0x18];
    TextMeshLayer* Layers;
    char LayerArrayState[0x30];
    float HeightRatio;

public:
    bool IsCreated() const { return (Flags >> 5) & 1; }
    bool HasVectorGlyphs() const { return (Flags >> 6) & 1; }
    bool HasMask() const { return (Flags >> 8) & 1; }
    TextMeshEntry& GetEntry(unsigned index) { return Entries[index]; }
    TextMeshLayer& GetLayer(unsigned index) { return Layers[index]; }
    float GetHeightRatio() const { return HeightRatio; }
    bool NeedsUpdate(const HMatrix& matrix, const Matrix4x4<float>& viewMatrix,
                     const Viewport& viewport, const TextFieldParam& param) const;
    void Clear();
    static unsigned CalcVectorParams(TextMeshLayer& layer, const TextMeshEntry& entry,
                                     const Matrix2x4<float>& matrix, float sizeScale, const HMatrix& transform,
                                     Renderer2DImpl* renderer, unsigned flags, float* key);
    HMatrix UpdateMaskClearBounds(HMatrix matrix);
};

class TreeCacheText : public TreeCacheMeshBase {
    void* pTextState;
    TextMeshProvider MeshProvider;

    void getMatrix4F(Matrix4x4<float>* matrix, const Matrix4x4<float>& viewProjection) const
    {
        matrix->MultiplyMatrix(viewProjection, M.GetMatrix3D());
    }

public:
    virtual void UpdateTransform(const TreeNode::NodeData* data, const TransformArgs& args, TransformFlags flags);
};

namespace {
struct TextTransform {
    Matrix2x4<float> Matrix;
    Rect<float> CullRect;

    explicit TextTransform(const Rect<float>& cullRect) : Matrix(Matrix2x4<float>::NoInit), CullRect(cullRect) {}
};
}

// src: PC_PDB_2019 0x142457c10
void TreeCacheText::UpdateTransform(const TreeNode::NodeData* nodeData, const TransformArgs& t, TransformFlags flags)
{
    __declspec(align(16)) TextTransform transform(t.CullRect);
    updateCulling(nodeData, t, &transform.CullRect, static_cast<TransformFlags>(flags | TF_NeedCull));
    const Rect<float>& bounds = nodeData->ApproxLocalBounds;
    SortParentBounds.SetRect(bounds.x1, bounds.y1, bounds.x2, bounds.y2);
    Flags &= ~CF_HasExpandedBounds;
    ComputeFinalMatrix(t, flags);

    const TextLayout* layout = static_cast<const TreeText::NodeData*>(pNode->GetDisplayData())->pLayout;
    const unsigned matrixChanged = flags & TF_Matrix;
    if (matrixChanged) {
        if (layout->Param.Flags & TextFieldParam::SnapToPixel) {
            const MatrixPoolImpl::DataHeader* header = M.GetDataHeader();
            if (!M.Is3D() && !M.GetMatrix2D().IsFreeRotation(1e-6f)) {
                Matrix2x4<float>& matrix = transform.Matrix;
                matrix.SetMatrix(header->GetMatrix<Matrix2x4<float> >());
                matrix.M[0][3] = floorf(matrix.M[0][3] + (matrix.M[0][3] < 0 ? -0.5f : 0.5f));
                matrix.M[1][3] = floorf(matrix.M[1][3] + (matrix.M[1][3] < 0 ? -0.5f : 0.5f));
                M.SetMatrix2D(matrix);
            }
        }

        Bundle* bundle = SorterShape.pBundle;
        if (!bundle || !MeshProvider.IsCreated())
            return;

        Matrix4x4<float> matrix;
        Viewport vp;
        if (M.Is3D() && pRoot) {
            getMatrix4F(&matrix, t.GetViewProj());
            vp = pRoot->GetRootData()->VP;
        }
        if (MeshProvider.NeedsUpdate(M, matrix, vp, layout->Param)) {
            bundle->RemoveEntry(&SorterShape);
            MeshProvider.Clear();
            return;
        }
    }

    if (MeshProvider.HasVectorGlyphs()) {
        enum { MeshGen_EdgeAA = 1, MeshGen_Mask = 2, MeshGen_Scale9 = 8, Stat_Render_Mesh = 0x44 };
        unsigned meshFlags = 0;
        if (Flags & CF_PartOfMask)
            meshFlags = MeshGen_Mask;
        else if ((Flags & CF_EdgeAA_Mask) == CF_EdgeAA_On)
            meshFlags = MeshGen_EdgeAA;
        if (Flags & CF_PartOfScale9)
            meshFlags |= MeshGen_Scale9;

        for (unsigned i = 0; i < MeshProvider.GetLayerCount(); ++i) {
            TextMeshLayer& layer = MeshProvider.GetLayer(i);
            if (layer.Type != TextLayer_VectorGlyph && layer.Type != TextLayer_MaskedVectorGlyph)
                continue;

            const TextMeshEntry& entry = MeshProvider.GetEntry(layer.Start);
            const float sizeScale = layer.SizeScale;
            const float scale = sizeScale * MeshProvider.GetHeightRatio();
            transform.Matrix.SetScale(scale, scale);
            float key[MeshKey::MaxKeySize];
            const unsigned keyFlags = TextMeshProvider::CalcVectorParams(layer, entry, transform.Matrix, sizeScale,
                                                                       M, pRenderer, meshFlags, key);
            MeshKeyManager* keyManager = pRenderer->pMeshKeyManager;
            const ToleranceParams& tolerance = pRenderer->Tolerances;
            if (!layer.pMeshKey.IsNull() && layer.pMeshKey->Match(0, flags, key, tolerance))
                continue;

            layer.pMeshKey.Pick(keyManager->CreateMatchingKey(layer.pShape, 0, keyFlags, key, tolerance));
            if (layer.pMeshKey->pMesh.IsNull()) {
                Mesh* mesh = new (this, Stat_Render_Mesh) Mesh(pRenderer, layer.pMeshKey->GetMeshProvider(),
                                                              transform.Matrix, 0.0f, 0, meshFlags);
                layer.pMeshKey->pMesh.Pick(mesh);
            }
            layer.pMesh = layer.pMeshKey->pMesh;
        }
    }

    if (matrixChanged && MeshProvider.HasMask())
        MeshProvider.UpdateMaskClearBounds(M);
}
}
}
