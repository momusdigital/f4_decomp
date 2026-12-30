// Functions of Scaleform/render/Render_TreeCacheNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include "stddef.h"

// @f4 0x142360430  Scaleform/render/Render_TreeCacheNode.cpp:782
namespace ns_Scaleform_Render_TreeCacheNode_CalcViewMatrix_Matrix3x4 {
namespace Scaleform {
namespace Render {

template <class T>
class Matrix3x4 {
public:
    Matrix3x4(const Matrix3x4& other) { memcpy(M, other.M, sizeof(M)); }

    Matrix3x4& operator=(const Matrix3x4& other)
    {
        memcpy(M, other.M, sizeof(M));
        return *this;
    }

    void MultiplyMatrix(const Matrix3x4& left, const Matrix3x4& right);

    void Append(const Matrix3x4& next)
    {
        MultiplyMatrix(next, Matrix3x4(*this));
    }

private:
    T M[3][4];
};

template <class T>
class Matrix4x4 {
public:
    Matrix4x4() {}
    Matrix4x4(const Matrix4x4& other) { *this = other; }

    Matrix4x4& operator=(const Matrix4x4& other)
    {
        for (unsigned row = 0; row < 4; ++row) {
            memcpy(&M[row][0], &other.M[row][0], sizeof(T));
            memcpy(&M[row][1], &other.M[row][1], sizeof(T));
            memcpy(&M[row][2], &other.M[row][2], sizeof(T));
            memcpy(&M[row][3], &other.M[row][3], sizeof(T));
        }
        return *this;
    }

    void MultiplyMatrix(const Matrix4x4& left, const Matrix3x4<T>& right);

    Matrix4x4 operator*(const Matrix3x4<T>& right) const
    {
        Matrix4x4 result;
        result.MultiplyMatrix(*this, right);
        return result;
    }

private:
    T M[4][4];
};

extern const Matrix4x4<float> Scaleform_Render_Matrix4x4_float_Identity;

enum StateType {
    State_ViewMatrix3D = 5,
    State_ProjectionMatrix3D = 6
};

template <class Matrix>
struct MatrixStateData {
    uint64_t RefCountStorage[2];
    Matrix Value;
};

class State {
public:
    template <class Matrix>
    Matrix GetMatrix() const
    {
        return static_cast<const MatrixStateData<Matrix>*>(Data)->Value;
    }

private:
    const void* Interface;
    const void* Data;
};

class StateBag {
public:
    const State* GetState(StateType type) const;

private:
    uintptr_t CountOrInterface;
    uintptr_t StateStorage;
};

struct NodeData {
    uint64_t RefCountStorage;
    uint16_t NodeType;
    uint16_t Flags;
    uint32_t MatrixPadding;
    Matrix3x4<float> Matrix;
    StateBag States;

    bool HasViewMatrix3D() const { return (Flags >> 11) & 1; }
    bool HasProjectionMatrix3D() const { return (Flags >> 12) & 1; }
};

namespace ContextImpl {

struct EntryPage;

struct Entry {
    const EntryPage* GetPage() const;
    const NodeData* GetDisplayData() const;
    unsigned GetIndex(const EntryPage* page) const;

    uint64_t EntryStorage[7];
};

struct SnapshotPage {
    uint64_t PageHeader[5];
    uintptr_t Entries[72];
};

struct EntryPage {
    uint64_t PageHeader[5];
    const SnapshotPage* Display;
    uint64_t PageMetadata;
    Entry Entries[72];
    const NodeData* GetDisplayData(unsigned index) const
    {
        return reinterpret_cast<const NodeData*>(Display->Entries[index] & ~uintptr_t(1));
    }
};

inline const EntryPage* Entry::GetPage() const
{
    return reinterpret_cast<const EntryPage*>(reinterpret_cast<uintptr_t>(this) & ~uintptr_t(0xfff));
}

inline unsigned Entry::GetIndex(const EntryPage* page) const
{
    return static_cast<unsigned>(this - page->Entries);
}

struct EntryRef {
    explicit EntryRef(const Entry* entry) : Page(entry->GetPage()), Index(entry->GetIndex(Page)) {}

    const NodeData* GetDisplayData() const { return Page->GetDisplayData(Index); }

    const EntryPage* Page;
    unsigned Index;
};

inline const NodeData* Entry::GetDisplayData() const
{
    return EntryRef(this).GetDisplayData();
}

}

class TreeCacheNode {
public:
    void CalcViewMatrix(Matrix3x4<float>* model, Matrix4x4<float>* viewProjection) const;

private:
    uint64_t CacheStorage[4];
    const ContextImpl::Entry* Entry;
    uint64_t CacheMetadata;
    const TreeCacheNode* Parent;
};

// src: PC_PDB_2019 0x142360430
void TreeCacheNode::CalcViewMatrix(Matrix3x4<float>* const pviewMatrix, Matrix4x4<float>* const pviewProj) const
{
    const NodeData* data = Entry ? Entry->GetDisplayData() : 0;
    const State* view = data && data->HasViewMatrix3D() ? data->States.GetState(State_ViewMatrix3D) : 0;
    const State* projection = data && data->HasProjectionMatrix3D() ? data->States.GetState(State_ProjectionMatrix3D) : 0;

    *pviewMatrix = data->Matrix;
    const TreeCacheNode* node = this;
    while (node->Parent) {
        node = node->Parent;
        pviewMatrix->Append(node->Entry->GetDisplayData()->Matrix);
        if (!view && node->Entry->GetDisplayData()->HasViewMatrix3D())
            view = node->Entry->GetDisplayData()->States.GetState(State_ViewMatrix3D);
        if (!projection && node->Entry->GetDisplayData()->HasProjectionMatrix3D())
            projection = node->Entry->GetDisplayData()->States.GetState(State_ProjectionMatrix3D);
    }

    if (view && projection)
        *pviewProj = projection->GetMatrix<Matrix4x4<float> >() * view->GetMatrix<Matrix3x4<float> >();
    else
        *pviewProj = Scaleform_Render_Matrix4x4_float_Identity;
}

}
}
}   // namespace ns_Scaleform_Render_TreeCacheNode_CalcViewMatrix_Matrix3x4

// @f4 0x1423612b0  Scaleform/render/Render_TreeCacheNode.cpp:849
namespace ns_Scaleform_Render_TreeCacheNode_GetViewProj {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TreeCacheNode.cpp, TreeCacheNode::GetViewProj
// src: PC_PDB_2019 0x1423612b0

extern "C" void* memcpy(void*, const void*, size_t);

namespace Scaleform { namespace Render {

typedef size_t UPInt;

template<class T> class Matrix3x4
{
public:
    T M[3][4];
    Matrix3x4(const T pVals[3][4]) { Set(&pVals[0][0], 12); }
    void Set(const T* pVals, int count)
    {
        memcpy(M, pVals, count * sizeof(T));
    }
};
typedef Matrix3x4<float> Matrix3F;

template<class T> class Matrix4x4
{
public:
    T M[4][4];
    Matrix4x4() {}
    Matrix4x4(const T pVals[4][4]) { Set(&pVals[0][0], 16); }
    Matrix4x4(const Matrix4x4& mat) { *this = mat; }
    Matrix4x4(const Matrix4x4& m1, const Matrix3x4<T>& m2) { MultiplyMatrix(m1, m2); }
    void Set(const T* pVals, int count)
    {
        memcpy(M, pVals, count * sizeof(T));
    }
    void MultiplyMatrix(const Matrix4x4& m1, const Matrix3x4<T>& m2);
};
typedef Matrix4x4<float> Matrix4F;

extern Matrix4F Scaleform_Render_Matrix4x4_float_Identity;

enum StateType
{
    State_ViewMatrix3D = 5,
    State_ProjectionMatrix3D = 6
};

class State
{
public:
    const void* pInterface;
    void*       pData;
    void* GetData() const { return pData; }
};

struct Matrix3FRef
{
    char     pad[0x10];
    Matrix3F Mat;
};

struct Matrix4FRef
{
    char     pad[0x10];
    Matrix4F Mat;
};

class ViewMatrix3DState : public State
{
public:
    static StateType GetType_Static() { return State_ViewMatrix3D; }
    const Matrix3FRef* GetViewMatrix3D() const { return (const Matrix3FRef*)GetData(); }
};

class ProjectionMatrix3DState : public State
{
public:
    static StateType GetType_Static() { return State_ProjectionMatrix3D; }
    const Matrix4FRef* GetProjectionMatrix3D() const { return (const Matrix4FRef*)GetData(); }
};

class StateBag
{
public:
    const State* GetState(StateType state) const;
    template<class S>
    const S* GetState() const
    {
        return static_cast<const S*>(GetState(S::GetType_Static()));
    }
};

struct Entry { char pad[56]; };
struct EntryData {};
struct SnapshotPage
{
    char       pad[0x28];
    EntryData* pData[1];
    inline EntryData* GetCleanData(unsigned index) { return (EntryData*)(((UPInt)pData[index]) & ~(UPInt)1); }
};
struct EntryPage
{
    char          pad[0x28];
    SnapshotPage* pDisplaySnapshotPage;
    char          pad1[8];
    Entry         Entries[1];
};
class EntryRef
{
    EntryPage* pPage;
    unsigned   Index;
public:
    inline EntryRef(const Entry* pentry)
    {
        pPage = (EntryPage*)( ((UPInt)pentry) & ~(UPInt)(0x1000 - 1) );
        Index = unsigned(pentry - &pPage->Entries[0]);
    }
    inline EntryData* GetDisplayData() const { return pPage->pDisplaySnapshotPage->GetCleanData(Index); }
};

struct NodeData
{
    char     pad0[0xa];
    unsigned short Flags;
    char     pad1[0x40 - 0xc];
    StateBag States;

    bool HasProjectionMatrix3D() const { return (Flags & 0x1000) != 0; }
    bool HasViewMatrix3D() const       { return (Flags & 0x800) != 0; }
    template<class S>
    const S* GetState() const { return States.GetState<S>(); }
};

struct TreeNode : public Entry
{
    inline const NodeData* GetDisplayData() const { return (const NodeData*)EntryRef(this).GetDisplayData(); }
};

class TreeCacheNode
{
public:
    char           pad0[0x20];
    TreeNode*      pNode;
    char           pad1[8];
    TreeCacheNode* pParent;

    inline TreeNode*       GetNode() const { return pNode; }
    inline const NodeData* GetNodeData() const { return GetNode()->GetDisplayData(); }
    inline TreeCacheNode*  GetParent() const { return pParent; }

    Matrix4F GetViewProj() const;
};

Matrix4F TreeCacheNode::GetViewProj() const
{
    const NodeData* data = GetNode() ? GetNodeData() : 0;

    const ViewMatrix3DState* viewState = data && data->HasViewMatrix3D() ? data->GetState<ViewMatrix3DState>() : 0;
    const ProjectionMatrix3DState* projState = data && data->HasProjectionMatrix3D() ? data->GetState<ProjectionMatrix3DState>() : 0;

    const TreeCacheNode* p = this;

    while(p->GetParent() && !(viewState && projState))
    {
        p = p->GetParent();

        if (!viewState && p->GetNodeData()->HasViewMatrix3D())
            viewState = p->GetNodeData()->GetState<ViewMatrix3DState>();
        if (!projState && p->GetNodeData()->HasProjectionMatrix3D())
            projState = p->GetNodeData()->GetState<ProjectionMatrix3DState>();
    }

    if ( viewState && projState )
        return Matrix4F(Matrix4F(projState->GetProjectionMatrix3D()->Mat.M), Matrix3F(viewState->GetViewMatrix3D()->Mat.M));

    return Scaleform_Render_Matrix4x4_float_Identity;
}

}}
}   // namespace ns_Scaleform_Render_TreeCacheNode_GetViewProj

// @f4 0x142362320  Scaleform/render/Render_TreeCacheNode.cpp:304
namespace ns_Scaleform_Render_TransformBounds3D {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TreeCacheNode.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142362320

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
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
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
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
}
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry
{
};
class EntryData
{
};
}}}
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
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
    typedef Matrix3x4<float> Matrix3F;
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
    enum
    {
        View_IsRenderTexture    = 1,
        View_AlphaComposite     = 2,
        View_UseScissorRect     = 4,
        View_NoSetState         = 8,
        View_Orientation_Normal = 0x00,
        View_Orientation_R90    = 0x10,
        View_Orientation_180    = 0x20,
        View_Orientation_L90    = 0x30,
        View_Orientation_Mask   = 0x30,
		View_Stereo_SplitV		= 0x40,
		View_Stereo_SplitH		= 0x80,
		View_Stereo_AnySplit    = 0xc0,
        View_RenderTextureAlpha = View_IsRenderTexture|View_AlphaComposite,
        View_HalfPixelOffset    = 0x100,
        View_NoClear            = 0x200
    };
    template< typename T >
    static RectF ScaleToViewport( T left, T top, T width, T height, RectF & bounds )
    {
        RectF viewportBounds;
        viewportBounds.x1 = scaleX((int)left, (int)width,  bounds.x1);
        viewportBounds.y1 = scaleY((int)top,  (int)height, bounds.y2);
        viewportBounds.x2 = scaleX((int)left, (int)width,  bounds.x2);
        viewportBounds.y2 = scaleY((int)top,  (int)height, bounds.y1);
        return viewportBounds;
    }
    static float scaleX(int left, int width, float x)
    {
        (left);
        return width * (x+1) / 2.f;
    }
    static float scaleY(int top, int height, float y)
    {
        (top);
        return height * (-y+1) / 2.f;
    }
};
}}
namespace Scaleform { namespace Render {
class StateData
{
public:
    class Interface
    {
    public:
        enum RefBehaviour
        {
            Ref_All,
            Ref_NoTreeNode,
            Ref_ReleaseTreeNodeOnly
        };
    };
};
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
    Matrix4x4(const Matrix4x4 &m1, const Matrix3x4<T> &m2)  { MultiplyMatrix(m1, m2); }
     void MultiplyMatrix(const Matrix4x4 &m1, const Matrix3x4<T> &m2);
     void      EncloseTransformHomogeneous(Rect<T> *pr, const Rect<T>& r) const;
};
template <typename T>
class Matrix4x4Ref: public Matrix4x4<T>, public RefCountBase<Matrix4x4<T>, Stat_Default_Mem>
{
};
typedef Matrix4x4<float>    Matrix4F;
}}
namespace Scaleform { namespace Render {
RectF TransformBounds3D( const Matrix4F& viewproj, const Viewport & vp, const Matrix3F& viewMatrix, const RectF & inputBounds, bool orient = false )
{
    RectF clipBounds;
    Matrix4F wvp(viewproj, viewMatrix);
    wvp.EncloseTransformHomogeneous(&clipBounds, inputBounds);
    switch(vp.Flags & Viewport::View_Orientation_Mask)
    {
        default:
            break;
        case Viewport::View_Orientation_L90:
        case Viewport::View_Orientation_R90:
            if ( orient )
                return Viewport::ScaleToViewport(0, 0, vp.Height, vp.Width, clipBounds);
            break;
    }
    return Viewport::ScaleToViewport(0, 0, vp.Width, vp.Height, clipBounds);
}
}}
}   // namespace ns_Scaleform_Render_TransformBounds3D

// @f4 0x142362980  Scaleform/render/Render_TreeCacheNode.cpp:973
namespace ns_Scaleform_Render_TreeCacheContainer_UpdateTransform {
namespace Scaleform {
namespace Render {

class State;
class FilterSet;
class ViewMatrix3DState;
class ProjectionMatrix3DState;
class TreeCacheRoot;
class TreeCacheNode;
struct TransformArgs;

// The node-change bits occupy the low bits of the transform flags.
enum TransformFlags {
    Transform_MatrixChanged = 0x01,
    Transform_CxformChanged = 0x02,
    Transform_Has2D = 0x40,
    Transform_Has3D = 0x80,
    Transform_ParentHasFilter = 0x100
};

enum StateType { State_Filter = 3 };

class StateBag {
public:
    const State* GetState(StateType type) const;

private:
    uintptr_t StateStorage[2];
};

class FilterState {
public:
    const FilterSet* GetFilters() const;
};

class FilterSet {
public:
    bool IsContributing() const;
};

template <class T> class Rect {
public:
    T x1, y1, x2, y2;

    Rect() {}
    Rect(const Rect& source) : x1(source.x1), y1(source.y1), x2(source.x2), y2(source.y2) {}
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

    void SetToAppend(const Matrix2x4& first, const Matrix2x4& second);

    void Set(const Matrix2x4& source)
    {
        M[0][0] = source.M[0][0];
        M[0][1] = source.M[0][1];
        M[0][2] = source.M[0][2];
        M[0][3] = source.M[0][3];
        M[1][0] = source.M[1][0];
        M[1][1] = source.M[1][1];
        M[1][2] = source.M[1][2];
        M[1][3] = source.M[1][3];
    }
};

template <class T> class Matrix3x4 {
public:
    T M[3][4];

    void MultiplyMatrix(const Matrix3x4& first, const Matrix3x4& second);

    void Set(const Matrix3x4& source)
    {
        M[0][0] = source.M[0][0];
        M[0][1] = source.M[0][1];
        M[0][2] = source.M[0][2];
        M[0][3] = source.M[0][3];
        M[1][0] = source.M[1][0];
        M[1][1] = source.M[1][1];
        M[1][2] = source.M[1][2];
        M[1][3] = source.M[1][3];
        M[2][0] = source.M[2][0];
        M[2][1] = source.M[2][1];
        M[2][2] = source.M[2][2];
        M[2][3] = source.M[2][3];
    }
};

template <class T> class Matrix4x4 {
public:
    T M[4][4];

    void Set(const Matrix4x4& source)
    {
        M[0][0] = source.M[0][0];
        M[0][1] = source.M[0][1];
        M[0][2] = source.M[0][2];
        M[0][3] = source.M[0][3];
        M[1][0] = source.M[1][0];
        M[1][1] = source.M[1][1];
        M[1][2] = source.M[1][2];
        M[1][3] = source.M[1][3];
        M[2][0] = source.M[2][0];
        M[2][1] = source.M[2][1];
        M[2][2] = source.M[2][2];
        M[2][3] = source.M[2][3];
        M[3][0] = source.M[3][0];
        M[3][1] = source.M[3][1];
        M[3][2] = source.M[3][2];
        M[3][3] = source.M[3][3];
    }
};

class Cxform {
public:
    float M[2][4];

    void SetToAppend(const Cxform& first, const Cxform& second);
};

class TreeNode {
public:
    struct NodeVptr { virtual ~NodeVptr(); };
    class NodeData : public NodeVptr {
    public:
        virtual ~NodeData();

        uint16_t RefCount;
        uint16_t Flags;

        union __declspec(align(16)) {
            Matrix2x4<float> Matrix2D;
            Matrix3x4<float> Matrix3D;
        };
        StateBag States;
        Cxform Color;
        Rect<float> ApproxLocalBounds;
        Rect<float> ApproxParentBounds;

        bool Is3D() const { return (Flags >> 9) & 1; }
        bool HasFilter() const { return (Flags >> 10) & 1; }

        const FilterState* GetFilterState() const
        {
            return reinterpret_cast<const FilterState*>(States.GetState(State_Filter));
        }
    };

    static_assert(offsetof(NodeData, Flags) == 0xa, "node flags");
    static_assert(offsetof(NodeData, States) == 0x40, "state bag");
    const NodeData* GetDisplayData() const;

private:
    uint64_t EntryStorage[7];
};

struct DisplaySnapshotPage {
    uint8_t Header[0x28];
    uintptr_t NodeDataSlots[72];
};

struct EntryPage {
    uint8_t Header[0x28];
    const DisplaySnapshotPage* DisplaySnapshot;
    uint8_t EntryMetadata[8];
    TreeNode Entries[72];
};

inline const TreeNode::NodeData* TreeNode::GetDisplayData() const
{
    const uintptr_t entryAddress = reinterpret_cast<uintptr_t>(this);
    const uintptr_t pageAddress = entryAddress & ~uintptr_t(4095);
    const EntryPage* page = reinterpret_cast<const EntryPage*>(pageAddress);
    const intptr_t entryOffset = static_cast<intptr_t>(entryAddress - pageAddress);
    const intptr_t headerSize = static_cast<intptr_t>(offsetof(EntryPage, Entries));
    const unsigned index = static_cast<unsigned>((entryOffset - headerSize) /
                                                  static_cast<intptr_t>(sizeof(TreeNode)));
    return reinterpret_cast<const NodeData*>(page->DisplaySnapshot->NodeDataSlots[index] & ~uintptr_t(1));
}

struct TransformArgs {
    Rect<float> CullRect;
    Matrix3x4<float> Matrix3D;
    const ViewMatrix3DState* View;
    const ProjectionMatrix3DState* Projection;
    Matrix4x4<float> ViewProjection;
    bool ViewProjectionDirty;
    __declspec(align(16)) Matrix2x4<float> Matrix2D;
    Cxform Color;

    // Child transforms and color are supplied during traversal, not inherited here.
    explicit TransformArgs(const TransformArgs& source)
        : CullRect(source.CullRect), View(source.View), Projection(source.Projection),
          ViewProjectionDirty(source.ViewProjectionDirty)
    {
        ViewProjection.Set(source.ViewProjection);
    }

    void GetMatrix3D(TransformFlags flags, Matrix3x4<float>* result) const;
    void SetViewProj(const TreeNode::NodeData* data, const TransformArgs* parent);
};

struct CacheNodeLink {
    TreeCacheNode* Prev;
    TreeCacheNode* Next;
};

struct CacheVptr { virtual ~CacheVptr(); };
class TreeCacheNode : public CacheVptr, public CacheNodeLink {
public:
    virtual ~TreeCacheNode();
    virtual void HandleChanges(unsigned changes);
    virtual void UpdateChildSubtree(const TreeNode::NodeData* data, uint16_t flags);
    virtual void HandleRemoveNode();
    virtual void UpdateTransform(const TreeNode::NodeData* data, const TransformArgs& args,
                                 TransformFlags flags);

    TransformFlags updateCulling(const TreeNode::NodeData* data, const TransformArgs& args,
                                 Rect<float>* cullRect, TransformFlags flags);

protected:
    friend class TreeCacheContainer;
    enum CacheFlag { Cache_BoundsDirty = 0x0400 };

    TreeCacheRoot* Root;
    TreeNode* Node;
    void* Renderer;
    TreeCacheNode* Parent;
    void* Effects;
    TreeCacheNode* Mask;
    uint16_t Depth;
    uint16_t Flags;
    uint32_t UpdateFlags;
    uint8_t PatternStorage[0x10];
    Rect<float> ParentBounds;
};

struct CacheNodeList {
    CacheNodeLink Root;

    TreeCacheNode* GetFirst() const { return Root.Next; }
    bool IsNull(const TreeCacheNode* node) const
    {
        return node == static_cast<const TreeCacheNode*>(&Root);
    }
};

class TreeCacheContainer : public TreeCacheNode {
public:
    virtual void UpdateTransform(const TreeNode::NodeData* data, const TransformArgs& args,
                                 TransformFlags flags);

private:
    CacheNodeList Children;
};

// src: shared symbol registry
void TreeCacheContainer::UpdateTransform(const TreeNode::NodeData* pbaseData, const TransformArgs& t,
                                         TransformFlags flags)
{
    TransformArgs args(t);
    flags = updateCulling(pbaseData, t, &args.CullRect, flags);
    const Rect<float>& bounds = pbaseData->ApproxParentBounds;
    ParentBounds.SetRect(bounds.x1, bounds.y1, bounds.x2, bounds.y2);
    Flags &= static_cast<uint16_t>(~Cache_BoundsDirty);

    const unsigned changeMask = Transform_MatrixChanged | Transform_CxformChanged;
    for (TreeCacheNode* child = Children.GetFirst(); !Children.IsNull(child); child = child->Next) {
        const TreeNode::NodeData* childData = child->Node->GetDisplayData();
        TransformFlags childFlags = static_cast<TransformFlags>(flags | (child->UpdateFlags & changeMask));
        child->UpdateFlags &= ~changeMask;

        if (!childData->Is3D()) {
            if (flags & Transform_Has2D) {
                args.Matrix2D.SetToAppend(childData->Matrix2D, t.Matrix2D);
            } else {
                args.Matrix2D.Set(childData->Matrix2D);
            }
            childFlags = static_cast<TransformFlags>(childFlags | Transform_Has2D);
            if (flags & Transform_Has3D) {
                args.Matrix3D.Set(t.Matrix3D);
            }
        } else {
            if (flags & Transform_Has2D) {
                Matrix3x4<float> m3;
                t.GetMatrix3D(flags, &m3);
                args.Matrix3D.MultiplyMatrix(m3, childData->Matrix3D);
                childFlags = static_cast<TransformFlags>(childFlags & ~Transform_Has2D);
            } else if (flags & Transform_Has3D) {
                Matrix3x4<float> m3;
                t.GetMatrix3D(flags, &m3);
                args.Matrix3D.MultiplyMatrix(m3, childData->Matrix3D);
            }
            childFlags = static_cast<TransformFlags>(childFlags | Transform_Has3D);
        }

        args.SetViewProj(childData, &t);
        bool appendParentColor = true;
        if (pbaseData->HasFilter()) {
            const FilterState* filterState = pbaseData->GetFilterState();
            const FilterSet* filters = filterState ? filterState->GetFilters() : 0;
            if (filters && filters->IsContributing()) {
                appendParentColor = false;
            }
            childFlags = static_cast<TransformFlags>(childFlags | Transform_ParentHasFilter);
        }

        if (appendParentColor) {
            args.Color.SetToAppend(childData->Color, t.Color);
        } else {
            args.Color = childData->Color;
        }
        child->UpdateTransform(childData, args, childFlags);
    }
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_TreeCacheContainer_UpdateTransform

// @f4 0x142362db0  Scaleform/render/Render_TreeCacheNode.cpp:1782
namespace ns_Scaleform_Render_TreeCacheRoot_UpdateTreeData {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TreeCacheNode.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142362db0
typedef __int64 ptrdiff_t;
extern "C" void* memcpy(void* dst, const void* src, size_t count);
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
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
protected:
public:
protected:
};
}
namespace Scaleform {
template<int Stat>
class NewOverrideBase
{
public:
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
public:
};
template<class T>
class ConstructorMov
{
public:
};
}
namespace Scaleform { namespace Render {
template<class N>
class DepthUpdateArrayPOD
{
    N*          pDepth;
    unsigned    DepthUsed;
    unsigned    DepthAvailable;
    MemoryHeap* pHeap;
    N           NullValue;
    bool grow(unsigned depth)
    ;
public:
    unsigned GetDepthUsed() const { return DepthUsed; }
    N    Get(unsigned index) const
    {
        ((void)0);
        return pDepth[index];
    }
    void Link(unsigned index, N* pnext, N val)
    {
        if ((index < DepthAvailable) || grow(index+1))
        {
            *pnext = pDepth[index];
            pDepth[index] = val;
            if (DepthUsed < (index + 1))
                DepthUsed = index + 1;
        }
    }
    void Clear()
    {
        for (unsigned i = 0; i < DepthUsed; i++)
            pDepth[i] = NullValue;
        DepthUsed = 0;
    }
};
}}
namespace Scaleform {
class RefCountImplCore
{
protected:
public:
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
enum EdgeAAMode
{
    EdgeAA_Inherit = 0x0000,
    EdgeAA_On      = 0x0004,
    EdgeAA_Off     = 0x0008,
    EdgeAA_Disable = 0x000C
};
enum TreeNodeFlags
{
    NF_Visible              = 0x0001,
    NF_HasMask              = 0x0010,
    NF_MaskNode             = 0x0020,
    NF_3D                   = 0x0200,
    NF_HasFilter            = 0x0400,
    NF_HasViewMatrix3D      = 0x0800,
    NF_HasProjectionMatrix3D= 0x1000,
    NF_HasOrigScale9Parent  = 0x2000,
    NF_3DChild              = 0x4000,
    NF_EdgeAA_Inherit   = EdgeAA_Inherit,
    NF_EdgeAA_On        = EdgeAA_On,
    NF_EdgeAA_Off       = EdgeAA_Off,
    NF_EdgeAA_Disable   = EdgeAA_Disable,
    NF_EdgeAA_Mask      = 0x000C,
    NF_Culled           = 0x0002,
    NF_PartOfMask       = 0x0040,
    NF_PartOfScale9     = 0x0080,
    NF_PartOf3D         = 0x0100,
    NF_PartOfFilter     = 0x0200,
    NF_ExpandedBounds   = 0x0400,
    NF_TreeNode_Mask    = NF_Visible | NF_HasMask | NF_MaskNode | NF_3D | NF_EdgeAA_Mask | NF_HasFilter |
                          NF_HasViewMatrix3D | NF_HasProjectionMatrix3D | NF_HasOrigScale9Parent | NF_3DChild,
    NF_CacheNode_Mask   = NF_TreeNode_Mask |
                          NF_Culled | NF_PartOfMask | NF_PartOfScale9 | NF_ExpandedBounds | NF_3D |
                          NF_HasOrigScale9Parent | NF_PartOf3D | NF_PartOfFilter
};
enum TreeChangeConstants
{
    Change_Context_NewNode  = 0x80000000,
    Change_Context_Mask     = Change_Context_NewNode,
    Change_Matrix           = 0x00000001,
    Change_CxForm           = 0x00000002,
    Change_Visible          = 0x00000004,
    Change_AproxBounds      = 0x00000008,
    Change_MorphRatio       = 0x00000010,
    Change_EdgeAAMode       = 0x00000020,
    Change_IsMask           = 0x00000080,
    Change_ChildInsert      = 0x00000100,
    Change_ChildRemove      = 0x00000200,
    Change_Shape            = 0x00000400,
    Change_TextLayout       = Change_Shape,
    Change_Viewport         = 0x00001000,
    Change_3D               = 0x00002000,
    Change_Node_Mask        = 0x0000FFFF,
    Change_State_Scale9             = 0x00010000,
    Change_State_BlendMode          = 0x00020000,
    Change_State_MaskNode           = 0x00040000,
    Change_State_ViewMatrix3D       = 0x00080000,
    Change_State_ProjectionMatrix3D = 0x00100000,
    Change_State_Filter             = 0x00200000,
    Change_State_UserData           = 0x00400000,
    Change_State_Mask               = 0x00FF0000,
    Change_State_Effect_Mask= Change_State_BlendMode | Change_State_MaskNode | Change_State_Filter |
                              Change_State_ViewMatrix3D | Change_State_ProjectionMatrix3D | Change_State_UserData,
    Change_HandleChanges_Mask = Change_ChildInsert | Change_ChildRemove | Change_EdgeAAMode |
                                Change_Shape | Change_TextLayout | Change_MorphRatio | Change_3D | Change_Viewport,
    Update_Pattern          = 0x01000000,
    Update_PatternBounds    = 0x02000000,
    Update_Pattern_Mask     = 0x03000000,
    Update_InList           = 0x80000000
};
}}
namespace Scaleform { namespace Render {
class TreeCacheNode;
namespace ContextImpl {
    class Context;
}
    using ContextImpl::Context;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
struct EntryPage;
struct SnapshotPage;
class EntryData;
class Entry
{
protected:
    friend class Snapshot;
    union {
    };
    union {
        UPInt       RefCount;
    };
    EntryData*      pNative;
    TreeCacheNode*  pRenderer;
    Entry*          pParent;
    struct PropagateNode : public ListNode<PropagateNode>
    {
    };
    PropagateNode   PNode;
protected:
public:
    inline const EntryData* GetDisplayDataBase() const;
};
class EntryData
{
public:
    virtual void        Destroy()                            = 0;
protected:
    UInt16      Type;
public:
    UInt16      Flags;
};
class EntryRef
{
    EntryPage* pPage;
    unsigned   Index;
public:
    inline EntryRef(const Entry* pentry);
    inline EntryData*       GetDisplayData() const;
};
struct EntryPageBase : public ListNode<EntryPageBase>
{
    unsigned        UseCount;
    Snapshot*       pSnapshot;
    SnapshotPage*   pSnapshotPage;
    SnapshotPage*   pDisplaySnapshotPage;
    SnapshotPage*   pTempPage;
};
enum {
    EntryPageAllocAlign = 0x1000,
    EntryPageAllocSize  = 0x1000 - sizeof(void*),
    PageEntryCount      = (EntryPageAllocSize - sizeof(EntryPageBase)) / sizeof(Entry)
};
struct EntryPage : public EntryPageBase
{
    Entry           Entries[PageEntryCount];
};
struct SnapshotPage : public ListNode<SnapshotPage>
{
    EntryPage*      pEntryPage;
    SnapshotPage*   pOlderSnapshotPage;
    SnapshotPage*   pNewerSnapshotPage;
    EntryData*      pData[PageEntryCount];
    EntryData*      GetCleanData(unsigned index)        { return (EntryData*)(((UPInt)pData[index]) & ~(UPInt)1); }
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
    typedef ContextImpl::EntryData      EntryData;
private:
};
const EntryData* Entry::GetDisplayDataBase() const
{
    return EntryRef(this).GetDisplayData();
}
EntryRef::EntryRef(const Entry* pentry)
{
    pPage = (EntryPage*)( ((UPInt)pentry) & ~(UPInt)(EntryPageAllocAlign-1) );
    Index = unsigned(pentry - &pPage->Entries[0]);
    ((void)0);
}
EntryData* EntryRef::GetDisplayData() const
{
    return pPage->pDisplaySnapshotPage->GetCleanData(Index);
}
}}}
namespace Scaleform { namespace Render {
class Cxform
{
public:
    __declspec(align(16)) float M[2][4];
    void    Prepend(const Cxform& c);
};
}}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
public:
};
template <class T>
class Rect : public RectData<T>
{
public:
    inline Rect(const Rect<T> &rc)                         { SetRect(rc); }
    inline void SetRect(T l, T t, T r, T b)                      { x1=l; y1=t; x2=r; y2=b; }
    inline void SetRect(const Rect<T> &rc)                       { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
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
public:
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
 public:
    static Matrix2x4    Identity;
    inline Matrix2x4(const Matrix2x4 &m);
    inline void        SetMatrix(const Matrix2x4 &m);
     void     SetIdentity();
     Matrix2x4&  Append        (const Matrix2x4& m);
private:
};
template<typename T>
inline Matrix2x4<T>::Matrix2x4(const Matrix2x4<T> &m)
{
    SetMatrix(m);
}
template<typename T>
inline void    Matrix2x4<T>::SetMatrix(const Matrix2x4<T> &m)
{
    M[0][0] = m.M[0][0];
    M[0][1] = m.M[0][1];
    M[0][2] = m.M[0][2];
    M[0][3] = m.M[0][3];
    M[1][0] = m.M[1][0];
    M[1][1] = m.M[1][1];
    M[1][2] = m.M[1][2];
    M[1][3] = m.M[1][3];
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
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    public:
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    public:
        static Matrix3x4    Identity;
        Matrix3x4(const Matrix3x4 &mat)          { *this = mat;  }
        Matrix3x4(const Matrix2x4<T> &m);
        void Set(const T *pVals, int count) { ((void)0); memcpy(M, pVals, count*sizeof(T));   }
        void Set(const Matrix3x4 &mat)      { Set(&mat.M[0][0], 12); }
         void MultiplyMatrix(const Matrix3x4 &m1, const Matrix3x4 &m2);
        void Append(const Matrix3x4 &matrixA)
        {
            Matrix3x4 matrixThis = *this;
            MultiplyMatrix(matrixA, matrixThis);
        }
        inline const Matrix3x4&            operator =  (const Matrix3x4 &m)
        {
            Set(m);
            return *this;
        }
    private:
    };
    template<typename T>
    inline Matrix3x4<T>::Matrix3x4(const Matrix2x4<T> &m)
    {
        M[0][0] = m.M[0][0];
        M[0][1] = m.M[0][1];
        M[0][2] = m.M[0][2];
        M[0][3] = m.M[0][3];
        M[1][0] = m.M[1][0];
        M[1][1] = m.M[1][1];
        M[1][2] = m.M[1][2];
        M[1][3] = m.M[1][3];
        M[2][0] = 0;
        M[2][1] = 0;
        M[2][2] = 1.0f;
        M[2][3] = 0;
    }
    template <typename T>
    class Matrix3x4Ref: public Matrix3x4<T>, public RefCountBase<Matrix3x4<T>, Stat_Default_Mem>
    {
    public:
    };
    typedef Matrix3x4<float> Matrix3F;
    template<>
    class Matrix3x4Data<float>
    {
    public:
        static const unsigned Rows = 3;
        __declspec(align(16)) float M[Rows][4];
    };
}}
namespace Scaleform { namespace Render {
enum StateType
{
    State_None,
    State_BlendMode,
    State_Scale9,
    State_Filter,
    State_MaskNode,
    State_ViewMatrix3D,
    State_ProjectionMatrix3D,
    State_UserData,
    State_OrigScale9Parent,
    State_Internal_MaskOwner,
    State_OrigNodeBounds,
    State_Type_Count
};
class StateData
{
public:
    class Interface
    {
    public:
        enum RefBehaviour
        {
            Ref_All,
            Ref_NoTreeNode,
            Ref_ReleaseTreeNodeOnly
        };
    };
    class Interface_Value : public Interface
    {
    public:
    };
protected:
    union {
    };
    union {
        UPInt      DataValue;
    };
};
class State : public StateData
{
public:
};
class StateBag : private StateData
{
public:
    const State* GetState(StateType type) const;
    template<class S>
    const S*     GetState() const
    {
        return static_cast<const S*>(GetState(S::GetType_Static()));
    }
protected:
};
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
    enum NoInitType { NoInit };
    Matrix4x4(NoInitType) {  }
private:
};
template <typename T>
class Matrix4x4Ref: public Matrix4x4<T>, public RefCountBase<Matrix4x4<T>, Stat_Default_Mem>
{
public:
};
typedef Matrix4x4<float>    Matrix4F;
}}
namespace Scaleform { namespace Render {
class FilterSet;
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
class BlendState : public State
{
public:
    static StateType GetType_Static() { return State_BlendMode; }
    BlendMode GetBlendMode() const    { return (BlendMode)DataValue; }
    static bool IsTargetAllocationNeededForBlendMode(BlendMode mode);
};
class ViewMatrix3DState : public State
{
public:
    static StateType GetType_Static() { return State_ViewMatrix3D; }
};
class ProjectionMatrix3DState : public State
{
public:
    static StateType GetType_Static() { return State_ProjectionMatrix3D; }
};
class FilterState : public State
{
public:
    static StateType GetType_Static() { return State_Filter; }
    const FilterSet* GetFilters() const;
};
}}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry
{
public:
    class NodeData : public Context::EntryData
    {
    private:
        Matrix3F    M34;
    public:
        StateBag    States;
        Cxform      Cx;
        bool  HasFilter() const     { return (Flags & NF_HasFilter) != 0; }
        bool  HasProjectionMatrix3D() const     { return (Flags & NF_HasProjectionMatrix3D) != 0; }
        bool  HasViewMatrix3D() const           { return (Flags & NF_HasViewMatrix3D) != 0; }
        bool  Is3D() const          { return (Flags & NF_3D) != 0; }
        template<class S>
        const S* GetState() const   { return States.GetState<S>(); }
        const Matrix2F &M2D() const { return *(Matrix2F *)(void*)&M34; }
        const Matrix3F &M3D() const { return M34; }
    };
      inline const NodeData* GetDisplayData() const { return (const NodeData*)Entry::GetDisplayDataBase(); }
protected:
};
}}
namespace Scaleform { namespace Render {
class FilterSet : public RefCountBase<FilterSet, Stat_Default_Mem>
{
public:
    bool          IsContributing() const;
protected:
};
}}
namespace Scaleform { namespace Render {
class Renderer2DImpl;
}}
namespace Scaleform { namespace Render {
class TreeCacheRoot;
class BundleEntry
{
    friend class BundleIterator;
private:
    BundleEntry*  pNextPattern;
public:
    bool UpdateBundleEntry(TreeCacheRoot* tr, Renderer2DImpl* r, const BundleIterator& ibundles);
private:
};
class BundleIterator
{
    BundleEntry* pFirst;
    BundleEntry* pLast;
public:
    BundleIterator(BundleEntry* first, BundleEntry* last) : pFirst(first), pLast(last) { }
    BundleEntry* operator -> () const { return pFirst; }
    operator bool () const            { return (pFirst != 0); }
    void operator ++ (int)
    {
        ((void)0);
        if (pFirst == pLast)
            pFirst = pLast = 0;
        else
            pFirst = pFirst->pNextPattern;
    }
};
class BundleEntryRange
{
    BundleEntry*  pFirst;
    BundleEntry*  pLast;
    UInt32        Length;
public:
    BundleIterator GetIterator() const { return BundleIterator(pFirst, pLast); }
};
}}
namespace Scaleform { namespace Render {
class CacheEffectChain
{
public:
private:
};
}}
namespace Scaleform { namespace Render {
enum TransformFlags
{
    TF_None             = 0,
    TF_Matrix           = Change_Matrix,
    TF_Cxform           = Change_CxForm,
    TF_NeedCull         = 0x00000010,
    TF_CullCxform       = 0x00000020,
    TF_Has2D            = 0x00000040,
    TF_Has3D            = 0x00000080,
    TF_ParentCacheable  = 0x00000100,
    TF_ForceRecache     = 0x00000200,
    TF_ParentLayerBlend = 0x00000400,
    TF_Matrix_Cxform   = TF_Matrix | TF_Cxform,
    TF_Matrix_NeedCull = TF_Matrix | TF_NeedCull,
    TF_Cxform_NeedCull = TF_Cxform | TF_NeedCull,
    TF_Matrix_Cxform_NeedCull = TF_Matrix_Cxform | TF_NeedCull,
    TF_NeedCull_CullCxform = TF_NeedCull | TF_CullCxform,
    TF_Matrix_Cxform_CullCxform   = TF_Matrix | TF_Cxform | TF_CullCxform,
    TF_Matrix_NeedCull_CullCxform = TF_Matrix | TF_NeedCull | TF_CullCxform,
    TF_Cxform_NeedCull_CullCxform = TF_Cxform | TF_NeedCull | TF_CullCxform,
    TF_Matrix_Cxform_NeedCull_CullCxform = TF_Matrix_Cxform | TF_NeedCull | TF_CullCxform
};
struct TransformArgs
{
public:
    RectF               CullRect;
private:
    Matrix3F            Mat3D;
    const ViewMatrix3DState* viewState;
    const ProjectionMatrix3DState* projState;
    mutable Matrix4F    ViewProj;
    mutable bool        bRecomputeViewProj;
public:
    Matrix2F            Mat;
    Cxform              Cx;
    TransformArgs(const RectF & cullRect, const Matrix2F& mat2D, const Matrix3F& mat3D, const Cxform& cx)
        : CullRect(cullRect), Mat3D(mat3D),
        viewState(0), projState(0), ViewProj(Matrix4F::NoInit), bRecomputeViewProj(false),
        Mat(mat2D), Cx(cx) { }
    void SetMatrix3D(const Matrix3F& m) { Mat3D = m; }
    void AppendMatrix3D(const Matrix3F& m) { Mat3D.Append(m); }
    void SetViewProj(const ViewMatrix3DState* vsIn, const ProjectionMatrix3DState* psIn)
    {
        if (vsIn)
        {
            viewState = vsIn;
            bRecomputeViewProj = true;
        }
        if (psIn)
        {
            projState = psIn;
            bRecomputeViewProj = true;
        }
    }
    void SetViewProj(const TreeNode::NodeData* data, const TransformArgs* t)
    {
        if (t)
            CopyViewProj(*t);
        if (data)
        {
            const ViewMatrix3DState* vs = data->HasViewMatrix3D() ? data->GetState<ViewMatrix3DState>() : 0;
            const ProjectionMatrix3DState* ps = data->HasProjectionMatrix3D() ? data->GetState<ProjectionMatrix3DState>() : 0;
            SetViewProj(vs, ps);
        }
    }
private:
    void CopyViewProj(const TransformArgs& copy)
    ;
};
// Keep the list links at +8 and avoid padding from empty base classes.
struct CacheNodeVptr { virtual ~CacheNodeVptr(); };
class TreeCacheNode : public CacheNodeVptr
{
public:
    TreeCacheNode* pPrev;
    TreeCacheNode* pNext;
    TreeCacheRoot*          pRoot;
    TreeNode*               pNode;
    Renderer2DImpl*         pRenderer2D;
    TreeCacheNode*          pParent;
    CacheEffectChain        Effects;
private:
    TreeCacheNode*          pMask;
public:
    UInt16                  Depth;
private:
    UInt16                  Flags;
public:
    unsigned                UpdateFlags;
    TreeCacheNode*          pNextUpdate;
    RectF                   SortParentBounds;
public:
    virtual ~TreeCacheNode();
    unsigned    GetFlags() const { return Flags; }
    inline void  ApplyFlags(unsigned clearMask, unsigned setMask)
    {
        ((void)0);
        Flags = (UInt16) ((Flags & ~clearMask) | setMask);
    }
    inline bool IsDrawn() const
    {
        return (Flags & (NF_Visible|NF_Culled)) == NF_Visible || (Flags&NF_PartOfMask);
    }
    typedef TreeNode::NodeData NodeData;
    inline TreeNode*       GetNode() const     { return pNode; }
    inline const NodeData* GetNodeData() const { return GetNode()->GetDisplayData(); }
    TreeCacheNode*      GetParent() const            { return pParent; }
    virtual void    HandleChanges(unsigned changeBits) = 0;
    virtual void    UpdateChildSubtree(const TreeNode::NodeData*, UInt16 depth);
    virtual void    HandleRemoveNode();
    virtual void    UpdateTransform(const TreeNode::NodeData* pdata,
                                    const TransformArgs& t, TransformFlags flags) = 0;
    inline void     addParentToDepthPatternUpdate();
    virtual void    propagateMaskFlag(unsigned partOfMask);
    virtual void    propagateScale9Flag(unsigned partOfScale9);
    virtual void    propagateEdgeAA(EdgeAAMode parentEdgeAA);
    virtual void    propagate3DFlag(unsigned parent3D);
    virtual void    UpdateBundlePattern(unsigned flags);
};
static_assert(offsetof(TreeCacheNode, pNode) == 0x20, "node offset");
static_assert(offsetof(TreeCacheNode, UpdateFlags) == 0x4c, "flags offset");
class TreeCacheContainer : public TreeCacheNode
{
public:
    List<TreeCacheNode> Children;
    BundleEntryRange CachedChildPattern;
};
class TreeCacheRoot : public TreeCacheContainer
{
public:
    RectF           ViewCullRect;
    bool            ViewValid;
    TreeCacheNode*  pUpdateList;
    bool            DepthUpdatesChained;
    DepthUpdateArrayPOD<TreeCacheNode*> DepthUpdates;
    void    ClearDepthUpdates()
    {
        DepthUpdates.Clear();
        DepthUpdatesChained = false;
    }
    void AddToDepthUpdate(TreeCacheNode *pnode, unsigned flags);
    void    UpdateTreeData();
};
inline void  TreeCacheNode::addParentToDepthPatternUpdate()
{
    if (pRoot && GetParent())
        pRoot->AddToDepthUpdate(GetParent(), Update_Pattern);
}
}}
extern unsigned BundlePatternFrameId;   // BundlePatternFrameId
namespace Scaleform { namespace Render {
extern const Matrix2F Scaleform_Render_Matrix2x4_float_Identity;   // Matrix2F::Identity
extern const Matrix3F Scaleform_Render_Matrix3x4_float_Identity;   // Matrix3F::Identity
}}
namespace Scaleform { namespace Render {
// @f4-second-body 0x14235f920
inline void TreeCacheRoot::AddToDepthUpdate( TreeCacheNode *pnode, unsigned flags )
{
    ((void)0);
    if (!(pnode->UpdateFlags & Update_InList))
    {
        if (DepthUpdatesChained)
        {
            DepthUpdates.Link(pnode->Depth, &pnode->pNextUpdate, pnode);
        }
        else
        {
            pnode->pNextUpdate = pUpdateList;
            pUpdateList = pnode;
        }
        flags |= Update_InList;
    }
    pnode->UpdateFlags |= flags;
}
void TreeCacheRoot::UpdateTreeData()
{
    ;
    unsigned depthUsed = DepthUpdates.GetDepthUsed();
    unsigned i;
    for (i = 0; i < depthUsed; i++)
    {
        TreeCacheNode* pnodeCache = DepthUpdates.Get(i);
        while(pnodeCache)
        {
            unsigned transformChangeFlags =
                pnodeCache->UpdateFlags & (Change_Matrix|Change_CxForm);
            if (pnodeCache->UpdateFlags & Change_State_Scale9)
            {
                TreeCacheNode* p = pnodeCache->GetParent();
                pnodeCache->propagateScale9Flag(p ? (p->GetFlags() & NF_PartOfScale9) : 0);
                pnodeCache->UpdateFlags &= ~Change_State_Scale9;
                transformChangeFlags |= Change_Matrix;
            }
            if (pnodeCache->UpdateFlags & Change_3D)
            {
                pnodeCache->ApplyFlags(NF_3D, pnodeCache->GetNodeData()->Is3D() ? NF_3D : 0 );
                pnodeCache->propagate3DFlag(0);
                pnodeCache->UpdateFlags &= ~Change_3D;
                transformChangeFlags |= Change_Matrix;
            }
            if ( !transformChangeFlags )
            {
                TreeCacheNode* p = pnodeCache;
                while ( p )
                {
                    const TreeNode::NodeData* data = p->GetNodeData();
                    if ( data->HasFilter() )
                    {
                        const FilterState* filterState = data->GetState<FilterState>();
                        const FilterSet* filters =  filterState ? filterState->GetFilters() : 0;
                        if ( filters && filters->IsContributing() )
                        {
                            transformChangeFlags |= TF_ForceRecache;
                            break;
                        }
                    }
                    const BlendState* blendState = data->GetState<BlendState>();
                    if (blendState && BlendState::IsTargetAllocationNeededForBlendMode(blendState->GetBlendMode()))
                    {
                        transformChangeFlags |= TF_ForceRecache;
                        break;
                    }
                    p = p->GetParent();
                }
            }
            if (transformChangeFlags)
            {
                ((void)0);
                const TreeNode::NodeData* pdata = pnodeCache->GetNodeData();
                TransformFlags flags = (TransformFlags)
                    (transformChangeFlags | (ViewValid ? TF_NeedCull : 0));
                bool is3d = pdata->Is3D();
                bool anyTransformChanged = transformChangeFlags != 0;
                TransformArgs  args(ViewCullRect,
                    is3d ? Scaleform_Render_Matrix2x4_float_Identity : pdata->M2D(),
                    is3d ? pdata->M3D() : Scaleform_Render_Matrix3x4_float_Identity,
                    pdata->Cx);
                args.SetViewProj(pdata, 0);
                flags = (TransformFlags)(flags | (is3d ? TF_Has3D : TF_Has2D));
                const ViewMatrix3DState* viewState = pdata && pdata->HasViewMatrix3D() ? pdata->GetState<ViewMatrix3DState>() : 0;
                const ProjectionMatrix3DState* projState = pdata && pdata->HasProjectionMatrix3D() ? pdata->GetState<ProjectionMatrix3DState>() : 0;
                TreeCacheNode* p = pnodeCache->GetParent();
                while(p)
                {
                    if (!p->IsDrawn())
                        flags = (TransformFlags)(flags & ~TF_NeedCull);
                    const TreeNode::NodeData* data = p->GetNodeData();
                    if (flags & TF_Has3D)
                        args.AppendMatrix3D(data->Is3D() ? data->M3D() : data->M2D());
                    else
                    {
                        if (data->Is3D())
                        {
                            args.SetMatrix3D(args.Mat);
                            args.AppendMatrix3D(data->M3D());
                            args.Mat.SetIdentity();
                            flags = (TransformFlags)(flags & ~TF_Has2D);
                            flags = (TransformFlags)(flags | TF_Has3D);
                        }
                        else
                            args.Mat.Append(data->M2D());
                    }
                    anyTransformChanged |= ((p->UpdateFlags & (Change_Matrix|Change_CxForm)) != 0);
                    if ( data->HasFilter() )
                    {
                        const FilterState* filterState = data->GetState<FilterState>();
                        const FilterSet* filters =  filterState ? filterState->GetFilters() : 0;
                        if ( filters && filters->IsContributing() )
                        {
                            if ( anyTransformChanged )
                            {
                                p->UpdateFlags |= Update_Pattern|Change_State_Filter;
                                p->addParentToDepthPatternUpdate();
                            }
                            flags = (TransformFlags)(flags | TF_ParentCacheable);
                        }
                    }
                    const BlendState* blendState = data->GetState<BlendState>();
                    if (blendState)
                    {
                        if (BlendState::IsTargetAllocationNeededForBlendMode(blendState->GetBlendMode()))
                        {
                            if (anyTransformChanged)
                            {
                                p->UpdateFlags |= Update_Pattern|Change_State_BlendMode;
                                p->addParentToDepthPatternUpdate();
                            }
                        }
                    }
                    if ((flags&TF_ParentCacheable) == 0)
                        args.Cx.Prepend(data->Cx);
                    if (!viewState && data->HasViewMatrix3D())
                        viewState = data->GetState<ViewMatrix3DState>();
                    if (!projState && data->HasProjectionMatrix3D())
                        projState = data->GetState<ProjectionMatrix3DState>();
                    p = p->GetParent();
                }
                if (viewState || projState)
                    args.SetViewProj(viewState, projState);
                pnodeCache->UpdateTransform(pdata, args, flags);
                pnodeCache->UpdateFlags &= ~(Change_Matrix|Change_CxForm);
            }
            pnodeCache = pnodeCache->pNextUpdate;
        }
    }
    depthUsed = DepthUpdates.GetDepthUsed();
    for (i = depthUsed; i != 0; i--)
    {
        TreeCacheNode* pnodeCache = DepthUpdates.Get(i-1);
        while(pnodeCache)
        {
            if (pnodeCache->UpdateFlags & Update_Pattern_Mask)
            {
                pnodeCache->UpdateBundlePattern(0);
                pnodeCache->UpdateFlags &= ~Update_Pattern_Mask;
            }
            pnodeCache->UpdateFlags &= ~Update_InList;
            pnodeCache = pnodeCache->pNextUpdate;
        }
    }
    ClearDepthUpdates();
    BundleIterator ibundles = CachedChildPattern.GetIterator();
    while(ibundles)
    {
        ibundles->UpdateBundleEntry(this, pRenderer2D, ibundles);
        ibundles++;
    }
    BundlePatternFrameId++;
}
}}
}   // namespace ns_Scaleform_Render_TreeCacheRoot_UpdateTreeData

// @f4 0x142363a30  Scaleform/render/Render_TreeCacheNode.cpp:677
namespace ns_Scaleform_Render_TreeCacheNode_calcCacheableBounds {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TreeCacheNode.cpp, TreeCacheNode::calcCacheableBounds (TransformBounds3D inlined)
// src: PC_PDB_2019 0x142363a30

extern "C" float floorf(float);
extern "C" float ceilf(float);

namespace Scaleform { namespace Render {

typedef size_t UPInt;

namespace Alg { template <typename T> inline void Swap(T& a, T& b) { T tmp = a; a = b; b = tmp; } }

template<class T> struct RectData { T x1, y1, x2, y2; };
template<> struct __declspec(align(16)) RectData<float> { float x1, y1, x2, y2; };

template<class T> class Rect : public RectData<T>
{
public:
    using RectData<T>::x1;
    using RectData<T>::y1;
    using RectData<T>::x2;
    using RectData<T>::y2;
    inline Rect() { SetRect(0, 0, 0, 0); }
    inline Rect(const Rect& rc) { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
    inline Rect& operator=(const Rect& rc) { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); return *this; }
    inline void SetRect(T l, T t, T r, T b) { x1 = l; y1 = t; x2 = r; y2 = b; }
    inline T Width() const { return x2 - x1; }
    inline T Height() const { return y2 - y1; }
    inline Rect& Expand(T h, T v) { x1 -= h; x2 += h; y1 -= v; y2 += v; return *this; }
    inline bool Contains(const Rect& r) const { return ((x2>=r.x2)&&(y2>=r.y2)&&(x1<=r.x1)&&(y1<=r.y1)); }
    inline bool Intersects(const Rect& r) const
    {
        if ( (y2>=r.y1)&&(r.y2>=y1) )
            if ( (r.x2>=x1)&&(x2>=r.x1) )
                return 1;
        return 0;
    }
    inline bool IntersectRect(Rect* pdest, const Rect& r) const
    {
        if (!Intersects(r)) return 0;
        pdest->x1 = (x1>r.x1) ? x1   : r.x1;
        pdest->x2 = (x2>r.x2) ? r.x2 : x2;
        pdest->y1 = (y1>r.y1) ? y1   : r.y1;
        pdest->y2 = (y2>r.y2) ? r.y2 : y2;
        return 1;
    }
};
typedef Rect<float> RectF;

template<class T> class Matrix3x4
{
public:
    T M[3][4];
};
typedef Matrix3x4<float> Matrix3F;

template<class T> class Matrix2x4
{
public:
    T M[2][4];
    void Scaleform_Render_Matrix2x4_float_EncloseTransform(Rect<T>* pr, const Rect<T>& r) const;
    inline void EncloseTransform(Rect<T>* pr, const Rect<T>& r) const { Scaleform_Render_Matrix2x4_float_EncloseTransform(pr, r); }
    inline void SetMatrix(const Matrix3x4<T>& m)
    {
        M[0][0] = m.M[0][0]; M[0][1] = m.M[0][1]; M[0][2] = m.M[0][2]; M[0][3] = m.M[0][3];
        M[1][0] = m.M[1][0]; M[1][1] = m.M[1][1]; M[1][2] = m.M[1][2]; M[1][3] = m.M[1][3];
    }
    inline void SetMatrix(T v0, T v1, T v2, T v3, T v4, T v5)
    {
        M[0][0] = v0; M[0][1] = v1; M[0][2] = 0; M[0][3] = v2;
        M[1][0] = v3; M[1][1] = v4; M[1][2] = 0; M[1][3] = v5;
    }
};
typedef Matrix2x4<float> Matrix2F;

template<class T> class Matrix4x4
{
public:
    T M[4][4];
    void Scaleform_Render_Matrix4x4_float_MultiplyMatrix_Matrix3x4(const Matrix4x4& m1, const Matrix3x4<T>& m2);
    void Scaleform_Render_Matrix4x4_float_EncloseTransformHomogeneous(Rect<T>* pr, const Rect<T>& r) const;
    inline Matrix4x4(const Matrix4x4& m1, const Matrix3x4<T>& m2) { Scaleform_Render_Matrix4x4_float_MultiplyMatrix_Matrix3x4(m1, m2); }
    inline void EncloseTransformHomogeneous(Rect<T>* pr, const Rect<T>& r) const { Scaleform_Render_Matrix4x4_float_EncloseTransformHomogeneous(pr, r); }
};
typedef Matrix4x4<float> Matrix4F;

class Viewport
{
public:
    int      BufferWidth, BufferHeight;
    int      Left, Top;
    int      Width, Height;
    int      ScissorLeft, ScissorTop;
    int      ScissorWidth, ScissorHeight;
    unsigned Flags;

    enum { View_Orientation_R90 = 0x10, View_Orientation_L90 = 0x30, View_Orientation_Mask = 0x30 };

    bool Scaleform_Render_Viewport_GetClippedRect_int(Rect<int>* prect, bool orient) const;
    inline bool GetClippedRect(Rect<int>* prect, bool orient = false) const { return Scaleform_Render_Viewport_GetClippedRect_int(prect, orient); }
    inline bool GetCullRectF(RectF* prect, bool orient = true) const
    {
        Rect<int> clipRect;
        if (!GetClippedRect(&clipRect, orient))
            return false;
        prect->SetRect((float)(clipRect.x1 - Left), (float)(clipRect.y1 - Top),
                       (float)(clipRect.x2 - Left), (float)(clipRect.y2 - Top));
        return true;
    }
    template< typename T >
    static RectF ScaleToViewport(T left, T top, T width, T height, RectF& bounds)
    {
        RectF viewportBounds;
        viewportBounds.x1 = scaleX((int)left, (int)width,  bounds.x1);
        viewportBounds.y1 = scaleY((int)top,  (int)height, bounds.y2);
        viewportBounds.x2 = scaleX((int)left, (int)width,  bounds.x2);
        viewportBounds.y2 = scaleY((int)top,  (int)height, bounds.y1);
        return viewportBounds;
    }
    static float scaleX(int left, int width, float x) { return width * (x+1) / 2.f; }
    static float scaleY(int top, int height, float y) { return height * (-y+1) / 2.f; }
};

struct Entry { char pad[56]; };
struct EntryData {};
struct SnapshotPage
{
    char       pad[0x28];
    EntryData* pData[1];
    inline EntryData* GetCleanData(unsigned index) { return (EntryData*)(((UPInt)pData[index]) & ~(UPInt)1); }
};
struct EntryPage
{
    char          pad[0x28];
    SnapshotPage* pDisplaySnapshotPage;
    char          pad1[8];
    Entry         Entries[1];
};
class EntryRef
{
    EntryPage* pPage;
    unsigned   Index;
public:
    inline EntryRef(const Entry* pentry)
    {
        pPage = (EntryPage*)( ((UPInt)pentry) & ~(UPInt)(0x1000 - 1) );
        Index = unsigned(pentry - &pPage->Entries[0]);
    }
    inline EntryData* GetDisplayData() const { return pPage->pDisplaySnapshotPage->GetCleanData(Index); }
};

struct NodeData
{
    char     pad0[0xa];
    unsigned short Flags;
    char     pad1[0x70 - 0xc];
    RectF    AproxLocalBounds;
    char     pad2[0xa0 - 0x80];
    Viewport VP;
    bool Scaleform_Render_TreeNode_NodeData_expandByFilterBounds(RectF* bounds, bool boundsEmpty) const;
    inline bool Is3D() const { return (Flags & 0x200) != 0; }
    inline bool expandByFilterBounds(RectF* bounds, bool boundsEmpty) const { return Scaleform_Render_TreeNode_NodeData_expandByFilterBounds(bounds, boundsEmpty); }
};

struct TreeNode : public Entry
{
    inline const NodeData* GetDisplayData() const { return (const NodeData*)EntryRef(this).GetDisplayData(); }
};

class TreeCacheNode
{
public:
    char           pad0[0x18];
    TreeCacheNode* pRoot;
    TreeNode*      pNode;
    char           pad1[8];
    TreeCacheNode* pParent;

    enum CacheableBoundResult
    {
        CacheableBoundResult_CompletelyClipped,
        CacheableBoundResult_PartiallyClipped,
        CacheableBoundResult_FullyVisible
    };
    inline TreeNode*       GetNode() const { return pNode; }
    inline const NodeData* GetNodeData() const { return GetNode()->GetDisplayData(); }
    inline TreeCacheNode*  GetParent() const { return pParent; }

    CacheableBoundResult calcCacheableBounds(RectF* returnBounds, Matrix2F* areaMatrix,
                                             const Matrix3F& viewMatrix, const Matrix4F& viewProjMatrix,
                                             RectF* cullRect = 0);
};

inline RectF TransformBounds3D(const Matrix4F& viewproj, const Viewport& vp, const Matrix3F& viewMatrix, const RectF& inputBounds, bool orient = false)
{
    RectF clipBounds;
    Matrix4F wvp(viewproj, viewMatrix);
    wvp.EncloseTransformHomogeneous(&clipBounds, inputBounds);
    switch(vp.Flags & Viewport::View_Orientation_Mask)
    {
        default:
            break;
        case Viewport::View_Orientation_L90:
        case Viewport::View_Orientation_R90:
            if ( orient )
                return Viewport::ScaleToViewport(0, 0, vp.Height, vp.Width, clipBounds);
            break;
    }
    return Viewport::ScaleToViewport(0, 0, vp.Width, vp.Height, clipBounds);
}

// src: PC_PDB_2019 0x142363a30
TreeCacheNode::CacheableBoundResult TreeCacheNode::calcCacheableBounds(
    RectF* returnBounds, Matrix2F* areaMatrix, const Matrix3F& viewMatrix,
    const Matrix4F& viewProjMatrix, RectF* cullRect)
{
    const NodeData* data = GetNodeData();
    if (!pRoot)
        return CacheableBoundResult_CompletelyClipped;

    bool has3d = data->Is3D();
    TreeCacheNode * pparent = this;
    while ( pparent && !has3d )
    {
        has3d |= pparent->GetNodeData()->Is3D();
        pparent = pparent->GetParent();
    }

    RectF cullRectTemp, reasonableCullRect;
    RectF viewClipRect;

    if ( !has3d )
    {
        Matrix2F viewMatrix2D;
        viewMatrix2D.SetMatrix(viewMatrix);
        *returnBounds = data->AproxLocalBounds;
        viewMatrix2D.EncloseTransform(&viewClipRect, *returnBounds);
    }
    else
    {
        const Viewport & vp = pRoot->GetNodeData()->VP;
        viewClipRect = TransformBounds3D( viewProjMatrix, vp, viewMatrix, data->AproxLocalBounds );
    }

    const Viewport & vp = pRoot->GetNodeData()->VP;
    vp.GetCullRectF(&cullRectTemp);
    if ( !cullRect )
        cullRect = &cullRectTemp;
    RectF orientCullRect = *cullRect;
    switch ( vp.Flags & Viewport::View_Orientation_Mask )
    {
        case Viewport::View_Orientation_L90:
        case Viewport::View_Orientation_R90:
            orientCullRect = cullRectTemp;
            Alg::Swap(orientCullRect.x1, orientCullRect.y1);
            Alg::Swap(orientCullRect.x2, orientCullRect.y2);
    }

    RectF expandedCullRect = orientCullRect;
    data->expandByFilterBounds(&expandedCullRect, false);
    reasonableCullRect = orientCullRect;
    reasonableCullRect.Expand(32.0f, 32.0f);
    expandedCullRect.IntersectRect(&expandedCullRect, reasonableCullRect );

    bool fullyVisible = true;
    RectF tempRect = viewClipRect;
    if (!reasonableCullRect.Contains(viewClipRect))
    {
        fullyVisible = false;
        if (!reasonableCullRect.IntersectRect(&tempRect, viewClipRect))
            return CacheableBoundResult_CompletelyClipped;
    }

    viewClipRect.x1 = floorf(tempRect.x1);
    viewClipRect.y1 = floorf(tempRect.y1);
    viewClipRect.x2 = ceilf(tempRect.x2);
    viewClipRect.y2 = ceilf(tempRect.y2);

    *returnBounds = viewClipRect;
    areaMatrix->SetMatrix(viewClipRect.Width(), 0.0f, viewClipRect.x1, 0.0f, viewClipRect.Height(), viewClipRect.y1);
    return fullyVisible ? CacheableBoundResult_FullyVisible : CacheableBoundResult_PartiallyClipped;
}

}}
}   // namespace ns_Scaleform_Render_TreeCacheNode_calcCacheableBounds

// @f4 0x142363fb0  Scaleform/render/Render_TreeCacheNode.cpp:514
namespace ns_Scaleform_Render_TreeCacheNode_calcChildMaskBounds {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TreeCacheNode.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142363fb0
extern "C" void* memset(void* dst, int value, size_t count);
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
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
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorMov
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
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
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
namespace Scaleform { namespace Render {
enum EdgeAAMode
{
    EdgeAA_Inherit = 0x0000,
    EdgeAA_On      = 0x0004,
    EdgeAA_Off     = 0x0008,
    EdgeAA_Disable = 0x000C
};
enum TreeNodeFlags
{
    NF_Visible              = 0x0001,
    NF_HasMask              = 0x0010,
    NF_MaskNode             = 0x0020,
    NF_3D                   = 0x0200,
    NF_HasFilter            = 0x0400,
    NF_HasViewMatrix3D      = 0x0800,
    NF_HasProjectionMatrix3D= 0x1000,
    NF_HasOrigScale9Parent  = 0x2000,
    NF_3DChild              = 0x4000,
    NF_EdgeAA_Inherit   = EdgeAA_Inherit,
    NF_EdgeAA_On        = EdgeAA_On,
    NF_EdgeAA_Off       = EdgeAA_Off,
    NF_EdgeAA_Disable   = EdgeAA_Disable,
    NF_EdgeAA_Mask      = 0x000C,
    NF_Culled           = 0x0002,
    NF_PartOfMask       = 0x0040,
    NF_PartOfScale9     = 0x0080,
    NF_PartOf3D         = 0x0100,
    NF_PartOfFilter     = 0x0200,
    NF_ExpandedBounds   = 0x0400,
    NF_TreeNode_Mask    = NF_Visible | NF_HasMask | NF_MaskNode | NF_3D | NF_EdgeAA_Mask | NF_HasFilter |
                          NF_HasViewMatrix3D | NF_HasProjectionMatrix3D | NF_HasOrigScale9Parent | NF_3DChild,
    NF_CacheNode_Mask   = NF_TreeNode_Mask |
                          NF_Culled | NF_PartOfMask | NF_PartOfScale9 | NF_ExpandedBounds | NF_3D |
                          NF_HasOrigScale9Parent | NF_PartOf3D | NF_PartOfFilter
};
enum TreeChangeConstants
{
    Change_Context_NewNode  = 0x80000000,
    Change_Context_Mask     = Change_Context_NewNode,
    Change_Matrix           = 0x00000001,
    Change_CxForm           = 0x00000002,
    Change_Visible          = 0x00000004,
    Change_AproxBounds      = 0x00000008,
    Change_MorphRatio       = 0x00000010,
    Change_EdgeAAMode       = 0x00000020,
    Change_IsMask           = 0x00000080,
    Change_ChildInsert      = 0x00000100,
    Change_ChildRemove      = 0x00000200,
    Change_Shape            = 0x00000400,
    Change_TextLayout       = Change_Shape,
    Change_Viewport         = 0x00001000,
    Change_3D               = 0x00002000,
    Change_Node_Mask        = 0x0000FFFF,
    Change_State_Scale9             = 0x00010000,
    Change_State_BlendMode          = 0x00020000,
    Change_State_MaskNode           = 0x00040000,
    Change_State_ViewMatrix3D       = 0x00080000,
    Change_State_ProjectionMatrix3D = 0x00100000,
    Change_State_Filter             = 0x00200000,
    Change_State_UserData           = 0x00400000,
    Change_State_Mask               = 0x00FF0000,
    Change_State_Effect_Mask= Change_State_BlendMode | Change_State_MaskNode | Change_State_Filter |
                              Change_State_ViewMatrix3D | Change_State_ProjectionMatrix3D | Change_State_UserData,
    Change_HandleChanges_Mask = Change_ChildInsert | Change_ChildRemove | Change_EdgeAAMode |
                                Change_Shape | Change_TextLayout | Change_MorphRatio | Change_3D | Change_Viewport,
    Update_Pattern          = 0x01000000,
    Update_PatternBounds    = 0x02000000,
    Update_Pattern_Mask     = 0x03000000,
    Update_InList           = 0x80000000
};
}}
namespace Scaleform { namespace Render {
class TreeCacheNode;
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
}
    using ContextImpl::Context;
    using ContextImpl::ContextData_ImplMixin;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
struct EntryPage;
struct SnapshotPage;
class EntryData;
class EntryChange;
class Entry
{
protected:
    friend class Snapshot;
    union {
        Entry*      pPrev;
        EntryChange*pChange;
    };
    union {
        Entry*      pNext;
        UPInt       RefCount;
    };
    EntryData*      pNative;
    TreeCacheNode*  pRenderer;
    Entry*          pParent;
    struct PropagateNode : public ListNode<PropagateNode>
    {
    };
    PropagateNode   PNode;
public:
    inline const EntryData* GetDisplayDataBase() const;
};
class EntryData
{
public:
    virtual ~EntryData();
protected:
    UInt16      Type;
public:
    UInt16      Flags;
};
class EntryRef
{
    EntryPage* pPage;
    unsigned   Index;
public:
    inline EntryRef(const Entry* pentry);
    inline EntryData*       GetDisplayData() const;
};
struct EntryPageBase : public ListNode<EntryPageBase>
{
    unsigned        UseCount;
    Snapshot*       pSnapshot;
    SnapshotPage*   pSnapshotPage;
    SnapshotPage*   pDisplaySnapshotPage;
    SnapshotPage*   pTempPage;
};
enum {
    EntryPageAllocAlign = 0x1000,
    EntryPageAllocSize  = 0x1000 - sizeof(void*),
    PageEntryCount      = (EntryPageAllocSize - sizeof(EntryPageBase)) / sizeof(Entry)
};
struct EntryPage : public EntryPageBase
{
    Entry           Entries[PageEntryCount];
};
struct SnapshotPage : public ListNode<SnapshotPage>
{
    EntryPage*      pEntryPage;
    SnapshotPage*   pOlderSnapshotPage;
    SnapshotPage*   pNewerSnapshotPage;
    EntryData*      pData[PageEntryCount];
    EntryData*      GetCleanData(unsigned index)        { return (EntryData*)(((UPInt)pData[index]) & ~(UPInt)1); }
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
    typedef ContextImpl::EntryData      EntryData;
};
const EntryData* Entry::GetDisplayDataBase() const
{
    return EntryRef(this).GetDisplayData();
}
EntryRef::EntryRef(const Entry* pentry)
{
    pPage = (EntryPage*)( ((UPInt)pentry) & ~(UPInt)(EntryPageAllocAlign-1) );
    Index = unsigned(pentry - &pPage->Entries[0]);
}
EntryData* EntryRef::GetDisplayData() const
{
    return pPage->pDisplaySnapshotPage->GetCleanData(Index);
}
template <class C, class B>
class ContextData_ImplMixin : public B
{
};
}}}
namespace Scaleform { namespace Render {
class Cxform
{
public:
    __declspec(align(16)) float M[2][4];
};
}}
namespace Scaleform { namespace Render {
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
    enum NoInitType { NoInit };
    inline Rect( )                                         { SetRect(0, 0, 0, 0); }
    inline Rect(NoInitType)                                { }
    inline Rect(T left, T top, T right, T bottom)          { SetRect(left, top, right, bottom); }
    inline void SetRect(T l, T t, T r, T b)                      { x1=l; y1=t; x2=r; y2=b; }
    inline void SetRect(const Rect<T> &rc)                       { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
    inline bool IsEmpty() const    { return (x1 >= x2) || (y1 >= y2); }
    inline const Rect<T>& operator =  (const Rect<T> &r)   { SetRect(r); return *this; }
};
typedef Rect<float>  RectF;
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
    inline Matrix2x4(const Matrix2x4 &m);
    inline void        SetMatrix(const Matrix2x4 &m);
     void     SetIdentity();
     void     SetInverse(const Matrix2x4& m);
     Matrix2x4&  Append        (const Matrix2x4& m);
     void     EncloseTransform(Rect<T> *pr, const Rect<T>& r) const;
    Rect<T>            EncloseTransform(const Rect<T>& r) const;
};
template<typename T>
inline Matrix2x4<T>::Matrix2x4()
{
    SetIdentity();
}
template<typename T>
inline Matrix2x4<T>::Matrix2x4(const Matrix2x4<T> &m)
{
    SetMatrix(m);
}
template<typename T>
inline void    Matrix2x4<T>::SetMatrix(const Matrix2x4<T> &m)
{
    M[0][0] = m.M[0][0];
    M[0][1] = m.M[0][1];
    M[0][2] = m.M[0][2];
    M[0][3] = m.M[0][3];
    M[1][0] = m.M[1][0];
    M[1][1] = m.M[1][1];
    M[1][2] = m.M[1][2];
    M[1][3] = m.M[1][3];
}
template<typename T>
inline Rect<T>  Matrix2x4<T>::EncloseTransform(const Rect<T>& r) const
{
    Rect<T> d(Rect<T>::NoInit);
    EncloseTransform(&d, r);
    return d;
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
template<typename T>
void    Matrix2x4<T>::SetInverse(const Matrix2x4& m)
{
    T   det = m.M[0][0] * m.M[1][1] - m.M[0][1] * m.M[1][0];
    if (det == 0.0f)
    {
        SetIdentity();
        M[0][3] = -m.M[0][3];
        M[1][3] = -m.M[1][3];
    }
    else
    {
        T   invDet = 1.0f / det;
        M[0][0] =  m.M[1][1] * invDet;
        M[1][1] =  m.M[0][0] * invDet;
        M[0][1] = -m.M[0][1] * invDet;
        M[1][0] = -m.M[1][0] * invDet;
        M[0][3] = -(M[0][0] * m.M[0][3] + M[0][1] * m.M[1][3]);
        M[1][3] = -(M[1][0] * m.M[0][3] + M[1][1] * m.M[1][3]);
    }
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
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
    template <typename T>
    class Matrix3x4Ref: public Matrix3x4<T>, public RefCountBase<Matrix3x4<T>, Stat_Default_Mem>
    {
    };
    typedef Matrix3x4<float> Matrix3F;
    template<>
    class Matrix3x4Data<float>
    {
    public:
        static const unsigned Rows = 3;
        __declspec(align(16)) float M[Rows][4];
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
    enum
    {
        View_IsRenderTexture    = 1,
        View_AlphaComposite     = 2,
        View_UseScissorRect     = 4,
        View_NoSetState         = 8,
        View_Orientation_Normal = 0x00,
        View_Orientation_R90    = 0x10,
        View_Orientation_180    = 0x20,
        View_Orientation_L90    = 0x30,
        View_Orientation_Mask   = 0x30,
		View_Stereo_SplitV		= 0x40,
		View_Stereo_SplitH		= 0x80,
		View_Stereo_AnySplit    = 0xc0,
        View_RenderTextureAlpha = View_IsRenderTexture|View_AlphaComposite,
        View_HalfPixelOffset    = 0x100,
        View_NoClear            = 0x200
    };
    template< typename T >
    static RectF ScaleToViewport( T left, T top, T width, T height, RectF & bounds )
    {
        RectF viewportBounds;
        viewportBounds.x1 = scaleX((int)left, (int)width,  bounds.x1);
        viewportBounds.y1 = scaleY((int)top,  (int)height, bounds.y2);
        viewportBounds.x2 = scaleX((int)left, (int)width,  bounds.x2);
        viewportBounds.y2 = scaleY((int)top,  (int)height, bounds.y1);
        return viewportBounds;
    }
    static float scaleX(int left, int width, float x)
    {
        (left);
        return width * (x+1) / 2.f;
    }
    static float scaleY(int top, int height, float y)
    {
        (top);
        return height * (-y+1) / 2.f;
    }
};
}}
namespace Scaleform { namespace Render {
class StateData
{
public:
    class Interface
    {
    };
};
class StateBag : private StateData
{
};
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
class TreeNode : public Context::Entry
{
public:
    class NodeData : public Context::EntryData
    {
    private:
        Matrix3F    M34;
    public:
        StateBag    States;
        Cxform      Cx;
        RectF    AproxLocalBounds;
        RectF    AproxParentBounds;
        bool  Is3D() const          { return (Flags & NF_3D) != 0; }
        const Matrix2F &M2D() const { return *(Matrix2F *)(void*)&M34; }
    };
      inline const NodeData* GetDisplayData() const { return (const NodeData*)Entry::GetDisplayDataBase(); }
};
class TreeNodeArray
{
public:
    enum {
        FixedStoreSize = 2,
        FirstNodeSize  = 2,
        RoundMultiple  = 4,
        RoundMask      = RoundMultiple-1
    };
    union  {
        TreeNode*  pNodes[FixedStoreSize];
        UPInt      pData[FixedStoreSize];
    };
};
class TreeContainer : public TreeNode
{
public:
    class NodeData : public ContextData_ImplMixin<NodeData, TreeNode::NodeData>
    {
    public:
        TreeNodeArray Children;
    };
};
class TreeRoot : public TreeContainer
{
public:
    class NodeData : public ContextData_ImplMixin<NodeData, TreeContainer::NodeData>
    {
    public:
        Viewport VP;
    };
      inline const NodeData* GetDisplayData() const { return (const NodeData*)Entry::GetDisplayDataBase(); }
};
}}
namespace Scaleform { namespace Render {
class Renderer2DImpl;
struct MeshStagingNode : public ListNode<MeshStagingNode>
{
};
class MeshBase : public RefCountBase<MeshBase, StatRender_MeshCacheMgmt_Mem>, public MeshStagingNode
{
};
class RenderQueueItem
{
};
}}
namespace Scaleform { namespace Render {
class TreeCacheRoot;
}}
namespace Scaleform { namespace Render {
class CacheEffectChain
{
};
}}
namespace Scaleform { namespace Render {
typedef Matrix2F Matrix;
}}
namespace Scaleform { namespace Render {
class TreeCacheNode : public ListNode<TreeCacheNode>,
                      public NewOverrideBase<StatRender_TreeCache_Mem>
{
public:
    TreeCacheRoot*          pRoot;
    TreeNode*               pNode;
    Renderer2DImpl*         pRenderer2D;
    TreeCacheNode*          pParent;
    CacheEffectChain        Effects;
private:
    TreeCacheNode*          pMask;
public:
    typedef TreeNode::NodeData NodeData;
    inline TreeNode*       GetNode() const     { return pNode; }
    inline const NodeData* GetNodeData() const { return GetNode()->GetDisplayData(); }
    TreeCacheNode*      GetParent() const            { return pParent; }
    virtual void    HandleChanges(unsigned changeBits) = 0;
    bool            calcChildMaskBounds(RectF *bounds, TreeCacheNode *child);
    void            CalcViewMatrix(Matrix2F* pviewMatrix) const;
};
class TreeCacheContainer : public TreeCacheNode
{
};
class TreeCacheRoot : public TreeCacheContainer
{
public:
    typedef TreeRoot::NodeData NodeData;
    inline TreeRoot*       GetNode() const { return (TreeRoot*)pNode; }
    inline const NodeData* GetNodeData() const { return GetNode()->GetDisplayData(); }
};
}}
namespace Scaleform { namespace Render {
bool TreeCacheNode::calcChildMaskBounds(RectF *bounds, TreeCacheNode* child)
{
    TreeCacheNode*            maskNodeCache= child->pMask;
    const TreeNode::NodeData* maskNodeData = maskNodeCache->GetNodeData();
    if (maskNodeData->AproxParentBounds.IsEmpty())
        return false;
    bool has3d = maskNodeData->Is3D();
    TreeCacheNode * pparent = this;
    Matrix4F viewproj;
    while ( pparent && !has3d )
    {
        has3d |= pparent->GetNodeData()->Is3D();
        pparent = pparent->GetParent();
    }
    if ( has3d )
    {
        const Viewport & vp = pRoot->GetNodeData()->VP;
        RectF fullVP(-1,-1,1,1);
        switch(vp.Flags & Viewport::View_Orientation_Mask)
        {
            default:
                *bounds = Viewport::ScaleToViewport(vp.Left, vp.Top, vp.Width, vp.Height, fullVP);
                break;
            case Viewport::View_Orientation_L90:
            case Viewport::View_Orientation_R90:
                *bounds = Viewport::ScaleToViewport(vp.Left, vp.Top, vp.Height, vp.Width, fullVP);
                break;
        }
        return true;
    }
    const TreeNode::NodeData* childData = child->GetNodeData();
    Matrix m(maskNodeData->M2D());
    if (maskNodeCache->GetParent() != this)
    {
        if (maskNodeCache->GetParent() == child)
            m.Append(childData->M2D());
        else
        {
            maskNodeCache->CalcViewMatrix(&m);
            Matrix m2, m3;
            CalcViewMatrix(&m3);
            m2.SetInverse(m3);
            m.Append(m3);
        }
    }
    *bounds = m.EncloseTransform(maskNodeData->AproxLocalBounds);
    return true;
}
}}
}   // namespace ns_Scaleform_Render_TreeCacheNode_calcChildMaskBounds

// @f4 0x1423642c0  Scaleform/render/Render_TreeCacheNode.cpp:591
namespace ns_Scaleform_Render_TreeCacheNode_calcMaskBounds {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TreeCacheNode.cpp, TreeCacheNode::calcMaskBounds
// src: PC_PDB_2019 0x1423642c0

extern "C" float floorf(float);
extern "C" float ceilf(float);

namespace Scaleform { namespace Render {

typedef size_t UPInt;

template<class T>
class RectData
{
public:
    __declspec(align(16)) T x1;
    T y1, x2, y2;
};

template<class T>
class Rect : public RectData<T>
{
public:
    enum NoInitType { NoInit };
    Rect(NoInitType) {}
    Rect() { x1 = 0; y1 = 0; x2 = 0; y2 = 0; }
    Rect(const Rect& rc) { x1 = rc.x1; y1 = rc.y1; x2 = rc.x2; y2 = rc.y2; }
    const Rect& operator=(const Rect& r) { x1 = r.x1; y1 = r.y1; x2 = r.x2; y2 = r.y2; return *this; }
    using RectData<T>::x1;
    using RectData<T>::y1;
    using RectData<T>::x2;
    using RectData<T>::y2;
    T Width() const { return x2 - x1; }
    T Height() const { return y2 - y1; }
    bool Intersects(const Rect& r) const
    {
        if ((y2 >= r.y1) && (r.y2 >= y1))
            if ((r.x2 >= x1) && (x2 >= r.x1))
                return 1;
        return 0;
    }
    bool IntersectRect(Rect* pdest, const Rect& r) const
    {
        if (!Intersects(r)) return 0;
        pdest->x1 = (x1 > r.x1) ? x1 : r.x1;
        pdest->x2 = (x2 > r.x2) ? r.x2 : x2;
        pdest->y1 = (y1 > r.y1) ? y1 : r.y1;
        pdest->y2 = (y2 > r.y2) ? r.y2 : y2;
        return 1;
    }
    void UnionRect(Rect* pdest, const Rect& r) const
    {
        pdest->x1 = (x1 > r.x1) ? r.x1 : x1;
        pdest->x2 = (x2 > r.x2) ? x2 : r.x2;
        pdest->y1 = (y1 > r.y1) ? r.y1 : y1;
        pdest->y2 = (y2 > r.y2) ? y2 : r.y2;
    }
    const Rect operator|(const Rect& r) const { Rect dest(NoInit); UnionRect(&dest, r); return dest; }
};
typedef Rect<float> RectF;

template<class T>
class Matrix3x4
{
public:
    T M[3][4];
    Matrix3x4() { Clear(); M[0][0] = 1; M[1][1] = 1; M[2][2] = 1; }
    void Clear() { memset(M, 0, sizeof(M)); }
};
typedef Matrix3x4<float> Matrix3F;

template<class T>
class Matrix4x4
{
public:
    T M[4][4];
    Matrix4x4() { Clear(); M[0][0] = 1; M[1][1] = 1; M[2][2] = 1; M[3][3] = 1; }
    Matrix4x4(int) {}
    Matrix4x4(const Matrix4x4& m1, const Matrix3x4<T>& m2) { MultiplyMatrix(m1, m2); }
    void Clear() { memset(M, 0, sizeof(M)); }
    void MultiplyMatrix(const Matrix4x4& m1, const Matrix3x4<T>& m2);
    void EncloseTransformHomogeneous(Rect<T>* pr, const Rect<T>& r) const;
};
typedef Matrix4x4<float> Matrix4F;

template<class T>
class Matrix2x4
{
public:
    T M[2][4];
    void SetMatrix(const Matrix3F& m)
    {
        M[0][0] = m.M[0][0];
        M[0][1] = m.M[0][1];
        M[0][2] = m.M[0][2];
        M[0][3] = m.M[0][3];
        M[1][0] = m.M[1][0];
        M[1][1] = m.M[1][1];
        M[1][2] = m.M[1][2];
        M[1][3] = m.M[1][3];
    }
    void SetMatrix(const Matrix2x4& m)
    {
        M[0][0] = m.M[0][0];
        M[0][1] = m.M[0][1];
        M[0][2] = m.M[0][2];
        M[0][3] = m.M[0][3];
        M[1][0] = m.M[1][0];
        M[1][1] = m.M[1][1];
        M[1][2] = m.M[1][2];
        M[1][3] = m.M[1][3];
    }
    void SetMatrix(T v0_Sx, T v1_ShX, T v2_Tx, T v3_Shy, T v4_Sy, T v5_Ty)
    {
        M[0][0] = v0_Sx;  M[0][1] = v1_ShX; M[0][2] = 0; M[0][3] = v2_Tx;
        M[1][0] = v3_Shy; M[1][1] = v4_Sy;  M[1][2] = 0; M[1][3] = v5_Ty;
    }
    Matrix2x4() {}
    Matrix2x4(const Matrix2x4& m) { SetMatrix(m); }
    Matrix2x4& Append(const Matrix2x4& m);
    void EncloseTransform(Rect<T>* pr, const Rect<T>& r) const;
    Rect<T> EncloseTransform(const Rect<T>& r) const
    {
        Rect<T> d(Rect<T>::NoInit);
        EncloseTransform(&d, r);
        return d;
    }
};
typedef Matrix2x4<float> Matrix2F;

class Viewport
{
public:
    int BufferWidth, BufferHeight;
    int Left, Top;
    int Width, Height;
    int ScissorLeft, ScissorTop;
    int ScissorWidth, ScissorHeight;
    unsigned Flags;

    static float scaleX(int left, int width, float x) { return width * (x + 1) / 2.f; }
    static float scaleY(int top, int height, float y) { return height * (-y + 1) / 2.f; }
    static RectF ScaleToViewport(int left, int top, int width, int height, RectF& bounds)
    {
        RectF viewportBounds;
        viewportBounds.x1 = scaleX((int)left, (int)width, bounds.x1);
        viewportBounds.y1 = scaleY((int)top, (int)height, bounds.y2);
        viewportBounds.x2 = scaleX((int)left, (int)width, bounds.x2);
        viewportBounds.y2 = scaleY((int)top, (int)height, bounds.y1);
        return viewportBounds;
    }
};

enum MaskEffectState
{
    MES_NoMask,
    MES_Culled,
    MES_Combinable,
    MES_Entry_Count
};

struct EntryData
{
    virtual ~EntryData();
    unsigned short Type;
    unsigned short Flags;
    char pad[4];
};

enum { NF_3D = 0x200 };

struct NodeData : public EntryData
{
    Matrix3F M34;
    char States[16];
    char Cx[32];
    RectF AproxLocalBounds;
    RectF AproxParentBounds;
    bool Is3D() const { return (Flags & NF_3D) != 0; }
    const Matrix2F& M2D() const { return *(const Matrix2F*)(const void*)&M34; }
};

struct RootNodeData : public NodeData
{
    char pad2[0x10];
    Viewport VP;
};

struct Entry
{
    char pad[56];
};

struct SnapshotPage
{
    char hdr[0x28];
    EntryData* pData[1];
    EntryData* GetCleanData(unsigned index) { return (EntryData*)(((UPInt)pData[index]) & ~(UPInt)1); }
};

struct EntryPage
{
    char hdr[0x28];
    SnapshotPage* pDisplaySnapshotPage;
    SnapshotPage* pTempPage;
    Entry Entries[1];
};

struct EntryRef
{
    EntryPage* pPage;
    unsigned Index;
    EntryRef(const Entry* pentry)
    {
        pPage = (EntryPage*)(((UPInt)pentry) & ~(UPInt)(0x1000 - 1));
        Index = unsigned(pentry - &pPage->Entries[0]);
    }
    EntryData* GetDisplayData() const { return pPage->pDisplaySnapshotPage->GetCleanData(Index); }
};

struct TreeNode : public Entry
{
    const NodeData* GetDisplayData() const { return (const NodeData*)EntryRef(this).GetDisplayData(); }
    const RootNodeData* GetRootDisplayData() const { return (const RootNodeData*)EntryRef(this).GetDisplayData(); }
};

class TreeCacheRoot;

class TreeCacheNode
{
public:
    virtual ~TreeCacheNode();
    void* pNext;
    void* pPrev;
    TreeCacheRoot* pRoot;
    TreeNode* pNode;
    void* pRenderer2D;
    TreeCacheNode* pParent;
    void* Effects;
    TreeCacheNode* pMask;

    TreeNode* GetNode() const { return pNode; }
    const NodeData* GetNodeData() const { return GetNode()->GetDisplayData(); }
    TreeCacheNode* GetParent() const { return pParent; }
    bool HasMask() const { return pMask != 0; }
    TreeCacheNode* GetMask() const { return pMask; }
    void CalcViewMatrix(Matrix3F* matrix, Matrix4F* proj) const;

    MaskEffectState calcMaskBounds(RectF* maskBounds, Matrix2F* boundAreaMatrix,
                                   const Matrix3F& viewMatrix, const Matrix4F& viewProjMatrix);
};

class TreeCacheRoot : public TreeCacheNode
{
public:
    const RootNodeData* GetRootNodeData() const { return GetNode()->GetRootDisplayData(); }
};

__forceinline RectF TransformBounds3D(const Matrix4F& viewproj, const Viewport& vp, const Matrix3F& viewMatrix, const RectF& inputBounds)
{
    RectF clipBounds;
    Matrix4F wvp(viewproj, viewMatrix);
    wvp.EncloseTransformHomogeneous(&clipBounds, inputBounds);
    return Viewport::ScaleToViewport(0, 0, vp.Width, vp.Height, clipBounds);
}

inline void SnapRectToPixels(RectF& rect, float numPixels)
{
    rect.x1 = floorf(rect.x1 - numPixels * 20.0f);
    rect.y1 = floorf(rect.y1 - numPixels * 20.0f);
    rect.x2 = ceilf(rect.x2 + numPixels * 20.0f);
    rect.y2 = ceilf(rect.y2 + numPixels * 20.0f);
}

MaskEffectState TreeCacheNode::calcMaskBounds(RectF* maskBounds, Matrix2F* boundAreaMatrix,
                                              const Matrix3F& viewMatrix, const Matrix4F& viewProjMatrix)
{
    float pixelSnap = 8.0f;
    const NodeData* data = GetNodeData();
    const NodeData* maskNodeData = GetMask()->GetNodeData();
    if (!pRoot)
        return MES_NoMask;

    bool has3d = maskNodeData->Is3D();
    TreeCacheNode* pparent = this;
    while (pparent && !has3d)
    {
        has3d |= pparent->GetNodeData()->Is3D();
        pparent = pparent->GetParent();
    }

    if (!has3d)
    {
        Matrix2F viewMatrix2D;
        viewMatrix2D.SetMatrix(viewMatrix);

        Matrix2F m(maskNodeData->M2D());
        *maskBounds = m.EncloseTransform(maskNodeData->AproxLocalBounds);

        RectF intersect, boundsUnion;
        if (!maskBounds->IntersectRect(&intersect, data->AproxLocalBounds))
            return MES_Culled;

        maskBounds->UnionRect(&boundsUnion, data->AproxLocalBounds);

        SnapRectToPixels(boundsUnion, pixelSnap);

        boundAreaMatrix->SetMatrix(boundsUnion.Width(), 0.0f, boundsUnion.x1,
            0.0f, boundsUnion.Height(), boundsUnion.y1);
        boundAreaMatrix->Append(viewMatrix2D);
        return MES_Combinable;
    }
    else
    {
        Matrix4F maskVP;
        Matrix3F m;
        RectF contentBounds;
        GetMask()->CalcViewMatrix(&m, &maskVP);

        const Viewport& vp = (pRoot)->GetRootNodeData()->VP;
        *maskBounds = TransformBounds3D(maskVP, vp, m, maskNodeData->AproxLocalBounds);
        contentBounds = TransformBounds3D(viewProjMatrix, vp, viewMatrix, data->AproxLocalBounds);

        RectF intersect;
        if (!maskBounds->IntersectRect(&intersect, contentBounds))
            return MES_Culled;

        *maskBounds = *maskBounds | contentBounds;

        RectF viewClipRect = *maskBounds;
        SnapRectToPixels(viewClipRect, pixelSnap);

        boundAreaMatrix->SetMatrix(viewClipRect.Width(), 0.0f, viewClipRect.x1, 0.0f, viewClipRect.Height(), viewClipRect.y1);
        return MES_Combinable;
    }
}

} }
}   // namespace ns_Scaleform_Render_TreeCacheNode_calcMaskBounds

// @f4 0x142364e70  Scaleform/render/Render_TreeCacheNode.cpp:920
namespace ns_Scaleform_Render_TreeCacheNode_updateBlendCache {
// src: PC_PDB_2019 0x142364e70 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, virtual slots)
namespace Scaleform
{
    namespace Render
    {
        enum StateType
        {
            State_BlendMode = 1
        };

        enum TransformFlags
        {
            TF_Matrix = 1,
            TF_Cxform = 2
        };

        template <class T> class RectData;
        template <class T> class Rect;
        template <class T> class Matrix2x4Data;
        template <class T> class Matrix2x4;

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

        // src: PDB 1.10.155 (base, constructor, SetRect, operator=)
        template <>
        class Rect<float> : public RectData<float>
        {
        public:
            Rect()
            {
                x1 = 0;
                y1 = 0;
                x2 = 0;
                y2 = 0;
            }

            void SetRect(float left, float top, float right, float bottom)
            {
                x1 = left;
                y1 = top;
                x2 = right;
                y2 = bottom;
            }
            void SetRect(const Rect& other) { SetRect(other.x1, other.y1, other.x2, other.y2); }

            const Rect& operator=(const Rect& other)
            {
                SetRect(other);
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

        // src: PDB 1.10.155 (base, constructor, SetIdentity)
        template <>
        class Matrix2x4<float> : public Matrix2x4Data<float>
        {
        public:
            Matrix2x4() { SetIdentity(); }

            void SetIdentity()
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
        };

        template <class T>
        class Matrix3x4;

        template <class T>
        class Matrix4x4;

        // src: PDB 1.10.155 (size; the matrix as a gap)
        class Cxform
        {
        public:
            uint8_t unknown000[0x20];
        };

        class State;

        // src: PDB 1.10.155 (GetState)
        class StateBag
        {
        public:
            const State* GetState(StateType kind) const;

            uint8_t unknown000[0x10];
        };

        // src: PDB 1.10.155 (members, GetViewProj; the matrices as offset gaps)
        struct TransformArgs
        {
            const Matrix4x4<float>& GetViewProj() const;

            uint8_t unknown000[0xc0];
            Cxform Cx;
        };

        class TreeCacheNode;

        // src: PDB 1.10.155 (members, virtual slots 0-1)
        class CacheEffect
        {
        public:
            virtual ~CacheEffect();
            virtual StateType GetType() const = 0;

            CacheEffect* pNext;
            unsigned long Length;
        };

        // src: PDB 1.10.155 (base, UpdateMatrix, UpdateCxform)
        class BlendModeEffect : public CacheEffect
        {
        public:
            bool UpdateMatrix(const Matrix2x4<float>& placement);
            void UpdateCxform(const Cxform& colors);   // BlendModeEffect::UpdateCxform (src: PDB 1.10.155)
        };

        // src: PDB 1.10.155 (member, GetEffectOfType)
        class CacheEffectChain
        {
        public:
            // the first effect in the chain of the given kind, or null
            template <class Effect, StateType Kind>
            Effect* GetEffectOfType() const
            {
                CacheEffect* effect = pEffect;
                while (effect && effect->GetType() != Kind)
                    effect = effect->pNext;
                return static_cast<Effect*>(effect);
            }

            CacheEffect* pEffect;
        };

        class TreeNode
        {
        public:
            // src: PDB 1.10.155 (members; the entry base and matrix as a gap)
            class NodeData
            {
            public:
                uint8_t unknown000[0x40];
                StateBag States;
                Cxform Cx;
                Rect<float> AproxLocalBounds;
                Rect<float> AproxParentBounds;
            };
        };

        // src: PDB 1.10.155 (members, calcCacheableBounds, updateBlendCache)
        class TreeCacheNode
        {
        public:
            virtual ~TreeCacheNode();

            enum CacheableBoundResult
            {
                CacheableBoundResult_CompletelyClipped = 0
            };

            CacheableBoundResult calcCacheableBounds(Rect<float>* outBounds, Matrix2x4<float>* outMatrix,
                                                     const Matrix3x4<float>& world, const Matrix4x4<float>& projection,
                                                     Rect<float>* clip);
            void updateBlendCache(const TreeNode::NodeData* data, const TransformArgs& t, TransformFlags flags,
                                  Rect<float>* cullRect, const Matrix3x4<float>& m3, bool);

            uint8_t unknown008[0x30];
            CacheEffectChain Effects;
        };

        // a node with a blend mode keeps its blend effect's matrix and color transform current
        void TreeCacheNode::updateBlendCache(const TreeNode::NodeData* data, const TransformArgs& t,
                                             TransformFlags flags, Rect<float>* cullRect,
                                             const Matrix3x4<float>& m3, bool)
        {
            if (data->States.GetState(State_BlendMode) != 0 && (flags & (TF_Matrix | TF_Cxform)))
            {
                Matrix2x4<float> m;
                Rect<float> blendBounds;
                BlendModeEffect* blend = Effects.GetEffectOfType<BlendModeEffect, State_BlendMode>();
                if (blend)
                {
                    if (flags & TF_Matrix)
                    {
                        CacheableBoundResult bounds =
                            calcCacheableBounds(&blendBounds, &m, m3, t.GetViewProj(), cullRect);
                        if (bounds != CacheableBoundResult_CompletelyClipped)
                        {
                            blendBounds = data->AproxLocalBounds;
                            blend->UpdateMatrix(m);
                        }
                    }
                    blend->UpdateCxform(t.Cx);
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_TreeCacheNode_updateBlendCache

// @f4 0x142364fc0  Scaleform/render/Render_TreeCacheNode.cpp:326
namespace ns_Scaleform_Render_TreeCacheNode_updateCulling {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TreeCacheNode.cpp, TreeCacheNode::updateCulling
// src: PC_PDB_2019 0x142364fc0

extern "C" double fabs(double);
bool IsInValueSet2_7_13_14(unsigned v);

namespace Scaleform { namespace Render {

typedef size_t UPInt;

template<class T>
class RectData
{
public:
    __declspec(align(16)) T x1;
    T y1, x2, y2;
};

template<class T>
class Rect : public RectData<T>
{
public:
    Rect() { x1 = 0; y1 = 0; x2 = 0; y2 = 0; }
    Rect(const Rect& rc) { x1 = rc.x1; y1 = rc.y1; x2 = rc.x2; y2 = rc.y2; }
    const Rect& operator=(const Rect& r) { x1 = r.x1; y1 = r.y1; x2 = r.x2; y2 = r.y2; return *this; }
    using RectData<T>::x1;
    using RectData<T>::y1;
    using RectData<T>::x2;
    using RectData<T>::y2;
    bool Intersects(const Rect& r) const
    {
        if ((y2 >= r.y1) && (r.y2 >= y1))
            if ((r.x2 >= x1) && (x2 >= r.x1))
                return 1;
        return 0;
    }
    bool IntersectRect(Rect* pdest, const Rect& r) const;
};
typedef Rect<float> RectF;

template<class T>
class Matrix3x4
{
public:
    enum NoInitType { NoInit };
    T M[3][4];
    Matrix3x4(NoInitType) {}
};
typedef Matrix3x4<float> Matrix3F;

template<class T>
class Matrix4x4
{
public:
    T M[4][4];
    Matrix4x4(const Matrix4x4& m1, const Matrix3x4<T>& m2) { MultiplyMatrix(m1, m2); }
    void MultiplyMatrix(const Matrix4x4& m1, const Matrix3x4<T>& m2);
    void EncloseTransformHomogeneous(Rect<T>* pr, const Rect<T>& r) const;
};
typedef Matrix4x4<float> Matrix4F;

template<class T>
class Matrix2x4
{
public:
    __declspec(align(16)) T M[2][4];
    void SetMatrix(const Matrix2x4& m)
    {
        M[0][0] = m.M[0][0];
        M[0][1] = m.M[0][1];
        M[0][2] = m.M[0][2];
        M[0][3] = m.M[0][3];
        M[1][0] = m.M[1][0];
        M[1][1] = m.M[1][1];
        M[1][2] = m.M[1][2];
        M[1][3] = m.M[1][3];
    }
    void SetIdentity()
    {
        M[0][0] = 1; M[0][1] = 0; M[0][2] = 0; M[0][3] = 0;
        M[1][0] = 0; M[1][1] = 1; M[1][2] = 0; M[1][3] = 0;
    }
    Matrix2x4() { SetIdentity(); }
    Matrix2x4(const Matrix2x4& m) { SetMatrix(m); }
    Matrix2x4& operator=(const Matrix2x4& m) { SetMatrix(m); return *this; }
    Matrix2x4& Prepend(const Matrix2x4& m);
    void EncloseTransform(Rect<T>* pr, const Rect<T>& r) const;
};
typedef Matrix2x4<float> Matrix2F;

extern const Matrix2F Scaleform_Render_Matrix2x4_float_Identity;

class Cxform
{
public:
    __declspec(align(16)) float M[2][4];
};

class Viewport
{
public:
    enum { View_Orientation_Mask = 0x30, View_Orientation_L90 = 0x10, View_Orientation_R90 = 0x30 };
    int BufferWidth, BufferHeight;
    int Left, Top;
    int Width, Height;
    int ScissorLeft, ScissorTop;
    int ScissorWidth, ScissorHeight;
    unsigned Flags;

    static float scaleX(int left, int width, float x) { return width * (x + 1) / 2.f; }
    static float scaleY(int top, int height, float y) { return height * (-y + 1) / 2.f; }
    static RectF ScaleToViewport(int left, int top, int width, int height, RectF& bounds)
    {
        RectF viewportBounds;
        viewportBounds.x1 = scaleX((int)left, (int)width, bounds.x1);
        viewportBounds.y1 = scaleY((int)top, (int)height, bounds.y2);
        viewportBounds.x2 = scaleX((int)left, (int)width, bounds.x2);
        viewportBounds.y2 = scaleY((int)top, (int)height, bounds.y1);
        return viewportBounds;
    }
};

enum StateType { State_BlendMode = 1, State_MaskNode = 4 };

enum MaskEffectState
{
    MES_NoMask,
    MES_Culled,
    MES_Combinable,
    MES_Entry_Count
};

enum TransformFlags
{
    TF_Matrix = 0x1,
    TF_Cxform = 0x2,
    TF_NeedCull = 0x10,
    TF_CullCxform = 0x20,
    TF_Has3D = 0x80,
    TF_ForceRecache = 0x200
};

enum NodeFlags
{
    NF_Culled = 0x2,
    NF_PartOfMask = 0x40,
    NF_HasFilter = 0x400,
    NF_3DChild = 0x4000
};

enum { Update_Pattern = 0x1000000, Change_State_MaskNode = 0x40000 };

class State
{
public:
    char pad[16];
};

class BlendState : public State
{
public:
    static StateType GetType_Static() { return State_BlendMode; }
    unsigned GetBlendMode() const { return *(const unsigned*)((const char*)this + 8); }
    static bool IsTargetAllocationNeededForBlendMode(unsigned mode) { return IsInValueSet2_7_13_14(mode); }
};

class StateBag
{
public:
    char pad[16];
    const State* GetState(StateType type) const;
    template<class S>
    const S* GetState() const { return static_cast<const S*>(GetState(S::GetType_Static())); }
};

struct EntryData
{
    virtual ~EntryData();
    unsigned short Type;
    unsigned short Flags;
    char pad[4];
};

struct Entry
{
    char pad[56];
};

struct SnapshotPage
{
    char hdr[0x28];
    EntryData* pData[1];
    EntryData* GetCleanData(unsigned index) { return (EntryData*)(((UPInt)pData[index]) & ~(UPInt)1); }
};

struct EntryPage
{
    char hdr[0x28];
    SnapshotPage* pDisplaySnapshotPage;
    SnapshotPage* pTempPage;
    Entry Entries[1];
};

struct EntryRef
{
    EntryPage* pPage;
    unsigned Index;
    EntryRef(const Entry* pentry)
    {
        pPage = (EntryPage*)(((UPInt)pentry) & ~(UPInt)(0x1000 - 1));
        Index = unsigned(pentry - &pPage->Entries[0]);
    }
    EntryData* GetDisplayData() const { return pPage->pDisplaySnapshotPage->GetCleanData(Index); }
};

struct TreeNode : public Entry
{
    class NodeData : public EntryData
    {
    public:
        Matrix3F M34;
        StateBag States;
        Cxform Cx;
        RectF AproxLocalBounds;
        RectF AproxParentBounds;
        NodeData();
        unsigned GetFlags() const { return Flags; }
        bool HasFilter() const { return (Flags & NF_HasFilter) != 0; }
        const Matrix2F& M2D() const { return *(const Matrix2F*)(const void*)&M34; }
        template<class S>
        const S* GetState() const { return States.GetState<S>(); }
    };
    class RootNodeData : public NodeData
    {
    public:
        char pad2[0x10];
        Viewport VP;
    };
    const NodeData* GetDisplayData() const { return (const NodeData*)EntryRef(this).GetDisplayData(); }
    const RootNodeData* GetRootDisplayData() const { return (const RootNodeData*)EntryRef(this).GetDisplayData(); }
};
typedef TreeNode::NodeData NodeData;
typedef TreeNode::RootNodeData RootNodeData;

struct TransformArgs
{
public:
    RectF               CullRect;
private:
    Matrix3F            Mat3D;
    const void*         viewState;
    const void*         projState;
    mutable Matrix4F    ViewProj;
    mutable bool        bRecomputeViewProj;
public:
    Matrix2F            Mat;
    Cxform              Cx;

    TransformArgs(const TransformArgs& copy, const Matrix2F& mat);
    TransformArgs(const TransformArgs& copy, const Matrix3F& mat);
    void GetMatrix3D(TransformFlags flags, Matrix3F* m) const;
    const Matrix4F& GetViewProj() const;
};

class CacheEffect
{
public:
    virtual ~CacheEffect();
    virtual StateType GetType() const = 0;
    CacheEffect* pNext;
};

class MaskEffect : public CacheEffect
{
public:
    bool UpdateMatrix(MaskEffectState mes, const Matrix2F& m);
};

class CacheEffectChain
{
    CacheEffect* pEffect;
public:
    template<class EffectType, StateType Type>
    inline EffectType* GetEffectOfType() const
    {
        CacheEffect* effect = pEffect;
        while (effect && effect->GetType() != Type)
            effect = effect->pNext;
        return (EffectType*)effect;
    }
};

class TreeCacheRoot;

class TreeCacheNode
{
public:
    virtual ~TreeCacheNode();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void UpdateTransform(const NodeData* data, const TransformArgs& t, TransformFlags flags);
    void* pNext;
    void* pPrev;
    TreeCacheRoot* pRoot;
    TreeNode* pNode;
    void* pRenderer2D;
    TreeCacheNode* pParent;
    CacheEffectChain Effects;
    TreeCacheNode* pMask;
    unsigned short Depth;
    unsigned short Flags;
    unsigned UpdateFlags;

    TreeNode* GetNode() const { return pNode; }
    const NodeData* GetNodeData() const { return GetNode()->GetDisplayData(); }
    TreeCacheNode* GetParent() const { return pParent; }
    bool HasMask() const { return pMask != 0; }
    TreeCacheNode* GetMask() const { return pMask; }
    unsigned GetFlags() const { return Flags; }
    void SetFlags(unsigned f) { Flags = (unsigned short)f; }

    MaskEffectState calcMaskBounds(RectF* maskBounds, Matrix2F* boundAreaMatrix,
                                   const Matrix3F& viewMatrix, const Matrix4F& viewProjMatrix);
    void updateFilterCache(const NodeData* data, const TransformArgs& t,
                           TransformFlags flags, RectF* cullRect, const Matrix3F& m3, bool is3d);
    void updateBlendCache(const NodeData* data, const TransformArgs& t,
                          TransformFlags flags, RectF* cullRect, const Matrix3F& m3, bool is3d);
    void updateMaskTransform(TransformArgs& args, TransformFlags flags);
    inline void addParentToDepthPatternUpdate();
    TransformFlags updateCulling(const TreeNode::NodeData* data, const TransformArgs& t,
                                 RectF* cullRect, TransformFlags flags);
};

class TreeCacheRoot : public TreeCacheNode
{
public:
    const RootNodeData* GetRootNodeData() const { return GetNode()->GetRootDisplayData(); }
    void AddToDepthUpdate(TreeCacheNode* node, unsigned updateFlags);
};

inline void TreeCacheNode::addParentToDepthPatternUpdate()
{
    if (pRoot && GetParent())
        pRoot->AddToDepthUpdate(GetParent(), Update_Pattern);
}

inline RectF TransformBounds3D(const Matrix4F& viewproj, const Viewport& vp, const Matrix3F& viewMatrix, const RectF& inputBounds, bool orient = false)
{
    RectF clipBounds;
    Matrix4F wvp(viewproj, viewMatrix);
    wvp.EncloseTransformHomogeneous(&clipBounds, inputBounds);
    switch (vp.Flags & Viewport::View_Orientation_Mask)
    {
        default:
            break;
        case Viewport::View_Orientation_L90:
        case Viewport::View_Orientation_R90:
            if (orient)
                return Viewport::ScaleToViewport(0, 0, vp.Height, vp.Width, clipBounds);
            break;
    }
    return Viewport::ScaleToViewport(0, 0, vp.Width, vp.Height, clipBounds);
}

TransformFlags TreeCacheNode::updateCulling(
    const TreeNode::NodeData* data, const TransformArgs& t,
    RectF* cullRect, TransformFlags flags)
{
    enum CullReason
    {
        NotCulled,
        MaskCulled,
        AlphaCulled,
        TransformCulled,
        TransformCulled_NearFar,
        TransformCulled_3D
    };

    CullReason reason = NotCulled;
    bool culled = false;
    bool is3d = (flags & TF_Has3D) != 0;
    if (flags & TF_NeedCull)
    {
        RectF bounds;

        Matrix3F        m3(Matrix3F::NoInit);

        bool blendNeedsM3 = (data->GetState<BlendState>() != 0 &&
            BlendState::IsTargetAllocationNeededForBlendMode(data->GetState<BlendState>()->GetBlendMode()));

        if (HasMask() || data->HasFilter() || blendNeedsM3)
        {
            t.GetMatrix3D(flags, &m3);
        }

        if (HasMask())
        {
            Matrix2F        maskAreaMatrix;
            MaskEffect*     maskEffect = Effects.GetEffectOfType<MaskEffect, State_MaskNode>();
            MaskEffectState mes;

            if (maskEffect)
            {
                mes = calcMaskBounds(&bounds, &maskAreaMatrix, m3, t.GetViewProj());
                if (maskEffect->UpdateMatrix(mes, maskAreaMatrix))
                {
                    UpdateFlags |= Change_State_MaskNode;
                    addParentToDepthPatternUpdate();
                }
            }
            else
            {
                mes = calcMaskBounds(&bounds, &maskAreaMatrix, m3, t.GetViewProj());
            }

            if (mes != MES_NoMask)
            {
                if (mes == MES_Culled)
                {
                    reason = MaskCulled;
                    culled = true;
                }
                else
                {
                    bool doCull = true;
                    if (!is3d)
                    {
                        t.Mat.EncloseTransform(&bounds, bounds);
                    }
                    else
                    {
                        TransformBounds3D(t.GetViewProj(), pRoot->GetRootNodeData()->VP, m3, bounds);
                        if (pRoot->GetRootNodeData()->VP.Flags & Viewport::View_Orientation_Mask)
                            doCull = false;
                    }

                    if (doCull && !cullRect->IntersectRect(cullRect, bounds))
                    {
                        culled = true;
                        reason = MaskCulled;
                    }
                }
            }
        }

        updateFilterCache(data, t, flags, cullRect, m3, is3d);
        updateBlendCache(data, t, flags, cullRect, m3, is3d);

        if ((flags & TF_CullCxform) && !culled)
        {
            if (((float)fabs(t.Cx.M[0][3]) < 0.001f) && ((float)fabs(t.Cx.M[1][3]) < (1.0f/255.0f)) &&
                !(GetFlags() & NF_PartOfMask))
            {
                culled = true;
                reason = AlphaCulled;
            }
        }

        if (!culled && pRoot)
        {
            if (!is3d)
            {
                t.Mat.EncloseTransform(&bounds, data->AproxLocalBounds);
                if (!cullRect->Intersects(bounds))
                {
                    culled = true;
                    reason = TransformCulled;
                }
            }
            else
            {
                Matrix3F m3(Matrix3F::NoInit);
                t.GetMatrix3D(flags, &m3);

                RectF viewportBounds = TransformBounds3D(t.GetViewProj(), pRoot->GetRootNodeData()->VP, m3, data->AproxLocalBounds, true);
                if (!cullRect->Intersects(viewportBounds))
                {
                    reason = TransformCulled_3D;
                    culled = true;
                }
            }
        }
    }

    if (pRoot && pRoot->GetRootNodeData()->VP.Flags & Viewport::View_Orientation_Mask)
        culled = false;

    if (culled && reason == TransformCulled_3D)
        culled = false;

    if (culled && reason == TransformCulled && data->GetFlags() & NF_3DChild)
        culled = false;

    if (culled && (this != pRoot))
    {
        if (!(GetFlags() & NF_Culled))
        {
            SetFlags(GetFlags() | NF_Culled);
            addParentToDepthPatternUpdate();
        }

        flags = (TransformFlags)(flags & ~TF_NeedCull);
    }
    else if (GetFlags() & NF_Culled)
    {
        SetFlags(GetFlags() & ~NF_Culled);
        addParentToDepthPatternUpdate();
    }

    if (HasMask())
    {
        if (!(flags & TF_Has3D))
        {
            TransformArgs args(t, t.Mat);
            TreeCacheNode* pm = GetMask();
            if (pm)
            {
                const NodeData* mdata = pm->GetNodeData();
                args.Mat.Prepend(mdata->M2D());
                pm->UpdateTransform(mdata, args, flags);
            }
        }
        else
        {
            Matrix3F m3(Matrix3F::NoInit);
            t.GetMatrix3D(flags, &m3);
            TransformArgs args(t, m3);
            args.Mat = Scaleform_Render_Matrix2x4_float_Identity;
            updateMaskTransform(args, flags);
        }
    }

    return flags;
}

} }
}   // namespace ns_Scaleform_Render_TreeCacheNode_updateCulling

// @f4 0x142365720  Scaleform/render/Render_TreeCacheNode.cpp:877
namespace ns_Scaleform_Render_TreeCacheNode_updateFilterCache {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TreeCacheNode.cpp, TreeCacheNode::updateFilterCache
// src: PC_PDB_2019 0x142365720

namespace Scaleform { namespace Render {

template<class T> struct RectData { T x1, y1, x2, y2; };
template<> struct __declspec(align(16)) RectData<float> { float x1, y1, x2, y2; };

template<class T> class Rect : public RectData<T>
{
public:
    using RectData<T>::x1;
    using RectData<T>::y1;
    using RectData<T>::x2;
    using RectData<T>::y2;
    inline Rect() { SetRect(0, 0, 0, 0); }
    inline Rect(const Rect& rc) { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
    inline Rect& operator=(const Rect& rc) { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); return *this; }
    inline void SetRect(T l, T t, T r, T b) { x1 = l; y1 = t; x2 = r; y2 = b; }
};
typedef Rect<float> RectF;

template<class T> class Matrix3x4
{
public:
    T M[3][4];
};
typedef Matrix3x4<float> Matrix3F;

template<class T> class Matrix2x4
{
public:
    __declspec(align(16)) T M[2][4];
    inline Matrix2x4() { SetIdentity(); }
    inline void SetIdentity()
    {
        M[0][0] = 1; M[0][1] = 0; M[0][2] = 0; M[0][3] = 0;
        M[1][0] = 0; M[1][1] = 1; M[1][2] = 0; M[1][3] = 0;
    }
};
typedef Matrix2x4<float> Matrix2F;

template<class T> class Matrix4x4
{
public:
    T M[4][4];
};
typedef Matrix4x4<float> Matrix4F;

class Cxform
{
public:
    __declspec(align(16)) float M[2][4];
};

enum StateType { State_Filter = 3 };
enum TransformFlags
{
    TF_Matrix = 0x1,
    TF_Cxform = 0x2,
    TF_ForceRecache = 0x200
};

class State
{
public:
    char pad[16];
};

class StateBag
{
public:
    char pad[16];
    const State* GetState(StateType type) const;
    template<class S>
    const S* GetState() const { return static_cast<const S*>(GetState(S::GetType_Static())); }
};

class FilterState : public State
{
public:
    static StateType GetType_Static() { return State_Filter; }
};

struct TreeNode
{
    class NodeData
    {
    public:
        char           pad0[0xa];
        unsigned short Flags;
        char           pad1[0x40 - 0xc];
        StateBag       States;

        bool HasFilter() const { return (Flags & 0x400) != 0; }
        template<class S>
        const S* GetState() const { return States.GetState<S>(); }
    };
};

struct TransformArgs
{
public:
    RectF               CullRect;
private:
    Matrix3F            Mat3D;
    const void*         viewState;
    const void*         projState;
    mutable Matrix4F    ViewProj;
    mutable bool        bRecomputeViewProj;
public:
    Matrix2F            Mat;
    Cxform              Cx;

    const Matrix4F& GetViewProj() const;
};

class CacheEffect;
class FilterEffect;

class CacheEffect
{
public:
    virtual ~CacheEffect();
    virtual StateType GetType() const = 0;
    virtual void* GetSourceNode() const;
    virtual bool Update(const State*);
    CacheEffect* pNext;
};

class FilterEffect : public CacheEffect
{
public:
    bool UpdateMatrix(const Matrix2F& boundsMatrix, const Matrix2F& nodeMatrix, bool forceUncache = false);
    void Scaleform_Render_FilterEffect_UpdateCxform(const Cxform& cx);
    inline void UpdateCxform(const Cxform& cx) { Scaleform_Render_FilterEffect_UpdateCxform(cx); }
};

class CacheEffectChain
{
    CacheEffect* pEffect;
public:
    template<class EffectType, StateType Type>
    inline EffectType* GetEffectOfType() const
    {
        CacheEffect* effect = pEffect;
        while (effect && effect->GetType() != Type)
            effect = effect->pNext;
        return (EffectType*)effect;
    }
};

class TreeCacheNode
{
public:
    char             pad0[0x38];
    CacheEffectChain Effects;

    enum CacheableBoundResult
    {
        CacheableBoundResult_CompletelyClipped,
        CacheableBoundResult_PartiallyClipped,
        CacheableBoundResult_FullyVisible
    };

    CacheableBoundResult calcCacheableBounds(RectF* returnBounds, Matrix2F* areaMatrix,
                                             const Matrix3F& viewMatrix, const Matrix4F& viewProjMatrix,
                                             RectF* cullRect = 0);

    void updateFilterCache(const TreeNode::NodeData* data, const TransformArgs& t,
                           TransformFlags flags, RectF* cullRect, const Matrix3F& m3, bool is3d);
};

void TreeCacheNode::updateFilterCache(const TreeNode::NodeData* data, const TransformArgs& t,
                                      TransformFlags flags, RectF* cullRect, const Matrix3F& m3, bool is3d)
{
    if (data->HasFilter() && (flags & (TF_Matrix | TF_Cxform | TF_ForceRecache)))
    {
        Matrix2F m;
        RectF filterBounds;
        FilterEffect* filterEffect = Effects.GetEffectOfType<FilterEffect, State_Filter>();
        if (filterEffect)
        {
            CacheableBoundResult result = calcCacheableBounds(&filterBounds, &m, m3, t.GetViewProj(), cullRect);
            if (result != CacheableBoundResult_CompletelyClipped)
            {
                bool requiresUpdate = false;

                if (flags & TF_Cxform)
                {
                    Cxform cx;
                    memcpy(&cx, &t.Cx, sizeof(cx));
                    filterEffect->UpdateCxform(cx);
                }

                if (flags & TF_Matrix)
                {
                    requiresUpdate = filterEffect->UpdateMatrix(m, t.Mat, is3d || result == CacheableBoundResult_PartiallyClipped);
                }

                requiresUpdate |= (flags & TF_ForceRecache) != 0;

                if (requiresUpdate)
                    filterEffect->Update(data->GetState<FilterState>());
            }
        }
    }
}

}}
}   // namespace ns_Scaleform_Render_TreeCacheNode_updateFilterCache
