// Functions of Scaleform/render/Render_CacheEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "enums/Scaleform_Render.h"

// @f4 0x14244e4a0  Scaleform/render/Render_CacheEffect.cpp:556
namespace ns_Scaleform_Render_ViewMatrix3DEffect_Create {
// src: PC_PDB_2019 0x14244e4a0
// Scaleform::Render::ViewMatrix3DEffect::Create (Scaleform/Render/Render_CacheEffect.cpp): makes the cache
// effect of a 3D projection matrix state, allocated from the heap that holds the cache node.

namespace Scaleform
{
    // src: Scaleform SDK (AllocInfo)
    struct AllocInfo
    {
        AllocInfo(unsigned statId) : StatId(statId) {}

        unsigned StatId;
    };

    // src: Scaleform SDK (MemoryHeap; the overloaded virtuals sit in reverse order in the vtable)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void CreateArena();
        virtual void DestroyArena();
        virtual bool ArenaIsEmpty();
        virtual MemoryHeap* CreateHeap();
        virtual void SetLimitHandler();
        virtual void SetLimit();
        virtual void AddRef();
        virtual void Release();
        virtual void* Alloc(unsigned __int64 size, const AllocInfo* info);
        virtual void* Alloc(unsigned __int64 size, unsigned __int64 align, const AllocInfo* info);
        virtual void* Realloc(void* oldPtr, unsigned __int64 newSize);
        virtual void Free(void* ptr);
        virtual void* AllocAutoHeap(const void* thisPtr, unsigned __int64 size, const AllocInfo* info);
        virtual void* AllocAutoHeap(const void* thisPtr, unsigned __int64 size, unsigned __int64 align,
                                    const AllocInfo* info);
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

    // src: Scaleform SDK (Memory)
    class Memory
    {
    public:
        static void* AllocAutoHeap(const void* p, unsigned __int64 size, const AllocInfo& info)
        {
            return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info);
        }
    };

    // src: Scaleform SDK (MemAddressPtr: the address whose heap SF_HEAP_AUTO_NEW allocates from)
    struct MemAddressStub;
    typedef MemAddressStub* MemAddressPtr;

    // src: PC_PDB_2019 (NewOverrideBase<Stat>, reduced to its auto-heap operator new)
    template <int Stat>
    class NewOverrideBase
    {
    public:
        void* operator new(size_t size, MemAddressPtr addr) { return Memory::AllocAutoHeap(addr, size, AllocInfo(Stat)); }
        void operator delete(void* p, MemAddressPtr addr);
    };

    namespace Render
    {
        class TreeCacheNode;
        class State;
        class ViewMatrix3DState;

        // src: PC_PDB_2019 (Scaleform::Render::CacheEffect, reduced)
        class CacheEffect : public NewOverrideBase<71>
        {
        public:
            virtual ~CacheEffect();

            CacheEffect* pNext;              // 08
            unsigned long Length;            // 10
        };

        // src: PC_PDB_2019 (Scaleform::Render::BundleEntry, 64 bytes; its fields are not used here)
        class BundleEntry
        {
        public:
            char Storage[0x40];
        };

        // src: PC_PDB_2019 (Scaleform::Render::ViewMatrix3DEffect, reduced)
        class ViewMatrix3DEffect : public CacheEffect
        {
        public:
            ViewMatrix3DEffect(TreeCacheNode* node, const ViewMatrix3DState& state, CacheEffect* next);

            static CacheEffect* Create(TreeCacheNode* node, const State* stateArg, CacheEffect* next);

            BundleEntry StartEntry;   // 18
            BundleEntry EndEntry;     // 58
        };

        CacheEffect* ViewMatrix3DEffect::Create(TreeCacheNode* node, const State* stateArg, CacheEffect* next)
        {
            const ViewMatrix3DState* state = (const ViewMatrix3DState*)stateArg;
            return new ((MemAddressPtr)(void*)node) ViewMatrix3DEffect(node, *state, next);
        }
    }
}
}   // namespace ns_Scaleform_Render_ViewMatrix3DEffect_Create

// @f4 0x14244e520  Scaleform/render/Render_CacheEffect.cpp:595
namespace ns_Scaleform_Render_ProjectionMatrix3DEffect_Create {
// src: PC_PDB_2019 0x14244e520
// Scaleform::Render::ProjectionMatrix3DEffect::Create (Scaleform/Render/Render_CacheEffect.cpp): makes the cache
// effect of a 3D projection matrix state, allocated from the heap that holds the cache node.

namespace Scaleform
{
    // src: Scaleform SDK (AllocInfo)
    struct AllocInfo
    {
        AllocInfo(unsigned statId) : StatId(statId) {}

        unsigned StatId;
    };

    // src: Scaleform SDK (MemoryHeap; the overloaded virtuals sit in reverse order in the vtable)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void CreateArena();
        virtual void DestroyArena();
        virtual bool ArenaIsEmpty();
        virtual MemoryHeap* CreateHeap();
        virtual void SetLimitHandler();
        virtual void SetLimit();
        virtual void AddRef();
        virtual void Release();
        virtual void* Alloc(unsigned __int64 size, const AllocInfo* info);
        virtual void* Alloc(unsigned __int64 size, unsigned __int64 align, const AllocInfo* info);
        virtual void* Realloc(void* oldPtr, unsigned __int64 newSize);
        virtual void Free(void* ptr);
        virtual void* AllocAutoHeap(const void* thisPtr, unsigned __int64 size, const AllocInfo* info);
        virtual void* AllocAutoHeap(const void* thisPtr, unsigned __int64 size, unsigned __int64 align,
                                    const AllocInfo* info);
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

    // src: Scaleform SDK (Memory)
    class Memory
    {
    public:
        static void* AllocAutoHeap(const void* p, unsigned __int64 size, const AllocInfo& info)
        {
            return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info);
        }
    };

    // src: Scaleform SDK (MemAddressPtr: the address whose heap SF_HEAP_AUTO_NEW allocates from)
    struct MemAddressStub;
    typedef MemAddressStub* MemAddressPtr;

    // src: PC_PDB_2019 (NewOverrideBase<Stat>, reduced to its auto-heap operator new)
    template <int Stat>
    class NewOverrideBase
    {
    public:
        void* operator new(size_t size, MemAddressPtr addr) { return Memory::AllocAutoHeap(addr, size, AllocInfo(Stat)); }
        void operator delete(void* p, MemAddressPtr addr);
    };

    namespace Render
    {
        class TreeCacheNode;
        class State;
        class ProjectionMatrix3DState;

        // src: PC_PDB_2019 (Scaleform::Render::CacheEffect, reduced)
        class CacheEffect : public NewOverrideBase<71>
        {
        public:
            virtual ~CacheEffect();

            CacheEffect* pNext;              // 08
            unsigned long Length;            // 10
        };

        // src: PC_PDB_2019 (Scaleform::Render::BundleEntry, 64 bytes; its fields are not used here)
        class BundleEntry
        {
        public:
            char Storage[0x40];
        };

        // src: PC_PDB_2019 (Scaleform::Render::ProjectionMatrix3DEffect, reduced)
        class ProjectionMatrix3DEffect : public CacheEffect
        {
        public:
            ProjectionMatrix3DEffect(TreeCacheNode* node, const ProjectionMatrix3DState& state, CacheEffect* next);

            static CacheEffect* Create(TreeCacheNode* node, const State* stateArg, CacheEffect* next);

            BundleEntry StartEntry;   // 18
            BundleEntry EndEntry;     // 58
        };

        CacheEffect* ProjectionMatrix3DEffect::Create(TreeCacheNode* node, const State* stateArg, CacheEffect* next)
        {
            const ProjectionMatrix3DState* state = (const ProjectionMatrix3DState*)stateArg;
            return new ((MemAddressPtr)(void*)node) ProjectionMatrix3DEffect(node, *state, next);
        }
    }
}
}   // namespace ns_Scaleform_Render_ProjectionMatrix3DEffect_Create

// @f4 0x14244e5a0  Scaleform/render/Render_CacheEffect.cpp:634
namespace ns_Scaleform_Render_UserDataEffect_Create {
namespace Scaleform
{
	typedef size_t UPInt;

	struct AllocInfo
	{
		unsigned StatId;
		AllocInfo(unsigned statId = 0) : StatId(statId) {}
	};

	struct HeapDesc;
	class SysAllocPaged;

	// src: Scaleform 4 SDK (virtual function order)
	class MemoryHeap
	{
	public:
		class LimitHandler;

		virtual ~MemoryHeap();
		virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc);
		virtual void DestroyArena(UPInt arena);
		virtual bool ArenaIsEmpty(UPInt arena);
		virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc);
		virtual void SetLimitHandler(LimitHandler* handler);
		virtual void SetLimit(UPInt newLimit);
		virtual void AddRef();
		virtual void Release();
		virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
		virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0);
		virtual void* Realloc(void* oldPtr, UPInt newSize);
		virtual void Free(void* ptr);
		virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
		virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, UPInt align, const AllocInfo* info = 0);
	};

	extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

	class Memory
	{
	public:
		static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info = AllocInfo())
		{
			return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info);
		}
	};

	template <int Stat> class NewOverrideBase
	{
	public:
		static void* operator new(UPInt sz, void* pheapAddr) { return Memory::AllocAutoHeap(pheapAddr, sz, AllocInfo(Stat)); }
		static void operator delete(void*, void*) {}
		static void operator delete(void* p);
	};

	namespace Render
	{
		class TreeCacheNode;
		class State;
		class UserDataState;

		// Layout not modelled yet: a 0x40-byte render bundle entry.
		class BundleEntry
		{
			void* Data[8];
		};

		class CacheEffect : public NewOverrideBase<71>
		{
		public:
			virtual ~CacheEffect();

			CacheEffect* pNext;
			unsigned long Length;
		};

		class UserDataEffect : public CacheEffect
		{
		public:
			UserDataEffect(TreeCacheNode* node, const UserDataState& state, CacheEffect* next);

			static CacheEffect* Create(TreeCacheNode* node, const State* stateArg, CacheEffect* next);

			BundleEntry StartEntry;
			BundleEntry EndEntry;
		};

		// src: PC_PDB_2019 0x14244e5a0
		CacheEffect* UserDataEffect::Create(TreeCacheNode* node, const State* stateArg, CacheEffect* next)
		{
			const UserDataState& state = *(const UserDataState*)stateArg;
			return new (node) UserDataEffect(node, state, next);
		}
	}
}
}   // namespace ns_Scaleform_Render_UserDataEffect_Create

// @f4 0x14244e7f0  Scaleform/render/Render_CacheEffect.cpp:300
namespace ns_Scaleform_Render_BlendModeEffect_ctor {
bool IsInValueSet2_7_13_14(unsigned value);

namespace Scaleform {
namespace Render {
class TreeCacheNode;
class State;
class BundleEntryRange;
enum StateType : int;
enum BlendMode { BlendMode_End = 20, BlendMode_EndLayer = 21 };
enum SortKeyType { SortKey_BlendStart = 6, SortKey_BlendEnd = 7 };

namespace MatrixPoolImpl {
struct DataHeader {
    void* Pool;
    unsigned RefCount;
};

struct EntryHandle { DataHeader* pHeader; };
extern "C" EntryHandle Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle;

class HMatrix {
public:
    HMatrix(const HMatrix& other) : pHandle(other.pHandle) {
        if (pHandle != &Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle)
            ++pHandle->pHeader->RefCount;
    }
    ~HMatrix();

private:
    EntryHandle* pHandle;
};
}

class BlendState {
    const void* pInterface;
    BlendMode Mode;

public:
    BlendMode GetBlendMode() const { return Mode; }
};

class SortKeyInterface {
public:
    virtual ~SortKeyInterface();
    virtual void AddRef(const void*) const;
    virtual void Release(const void*) const;
};

class SortKey {
    const SortKeyInterface* pInterface;
    const void* pData;

public:
    SortKey(SortKeyType, BlendMode);
    SortKey(const SortKey& other) : pInterface(other.pInterface), pData(other.pData) {
        pInterface->AddRef(pData);
    }
    ~SortKey() { pInterface->Release(pData); }
};

class Bundle;
class BundleEntry {
    BundleEntry* pNextPattern;
    BundleEntry* pChain;
    unsigned short ChainHeight;
    unsigned short IndexHint;
    SortKey Key;
    Bundle* pBundle;
    bool Removed;
    TreeCacheNode* pSourceNode;

public:
    BundleEntry(TreeCacheNode* source, const SortKey& key)
        : pNextPattern(nullptr), pChain(nullptr), ChainHeight(0), IndexHint(0), Key(key),
          pBundle(nullptr), pSourceNode(source) { Removed = false; }
    ~BundleEntry();
};

class CacheEffect {
protected:
    struct VTable;
    CacheEffect(CacheEffect* next, const VTable* table) : pNext(next), Length(0) { pMethods = table; }

private:
    const VTable* pMethods;
    CacheEffect* pNext;
    unsigned Length;
};

class BlendModeEffect : public CacheEffect {
    static const VTable Scaleform_Render_BlendModeEffect_vftable;
    BundleEntry StartEntry;
    BundleEntry EndEntry;
    MatrixPoolImpl::HMatrix BoundsMatrix;

public:
    BlendModeEffect(TreeCacheNode*, const MatrixPoolImpl::HMatrix&, const BlendState&, CacheEffect*);
};

// src: PC_PDB_2019 0x14244e7f0
BlendModeEffect::BlendModeEffect(TreeCacheNode* node, const MatrixPoolImpl::HMatrix& m,
                                 const BlendState& state, CacheEffect* next)
    : CacheEffect(next, &Scaleform_Render_BlendModeEffect_vftable), StartEntry(node, SortKey(SortKey_BlendStart, state.GetBlendMode())),
      EndEntry(node, SortKey(SortKey_BlendEnd, IsInValueSet2_7_13_14(state.GetBlendMode())
                                                   ? BlendMode_EndLayer : BlendMode_End)),
      BoundsMatrix(m) {}
}
}
}   // namespace ns_Scaleform_Render_BlendModeEffect_ctor

// @f4 0x14244ee70  Scaleform/render/Render_CacheEffect.cpp:531
namespace ns_Scaleform_Render_ViewMatrix3DEffect_ctor {
// src: reasoned name unknown; kept as the placeholder.
// Sets up an object holding two entries (kinds 10 and 11), each keeping a counted reference made by Scaleform_Render_SortKey_ctor_Matrix3x4Ref.

class SortKeyInterface
{
public:
    virtual void v00();
    virtual void AddRef(void* handle);
    virtual void Release(void* handle);
};

// A counted reference: the manager that owns the handle, and the handle.
struct SortKey
{
    SortKey(const SortKey& other) : manager(other.manager), handle(other.handle)
    {
        manager->AddRef(handle);
    }
    ~SortKey() { manager->Release(handle); }

    SortKeyInterface* manager;
    void* handle;
};

struct ViewMatrix3DState
{
    void* unk00;
    void* unk08;
};

SortKey Scaleform_Render_SortKey_ctor_Matrix3x4Ref(uint32_t kind, void* source);

struct BundleEntry
{
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
    SortKey ref;
    void* unk28;
    uint8_t unk30;
    uint8_t unk31[7];
    void* owner;
};

inline void InitEntry(BundleEntry* entry, const SortKey& ref, void* owner)
{
    entry->unk00 = 0;
    entry->unk08 = 0;
    entry->unk10 = 0;
    entry->ref.manager = ref.manager;
    entry->ref.handle = ref.handle;
    entry->ref.manager->AddRef(entry->ref.handle);
    entry->unk28 = 0;
    entry->owner = owner;
    entry->unk30 = 0;
}

extern const uint8_t Scaleform_Render_ViewMatrix3DEffect_vftable[];   // the object's vtable

struct ViewMatrix3DEffect
{
    const void* vtbl;
    void* pNext;
    uint32_t unk10;
    uint32_t unk14;
    BundleEntry first;
    BundleEntry second;

    ViewMatrix3DEffect* Scaleform_Render_ViewMatrix3DEffect_ctor(void* owner, ViewMatrix3DState* source, void* context);
};

ViewMatrix3DEffect* ViewMatrix3DEffect::Scaleform_Render_ViewMatrix3DEffect_ctor(void* node, ViewMatrix3DState* state, void* next)
{
    pNext = next;
    vtbl = Scaleform_Render_ViewMatrix3DEffect_vftable;
    unk10 = 0;
    InitEntry(&first, Scaleform_Render_SortKey_ctor_Matrix3x4Ref(10, state->unk08), node);
    InitEntry(&second, Scaleform_Render_SortKey_ctor_Matrix3x4Ref(Scaleform::Render::SortKey_ViewMatrix3DEnd, 0), node);
    return this;
}
}   // namespace ns_Scaleform_Render_ViewMatrix3DEffect_ctor

// @f4 0x14244ef50
#pragma push_macro("SF_NOVTABLE")
namespace ns_Scaleform_Render_BlendModeEffect_dtor {
#define SF_NOVTABLE __declspec(novtable)

// Scaleform::Render::CacheEffect vftable (unnamed in the symbol map)
extern const void* const Scaleform_Render_CacheEffect_vftable[];

namespace Scaleform
{
    class RefCountNTSImpl
    {
    public:
        void AddRef() const { RefCount++; }
        void Release() const;

        void* vfptr;
        mutable int RefCount;
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr(C* p) : pObject(p)
        {
            if (p)
                p->AddRef();
        }
        Ptr(const Ptr<C>& src)
        {
            if (src.pObject)
                src.pObject->AddRef();
            pObject = src.pObject;
        }
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        C* operator->() const { return pObject; }
        operator C*() const { return pObject; }

        C* pObject;
    };

    template <class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    namespace Render
    {
        class BundleEntry;

        class Bundle : public RefCountNTSImpl
        {
        public:
            void RemoveEntry(BundleEntry* entry);
        };

        // stand-in: only the data release (slot 2) is reached here
        class SortKeyInterface
        {
        public:
            virtual void vf00();
            virtual void vf08();
            virtual void Release(void* data);
        };

        class SortKey
        {
        public:
            ~SortKey() { pImpl->Release(pData); }

            SortKeyInterface* pImpl;
            void* pData;
        };

        class BundleEntry
        {
        public:
            ~BundleEntry()
            {
                if (pBundle)
                {
                    Ptr<Bundle> bundle = pBundle;
                    bundle->RemoveEntry(this);
                }
            }

            BundleEntry* pNextPattern;
            BundleEntry* pChain;
            unsigned ChainHeight;
            SortKey Key;
            Ptr<Bundle> pBundle;
            void* unk30;
            void* unk38;
        };

        class MatrixPoolImpl
        {
        public:
            class DataHeader
            {
            public:
                void Release();
            };

            struct HMatrixHandle
            {
                DataHeader* pHeader;
            };

            class HMatrix
            {
            public:
                ~HMatrix()
                {
                    if (pHandle != &GetNullHandle())
                        pHandle->pHeader->Release();
                }

                static HMatrixHandle& GetNullHandle();

                HMatrixHandle* pHandle;
            };
        };

        // stand-in for CacheEffect: its vftable is unnamed, so it is stored here by hand
        class SF_NOVTABLE CacheEffect
        {
        public:
            virtual ~CacheEffect() { *reinterpret_cast<const void* const**>(this) = Scaleform_Render_CacheEffect_vftable; }

            int RefCount;
            void* unk10;
        };

        class SF_NOVTABLE BlendModeEffect : public CacheEffect
        {
        public:
            virtual ~BlendModeEffect();

            BundleEntry StartEntry;
            BundleEntry EndEntry;
            MatrixPoolImpl::HMatrix BoundsMatrix;
        };
    }
}

// Scaleform::Render::MatrixPoolImpl::HMatrix::NullHandle
extern Scaleform::Render::MatrixPoolImpl::HMatrixHandle Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle;

namespace Scaleform
{
    namespace Render
    {
        inline MatrixPoolImpl::HMatrixHandle& MatrixPoolImpl::HMatrix::GetNullHandle()
        {
            return Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle;
        }

        // src: PC_PDB_2019 0x14244ef50
        BlendModeEffect::~BlendModeEffect()
        {
        }
    }
}
}   // namespace ns_Scaleform_Render_BlendModeEffect_dtor
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x14244f070
#pragma push_macro("SF_NOVTABLE")
namespace ns_Scaleform_Render_FilterEffect_dtor {
#define SF_NOVTABLE __declspec(novtable)

// Scaleform::Render::CacheEffect vftable (unnamed in the symbol map)
extern const void* const Scaleform_Render_CacheEffect_vftable[];

namespace Scaleform
{
    class RefCountNTSImpl
    {
    public:
        void AddRef() const { RefCount++; }
        void Release() const;

        void* vfptr;
        mutable int RefCount;
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr(C* p) : pObject(p)
        {
            if (p)
                p->AddRef();
        }
        Ptr(const Ptr<C>& src)
        {
            if (src.pObject)
                src.pObject->AddRef();
            pObject = src.pObject;
        }
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        C* operator->() const { return pObject; }
        operator C*() const { return pObject; }

        C* pObject;
    };

    template <class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    namespace Render
    {
        class BundleEntry;

        class Bundle : public RefCountNTSImpl
        {
        public:
            void RemoveEntry(BundleEntry* entry);
        };

        // stand-in: only the data release (slot 2) is reached here
        class SortKeyInterface
        {
        public:
            virtual void vf00();
            virtual void vf08();
            virtual void Release(void* data);
        };

        class SortKey
        {
        public:
            ~SortKey() { pImpl->Release(pData); }

            SortKeyInterface* pImpl;
            void* pData;
        };

        class BundleEntry
        {
        public:
            ~BundleEntry()
            {
                if (pBundle)
                {
                    Ptr<Bundle> bundle = pBundle;
                    bundle->RemoveEntry(this);
                }
            }

            BundleEntry* pNextPattern;
            BundleEntry* pChain;
            unsigned ChainHeight;
            SortKey Key;
            Ptr<Bundle> pBundle;
            void* unk30;
            void* unk38;
        };

        class MatrixPoolImpl
        {
        public:
            class DataHeader
            {
            public:
                void Release();
            };

            struct HMatrixHandle
            {
                DataHeader* pHeader;
            };

            class HMatrix
            {
            public:
                ~HMatrix()
                {
                    if (pHandle != &GetNullHandle())
                        pHandle->pHeader->Release();
                }

                static HMatrixHandle& GetNullHandle();

                HMatrixHandle* pHandle;
            };
        };

        // stand-in for CacheEffect: its vftable is unnamed, so it is stored here by hand
        class SF_NOVTABLE CacheEffect
        {
        public:
            virtual ~CacheEffect() { *reinterpret_cast<const void* const**>(this) = Scaleform_Render_CacheEffect_vftable; }

            int RefCount;
            void* unk10;
        };

        class SF_NOVTABLE FilterEffect : public CacheEffect
        {
        public:
            virtual ~FilterEffect();

            bool Contributing;
            BundleEntry StartEntry;
            BundleEntry EndEntry;
            MatrixPoolImpl::HMatrix BoundsMatrix;
        };
    }
}

// Scaleform::Render::MatrixPoolImpl::HMatrix::NullHandle
extern Scaleform::Render::MatrixPoolImpl::HMatrixHandle Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle;

namespace Scaleform
{
    namespace Render
    {
        inline MatrixPoolImpl::HMatrixHandle& MatrixPoolImpl::HMatrix::GetNullHandle()
        {
            return Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle;
        }

        // src: PC_PDB_2019 0x14244f070
        FilterEffect::~FilterEffect()
        {
        }
    }
}
}   // namespace ns_Scaleform_Render_FilterEffect_dtor
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x14244f150
#pragma push_macro("SF_NOVTABLE")
namespace ns_Scaleform_Render_MaskEffect_dtor {
#define SF_NOVTABLE __declspec(novtable)

// Scaleform::Render::CacheEffect vftable (unnamed in the symbol map)
extern const void* const Scaleform_Render_CacheEffect_vftable[];

namespace Scaleform
{
    class RefCountNTSImpl
    {
    public:
        void AddRef() const { RefCount++; }
        void Release() const;

        void* vfptr;
        mutable int RefCount;
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr(C* p) : pObject(p)
        {
            if (p)
                p->AddRef();
        }
        Ptr(const Ptr<C>& src)
        {
            if (src.pObject)
                src.pObject->AddRef();
            pObject = src.pObject;
        }
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        C* operator->() const { return pObject; }
        operator C*() const { return pObject; }

        C* pObject;
    };

    template <class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    namespace Render
    {
        class BundleEntry;

        class Bundle : public RefCountNTSImpl
        {
        public:
            void RemoveEntry(BundleEntry* entry);
        };

        // stand-in: only the data release (slot 2) is reached here
        class SortKeyInterface
        {
        public:
            virtual void vf00();
            virtual void vf08();
            virtual void Release(void* data);
        };

        class SortKey
        {
        public:
            ~SortKey() { pImpl->Release(pData); }

            SortKeyInterface* pImpl;
            void* pData;
        };

        class BundleEntry
        {
        public:
            ~BundleEntry()
            {
                if (pBundle)
                {
                    Ptr<Bundle> bundle = pBundle;
                    bundle->RemoveEntry(this);
                }
            }

            BundleEntry* pNextPattern;
            BundleEntry* pChain;
            unsigned ChainHeight;
            SortKey Key;
            Ptr<Bundle> pBundle;
            void* unk30;
            void* unk38;
        };

        class MatrixPoolImpl
        {
        public:
            class DataHeader
            {
            public:
                void Release();
            };

            struct HMatrixHandle
            {
                DataHeader* pHeader;
            };

            class HMatrix
            {
            public:
                ~HMatrix()
                {
                    if (pHandle != &GetNullHandle())
                        pHandle->pHeader->Release();
                }

                static HMatrixHandle& GetNullHandle();

                HMatrixHandle* pHandle;
            };
        };

        // stand-in for CacheEffect: its vftable is unnamed, so it is stored here by hand
        class SF_NOVTABLE CacheEffect
        {
        public:
            virtual ~CacheEffect() { *reinterpret_cast<const void* const**>(this) = Scaleform_Render_CacheEffect_vftable; }

            int RefCount;
            void* unk10;
        };

        enum MaskEffectState
        {
            MES_None,
            MES_Clipped,
            MES_Culled
        };

        class SF_NOVTABLE MaskEffect : public CacheEffect
        {
        public:
            virtual ~MaskEffect();

            BundleEntry StartEntry;
            BundleEntry EndEntry;
            BundleEntry PopEntry;
            MaskEffectState MES;
            MatrixPoolImpl::HMatrix BoundsMatrix;
        };
    }
}

// Scaleform::Render::MatrixPoolImpl::HMatrix::NullHandle
extern Scaleform::Render::MatrixPoolImpl::HMatrixHandle Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle;

namespace Scaleform
{
    namespace Render
    {
        inline MatrixPoolImpl::HMatrixHandle& MatrixPoolImpl::HMatrix::GetNullHandle()
        {
            return Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle;
        }

        // src: PC_PDB_2019 0x14244f150
        MaskEffect::~MaskEffect()
        {
        }
    }
}
}   // namespace ns_Scaleform_Render_MaskEffect_dtor
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x14244f280
namespace ns_Scaleform_Render_ProjectionMatrix3DEffect_dtor {
struct Bundle {
    uint8_t unk00[8];
    int32_t refCount;
};

void Scaleform_RefCountNTSImpl_Release(Bundle* object);
void Scaleform_Render_Bundle_RemoveEntry(Bundle* object, void* target);

struct Ref {
    Bundle* object;

    Ref(Bundle* const& source)
    {
        if (source != 0)
            ++source->refCount;
        object = source;
    }
    ~Ref()
    {
        if (object != 0)
            Scaleform_RefCountNTSImpl_Release(object);
    }
};

struct SortKeyInterface {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* handle);
};

struct BundleEntry {
    uint8_t unk00[0x18];
    SortKeyInterface* releaser;     // 0x18
    void* handle;                     // 0x20
    Bundle* held;          // 0x28
    uint8_t unk30[0x10];

    void Destroy()
    {
        if (held != 0) {
            Ref temp(held);
            Scaleform_Render_Bundle_RemoveEntry(temp.object, this);
        }
        if (held != 0)
            Scaleform_RefCountNTSImpl_Release(held);
        releaser->unk10(handle);
    }
};

struct ProjectionMatrix3DEffect {
    const void* vtable;               // 0x00
    uint8_t unk08[0x10];
    BundleEntry slotA;             // 0x18
    BundleEntry slotB;             // 0x58
};

extern const void* Scaleform_Render_CacheEffect_vftable;

void Scaleform_Render_ProjectionMatrix3DEffect_dtor(ProjectionMatrix3DEffect* self)
{
    self->slotB.Destroy();
    self->slotA.Destroy();
    self->vtable = &Scaleform_Render_CacheEffect_vftable;
}
}   // namespace ns_Scaleform_Render_ProjectionMatrix3DEffect_dtor

// @f4 0x14244f340
namespace ns_Scaleform_Render_UserDataEffect_dtor {
struct Counted;

struct Bundle {
    uint8_t unk00[8];
    int32_t refCount;
};
void Scaleform_RefCountNTSImpl_Release(Counted*);
void Scaleform_Render_Bundle_RemoveEntry(Counted*,void*);

struct Ref {
    Bundle* object;

    Ref(Bundle* const& source)
    {
        if (source != 0)
            ++source->refCount;
        object = source;
    }
    ~Ref()
    {
        if (object != 0)
            Scaleform_RefCountNTSImpl_Release((Counted*)object);
    }
};

struct SortKeyInterface {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* handle);
};

struct BundleEntry {
    uint8_t unk00[0x18];
    SortKeyInterface* releaser;     // 0x18
    void* handle;                     // 0x20
    Bundle* held;          // 0x28
    uint8_t unk30[0x10];

    void Destroy()
    {
        if (held != 0) {
            Ref temp(held);
            Scaleform_Render_Bundle_RemoveEntry((Counted*)temp.object, this);
        }
        if (held != 0)
            Scaleform_RefCountNTSImpl_Release((Counted*)held);
        releaser->unk10(handle);
    }
};

struct UserDataEffect {
    const void* vtable;               // 0x00
    uint8_t unk08[0x10];
    BundleEntry slotA;             // 0x18
    BundleEntry slotB;             // 0x58
};

extern const void* Scaleform_Render_CacheEffect_vftable;

void Scaleform_Render_UserDataEffect_dtor(UserDataEffect* self)
{
    self->slotB.Destroy();
    self->slotA.Destroy();
    self->vtable = &Scaleform_Render_CacheEffect_vftable;
}
}   // namespace ns_Scaleform_Render_UserDataEffect_dtor

// @f4 0x14244f400
namespace ns_Scaleform_Render_ViewMatrix3DEffect_dtor {
struct Counted;

struct Bundle {
    uint8_t unk00[8];
    int32_t refCount;
};
void Scaleform_RefCountNTSImpl_Release(Counted*);
void Scaleform_Render_Bundle_RemoveEntry(Counted*,void*);

struct Ref {
    Bundle* object;

    Ref(Bundle* const& source)
    {
        if (source != 0)
            ++source->refCount;
        object = source;
    }
    ~Ref()
    {
        if (object != 0)
            Scaleform_RefCountNTSImpl_Release((Counted*)object);
    }
};

struct SortKeyInterface {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* handle);
};

struct BundleEntry {
    uint8_t unk00[0x18];
    SortKeyInterface* releaser;     // 0x18
    void* handle;                     // 0x20
    Bundle* held;          // 0x28
    uint8_t unk30[0x10];

    void Destroy()
    {
        if (held != 0) {
            Ref temp(held);
            Scaleform_Render_Bundle_RemoveEntry((Counted*)temp.object, this);
        }
        if (held != 0)
            Scaleform_RefCountNTSImpl_Release((Counted*)held);
        releaser->unk10(handle);
    }
};

struct ViewMatrix3DEffect {
    const void* vtable;               // 0x00
    uint8_t unk08[0x10];
    BundleEntry slotA;             // 0x18
    BundleEntry slotB;             // 0x58
};

extern const void* Scaleform_Render_CacheEffect_vftable;

void Scaleform_Render_ViewMatrix3DEffect_dtor(ViewMatrix3DEffect* self)
{
    self->slotB.Destroy();
    self->slotA.Destroy();
    self->vtable = &Scaleform_Render_CacheEffect_vftable;
}
}   // namespace ns_Scaleform_Render_ViewMatrix3DEffect_dtor

// @f4 0x14244fbe0  Scaleform/render/Render_CacheEffect.cpp:318
namespace ns_Scaleform_Render_BlendModeEffect_Update {
// src: Scaleform GFx 4.3.28, Src/Render/Render_CacheEffect.cpp, BlendModeEffect::Update
// src: Scaleform GFx 4.3.28, Src/Render/Render_Bundle.h (SortKey, BundleEntry::ClearBundle)
// src: PC_PDB_2019 0x14244fbe0

typedef unsigned int UInt32;
typedef unsigned short UInt16;

bool IsInValueSet2_7_13_14(unsigned);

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
    Ptr(C* pobj)
    {
        if (pobj) pobj->AddRef();
        pObject = pobj;
    }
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

namespace Render {

enum SortKeyType { SortKey_None, SortKey_BlendModeStart = 6, SortKey_BlendModeEnd };
enum BlendMode { Blend_Count = 20, Blend_Invalid };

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

class Bundle : public RefCountNTSImpl
{
public:
    void RemoveEntry(BundleEntry* entry);
};

class TreeCacheNode;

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
    SortKey(SortKeyType blendKeyType, BlendMode mode);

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

class State
{
public:
    virtual ~State();
    unsigned Type;
};

class BlendState : public State
{
public:
    BlendMode GetBlendMode() const { return (BlendMode)Type; }
    static bool IsTargetAllocationNeededForBlendMode(BlendMode mode)
    {
        return IsInValueSet2_7_13_14(mode);
    }
};

class CacheEffect
{
public:
    virtual ~CacheEffect();
    virtual bool Update(const State* stateArg) = 0;
protected:
    CacheEffect* pNext;
    UInt32       Length;
};

class BlendModeEffect : public CacheEffect
{
public:
    virtual bool Update(const State* stateArg);
private:
    BundleEntry StartEntry;
    BundleEntry EndEntry;
};

bool BlendModeEffect::Update(const State* stateArg)
{
    BlendState* state = (BlendState*)stateArg;

    bool targetNeeded = BlendState::IsTargetAllocationNeededForBlendMode(state->GetBlendMode());

    StartEntry.ClearBundle();
    EndEntry.ClearBundle();

    StartEntry.Key = SortKey(SortKey_BlendModeStart, state->GetBlendMode());
    EndEntry.Key = SortKey(SortKey_BlendModeEnd, targetNeeded ? Blend_Invalid : Blend_Count);
    return true;
}

}}
}   // namespace ns_Scaleform_Render_BlendModeEffect_Update

// @f4 0x14244fd60  Scaleform/render/Render_CacheEffect.cpp:459
namespace ns_Scaleform_Render_FilterEffect_Update {
// src: Scaleform GFx 4.3.28, Src/Render/Render_CacheEffect.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14244fd60
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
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
class AllocatorBaseLH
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
protected:
    mutable int    RefCount;
public:
     virtual ~RefCountNTSImplCore();
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
public:
    inline void    AddRef() const { RefCount++; }
     void    Release() const;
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
public:
    inline Ptr(const Ptr<C> &src)
    {
        if (src.pObject) src.pObject->AddRef();
        pObject = src.pObject;
    }
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    inline void    Clear()
    {
        if (pObject) pObject->Release();
        pObject = 0;
    }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform {
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
}}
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
class TreeCacheNode;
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
class FilterSet;
class FilterState : public State
{
public:
    const FilterSet* GetFilters() const;
};
}}
namespace Scaleform { namespace Render {
enum SortKeyType
{
    SortKey_None,
    SortKey_PrimitiveFill,
    SortKey_MeshProvider,
    SortKey_Text,
    SortKey_MaskStart,
    SortKey_MaskEnd,
    SortKey_BlendModeStart,
    SortKey_BlendModeEnd,
    SortKey_FilterStart,
    SortKey_FilterEnd,
    SortKey_ViewMatrix3DStart,
    SortKey_ViewMatrix3DEnd,
    SortKey_ProjectionMatrix3DStart,
    SortKey_ProjectionMatrix3DEnd,
    SortKey_UserDataStart,
    SortKey_UserDataEnd,
};
typedef void* SortKeyData;
struct SortKeyInterface
{
    virtual ~SortKeyInterface() ;
    virtual void AddRef(SortKeyData) ;
    virtual void Release(SortKeyData) ;
};
class SortKey
{
protected:
    SortKeyInterface* pImpl;
    SortKeyData       Data;
    void          addRef() const  { pImpl->AddRef(Data); }
    void          release() const { pImpl->Release(Data); }
public:
    ~SortKey() { release(); }
    SortKey(SortKeyType filterKeyType, const FilterSet* filters);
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
    friend class Bundle;
private:
    BundleEntry*  pNextPattern;
public:
    BundleEntry*  pChain;
    UInt16        ChainHeight;
    UInt16        IndexHint;
    SortKey       Key;
    Ptr<Bundle>   pBundle;
    bool          Removed;
    inline void    ClearBundle();
    TreeCacheNode* pSourceNode;
private:
    inline void  clearBundlePtr();
};
class Bundle : public RefCountBaseNTS<Bundle, StatRender_RenderPipeline_Mem>
{
public:
    void RemoveEntry(BundleEntry* entry);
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
inline void  BundleEntry::clearBundlePtr()
{
    pBundle.Clear(); IndexHint = 0;
}
}}
namespace Scaleform { namespace Render {
class CacheEffect : public NewOverrideBase<StatRender_TreeCache_Mem>
{
protected:
    CacheEffect* pNext;
    UInt32       Length;
};
class FilterEffect : public CacheEffect
{
public:
    bool                    Contributing;
    BundleEntry             StartEntry, EndEntry;
    virtual bool           Update(const State*);
};
}}
namespace Scaleform { namespace Render {
bool FilterEffect::Update(const State* stateArg)
{
    FilterState* state = (FilterState*)stateArg;
    StartEntry.ClearBundle();
    EndEntry.ClearBundle();
    StartEntry.Key = SortKey(SortKey_FilterStart, state->GetFilters());
    EndEntry.Key = SortKey(SortKey_FilterEnd, (const FilterSet*)0);
    return true;
}
}}
}   // namespace ns_Scaleform_Render_FilterEffect_Update

// @f4 0x1424500a0  Scaleform/render/Render_CacheEffect.cpp:574
namespace ns_Scaleform_Render_ProjectionMatrix3DEffect_Update {
// src: Scaleform GFx 4.3.28, Src/Render/Render_CacheEffect.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1424500a0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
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
class AllocatorBaseLH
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
class RefCountImplCore
{
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
protected:
    mutable int    RefCount;
public:
     virtual ~RefCountNTSImplCore();
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
public:
    inline void    AddRef() const { RefCount++; }
     void    Release() const;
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
public:
    inline Ptr(const Ptr<C> &src)
    {
        if (src.pObject) src.pObject->AddRef();
        pObject = src.pObject;
    }
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    inline void    Clear()
    {
        if (pObject) pObject->Release();
        pObject = 0;
    }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform {
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
}}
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
    template <typename T>
    class Matrix3x4Data
    {
    };
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix4x4Data
{
};
template <typename T>
class Matrix4x4 : public Matrix4x4Data<T>
{
};
template <typename T>
class Matrix4x4Ref: public Matrix4x4<T>, public RefCountBase<Matrix4x4<T>, Stat_Default_Mem>
{
};
typedef Matrix4x4<float>    Matrix4F;
typedef Matrix4x4Ref<float> Matrix4FRef;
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
    class Interface_RefCountImpl : public Interface
    {
    };
protected:
    struct ArrayData
    {
    };
    union {
        Interface* pInterface;
        UPInt      ArraySize;
    };
    union {
        void*      pData;
        UPInt      DataValue;
        ArrayData* pArray;
    };
};
class State : public StateData
{
public:
    void*      GetData() const      { return pData; }
};
}}
namespace Scaleform { namespace Render {
class ProjectionMatrix3DState : public State
{
public:
    const Matrix4FRef *GetProjectionMatrix3D() const    { return (Matrix4FRef*)(RefCountBase<Matrix4F, Stat_Default_Mem>*)GetData(); }
};
}}
namespace Scaleform { namespace Render {
enum SortKeyType
{
    SortKey_None,
    SortKey_PrimitiveFill,
    SortKey_MeshProvider,
    SortKey_Text,
    SortKey_MaskStart,
    SortKey_MaskEnd,
    SortKey_BlendModeStart,
    SortKey_BlendModeEnd,
    SortKey_FilterStart,
    SortKey_FilterEnd,
    SortKey_ViewMatrix3DStart,
    SortKey_ViewMatrix3DEnd,
    SortKey_ProjectionMatrix3DStart,
    SortKey_ProjectionMatrix3DEnd,
    SortKey_UserDataStart,
    SortKey_UserDataEnd,
};
typedef void* SortKeyData;
struct SortKeyInterface
{
    virtual ~SortKeyInterface() ;
    virtual void AddRef(SortKeyData) ;
    virtual void Release(SortKeyData) ;
};
class SortKey
{
protected:
    SortKeyInterface* pImpl;
    SortKeyData       Data;
    void          addRef() const  { pImpl->AddRef(Data); }
    void          release() const { pImpl->Release(Data); }
public:
    ~SortKey() { release(); }
    SortKey(SortKeyType projKeyType, const Matrix4FRef* projMatrix);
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
    friend class Bundle;
private:
    BundleEntry*  pNextPattern;
public:
    BundleEntry*  pChain;
    UInt16        ChainHeight;
    UInt16        IndexHint;
    SortKey       Key;
    Ptr<Bundle>   pBundle;
    inline void    ClearBundle();
private:
    inline void  clearBundlePtr();
};
class Bundle : public RefCountBaseNTS<Bundle, StatRender_RenderPipeline_Mem>
{
public:
    void RemoveEntry(BundleEntry* entry);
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
inline void  BundleEntry::clearBundlePtr()
{
    pBundle.Clear(); IndexHint = 0;
}
}}
namespace Scaleform { namespace Render {
class CacheEffect : public NewOverrideBase<StatRender_TreeCache_Mem>
{
protected:
    CacheEffect* pNext;
    UInt32       Length;
};
class ProjectionMatrix3DEffect : public CacheEffect
{
public:
    BundleEntry             StartEntry, EndEntry;
    virtual bool            Update(const State*);
};
}}
namespace Scaleform { namespace Render {
bool ProjectionMatrix3DEffect::Update(const State* stateArg)
{
    ProjectionMatrix3DState* state = (ProjectionMatrix3DState*)stateArg;
    StartEntry.ClearBundle();
    StartEntry.Key = SortKey(SortKey_ProjectionMatrix3DStart, state->GetProjectionMatrix3D());
    return true;
}
}}
}   // namespace ns_Scaleform_Render_ProjectionMatrix3DEffect_Update

// @f4 0x142450170  Scaleform/render/Render_CacheEffect.cpp:613
#pragma push_macro("SF_NOVTABLE")
namespace ns_Scaleform_Render_UserDataEffect_Update {
#define SF_NOVTABLE __declspec(novtable)

// Scaleform::Render::CacheEffect vftable (unnamed in the symbol map)
extern const void* const Scaleform_Render_CacheEffect_vftable[];

namespace Scaleform
{
    class RefCountNTSImpl
    {
    public:
        void AddRef() const { RefCount++; }
        void Release() const;

        void* vfptr;
        mutable int RefCount;
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr(C* p) : pObject(p)
        {
            if (p)
                p->AddRef();
        }
        Ptr(const Ptr<C>& src)
        {
            if (src.pObject)
                src.pObject->AddRef();
            pObject = src.pObject;
        }
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        Ptr& operator=(C* p)
        {
            if (p)
                p->AddRef();
            if (pObject)
                pObject->Release();
            pObject = p;
            return *this;
        }

        C* operator->() const { return pObject; }
        operator C*() const { return pObject; }

        C* pObject;
    };

    template <class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    namespace Render
    {
        class BundleEntry;

        class Bundle : public RefCountNTSImpl
        {
        public:
            void RemoveEntry(BundleEntry* entry);
        };

        // stand-in: only the data release (slot 2) is reached here
        class SortKeyInterface
        {
        public:
            virtual void vf00();
            virtual void AddRef(void* data);
            virtual void Release(void* data);
        };

        enum SortKeyType
        {
            SortKey_UserData = 14
        };

        class UserDataState
        {
        public:
            struct Data;
        };

        class SortKey
        {
        public:
            SortKey(SortKeyType type, UserDataState::Data* data);
            ~SortKey() { pImpl->Release(pData); }

            SortKey& operator=(const SortKey& src)
            {
                src.pImpl->AddRef(src.pData);
                pImpl->Release(pData);
                pImpl = src.pImpl;
                pData = src.pData;
                return *this;
            }

            SortKeyInterface* pImpl;
            void* pData;
        };

        class BundleEntry
        {
        public:
            ~BundleEntry()
            {
                if (pBundle)
                {
                    Ptr<Bundle> bundle = pBundle;
                    bundle->RemoveEntry(this);
                }
            }

            void ClearBundle()
            {
                if (pBundle)
                {
                    Ptr<Bundle> bundle = pBundle;
                    bundle->RemoveEntry(this);
                }
                pBundle = 0;
                Removed = 0;
            }

            BundleEntry* pNextPattern;
            BundleEntry* pChain;
            unsigned short ChainHeight;
            unsigned short Removed;
            SortKey Key;
            Ptr<Bundle> pBundle;
            void* unk30;
            void* unk38;
        };

        class MatrixPoolImpl
        {
        public:
            class DataHeader
            {
            public:
                void Release();
            };

            struct HMatrixHandle
            {
                DataHeader* pHeader;
            };

            class HMatrix
            {
            public:
                ~HMatrix()
                {
                    if (pHandle != &GetNullHandle())
                        pHandle->pHeader->Release();
                }

                static HMatrixHandle& GetNullHandle();

                HMatrixHandle* pHandle;
            };
        };

        // stand-in for CacheEffect: its vftable is unnamed, so it is stored here by hand
        class SF_NOVTABLE CacheEffect
        {
        public:
            virtual ~CacheEffect() { *reinterpret_cast<const void* const**>(this) = Scaleform_Render_CacheEffect_vftable; }

            int RefCount;
            void* unk10;
        };

        class StateData
        {
        public:
            class Interface;

            Interface* pInterface;
            void* pData;
        };

        class State : public StateData
        {
        public:
            void* GetData() const { return pData; }
        };

        class SF_NOVTABLE UserDataEffect : public CacheEffect
        {
        public:
            virtual bool Update(const State* stateArg);

            BundleEntry StartEntry;
            BundleEntry EndEntry;
        };
    }
}

// Scaleform::Render::MatrixPoolImpl::HMatrix::NullHandle
extern Scaleform::Render::MatrixPoolImpl::HMatrixHandle Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle;

namespace Scaleform
{
    namespace Render
    {
        inline MatrixPoolImpl::HMatrixHandle& MatrixPoolImpl::HMatrix::GetNullHandle()
        {
            return Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle;
        }

        // src: PC_PDB_2019 0x142450170
        bool UserDataEffect::Update(const State* stateArg)
        {
            StartEntry.ClearBundle();
            StartEntry.Key = SortKey(SortKey_UserData, (UserDataState::Data*)stateArg->GetData());
            return true;
        }
    }
}
}   // namespace ns_Scaleform_Render_UserDataEffect_Update
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x142450240  Scaleform/render/Render_CacheEffect.cpp:535
namespace ns_Scaleform_Render_ViewMatrix3DEffect_Update {
namespace Scaleform {
class RefCountNTSImpl {
    void* methods;
    mutable unsigned RefCount;

public:
    void AddRef() const { ++RefCount; }
    void Release() const;
};

template<class T> class Ptr {
    T* pObject;

public:
    Ptr(const Ptr& other)
    {
        if (other.pObject)
            other.pObject->AddRef();
        pObject = other.pObject;
    }
    ~Ptr() { if (pObject) pObject->Release(); }
    T* operator->() const { return pObject; }
    operator bool() const { return pObject != nullptr; }
    void Clear()
    {
        if (pObject)
            pObject->Release();
        pObject = nullptr;
    }
};

namespace Render {
template<class T> class Matrix3x4Ref;
class State {
    const void* pInterface;

protected:
    const Matrix3x4Ref<float>* pMatrix;
};

class ViewMatrix3DState : public State {
public:
    const Matrix3x4Ref<float>* GetViewMatrix() const { return pMatrix; }
};

class SortKeyInterface {
public:
    virtual ~SortKeyInterface();
    virtual void AddRef(const void* data) const;
    virtual void Release(const void* data) const;
};

enum SortKeyType { SortKey_ViewMatrix3D = 10 };

class SortKey {
    const SortKeyInterface* pInterface;
    const void* pData;

public:
    SortKey(SortKeyType type, const Matrix3x4Ref<float>* matrix);
    ~SortKey() { pInterface->Release(pData); }
    SortKey& operator=(const SortKey& other)
    {
        other.pInterface->AddRef(other.pData);
        pInterface->Release(pData);
        pInterface = other.pInterface;
        pData = other.pData;
        return *this;
    }
};

class BundleEntry;
class Bundle : public RefCountNTSImpl {
public:
    void RemoveEntry(BundleEntry* entry);
};

class BundleEntry {
    BundleEntry* pNextPattern;
    BundleEntry* pChain;
    unsigned short ChainHeight;
    unsigned short BundleIndex;
    SortKey Key;
    Ptr<Bundle> pBundle;

public:
    void ClearBundle()
    {
        if (pBundle) {
            Ptr<Bundle> bundle(pBundle);
            bundle->RemoveEntry(this);
        }
        pBundle.Clear();
        BundleIndex = 0;
    }
    void SetKey(const SortKey& key) { Key = key; }
};

class CacheEffect {
    unsigned char effectState[0x10];

public:
    virtual bool Update(const State*) = 0;
};

class ViewMatrix3DEffect : public CacheEffect {
    BundleEntry StartEntry;

public:
    virtual bool Update(const State* state);
};

// src: PC_PDB_2019 0x142450240
bool ViewMatrix3DEffect::Update(const State* stateArg)
{
    StartEntry.ClearBundle();
    StartEntry.SetKey(SortKey(SortKey_ViewMatrix3D, static_cast<const ViewMatrix3DState*>(stateArg)->GetViewMatrix()));
    return true;
}
}}
}   // namespace ns_Scaleform_Render_ViewMatrix3DEffect_Update
