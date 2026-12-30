// Functions of Scaleform/render/Render_TreeShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>

// @f4 0x1421dfba0  Scaleform/kernel/sf_allocator.h:80
namespace ns_Scaleform_ConstructAlt_TreeShape_ContextImpl {
// src: PC_PDB_2019 0x1421dfba0

namespace Scaleform {
namespace Render {

class TreeShape
{
public:
    class NodeData;
};

namespace ContextImpl {

// Wraps a pointer to an object that must be cloned rather than shared.
template <class T>
struct NonlocalCloneArg
{
    NonlocalCloneArg(const T* p = 0) : pC(p) {}
    NonlocalCloneArg(const NonlocalCloneArg& other) : pC(other.pC) {}
    const T* pC;
};

} // namespace ContextImpl

class TreeShape::NodeData
{
public:
    NodeData(ContextImpl::NonlocalCloneArg<NodeData> source);
};

} // namespace Render

// Placement-constructs T at p and returns it; a null p yields a null result.
template <class T, class U>
T* ConstructAlt(void* p, const U& source)
{
    if (p)
        return new (p) T(source);
    return 0;
}

template Scaleform::Render::TreeShape::NodeData*
Scaleform::ConstructAlt<Scaleform::Render::TreeShape::NodeData,
    Scaleform::Render::ContextImpl::NonlocalCloneArg<Scaleform::Render::TreeShape::NodeData> >(
    void*, Scaleform::Render::ContextImpl::NonlocalCloneArg<Scaleform::Render::TreeShape::NodeData> const&);

} // namespace Scaleform
}   // namespace ns_Scaleform_ConstructAlt_TreeShape_ContextImpl

// @f4 0x1421e06b0  Scaleform/render/Render_Bundle.h:601
namespace ns_Scaleform_Render_BundleEntry_ClearBundle {
namespace Scaleform {

class RefCountNTSImpl
{
public:
    void Release() const throw();
    virtual ~RefCountNTSImpl();
    mutable int RefCount;       // 0x08
};

template <class T>
class Ptr
{
public:
    Ptr(const Ptr& src) throw() { if (src.pObject) ++src.pObject->RefCount; pObject = src.pObject; }
    ~Ptr() throw() { if (pObject) pObject->Release(); }
    Ptr& operator=(T* p) throw()
    {
        if (p)
            ++p->RefCount;
        if (pObject)
            pObject->Release();
        pObject = p;
        return *this;
    }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }
    T* pObject;
};

namespace Render {

class BundleEntry;

class Bundle : public RefCountNTSImpl
{
public:
    void RemoveEntry(BundleEntry* pentry);
};

class BundleEntry
{
public:
    void ClearBundle();

    BundleEntry* pNextPattern;      // 0x00
    BundleEntry* pChain;            // 0x08
    uint16_t ChainHeight;           // 0x10
    uint16_t IndexHint;             // 0x12
    char pad14[0x28 - 0x14];
    Ptr<Bundle> pBundle;            // 0x28
    bool Removed;                   // 0x30
};

// src: PC_PDB_2019 0x1421e06b0
void BundleEntry::ClearBundle()
{
    if (pBundle)
    {
        Ptr<Bundle> bundle = pBundle;
        pBundle->RemoveEntry(this);
    }
    pBundle = 0;
    IndexHint = 0;
}

}}
}   // namespace ns_Scaleform_Render_BundleEntry_ClearBundle

// @f4 0x1421e0710  Scaleform/render/Render_TreeShape.cpp:268
namespace ns_Scaleform_Render_TreeShape_NodeData_CloneCreate {
namespace Scaleform
{
class MemoryHeap
{
public:
    virtual void vfunc00() = 0;
    virtual void vfunc01() = 0;
    virtual void vfunc02() = 0;
    virtual void vfunc03() = 0;
    virtual void vfunc04() = 0;
    virtual void vfunc05() = 0;
    virtual void vfunc06() = 0;
    virtual void vfunc07() = 0;
    virtual void vfunc08() = 0;
    virtual void vfunc09() = 0;
    virtual void* Alloc(size_t size, const void* info) = 0;
};

namespace Render
{
namespace TreeShape
{
class NodeData;
}

namespace ContextImpl
{
class EntryData
{
public:
    virtual ~EntryData() {}
};

class Entry
{
};

template <class T>
struct NonlocalCloneArg
{
    const T* p;
    NonlocalCloneArg(const T* ptr) : p(ptr) {}
    NonlocalCloneArg(const NonlocalCloneArg& other) : p(other.p) {}
};

template <class Derived, class Base>
class ContextData_ImplMixin : public Base
{
};

class Context
{
public:
    MemoryHeap* pHeap;

private:
    Entry* createEntryHelper(EntryData* data);

    friend class Render::TreeShape::NodeData;
};
} // namespace ContextImpl

class TreeNode : public ContextImpl::Entry
{
public:
    class NodeData : public ContextImpl::EntryData
    {
    };
};

namespace TreeShape
{
class NodeData : public ContextImpl::ContextData_ImplMixin<NodeData, TreeNode::NodeData>
{
public:
    virtual ~NodeData();
    virtual TreeNode* CloneCreate(ContextImpl::Context* context) const;

    NodeData(ContextImpl::NonlocalCloneArg<NodeData> src);

    uint8_t pad08[144 - 8];
    void* pMeshProvider;
    float MorphRatio;
};
} // namespace TreeShape
} // namespace Render
} // namespace Scaleform

// src: PC_PDB_2019 0x1421e0710
Scaleform::Render::TreeNode* Scaleform::Render::TreeShape::NodeData::CloneCreate(Scaleform::Render::ContextImpl::Context* context) const
{
    ContextImpl::NonlocalCloneArg<NodeData> arg(this);
    NodeData* data = static_cast<NodeData*>(context->pHeap->Alloc(sizeof(NodeData), 0));
    if (data)
    {
        new (data) NodeData(arg);
    }
    return static_cast<TreeNode*>(context->createEntryHelper(data));
}
}   // namespace ns_Scaleform_Render_TreeShape_NodeData_CloneCreate

// @f4 0x1421e0810  Scaleform/render/Render_TreeShape.cpp:423
namespace ns_Scaleform_Render_TreeCacheShapeLayer_Create {
namespace Scaleform {
extern "C" const void* const Scaleform_Render_TreeCacheShapeLayer_vftable[];

struct AllocInfo {
    unsigned StatId;
    explicit AllocInfo(unsigned statId) : StatId(statId) {}
};
class MemoryHeap {
    virtual ~MemoryHeap();
    virtual void HeapSlot01();
    virtual void HeapSlot02();
    virtual void HeapSlot03();
    virtual void HeapSlot04();
    virtual void HeapSlot05();
    virtual void HeapSlot06();
    virtual void HeapSlot07();
    virtual void HeapSlot08();
    virtual void HeapSlot09();
    virtual void HeapSlot10();
    virtual void HeapSlot11();
public:
    virtual void Free(void*);
private:
    virtual void HeapSlot13();

public:
    virtual void* AllocAutoHeap(const void*, size_t, const AllocInfo*);
};
extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

template <class T> class Ptr {
    T* pObject;

public:
    Ptr() : pObject(nullptr) {}
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }
    Ptr& operator=(const Ptr& other)
    {
        if (other.pObject)
            other.pObject->AddRef();
        if (pObject)
            pObject->Release();
        pObject = other.pObject;
        return *this;
    }
};

namespace Render {
class Image {
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};
class SortKeyInterface {
public:
    enum KeyType { Key_Image = 2 };
    virtual ~SortKeyInterface();
    virtual void AddRef(void*) const;
    virtual void Release(void*) const;
    KeyType Type;
};
class SortKey {
    const SortKeyInterface* pInterface;
    void* pData;

public:
    ~SortKey() { pInterface->Release(pData); }
    bool IsImage() const { return pInterface->Type == SortKeyInterface::Key_Image; }
};

class Renderer2DImpl;
class ShapeMeshProvider;
class MeshKey {
public:
    void AddRef();
    void Release();
};
class TreeNode {
public:
    class NodeData;
};
class TreeShape : public TreeNode {};

class TreeCacheNode {
protected:
    const void* vftable;
    char unidentifiedNodeState[0x20];
    Renderer2DImpl* pRenderer;
    char unidentifiedCachedState[0x60];

public:
    Renderer2DImpl* GetRenderer() const { return pRenderer; }
};
class TreeCacheMeshBase : public TreeCacheNode {
    char unidentifiedMeshState[0x28];

public:
    TreeCacheMeshBase(TreeNode*, const SortKey&, Renderer2DImpl*, unsigned);
};

class TreeCacheShapeLayerBase : public TreeCacheMeshBase {
public:
    TreeCacheShapeLayerBase(TreeNode* shape, const SortKey& key, Renderer2DImpl* renderer, unsigned flags)
        : TreeCacheMeshBase(shape, key, renderer, flags)
    {
        vftable = Scaleform_Render_TreeCacheShapeLayer_vftable;
    }
};

class TreeCacheShapeLayer : public TreeCacheShapeLayerBase {
    Ptr<MeshKey> pMeshKey;
    Ptr<Image> pImage;
    bool ImageKey;
    unsigned Layer;

public:
    TreeCacheShapeLayer(TreeShape* shape, const SortKey& key, unsigned layer,
                        Renderer2DImpl* renderer, unsigned flags)
        : TreeCacheShapeLayerBase(shape, key, renderer, flags), ImageKey(key.IsImage()), Layer(layer)
    {}
    void* operator new(size_t size, const TreeCacheNode* parent, unsigned statId)
    {
        const AllocInfo info(statId);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(parent, size, &info);
    }
    void operator delete(void* storage) { Scaleform_Memory_pGlobalHeap->Free(storage); }
    void operator delete(void* storage, const TreeCacheNode*, unsigned)
    {
        Scaleform_Memory_pGlobalHeap->Free(storage);
    }

    static SortKey CreateSortKey(TreeCacheNode* parent, ShapeMeshProvider* provider, unsigned layer,
                                 unsigned flags, Ptr<Image>* image, float morphRatio);
    static TreeCacheNode* Create(TreeCacheNode* parent, ShapeMeshProvider* provider, unsigned layer,
                                 unsigned flags, TreeShape* shape, float morphRatio);
};

// src: PC_PDB_2019 0x1421e0810
TreeCacheNode* TreeCacheShapeLayer::Create(TreeCacheNode* pparent, ShapeMeshProvider* provider, unsigned drawLayer,
                                          unsigned flags, TreeShape* shapeNode, float morphRatio)
{
    Ptr<Image> gradient;
    SortKey key = CreateSortKey(pparent, provider, drawLayer, flags, &gradient, morphRatio);
    TreeCacheShapeLayer* cache = new (pparent, 0x47) TreeCacheShapeLayer(shapeNode, key, drawLayer, pparent->GetRenderer(), flags);
    if (cache)
        cache->pImage = gradient;
    return cache;
}
}
}
}   // namespace ns_Scaleform_Render_TreeCacheShapeLayer_Create

// @f4 0x1421e0960  Scaleform/render/Render_TreeShape.cpp:441
namespace ns_Scaleform_Render_TreeCacheShapeLayer_CreateSortKey {
namespace Scaleform {
class RefCountNTSImpl {
    mutable unsigned RefCount;
public:
    virtual ~RefCountNTSImpl();
    void Release() const;
};

template <class T> class Ptr {
    T* pObject;

public:
    enum PickType { Pick };
    Ptr(T* object, PickType) : pObject(object) {}
    ~Ptr() { if (pObject) pObject->Release(); }
    T* GetPtr() const { return pObject; }
};

namespace Render {
class Image;
class GradientData;
class TextureManager;
struct VertexFormat;
enum FillType { Fill_VColor = 3 };
enum PrimitiveFillType : int;
struct ImageFillMode { unsigned char Mode; };

class FillData {
    FillType Type;
    union {
        unsigned Color;
        Image* pImage;
        GradientData* pGradient;
    };
    PrimitiveFillType PrimFill;
    ImageFillMode FillMode;
    const VertexFormat* pFormat;

public:
    explicit FillData(FillType type);
};

class PrimitiveFill : public RefCountNTSImpl {};
class PrimitiveFillManager {
public:
    PrimitiveFill* CreateFill(const FillData& data, Ptr<Image>* gradientImage,
                              TextureManager* textures, float morphRatio);
};

class MeshProvider {
    char ProviderState[0x10];
public:
    virtual ~MeshProvider();
    virtual void AddRef();
    virtual void Release();
    virtual void GetData();
    virtual void OnEvict();
    virtual void GetIdentityBounds();
    virtual void GetBounds();
    virtual void GetCorrectBounds();
    virtual bool HitTestShape();
    virtual unsigned GetLayerCount() const;
    virtual unsigned GetFillCount(unsigned layer, unsigned flags) const;
    virtual void GetFillData(FillData* data, unsigned layer, unsigned fill, unsigned flags);
};

class RefCountVImpl {
    unsigned RefCount;
public:
    virtual ~RefCountVImpl();
};
class ShapeMeshProvider : public RefCountVImpl, public MeshProvider {};

class TreeCacheNode;
class SortKeyInterface {
public:
    virtual void UpdateBundle();
    virtual void AddRef(uintptr_t data) const;
    virtual void Release(uintptr_t data) const;
};
class SortKey {
    const SortKeyInterface* pInterface;
    uintptr_t Data;

public:
    SortKey(MeshProvider* provider, bool has3D);
    SortKey(PrimitiveFill* fill, bool has3D);
    ~SortKey() { pInterface->Release(Data); }
};

class HAL {
    struct VTable {
        void* PrecedingMethods[61];
        TextureManager* (*GetTextureManager)(const HAL*);
    };
    const VTable* pVTable;

public:
    TextureManager* GetTextureManager() const { return pVTable->GetTextureManager(this); }
};

class TreeCacheNode {
    char CacheState[0x30];
    TreeCacheNode* pParent;
    char ParentState[0x12];
    unsigned short Flags;

public:
    enum {
        CF_EdgeAA_Mask = 0xc, CF_EdgeAA_On = 4,
        CF_PartOfMask = 0x40, CF_PartOfScale9 = 0x80, CF_3D = 0x200
    };

    HAL* GetHAL() const;
    PrimitiveFillManager& GetPrimitiveFillManager() const;
    const TreeCacheNode* GetParent() const { return pParent; }
    bool Is3D() const { return (Flags & CF_3D) != 0; }
};

class TreeCacheShapeLayer : public TreeCacheNode {
public:
    static SortKey CreateSortKey(TreeCacheNode* parent, ShapeMeshProvider* provider, unsigned layer,
                                 unsigned flags, Ptr<Image>* gradientImage, float morphRatio);
};

// src: PC_PDB_2019 0x1421e0960
SortKey TreeCacheShapeLayer::CreateSortKey(TreeCacheNode* refNode, ShapeMeshProvider* provider,
                                           unsigned drawLayer, unsigned flags, Ptr<Image>* gradientImage,
                                           float morphRatio)
{
    enum { MeshGen_EdgeAA = 1, MeshGen_Mask = 2, MeshGen_Scale9 = 8 };
    unsigned meshFlags = 0;
    const unsigned char edgeAA = static_cast<unsigned char>(flags) & CF_EdgeAA_Mask;
    if (edgeAA == CF_EdgeAA_On)
        meshFlags = MeshGen_EdgeAA;
    if (flags & CF_PartOfMask)
        meshFlags = MeshGen_Mask;
    if (flags & CF_PartOfScale9)
        meshFlags |= MeshGen_Scale9;

    const TreeCacheNode* node = refNode;
    bool has3D = (flags & CF_3D) != 0;
    do {
        has3D |= node->Is3D();
        node = node->GetParent();
    } while (node && !has3D);

    if (provider->GetFillCount(drawLayer, meshFlags) > 1)
        return SortKey(provider, has3D);

    TextureManager* textures = refNode->GetHAL()->GetTextureManager();
    PrimitiveFillManager& manager = refNode->GetPrimitiveFillManager();
    FillData fillData(Fill_VColor);
    provider->GetFillData(&fillData, drawLayer, 0, meshFlags);
    Ptr<PrimitiveFill> fill(manager.CreateFill(fillData, gradientImage, textures, morphRatio),
                            Ptr<PrimitiveFill>::Pick);
    return SortKey(fill.GetPtr(), has3D);
}
}
}
}   // namespace ns_Scaleform_Render_TreeCacheShapeLayer_CreateSortKey

// @f4 0x1421e2560  Scaleform/render/Render_TreeShape.cpp:517
namespace ns_Scaleform_Render_TreeCacheShapeLayer_forceUpdateImages {
// src: PC_PDB_2019 0x1421e2560

namespace Scaleform {

class RefCountNTSImpl {
public:
    void* vfptr;
    volatile int32_t RefCount;

    void Release() const;
};

template <class C>
class Ptr {
public:
    C* pObject;

    Ptr() : pObject(0) {}
    Ptr(C* p) {
        if (p)
            p->AddRef();
        pObject = p;
    }
    Ptr(const Ptr<C>& src) {
        if (src.pObject)
            src.pObject->AddRef();
        pObject = src.pObject;
    }
    ~Ptr() {
        if (pObject)
            pObject->Release();
    }
    Ptr<C>& operator=(const Ptr<C>& other) {
        if (other.pObject)
            other.pObject->AddRef();
        if (pObject)
            pObject->Release();
        pObject = other.pObject;
        return *this;
    }
    Ptr<C>& operator=(C* p) {
        if (p)
            p->AddRef();
        if (pObject)
            pObject->Release();
        pObject = p;
        return *this;
    }
    void Clear() {
        if (pObject)
            pObject->Release();
        pObject = 0;
    }
    operator C*() const { return pObject; }
    C* operator->() const { return pObject; }
    C* GetPtr() const { return pObject; }
    bool operator==(const Ptr<C>& other) const { return pObject == other.pObject; }
    bool operator!=(const Ptr<C>& other) const { return pObject != other.pObject; }
    bool operator==(C* p) const { return pObject == p; }
    bool operator!=(C* p) const { return pObject != p; }
};

namespace Render {

class Image;
class ShapeMeshProvider;
class TreeCacheNode;
class BundleEntry;

class MeshKey {
public:
    char pad[0x24];
    uint32_t RefCount;
    void AddRef() { ++RefCount; }
    void Release();
};

class Bundle : public RefCountNTSImpl {
public:
    void AddRef() const { ++const_cast<Bundle*>(this)->RefCount; }
    void RemoveEntry(BundleEntry* entry);
};

class SortKeyInterface {
public:
    virtual void Unused() = 0;
    virtual void AddRef(void* data) = 0;
    virtual void Release(void* data) = 0;
    unsigned int Type;
};

class SortKey {
public:
    SortKeyInterface* pImpl;
    void* Data;

    ~SortKey() {
        pImpl->Release(Data);
    }

    SortKey& operator=(const SortKey& other) {
        other.pImpl->AddRef(other.Data);
        pImpl->Release(Data);
        pImpl = other.pImpl;
        Data = other.Data;
        return *this;
    }

    bool operator==(const SortKey& other) const {
        return pImpl == other.pImpl && Data == other.Data;
    }

    unsigned int GetType() const {
        return pImpl->Type;
    }
};

class BundleEntry {
public:
    void* pPrev;          // 0x00
    void* pNext;          // 0x08
    uint16_t Index;       // 0x10
    uint16_t Chain;       // 0x12
    uint32_t pad14;       // 0x14
    SortKey Key;          // 0x18
    Ptr<Bundle> pBundle;  // 0x28
    char pad30[0x18];     // 0x30 - 0x48

    void ClearBundle() {
        if (pBundle) {
            Ptr<Bundle> bundle = pBundle;
            bundle->RemoveEntry(this);
        }
        clearBundlePtr();
    }

    void clearBundlePtr() {
        pBundle = 0;
        Chain = 0;
    }
};

namespace TreeShape {
    struct NodeData {
        char pad[0x90];
        ShapeMeshProvider* pMeshProvider; // 0x90
        float MorphRatio;                 // 0x98
    };
}

class TreeNode;
class TreeCacheRoot {
public:
    void AddToUpdate(TreeCacheNode* node, unsigned int flags);
};

class TreeCacheNode {
public:
    virtual ~TreeCacheNode();
    void* pad08;                 // 0x08
    void* pad10;                 // 0x10
    TreeCacheRoot* pRoot;        // 0x18
    TreeNode* pNode;             // 0x20
    void* pRenderer2D;           // 0x28
    TreeCacheNode* pParent;      // 0x30
    void* pad38;                 // 0x38
    void* pad40;                 // 0x40
    uint16_t pad48;              // 0x48
    uint16_t Depth;              // 0x4a
    char pad4c[0x70 - 0x4c];     // 0x4c - 0x70
};

class TreeCacheMeshBase : public TreeCacheNode {
public:
    BundleEntry SorterShapeNode; // 0x70 - 0xb8
};

struct SnapshotPage {
    char pad[0x28];
    void* pData[1];
};

struct EntryPage {
    char pad[0x28];
    SnapshotPage* pSnapshotPage;
};

class TreeCacheShapeLayer : public TreeCacheMeshBase {
public:
    Ptr<MeshKey> pMeshKey;       // 0xb8
    Ptr<Image> pGradient;        // 0xc0
    bool ComplexShape;           // 0xc8
    char padC9[3];               // 0xc9
    unsigned int Layer;          // 0xcc

    static SortKey CreateSortKey(TreeCacheNode* pnode, ShapeMeshProvider* pprovider, unsigned int layer, unsigned int depth, Ptr<Image>* pgradient, float morphRatio);

    const TreeShape::NodeData* GetShapeNodeData() const {
        TreeNode* node = !pNode ? pParent->pNode : pNode;
        EntryPage* page = (EntryPage*)((unsigned __int64)node & ~0xFFFULL);
        unsigned int index = (unsigned int)(((int64_t)node - (int64_t)page - 0x38) / 56);
        return (const TreeShape::NodeData*)((unsigned __int64)page->pSnapshotPage->pData[index] & ~1ULL);
    }

    ShapeMeshProvider* GetMeshProvider() const {
        return GetShapeNodeData()->pMeshProvider;
    }

    float GetMorphRatio() const {
        return GetShapeNodeData()->MorphRatio;
    }

    virtual void forceUpdateImages();

private:
    void updateTexture0Matrix();
};

void TreeCacheShapeLayer::forceUpdateImages()
{
    ShapeMeshProvider* provider = GetMeshProvider();
    SortKey sk = CreateSortKey(this, provider, Layer, Depth, &pGradient, GetMorphRatio());
    if (sk == SorterShapeNode.Key)
    {
        if (pMeshKey)
            updateTexture0Matrix();
    }
    else
    {
        SorterShapeNode.ClearBundle();
        SorterShapeNode.Key = sk;
        ComplexShape = (SorterShapeNode.Key.GetType() == 2);
        pMeshKey = 0;
        if (pRoot && pParent)
            pRoot->AddToUpdate(pParent, 0x1000401);
    }
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_TreeCacheShapeLayer_forceUpdateImages

// @f4 0x1421e2b90  Scaleform/render/Render_TreeShape.cpp:230
namespace ns_Scaleform_Render_TreeShape_NodeData_updateCache {
// src: PC_PDB_2019 0x1421e2b90 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, virtual slots)
namespace Scaleform
{
    class MemAddressStub;
    class SysAllocPaged;

    // src: PDB 1.10.155 (member, constructor)
    struct AllocInfo
    {
        AllocInfo(unsigned int statId, const char* file, unsigned int line) : StatId(statId) {}

        unsigned int StatId;
    };

    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(size_t arena, SysAllocPaged* allocator) = 0;
        virtual void DestroyArena(size_t arena) = 0;
        virtual bool ArenaIsEmpty(size_t arena) = 0;
        virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
        virtual void SetLimitHandler(LimitHandler* handler) = 0;
        virtual void SetLimit(size_t limit) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t size, const AllocInfo* info) = 0;
        virtual void* Alloc(size_t size, size_t align, const AllocInfo* info) = 0;
        virtual void* Realloc(void* old, size_t newSize) = 0;
        virtual void Free(void* memory) = 0;
        virtual void* AllocAutoHeap(const void* address, size_t size, const AllocInfo* info) = 0;
        virtual void* AllocAutoHeap(const void* address, size_t size, size_t align, const AllocInfo* info) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    template <int> class NewOverrideBase;

    // src: PDB 1.10.155 (operator new and delete by address)
    template <>
    class NewOverrideBase<71>
    {
    public:
        static void* operator new(unsigned __int64 size, MemAddressStub* address)
        {
            AllocInfo info(71, 0, 0);
            return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(address, size, &info);
        }

        static void operator delete(void* memory, MemAddressStub* address)
        {
            Scaleform_Memory_pGlobalHeap->Free(memory);
        }
    };

    // src: PDB 1.10.155 (member, GetPtr)
    template <class T>
    class Ptr
    {
    public:
        T* GetPtr() const { return pObject; }

        T* pObject;
    };

    // src: PDB 1.10.155 (vtable and reference count; the count is a gap here)
    template <class T, int Id>
    class RefCountBase
    {
    public:
        virtual ~RefCountBase();

        uint8_t unknown008[0x8];
    };

    // src: PDB 1.10.155 (members)
    template <class Item>
    struct ListNode
    {
        Item* pPrev;
        Item* pNext;
    };

    namespace Render
    {
        class TreeCacheNode;
        class TreeCacheRoot;
        class Renderer2DImpl;
        class LinearHeap;
        class TreeShape;
        class MeshBase;
        class VertexOutput;
        class StrokeGenerator;
        struct ToleranceParams;
        template <class T> class Rect;
        template <class T> class Matrix2x4;
        class State;

        // src: PDB 1.10.155 (enum values)
        enum StateType
        {
            State_None = 0,
            State_BlendMode = 1,
            State_Scale9 = 2
        };

        // src: PDB 1.10.155 (size, GetState)
        class StateBag
        {
        public:
            const State* GetState(StateType type) const;

            uint8_t unknown000[0x10];
        };

        namespace ContextImpl
        {
            class Entry;
            class Context;
            struct EntryPage;

            // src: PDB 1.10.155 (slots, members)
            class EntryData
            {
            public:
                virtual ~EntryData();
                virtual EntryData* ConstructCopy(LinearHeap& heap) const;
                virtual void CopyTo(void* data) const;
                virtual void ReleaseNodes() const;
                virtual void Destroy();
                virtual bool PropagateUp(Entry* entry) const;

                unsigned short Type;
                unsigned short Flags;
            };

            // src: PDB 1.10.155 (members, pointer view of the snapshot data)
            struct SnapshotPage : public ListNode<SnapshotPage>
            {
                EntryPage* pEntryPage;
                SnapshotPage* pOlderSnapshotPage;
                SnapshotPage* pNewerSnapshotPage;
                EntryData* pData[72];

                // the low bit of a data pointer is a mark, not part of the address
                EntryData* GetCleanData(unsigned int index)
                {
                    return (EntryData*)((unsigned __int64)pData[index] & ~(unsigned __int64)1);
                }
            };

            // src: PDB 1.10.155 (members, helpers)
            class Entry
            {
            public:
                uint8_t unknown000[0x10];
                EntryData* pNative;
                TreeCacheNode* pRenderer;
                Entry* pParent;
                uint8_t unknown028[0x10];

                inline const EntryData* GetDisplayDataBase() const;
                TreeCacheNode* GetRenderData() const { return pRenderer; }
                void SetRenderData(TreeCacheNode* cache) { pRenderer = cache; }
            };

            // src: PDB 1.10.155 (base, members)
            struct EntryPageBase : public ListNode<EntryPageBase>
            {
                unsigned int UseCount;
                void* pSnapshot;
                SnapshotPage* pSnapshotPage;
                SnapshotPage* pDisplaySnapshotPage;
                SnapshotPage* pTempPage;
            };

            // src: PDB 1.10.155 (base, members)
            struct EntryPage : public EntryPageBase
            {
                Entry Entries[72];
            };

            // src: PDB 1.10.155 (members, constructor, GetDisplayData)
            class EntryRef
            {
            public:
                EntryRef(const Entry* entry)
                {
                    // entries live in pages aligned to 4 KB
                    pPage = (EntryPage*)((unsigned __int64)entry & ~(unsigned __int64)0xfff);
                    Index = unsigned(entry - &pPage->Entries[0]);
                }

                EntryData* GetDisplayData() const { return pPage->pDisplaySnapshotPage->GetCleanData(Index); }

                EntryPage* pPage;
                unsigned int Index;
            };

            const EntryData* Entry::GetDisplayDataBase() const
            {
                return EntryRef(this).GetDisplayData();
            }
        }

        // src: PDB 1.10.155 (base, nested data, helpers)
        class TreeNode : public ContextImpl::Entry
        {
        public:
            // src: PDB 1.10.155 (base, slots, Is3D)
            class NodeData : public ContextImpl::EntryData
            {
            public:
                virtual TreeCacheNode* updateCache(TreeCacheNode* pparent, TreeCacheNode* pinsert,
                                                   TreeNode* pnode, unsigned short depth) const;
                virtual void CopyGeomData(TreeNode* node, const TreeNode& source);
                virtual TreeNode* CloneCreate(ContextImpl::Context* context) const;
                virtual bool CloneInit(TreeNode* node, ContextImpl::Context* context) const;

                uint8_t unknown010[0x30];
                StateBag States;
                uint8_t unknown050[0x40];
            };

            const NodeData* GetDisplayData() const { return (const NodeData*)GetDisplayDataBase(); }
        };

        // src: PDB 1.10.155 (bases, members, helpers)
        class TreeCacheNode : public ListNode<TreeCacheNode>, public NewOverrideBase<71>
        {
        public:
            virtual ~TreeCacheNode();

            TreeCacheRoot* pRoot;
            TreeNode* pNode;
            Renderer2DImpl* pRenderer2D;
            TreeCacheNode* pParent;
            uint8_t unknown038[0x10];
            unsigned short Depth;
            unsigned short Flags;
            uint8_t unknown04c[0x24];

            unsigned int GetFlags() const { return Flags; }

            // a disabled parent wins; a node that inherits takes its parent's mode (bits 0x4 and 0x8)
            static unsigned int CalcEdgeAAMode(const TreeNode::NodeData* node, TreeCacheNode* parent)
            {
                unsigned int parentMode = parent ? (parent->GetFlags() & 0xc) : 0x4;
                if (parentMode == 0xc)
                {
                    return 0xc;
                }
                unsigned int nodeMode = node->Flags & 0xc;
                return nodeMode == 0 ? parentMode : nodeMode;
            }

            void UpdateInsertIntoParent(TreeCacheNode*, TreeCacheNode*, const TreeNode::NodeData*, unsigned short);
        };

        // src: PDB 1.10.155 (base, size; its own members are not used here)
        class TreeCacheContainer : public TreeCacheNode
        {
        public:
            uint8_t unknown070[0x30];
        };

        // src: PDB 1.10.155 (base, constructor)
        class TreeCacheShape : public TreeCacheContainer
        {
        public:
            TreeCacheShape(TreeShape* node, Renderer2DImpl* renderer2D, unsigned int flags);
        };

        // src: PDB 1.10.155 (slots up to GetLayerCount)
        class MeshProvider
        {
        public:
            virtual ~MeshProvider();
            virtual void AddRef();
            virtual void Release();
            virtual bool GetData(MeshBase* mesh, VertexOutput* out, unsigned int meshGenFlags) = 0;
            virtual void OnEvict(MeshBase* mesh);
            virtual Rect<float> GetIdentityBounds() const;
            virtual Rect<float> GetBounds(const Matrix2x4<float>& m) const;
            virtual Rect<float> GetCorrectBounds(const Matrix2x4<float>& m, float morphRatio, StrokeGenerator* gen,
                                                 const ToleranceParams* tol) const;
            virtual bool HitTestShape(const Matrix2x4<float>& m, float x, float y, float morphRatio,
                                      StrokeGenerator* gen, const ToleranceParams* tol) const;
            virtual unsigned int GetLayerCount() const;
        };

        // src: PDB 1.10.155 (bases)
        class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, 2>, public MeshProvider
        {
        };

        // src: PDB 1.10.155 (base; the key set handle is a gap)
        class MeshProvider_KeySupport : public MeshProvider_RCImpl
        {
        public:
            uint8_t unknown018[0x8];
        };

        // src: PDB 1.10.155 (base)
        class ShapeMeshProvider : public MeshProvider_KeySupport
        {
        };

        // src: PDB 1.10.155 (base, nested data, GetDisplayData)
        class TreeShape : public TreeNode
        {
        public:
            // src: PDB 1.10.155 (base, members, updateCache)
            class NodeData : public TreeNode::NodeData
            {
            public:
                TreeCacheNode* updateCache(TreeCacheNode* pparent, TreeCacheNode* pinsert,
                                           TreeNode* pnode, unsigned short depth) const override;

                Ptr<ShapeMeshProvider> pMeshProvider;
                float MorphRatio;
            };

            const NodeData* GetDisplayData() const { return (const NodeData*)GetDisplayDataBase(); }
        };

        // src: PDB 1.10.155 (Create)
        class TreeCacheShapeLayer
        {
        public:
            static TreeCacheNode* Create(TreeCacheNode* pparent, ShapeMeshProvider* provider, unsigned int drawLayer,
                                         unsigned int flags, TreeShape* node, float morphRatio);
        };

        TreeCacheNode* TreeShape::NodeData::updateCache(TreeCacheNode* pparent, TreeCacheNode* pinsert,
                                                        TreeNode* pnode, unsigned short depth) const
        {
            TreeShape* shape = (TreeShape*)pnode;
            TreeCacheNode* cache = pnode->GetRenderData();
            if (!cache)
            {
                ShapeMeshProvider* provider = shape->GetDisplayData()->pMeshProvider.GetPtr();
                unsigned int layerCount = provider->GetLayerCount();

                // visible (0x1) and mask-node (0x20) bits, a mask node is also part of a mask (0x40),
                // plus the edge antialiasing mode
                unsigned int nodeFlags = (Flags & 0x21) | ((Flags & 0x20) << 1) |
                                         TreeCacheNode::CalcEdgeAAMode(this, pparent);
                // the parent's part-of-mask and scale-9 bits (0x40, 0x80), and the node's 3D bit (0x200)
                nodeFlags |= pparent->GetFlags() & 0xc0;
                nodeFlags |= Flags & 0x200;
                if (States.GetState(State_Scale9))
                {
                    nodeFlags |= 0x80;
                }

                // one layer is cached directly; any other count gets a container for the layers
                if (layerCount != 1)
                {
                    cache = new ((MemAddressStub*)pparent) TreeCacheShape(shape, pparent->pRenderer2D, nodeFlags);
                }
                else
                {
                    cache = TreeCacheShapeLayer::Create(pparent, provider, 0, nodeFlags, shape, MorphRatio);
                }

                if (!cache)
                {
                    return 0;
                }
                pnode->SetRenderData(cache);
            }

            cache->UpdateInsertIntoParent(pparent, pinsert, this, depth);
            return cache;
        }
    }
}
}   // namespace ns_Scaleform_Render_TreeShape_NodeData_updateCache

// @f4 0x1421e3040  Scaleform/render/Render_TreeShape.cpp:474
namespace ns_Scaleform_Render_TreeCacheShapeLayer_updateSortKey {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TreeShape.cpp, TreeCacheShapeLayer::updateSortKey (and GetShapeNodeData/GetMeshProvider/GetMorphRatio)
// src: Scaleform GFx 4.3.28, Src/Render/Render_Context.h (EntryRef), Render_Bundle.h (SortKey, BundleEntry::ClearBundle), Render_TreeCacheNode.h
// src: PC_PDB_2019 0x1421e3040

typedef unsigned int UInt32;
typedef unsigned short UInt16;
typedef unsigned __int64 UPInt;

namespace Scaleform {

class RefCountNTSImpl
{
public:
    virtual ~RefCountNTSImpl();
    mutable unsigned RefCount;
    void AddRef() const { ++RefCount; }
    void Release() const;
};

template<class C> class Ptr
{
protected:
    C* pObject;
public:
    Ptr() : pObject(0) {}
    Ptr(const Ptr<C>& src)
    {
        if (src.pObject) src.pObject->AddRef();
        pObject = src.pObject;
    }
    ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    void Clear()
    {
        if (pObject) pObject->Release();
        pObject = 0;
    }
    operator C*() const { return pObject; }
    C* operator->() const { return pObject; }
};

template<class T> struct ListNode
{
    T* pPrev;
    T* pNext;
};

namespace Render {

enum SortKeyType { SortKey_None, SortKey_PrimitiveFill, SortKey_MeshProvider };

typedef void* SortKeyData;

struct SortKeyInterface
{
    SortKeyType Type;
    unsigned    Flags;

    virtual ~SortKeyInterface() {}
    virtual void AddRef(SortKeyData) {}
    virtual void Release(SortKeyData) {}
};

class BundleEntry;
class TreeCacheNode;
class TreeCacheRoot;
class Image;
class ShapeMeshProvider;
class Renderer2DImpl;

class Bundle : public RefCountNTSImpl
{
public:
    void RemoveEntry(BundleEntry* entry);
};

class SortKey
{
protected:
    SortKeyInterface* pImpl;
    SortKeyData       Data;

    void addRef() const  { pImpl->AddRef(Data); }
    void release() const { pImpl->Release(Data); }
public:
    SortKey(const SortKey& src) : pImpl(src.pImpl), Data(src.Data) { addRef(); }
    ~SortKey() { release(); }

    SortKeyType GetType() const { return pImpl->Type; }

    SortKey& operator = (const SortKey& src)
    {
        src.addRef();
        release();
        pImpl = src.pImpl;
        Data  = src.Data;
        return *this;
    }
};

class BundleEntry
{
private:
    BundleEntry*  pNextPattern;
public:
    BundleEntry*  pChain;
    UInt16        ChainHeight;
    UInt16        IndexHint;
    SortKey       Key;
    Ptr<Bundle>   pBundle;
    bool          Removed;
    TreeCacheNode* pSourceNode;

    inline void    ClearBundle();
    inline void    clearBundlePtr();
};

void BundleEntry::ClearBundle()
{
    if (pBundle)
    {
        Ptr<Bundle> oldBundle = pBundle;
        oldBundle->RemoveEntry(this);
    }
    clearBundlePtr();
}

inline void BundleEntry::clearBundlePtr()
{
    pBundle.Clear(); IndexHint = 0;
}

namespace ContextImpl {

class Entry;
struct SnapshotPage;
struct EntryPage;
class Snapshot;

class EntryData
{
public:
    virtual ~EntryData();
};

class Entry
{
public:
    Entry* pPrev;
    Entry* pNext;
    EntryData* pNative;
    void* pRenderer;
    Entry* pParent;
    void* PNode[2];

    inline const EntryData* GetDisplayDataBase() const;
};

struct SnapshotPage : public ListNode<SnapshotPage>
{
    EntryPage* pEntryPage;
    SnapshotPage* pOlderSnapshotPage;
    SnapshotPage* pNewerSnapshotPage;
    EntryData* pData[72];

    EntryData* GetCleanData(unsigned index) { return (EntryData*)(((UPInt)pData[index]) & ~(UPInt)1); }
};

struct EntryPage : public ListNode<EntryPage>
{
    unsigned UseCount;
    Snapshot* pSnapshot;
    SnapshotPage* pSnapshotPage;
    SnapshotPage* pDisplaySnapshotPage;
    SnapshotPage* pTempPage;
    Entry Entries[72];
};

class EntryRef
{
    EntryPage* pPage;
    unsigned   Index;
public:
    inline EntryRef(const Entry* pentry)
    {
        pPage = (EntryPage*)(((UPInt)pentry) & ~(UPInt)(0x1000 - 1));
        Index = unsigned(pentry - &pPage->Entries[0]);
    }
    EntryData* GetDisplayData() const
    {
        return pPage->pDisplaySnapshotPage->GetCleanData(Index);
    }
};

const EntryData* Entry::GetDisplayDataBase() const
{
    return EntryRef(this).GetDisplayData();
}

}

class TreeNode : public ContextImpl::Entry
{
public:
    class NodeData : public ContextImpl::EntryData
    {
    public:
        char Pad08[0x90 - 0x08];
        ShapeMeshProvider* pMeshProvider;
        float MorphRatio;
    };
    inline const NodeData* GetDisplayData() const { return (const NodeData*)Entry::GetDisplayDataBase(); }
};

class MeshKey
{
public:
    void Release();
};

class HMatrix
{
    void* pHandle;
};

template<class T>
class RectData
{
public:
    T x1, y1, x2, y2;
};

template<class T>
class Rect : public RectData<T>
{
};

typedef Rect<float> RectF;

enum { Update_Pattern = 0x1000000, Change_Matrix = 1 };

class TreeCacheRoot
{
public:
    void AddToDepthUpdate(TreeCacheNode* node, unsigned flags);
};

class TreeCacheNode : public ListNode<TreeCacheNode>
{
public:
    virtual ~TreeCacheNode();
    TreeCacheRoot*          pRoot;
    TreeNode*               pNode;
    Renderer2DImpl*         pRenderer2D;
    TreeCacheNode*          pParent;
    void*                   Effects;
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
    void*                   Pad68;

    unsigned    GetFlags() const { return Flags; }
    TreeCacheNode* GetParent() const { return pParent; }
};

class TreeCacheMeshBase : public TreeCacheNode
{
public:
    BundleEntry SorterShapeNode;
    HMatrix     M;
};

class TreeCacheShapeLayer : public TreeCacheMeshBase
{
public:
    bool    HasParentShapeCache() const { return pNode == 0; }

    const TreeNode::NodeData* GetShapeNodeData() const
    {
        TreeNode* node = HasParentShapeCache() ? GetParent()->pNode : pNode;
        return node->GetDisplayData();
    }

    ShapeMeshProvider* GetMeshProvider() const
    {
        return GetShapeNodeData()->pMeshProvider;
    }

    inline float GetMorphRatio() const
    {
        return GetShapeNodeData()->MorphRatio;
    }

    static SortKey CreateSortKey(TreeCacheNode* refNode,
                                 ShapeMeshProvider* provider, unsigned drawLayer,
                                 unsigned flags, Ptr<Image>* gradientImage,
                                 float morphRatio);

    void updateSortKey();

private:
    unsigned getLayer() const { return Layer; }

    Ptr<MeshKey>    pMeshKey;
    Ptr<Image>      pGradient;
    bool            ComplexShape;
    unsigned        Layer;
};

void TreeCacheShapeLayer::updateSortKey()
{
    SorterShapeNode.ClearBundle();

    SorterShapeNode.Key = CreateSortKey(this, GetMeshProvider(), getLayer(),
                                        GetFlags(), &pGradient, GetMorphRatio());
    ComplexShape = (SorterShapeNode.Key.GetType() == SortKey_MeshProvider);

    pMeshKey.Clear();

    if (pRoot && GetParent())
        pRoot->AddToDepthUpdate(GetParent(), Update_Pattern | Change_Matrix);
}

}}
}   // namespace ns_Scaleform_Render_TreeCacheShapeLayer_updateSortKey
