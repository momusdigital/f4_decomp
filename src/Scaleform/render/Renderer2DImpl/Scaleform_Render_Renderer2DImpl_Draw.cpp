// src: Scaleform GFx 4.3.28, Src/Render/Renderer2DImpl.cpp, Renderer2DImpl::Draw
// src: PC_PDB_2019 0x1423247d0
#include "f4_common.h"

struct HeapAllocInfo { int flags; };
class IMemoryHeap {
public:
    virtual void* Allocate(size_t size, uint32_t alignment);
    virtual void* Reallocate(void* memory, size_t size, uint32_t alignment);
    virtual size_t GetSize();
    virtual size_t GetFreeSize();
    virtual size_t GetLargestFreeBlock();
    virtual size_t GetTotalFreeSize();
    virtual void SetFull();
    virtual void ClearFull();
    virtual const char* GetName();
    virtual void SetName(const char* name);
    virtual void* GetHandle();
    virtual void* GetParent();
    virtual void Free(void* memory);
    virtual void* ShouldTrySmallBlockPools();
    virtual void* AllocAutoHeap(void* owner, size_t size, HeapAllocInfo* info);
};
extern IMemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform { namespace Render {

typedef size_t UPInt;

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
    inline Rect(T l, T t, T r, T b) { SetRect(l, t, r, b); }
    inline Rect(const Rect& rc) { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
    inline Rect& operator=(const Rect& rc) { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); return *this; }
    inline void SetRect(T l, T t, T r, T b) { x1 = l; y1 = t; x2 = r; y2 = b; }
    inline bool operator==(const Rect& r) const { return x1 == r.x1 && x2 == r.x2 && y1 == r.y1 && y2 == r.y2; }
    inline bool operator!=(const Rect& r) const { return !(*this == r); }
};
typedef Rect<float> RectF;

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
    inline bool IsValid() const { return (BufferWidth != 0) && (BufferHeight != 0); }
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
};

struct Entry
{
    char           pad[0x18];
    class TreeCacheNode* pRenderer;
    char           pad1[56 - 0x20];
    inline TreeCacheNode* GetRenderData() const { return pRenderer; }
    inline void SetRenderData(TreeCacheNode* p) { pRenderer = p; }
};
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

enum { NF_Visible = 0x1, EdgeAA_Inherit = 0, EdgeAA_On = 4, Change_Matrix = 1, Change_CxForm = 2, Update_Pattern = 0x1000000 };

struct NodeData
{
    char     pad0[0xa];
    unsigned short Flags;
    char     pad1[0xa0 - 0xc];
    Viewport VP;
    inline bool HasViewport() const { return VP.IsValid(); }
    inline bool IsVisible() const { return (Flags & NF_Visible) != 0; }
    inline unsigned GetEdgeAAMode() const { return Flags & 0xc; }
};

class Renderer2DImpl;
class HAL;
class TreeRoot;

struct TreeNode : public Entry
{
    inline const NodeData* GetDisplayData() const { return (const NodeData*)EntryRef(this).GetDisplayData(); }
};

class TreeRoot : public TreeNode {};

class TreeCacheNode
{
public:
    virtual ~TreeCacheNode();
    virtual void Slot1();
    virtual void UpdateChildSubtree(const NodeData* pdata, unsigned flags);
    TreeCacheNode* pPrev;
    TreeCacheNode* pNext;
    static inline unsigned CalcEdgeAAMode(const NodeData* node, unsigned parentMode = EdgeAA_On)
    {
        unsigned nodeMode = node->GetEdgeAAMode();
        return (nodeMode == EdgeAA_Inherit) ? parentMode : nodeMode;
    }
};

class TreeCacheRoot : public TreeCacheNode
{
public:
    TreeCacheRoot(Renderer2DImpl* p, HAL* phal, unsigned flags, TreeRoot* pnode);
    void AddToUpdate(TreeCacheNode* node, unsigned flags);
    void ChainUpdatesByDepth();
    void UpdateTreeData();
    void Draw();
    char     pad[0xa0 - 0x20];
    RectF    ViewCullRect;
    bool     ViewValid;
};

struct HALMatrices
{
    char pad[0x1c0];
    Rect<int> ViewRectOriginal;
    char pad1[0x280 - 0x1d0];
    bool UVPOChanged;
};
class HAL
{
public:
    char pad[0x28];
    HALMatrices* Matrices;
    inline void SetFullViewRect(const Rect<int>& r) { Matrices->ViewRectOriginal = r; Matrices->UVPOChanged = 1; }
};

}}

inline void* operator new(size_t, void* p, int) { return p; }
inline void operator delete(void*, void*, int) {}

namespace Scaleform { namespace Render {

class Renderer2DImpl
{
public:
    void Draw(TreeRoot* pnode);
private:
    char           pad0[0x50];
    HAL*           pHal;
    char           pad1[0xe28 - 0x58];
    Viewport       VP;
    char           pad2[0xe58 - 0xe28 - sizeof(Viewport)];
    TreeCacheNode* RootsPrev;
    TreeCacheNode* RootsNext;
    inline HAL* GetHAL() const { return pHal; }
};

// src: PC_PDB_2019 0x1423247d0
void Renderer2DImpl::Draw(TreeRoot* pnode)
{
    TreeCacheRoot*  prootCache = (TreeCacheRoot*)pnode->GetRenderData();
    const NodeData* rootData   = pnode->GetDisplayData();
    bool hasViewport           = rootData->HasViewport();
    const Viewport& vp         = hasViewport ? rootData->VP : VP;

    if (hasViewport)
    {
        switch (vp.Flags & Viewport::View_Orientation_Mask)
        {
            default:
            {
                Rect<int> viewRect(vp.Left, vp.Top, vp.Left + vp.Width, vp.Top + vp.Height);
                GetHAL()->SetFullViewRect(viewRect);
                break;
            }
            case Viewport::View_Orientation_L90:
            case Viewport::View_Orientation_R90:
            {
                Rect<int> viewRect(vp.Left, vp.Top, vp.Left + vp.Height, vp.Top + vp.Width);
                GetHAL()->SetFullViewRect(viewRect);
                break;
            }
        }
    }

    RectF viewCullRect;
    bool  viewValid;
    viewValid = vp.GetCullRectF(&viewCullRect);
    if (!vp.IsValid())
        return;

    if (!prootCache)
    {
        unsigned cnodeFlags = rootData->IsVisible() ? NF_Visible : 0;
        cnodeFlags |= TreeCacheNode::CalcEdgeAAMode(rootData);

        HeapAllocInfo info;
        info.flags = 0x47;
        void* mem = Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, 0x1f0, &info);
        prootCache = mem ? new(mem, 0) TreeCacheRoot(this, pHal, cnodeFlags, pnode) : 0;
        if (!prootCache)
            return;
        pnode->SetRenderData(prootCache);
        prootCache->pPrev = RootsPrev;
        prootCache->pNext = (TreeCacheNode*)((char*)&RootsPrev - 8);
        RootsPrev->pNext = prootCache;
        RootsPrev = prootCache;

        prootCache->ViewValid = viewValid;
        prootCache->ViewCullRect = viewCullRect;

        prootCache->UpdateChildSubtree(pnode->GetDisplayData(), 1);
        prootCache->AddToUpdate(prootCache, Change_Matrix | Change_CxForm | Update_Pattern);
        prootCache->ChainUpdatesByDepth();
        prootCache->UpdateTreeData();
    }
    else
    {
        if ((viewValid != prootCache->ViewValid) || (viewCullRect != prootCache->ViewCullRect))
        {
            prootCache->ViewValid = viewValid;
            prootCache->ViewCullRect = viewCullRect;
            prootCache->AddToUpdate(prootCache, Change_Matrix);
            prootCache->UpdateTreeData();
        }
    }

    if (viewValid)
        prootCache->Draw();
}

}}
