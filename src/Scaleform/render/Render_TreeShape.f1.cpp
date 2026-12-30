// Functions of Scaleform/render/Render_TreeShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <math.h>
#include "stddef.h"

// @f4 0x1421e0c50  Scaleform/render/Render_TreeShape.cpp:842
namespace ns_Scaleform_Render_TreeCacheShapeLayer_GetMesh {
namespace Scaleform {
class RefCountVImpl {
    unsigned RefCount;

public:
    virtual ~RefCountVImpl();
};

namespace Render {
class BundleEntryRange;
class FillData;
class Image;
class MeshBase;
class Renderer2DImpl;
class StrokeGenerator;
class Texture;
class TreeCacheRoot;
class VertexOutput;
struct ToleranceParams;
struct TransformArgs;
enum EdgeAAMode : int;
enum TransformFlags : int;
template <class T> class Rect;

extern "C" const __m128 xmm_0000000000000000000000003f800000;
extern "C" const __m128 xmm_00000000000000003f80000000000000;

template <class T> class Matrix2x4 {
    __declspec(align(16)) T M[2][4];

public:
    void SetIdentity()
    {
        _mm_store_ps(M[0], xmm_0000000000000000000000003f800000);
        _mm_store_ps(M[1], xmm_00000000000000003f80000000000000);
    }

    Matrix2x4& operator=(const Matrix2x4& other)
    {
        M[0][0] = other.M[0][0];
        M[0][1] = other.M[0][1];
        M[0][2] = other.M[0][2];
        M[0][3] = other.M[0][3];
        M[1][0] = other.M[1][0];
        M[1][1] = other.M[1][1];
        M[1][2] = other.M[1][2];
        M[1][3] = other.M[1][3];
        return *this;
    }
};

template <class T> class Matrix4x4 {
    __declspec(align(16)) T M[4][4];
};

class MeshProvider {
public:
    virtual ~MeshProvider();
    virtual void AddRef();
    virtual void Release();
    virtual bool GetData(MeshBase*, VertexOutput*, unsigned);
    virtual void OnEvict(MeshBase*);
    virtual Rect<float> GetIdentityBounds() const;
    virtual Rect<float> GetBounds(const Matrix2x4<float>&) const;
    virtual Rect<float> GetCorrectBounds(const Matrix2x4<float>&, float, StrokeGenerator*,
                                        const ToleranceParams*) const;
    virtual bool HitTestShape(const Matrix2x4<float>&, float, float, float, StrokeGenerator*,
                              const ToleranceParams*) const;
    virtual unsigned GetLayerCount() const;
    virtual unsigned GetFillCount(unsigned layer, unsigned flags) const;
    virtual void GetFillData(FillData*, unsigned layer, unsigned fill, unsigned flags);
    virtual void GetFillMatrix(MeshBase*, Matrix2x4<float>*, unsigned layer, unsigned fill,
                               unsigned flags);
};

class ShapeMeshProvider : public RefCountVImpl, public MeshProvider {};

namespace ContextImpl {
class EntryData;
struct EntryPage;

class Entry {
    char EntryState[0x38];

protected:
    const EntryData* GetDisplayData() const;
};

struct EntryDataPage {
    char PageState[0x28];
    uintptr_t Entries[72];

    const EntryData* GetEntry(unsigned index) const
    {
        return reinterpret_cast<const EntryData*>(Entries[index] & ~uintptr_t(1));
    }
};

struct EntryPage {
    char PageState[0x28];
    EntryDataPage* pDisplayPage;
    char PageEnd[8];
    Entry Entries[72];
};

inline const EntryData* Entry::GetDisplayData() const
{
    const EntryPage* page =
        reinterpret_cast<const EntryPage*>(reinterpret_cast<uintptr_t>(this) & ~uintptr_t(4095));
    const unsigned index = static_cast<unsigned>(this - page->Entries);
    return page->pDisplayPage->GetEntry(index);
}
} // namespace ContextImpl

class TreeNode : public ContextImpl::Entry {
public:
    class NodeData;
};

class TreeShape : public TreeNode {
public:
    class NodeData {
        char NodeState[0x90];

    public:
        ShapeMeshProvider* pMeshProvider;
        float MorphRatio;
    };

    const NodeData* GetDisplayData() const
    {
        return reinterpret_cast<const NodeData*>(Entry::GetDisplayData());
    }
};

namespace MatrixPoolImpl {
struct DataHeader {
    char AllocationState[0xf];
    unsigned char Format;
};

struct EntryHandle {
    DataHeader* pHeader;
};

struct MatrixElementOffsets {
    unsigned char Matrix;
    unsigned char OptionalElements[4];
};
extern "C" const MatrixElementOffsets Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable_0_Offsets_4[16];

class HMatrix {
    enum { HasMatrix3D = 0x10, OptionalElementsMask = 0xf };
    EntryHandle* pHandle;

public:
    bool Has3D() const { return (pHandle->pHeader->Format & HasMatrix3D) != 0; }

    const Matrix2x4<float>& GetMatrix2D() const
    {
        const DataHeader* header = pHandle->pHeader;
        const int offset = Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable_0_Offsets_4[header->Format & OptionalElementsMask].Matrix << 4;
        return *reinterpret_cast<const Matrix2x4<float>*>(reinterpret_cast<const char*>(header + 1) + offset);
    }

    void SetTextureMatrix(const Matrix2x4<float>& matrix, unsigned index);
};
} // namespace MatrixPoolImpl

class PrimitiveFill {
    char FillState[0x20];
    Texture* pTextures[2];

public:
    Texture* GetTexture(unsigned index) const { return pTextures[index]; }
};

class Primitive {
    char PrimitiveState[0x20];

public:
    PrimitiveFill* pFill;
};

class Bundle {
    char BundleState[0x48];
};

class PrimitiveBundle : public Bundle {
public:
    Primitive Prim;
};

class BundleEntry {
    char EntryState[0x28];

public:
    Bundle* pBundle;
};

class MeshKey {
    char KeyState[0x18];

public:
    MeshBase* pMesh;
};

class TreeCacheNode {
protected:
    enum {
        CF_EdgeAA_Mask = 0xc,
        CF_EdgeAA_On = 4,
        CF_PartOfMask = 0x40,
        CF_PartOfScale9 = 0x80
    };

    TreeCacheNode* pPrev;
    TreeCacheNode* pNext;
    TreeCacheRoot* pRoot;
    TreeNode* pNode;
    Renderer2DImpl* pRenderer;
    TreeCacheNode* pParent;
    char CacheState[0x10];
    unsigned short Depth;
    unsigned short Flags;
    char CacheEnd[0x24];

public:
    const TreeNode* GetNode() const { return pNode; }

    virtual ~TreeCacheNode();
    virtual void HandleChanges(unsigned);
    virtual void UpdateChildSubtree(const TreeNode::NodeData*, unsigned short);
    virtual void HandleRemoveNode();
    virtual void UpdateTransform(const TreeNode::NodeData*, const TransformArgs&, TransformFlags);
    virtual void propagateMaskFlag(unsigned);
    virtual void propagateScale9Flag(unsigned);
    virtual void propagateEdgeAA(EdgeAAMode);
    virtual void propagate3DFlag(unsigned);
    virtual void UpdateBundle();
    virtual bool GetPatternChain(BundleEntryRange*, unsigned);
    virtual bool IsPatternChainValid() const;
    virtual void forceUpdateImages();

    Matrix4x4<float> GetViewProj() const;
};

class TreeCacheMeshBase : public TreeCacheNode {
protected:
    BundleEntry SorterShapeNode;
    char MeshCacheState[0x10];
    MatrixPoolImpl::HMatrix M;

    virtual void ComputeFinalMatrix(const TransformArgs&, TransformFlags);

public:
    virtual MeshBase* GetMesh();
    virtual void RemoveMesh();
};

class TreeCacheShapeLayer : public TreeCacheMeshBase {
    MeshKey* pMeshKey;
    Image* pImage;
    bool Complex;
    unsigned Layer;

    const TreeShape::NodeData* GetShapeDisplayData() const
    {
        const TreeNode* node;
        if (!pNode)
            node = pParent->GetNode();
        else
            node = pNode;
        return static_cast<const TreeShape*>(node)->GetDisplayData();
    }

    bool updateMeshKey(Renderer2DImpl*, ShapeMeshProvider*, float, const Matrix2x4<float>&,
                       unsigned meshGenFlags, unsigned* keyFlags);

public:
    virtual MeshBase* GetMesh();
    const TreeShape::NodeData* GetShapeNodeData() const;
    ShapeMeshProvider* GetMeshProvider() const;
    void getShapeMatrixFrom3D(const TreeShape::NodeData*, Matrix2x4<float>*,
                              const Matrix4x4<float>&) const;
};

enum MeshGenFlags { MeshGen_EdgeAA = 1, MeshGen_Mask = 2, MeshGen_Scale9 = 8 };

// src: PC_PDB_2019 0x1421e0c50
MeshBase* TreeCacheShapeLayer::GetMesh()
{
    if (pRoot && (!pMeshKey || !pMeshKey->pMesh)) {
        unsigned meshGenFlags;
        if (Flags & CF_PartOfMask)
            meshGenFlags = MeshGen_Mask;
        else {
            meshGenFlags = 0;
            if ((Flags & CF_EdgeAA_Mask) == CF_EdgeAA_On)
                meshGenFlags = MeshGen_EdgeAA;
        }
        if (Flags & CF_PartOfScale9)
            meshGenFlags |= MeshGen_Scale9;

        Matrix2x4<float> mat;
        if (M.Has3D()) {
            const Matrix4x4<float> viewProj = GetViewProj();
            getShapeMatrixFrom3D(GetShapeNodeData(), &mat, viewProj);
        } else {
            mat = M.GetMatrix2D();
        }

        const float morphRatio = GetShapeDisplayData()->MorphRatio;
        updateMeshKey(pRenderer, GetShapeDisplayData()->pMeshProvider,
                      morphRatio, mat, meshGenFlags, nullptr);

        if (!Complex && SorterShapeNode.pBundle &&
            static_cast<const PrimitiveBundle*>(SorterShapeNode.pBundle)->Prim.pFill->GetTexture(0)) {
            Matrix2x4<float> tm;
            tm.SetIdentity();
            GetMeshProvider()->GetFillMatrix(pMeshKey->pMesh, &tm, Layer, 0, meshGenFlags);
            M.SetTextureMatrix(tm, 0);
        }
    }
    return pMeshKey ? pMeshKey->pMesh : nullptr;
}
} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_TreeCacheShapeLayer_GetMesh

// @f4 0x1421e1210  Scaleform/render/Render_TreeCacheNode.h:172
namespace ns_Scaleform_Render_TransformArgs_GetViewProj {
namespace Scaleform { namespace Render {

template<class T> class Matrix3x4 {
public:
    T M[3][4];
    Matrix3x4() {}
};

template<class T> class Matrix4x4 {
public:
    T M[4][4];
    Matrix4x4() {}
    Matrix4x4(const Matrix4x4& s) { Copy(s); }
    Matrix4x4& operator=(const Matrix4x4& s) { Copy(s); return *this; }
    // The game copies the matrix as sixteen separate 32-bit words (not float moves, not a block move).
    __forceinline void Copy(const Matrix4x4& s)
    {
        const uint32_t* a = (const uint32_t*)s.M;
        uint32_t* b = (uint32_t*)M;
        b[0] = a[0];
        b[1] = a[1];
        b[2] = a[2];
        b[3] = a[3];
        b[4] = a[4];
        b[5] = a[5];
        b[6] = a[6];
        b[7] = a[7];
        b[8] = a[8];
        b[9] = a[9];
        b[10] = a[10];
        b[11] = a[11];
        b[12] = a[12];
        b[13] = a[13];
        b[14] = a[14];
        b[15] = a[15];
    }
    void MultiplyMatrix(const Matrix4x4& a, const Matrix3x4<T>& b);
    void SetIdentity()
    {
        memset(M, 0, sizeof(M));
        M[0][0] = 1; M[1][1] = 1; M[2][2] = 1; M[3][3] = 1;
    }
};

struct ViewMatrix3DStateData { char header[0x10]; Matrix3x4<float> View; };
struct ProjectionMatrix3DStateData { char header[0x10]; Matrix4x4<float> Proj; };
struct ViewMatrix3DState { void* unused; ViewMatrix3DStateData* data; };
struct ProjectionMatrix3DState { void* unused; ProjectionMatrix3DStateData* data; };

struct TransformArgs {
    float CullRect[4];
    Matrix3x4<float> Mat3D;
    const ViewMatrix3DState* viewState;
    const ProjectionMatrix3DState* projState;
    Matrix4x4<float> ViewProj;
    bool bRecomputeViewProj;
    char pad[15];
    float Mat[8];
    float Cx[8];

    const Matrix4x4<float>& GetViewProj() const;
};

// src: PC_PDB_2019 0x1421e1210
const Matrix4x4<float>& TransformArgs::GetViewProj() const
{
    TransformArgs* self = const_cast<TransformArgs*>(this);
    if (bRecomputeViewProj) {
        if (viewState && projState) {
            Matrix3x4<float> view = viewState->data->View;
            Matrix4x4<float> proj = projState->data->Proj;
            Matrix4x4<float> result;
            result.MultiplyMatrix(proj, view);
            self->ViewProj = result;
        } else {
            self->ViewProj.SetIdentity();
        }
        self->bRecomputeViewProj = false;
    }
    return ViewProj;
}

} }
}   // namespace ns_Scaleform_Render_TransformArgs_GetViewProj

// @f4 0x1421e16b0  Scaleform/render/Render_TreeShape.cpp:186
namespace ns_Scaleform_Render_TreeShape_NodeData_PropagateUp {
namespace Scaleform {
namespace Render {
template <class T> struct __declspec(align(16)) RectData {
  T x1, y1, x2, y2;
};
template <class T> class Rect : public RectData<T> {
public:
  Rect() { SetRect(0, 0, 0, 0); }
  Rect(T v) { SetRect(v, v, v, v); }
  struct NoInit {};
  Rect(NoInit) {}
  Rect &operator=(const Rect &r) {
    SetRect(r.x1, r.y1, r.x2, r.y2);
    return *this;
  }
  void SetRect(T a, T b, T c, T d) {
    x1 = a;
    y1 = b;
    x2 = c;
    y2 = d;
  }
  bool operator==(const Rect &r) const {
    return x1 == r.x1 && x2 == r.x2 && y1 == r.y1 && y2 == r.y2;
  }
  bool IsEmpty() const { return x1 >= x2 || y1 >= y2; }
};
template <class T> class Matrix2x4 {
public:
  T M[2][4];
  void EncloseTransform(Rect<T> *, const Rect<T> &) const;
  Rect<T> EncloseTransform(const Rect<T> &r) const {
    Rect<T> t((typename Rect<T>::NoInit()));
    EncloseTransform(&t, r);
    return t;
  }
};
template <class T> class Matrix3x4 {
public:
  T M[3][4];
  void EncloseTransform(Rect<T> *, const Rect<T> &) const;
  Rect<T> EncloseTransform(const Rect<T> &r) const {
    Rect<T> t((typename Rect<T>::NoInit()));
    EncloseTransform(&t, r);
    return t;
  }
};
namespace ContextImpl {
class EntryData {
public:
  virtual ~EntryData();
  unsigned short Type, Flags;
};
class Entry {
public:
  void *pChange;
  size_t RefCount;
  EntryData *pNative;
  void *pRenderer;
  Entry *pParent;
  void *PNode[2];
  EntryData *data() const {
    struct SnapshotPage {
      void *state[5];
      EntryData *data[72];
    };
    struct EntryPage {
      void *state[4];
      SnapshotPage *pSnapshot;
      void *links[2];
      Entry Entries[72];
    };
    const EntryPage *page =
        reinterpret_cast<const EntryPage *>(size_t(this) & ~size_t(4095));
    return page->pSnapshot->data[unsigned(this - page->Entries)];
  }

protected:
  EntryData *getWritableData(unsigned);

public:
  EntryData *writable(unsigned bits) { return getWritableData(bits); }
};
} // namespace ContextImpl
class TreeNode : public ContextImpl::Entry {
public:
  class NodeData : public ContextImpl::EntryData {
  public:
    Matrix3x4<float> M34;
    char statesAndColor[48];
    Rect<float> AproxLocalBounds, AproxParentBounds;
    bool Is3D() const { return ((Flags >> 9) & 1) != 0; }
    bool expandByFilterBounds(Rect<float> *, bool) const;
    void updateOriginalBoundState(const Rect<float> &);
  };
};
class ShapeMeshProvider {
public:
  char providerBase[16];
  struct MeshProvider {
    virtual void AddRef();
    virtual void Release();
    virtual void GetData();
    virtual void GetFillData();
    virtual void GetBounds();
    virtual Rect<float> GetIdentityBounds() const;
  } provider;
};

class TreeShape : public TreeNode {
public:
    class NodeData : public TreeNode::NodeData {
    public:
        ShapeMeshProvider *pMeshProvider;
        virtual bool PropagateUp(ContextImpl::Entry *entry) const;
    };
};
// src: PC_PDB_2019 0x1421e16b0
bool TreeShape::NodeData::PropagateUp(ContextImpl::Entry *entry) const {
    Rect<float> bounds, parentBounds, orgBounds;
    if (!AproxLocalBounds.IsEmpty())
        bounds = AproxLocalBounds;
    else if (pMeshProvider)
        bounds = pMeshProvider->provider.GetIdentityBounds();
    if (!bounds.IsEmpty()) {
        orgBounds = bounds;
        expandByFilterBounds(&bounds, false);
        if (!Is3D())
            parentBounds = reinterpret_cast<const Matrix2x4<float> &>(M34).EncloseTransform(bounds);
        else
            parentBounds = M34.EncloseTransform(bounds);
    }
    if (bounds == AproxLocalBounds && parentBounds == bounds)
        return false;
    NodeData *data = static_cast<NodeData *>(entry->writable(8));
    data->AproxLocalBounds = bounds;
    data->AproxParentBounds = parentBounds;
    data->updateOriginalBoundState(orgBounds);
    return (Flags & 1) != 0;
}
}
}
}   // namespace ns_Scaleform_Render_TreeShape_NodeData_PropagateUp

// @f4 0x1421e1c20  Scaleform/render/Render_TreeShape.cpp:302
namespace ns_Scaleform_Render_TreeCacheShape_UpdateTransform {
// src: PC_PDB_2019 0x1421e1c20 (function name, class names)
// src: PDB 1.10.155 (member, parameter and local names, layouts, base classes, virtual slots, enum values, helpers)
namespace Scaleform
{
    template <class T> struct ListNode;
    template <class T, class B> class List;

    namespace Render
    {
        template <class T> class RectData;
        template <class T> class Rect;
        template <class T> class Matrix2x4Data;
        template <class T> class Matrix2x4;
        template <class T> class Matrix3x4Data;
        template <class T> class Matrix3x4;

        // src: PDB 1.10.155 (members; 16-byte alignment as the library declares it)
        template <>
        class RectData<float>
        {
        public:
            __declspec(align(16)) float x1;
            float y1;
            float x2;
            float y2;
        };

        // src: PDB 1.10.155 (base, SetRect, operator=)
        template <>
        class Rect<float> : public RectData<float>
        {
        public:
            void SetRect(float left, float top, float right, float bottom)
            {
                x1 = left;
                y1 = top;
                x2 = right;
                y2 = bottom;
            }
            void SetRect(const Rect& rect) { SetRect(rect.x1, rect.y1, rect.x2, rect.y2); }

            const Rect& operator=(const Rect& rect)
            {
                SetRect(rect);
                return *this;
            }
        };

        // src: PDB 1.10.155 (member; 16-byte alignment as the library declares it)
        template <>
        class Matrix2x4Data<float>
        {
        public:
            __declspec(align(16)) float M[2][4];
        };

        template <>
        class Matrix2x4<float> : public Matrix2x4Data<float>
        {
        };

        // src: PDB 1.10.155 (member; 16-byte alignment as the library declares it)
        template <>
        class Matrix3x4Data<float>
        {
        public:
            __declspec(align(16)) float M[3][4];
        };

        // src: PDB 1.10.155 (base, Set, operator=)
        template <>
        class Matrix3x4<float> : public Matrix3x4Data<float>
        {
        public:
            void Set(const float* values, int count) { memcpy(M, values, count * sizeof(float)); }
            void Set(const Matrix3x4& matrix) { Set(&matrix.M[0][0], 12); }

            const Matrix3x4& operator=(const Matrix3x4& matrix)
            {
                Set(matrix);
                return *this;
            }
        };

        // src: PDB 1.10.155 (enum values)
        enum TransformFlags
        {
            TF_NeedCull = 0x10,
            TF_CullCxform = 0x20,
            TF_Has3D = 0x80
        };

        // src: PDB 1.10.155 (enum value)
        enum TreeNodeFlags
        {
            NF_ExpandedBounds = 0x400
        };

        // src: PDB 1.10.155 (members, constructor, SetMatrix3D, GetMat3DDirect)
        struct TransformArgs
        {
            TransformArgs(const TransformArgs& source, const Matrix2x4<float>& matrix);

            void SetMatrix3D(const Matrix3x4<float>& matrix) { Mat3D = matrix; }
            const Matrix3x4<float>& GetMat3DDirect() const { return Mat3D; }

            Rect<float> CullRect;
            Matrix3x4<float> Mat3D;
            uint8_t unknown040[0x60];
            Matrix2x4<float> Mat;
            uint8_t unknown0c0[0x20];
        };

        // src: PDB 1.10.155 (NodeData)
        class TreeNode
        {
        public:
            class NodeData;
        };

        // src: PDB 1.10.155 (member)
        class TreeNode::NodeData
        {
        public:
            uint8_t unknown000[0x80];
            Rect<float> AproxParentBounds;
        };

        class TreeCacheNode;
    }

    // src: PDB 1.10.155 (members)
    template <>
    struct ListNode<Render::TreeCacheNode>
    {
        Render::TreeCacheNode* pPrev;
        Render::TreeCacheNode* pNext;
    };

    // src: PDB 1.10.155 (member, GetFirst, IsNull)
    template <>
    class List<Render::TreeCacheNode, Render::TreeCacheNode>
    {
    public:
        Render::TreeCacheNode* GetFirst() { return Root.pNext; }
        bool IsNull(const Render::TreeCacheNode* p) const;

        ListNode<Render::TreeCacheNode> Root;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (bases, members, slots, flag accessors, updateCulling)
        struct CacheNodeVptr { virtual ~CacheNodeVptr(); };
        class TreeCacheNode : public CacheNodeVptr, public ListNode<TreeCacheNode>
        {
        public:
            virtual ~TreeCacheNode();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknownVirtual018();
            virtual void UpdateTransform(const TreeNode::NodeData* nodeData, const TransformArgs& t,
                                         TransformFlags flags) = 0;

            unsigned int GetFlags() const { return Flags; }
            void SetFlags(unsigned int flags) { Flags = static_cast<unsigned short>(flags); }

            TransformFlags updateCulling(const TreeNode::NodeData* nodeData, const TransformArgs& t,
                                         Rect<float>* cullRect, TransformFlags flags);

            uint8_t unknown018[0x32];
            unsigned short Flags;
            uint8_t unknown04c[0x14];
            Rect<float> SortParentBounds;
        };
    }

    inline bool List<Render::TreeCacheNode, Render::TreeCacheNode>::IsNull(const Render::TreeCacheNode* p) const
    {
        return p == static_cast<const Render::TreeCacheNode*>(&Root);
    }

    namespace Render
    {
        // src: PDB 1.10.155 (base, UpdateTransform)
        class TreeCacheShapeLayer : public TreeCacheNode
        {
        public:
            virtual void UpdateTransform(const TreeNode::NodeData* nodeData, const TransformArgs& t,
                                         TransformFlags flags);
        };

        // src: PDB 1.10.155 (base, member)
        class TreeCacheContainer : public TreeCacheNode
        {
        public:
            List<TreeCacheNode, TreeCacheNode> Children;
        };

        // src: PDB 1.10.155 (base, UpdateTransform)
        class TreeCacheShape : public TreeCacheContainer
        {
        public:
            virtual void UpdateTransform(const TreeNode::NodeData* shapeData, const TransformArgs& t,
                                         TransformFlags flags);
        };

        void TreeCacheShape::UpdateTransform(const TreeNode::NodeData* shapeData, const TransformArgs& t,
                                             TransformFlags flags)
        {
            TransformArgs args(t, t.Mat);
            if (flags & TF_Has3D)
            {
                args.SetMatrix3D(t.GetMat3DDirect());
            }

            updateCulling(shapeData, t, &args.CullRect, TransformFlags(flags | TF_CullCxform));

            SortParentBounds = shapeData->AproxParentBounds;
            SetFlags(GetFlags() & ~NF_ExpandedBounds);

            flags = TransformFlags(flags & ~TF_NeedCull);

            TreeCacheNode* node = Children.GetFirst();
            while (!Children.IsNull(node))
            {
                TreeCacheShapeLayer* layer = static_cast<TreeCacheShapeLayer*>(node);
                layer->TreeCacheShapeLayer::UpdateTransform(shapeData, args, flags);
                node = node->pNext;
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_TreeCacheShape_UpdateTransform

// @f4 0x1421e1d60  Scaleform/render/Render_TreeShape.cpp:783
namespace ns_Scaleform_Render_TreeCacheShapeLayer_UpdateTransform {
namespace Scaleform {
namespace Render {

template<class T>
class Rect {
public:
    T x1, y1, x2, y2;

    Rect(const Rect& other) : x1(other.x1), y1(other.y1), x2(other.x2), y2(other.y2) {}

    void SetRect(T left, T top, T right, T bottom) {
        x1 = left;
        y1 = top;
        x2 = right;
        y2 = bottom;
    }
};

template<class T>
class __declspec(align(16)) Matrix2x4 {
public:
    T M[2][4];

    Matrix2x4() {}

    Matrix2x4(const Matrix2x4& other) { *this = other; }

    Matrix2x4& operator=(const Matrix2x4& other) {
        M[0][0] = other.M[0][0];
        M[0][1] = other.M[0][1];
        M[0][2] = other.M[0][2];
        M[0][3] = other.M[0][3];
        M[1][0] = other.M[1][0];
        M[1][1] = other.M[1][1];
        M[1][2] = other.M[1][2];
        M[1][3] = other.M[1][3];
        return *this;
    }
};

template<class T> class Matrix4x4;
class Renderer2DImpl;
class ShapeMeshProvider;
class MeshKey;
class TreeCacheRoot;
class BundleEntryRange;

class TreeNode {
public:
    class NodeData {
    public:
        uint8_t nodeState[0x70];
        Rect<float> ApproxLocalBounds;
        Rect<float> ApproxParentBounds;
    };
};

class TreeShape : public TreeNode {
public:
    class NodeData : public TreeNode::NodeData {
    public:
        ShapeMeshProvider* pShape;
        float MorphRatio;
    };
};

enum TransformFlags {
    TF_Matrix = 1,
    TF_Cull = 0x20,
    TF_3D = 0x80
};

enum EdgeAAMode {
    EdgeAA_On = 4,
    EdgeAA_Mask = 0xc
};

struct TransformArgs {
    Rect<float> CullRect;
    uint8_t transform3DState[0x90];
    Matrix2x4<float> Mat2D;

    const Matrix4x4<float>& GetViewProj() const;
};

namespace MatrixPoolImpl {

struct DataHeader {
    uint8_t header[0xf];
    uint8_t Format;

    enum { Format_3D = 0x10 };
};

struct EntryHandle {
    DataHeader* pHeader;
};

class HMatrix {
public:
    bool Has3D() const { return (pHandle->pHeader->Format & DataHeader::Format_3D) != 0; }
    void SetMatrix2D(const Matrix2x4<float>& matrix);

private:
    EntryHandle* pHandle;
};

} // namespace MatrixPoolImpl

class Bundle;
struct BundleEntry {
    uint8_t linksAndSortKey[0x28];
    Bundle* pBundle;
    uint8_t updateState[0x10];
};

class Bundle {
public:
    virtual ~Bundle();
    virtual void InsertEntry(size_t index, BundleEntry* entry);
    virtual void RemoveEntries(size_t index, size_t count);
    virtual void UpdateMesh(BundleEntry* entry);
};

struct LayerNodeVptr { virtual ~LayerNodeVptr(); };
class TreeCacheNode : public LayerNodeVptr {
public:
    virtual ~TreeCacheNode();
    virtual void HandleChanges(unsigned changes);
    virtual void UpdateChildSubtree(const TreeNode::NodeData* data, unsigned short flags);
    virtual void HandleRemoveNode();
    virtual void UpdateTransform(const TreeNode::NodeData* data, const TransformArgs& args, TransformFlags flags) = 0;
    virtual void propagateMaskFlag(unsigned flags);
    virtual void propagateScale9Flag(unsigned flags);
    virtual void propagateEdgeAA(EdgeAAMode mode);
    virtual void propagate3DFlag(unsigned flags);
    virtual void GetChildIterator();
    virtual bool GetPatternChain(BundleEntryRange* chain, unsigned flags);
    virtual bool IsPatternChainValid() const;
    virtual void forceUpdateImages();

    TransformFlags updateCulling(const TreeNode::NodeData* data, const TransformArgs& args, Rect<float>* clip,
                                 TransformFlags flags);

protected:
    enum { NF_PartOfMask = 0x40, NF_PartOfScale9 = 0x80, NF_BoundsValid = 0x400 };

    uint8_t listLinks[0x10];
    TreeCacheRoot* pRoot;
    TreeNode* pNode;
    Renderer2DImpl* pRenderer;
    uint8_t hierarchy[0x1a];
    uint16_t Flags;
    uint8_t updateState[0x14];
    Rect<float> SortParentBounds;
};

class TreeCacheMeshBase : public TreeCacheNode {
protected:
    virtual void ComputeFinalMatrix(const TransformArgs& args, TransformFlags flags);

    BundleEntry SortEntry;
    MatrixPoolImpl::HMatrix M;
};

class TreeCacheShapeLayer : public TreeCacheMeshBase {
public:
    virtual void UpdateTransform(const TreeNode::NodeData* data, const TransformArgs& args, TransformFlags flags);
    void getShapeMatrixFrom3D(const TreeShape::NodeData* data, Matrix2x4<float>* matrix, const Matrix4x4<float>& viewProj) const;

private:
    bool updateMeshKey(Renderer2DImpl* renderer, ShapeMeshProvider* provider, float morphRatio,
                       const Matrix2x4<float>& matrix, unsigned meshFlags, unsigned* keyFlags);
    void updateTexture0Matrix();

    enum { MeshGen_EdgeAA = 1, MeshGen_Mask = 2, MeshGen_Scale9 = 8 };
    enum { KeyTypeMask = 7, KeyTypeHintedStroke = 3 };

    MeshKey* pMeshKey;
};

// src: shared symbol map, 0x1421e1d60
void TreeCacheShapeLayer::UpdateTransform(const TreeNode::NodeData* nodeData, const TransformArgs& t, TransformFlags flags) {
    __declspec(align(16)) Rect<float> cullRect(t.CullRect);
    updateCulling(nodeData, t, &cullRect, static_cast<TransformFlags>(flags | TF_Cull));
    const Rect<float>& bounds = nodeData->ApproxParentBounds;
    SortParentBounds.SetRect(bounds.x1, bounds.y1, bounds.x2, bounds.y2);
    Flags &= ~NF_BoundsValid;
    ComputeFinalMatrix(t, flags);

    if ((flags & TF_Matrix) && pMeshKey) {
        const TreeShape::NodeData* shapeData = static_cast<const TreeShape::NodeData*>(nodeData);
        unsigned meshKeyFlags = 0;
        bool meshChanged = false;
        Matrix2x4<float> mat;
        if ((flags & TF_3D) && pRoot) {
            getShapeMatrixFrom3D(shapeData, &mat, t.GetViewProj());
        } else {
            mat = t.Mat2D;
        }

        unsigned meshFlags = 0;
        if (Flags & NF_PartOfMask) {
            meshFlags = MeshGen_Mask;
        } else if ((Flags & EdgeAA_Mask) == EdgeAA_On) {
            meshFlags = MeshGen_EdgeAA;
        }
        if (Flags & NF_PartOfScale9) {
            meshFlags |= MeshGen_Scale9;
        }

        if (updateMeshKey(pRenderer, shapeData->pShape, shapeData->MorphRatio, mat, meshFlags, &meshKeyFlags)) {
            meshChanged = true;
            if (shapeData->MorphRatio != 0.0f) {
                updateTexture0Matrix();
            }
        }

        if (!M.Has3D() && (meshKeyFlags & KeyTypeMask) == KeyTypeHintedStroke) {
            Matrix2x4<float> m2(t.Mat2D);
            const float x = m2.M[0][3];
            const float y = m2.M[1][3];
            m2.M[0][3] = floorf(x + (x < 0.0f ? -0.5f : 0.5f));
            m2.M[1][3] = floorf(y + (y < 0.0f ? -0.5f : 0.5f));
            M.SetMatrix2D(m2);
        }

        if (SortEntry.pBundle && meshChanged) {
            SortEntry.pBundle->UpdateMesh(&SortEntry);
        }
    }
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_TreeCacheShapeLayer_UpdateTransform

// @f4 0x1421e2780  Scaleform/render/Render_TreeShape.cpp:750
namespace ns_Scaleform_Render_TreeCacheShapeLayer_getShapeMatrixFrom3D {
namespace Scaleform {
namespace Render {

template<class T>
class Rect {
public:
    T x1, y1, x2, y2;
};

template<class T>
class __declspec(align(16)) Matrix2x4 {
public:
    Matrix2x4& SetParlToParl(const T* source, const T* destination);

    T GetDeterminant() const
    {
        return M[0][0] * M[1][1] - M[0][1] * M[1][0];
    }

    T GetScale() const
    {
        const T diagonal = 0.7071067811865475244f;
        const T x = M[0][1] * diagonal + M[0][0] * diagonal;
        const T y = M[1][1] * diagonal + M[1][0] * diagonal;
        return sqrtf(x * x + y * y);
    }

    void ClearNonScaleTerms()
    {
        M[0][1] = 0;
        M[0][2] = 0;
        M[0][3] = 0;
        M[1][0] = 0;
        M[1][2] = 0;
        M[1][3] = 0;
    }

    T M[2][4];
};

template<class T>
class __declspec(align(16)) Matrix3x4 {
    T M[3][4];
};

template<class T>
class __declspec(align(16)) Matrix4x4 {
public:
    void MultiplyMatrix(const Matrix4x4& lhs, const Matrix3x4<T>& rhs);
    void TransformHomogeneousAndScaleCorners(const Rect<T>& bounds, T width, T height, T* corners) const;

private:
    T M[4][4];
};

namespace MatrixPoolImpl {

struct ElementsInfo {
    uint8_t OtherOffsets[4];
    uint8_t MatrixOffset;
};

extern "C" const ElementsInfo Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[16];
extern "C" const Matrix3x4<float> Scaleform_Render_Matrix3x4_float_Identity;

struct DataHeader {
    const Matrix3x4<float>& GetMatrix3D() const
    {
        const int matrixOffset = GetElementInfo().MatrixOffset * 16;
        const char* elements = reinterpret_cast<const char*>(this + 1);
        return *reinterpret_cast<const Matrix3x4<float>*>(elements + matrixOffset);
    }

    const ElementsInfo& GetElementInfo() const
    {
        return Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[Format & ElementMask];
    }

    enum { ElementMask = 0xf };
    char HeaderFields[0xf];
    uint8_t Format;
};

struct EntryHandle {
    const DataHeader* Header;
};

class HMatrix {
public:
    bool Has3D() const
    {
        return ((Handle->Header->Format >> Matrix3DFlagBit) & 1) != 0;
    }

    const Matrix3x4<float>& GetMatrix3D() const
    {
        if (!Has3D())
            return Scaleform_Render_Matrix3x4_float_Identity;

        return Handle->Header->GetMatrix3D();
    }

private:
    enum { Matrix3DFlagBit = 4 };
    const EntryHandle* Handle;
};

} // namespace MatrixPoolImpl

class MeshBase;
class VertexOutput;

class MeshProvider {
public:
    virtual ~MeshProvider();
    virtual void AddRef();
    virtual void Release();
    virtual bool GetData(MeshBase*, VertexOutput*, unsigned);
    virtual void OnEvict(MeshBase*);
    virtual Rect<float> GetIdentityBounds() const;
};

class MeshProviderRefCount {
protected:
    virtual ~MeshProviderRefCount();

private:
    unsigned RefCount;
};

class ShapeMeshProvider : public MeshProviderRefCount, public MeshProvider {
public:
    unsigned GetLayerStroke(unsigned layer) const { return DrawLayers[layer].StrokeStyle; }

private:
    struct DrawLayer {
        unsigned ShapePos;
        unsigned FillCount;
        unsigned FillIndex;
        unsigned StrokeStyle;
        unsigned ImageType;
    };

    char KeySupportFields[0x10];
    const DrawLayer* DrawLayers;
};

class TreeShape {
public:
    class NodeData {
    public:
        char TreeNodeFields[0x90];
        const ShapeMeshProvider* MeshProvider;
    };
};

class Viewport {
public:
    int BufferWidth, BufferHeight;
    int Left, Top, Width, Height;
};

class TreeRoot {
public:
    class NodeData {
    public:
        char ContainerFields[0xa0];
        Viewport View;
    };
};

namespace ContextImpl {

struct Entry {
    char EntryFields[0x38];
};

struct SnapshotPage {
    char SnapshotFields[0x28];
    uintptr_t TaggedData[72];
};

struct EntryPage {
    char PageFields[0x28];
    const SnapshotPage* Display;
    void* ChangePage;
    Entry Entries[72];
};

} // namespace ContextImpl

class TreeCacheRoot {
public:
    const TreeRoot::NodeData* GetDisplayData() const
    {
        const uintptr_t address = reinterpret_cast<uintptr_t>(Node);
        const uintptr_t pageAddress = address & ~uintptr_t(4095);
        const ContextImpl::EntryPage* page = reinterpret_cast<const ContextImpl::EntryPage*>(pageAddress);
        const ptrdiff_t entryOffset = address - pageAddress - offsetof(ContextImpl::EntryPage, Entries);
        const unsigned index = static_cast<unsigned>(entryOffset / ptrdiff_t(sizeof(ContextImpl::Entry)));
        const uintptr_t data = page->Display->TaggedData[index];
        return reinterpret_cast<const TreeRoot::NodeData*>(data & ~uintptr_t(1));
    }

private:
    char CacheFields[0x20];
    const ContextImpl::Entry* Node;
};

struct ToleranceParams {
    float OtherTolerances[16];
    float MinDet3D;
    float MinScale3D;
};

struct Renderer2DImpl {
    char RenderFields[0xcd8];
    ToleranceParams Tolerances;
};

class TreeCacheShapeLayer {
public:
    void getShapeMatrixFrom3D(const TreeShape::NodeData* shape, Matrix2x4<float>* matrix,
                              const Matrix4x4<float>& viewProj) const;

private:
    char CacheLinks[0x18];
    const TreeCacheRoot* Root;
    const ContextImpl::Entry* Node;
    const Renderer2DImpl* Renderer;
    char MeshFields[0x80];
    MatrixPoolImpl::HMatrix Matrix;
    char ShapeLayerFields[0x14];
    unsigned Layer;
};

struct ShapeProjectionWorkspace {
    explicit ShapeProjectionWorkspace(const ShapeMeshProvider* mesh)
        : Bounds(mesh->GetIdentityBounds())
    {
    }

    float ShapeCorners[6];
    __declspec(align(16)) Rect<float> Bounds;
    Matrix4x4<float> Projected;
    __declspec(align(16)) float ProjectedCorners[8];
};

// src: PC_PDB_2019 0x1421e2780
void TreeCacheShapeLayer::getShapeMatrixFrom3D(const TreeShape::NodeData* nd, Matrix2x4<float>* mat,
                                               const Matrix4x4<float>& viewProj) const
{
    ShapeProjectionWorkspace projection(nd->MeshProvider);
    const ToleranceParams& tolerances = Renderer->Tolerances;
    projection.Projected.MultiplyMatrix(viewProj, Matrix.GetMatrix3D());

    const Viewport& viewport = Root->GetDisplayData()->View;
    projection.Projected.TransformHomogeneousAndScaleCorners(
        projection.Bounds, static_cast<float>(viewport.Width), static_cast<float>(viewport.Height),
        projection.ProjectedCorners);

    projection.ShapeCorners[0] = projection.Bounds.x1;
    projection.ShapeCorners[1] = projection.Bounds.y1;
    projection.ShapeCorners[2] = projection.Bounds.x2;
    projection.ShapeCorners[3] = projection.Bounds.y1;
    projection.ShapeCorners[4] = projection.Bounds.x2;
    projection.ShapeCorners[5] = projection.Bounds.y2;
    mat->SetParlToParl(projection.ShapeCorners, projection.ProjectedCorners);

    if (fabsf(mat->GetDeterminant()) < tolerances.MinDet3D) {
        const float scale = mat->GetScale();
        mat->ClearNonScaleTerms();
        mat->M[0][0] = scale;
        mat->M[1][1] = scale;
    }

    if (nd->MeshProvider->GetLayerStroke(Layer)) {
        float strokeScale = mat->GetScale();
        const float minScale = tolerances.MinScale3D;
        if (strokeScale < minScale)
            strokeScale = minScale;
        mat->M[0][0] = strokeScale;
        mat->M[1][1] = strokeScale;
        mat->ClearNonScaleTerms();
    }
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_TreeCacheShapeLayer_getShapeMatrixFrom3D

// @f4 0x1421e32a0  Scaleform/render/Render_TreeShape.cpp:495
namespace ns_Scaleform_Render_TreeCacheShapeLayer_updateTexture0Matrix {
namespace Scaleform
{
    namespace Render
    {
        // src: Scaleform SDK (Matrix2x4<float>; the default constructor stores the identity rows)
        template <typename T>
        class Matrix2x4
        {
        public:
            Matrix2x4()
            {
                _mm_store_ps(M[0], _mm_setr_ps(1.0f, 0.0f, 0.0f, 0.0f));
                _mm_store_ps(M[1], _mm_setr_ps(0.0f, 1.0f, 0.0f, 0.0f));
            }

            __declspec(align(16)) T M[2][4];
        };
        typedef Matrix2x4<float> Matrix2F;

        class MeshBase;

        // src: Scaleform SDK (MeshProvider interface; only the slot this function calls is named)
        class MeshProvider
        {
        public:
            virtual ~MeshProvider();
            virtual void VirtualSlot01();
            virtual void VirtualSlot02();
            virtual void VirtualSlot03();
            virtual void VirtualSlot04();
            virtual void VirtualSlot05();
            virtual void VirtualSlot06();
            virtual void VirtualSlot07();
            virtual void VirtualSlot08();
            virtual void VirtualSlot09();
            virtual void VirtualSlot10();
            virtual void VirtualSlot11();
            virtual void GetFillMatrix(MeshBase* mesh, Matrix2F* matrix, unsigned layer, unsigned fillIndex, unsigned meshGenFlags);  // slot 12
        };

        // src: Scaleform SDK (RefCountImpl part of the provider: vtable and reference count)
        class ShapeMeshProviderRefCount
        {
        public:
            virtual ~ShapeMeshProviderRefCount();

            int RefCount;  // 08
        };

        // src: PC_PDB_2019 (ShapeMeshProvider; MeshProvider base at +0x10)
        class ShapeMeshProvider : public ShapeMeshProviderRefCount, public MeshProvider
        {
        };

        // src: Scaleform SDK (MeshKey, reduced)
        class MeshKey
        {
        public:
            char unk00[0x18];
            MeshBase* pMesh;  // 18
        };

        // src: Scaleform SDK (MatrixPoolImpl::HMatrix)
        namespace MatrixPoolImpl
        {
            class HMatrix
            {
            public:
                void SetTextureMatrix(const Matrix2F& m, unsigned index);

                void* pHandle;
            };
        }

        class TreeCacheRenderer
        {
        public:
            char unk00[0x20];
            void* pHal;  // 20
        };

        class TreeCacheRoot
        {
        public:
            char unk00[0x68];
            TreeCacheRenderer* pRenderer;  // 68
        };

        template <class C>
        class Ptr
        {
        public:
            C* operator->() const { return pObject; }

            C* pObject;
        };

        // src: Scaleform SDK (TreeCacheNode flags)
        enum
        {
            NF_EdgeAA_Mask = 0x0C,
            NF_EdgeAA_On = 0x04,
            NF_PartOfMask = 0x40,
            NF_PartOfScale9 = 0x80,
        };

        // src: Scaleform SDK (mesh generation flags)
        enum
        {
            Mesh_EdgeAA = 0x01,
            Mesh_Mask = 0x02,
            Mesh_Scale9 = 0x08,
        };

        // src: PC_PDB_2019 (TreeCacheShapeLayer, 208 bytes; TreeCacheNode/TreeCacheMeshBase parts reduced)
        class TreeCacheShapeLayer
        {
        public:
            ShapeMeshProvider* GetMeshProvider() const;

            unsigned GetMeshGenFlags() const
            {
                unsigned flags = 0;
                if (Flags & NF_PartOfMask)
                    flags = Mesh_Mask;
                else if ((Flags & NF_EdgeAA_Mask) == NF_EdgeAA_On)
                    flags = Mesh_EdgeAA;
                if (Flags & NF_PartOfScale9)
                    flags |= Mesh_Scale9;
                return flags;
            }

        private:
            void updateTexture0Matrix();

        public:
            char unk00[0x4a];
            unsigned short Flags;            // 4a
            char unk4c[0x98 - 0x4c];
            TreeCacheRoot* pRoot;            // 98
            char unka0[0xb0 - 0xa0];
            MatrixPoolImpl::HMatrix M;       // b0
            Ptr<MeshKey> pMeshKey;           // b8
            void* pGradient;                 // c0
            bool ComplexShape;               // c8
            unsigned Layer;                  // cc
        };

        // src: PC_PDB_2019 0x1421e32a0
        void TreeCacheShapeLayer::updateTexture0Matrix()
        {
            if (!ComplexShape && pRoot && pRoot->pRenderer->pHal) {
                Matrix2F tm;
                GetMeshProvider()->GetFillMatrix(pMeshKey->pMesh, &tm, Layer, 0, GetMeshGenFlags());
                M.SetTextureMatrix(tm, 0);
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_TreeCacheShapeLayer_updateTexture0Matrix
