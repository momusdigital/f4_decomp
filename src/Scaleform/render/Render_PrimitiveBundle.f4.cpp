// Functions of Scaleform/render/Render_PrimitiveBundle in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1423982c0  Scaleform/render/Render_PrimitiveBundle.cpp:280
namespace ns_Scaleform_Render_ProjectionMatrix3DBundle_ctor {
// src: Scaleform GFx 4.3.28, Src/Render/Render_PrimitiveBundle.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: volatile is copied from the library's own declaration: RefCount (Kernel/SF_RefCount.h:70).
// src: PC_PDB_2019 0x1423982c0
extern "C" void* memcpy(void* dst, const void* src, size_t count);
extern "C" void* memset(void* dst, int value, size_t count);
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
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
protected:
    volatile int    RefCount;
public:
    inline RefCountImplCore() : RefCount(1) { }
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
protected:
    mutable int    RefCount;
public:
    inline RefCountNTSImplCore() : RefCount(1) { }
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
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
private:
    UPInt Capacity;
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ArrayDataBase()
        : Data(0), Size(0), Policy() {}
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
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
template <class T>
class Size
{
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix4x4Data
{
};
    template<>
    class Matrix4x4Data<float>
    {
    public:
        static const unsigned Rows = 4;
        __declspec(align(16)) float M[Rows][4];
    };
template <typename T>
class Matrix4x4 : public Matrix4x4Data<T>
{
public:
    Matrix4x4()                              { SetIdentity(); }
    Matrix4x4(const T pVals[4][4])           { Set(&pVals[0][0], 16);  }
    void Set(const T *pVals, int count) { ((void)0); memcpy(M, pVals, count*sizeof(T));   }
    void Set(const Matrix4x4 &mat)      { Set(&mat.M[0][0], 16); }
     void SetIdentity();
    void Clear()                        {  memset(M, 0, sizeof(M)); }
    inline const Matrix4x4&            operator =  (const Matrix4x4 &m)
    {
        Set(m);
        return *this;
    }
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
typedef Matrix4x4Ref<float> Matrix4FRef;
}}
namespace Scaleform { namespace Render {
class RenderQueueItem
{
public:
    class Interface
    {
    public:
        virtual ~Interface() ;
    };
};
class ProjectionMatrix3DPrimitive : public RefCountBase<ProjectionMatrix3DPrimitive, StatRender_RenderPipeline_Mem>,
    public RenderQueueItem::Interface
{
public:
    ProjectionMatrix3DPrimitive() : bHasProjectionMatrix(false) { }
    void            SetProjectionMatrix3D(const Matrix4F &projMat)
    {
        ProjectionMatrix = projMat;
        bHasProjectionMatrix = true;
    }
private:
    Matrix4F        ProjectionMatrix;
    bool            bHasProjectionMatrix;
};
}}
namespace Scaleform { namespace Render {
class BundleEntry;
class Bundle : public RefCountBaseNTS<Bundle, StatRender_RenderPipeline_Mem>
{
protected:
    ArrayLH<BundleEntry*> Entries;
    BundleEntry *pTop;
    bool  NeedUpdate;
public:
    unsigned FrameId;
    Bundle(BundleEntry* top) : NeedUpdate(true)
    {
        FrameId =0;
        UpdateChain(top);
        NeedUpdate = true;
    }
    void UpdateChain(BundleEntry *newTop);
};
}}
namespace Scaleform { namespace Render {
class ProjectionMatrix3DBundle : public Bundle
{
public:
    ProjectionMatrix3DPrimitive Prim;
    ProjectionMatrix3DBundle(Matrix4FRef *projMat);
};
}}
namespace Scaleform { namespace Render {
ProjectionMatrix3DBundle::ProjectionMatrix3DBundle(Matrix4FRef *ppm)
: Bundle(0), Prim()
{
    if (ppm)
        Prim.SetProjectionMatrix3D(ppm->M);
}
}}
}   // namespace ns_Scaleform_Render_ProjectionMatrix3DBundle_ctor

// @f4 0x142398960  Scaleform/render/Render_PrimitiveBundle.cpp:289
#pragma push_macro("SF_NOVTABLE")
namespace ns_Scaleform_Render_UserDataBundle_ctor {
// __declspec(novtable) (spelled as a macro so the lint sees these as class bodies)
#define SF_NOVTABLE __declspec(novtable)

// Render::Bundle, Render::UserDataBundle vftables
extern const void* const Scaleform_Render_Bundle_vftable[];
extern const void* const Scaleform_Render_UserDataBundle_vftable[];
// Render::UserDataPrimitive vftables (RefCountBase part, RenderQueueItem::Interface part)
extern const void* const Scaleform_Render_UserDataPrimitive_vftable_RefCountBase[];
extern const void* const Scaleform_Render_UserDataPrimitive_vftable_RenderQueueItem[];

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

    class RefCountImpl : public RefCountImplCore
    {
    public:
        RefCountImpl() {}
    };

    class RefCountVImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    class RefCountNTSImplCore
    {
    public:
        RefCountNTSImplCore() : RefCount(1) {}
        virtual ~RefCountNTSImplCore();

        mutable int RefCount;
    };

    class RefCountNTSImpl : public RefCountNTSImplCore
    {
    public:
        RefCountNTSImpl() {}
    };

    template <class Base, int StatType>
    class RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
    };

    template <class C, int StatType>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatType>
    {
    public:
        RefCountBase() {}
    };

    template <class C, int StatType>
    class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, StatType>
    {
    public:
        RefCountBaseNTS() {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr(C* p) { if (p) p->AddRef(); pObject = p; }

        C* pObject;
    };

    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        UPInt Capacity;
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH
    {
    public:
        ArrayLH() : Data(0), Size(0) {}

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    namespace Render
    {
        class BundleEntry;

        struct UserDataState
        {
            struct Data : public RefCountVImpl
            {
            };
        };

        struct RenderQueueItem
        {
            class Interface
            {
            public:
                virtual ~Interface();
            };
        };

        class Bundle;
    }

    // The Bundle vftable (Scaleform_Render_Bundle_vftable, no symbol-map name) is stored by hand right after the
    // refcount base is built, where the compiler would store the real one.
    template <>
    inline RefCountBaseNTS<Render::Bundle, 67>::RefCountBaseNTS()
    {
        *reinterpret_cast<const void* const**>(this) = Scaleform_Render_Bundle_vftable;
    }

    namespace Render
    {
        // The game's Bundle vftable (Scaleform_Render_Bundle_vftable) has no symbol-map name, so its ctor stores it by hand.
        class SF_NOVTABLE Bundle : public RefCountBaseNTS<Bundle, 67>
        {
        public:
            Bundle(BundleEntry* top) : NeedUpdate(true), FrameId(0)
            {
                UpdateChain(top);
                NeedUpdate = true;
            }

            void UpdateChain(BundleEntry* pentry);

            ArrayLH<BundleEntry*, 2, ArrayDefaultPolicy> Entries;
            BundleEntry* pTop;
            bool NeedUpdate;
            unsigned int FrameId;
        };

        // The game's UserDataPrimitive vftables (Scaleform_Render_UserDataPrimitive_vftable_RefCountBase / Scaleform_Render_UserDataPrimitive_vftable_RenderQueueItem) have no
        // symbol-map names, so its ctor stores them by hand.
        class SF_NOVTABLE UserDataPrimitive : public RefCountBase<UserDataPrimitive, 67>, public RenderQueueItem::Interface
        {
        public:
            UserDataPrimitive(UserDataState::Data* data)
                : pData((*reinterpret_cast<const void* const**>(static_cast<RefCountBase<UserDataPrimitive, 67>*>(this)) = Scaleform_Render_UserDataPrimitive_vftable_RefCountBase,
                         *reinterpret_cast<const void* const**>(static_cast<RenderQueueItem::Interface*>(this)) = Scaleform_Render_UserDataPrimitive_vftable_RenderQueueItem, data))
            {
            }

            Ptr<UserDataState::Data> pData;
        };

        // The game's UserDataBundle vftable (Scaleform_Render_UserDataBundle_vftable) has no symbol-map name, so the ctor stores it by hand.
        class SF_NOVTABLE UserDataBundle : public Bundle
        {
        public:
            UserDataBundle(UserDataState::Data* data);

            UserDataPrimitive Prim;
        };

        // src: PC_PDB_2019 0x142398960
        UserDataBundle::UserDataBundle(UserDataState::Data* data) : Bundle(0), Prim((*reinterpret_cast<const void* const**>(this) = Scaleform_Render_UserDataBundle_vftable, data))
        {
        }
    }
}
}   // namespace ns_Scaleform_Render_UserDataBundle_ctor
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x142399270
#pragma push_macro("SF_NOVTABLE")
namespace ns_Scaleform_Render_UserDataBundle_dtor {
#define SF_NOVTABLE __declspec(novtable)

// vftables of Bundle, UserDataPrimitive (two parts) and its interface base (unnamed in the symbol map)
extern const void* const Scaleform_Render_Bundle_vftable[];
extern const void* const Scaleform_Render_UserDataPrimitive_vftable_RefCountBase[];
extern const void* const Scaleform_Render_UserDataPrimitive_vftable_RenderQueueItem[];
extern const void* const Scaleform_Render_RenderQueueItem_Interface_vftable[];

namespace Scaleform
{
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
        virtual void vf50();
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;
// Scaleform::RefCountImplCore::~RefCountImplCore (unnamed in the symbol map)
void Scaleform_RefCountImplCore_dtor(void* pthis);
// Scaleform::RefCountNTSImplCore::~RefCountNTSImplCore (unnamed in the symbol map)
void Scaleform_RefCountNTSImplCore_dtor(void* pthis);

namespace Scaleform
{
    class RefCountVImpl
    {
    public:
        virtual ~RefCountVImpl();
        void Release();

        int RefCount;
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

        C* pObject;
    };

    namespace Render
    {
        class UserDataState : public RefCountVImpl
        {
        };

        // stand-ins for the bases of UserDataPrimitive: their destructors only reset vftables / run the core destructor
        struct UserDataPrimitiveCore
        {
            ~UserDataPrimitiveCore() { Scaleform_RefCountImplCore_dtor(this); }

            const void* const* vfptr;
            int RefCount;
        };

        struct UserDataPrimitiveNotify
        {
            ~UserDataPrimitiveNotify() { vfptr = Scaleform_Render_RenderQueueItem_Interface_vftable; }

            const void* const* vfptr;
        };

        struct UserDataPrimitive : public UserDataPrimitiveCore, public UserDataPrimitiveNotify
        {
            ~UserDataPrimitive()
            {
                UserDataPrimitiveCore::vfptr = Scaleform_Render_UserDataPrimitive_vftable_RefCountBase;
                UserDataPrimitiveNotify::vfptr = Scaleform_Render_UserDataPrimitive_vftable_RenderQueueItem;
            }

            Ptr<UserDataState> pData;
        };

        class SF_NOVTABLE BundleCore
        {
        public:
            virtual ~BundleCore() { Scaleform_RefCountNTSImplCore_dtor(this); }

            int RefCount;
        };

        class SF_NOVTABLE Bundle : public BundleCore
        {
        public:
            struct BundleEntry;
            struct EntryArray
            {
                ~EntryArray()
                {
                    BundleEntry** p = Data + Size - 1;
                    for (unsigned __int64 i = Size; i; --i, --p)
                        p->~PtrT();
                    Scaleform_Memory_pGlobalHeap->Free(Data);
                }
                typedef BundleEntry* PtrT;

                BundleEntry** Data;
                unsigned __int64 Size;
                unsigned __int64 Capacity;
            };

            virtual ~Bundle() { *reinterpret_cast<const void* const**>(this) = Scaleform_Render_Bundle_vftable; }

            EntryArray Entries;
            void* unk28[2];
        };

        class SF_NOVTABLE UserDataBundle : public Bundle
        {
        public:
            virtual ~UserDataBundle();

            UserDataPrimitive Prim;
        };

        // src: PC_PDB_2019 0x142399270
        UserDataBundle::~UserDataBundle()
        {
        }
    }
}
}   // namespace ns_Scaleform_Render_UserDataBundle_dtor
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x142399940
namespace ns_Scaleform_Render_FilterBundle_scalar_deleting_dtor {
namespace Scaleform
{
    // Only the slot this unit calls is named; Free is the thirteenth virtual function.
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void unk08();
        virtual void unk10();
        virtual void unk18();
        virtual void unk20();
        virtual void unk28();
        virtual void unk30();
        virtual void unk38();
        virtual void unk40();
        virtual void unk48();
        virtual void unk50();
        virtual void unk58();
        virtual void Free(void* ptr);  // 60
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern void* Scaleform_Render_Bundle_vftable[];  // Scaleform::Render::Bundle vftable

namespace Scaleform
{
    class Memory
    {
    public:
        static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    };

    class RefCountNTSImplCore
    {
    public:
        virtual ~RefCountNTSImplCore();

        int RefCount;  // 08
    };

    class RefCountNTSImpl : public RefCountNTSImplCore
    {
    public:
        static void checkInvalidDelete(RefCountNTSImpl*) {}
    };

    template <class Base, int StatType>
    class RefCountBaseStatImpl : public Base
    {
    public:
        void operator delete(void* p)
        {
            Base::checkInvalidDelete((Base*)p);
            Memory::Free(p);
        }
    };

    template <class C, int Stat>
    class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
    {
    };

    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        volatile int RefCount;  // 08
    };

    class RefCountVImpl : public RefCountImplCore
    {
    public:
        void Release();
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

        C* pObject;
    };

    template <class T>
    class ArrayLH_POD
    {
    public:
        ~ArrayLH_POD() { Memory::Free(Data); }

        T* Data;
        size_t Size;
        size_t Capacity;
    };

    namespace Render
    {
        class BundleEntry;

        class FilterSet : public RefCountVImpl
        {
        };

        class CacheablePrimitive
        {
        public:
            virtual ~CacheablePrimitive();

            uint64_t uiUnk08[9];  // 08
        };

        class FilterPrimitive : public CacheablePrimitive
        {
        public:
            Ptr<FilterSet> Filters;  // 50
        };

        // Bundle's own destructor (a vftable store, then its members and base) is written out in the
        // scalar deleting destructor below; its vftable is only known by address.
        class Bundle : public RefCountBaseNTS<Bundle, 0>
        {
        public:
            ArrayLH_POD<BundleEntry*> Entries;  // 10
            BundleEntry* pTop;                  // 28
            bool NeedUpdate;                    // 30
        };

        class FilterBundle : public Bundle
        {
        public:
            void* Scaleform_Render_FilterBundle_scalar_deleting_dtor(unsigned int flags);

            FilterPrimitive Prim;  // 38
        };

        // src: PC_PDB_2019 0x142399940
        // Q14: the compiler-generated scalar deleting destructor, written by hand.
        void* FilterBundle::Scaleform_Render_FilterBundle_scalar_deleting_dtor(unsigned int flags)
        {
            Prim.FilterPrimitive::~FilterPrimitive();
            *reinterpret_cast<void**>(this) = Scaleform_Render_Bundle_vftable;  // Q14: ~Bundle's vftable store, written by hand
            Entries.~ArrayLH_POD();
            this->RefCountNTSImplCore::~RefCountNTSImplCore();
            if (flags & 1)
                operator delete(this);
            return this;
        }
    }
}
}   // namespace ns_Scaleform_Render_FilterBundle_scalar_deleting_dtor

// @f4 0x14239acb0  Scaleform/render/Render_PrimitiveBundle.cpp:250
namespace ns_Scaleform_Render_BlendModeBundle_InsertEntry {
namespace Scaleform { namespace Render {

struct Counted
{
    char pad00[8];
    int refs;                   // 0x08
};

namespace MatrixPoolImpl { struct DataHeader { void Release(); }; }

extern Counted* Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle;      // empty handle sentinel

struct Handle
{
    Counted** slot;

    Handle(const Handle& other) throw() : slot(other.slot)
    {
        if (slot != &Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle)
            ++(*slot)->refs;
    }
    ~Handle() throw()
    {
        if (slot != &Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle)
            ((MatrixPoolImpl::DataHeader*)*slot)->Release();
    }
};

class Node
{
public:
    virtual void v0();
    virtual int GetType();                  // slot 1
    Node* next;                   // 0x08
    char pad10[0x98 - 0x10];
    Handle handle;                // 0x98
};

class TreeCacheNode
{
public:
    char pad00[0x38];
    Node* first;                  // 0x38
};

class BundleEntry
{
public:
    char pad00[0x38];
    TreeCacheNode* pSourceNode;             // 0x38
};

class Bundle
{
public:
    virtual void InsertEntry(unsigned __int64 index, BundleEntry* entry);
};

void Scaleform_Render_CacheablePrimitive_Insert(void* prim, unsigned __int64 index, const Handle* handle);

class BlendModeBundle : public Bundle
{
public:
    char pad08[0x38 - 0x08];
    char Prim[1];                           // 0x38

    virtual void InsertEntry(unsigned __int64 index, BundleEntry* entry);
};

// src: PC_PDB_2019 0x14239acb0
void BlendModeBundle::InsertEntry(unsigned __int64 index, BundleEntry* entry)
{
    Bundle::InsertEntry(index, entry);
    Node* node = entry->pSourceNode->first;
    while (node)
    {
        if (node->GetType() == 1)
            break;
        node = node->next;
    }
    Handle handle(node->handle);
    Scaleform_Render_CacheablePrimitive_Insert(Prim, index, &handle);
}

}}
}   // namespace ns_Scaleform_Render_BlendModeBundle_InsertEntry

// @f4 0x14239ae00  Scaleform/render/Render_PrimitiveBundle.cpp:227
namespace ns_Scaleform_Render_FilterBundle_InsertEntry {
// src: PC_PDB_2019 0x14239ae00

namespace Scaleform { namespace Render { namespace MatrixPoolImpl {
struct EntryHandle;
class HMatrix;
} } }

extern Scaleform::Render::MatrixPoolImpl::EntryHandle Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle;
void Scaleform_Render_CacheablePrimitive_Insert(void* prim, uint64_t index, const Scaleform::Render::MatrixPoolImpl::HMatrix& m);

namespace Scaleform { namespace Render {

class BundleEntry;
class Effect;
class TreeCacheNode;

namespace MatrixPoolImpl {

class DataHeader {
public:
    EntryHandle* pHandle;                // +0
    uint32_t RefCount;                   // +8
    void AddRef() { ++RefCount; }
    void Release();
};

struct EntryHandle {
    DataHeader* pHeader;                 // +0
    void AddRef() { pHeader->AddRef(); }
    void Release() { pHeader->Release(); }
};

class HMatrix {
    EntryHandle* pHandle;                // +0
public:
    HMatrix() : pHandle(0) {}
    HMatrix(const HMatrix& other) : pHandle(other.pHandle) {
        if (pHandle != &Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle)
            pHandle->AddRef();
    }
    ~HMatrix() {
        if (pHandle != &Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle)
            pHandle->Release();
    }
};

} // namespace MatrixPoolImpl

using MatrixPoolImpl::HMatrix;

class TreeCacheNode {
    uint8_t reserved[0x38];
public:
    Effect* Effects;                     // +0x38
};

class Effect {
public:
    virtual void EffectSlot0() = 0;      // vtable slot 0
    virtual int GetType() const = 0;     // vtable slot 1
    Effect* pNext;                       // +0x08
private:
    uint8_t reserved[0x90];              // up to +0xa0
public:
    HMatrix BoundsMatrix;                // +0xa0
};

class BundleEntry {
    uint8_t reserved[0x38];
public:
    TreeCacheNode* pSourceNode;          // +0x38
};

class Bundle {
public:
    virtual void InsertEntry(uint64_t index, BundleEntry* entry);
private:
    uint8_t reserved[0x30];
};

struct FilterPrimitive {
    uint8_t reserved[8];
};

class FilterBundle : public Bundle {
public:
    virtual void InsertEntry(uint64_t index, BundleEntry* entry);
    FilterPrimitive Prim;                // +0x38
};

void FilterBundle::InsertEntry(uint64_t index, BundleEntry* entry)
{
    Bundle::InsertEntry(index, entry);
    TreeCacheNode* source = entry->pSourceNode;
    Effect* effect = source->Effects;
    while (effect) {
        if (effect->GetType() == 3)
            break;
        effect = effect->pNext;
    }
    HMatrix matrix(effect->BoundsMatrix);
    Scaleform_Render_CacheablePrimitive_Insert(&Prim, index, matrix);
}

} } // namespace Scaleform::Render
}   // namespace ns_Scaleform_Render_FilterBundle_InsertEntry
