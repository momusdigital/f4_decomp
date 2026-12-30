// Functions of Scaleform/render/Renderer2DImpl in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>

// @f4 0x142323600  Scaleform/render/Renderer2DImpl.cpp:44
#pragma push_macro("SF_NOVTABLE")
namespace ns_Scaleform_Render_Renderer2DImpl_ctor {
#define SF_NOVTABLE __declspec(novtable)

// Render::ContextImpl::RenderNotify vftable
extern const void* const Scaleform_Render_ContextImpl_RenderNotify_vftable[];
// Render::ContextImpl::RenderNotify::ServiceCommand vftable
extern const void* const Scaleform_Render_ContextImpl_RenderNotify_ServiceCommand_vftable[];
// Render::Renderer2DImpl vftables (RenderNotify part, HALNotify part)
extern const void* const Scaleform_Render_Renderer2DImpl_vftable_ContextImpl[];
extern const void* const Scaleform_Render_Renderer2DImpl_vftable_HALNotify[];
// Render::PrimitiveFillManager vftable
extern const void* const Scaleform_Render_PrimitiveFillManager_vftable[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void* Alloc(UPInt size, unsigned flags);
        virtual void vf58();
        virtual void vf60();
        virtual void vf68();
        virtual void vf70();
        virtual MemoryHeap* GetAllocHeap(const void* thisPtr);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    namespace Memory
    {
        inline MemoryHeap* GetHeapByAddress(const void* p) { return Scaleform_Memory_pGlobalHeap->GetAllocHeap(p); }
    }

    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class SF_NOVTABLE RefCountVImpl : public RefCountImplCore
    {
    public:
        RefCountVImpl() {}
        void AddRef();
        void Release();
    };

    template <class Base, int StatType>
    class SF_NOVTABLE RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
        void* operator new(UPInt size) { return Scaleform_Memory_pGlobalHeap->Alloc(size, 0); }
        void* operator new(UPInt size, MemoryHeap* pheap) { return pheap->Alloc(size, 0); }
        void operator delete(void* p);
        void operator delete(void* p, MemoryHeap* pheap);
    };

    template <class C, int StatType>
    class SF_NOVTABLE RefCountBase : public RefCountBaseStatImpl<RefCountVImpl, StatType>
    {
    public:
        RefCountBase() {}
    };

    template <int StatType>
    class NewOverrideBase
    {
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(C* p) { if (p) p->AddRef(); pObject = p; }
        // takes ownership of an already AddRef'd object
        Ptr& operator=(C& robj)
        {
            if (pObject)
                pObject->Release();
            pObject = &robj;
            return *this;
        }
        C* operator->() const { return pObject; }

        C* pObject;
    };

    template <class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    template <class T, class B = T>
    class List
    {
    public:
        List() { Root.pNext = Root.pPrev = (T*)&Root; }

        void PushBack(T* p)
        {
            p->pPrev = Root.pPrev;
            p->pNext = (T*)&Root;
            Root.pPrev->pNext = p;
            Root.pPrev = p;
        }

        ListNode<B> Root;
    };

    template <class T>
    class HashSetLH
    {
    public:
        HashSetLH() : pTable(0) {}

        void* pTable;
    };

    namespace Render
    {
        class ThreadCommandQueue;
        class HAL;

        class SF_NOVTABLE ThreadCommand : public RefCountBase<ThreadCommand, 2>
        {
        public:
            virtual void Execute() = 0;
        };

        // stand-in without virtuals: the game's vftables here have no symbol-map names
        struct HALNotifyVfptr
        {
            const void* const* vfptr;
        };

        class HALNotify : public HALNotifyVfptr, public ListNode<HALNotify>
        {
        public:
            HALNotify() { pPrev = pNext = 0; }
        };

        class HAL : public RefCountBase<HAL, 2>
        {
        public:
            void AddNotify(HALNotify* notify) { NotifyList.PushBack(notify); }

            void* Pad10;
            List<HALNotify> NotifyList;
            char Pad28[80];
            ThreadCommandQueue* pRTCommandQueue;
        };

        namespace ContextImpl
        {
            // stand-in without virtuals: the game's vftables here have no symbol-map names
            class RenderNotify
            {
            public:
                class SF_NOVTABLE ServiceCommand : public ThreadCommand
                {
                public:
                    ServiceCommand(RenderNotify* notify) : pNotify((*reinterpret_cast<const void* const**>(this) = Scaleform_Render_ContextImpl_RenderNotify_ServiceCommand_vftable, notify)) {}
                    virtual void Execute();

                    RenderNotify* pNotify;
                };

                struct ContextNode;

                RenderNotify(ThreadCommandQueue* queue) : vfptr(Scaleform_Render_ContextImpl_RenderNotify_vftable), pRTCommandQueue(queue), ServiceCommandInstance(this)
                {
                }

                const void* const* vfptr;
                List<ContextNode> ActiveContextSet;
                ThreadCommandQueue* pRTCommandQueue;
                ServiceCommand ServiceCommandInstance;
            };
        }

        class MeshGenerator
        {
        public:
            MeshGenerator(MemoryHeap* pheap);

            char Data[2728];
        };

        class StrokeGenerator
        {
        public:
            StrokeGenerator(MemoryHeap* pheap);

            char Data[472];
        };

        struct ToleranceParams
        {
            ToleranceParams()
                : Epsilon(1e-05f), CurveTolerance(1.0f), CollinearityTolerance(1.0f), IntersectionEpsilon(0.001f),
                  FillLowerScale(0.7071f), FillUpperScale(1.4142f), FillAliasedLowerScale(0.5f), FillAliasedUpperScale(2.0f),
                  StrokeLowerScale(0.99f), StrokeUpperScale(1.01f), HintedStrokeLowerScale(0.999f), HintedStrokeUpperScale(1.001f),
                  Scale9LowerScale(0.995f), Scale9UpperScale(1.005f), EdgeAAScale(0.95f), MorphTolerance(0.0001f),
                  MinDet3D(0.001f), MinScale3D(0.05f)
            {
            }

            float Epsilon;
            float CurveTolerance;
            float CollinearityTolerance;
            float IntersectionEpsilon;
            float FillLowerScale;
            float FillUpperScale;
            float FillAliasedLowerScale;
            float FillAliasedUpperScale;
            float StrokeLowerScale;
            float StrokeUpperScale;
            float HintedStrokeLowerScale;
            float HintedStrokeUpperScale;
            float Scale9LowerScale;
            float Scale9UpperScale;
            float EdgeAAScale;
            float MorphTolerance;
            float MinDet3D;
            float MinScale3D;
        };

        class SF_NOVTABLE PrimitiveFillManager : public RefCountBase<PrimitiveFillManager, 71>
        {
        public:
            PrimitiveFillManager(HAL* phal) : pHAL((*reinterpret_cast<const void* const**>(this) = Scaleform_Render_PrimitiveFillManager_vftable, phal))
            {
            }

            HAL* pHAL;
            HashSetLH<void*> FillSet;
            HashSetLH<void*> Gradients;
        };

        namespace MatrixPoolImpl
        {
            class MatrixPool
            {
            public:
                MatrixPool(MemoryHeap* pheap);

                char Data[136];
            };
        }

        class MeshKeyManager : public RefCountBase<MeshKeyManager, 2>
        {
        public:
            MeshKeyManager(MemoryHeap* pheap);

            char Data[80];
        };

        class GlyphCache : public RefCountBase<GlyphCache, 2>
        {
        public:
            GlyphCache(MemoryHeap* pheap);
            void Initialize(HAL* phal, PrimitiveFillManager* pfillMgr);

            char Data[7304];
        };

        struct GlyphCacheParams
        {
            GlyphCacheParams()
                : TextureWidth(1024), TextureHeight(1024), NumTextures(1), MaxSlotHeight(48), SlotPadding(2),
                  TexUpdWidth(256), TexUpdHeight(512), MaxRasterScale(1.0f), MaxVectorCacheSize(500),
                  FauxItalicAngle(0.25f), FauxBoldRatio(0.045f), OutlineRatio(0.01f), ShadowQuality(1.0f),
                  UseAutoFit(true), UseVectorOnFullCache(true), FenceWaitOnFullCache(true)
            {
            }

            unsigned TextureWidth;
            unsigned TextureHeight;
            unsigned NumTextures;
            unsigned MaxSlotHeight;
            unsigned SlotPadding;
            unsigned TexUpdWidth;
            unsigned TexUpdHeight;
            float MaxRasterScale;
            unsigned MaxVectorCacheSize;
            float FauxItalicAngle;
            float FauxBoldRatio;
            float OutlineRatio;
            float ShadowQuality;
            bool UseAutoFit;
            bool UseVectorOnFullCache;
            bool FenceWaitOnFullCache;
        };

        class ComplexMesh
        {
        public:
            struct UpdateNode : public ListNode<UpdateNode>
            {
            };
        };

        class TreeCacheNode;

        class Viewport
        {
        public:
            Viewport() : BufferWidth(0), BufferHeight(0), Left(0), Top(0)
            {
                Width = Height = 1;
                ScissorLeft = ScissorTop = ScissorWidth = ScissorHeight = 0;
                Flags = 0;
            }

            int BufferWidth, BufferHeight;
            int Left, Top;
            int Width, Height;
            int ScissorLeft, ScissorTop;
            int ScissorWidth, ScissorHeight;
            unsigned Flags;
        };

        class TreeCacheNode : public ListNode<TreeCacheNode>
        {
        public:
            virtual ~TreeCacheNode();
        };

        class SF_NOVTABLE Renderer2DImpl : public ContextImpl::RenderNotify, public HALNotify, public NewOverrideBase<65>
        {
        public:
            Renderer2DImpl(HAL* hal);

            Ptr<HAL> pHal;
            MeshGenerator MeshGen;
            StrokeGenerator StrokeGen;
            ToleranceParams Tolerances;
            PrimitiveFillManager FillManager;
            MatrixPoolImpl::MatrixPool MPool;
            Ptr<MeshKeyManager> pMeshKeyManager;
            Ptr<GlyphCache> pGlyphCache;
            GlyphCacheParams mGlyphCacheParam;
            List<ComplexMesh::UpdateNode> mComplexMeshUpdateList;
            Viewport VP;
            List<TreeCacheNode> RenderRoots;
        };

        // src: PC_PDB_2019 0x142323600
        Renderer2DImpl::Renderer2DImpl(HAL* hal)
            : RenderNotify(hal->pRTCommandQueue),
              pHal((RenderNotify::vfptr = Scaleform_Render_Renderer2DImpl_vftable_ContextImpl, HALNotify::vfptr = Scaleform_Render_Renderer2DImpl_vftable_HALNotify, hal)),
              MeshGen(Memory::GetHeapByAddress(this)), StrokeGen(Memory::GetHeapByAddress(this)), FillManager(hal), MPool(Memory::GetHeapByAddress(this))
        {
            hal->AddNotify(this);
            MemoryHeap* pheap = Memory::GetHeapByAddress(this);
            pMeshKeyManager = *new MeshKeyManager(pheap);
            pGlyphCache = *new (pheap) GlyphCache(pheap);
            pGlyphCache->Initialize(hal, &FillManager);
        }
    }
}
}   // namespace ns_Scaleform_Render_Renderer2DImpl_ctor
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x1423240c0  Scaleform/render/Renderer2DImpl.cpp:58
#pragma push_macro("SF_NOVTABLE")
namespace ns_Scaleform_Render_Renderer2DImpl_dtor {
#define SF_NOVTABLE __declspec(novtable)

// Render::Renderer2DImpl vftables (RenderNotify part, HALNotify part)
extern const void* const Scaleform_Render_Renderer2DImpl_vftable_ContextImpl[];
extern const void* const Scaleform_Render_Renderer2DImpl_vftable_HALNotify[];
// Render::HALNotify vftable
extern const void* const Scaleform_Render_HALNotify_vftable[];
// vftable restored by the generators' inner members' destructors (no symbol-map name)
extern const void* const Scaleform_Render_TessBase_vftable[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class SF_NOVTABLE RefCountVImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    template <class C, int StatType>
    class SF_NOVTABLE RefCountBase : public RefCountVImpl
    {
    };

    template <class C>
    class Ptr
    {
    public:
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }
        C* operator->() const { return pObject; }

        C* pObject;
    };

    template <class T>
    struct ListNode
    {
        void RemoveNode()
        {
            pPrev->pNext = pNext;
            pNext->pPrev = pPrev;
            pPrev = (T*)(UPInt)-1;
            pNext = (T*)(UPInt)-1;
        }

        T* pPrev;
        T* pNext;
    };

    template <class T, class B = T>
    class List
    {
    public:
        ListNode<B> Root;
    };

    namespace Render
    {
        class ThreadCommandQueue;
        class HAL : public RefCountBase<HAL, 2>
        {
        };

        // stand-ins: the game's vftables here have no symbol-map names
        struct HALNotifyVfptr
        {
            const void* const* vfptr;
        };

        class HALNotify : public HALNotifyVfptr, public ListNode<HALNotify>
        {
        public:
            ~HALNotify() { vfptr = Scaleform_Render_HALNotify_vftable; }
        };

        namespace ContextImpl
        {
            class SF_NOVTABLE RenderNotify
            {
            public:
                struct ContextNode;

                virtual ~RenderNotify();
                void ReleaseAllContextData();

                List<ContextNode> ActiveContextSet;
                ThreadCommandQueue* pRTCommandQueue;
                char ServiceCommandInstance[24];
            };
        }

        class LinearHeap
        {
        public:
            ~LinearHeap() { ClearAndRelease(); }
            void ClearAndRelease();

            char Data[40];
        };

        // stand-in for the generators' polymorphic members (only the base vftable store survives)
        struct GenVfptr
        {
            ~GenVfptr() { vfptr = Scaleform_Render_TessBase_vftable; }

            const void* const* vfptr;
        };

        class MeshGenerator
        {
        public:
            LinearHeap Heap1;
            LinearHeap Heap2;
            LinearHeap Heap3;
            LinearHeap Heap4;
            GenVfptr G1;
            char Pad1[0x608 - 0xa8];
            GenVfptr G2;
            char Pad2[0x660 - 0x610];
            GenVfptr G3;
            char Pad3[0x730 - 0x668];
            GenVfptr G4;
            char Pad4[0x9d0 - 0x738];
            GenVfptr G5;
            char Pad5[0xaa8 - 0x9d8];
        };

        class StrokeGenerator
        {
        public:
            LinearHeap Heap1;
            LinearHeap Heap2;
            GenVfptr G1;
            char Pad1[0xa8 - 0x58];
            GenVfptr G2;
            char Pad2[0x178 - 0xb0];
            GenVfptr G3;
            char Pad3[0x1d8 - 0x180];
        };

        struct ToleranceParams
        {
            float Data[18];
        };

        class PrimitiveFillManager : public RefCountBase<PrimitiveFillManager, 71>
        {
        public:
            virtual ~PrimitiveFillManager();

            HAL* pHAL;
            void* FillSet;
            void* Gradients;
        };

        namespace MatrixPoolImpl
        {
            class MatrixPool : public RefCountBase<MatrixPool, 73>
            {
            public:
                virtual ~MatrixPool();

                char Data[120];
            };
        }

        class MeshKeyManager : public RefCountBase<MeshKeyManager, 2>
        {
        public:
            void DestroyAllKeys();
        };

        class GlyphCache : public RefCountBase<GlyphCache, 2>
        {
        };

        struct GlyphCacheParams
        {
            unsigned Data[14];
        };

        class TreeCacheNode;
        struct UpdateNode;

        class Viewport
        {
        public:
            int Data[11];
        };

        class SF_NOVTABLE Renderer2DImpl : public ContextImpl::RenderNotify, public HALNotify
        {
        public:
            virtual ~Renderer2DImpl();

            Ptr<HAL> pHal;
            MeshGenerator MeshGen;
            StrokeGenerator StrokeGen;
            ToleranceParams Tolerances;
            PrimitiveFillManager FillManager;
            MatrixPoolImpl::MatrixPool MPool;
            Ptr<MeshKeyManager> pMeshKeyManager;
            Ptr<GlyphCache> pGlyphCache;
            GlyphCacheParams mGlyphCacheParam;
            List<UpdateNode> mComplexMeshUpdateList;
            Viewport VP;
            List<TreeCacheNode> RenderRoots;
        };

        // src: PC_PDB_2019 0x1423240c0
        Renderer2DImpl::~Renderer2DImpl()
        {
            *reinterpret_cast<const void* const**>(static_cast<ContextImpl::RenderNotify*>(this)) = Scaleform_Render_Renderer2DImpl_vftable_ContextImpl;
            HALNotify::vfptr = Scaleform_Render_Renderer2DImpl_vftable_HALNotify;
            ReleaseAllContextData();
            pMeshKeyManager->DestroyAllKeys();
            RemoveNode();
        }
    }
}
}   // namespace ns_Scaleform_Render_Renderer2DImpl_dtor
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x1423242a0  Scaleform/render/Render_TreeCacheNode.h:503
namespace ns_Scaleform_Render_TreeCacheRoot_dtor {
struct Heap;
struct HeapMethods { void* operations[12]; void (*free)(Heap*, void*); };
struct Heap { HeapMethods* methods; };
extern Heap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform { namespace Render {

class TreeCacheNode;
template<class T> struct ListNode {
    T* previous;
    T* next;
    void Unlink() {
        previous->next = next;
        next->previous = previous;
        next = previous = reinterpret_cast<T*>(-1);
    }
};
struct CacheDispatch {};
extern const CacheDispatch Scaleform_Render_TreeCacheRoot_vftable;
struct CacheObject { const CacheDispatch* dispatch; };
class TreeCacheNode : public CacheObject, public ListNode<TreeCacheNode> {};
namespace Scaleform_Render_TreeCacheContainer_dtor {
class TreeCacheContainer : public TreeCacheNode {
public:
    ~TreeCacheContainer();
    char containerState[0xb0];
};
}
using Scaleform_Render_TreeCacheContainer_dtor::TreeCacheContainer;
struct UpdateArray {
    void* data;
    size_t size;
    char arrayState[0x10];
    void* local[8];
    ~UpdateArray() {
        if (data != local)
            Scaleform_Memory_pGlobalHeap->methods->free(Scaleform_Memory_pGlobalHeap, data);
    }
};
class TreeCacheRoot : public TreeCacheContainer {
public:
    ~TreeCacheRoot();
    UpdateArray updates;
};

// src: PC_PDB_2019 0x1423242a0
TreeCacheRoot::~TreeCacheRoot() {
    dispatch = &Scaleform_Render_TreeCacheRoot_vftable;
    if (previous) {
        Unlink();
        previous = next = 0;
    }
}
}}
}   // namespace ns_Scaleform_Render_TreeCacheRoot_dtor

// @f4 0x142324bd0  Scaleform/render/Renderer2DImpl.cpp:239
namespace ns_Scaleform_Render_Renderer2DImpl_EntryChanges {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
extern void Scaleform_Render_TreeCacheNode_updateMaskCache(void *, void *, unsigned short, bool);
extern void Scaleform_Render_TreeCacheRoot_AddToUpdate(void *, void *, unsigned);

extern void Scaleform_Render_TreeCacheRoot_ChainUpdatesByDepth(void *);
extern void Scaleform_Render_TreeCacheRoot_UpdateTreeData(void *);
extern void *Scaleform_Render_ContextImpl_Entry_GetContext(void *);
namespace Scaleform {
namespace Render {
struct TreeCacheNode;
namespace ContextImpl {
class Context;
class Entry {
public:
  char state[24];
  TreeCacheNode *cache;
  char treeState[24];
};
class EntryChange {
public:
  Entry *pNode;
  unsigned Bits;
};
} // namespace ContextImpl
template <class T, int N> class PagedItemBuffer {
public:
  struct Page {
    Page *next;
    unsigned count;
    T items[N];
  };
  Page *first;
};
struct NodeData {
  char state[10];
  unsigned short flags;
};
struct SnapshotPage {
  char header[40];
  size_t entries[72];
};
struct EntryPage {
  char header[40];
  SnapshotPage *display;
  void *previous;
  ContextImpl::Entry entries[72];
};
struct Root;
struct TreeCacheNode {
  struct Methods {
    void *destroy;
    void (*change)(TreeCacheNode *, unsigned);
  } *methods;
  char linkState[0x10];
  Root *root;
  ContextImpl::Entry *pNode;
  void *owner;
  TreeCacheNode *pParent;
  char bounds[0x10];
  unsigned short Depth, Flags;
  unsigned UpdateFlags;
  bool hasBit(unsigned bit) const { return ((Flags >> bit) & 1) != 0; }
  NodeData *GetDisplayData() const {
    EntryPage *page =
        reinterpret_cast<EntryPage *>(size_t(pNode) & ~size_t(4095));
    unsigned slot = unsigned(pNode - page->entries);
    return reinterpret_cast<NodeData *>(page->display->entries[slot] &
                                        ~size_t(1));
  }
};
struct RootLinks {
  Root *prev, *next;
  bool IsNull(Root *node) const;
};
struct RootVirtual {
  struct Methods {
    void *entries[12];
    void (*force)(Root *);
  } *methods;
};
struct Root : RootVirtual, RootLinks {
  Root *parent;
  ContextImpl::Entry *entry;
};
inline bool RootLinks::IsNull(Root *node) const {
  return node == static_cast<const Root *>(this);
}
struct MeshLink {
  MeshLink *prev, *next;
};
struct MeshBase {
  char mesh[0xa0];
};
class Renderer2DImpl;
class ComplexMesh : public MeshBase {
  friend class Renderer2DImpl;
  MeshLink UpdateListNode;
  bool updateFills();
};
struct MeshKeyManager {
  char manager[0x10];
  char lock;
};
struct CriticalGuard {
  void *lock;
  CriticalGuard(void *p) : lock(p) { EnterCriticalSection(lock); }
  ~CriticalGuard() { LeaveCriticalSection(lock); }
};
class Renderer2DImpl {
  char renderState[0xdd0 - sizeof(void *)];
  MeshKeyManager *pMeshKeyManager;
  char glyphState[0x40];
  MeshLink mComplexMeshUpdateList;
  char VP[0x30];
  RootLinks RenderRoots;

protected:
  virtual void EntryChanges(ContextImpl::Context &,
                            PagedItemBuffer<ContextImpl::EntryChange, 63> &,
                            bool);
};
// src: PC_PDB_2019 0x142324bd0
void Renderer2DImpl::EntryChanges(
    ContextImpl::Context &context,
    PagedItemBuffer<ContextImpl::EntryChange, 63> &cb, bool forceUpdateImages) {
  for (PagedItemBuffer<ContextImpl::EntryChange, 63>::Page *page = cb.first;
       page; page = page->next) {
    for (unsigned i = 0; i < page->count; ++i) {
      ContextImpl::EntryChange &change = page->items[i];
      if (!change.pNode)
        continue;
      TreeCacheNode *node = change.pNode->cache;
      if (!node)
        continue;
      if (change.Bits & 0x3730)
        node->methods->change(node, change.Bits);
      Root *root = node->root;
      if (change.Bits & 0x7e208c) {
        unsigned flags = 0;
        if (change.Bits & 4) {
          node->Flags ^= (node->GetDisplayData()->flags ^ node->Flags) & 1;
          flags |= 0x1000000;
        }
        if (change.Bits & 0x40000)
          Scaleform_Render_TreeCacheNode_updateMaskCache(node, node->GetDisplayData(), node->Depth + 1, false);
        if (change.Bits & 8)
          flags |= 0x2000000;
        if (change.Bits & 0x7e0000) {
          node->UpdateFlags |= change.Bits & 0x7e0000;
          flags |= 0x1000000;
        }
        if (change.Bits & 0x2000)
          flags |= 0x1000000;
        if (root && flags && node->pParent)
          Scaleform_Render_TreeCacheRoot_AddToUpdate(root, node->pParent, flags);
      }
      if (root && (change.Bits & 0x12003)) {
        Scaleform_Render_TreeCacheRoot_AddToUpdate(root, node, change.Bits & 0x12003);
        if ((change.Bits & 1) && node->hasBit(5))
          Scaleform_Render_TreeCacheRoot_AddToUpdate(root, node->pParent, 0x2000001);
      }
    }
  }
  if (forceUpdateImages) {
    CriticalGuard guard(&pMeshKeyManager->lock);
    for (MeshLink *link = mComplexMeshUpdateList.next;
         link != &mComplexMeshUpdateList; link = link->next)
      reinterpret_cast<ComplexMesh *>(reinterpret_cast<char *>(link) -
                                      offsetof(ComplexMesh, UpdateListNode))
          ->updateFills();
  }
  for (Root *root = RenderRoots.next; !RenderRoots.IsNull(root);
       root = root->next) {
    if (forceUpdateImages && Scaleform_Render_ContextImpl_Entry_GetContext(root->entry) == &context)
      root->methods->force(root);
    Scaleform_Render_TreeCacheRoot_ChainUpdatesByDepth(root);
    Scaleform_Render_TreeCacheRoot_UpdateTreeData(root);
  }
}
} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_Renderer2DImpl_EntryChanges
