// Functions of Scaleform/render/Render_TreeCacheText in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <windows.h>
#include "shared/Matrix3x4.h"
#include "stddef.h"
#include "enums/Scaleform_Render.h"

// @f4 0x142457370  Scaleform/render/Render_TreeCacheText.cpp:34
namespace ns_Scaleform_Render_TreeCacheText_ctor {
struct TreeCacheText {
    void* vtable;
    uint8_t unk08[0x20];
    void* owner;
    uint8_t unk30[0x88];
    uint64_t unk_b8;
    uint8_t unk_c0[0x10];
};

struct Owner {
    uint8_t unk00[0xdd8];
    void* field_dd8;
};

struct SortKey {
    void* unk00;
    void* unk08;
};

extern uint8_t Scaleform_Render_TreeCacheText_vftable;

void* Scaleform_Render_SortKey_ctor_SortKeyTextType(SortKey* temp, int zero, uint8_t flag);
void Scaleform_Render_TreeCacheMeshBase_ctor(TreeCacheText* object, void* arg, void* temp, void* r9, uint32_t size);
void Scaleform_Render_TextMeshProvider_ctor(void* dest, void* src);

TreeCacheText* Scaleform_Render_TreeCacheText_ctor(TreeCacheText* object, void* node, void* prenderer2D, uint32_t flags)
{
    SortKey temp;
    uint8_t flag = (uint8_t)((flags >> 9) & 1);
    void* result = Scaleform_Render_SortKey_ctor_SortKeyTextType(&temp, Scaleform::Render::SortKeyText, flag);

    Scaleform_Render_TreeCacheMeshBase_ctor(object, node, result, prenderer2D, flags);

    void* tempObj = temp.unk00;
    void* tempArg = temp.unk08;
    void** vtable = *(void***)tempObj;
    ((void (*)(void*, void*))vtable[2])(tempObj, tempArg);

    Owner* owner = (Owner*)object->owner;
    object->vtable = &Scaleform_Render_TreeCacheText_vftable;
    object->unk_b8 = 0;
    void* src = owner->field_dd8;
    Scaleform_Render_TextMeshProvider_ctor(&object->unk_c0, src);

    return object;
}
}   // namespace ns_Scaleform_Render_TreeCacheText_ctor

// @f4 0x142457420  Scaleform/render/Render_TreeCacheText.cpp:38
namespace ns_Scaleform_Render_TreeCacheText_dtor {
struct TextMeshProvider
{
	char data[0x8];
};

struct TreeCacheText
{
	void** pVtable;
	char pad08[0xb8];
	TextMeshProvider kc0;
};
extern void* Scaleform_Render_TreeCacheText_vftable[];
void Scaleform_Render_TextMeshProvider_dtor(void* apThis);
void Scaleform_Render_TreeCacheMeshBase_dtor(TreeCacheText* apThis);

void Scaleform_Render_TreeCacheText_dtor(TreeCacheText* apThis)
{
	apThis->pVtable = Scaleform_Render_TreeCacheText_vftable;
	Scaleform_Render_TextMeshProvider_dtor(&apThis->kc0);
	Scaleform_Render_TreeCacheMeshBase_dtor(apThis);
}
}   // namespace ns_Scaleform_Render_TreeCacheText_dtor

// @f4 0x142457470
namespace ns_Scaleform_Render_TreeCacheText_scalar_deleting_dtor {
extern "C" void* Scaleform_Render_TreeCacheText_vftable;
extern "C" void Scaleform_Render_TextMeshProvider_dtor(void* self);
extern "C" void Scaleform_Render_TreeCacheMeshBase_dtor(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct TreeCacheText {
    void* vtable;
    uint8_t unk08[0xb8];
    void* fieldC0;
};

extern "C" TreeCacheText* Scaleform_Render_TreeCacheText_scalar_deleting_dtor(TreeCacheText* self, uint32_t flags)
{
    self->vtable = &Scaleform_Render_TreeCacheText_vftable;
    Scaleform_Render_TextMeshProvider_dtor(&self->fieldC0);
    Scaleform_Render_TreeCacheMeshBase_dtor(self);
    if (flags & 1) {
        void* obj = Scaleform_Memory_pGlobalHeap;
        void** vtbl = *reinterpret_cast<void***>(obj);
        reinterpret_cast<void(*)(void*, void*)>(vtbl[0xc])(obj, self);
    }
    return self;
}
}   // namespace ns_Scaleform_Render_TreeCacheText_scalar_deleting_dtor

// @f4 0x142457820  Scaleform/render/Render_TreeCacheText.h:67
// Returns a null value for this interface slot.
int Scaleform_Render_TreeCacheText_GetMesh()
{
    return 0;
}

// @f4 0x142457830  Scaleform/render/Render_TreeCacheText.cpp:271
// Reasoned: the part at 0xc0 while bit 5 of the flags at 0xe0 is set, else NULL.
struct Scaleform_Render_TreeCacheText_GetMeshProvider_Object
{
    void* Scaleform_Render_TreeCacheText_GetMeshProvider();
    bool IsBit5() const { return ((flags >> 5) & 1) ? true : false; }

    uint8_t  unk00[0xc0];
    uint8_t  part[0x20]; // 0xc0
    uint32_t flags;      // 0xe0
};

void* Scaleform_Render_TreeCacheText_GetMeshProvider_Object::Scaleform_Render_TreeCacheText_GetMeshProvider()
{
    if (IsBit5())
        return part;
    return NULL;
}

// @f4 0x142457850  Scaleform/render/Render_TreeCacheText.h:46
namespace ns_Scaleform_Render_TreeCacheText_GetNode {
struct TreeCacheText {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
    void* GetNode();
};

void* TreeCacheText::GetNode() {
    return unk20;
}
}   // namespace ns_Scaleform_Render_TreeCacheText_GetNode

// @f4 0x142457860  Scaleform/render/Render_TreeCacheText.h:47
// src: REASONED finds the entry in its owning page and returns its untagged handle.
uintptr_t ReadPageEntryHandleAt20(const uintptr_t* fields) {
    const uintptr_t entry = fields[4];
    const uintptr_t page = entry & ~uintptr_t(0xfff);
    const uintptr_t* table = *reinterpret_cast<const uintptr_t* const*>(page + 0x28);
    const unsigned index = static_cast<unsigned>((static_cast<intptr_t>(entry - page) - 0x38) / 56);
    return table[static_cast<size_t>(index) + 5] & ~uintptr_t(1);
}

// @f4 0x1424578a0  Scaleform/render/Render_TextLayout.h:286
struct TextLayout {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
    void* GetParam();
};

void* TextLayout::GetParam() {
    return &unk10;
}

// @f4 0x1424578b0  Scaleform/render/Render_TreeCacheText.cpp:220
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03(__int64);
};
typedef void (*Callback)(__int64, int, int, __int64);

void Scaleform_Render_TextMeshProvider_Clear(__int64);

void Scaleform_Render_TreeCacheText_HandleChanges(__int64 obj, int value)
{
    __int64 ptr;
    __int64 value2;
    __int64 ptr2;
    __int64 ptr3;
    __int64 value3;
    unsigned int value4;
    unsigned int value5;
    unsigned int value6;
    if ((value & (unsigned int)1024) != 0) {
        ptr = *(__int64*)(obj + 0x98);
        if (ptr != 0) {
            ((VObject*)ptr)->Unk_03(obj + 112);
        }
        Scaleform_Render_TextMeshProvider_Clear(obj + 192);
    }
    if (((unsigned char)(unsigned int)value & 32) != 0) {
        value2 = *(__int64*)(obj + 0x20);
        ptr2 = *(__int64*)(obj + 0x30);
        ptr3 = value2 & -4096;
        value3 = (value2 - ptr3 - 56) / 56;
        if (ptr2 != 0) {
            value4 = (unsigned int)*(unsigned short*)(ptr2 + 0x4a) & 12;
            if (value4 != 12) goto done;
            value5 = value4;
            goto done2;
        }
        value4 = 4;
        done:
        value6 = (unsigned int)*(unsigned short*)((char*)(*(__int64*)((char*)*(__int64*)(ptr3 + 0x28) + (__int64)(unsigned int)value3 * 8 + 40) & -2) + 0xa) & 12;
        value5 = value6 == 0 ? value4 : value6;
        done2:
        ((Callback)*(__int64*)((char*)*(__int64*)obj + 0x38))(obj, (int)value5, (int)value4, ptr3);
    }
}

// @f4 0x1424579b0  Scaleform/render/Render_TreeCacheText.h:68
// Does nothing (an empty override or callback).
void Scaleform_Render_TreeCacheText_RemoveMesh()
{
}

// @f4 0x1424579c0  Scaleform/render/Render_TreeCacheText.cpp:44
namespace ns_Scaleform_Render_TreeCacheText_UpdateCache {
struct TreeCacheText;
struct TreeCacheContainer;

struct TreeCacheText
{
	char pad00[0x18];
	unsigned __int64 u18;
	char pad20[0x28];
	unsigned short u48;
    void UpdateCache(TreeCacheContainer* apArg1, unsigned short auiArg2);
};

struct TreeCacheContainer
{
	char pad00[0x18];
	unsigned __int64 pRoot;
};

void TreeCacheText::UpdateCache(TreeCacheContainer* pparent, unsigned short depth)
{
	u48 = (unsigned short)depth;
	unsigned __int64 u182 = pparent->pRoot;
	u18 = u182;
}
}   // namespace ns_Scaleform_Render_TreeCacheText_UpdateCache

// @f4 0x1424579d0  Scaleform/render/Render_TreeCacheText.cpp:52
namespace ns_Scaleform_Render_TreeCacheText_UpdateChildSubtree {
namespace Scaleform {
namespace Render {

namespace ContextImpl {
class EntryData {
public:
    uint64_t vptr;
    uint16_t Type;
    uint16_t Flags;
    uint32_t pad0C;

    bool Is3D() const { return (Flags & 0x200) != 0; }
};
} // namespace ContextImpl

class TreeNode {
public:
    class NodeData : public ContextImpl::EntryData {
    public:
        uint8_t pad10[128];
    };
};

class TreeCacheNode {
public:
    uint8_t pad08[0x28];
    TreeCacheNode* pParent;
    uint8_t pad38[0x12];
    uint16_t Flags;

    virtual void UpdateChildSubtree(TreeNode::NodeData const* data, unsigned short depth);
    void updateMaskCache(TreeNode::NodeData const* data, unsigned short depth, bool updateSubtree);
};

class TreeCacheMeshBase : public TreeCacheNode {
public:
    uint8_t pad4C[0x6C];
};

class TreeCacheText : public TreeCacheMeshBase {
public:
    virtual void UpdateChildSubtree(TreeNode::NodeData const* data, unsigned short depth);
};

// src: PC_PDB_2019 0x1424579d0
void TreeCacheText::UpdateChildSubtree(TreeNode::NodeData const* data, unsigned short depth) {
    uint16_t oldFlags = Flags;
    unsigned int newFlags = (oldFlags & ~0x40u) | ((pParent->Flags | ((oldFlags & 0x20u) << 1)) & 0xC0u);
    if (data && data->Is3D()) {
        newFlags |= 0x200u;
    }
    if (newFlags != oldFlags) {
        Flags = static_cast<uint16_t>(newFlags);
    }
    if (data) {
        updateMaskCache(data, depth, true);
    }
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_TreeCacheText_UpdateChildSubtree

// @f4 0x142458340  Scaleform/render/Render_TreeCacheText.cpp:235
namespace ns_Scaleform_Render_TreeCacheText_forceUpdateImages {
class TreeCacheText;

class TreeCacheText
{

public:
	virtual void V0();
	virtual void V1(unsigned int);
};

void Scaleform_Render_TreeCacheText_forceUpdateImages(TreeCacheText* apThis)
{
	apThis->V1(0x400);
}
}   // namespace ns_Scaleform_Render_TreeCacheText_forceUpdateImages

// @f4 0x142458350  Scaleform/render/Render_TreeCacheText.cpp:277
namespace ns_Scaleform_Render_TreeCacheText_getMatrix4F {
namespace Scaleform {
namespace Render {
template <class T> class Matrix3x4 {
    T values[3][4];
};

template <class T> class Matrix4x4 {
public:
    void MultiplyMatrix(const Matrix4x4<T>& left, const Matrix3x4<T>& right);
};
}
}

extern "C" const Scaleform::Render::Matrix3x4<float> Scaleform_Render_Matrix3x4_float_Identity;

struct MatrixLayout {
    unsigned char matrixOffset;
    unsigned char colorTransformOffset;
    unsigned char textureMatrixOffset;
    unsigned char userDataOffset;
    unsigned char size;
};

extern "C" const MatrixLayout Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable_0_Offsets_4[];

namespace Scaleform {
namespace Render {
struct MatrixData {
    unsigned char header[14];
    union {
        unsigned short packedFormat;
        struct {
            unsigned char poolFlags;
            unsigned char format;
        } fields;
    };

    enum {
        OptionalDataMask = 0xF,
        Matrix3DFlag = 0x10,
        OffsetUnit = 16
    };

    const Matrix3x4<float>& GetMatrix() const
    {
        if ((static_cast<unsigned char>(packedFormat >> 8) & Matrix3DFlag) == 0)
            return Scaleform_Render_Matrix3x4_float_Identity;
        const unsigned char* elements = reinterpret_cast<const unsigned char*>(this + 1);
        return *reinterpret_cast<const Matrix3x4<float>*>(
            elements + Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable_0_Offsets_4[fields.format & OptionalDataMask].matrixOffset * OffsetUnit);
    }
};

struct MatrixHandle {
    const MatrixData* data;
};

class TreeCacheText {
    unsigned char cacheNodeState[0xB0];
    const MatrixHandle* matrix;

protected:
    void getMatrix4F(Matrix4x4<float>* result, const Matrix4x4<float>& view) const;
};

// src: reasoned; combines the view with the cached matrix or the identity transform.
void TreeCacheText::getMatrix4F(Matrix4x4<float>* m4, const Matrix4x4<float>& viewProj) const
{
    m4->MultiplyMatrix(viewProj, matrix->data->GetMatrix());
}
}
}
}   // namespace ns_Scaleform_Render_TreeCacheText_getMatrix4F

// @f4 0x1424584c0  Scaleform/render/Render_TreeCacheText.cpp:240
namespace ns_Scaleform_Render_TreeCacheText_propagateEdgeAA {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TreeCacheText.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1424584c0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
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
class AllocatorBaseDH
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
}}}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
typedef Rect<float>  RectF;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
};
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    };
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
class TreeNode : public Context::Entry
{
public:
    class NodeData : public Context::EntryData
    {
    public:
        unsigned GetFlags() const   { return Flags; }
        EdgeAAMode GetEdgeAAMode() const          { return (EdgeAAMode)(GetFlags() & NF_EdgeAA_Mask); }
    };
      inline const NodeData* GetDisplayData() const { return (const NodeData*)Entry::GetDisplayDataBase(); }
};
}}
namespace Scaleform { namespace Render {
namespace MatrixPoolImpl {
    class HMatrix;
}
    using MatrixPoolImpl::HMatrix;
}}
namespace Scaleform { namespace Render { namespace MatrixPoolImpl {
class HMatrixConstants
{
};
class HMatrix : public HMatrixConstants
{
};
}}}
namespace Scaleform { namespace Render {
class Renderer2DImpl;
class MeshProvider
{
};
}}
namespace Scaleform { namespace Render {
class TextMeshProvider : public ListNode<TextMeshProvider>, public MeshProvider
{
public:
    void Clear();
private:
    RectF                ClipBox;
};
}}
namespace Scaleform { namespace Render {
class TreeCacheRoot;
typedef void* SortKeyData;
struct SortKeyInterface
{
};
class SortKey
{
protected:
    SortKeyInterface* pImpl;
    SortKeyData       Data;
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
};
}}
namespace Scaleform { namespace Render {
class CacheEffectChain
{
};
}}
namespace Scaleform { namespace Render {
// Keep the list links immediately after the vptr, as in TreeCacheContainer.
struct CacheNodeVptr { virtual ~CacheNodeVptr(); };
class TreeCacheNode : public CacheNodeVptr, public ListNode<TreeCacheNode>,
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
    UInt16                  Depth;
private:
    UInt16                  Flags;
public:
    TreeCacheNode*          pNextUpdate;
    RectF                   SortParentBounds;
public:
    virtual ~TreeCacheNode();
    unsigned    GetFlags() const { return Flags; }
    inline void  ApplyFlags(unsigned clearMask, unsigned setMask)
    {
        Flags = (UInt16) ((Flags & ~clearMask) | setMask);
    }
    static EdgeAAMode CalcEdgeAAMode(const TreeNode::NodeData* node, EdgeAAMode parentMode = EdgeAA_On)
    {
        if (parentMode == EdgeAA_Disable)
            return EdgeAA_Disable;
        EdgeAAMode nodeMode = node->GetEdgeAAMode();
        return (nodeMode == EdgeAA_Inherit) ? parentMode : nodeMode;
    }
    typedef TreeNode::NodeData NodeData;
    inline TreeNode*       GetNode() const     { return pNode; }
    inline const NodeData* GetNodeData() const { return GetNode()->GetDisplayData(); }
};
static_assert(offsetof(TreeCacheNode, pNode) == 0x20, "node offset");
static_assert(sizeof(TreeCacheNode) == 0x70, "tree cache base size");
class TreeCacheMeshBase : public TreeCacheNode
{
public:
    BundleEntry SorterShapeNode;
    HMatrix            M;
};
}}
namespace Scaleform { namespace Render {
class TreeCacheText : public TreeCacheMeshBase
{
protected:
    virtual void propagateEdgeAA(EdgeAAMode parentEdgeAA);
    TextMeshProvider TMProvider;
};
}}
namespace Scaleform { namespace Render {
void TreeCacheText::propagateEdgeAA(EdgeAAMode parentEdgeAA)
{
    EdgeAAMode edgeAA = parentEdgeAA;
    if (GetNode())
        edgeAA = TreeCacheNode::CalcEdgeAAMode(GetNodeData(), parentEdgeAA);
    if ((GetFlags() & NF_EdgeAA_Mask) != (unsigned)edgeAA)
    {
        ApplyFlags(NF_EdgeAA_Mask, edgeAA);
        TMProvider.Clear();
    }
}
}}
}   // namespace ns_Scaleform_Render_TreeCacheText_propagateEdgeAA

// @f4 0x142458550  Scaleform/render/Render_TreeCacheText.cpp:262
struct Scaleform_Render_TreeCacheText_propagateMaskFlag_Target
{
    uint8_t unk00[0x4a];
    uint16_t value;
};

extern "C" void Scaleform_Render_TreeCacheText_propagateMaskFlag(Scaleform_Render_TreeCacheText_propagateMaskFlag_Target* self, uint32_t edx)
{
    uint16_t val = self->value;
    uint32_t r8d = (uint32_t)val & 0xFFFFFFBF;
    r8d |= edx;

    if (r8d != (uint32_t)val)
    {
        self->value = (uint16_t)r8d;
    }
}

// @f4 0x142b37fe0  Scaleform/kernel/sf_array.h:61
extern Matrix3x4 Scaleform_Render_Matrix3x4_float_Identity;

// src: reasoned name, twin of 0x142b212d0 (zeroes a 3x4 float matrix and sets its diagonal to 1)
void InitIdentityMatrix()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.rows[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.rows[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.rows[2][2] = 1.0f;
}
