// src: Scaleform GFx 4.3.28, Src/GFx/GFx_DisplayObject.cpp, DisplayObjectBase::ConvertToTreeContainer
// src: PC_PDB_2019 0x1421e4ca0
extern "C" void* memset(void*, int, unsigned __int64);

typedef unsigned __int64 UPIntG;
inline void* operator new(UPIntG n, void* ptr) { return ptr; }
inline void operator delete(void*, void*) { }

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned short UInt16;

struct AllocInfo;

class MemoryHeap
{
public:
    virtual void R0(); virtual void R1(); virtual void R2(); virtual void R3();
    virtual void R4(); virtual void R5(); virtual void R6(); virtual void R7();
    virtual void R8(); virtual void R9();
    virtual void* Alloc(UPInt size, const AllocInfo* pinfo);
};

template<class C>
class Ptr
{
public:
    C* pObject;
    Ptr() : pObject(0) {}
    Ptr(C* p) { if (p) p->AddRef(); pObject = p; }
    Ptr(C& r) { pObject = &r; }
    Ptr(const Ptr<C>& src) { if (src.pObject) src.pObject->AddRef(); pObject = src.pObject; }
    ~Ptr() { if (pObject) pObject->Release(); }
    Ptr<C>& operator = (const Ptr<C>& src)
    {
        if (src.pObject) src.pObject->AddRef();
        if (pObject) pObject->Release();
        pObject = src.pObject;
        return *this;
    }
    template<class Y>
    Ptr<C>& operator = (const Ptr<Y>& src)
    {
        if (src.pObject) src.pObject->AddRef();
        if (pObject) pObject->Release();
        pObject = src.pObject;
        return *this;
    }
    C* GetPtr() const { return pObject; }
    C& operator * () const { return *pObject; }
    C* operator -> () const { return pObject; }
    operator C* () const { return pObject; }
};

namespace Render {

template<typename T>
class __declspec(align(16)) Rect
{
public:
    T x1, y1, x2, y2;
    Rect() {}
    Rect(T v) : x1(v), y1(v), x2(v), y2(v) {}
    Rect(T xx1, T yy1, T xx2, T yy2) : x1(xx1), y1(yy1), x2(xx2), y2(yy2) {}
    Rect(const Rect& r) : x1(r.x1), y1(r.y1), x2(r.x2), y2(r.y2) {}
    Rect& operator = (const Rect& r) { x1 = r.x1; y1 = r.y1; x2 = r.x2; y2 = r.y2; return *this; }
    bool IsEmpty() const { return (x1 >= x2) || (y1 >= y2); }
};
typedef Rect<float> RectF;

template<typename T>
class __declspec(align(16)) Matrix2x4
{
public:
    T M[2][4];
};
typedef Matrix2x4<float> Matrix2F;

template<typename T>
class __declspec(align(16)) Matrix3x4
{
public:
    T M[3][4];
    Matrix3x4() { Clear(); M[0][0] = 1; M[1][1] = 1; M[2][2] = 1; }
    void Clear() { memset(M, 0, sizeof(M)); }
};
typedef Matrix3x4<float> Matrix3F;

template<typename T>
class __declspec(align(16)) Matrix4x4
{
public:
    T M[4][4];
    Matrix4x4() { memset(M, 0, sizeof(M)); M[0][0] = 1; M[1][1] = 1; M[2][2] = 1; M[3][3] = 1; }
};
typedef Matrix4x4<float> Matrix4F;

struct __declspec(align(16)) Cxform
{
    float M[2][4];
};

enum BlendMode { Blend_None = 0 };

extern "C" const Matrix2F Scaleform_Render_Matrix2x4_float_Identity;
extern "C" const Matrix3F Scaleform_Render_Matrix3x4_float_Identity;
extern "C" const Cxform Scaleform_Render_Cxform_Identity;

namespace ContextImpl {

class EntryData
{
public:
    enum EntryType { ET_Base, ET_Root, ET_Container, ET_Shape, ET_Mesh, ET_Text };
    virtual ~EntryData();
    UInt16 Type;
    UInt16 Flags;
    char pad[4];
};

class Entry
{
public:
    Entry* pPrev;
    UPInt RefCount;
    EntryData* pNative;
    void* pRenderer;
    Entry* pParent;
    char pad[0x38 - 0x28];

    void AddRef() { RefCount++; }
    void Release() { if (--RefCount == 0) destroyHelper(); }
protected:
    void destroyHelper();
    EntryData* getWritableData(unsigned changeBits);
};

class Context
{
public:
    MemoryHeap* pHeap;
private:
    Entry* createEntryHelper(EntryData* pdata);
public:
    template<class T>
    T* CreateEntry()
    {
        EntryData* pdata = (EntryData*)pHeap->Alloc(sizeof(typename T::NodeData), 0);
        if (pdata)
            new (pdata) typename T::NodeData();
        return (T*)createEntryHelper(pdata);
    }
};

}

struct EntryRef;

struct SnapshotPage { void* l0; void* l1; void* l2; void* l3; void* l4; void* pData[1]; };
struct EntryPage { void* l0; void* l1; void* l2; void* l3; SnapshotPage* pSnapshotPage; void* a; void* b; ContextImpl::Entry Entries[1]; };

struct EntryRef
{
    EntryPage* pPage;
    unsigned Index;
    EntryRef(const ContextImpl::Entry* pentry)
    {
        pPage = (EntryPage*)(((UPInt)pentry) & ~(UPInt)(0x1000 - 1));
        Index = unsigned(pentry - &pPage->Entries[0]);
    }
    void* GetData() const { return pPage->pSnapshotPage->pData[Index]; }
};

enum StateType { State_None, State_BlendMode, State_Scale9 };

class State
{
public:
    void* pInterface;
    union { void* pData; UPInt DataValue; };
    void* GetData() const { return pData; }
};

struct Scale9GridRect { char pad[0x10]; RectF Scale9; };

class Scale9State : public State
{
public:
    RectF GetRect() const
    {
        Scale9GridRect* sgrect = (Scale9GridRect*)GetData();
        return sgrect->Scale9;
    }
};

class TreeNode;
class TreeContainer;

class TreeNodeArray
{
public:
    struct ArrayData
    {
        int RefCount;
        UPInt Size;
        TreeNode* pNodes[2];
    };
    union {
        TreeNode* pNodes[2];
        UPInt pData[2];
    };
    TreeNodeArray() { pNodes[0] = pNodes[1] = 0; }
    bool hasArrayData() const { return (pData[0] & 1) != 0; }
    ArrayData* getArrayData() const { return (ArrayData*)(pData[0] & ~(UPInt)1); }
    TreeNode* GetAt(UPInt index) const
    {
        TreeNode* const* nodes;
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

class TreeNode : public ContextImpl::Entry
{
public:
    class NodeData : public ContextImpl::EntryData
    {
    public:
        Matrix3F M34;
        char States[0x10];
        Cxform Cx;
        RectF AproxLocalBounds;
        RectF AproxParentBounds;
        NodeData(ContextImpl::EntryData::EntryType type);
        bool IsMaskNode() const { return (Flags & 0x20) != 0; }
        bool Is3D() const { return (Flags & 0x200) != 0; }
        const Cxform& GetCx() const { return Cx; }
    };

    const NodeData* GetReadOnlyData() const { return (const NodeData*)EntryRef(this).GetData(); }
    NodeData* GetWritableData(unsigned bits) { return (NodeData*)getWritableData(bits); }

    void SetMatrix(const Matrix2F& m);
    void SetMatrix3D(const Matrix3F& m);
    void SetViewMatrix3D(const Matrix3F& m);
    void SetProjectionMatrix3D(const Matrix4F& m);
    void SetScale9Grid(const RectF& r);
    void SetBlendMode(BlendMode mode);
    void SetMaskNode(TreeNode* node);
    void SetVisible(bool visible);
    const State* GetState(StateType type) const;

    TreeNode* GetParent() const { return (TreeNode*)pParent; }
    bool Is3D() const { return GetReadOnlyData()->Is3D(); }
    bool IsMaskNode() const { return GetReadOnlyData()->IsMaskNode(); }

    void SetCxform(const Cxform& cx)
    {
        NodeData* pdata = GetWritableData(2);
        pdata->Cx = cx;
    }
    const Cxform& GetCxform() const { return GetReadOnlyData()->Cx; }

    RectF GetScale9Grid() const
    {
        const Scale9State* state = (const Scale9State*)GetState(State_Scale9);
        return state ? state->GetRect() : RectF(0);
    }
    BlendMode GetBlendMode() const
    {
        const State* state = GetState(State_BlendMode);
        return state ? (BlendMode)state->DataValue : Blend_None;
    }
};

class TreeContainer : public TreeNode
{
public:
    class NodeData : public TreeNode::NodeData
    {
    public:
        NodeData() : TreeNode::NodeData(ET_Container) { }
        TreeNodeArray Children;
        virtual ~NodeData();
    };

    UPInt GetSize() const;
    bool Add(TreeNode* node);
    bool Insert(UPInt index, TreeNode* pnode);
    void Remove(UPInt index, UPInt count);
    TreeNode* GetAt(UPInt index) const
    {
        return ((const NodeData*)GetReadOnlyData())->Children.GetAt(index);
    }
};

}

namespace GFx {

using Render::TreeNode;
using Render::TreeContainer;
using Render::Matrix2F;
using Render::Matrix3F;
using Render::Matrix4F;
using Render::Cxform;
using Render::RectF;

class MovieImpl
{
public:
    char pad[0x2fe0];
    Render::ContextImpl::Context RenderContext;
    Render::ContextImpl::Context& GetRenderContext() { return RenderContext; }
};

struct ASMovieRootBase { void* vt; void* v8; MovieImpl* pMovieImpl; };

class DisplayObjectBase
{
public:
    virtual void v00();
    virtual void v01();
    virtual const Matrix2F& GetMatrix() const;
    virtual void v03();
    virtual const Matrix3F& GetMatrix3D() const;
    virtual void v05();
    virtual bool GetProjectionMatrix3D(Matrix4F* m, bool b = false) const;
    virtual void v07();
    virtual void v08();
    virtual bool GetViewMatrix3D(Matrix3F* m, bool b = false) const;
    virtual void v0a(); virtual void v0b(); virtual void v0c(); virtual void v0d();
    virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v1a(); virtual void v1b();
    virtual void v1c(); virtual void v1d(); virtual void v1e(); virtual void v1f();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v2a(); virtual void v2b();
    virtual void v2c(); virtual void v2d(); virtual void v2e(); virtual void v2f();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33();
    virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37();
    virtual void v38(); virtual void v39(); virtual void v3a();
    virtual bool GetVisible() const;

    char pad[0x20 - 8];
    ASMovieRootBase* pASRoot;
    char pad2[0x48 - 0x28];
    Ptr<TreeNode> pRenNode;

    TreeNode* GetRenderNode() const;
    MovieImpl* GetMovieImpl() const { return pASRoot->pMovieImpl; }
    Render::ContextImpl::Context& GetRenderContext() const { return GetMovieImpl()->GetRenderContext(); }
    bool Is3D() const { return pRenNode && pRenNode->Is3D(); }
    const Cxform& GetCxform() const
    {
        if (pRenNode)
            return pRenNode->GetCxform();
        return Render::Scaleform_Render_Cxform_Identity;
    }

    TreeContainer* ConvertToTreeContainer();
};

TreeContainer* DisplayObjectBase::ConvertToTreeContainer()
{
    if (!pRenNode) GetRenderNode();

    TreeContainer* cont = static_cast<TreeContainer*>(pRenNode->GetParent());

    Ptr<TreeContainer> newnode = *GetRenderContext().CreateEntry<TreeContainer>();

    if (cont)
    {
        TreeNode* renNode = pRenNode;
        if (!renNode->IsMaskNode())
        {
            UPInt i = 0;
            for (UPInt n = cont->GetSize(); i < n; ++i)
            {
                TreeNode* nd = cont->GetAt(i);
                if (nd == renNode)
                    break;
            }

            cont->Remove(i, 1);
            cont->Insert(i, newnode.GetPtr());
        }
        else
        {
            cont->SetMaskNode(0);
            cont->SetMaskNode(newnode.GetPtr());
        }
    }
    if (Is3D())
    {
        newnode->SetMatrix3D(GetMatrix3D());
        Matrix4F m4;
        if (GetProjectionMatrix3D(&m4))
        {
            newnode->SetProjectionMatrix3D(m4);
        }
        Matrix3F m3;
        if (GetViewMatrix3D(&m3))
        {
            newnode->SetViewMatrix3D(m3);
        }
        pRenNode->SetMatrix3D(Render::Scaleform_Render_Matrix3x4_float_Identity);
    }
    else
    {
        newnode->SetMatrix(GetMatrix());
        pRenNode->SetMatrix(Render::Scaleform_Render_Matrix2x4_float_Identity);
    }

    newnode->SetCxform(GetCxform());
    pRenNode->SetCxform(Render::Scaleform_Render_Cxform_Identity);

    newnode->SetVisible(GetVisible());
    pRenNode->SetVisible(true);

    newnode->SetBlendMode(pRenNode->GetBlendMode());
    pRenNode->SetBlendMode(Render::Blend_None);

    RectF s9g = pRenNode->GetScale9Grid();
    if (!s9g.IsEmpty())
    {
        newnode->SetScale9Grid(s9g);
        pRenNode->SetScale9Grid(RectF(0));
    }

    newnode->Add(pRenNode);

    pRenNode = newnode;

    return newnode;
}

}}
