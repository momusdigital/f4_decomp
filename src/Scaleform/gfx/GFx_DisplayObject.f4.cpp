// Functions of Scaleform/gfx/GFx_DisplayObject in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>

// @f4 0x1421e3a50  Scaleform/gfx/GFx_DisplayObject.cpp:2066
namespace ns_Scaleform_GFx_CharacterHandle_ctor {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;
    typedef unsigned char UByte;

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

namespace Scaleform
{
    class String
    {
    public:
        struct DataDesc
        {
            UPInt GetSize() const { return Size & ((UPInt)0x7FFFFFFFFFFFFFFF); }
            void Release()
            {
                const long old = _InterlockedExchangeAdd(reinterpret_cast<long*>(&RefCount), -1);
                if (old - 1 == 0)
                    Scaleform_Memory_pGlobalHeap->Free(this);
            }

            UPInt Size;
            int RefCount;
            char Data[1];
        };

        String();
        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return (DataDesc*)((UPInt)pData & ~(UPInt)3); }
        const char* ToCStr() const { return GetData()->Data; }
        UPInt GetSize() const { return GetData()->GetSize(); }
        void AppendString(const char* putf8str, SPInt utf8StrSz = -1);
        String& operator+=(const char* psrc)
        {
            AppendString(psrc);
            return *this;
        }

        DataDesc* pData;
    };

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        class ASString
        {
        public:
            explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
            ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            ASString& operator=(const ASString& src)
            {
                src.pNode->AddRef();
                pNode->Release();
                pNode = src.pNode;
                return *this;
            }
            ASStringManager* GetManager() const { return pNode->pManager; }
            const char* ToCStr() const { return pNode->pData; }

            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            __forceinline ASString CreateEmptyString() { return ASString(&EmptyStringNode); }
            ASStringNode* CreateStringNode(const char* pstr, UPInt length);
            __forceinline ASString CreateString(const char* pstr, UPInt length) { return ASString(CreateStringNode(pstr, length)); }
            __forceinline ASString CreateString(const String& str) { return CreateString(str.ToCStr(), str.GetSize()); }

            void* unk00[8];
            ASStringNode EmptyStringNode;
        };

        class ASMovieRootBase
        {
        public:
            UByte GetAVMVersion() const { return AVMVersion; }

            void* unk00[4];
            UByte AVMVersion;
        };

        class AvmDisplayObjBase
        {
        public:
            virtual void vf00();
            virtual void vf08();
            virtual void vf10();
            virtual void vf18();
            virtual void vf20();
            virtual void vf28();
            virtual void GetAbsolutePath(String* ppath) const;
        };

        // stand-in: only the movie root and the AVM object offset are reached here
        class DisplayObject
        {
        public:
            ASMovieRootBase* GetASMovieRoot() const { return pASRoot; }
            bool HasAvmObject() const { return AvmObjOffset != 0; }
            AvmDisplayObjBase* GetAvmObjImpl() const { return reinterpret_cast<AvmDisplayObjBase*>((UByte*)this + ((UPInt)AvmObjOffset << 2)); }

            void* unk00[4];
            ASMovieRootBase* pASRoot;
            void* unk28[8];
            UByte unk68[5];
            UByte AvmObjOffset;
        };

        class CharacterHandle
        {
        public:
            CharacterHandle(const ASString& name, DisplayObject* pparent, DisplayObject* pcharacter);

            int RefCount;
            DisplayObject* pCharacter;
            ASString Name;
            ASString NamePath;
            ASString OriginalName;
        };

        // src: PC_PDB_2019 0x1421e3a50
        CharacterHandle::CharacterHandle(const ASString& name, DisplayObject* pparent, DisplayObject* pcharacter)
            : Name(name), NamePath(name.GetManager()->CreateEmptyString()), OriginalName(name)
        {
            RefCount = 1;
            pCharacter = pcharacter;
            if (pcharacter && pcharacter->GetASMovieRoot()->GetAVMVersion() == 1)
            {
                String namePathBuff;
                if (pparent)
                {
                    if (pparent->HasAvmObject())
                        pparent->GetAvmObjImpl()->GetAbsolutePath(&namePathBuff);
                    namePathBuff += ".";
                }
                namePathBuff += Name.ToCStr();
                NamePath = name.GetManager()->CreateString(namePathBuff);
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_CharacterHandle_ctor

// @f4 0x1421e64a0  Scaleform/gfx/GFx_DisplayObject.cpp:1597
namespace ns_Scaleform_GFx_DisplayObjectBase_GetRendererFloat {
namespace Scaleform {
namespace Render {
class ContextImpl {
public:
    class Entry {
    public:
        void AddRef() { ++RefCount; }
        void Release() {
            if (--RefCount == 0)
                destroyHelper();
        }
    protected:
        void destroyHelper();
    public:
        void* pNext;
        size_t RefCount;   // 08
    };
};
class TreeNode : public ContextImpl::Entry {
public:
    float GetRendererFloat() const;
};
}
template <class C>
class Ptr {
public:
    Ptr(C* p) : pObject(p) { if (p) p->AddRef(); }
    ~Ptr() { if (pObject) pObject->Release(); }
    C* operator->() const { return pObject; }
    C* pObject;
};
namespace GFx {
class DisplayObjectBase {
public:
    Render::TreeNode* GetRenderNode() const;
    float GetRendererFloat();
};
}
}

// src: PC_PDB_2019 0x1421e64a0
float Scaleform::GFx::DisplayObjectBase::GetRendererFloat() {
    Ptr<Render::TreeNode> node = GetRenderNode();
    return node->GetRendererFloat();
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_GetRendererFloat

// @f4 0x1421e7bf0  Scaleform/gfx/GFx_DisplayObject.cpp:1513
namespace ns_Scaleform_GFx_DisplayObjectBase_RemoveIndirectTransform {
// src: PC_PDB_2019 0x1421e7bf0 (function name, class names)
// src: PDB 1.10.155 (members, local and helper names, layouts, base classes, template arguments, slots)
namespace Scaleform
{
    struct AllocInfo;
    class SysAllocPaged;

    // src: PDB 1.10.155 (virtual slots up to Free)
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
        virtual void* Alloc(size_t size, const AllocInfo* info = 0) = 0;
        virtual void* Alloc(size_t size, size_t align, const AllocInfo* info = 0) = 0;
        virtual void* Realloc(void* old, size_t newSize) = 0;
        virtual void Free(void* memory) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (Free)
    class Memory
    {
    public:
        static void Free(void* memory) { Scaleform_Memory_pGlobalHeap->Free(memory); }
    };

    // src: PDB 1.10.155 (operator delete)
    template <int StatId>
    class NewOverrideBase
    {
    public:
        static void operator delete(void* block) { Memory::Free(block); }
    };

    // src: PDB 1.10.155 (slot 0, member, AddRef, Release)
    class RefCountNTSImpl
    {
    public:
        virtual ~RefCountNTSImpl();

        void AddRef() const { RefCount++; }
        void Release() const;

        mutable int RefCount;
    };

    // src: PDB 1.10.155 (member, constructor, destructor, operator->)
    template <class T>
    class Ptr
    {
    public:
        Ptr(T* source)
        {
            if (source)
            {
                source->AddRef();
            }
            pObject = source;
        }
        ~Ptr()
        {
            if (pObject)
            {
                pObject->Release();
            }
        }

        T* operator->() const { return pObject; }

        T* pObject;
    };

    namespace Render
    {
        template <class T> class Matrix2x4;
        template <class T> class Matrix3x4;

        // src: PDB 1.10.155 (members)
        template <>
        class Matrix2x4<float>
        {
        public:
            float M[2][4];
        };

        // src: PDB 1.10.155 (members)
        template <>
        class Matrix3x4<float>
        {
        public:
            float M[3][4];
        };

        namespace ContextImpl
        {
            // src: PDB 1.10.155 (member, AddRef, Release, destroyHelper)
            class Entry
            {
            public:
                void AddRef() { ++RefCount; }
                void Release()
                {
                    if (--RefCount == 0)
                    {
                        destroyHelper();
                    }
                }

                uint8_t unknown000[0x8];
                unsigned __int64 RefCount;

            protected:
                void destroyHelper();
            };
        }

        // src: PDB 1.10.155 (base, Clear3D, SetMatrix, SetMatrix3D, SetOrigScale9Parent)
        class TreeNode : public ContextImpl::Entry
        {
        public:
            void Clear3D();
            void SetMatrix(const Matrix2x4<float>& matrix);
            void SetMatrix3D(const Matrix3x4<float>& matrix);
            void SetOrigScale9Parent(TreeNode* parent);
        };
    }

    namespace GFx
    {
        class DisplayObjectBase;
        class DisplayObjContainer;
        class MovieImpl;

        // src: PDB 1.10.155 (FindDisplayIndex, InsertIntoRenderTree)
        class DisplayList
        {
            friend class DisplayObjectBase;

        public:
            __int64 FindDisplayIndex(const DisplayObjectBase* object) const;

        private:
            void InsertIntoRenderTree(DisplayObjectBase* container, unsigned __int64 position);
        };

        // src: PDB 1.10.155 (member, GetMovieImpl)
        class ASMovieRootBase
        {
        public:
            MovieImpl* GetMovieImpl() const { return pMovieImpl; }

            uint8_t unknown000[0x10];
            MovieImpl* pMovieImpl;
        };

        // src: PDB 1.10.155 (base, members, IndirectTransformDataType, HasIndirectTransform, GetMovieImpl, GetRenderNode, RemoveIndirectTransform)
        class DisplayObjectBase : public RefCountNTSImpl
        {
        public:
            struct IndirectTransformDataType : public NewOverrideBase<322>
            {
                Render::Matrix3x4<float> OrigTransformMatrix;
                bool IsOrig3D;
            };

            Render::TreeNode* GetRenderNode() const;
            MovieImpl* GetMovieImpl() const { return pASRoot->GetMovieImpl(); }

            // 0x8000 in Flags: the object has an indirect transform
            bool HasIndirectTransform() const { return (Flags & 0x8000) != 0; }

        protected:
            void RemoveIndirectTransform();

        public:
            uint8_t unknown010[0x10];
            ASMovieRootBase* pASRoot;
            uint8_t unknown028[0x38];
            IndirectTransformDataType* pIndXFormData;
            unsigned short ClipDepth;
            unsigned short Flags;
            uint8_t unknown06c[0x4];
        };

        // src: PDB 1.10.155 (member, GetDisplayList)
        class DisplayObjContainer : public DisplayObjectBase
        {
        public:
            DisplayList& GetDisplayList() { return mDisplayList; }

            uint8_t unknown070[0x68];
            DisplayList mDisplayList;
        };

        // src: PDB 1.10.155 (IndirectTransPair with its members, RemoveIndirectTransformPair)
        class MovieImpl
        {
        public:
            struct IndirectTransPair
            {
                Ptr<Render::TreeNode> TransformParent;
                Ptr<DisplayObjectBase> Obj;
                Ptr<DisplayObjContainer> OriginalParent;
                int OrigParentDepth;
            };

            IndirectTransPair RemoveIndirectTransformPair(DisplayObjectBase* target);
        };

        void DisplayObjectBase::RemoveIndirectTransform()
        {
            if (HasIndirectTransform())
            {
                Ptr<Render::TreeNode> node = GetRenderNode();

                // put back the transform the node had before the indirect one
                if (!pIndXFormData->IsOrig3D)
                {
                    node->Clear3D();
                    node->SetMatrix(reinterpret_cast<const Render::Matrix2x4<float>&>(pIndXFormData->OrigTransformMatrix));
                }
                else
                {
                    node->SetMatrix3D(pIndXFormData->OrigTransformMatrix);
                }
                delete pIndXFormData;
                pIndXFormData = 0;
                Flags &= ~0x8000;

                // the movie drops its record; the object goes back into its first parent's render tree
                MovieImpl::IndirectTransPair p = GetMovieImpl()->RemoveIndirectTransformPair(this);
                if (p.OriginalParent.pObject)
                {
                    DisplayList& list = p.OriginalParent->GetDisplayList();
                    __int64 index = list.FindDisplayIndex(this);
                    if (index != -1)
                    {
                        list.InsertIntoRenderTree(p.OriginalParent.pObject, index);
                    }
                }

                node->SetOrigScale9Parent(0);
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_RemoveIndirectTransform

// @f4 0x1421e8330  Scaleform/gfx/GFx_DisplayObject.cpp:524
namespace ns_Scaleform_GFx_DisplayObjectBase_SetCacheAsBitmap {
namespace Scaleform {
class AllocInfo;
class MemoryHeap {
public:
    struct Methods {
        void* beforeAlloc[10];
        void* (MemoryHeap::*Alloc)(size_t, const AllocInfo*);
    };
    const Methods* methods;
};
class RefCountVImpl {
public:
    void Release();
};
namespace Render {
class Filter;
class FilterSet : public RefCountVImpl {
public:
    FilterSet(Filter*);
    FilterSet* Clone(bool deepCopy, MemoryHeap* heap) const;
    void SetCacheAsBitmap(bool enable);
};
class State {};
class FilterState : public State {
public:
    const FilterSet* GetFilters() const;
};
enum StateType { State_Filter = 3 };
class TreeNode {
public:
    const State* GetState(StateType type) const;
};
}
namespace GFx {
class DisplayObjectBase {
public:
    struct Methods {
        void* beforeSetFilters[56];
        void (DisplayObjectBase::*SetFilters)(const Render::FilterSet*);
    };
    struct Dispatch { const Methods* methods; };
    Render::TreeNode* GetRenderNode() const;
    virtual void SetCacheAsBitmap(bool enable);
};
}
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern "C" bool Scaleform_Render_FilterSet_GetCacheAsBitmap(const Scaleform::Render::FilterSet*);

// src: PC_PDB_2019 0x1421e8330
void Scaleform::GFx::DisplayObjectBase::SetCacheAsBitmap(bool enable)
{
    if (!GetRenderNode())
        return;

    const Render::FilterState* state = static_cast<const Render::FilterState*>(
        GetRenderNode()->GetState(Render::State_Filter));
    const Render::FilterSet* filters;
    Render::FilterSet* replacement;
    if (state && (filters = state->GetFilters()) != nullptr) {
        if (enable == Scaleform_Render_FilterSet_GetCacheAsBitmap(filters))
            return;
        replacement = filters->Clone(false, nullptr);
        replacement->SetCacheAsBitmap(enable);
    } else {
        if (!enable)
            return;
        MemoryHeap* heap = Scaleform_Memory_pGlobalHeap;
        void* storage = (heap->*heap->methods->Alloc)(0x38, nullptr);
        replacement = storage ? new (storage) Render::FilterSet(nullptr) : nullptr;
        replacement->SetCacheAsBitmap(true);
    }
    const Methods* dispatch = reinterpret_cast<const Dispatch*>(this)->methods;
    (this->*dispatch->SetFilters)(replacement);
    if (replacement)
        replacement->Release();
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_SetCacheAsBitmap

// @f4 0x1421e8c10  Scaleform/gfx/GFx_DisplayObject.cpp:1473
namespace ns_Scaleform_GFx_DisplayObjectBase_SetIndirectTransform {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_DisplayObject.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421e8c10
typedef __int64 ptrdiff_t;
extern "C" void* memcpy(void* dst, const void* src, size_t count);
extern "C" void* memset(void* dst, int value, size_t count);
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef short               SInt16;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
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
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
    unsigned    StatId;
    AllocInfo(unsigned statId, const char*, unsigned) : StatId(statId)
    { }
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
    virtual void*   AllocAutoHeap(const void *thisPtr, UPInt size,
                                  const AllocInfo* info = 0) = 0;
    virtual void*   AllocAutoHeap(const void *thisPtr, UPInt size, UPInt align,
                                  const AllocInfo* info = 0) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *Scaleform_Memory_pGlobalHeap;
    static void* __stdcall AllocAutoHeap(const void *p, UPInt size, const AllocInfo& info)              { return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
public:
       void* operator new(UPInt sz, Scaleform::MemAddressPtr adr) { void *p = Scaleform::Memory::AllocAutoHeap(adr, sz, Scaleform::AllocInfo(Stat,"c:\\users\\chaosen3\\f4decomp\\ready\\sflayout\\shadow_kept\\src\\kernel\\SF_Memory.h",228)); return p; }              void operator delete(void *p, Scaleform::MemAddressPtr) ;
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
class   WeakPtrProxy;
class RefCountImplCore
{
protected:
    int    RefCount;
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
};
class RefCountWeakSupportImpl : public RefCountNTSImpl
{
protected:
    mutable WeakPtrProxy*   pWeakProxy;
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
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline Ptr(C *pobj)
    {
        if (pobj) pobj->AddRef();
        pObject = pobj;
    }
    inline Ptr(const Ptr<C> &src)
    {
        if (src.pObject) src.pObject->AddRef();
        pObject = src.pObject;
    }
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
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
typedef Matrix2x4<float> Matrix2F;
}}
namespace Scaleform {
class   AcquireInterface
{
};
class   Waitable : public RefCountBase<Waitable, Stat_Default_Mem>
{
};
class Event : public Waitable, public AcquireInterface
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class Point3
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
    public:
        Matrix3x4()                              { SetIdentity(); }
        void Set(const T *pVals, int count) { ((void)0); memcpy(M, pVals, count*sizeof(T));   }
        void Set(const Matrix3x4 &mat)      { Set(&mat.M[0][0], 12); }
         void SetIdentity();
        void Clear()                        {  memset(M, 0, sizeof(M)); }
        inline const Matrix3x4&            operator =  (const Matrix3x4 &m)
        {
            Set(m);
            return *this;
        }
    };
    template<typename T>
    inline void Matrix3x4<T>::SetIdentity()
    {
        Clear();
        M[0][0] = 1;
        M[1][1] = 1;
        M[2][2] = 1;
    }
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
template <typename T>
class Matrix4x4Data
{
};
template <typename T>
class Matrix4x4 : public Matrix4x4Data<T>
{
};
}}
namespace Scaleform {
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
};
}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform { namespace GFx {
class InteractiveObject;
}}
namespace Scaleform {
namespace GFx {
using Render::Matrix2F;
using Render::Matrix3F;
}}
namespace Scaleform { namespace GFx {
class ResourceId
{
};
class FileTypeConstants
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
};
}}
namespace Scaleform {
namespace GFx {
class MovieDefImpl;
}}
namespace Scaleform {
namespace GFx {
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class StateBag : public FileTypeConstants
{
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
public:
    virtual ~LogBase () ;
};
}}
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
    template <class C> class DisplayHandle;
}
    using ContextImpl::Context;
    using ContextImpl::DisplayHandle;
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
    void            destroyHelper();
public:
    inline const EntryData* GetReadOnlyDataBase() const;
    inline Entry*       GetParent() const { return pParent; }
    inline void         AddRef()      { RefCount++; }
    inline void         Release()     { if (--RefCount == 0) destroyHelper(); }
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
    inline EntryData*       GetData() const;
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
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
    typedef ContextImpl::EntryData      EntryData;
};
const EntryData* Entry::GetReadOnlyDataBase() const
{
    return EntryRef(this).GetData();
}
EntryRef::EntryRef(const Entry* pentry)
{
    pPage = (EntryPage*)( ((UPInt)pentry) & ~(UPInt)(EntryPageAllocAlign-1) );
    Index = unsigned(pentry - &pPage->Entries[0]);
}
EntryData* EntryRef::GetData() const
{
    return pPage->pSnapshotPage->pData[Index];
}
}}}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry
{
public:
    class NodeData : public Context::EntryData
    {
    private:
        Matrix3F    M34;
    public:
        bool  Is3D() const          { return (Flags & NF_3D) != 0; }
        const Matrix3F &M3D() const { return M34; }
    };
     inline const NodeData* GetReadOnlyData() const { return (const NodeData*)Entry::GetReadOnlyDataBase(); }
    const Matrix3F& M3D() const
    {
        return GetReadOnlyData()->M3D();
    }
    void              SetOrigScale9Parent(TreeNode* origParent);
    bool        Is3D() const        { return GetReadOnlyData()->Is3D(); }
    inline TreeNode*  GetParent() const;
};
class TreeContainer : public TreeNode
{
};
inline TreeNode* TreeNode::GetParent() const
{
    return static_cast<TreeNode*>(Context::Entry::GetParent());
}
class TreeRoot : public TreeContainer
{
};
}}
namespace Scaleform {
namespace GFx {
class Value : public ListNode<Value>
{
    friend class MovieImpl;
};
class Movie : public RefCountBase<Movie, StatMV_Other_Mem>, public StateBag
{
};
}}
namespace Scaleform {
namespace GFx {
class DisplayObjContainer;
class ASMovieRootBase : public RefCountBase<ASMovieRootBase, StatMV_Other_Mem>
{
protected:
    MovieImpl*          pMovieImpl;
public:
    inline MovieImpl* GetMovieImpl() const  { return pMovieImpl; }
};
}}
namespace Scaleform {
namespace GFx {
class AvmDisplayObjBase
{
};
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, StatMV_MovieClip_Mem>,
                          public LogBase<DisplayObjectBase>
{
public:
    struct GeomDataType : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
    struct IndirectTransformDataType : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
        Matrix3F OrigTransformMatrix;
        bool     IsOrig3D;
    };
    struct PerspectiveDataType : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
protected:
    enum FlagMasks
    {
        Mask_Scale9GridExists   = 0x01,
        Mask_TopmostLevel       = 0x02,
        Mask_HitTestNegative    = 0x04,
        Mask_HitTestPositive    = 0x08,
        Mask_HitTest            = Mask_HitTestNegative | Mask_HitTestPositive,
        Mask_Unloaded           = 0x10,
        Mask_JustLoaded         = 0x20,
        Mask_MarkedForRemove    = 0x40,
        Mask_InteractiveObject  = 0x80,
        Mask_ScriptableObject   = 0x100,
        Mask_DisplayObjContainer= 0x200,
        Mask_Sprite             = 0x400,
        Mask_MovieClip          = 0x800,
        Mask_Unloading          = 0x1000,
        Mask_Loaded             = 0x2000,
        Mask_Visible            = 0x4000,
        Mask_IndirectTransform  = 0x8000
    };
    Ptr<Render::TreeNode>  SetIndirectTransform(Render::TreeNode* newParent);
public:
    InteractiveObject*      GetParent() const                   { return pParent; }
    Render::TreeNode*       GetRenderNode() const;
public:
    bool                        IsDisplayObjContainer() const
    {
        return (Flags & Mask_DisplayObjContainer) != 0;
    }
    DisplayObjContainer*        CharToDisplayObjContainer();
    MovieImpl*        GetMovieImpl() const    { return pASRoot->GetMovieImpl(); }
protected:
    ASMovieRootBase*        pASRoot;
    ResourceId              Id;
    int                     Depth;
    unsigned                CreateFrame;
    union
    {
        InteractiveObject*  pParent;
        DisplayObjectBase*  pParentChar;
    };
    mutable float           LastHitTestX;
    mutable Ptr<Render::TreeNode> pRenNode;
    GeomDataType*           pGeomData;
    PerspectiveDataType*    pPerspectiveData;
    IndirectTransformDataType* pIndXFormData;
    UInt16                  ClipDepth;
    mutable UInt16          Flags;
};
class CharacterHandle : public NewOverrideBase<StatMV_MovieClip_Mem>
{
};
class DisplayObject : public DisplayObjectBase
{
protected:
    mutable Ptr<CharacterHandle>    pNameHandle;
    union
    {
        DisplayObject*              pMaskCharacter;
        DisplayObject*              pMaskOwner;
    };
    struct ScrollRectInfo : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
    ScrollRectInfo*                 pScrollRect;
    UInt16                          Flags;
};
}}
namespace Scaleform {
namespace GFx {
class ExecuteTag
{
};
}}
namespace Scaleform { namespace GFx {
class InteractiveObject : public DisplayObject
{
public:
    InteractiveObject*  pPlayNext;
    InteractiveObject*  pPlayPrev;
    union
    {
        InteractiveObject* pPlayNextOpt;
        InteractiveObject* pNextUnloaded;
    };
    InteractiveObject*  pPlayPrevOpt;
protected:
    Ptr<MovieDefImpl>               pDefImpl;
    UInt32      Flags;
    SInt16      TabIndex;
    UInt16      FocusGroupMask;
    UInt8       RollOverCnt;
public:
    void                    (__cdecl *pDisplayCallback)(void*);
    void*                   DisplayCallbackUserPtr;
};
class AvmInteractiveObjBase : public AvmDisplayObjBase
{
};
}}
namespace Scaleform { namespace GFx {
class DisplayList : public NewOverrideBase<StatMV_MovieClip_Mem>
{
    friend class DisplayObjectBase;
private:
    void RemoveFromRenderTree(DisplayObjectBase* owner, UPInt index);
public:
    SPInt           FindDisplayIndex(const DisplayObjectBase* ch) const;
};
}}
namespace Scaleform { namespace GFx {
class DisplayObjContainer : public InteractiveObject
{
protected:
    DisplayList         mDisplayList;
public:
    DisplayList&        GetDisplayList()        { return mDisplayList; }
};
inline
DisplayObjContainer* DisplayObjectBase::CharToDisplayObjContainer()
{
    return IsDisplayObjContainer() ? static_cast<DisplayObjContainer*>(this) : 0;
}
}}
namespace Scaleform { namespace GFx {
using namespace Render;
}}
namespace Scaleform {
namespace GFx {
class MovieImpl : public Movie
{
public:
    void                AddIndirectTransformPair(DisplayObjContainer* origParent,
        TreeNode* transformParent, DisplayObjectBase* obj);
};
}}
namespace Scaleform { namespace GFx {
Ptr<Render::TreeNode> DisplayObjectBase::SetIndirectTransform(Render::TreeNode* newParent)
{
    Ptr<Render::TreeNode> renderNode = GetRenderNode();
    Render::TreeContainer* oldParentNode = static_cast<Render::TreeContainer*>(renderNode->GetParent());
    renderNode->SetOrigScale9Parent(oldParentNode);
    for (Render::TreeNode* c = newParent; c; c = c->GetParent())
    {
        if (c == renderNode)
            return 0;
    }
    DisplayObjContainer* parent = 0;
    if (GetParent())
        parent = GetParent()->CharToDisplayObjContainer();
    if (parent)
    {
        DisplayList& dl = parent->GetDisplayList();
        UPInt idx = dl.FindDisplayIndex(this);
        dl.RemoveFromRenderTree(parent, idx);
    }
    GetMovieImpl()->AddIndirectTransformPair(parent, oldParentNode, this);
    if (!pIndXFormData)
        pIndXFormData = new((Scaleform::MemAddressPtr)(this)) IndirectTransformDataType;
    pIndXFormData->OrigTransformMatrix = renderNode->M3D();
    pIndXFormData->IsOrig3D            = renderNode->Is3D();
    Flags |= Mask_IndirectTransform;
    return renderNode;
}
}}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_SetIndirectTransform

// @f4 0x1421e9890  Scaleform/gfx/GFx_DisplayObject.cpp:1712
namespace ns_Scaleform_GFx_DisplayObject_SetName {
namespace Scaleform {
    typedef size_t UPInt;

    // src: PC_PDB_2019 (struct name).  The allocation's statistics id.
    struct AllocInfo {
        AllocInfo(unsigned int auiStatId) : StatId(auiStatId) {}
        unsigned int StatId;
    };

    // src: PC_PDB_2019 (class name).  Free is its 13th virtual, AllocAutoHeap its 15th.
    class MemoryHeap {
    public:
        virtual void VirtualFunction00();
        virtual void VirtualFunction01();
        virtual void VirtualFunction02();
        virtual void VirtualFunction03();
        virtual void VirtualFunction04();
        virtual void VirtualFunction05();
        virtual void VirtualFunction06();
        virtual void VirtualFunction07();
        virtual void VirtualFunction08();
        virtual void VirtualFunction09();
        virtual void VirtualFunction10();
        virtual void VirtualFunction11();
        virtual void Free(void* ptr);
        virtual void VirtualFunction13();
        virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
    };
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Scaleform::Memory::pGlobalHeap

namespace Scaleform {
    namespace GFx {
        class DisplayObject;

        // src: PC_PDB_2019 (class name).  Reasoned layout.
        class ASStringNode {
        public:
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;      // 00
            void* pManager;         // 08
            ASStringNode* pNext;    // 10
            unsigned int RefCount;  // 18
            unsigned int HashFlags; // 1C
            unsigned int Size;      // 20
        };

        // src: PC_PDB_2019 (class name)
        class ASString {
        public:
            ~ASString() { pNode->Release(); }

            bool IsEmpty() const { return pNode->Size == 0; }

            ASStringNode* pNode;
        };

        // src: PC_PDB_2019 (class and member names).  Reasoned layout.
        class CharacterHandle {
        public:
            CharacterHandle(const ASString& name, DisplayObject* pparent, DisplayObject* pcharacter);

            static void* operator new(UPInt sz, const void* pheapAddr)
            {
                AllocInfo kInfo(0x142);
                return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, sz, &kInfo);
            }
            static void operator delete(void* p, const void*) { Scaleform_Memory_pGlobalHeap->Free(p); }
            static void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }

            void Release()
            {
                if (--RefCount <= 0)
                    delete this;
            }

            void ChangeName(const ASString& name, DisplayObject* pparent);

            int RefCount;               // 00
            DisplayObject* pCharacter;  // 08
            ASString Name;              // 10
            ASString NamePath;          // 18
            ASString OriginalName;      // 20
        };
    }

    // src: PC_PDB_2019 (class name)
    template <class C>
    class Pickable {
    public:
        explicit Pickable(C* p) : pV(p) {}
        C* GetPtr() const { return pV; }
        C* pV;
    };

    // src: PC_PDB_2019 (class name)
    template <class C>
    class Ptr {
    public:
        Ptr& operator=(const Pickable<C>& p)
        {
            if (pObject)
                pObject->Release();
            pObject = p.GetPtr();
            return *this;
        }
        C* operator->() const { return pObject; }
        operator bool() const { return pObject != nullptr; }

        C* pObject;
    };

    namespace GFx {
        // src: PC_PDB_2019 (class name).  Reasoned layout.
        class DisplayObjectBase {
        public:
            DisplayObject* GetParent() const { return pParent; }

            uint8_t pad00[0x38];
            DisplayObject* pParent;  // 38
            uint8_t pad40[0x70 - 0x40];
        };

        // src: PC_PDB_2019 (class and member names, layout)
        class DisplayObject : public DisplayObjectBase {
        public:
            enum { Mask_InstanceBasedName = 0x2 };

            void SetName(const ASString& name);

            Ptr<CharacterHandle> pNameHandle;  // 70
            DisplayObject* pMaskCharacter;     // 78
            void* pScrollRect;                 // 80
            unsigned short Flags;              // 88
        };
    }
}

using namespace Scaleform;
using namespace Scaleform::GFx;

// src: PC_PDB_2019 0x1421e9890
void Scaleform::GFx::DisplayObject::SetName(const ASString& name)
{
    if (!name.IsEmpty())
        Flags &= ~Mask_InstanceBasedName;
    if (pNameHandle)
        pNameHandle->ChangeName(name, GetParent());
    else
        pNameHandle = Pickable<CharacterHandle>(new (this) CharacterHandle(name, GetParent(), this));
}
}   // namespace ns_Scaleform_GFx_DisplayObject_SetName

// @f4 0x1421e9a30  Scaleform/gfx/GFx_DisplayObject.cpp:436
namespace ns_Scaleform_GFx_DisplayObjectBase_SetProjectionCenter {
namespace Scaleform {
struct AllocInfo {
    unsigned StatId;
    explicit AllocInfo(unsigned statId) : StatId(statId) {}
};

class MemoryHeap {
    virtual ~MemoryHeap();
    virtual void GetNameSlot();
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

namespace Render {
template <class T> class Point {
public:
    T x, y;
    Point(const Point& other) : x(other.x), y(other.y) {}
    bool operator!=(const Point& other) const { return x != other.x || y != other.y; }
};
}

namespace GFx {
namespace NumberUtil {
union DoubleBits {
    double Value;
    uint64_t Bits;
    explicit DoubleBits(double value) : Value(value) {}
};

inline bool IsNaN(double value)
{
    DoubleBits number(value);
    return (number.Bits & 0x7ff0000000000000ULL) == 0x7ff0000000000000ULL &&
           (number.Bits & 0x000fffffffffffffULL) != 0;
}

inline bool IsNEGATIVE_INFINITY(double value)
{
    return DoubleBits(value).Bits == 0xfff0000000000000ULL;
}

inline bool IsPOSITIVE_INFINITY(double value)
{
    return DoubleBits(value).Bits == 0x7ff0000000000000ULL;
}
}

class DisplayObjectBase {
    struct PerspectiveDataType {
        float FieldOfView;
        float FocalLength;
        float ProjectionParameters[2];
        Render::Point<float> ProjectionCenter;
        __declspec(align(16)) float ViewMatrix[3][4];
        PerspectiveDataType();
        void* operator new(size_t size, const void* heapAddress, unsigned statId)
        {
            const AllocInfo info(statId);
            return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(heapAddress, size, &info);
        }
        void operator delete(void* storage, const void*, unsigned)
        {
            Scaleform_Memory_pGlobalHeap->Free(storage);
        }
    };
    char unidentifiedDisplayState[0x50];
    PerspectiveDataType* pPerspectiveData;

public:
    virtual void SetProjectionCenter(Render::Point<float> center);
    virtual void UpdateViewAndPerspective();
};

// src: PC_PDB_2019 0x1421e9a30
void DisplayObjectBase::SetProjectionCenter(Render::Point<float> projCenter)
{
    using namespace NumberUtil;
    if (IsNaN(projCenter.x) || IsNaN(projCenter.y))
        return;

    if (IsNEGATIVE_INFINITY(projCenter.x) || IsPOSITIVE_INFINITY(projCenter.x))
        projCenter.x = 0.0f;
    if (IsNEGATIVE_INFINITY(projCenter.y) || IsPOSITIVE_INFINITY(projCenter.y))
        projCenter.y = 0.0f;

    if (!pPerspectiveData)
        pPerspectiveData = new (this, 0x142) PerspectiveDataType;

    Render::Point<float>& projectionCenter = pPerspectiveData->ProjectionCenter;
    const float x = projCenter.x;
    if (projectionCenter.x != x || projectionCenter.y != projCenter.y) {
        const float y = projCenter.y;
        projectionCenter.x = x;
        projectionCenter.y = y;
        DisplayObjectBase::UpdateViewAndPerspective();
    }
}
}
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_SetProjectionCenter
