// src: Scaleform GFx 4.3.28, Src/GFx/GFx_DisplayObject.cpp, DisplayObject::SetScrollRect
// src: PC_PDB_2019 0x1421ea0b0
#include "f4_common.h"
#include "shared/AllocInfo.h"

inline void* operator new(size_t, void* p) { return p; }
inline void operator delete(void*, void*) {}

class IMemoryHeap {
public:
    virtual void* v00(); virtual void* Size(); virtual void* GetMemoryStats(); virtual void* ContainsBlockImpl();
    virtual void* AllocateAlignImpl(); virtual void* DeallocateAlignImpl(); virtual void* TryAllocateImpl(); virtual void* GetName();
    virtual void* Allocate(); virtual void* Deallocate(); virtual void* PointerInHeap(); virtual void* TotalSize();
    virtual void Free(void* memory);
    virtual void* ShouldTrySmallBlockPools();
    virtual void* AllocAutoHeap(void* owner, size_t size, void* info);
};
extern IMemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

class RefCountNTSImpl {
public:
    virtual ~RefCountNTSImpl();
    int RefCount;
    void Release() const;
};

template<class C> struct Ptr {
    C* pObject;
    Ptr() : pObject(0) {}
    ~Ptr() { if (pObject) pObject->Release(); }
    void Assign(C* p) { if (pObject) pObject->Release(); pObject = p; }
};

namespace Render {

template<class T> class Matrix2x4 {
public:
    __declspec(align(16)) T M[2][4];
    Matrix2x4(const Matrix2x4& m)
    {
        M[0][0] = m.M[0][0]; M[0][1] = m.M[0][1]; M[0][2] = m.M[0][2]; M[0][3] = m.M[0][3];
        M[1][0] = m.M[1][0]; M[1][1] = m.M[1][1]; M[1][2] = m.M[1][2]; M[1][3] = m.M[1][3];
    }
};
template<class T> class Matrix3x4 {
public:
    __declspec(align(16)) T M[3][4];
    Matrix3x4() { memset(M, 0, sizeof(M)); M[0][0] = 1; M[1][1] = 1; M[2][2] = 1; }
    const Matrix3x4& operator=(const Matrix3x4& m) { memcpy(M, &m.M[0][0], 12 * sizeof(T)); return *this; }
};
typedef Matrix2x4<float> Matrix2F;
typedef Matrix3x4<float> Matrix3F;

template<class T> struct Rect { T x1, y1, x2, y2; Rect() : x1(0), y1(0), x2(0), y2(0) {}
    Rect(T a, T b, T c, T d) : x1(a), y1(b), x2(c), y2(d) {}
    Rect(const Rect& r) : x1(r.x1), y1(r.y1), x2(r.x2), y2(r.y2) {}
    void SetRect(T a, T b, T c, T d) { x1 = a; y1 = b; x2 = c; y2 = d; }
    Rect& operator=(const Rect& r) { SetRect(r.x1, r.y1, r.x2, r.y2); return *this; } T Width() const { return x2 - x1; } T Height() const { return y2 - y1; } };
typedef Rect<double> RectD;

struct EntryData { void* vt; short Type; unsigned short Flags; int pad; Matrix3F M34; };
struct Entry { char pad[0x38]; };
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

class TreeNode : public Entry {
public:
    void SetMaskNode(TreeNode* mask);
    void SetMatrix(const Matrix2F& m);
    void SetMatrix3D(const Matrix3F& m);
    const EntryData* GetReadOnlyData() const
    {
        return EntryRef(this).GetData();
    }
    bool HasMask() const { return (GetReadOnlyData()->Flags & 0x10) != 0; }
    bool Is3D() const { return (GetReadOnlyData()->Flags & 0x200) != 0; }
    const Matrix2F& M2D() const { return *(const Matrix2F*)(const void*)&GetReadOnlyData()->M34; }
    const Matrix3F& M3D() const { return GetReadOnlyData()->M34; }
};
}

namespace GFx {

using Render::TreeNode;
class DrawingContext : public RefCountNTSImpl {
public:
    char pad[0x20 - 0x10];
    TreeNode* pTreeContainer;
    TreeNode* GetTreeNode() { return pTreeContainer; }
    void BeginSolidFill(unsigned color);
    void MoveTo(float x, float y);
    void LineTo(float x, float y);
    void EndFill();
    void UpdateRenderNode();
};

class MovieImpl {
public:
    DrawingContext* CreateDrawingContext();
};
struct ASMovieRootBase { void* vt; void* v8; MovieImpl* pMovieImpl; };

using Render::Matrix2F;
using Render::Matrix3F;
using Render::TreeNode;

class DisplayObjectBase {
public:
    virtual void v00();
    virtual void Size();
    virtual void GetMemoryStats();
    virtual void SetMatrix(const Matrix2F& m);
    virtual void AllocateAlignImpl();
    virtual void SetMatrix3D(const Matrix3F& m);
    virtual void TryAllocateImpl();
    virtual void GetName();
    virtual void Allocate();
    virtual void Deallocate();
    virtual void PointerInHeap();
    virtual void TotalSize();
    virtual void v0c();
    virtual void ShouldTrySmallBlockPools();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void v2d();
    virtual void v2e();
    virtual void v2f();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v3a();
    virtual void v3b();
    virtual void v3c();
    virtual void v3d();
    virtual void v3e();
    virtual void v3f();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v4a();
    virtual void v4b();
    virtual void v4c();
    virtual void v4d();
    virtual bool IsUsedAsMask() const;
    char pad[0x20 - 8];
    ASMovieRootBase* pASRoot;
    char pad2[0x6a - 0x28];
    unsigned short Flags;
    char pad3[0x70 - 0x6c];
    TreeNode* GetRenderNode() const;
    MovieImpl* GetMovieImpl() const { return pASRoot->pMovieImpl; }
    bool HasIndirectTransform() const { return (Flags & 0x8000) != 0; }
};

class DisplayObject : public DisplayObjectBase {
public:
    struct ScrollRectInfo {
        Render::RectD       Rectangle;
        Ptr<DrawingContext> Mask;
        Matrix3F            OrigTransformMatrix;
        bool                IsOrig3D;
    };
    void*          pNameHandle;
    DisplayObject* pMaskCharacter;
    ScrollRectInfo* pScrollRect;
    unsigned short Flags2;

    DisplayObject* GetMask() const { return (pMaskCharacter && !IsUsedAsMask()) ? pMaskCharacter : 0; }
    void SetMask(DisplayObject* ch);
    void SetScrollRect(const Render::RectD* r);
};

void DisplayObject::SetScrollRect(const Render::RectD* r)
{
    if (GetMask())
        SetMask(0);
    if (HasIndirectTransform())
        return;
    TreeNode* renNode = GetRenderNode();
    if (pScrollRect)
    {
        renNode->SetMaskNode(0);
        if (!pScrollRect->IsOrig3D)
        {
            Matrix2F m = *(Matrix2F*)(void*)&pScrollRect->OrigTransformMatrix;
            renNode->SetMatrix(m);
        }
        else
        {
            renNode->SetMatrix3D(pScrollRect->OrigTransformMatrix);
        }
    }
    if (!r)
    {
        ScrollRectInfo* p = pScrollRect;
        if (p)
        {
            p->Mask.~Ptr<DrawingContext>();
            Scaleform_Memory_pGlobalHeap->Free(p);
        }
        pScrollRect = 0;
    }
    else
    {
        if (renNode->HasMask())
        {
            renNode->SetMaskNode(0);
        }
        if (!pScrollRect)
        {
            AllocInfo info;
            info.StatId = 0x142;
            void* mem = Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, sizeof(ScrollRectInfo), &info);
            pScrollRect = mem ? new (mem) ScrollRectInfo : 0;
        }
        pScrollRect->Rectangle = *r;
        pScrollRect->OrigTransformMatrix = renNode->M3D();
        pScrollRect->IsOrig3D            = renNode->Is3D();

        pScrollRect->Mask.Assign(GetMovieImpl()->CreateDrawingContext());
        pScrollRect->Mask.pObject->BeginSolidFill(0xFFFFFFFF);
        float w = (float)r->Width(), h = (float)r->Height();
        pScrollRect->Mask.pObject->MoveTo(0, 0);
        pScrollRect->Mask.pObject->LineTo(w, 0);
        pScrollRect->Mask.pObject->LineTo(w, h);
        pScrollRect->Mask.pObject->LineTo(0, h);
        pScrollRect->Mask.pObject->EndFill();
        pScrollRect->Mask.pObject->UpdateRenderNode();

        if (!pScrollRect->IsOrig3D)
            SetMatrix(renNode->M2D());
        else
            SetMatrix3D(renNode->M3D());

        renNode->SetMaskNode(pScrollRect->Mask.pObject->GetTreeNode());
    }
}

}}
