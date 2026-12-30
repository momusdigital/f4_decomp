// Functions of Scaleform/gfx/GFx_DrawingContext in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1422661f0  Scaleform/gfx/GFx_DrawingContext.cpp:352
namespace ns_Scaleform_GFx_DrawingContext_ComputeBound {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_DrawingContext.cpp, DrawingContext::ComputeBound
// src: PC_PDB_2019 0x1422661f0

namespace Scaleform {

typedef size_t UPInt;

template<class C>
class Ptr
{
protected:
    C* pObject;
public:
    C* GetPtr() const { return pObject; }
    C* operator->() const { return pObject; }
};

namespace Render {

template<class T>
class RectData {
public:
    T x1, y1, x2, y2;
};
template<>
class RectData<float> {
public:
    __declspec(align(16)) float x1;
    float y1, x2, y2;
};
template<class T>
class Rect : public RectData<T> {
public:
    using RectData<T>::x1;
    using RectData<T>::y1;
    using RectData<T>::x2;
    using RectData<T>::y2;
    Rect() { x1 = 0; y1 = 0; x2 = 0; y2 = 0; }
    Rect(T l, T t, T r, T b) { x1 = l; y1 = t; x2 = r; y2 = b; }
    Rect(const Rect<T>& rc) { SetRect(rc); }
    void SetRect(const Rect<T>& r) { x1 = r.x1; y1 = r.y1; x2 = r.x2; y2 = r.y2; }
    const Rect<T>& operator=(const Rect<T>& r) { SetRect(r); return *this; }
    inline Rect<T>& Union(T l, T t, T r, T b);
    inline Rect<T>& Union(const Rect<T>& r) { return Union(r.x1, r.y1, r.x2, r.y2); }
    inline void UnionRect(Rect<T>* pdest, const Rect<T>& r) const
    {
        pdest->x1 = (x1>r.x1) ? r.x1 : x1;
        pdest->x2 = (x2>r.x2) ? x2   : r.x2;
        pdest->y1 = (y1>r.y1) ? r.y1 : y1;
        pdest->y2 = (y2>r.y2) ? y2   : r.y2;
    }
};
template<class T>
inline Rect<T>& Rect<T>::Union(T left, T top, T right, T bottom)
{
    Rect<T> ur;
    UnionRect(&ur, Rect<T>(left, top, right, bottom));
    SetRect(ur);
    return *this;
}
typedef Rect<float> RectF;

class ContextImpl {
public:
    class EntryData {
    public:
        virtual void v00();
    };
    class Entry {
    public:
        char pad0[0x38];
    };
    struct SnapshotPage { void* l0; void* l1; void* pEntryPage; void* pOlder; void* pNewer; EntryData* pData[1]; };
    struct EntryPage { void* l0; void* l1; unsigned UseCount; void* pSnapshot; SnapshotPage* pSnapshotPage; void* d; void* t; Entry Entries[1]; };
    struct EntryRef {
        EntryPage* pPage;
        unsigned Index;
        EntryRef(const Entry* pentry)
        {
            pPage = (EntryPage*)(((size_t)pentry) & ~(size_t)0xfff);
            Index = unsigned(pentry - &pPage->Entries[0]);
        }
        EntryData* GetData() const { return pPage->pSnapshotPage->pData[Index]; }
    };
};

class TreeNode : public ContextImpl::Entry {
public:
    const ContextImpl::EntryData* GetReadOnlyDataBase() const
    {
        return ContextImpl::EntryRef(this).GetData();
    }
};

class TreeNodeArray
{
public:
    struct ArrayData
    {
        int   RefCount;
        UPInt Size;
        TreeNode* pNodes[2];
    };
    union {
        TreeNode* pNodes[2];
        UPInt     pData[2];
    };
    static bool       hasArrayDataBit(UPInt data) { return (data & 1) != 0; }
    static ArrayData* toArrayData(UPInt data)     { return (ArrayData*)(data & ~(UPInt)1); }
    bool       hasArrayData() const { return hasArrayDataBit(pData[0]); }
    ArrayData* getArrayData() const { return toArrayData(pData[0]); }

    UPInt GetSize() const
    {
        if (!pNodes[0])
            return 0;
        if (hasArrayData())
            return getArrayData()->Size;
        return pNodes[1] ? 2 : 1;
    }
    TreeNode* GetAt(UPInt index) const
    {
        TreeNode*const* nodes;
        if (hasArrayData())
        {
            ArrayData* data = getArrayData();
            nodes = data->pNodes;
        }
        else
        {
            nodes = pNodes;
        }
        return nodes[index];
    }
};

class RCBase {
public:
    virtual ~RCBase() {}
    int RefCount;
};
class MeshProvider {
public:
    virtual ~MeshProvider() {}
    virtual void mv1();
    virtual void mv2();
    virtual void mv3();
    virtual void mv4();
    virtual RectF GetIdentityBounds() const;
};
class ShapeMeshProvider : public RCBase, public MeshProvider {
public:
};

class TreeShape : public TreeNode {
public:
    class NodeData : public ContextImpl::EntryData {
    public:
        char pad[0x90 - 8];
        ShapeMeshProvider* pMeshProvider;
    };
    const NodeData* GetReadOnlyData() const { return (const NodeData*)GetReadOnlyDataBase(); }
    ShapeMeshProvider* GetShape() const { return GetReadOnlyData()->pMeshProvider; }
};

class TreeContainer : public TreeNode {
public:
    class NodeData : public ContextImpl::EntryData {
    public:
        char pad[0x90 - 8];
        TreeNodeArray Children;
    };
    const NodeData* GetReadOnlyData() const { return (const NodeData*)GetReadOnlyDataBase(); }
    TreeNode* GetAt(UPInt index) const { return GetReadOnlyData()->Children.GetAt(index); }
    UPInt GetSize() const { return GetReadOnlyData()->Children.GetSize(); }
};

}

namespace GFx {

using Render::RectF;
using Render::TreeContainer;
using Render::TreeShape;
using Render::ShapeMeshProvider;

class DrawingContext {
public:
    char pad[0x20];
    Ptr<TreeContainer> pTreeContainer;
    void UpdateRenderNode();
    void ComputeBound(RectF* pRect) const;
};

void DrawingContext::ComputeBound(RectF* pRect) const
{
     const_cast<DrawingContext*>(this)->UpdateRenderNode();
     for (UPInt i = 0, n = pTreeContainer->GetSize(); i < n; ++i)
     {
         TreeShape* tsh = static_cast<TreeShape*>(pTreeContainer->GetAt(i));
         ShapeMeshProvider* meshProv = tsh->GetShape();
         RectF b = meshProv->GetIdentityBounds();
         if (i == 0)
             *pRect = b;
         else
             pRect->Union(b);
     }
}

}}
}   // namespace ns_Scaleform_GFx_DrawingContext_ComputeBound

// @f4 0x1422667c0  Scaleform/gfx/GFx_DrawingContext.cpp:369
namespace ns_Scaleform_GFx_DrawingContext_DefPointTestLocal {
namespace Scaleform
{
typedef unsigned __int64 UPInt;

// src: Scaleform SDK (Ptr<C>, reduced)
template <class C>
class Ptr
{
public:
    C* operator->() const { return pObject; }

protected:
    C* pObject;
};

namespace Render
{
// src: Scaleform SDK (Render::Point<T>)
template <class T>
class Point
{
public:
    T x, y;
};
typedef Point<float> PointF;

// src: Scaleform SDK (Render::Rect<T>)
template <class T>
class Rect
{
public:
    T x1, y1, x2, y2;

    bool Contains(const Point<T>& pt) const
    {
        return (pt.x <= x2) && (pt.x >= x1) && (pt.y <= y2) && (pt.y >= y1);
    }
};
typedef Rect<float> RectF;

// src: Scaleform SDK (Render::Matrix2x4<T>)
template <class T>
class Matrix2x4
{
public:
    T M[2][4];
};
typedef Matrix2x4<float> Matrix2F;

class ShapeDataInterface;

template <class M>
bool HitTestFill(const ShapeDataInterface& shape, const M& m, float x, float y);

// src: PC_PDB_2019 (Scaleform::Render::MeshProvider, the slots before GetIdentityBounds)
class MeshProvider
{
public:
    virtual ~MeshProvider();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual RectF GetIdentityBounds() const;    // slot 5
};

// src: PC_PDB_2019 (Scaleform::Render::ShapeMeshProvider, reduced)
class ShapeMeshProvider
{
public:
    char unk00[0x10];
    MeshProvider Provider;              // 10
    char unk18[0x58 - 0x18];
    ShapeDataInterface* pShapeData;     // 58
};

namespace ContextImpl
{
// src: Scaleform SDK (ContextImpl::EntryData, reduced)
class EntryData
{
};

// src: Scaleform SDK (ContextImpl::SnapshotPage, reduced: the entries' data pointers of the snapshot)
struct SnapshotPage
{
    char unk00[0x28];
    EntryData* pData[1];    // 28
};

// src: Scaleform SDK (ContextImpl::EntryPage, reduced: 4 KB aligned page of 0x38-byte entries)
struct EntryPage
{
    enum { PageSize = 0x1000 };

    char unk00[0x20];
    SnapshotPage* pSnapshotPage;    // 20
    char unk28[0x38 - 0x28];
};

// src: Scaleform SDK (ContextImpl::Entry, reduced)
class Entry
{
public:
    EntryPage* GetEntryPage() const
    {
        return (EntryPage*)((UPInt)this & ~(UPInt)(EntryPage::PageSize - 1));
    }
    unsigned GetEntryIndex() const
    {
        return (unsigned)(this - (const Entry*)(GetEntryPage() + 1));
    }
    const EntryData* GetDisplayDataBase() const
    {
        return GetEntryPage()->pSnapshotPage->pData[GetEntryIndex()];
    }

protected:
    char unk00[0x38];
};
}

// src: PC_PDB_2019 (Scaleform::Render::TreeNode)
class TreeNode : public ContextImpl::Entry
{
};

// src: PC_PDB_2019 (Scaleform::Render::TreeShape)
class TreeShape : public TreeNode
{
public:
    // src: Scaleform SDK (TreeShape::NodeData, reduced)
    struct NodeData : public ContextImpl::EntryData
    {
        char unk00[0x90];
        ShapeMeshProvider* pMeshProvider;   // 90
    };

    const NodeData* GetReadOnlyData() const { return (const NodeData*)GetDisplayDataBase(); }
};

// src: Scaleform SDK (the child list of a container: up to two nodes inline, else a tagged pointer to an array)
class NodeArray
{
public:
    struct ArrayData
    {
        UPInt RefCount;     // 00
        UPInt Size;         // 08
        TreeNode* Nodes[1]; // 10
    };

    UPInt GetSize() const
    {
        if (!Data[0])
            return 0;
        if (Data[0] & 1)
            return ((ArrayData*)(Data[0] & ~(UPInt)1))->Size;
        return Data[1] ? 2 : 1;
    }

    TreeNode* GetAt(UPInt i) const
    {
        TreeNode* const* nodes = (TreeNode* const*)Data;
        if (*(const unsigned char*)Data & 1)
            nodes = ((ArrayData*)(Data[0] & ~(UPInt)1))->Nodes;
        return nodes[i];
    }

    UPInt Data[2];
};

// src: PC_PDB_2019 (Scaleform::Render::TreeContainer)
class TreeContainer : public TreeNode
{
public:
    // src: Scaleform SDK (TreeContainer::NodeData, reduced)
    struct NodeData : public ContextImpl::EntryData
    {
        char unk00[0x90];
        NodeArray Children;     // 90
    };

    const NodeData* GetReadOnlyData() const { return (const NodeData*)GetDisplayDataBase(); }
};
}

// The identity matrix (Scaleform::Render::Matrix2x4<float>::Identity).
extern const Render::Matrix2F Scaleform_Render_Matrix2x4_float_Identity;

namespace GFx
{
class DisplayObjectBase;

// src: PC_PDB_2019 (Scaleform::GFx::DrawingContext)
class DrawingContext
{
public:
    void UpdateRenderNode();
    bool DefPointTestLocal(const Render::PointF& pt, bool testShape, const DisplayObjectBase* pinst) const;

    char unk00[0x20];
    Ptr<Render::TreeContainer> pTreeContainer;  // 20
};

// src: PC_PDB_2019 0x1422667c0
bool DrawingContext::DefPointTestLocal(const Render::PointF& pt, bool testShape, const DisplayObjectBase* pinst) const
{
    const_cast<DrawingContext*>(this)->UpdateRenderNode();
    for (UPInt i = 0, n = pTreeContainer->GetReadOnlyData()->Children.GetSize(); i < n; ++i)
    {
        const Render::TreeShape* shape = (const Render::TreeShape*)pTreeContainer->GetReadOnlyData()->Children.GetAt(i);
        Render::ShapeMeshProvider* provider = shape->GetReadOnlyData()->pMeshProvider;
        Render::RectF b = provider->Provider.GetIdentityBounds();
        if (b.Contains(pt))
        {
            if (testShape)
                return Render::HitTestFill(*provider->pShapeData, Scaleform_Render_Matrix2x4_float_Identity, pt.x, pt.y);
            return true;
        }
    }
    return false;
}
}
}
}   // namespace ns_Scaleform_GFx_DrawingContext_DefPointTestLocal

// @f4 0x142267300  Scaleform/render/render_pathdatapacker.h:837
extern "C" {
extern const uint8_t Scaleform_Render_PathDataDecoder_Sizes_ArrayDH[16];
}

struct PathData {
    const uint8_t* data;
    const uint8_t& ValueAt(size_t idx) const { return data[idx]; }
};

struct PathDataDecoder {
    const PathData* pData;

    uint32_t ReadRawEdge(uint32_t pos, uint8_t* data) const {
        *data++ = pData->ValueAt(pos++);
        uint32_t nb = Scaleform_Render_PathDataDecoder_Sizes_ArrayDH[data[-1] & 0xf];
        for (uint32_t i = 0; i < nb; ++i) {
            *data++ = pData->ValueAt(pos++);
        }
        return nb + 1;
    }

    // Decodes a variable-length encoded path edge into integer coordinates.
    // src: PC_PDB_2019 0x142267300
    uint32_t ReadEdge(uint32_t idx, int32_t* edge) const;
};

uint32_t PathDataDecoder::ReadEdge(uint32_t idx, int32_t* edge) const {
    uint8_t buf[16];
    uint32_t nb = ReadRawEdge(idx, buf);
    switch (buf[0] & 0xf) {
    case 0:
        edge[0] = 0;
        edge[1] = (buf[0] >> 4) | (static_cast<int8_t>(buf[1]) << 4);
        break;
    case 1:
        edge[0] = 0;
        edge[1] = (buf[0] >> 4) | (buf[1] << 4) | (static_cast<int8_t>(buf[2]) << 12) | (static_cast<int8_t>(buf[3]) << 20);
        break;
    case 2:
        edge[0] = 1;
        edge[1] = (buf[0] >> 4) | (static_cast<int8_t>(buf[1]) << 4);
        break;
    case 3:
        edge[0] = 1;
        edge[1] = (buf[0] >> 4) | (buf[1] << 4) | (static_cast<int8_t>(buf[2]) << 12) | (static_cast<int8_t>(buf[3]) << 20);
        break;
    case 4:
        edge[0] = 2;
        edge[1] = ((buf[0] >> 2) | (static_cast<int8_t>(buf[1] << 6))) >> 2;
        edge[2] = static_cast<int8_t>(buf[1]) >> 2;
        break;
    case 5:
        edge[0] = 2;
        edge[1] = (buf[0] >> 4) | (static_cast<int8_t>(buf[1] << 2) << 2);
        edge[2] = (buf[1] >> 6) | (static_cast<int8_t>(buf[2]) << 2);
        break;
    case 6:
        edge[0] = 2;
        edge[1] = (buf[0] >> 4) | (buf[1] << 4) | (static_cast<int8_t>(buf[2] << 6) << 6);
        edge[2] = (buf[2] >> 2) | (static_cast<int8_t>(buf[3]) << 6);
        break;
    case 7:
        edge[0] = 2;
        edge[1] = (buf[0] >> 4) | (buf[1] << 4) | (buf[2] << 12) | (buf[3] << 20) | (static_cast<int8_t>(buf[4] << 6) << 22);
        edge[2] = (buf[4] >> 2) | (buf[5] << 6) | (buf[6] << 14) | (static_cast<int8_t>(buf[7]) << 22);
        break;
    case 8:
        edge[0] = 3;
        edge[1] = ((buf[0] >> 1) | (static_cast<int8_t>(buf[1] << 7))) >> 3;
        edge[2] = static_cast<int8_t>(buf[1] << 2) >> 3;
        edge[3] = ((buf[1] >> 3) | (static_cast<int8_t>(buf[2] << 5))) >> 3;
        edge[4] = static_cast<int8_t>(buf[2]) >> 3;
        break;
    case 9:
        edge[0] = 3;
        edge[1] = ((buf[0] >> 3) | (static_cast<int8_t>(buf[1] << 5))) >> 1;
        edge[2] = ((buf[1] >> 2) | (static_cast<int8_t>(buf[2] << 6))) >> 1;
        edge[3] = ((buf[2] >> 1) | (static_cast<int8_t>(buf[3] << 7))) >> 1;
        edge[4] = static_cast<int8_t>(buf[3]) >> 1;
        break;
    case 10:
        edge[0] = 3;
        edge[1] = (buf[0] >> 4) | (static_cast<int8_t>(buf[1] << 3) << 1);
        edge[2] = (buf[1] >> 5) | (static_cast<int8_t>(buf[2] << 2) << 1);
        edge[3] = (buf[2] >> 6) | (static_cast<int8_t>(buf[3] << 1) << 1);
        edge[4] = (buf[3] >> 7) | (static_cast<int8_t>(buf[4]) << 1);
        break;
    case 11:
        edge[0] = 3;
        edge[1] = (buf[0] >> 4) | (static_cast<int8_t>(buf[1] << 1) << 3);
        edge[2] = (buf[1] >> 7) | (buf[2] << 1) | (static_cast<int8_t>(buf[3] << 6) << 3);
        edge[3] = (buf[3] >> 2) | (static_cast<int8_t>(buf[4] << 3) << 3);
        edge[4] = (buf[4] >> 5) | (static_cast<int8_t>(buf[5]) << 3);
        break;
    case 12:
        edge[0] = 3;
        edge[1] = (buf[0] >> 4) | (buf[1] << 4) | (static_cast<int8_t>(buf[2] << 7) << 5);
        edge[2] = (buf[2] >> 1) | (static_cast<int8_t>(buf[3] << 2) << 5);
        edge[3] = (buf[3] >> 6) | (buf[4] << 2) | (static_cast<int8_t>(buf[5] << 5) << 5);
        edge[4] = (buf[5] >> 3) | (static_cast<int8_t>(buf[6]) << 5);
        break;
    case 13:
        edge[0] = 3;
        edge[1] = (buf[0] >> 4) | (buf[1] << 4) | (static_cast<int8_t>(buf[2] << 5) << 7);
        edge[2] = (buf[2] >> 3) | (buf[3] << 5) | (static_cast<int8_t>(buf[4] << 6) << 7);
        edge[3] = (buf[4] >> 2) | (buf[5] << 6) | (static_cast<int8_t>(buf[6] << 7) << 7);
        edge[4] = (buf[6] >> 1) | (static_cast<int8_t>(buf[7]) << 7);
        break;
    case 14:
        edge[0] = 3;
        edge[1] = (buf[0] >> 4) | (buf[1] << 4) | (buf[2] << 12) | (buf[3] << 20) | (static_cast<int8_t>(buf[4] << 5) << 23);
        edge[2] = (buf[4] >> 3) | (buf[5] << 5) | (buf[6] << 13) | (buf[7] << 21) | (static_cast<int8_t>(buf[8] << 6) << 23);
        edge[3] = (buf[8] >> 2) | (buf[9] << 6) | (buf[10] << 14) | (buf[11] << 22) | (static_cast<int8_t>(buf[12] << 7) << 23);
        edge[4] = (buf[12] >> 1) | (buf[13] << 7) | (buf[14] << 15) | (static_cast<int8_t>(buf[15]) << 23);
        break;
    case 15:
        edge[0] = 4;
        break;
    }
    return nb;
}
