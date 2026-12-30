// Functions of Scaleform/gfx/as3/as3_vm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <new>
#include <math.h>
#include <intrin.h>
#include <stdlib.h>
#include <stddef.h>
#include <new.h>
#include <xmmintrin.h>

// @f4 0x14208fc00  Scaleform/gfx/as3/as3_movieroot.cpp:3005
namespace ns_Scaleform_GFx_AS3_EventChains_Dispatch {
// src: PC_PDB_2019 0x14208fc00 (function name, parameter and local names)
// src: PDB 1.10.155 (class, struct, member, method, enumerator and parameter names, layouts, base classes, template
// arguments)
namespace Scaleform
{
    class SysAllocPaged;
    struct AllocInfo;

    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(size_t, SysAllocPaged*) = 0;
        virtual void DestroyArena(size_t) = 0;
        virtual bool ArenaIsEmpty(size_t) = 0;
        virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&) = 0;
        virtual void SetLimitHandler(LimitHandler*) = 0;
        virtual void SetLimit(size_t) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t, const AllocInfo*) = 0;
        virtual void* Alloc(size_t, size_t, const AllocInfo*) = 0;
        virtual void* Realloc(void*, size_t) = 0;
        virtual void Free(void*) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (Free)
    class Memory
    {
    public:
        static void Free(void* memory) { Scaleform_Memory_pGlobalHeap->Free(memory); }
    };

    // src: PDB 1.10.155 (operator delete)
    template <int Id>
    class NewOverrideBase
    {
    public:
        void operator delete(void* block) { Memory::Free(block); }
    };

    // src: PDB 1.10.155 (member, constructors, destructor, Clear, the conversion to a pointer, the member access)
    template <class Element>
    class Ptr
    {
    public:
        Ptr(Element* object)
        {
            if (object)
            {
                object->AddRef();
            }
            pObject = object;
        }

        Ptr(const Ptr& src)
        {
            if (src.pObject)
            {
                src.pObject->AddRef();
            }
            pObject = src.pObject;
        }

        ~Ptr()
        {
            if (pObject)
            {
                pObject->Release();
            }
        }

        void Clear()
        {
            if (pObject)
            {
                pObject->Release();
            }
            pObject = 0;
        }

        operator Element*() const { return pObject; }
        Element* operator->() const { return pObject; }

    private:
        Element* pObject;
    };

    // src: PDB 1.10.155 (slot 0, member, GetRefCount)
    class RefCountNTSImplCore
    {
    public:
        virtual ~RefCountNTSImplCore();

        int GetRefCount() const { return RefCount; }

    protected:
        mutable int RefCount;
    };

    // src: PDB 1.10.155 (base, AddRef, Release)
    class RefCountNTSImpl : public RefCountNTSImplCore
    {
    public:
        void AddRef() const { RefCount++; }
        void Release() const;
    };

    class WeakPtrProxy;

    // src: PDB 1.10.155 (base, member)
    class RefCountWeakSupportImpl : public RefCountNTSImpl
    {
    private:
        WeakPtrProxy* pWeakProxy;
    };

    // src: PDB 1.10.155 (base, members, IsAlive, GetObject, AddRef, Release): stays behind when its object dies
    class WeakPtrProxy : public NewOverrideBase<2>
    {
    public:
        bool IsAlive() const { return pObject != 0; }
        RefCountWeakSupportImpl* GetObject() const { return pObject; }

        void AddRef() { RefCount++; }
        void Release()
        {
            if (--RefCount == 0)
            {
                delete this;
            }
        }

    private:
        int RefCount;
        RefCountWeakSupportImpl* pObject;
    };

    // src: PDB 1.10.155 (member, comparison with a pointer, the conversion to a Ptr, GetObjectThroughProxy)
    template <class Element>
    class WeakPtr
    {
    public:
        bool operator==(Element* ptr) { return GetObjectThroughProxy() == ptr; }

        operator Ptr<Element>() const { return Ptr<Element>(GetObjectThroughProxy()); }

    private:
        // the object, or none once it has died (the proxy is then let go) or is dying
        Element* GetObjectThroughProxy() const
        {
            Element* object = 0;

            if (pProxy)
            {
                if (pProxy->IsAlive())
                {
                    object = (Element*)pProxy->GetObject();
                    if (object->GetRefCount() == 0)
                    {
                        object = 0;
                    }
                }
                else
                {
                    pProxy.Clear();
                }
            }
            return object;
        }

        mutable Ptr<WeakPtrProxy> pProxy;
    };

    // src: PDB 1.10.155 (base)
    template <class Parent, int Id>
    class RefCountBaseStatImpl : public Parent
    {
    };

    // src: PDB 1.10.155 (base)
    template <class Owner, int Id>
    class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Id>
    {
    };

    // src: PDB 1.10.155 (members, GetPtr)
    template <class Element>
    class AutoPtr
    {
    public:
        Element* GetPtr() const { return pObject; }

    private:
        Element* pObject;
        bool Owner;
    };

    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <int Id>
    class AllocatorBaseLH
    {
    };

    // src: PDB 1.10.155 (Destruct, CopyArrayForward): elements that may be moved in memory
    template <class Element>
    class ConstructorMov
    {
    public:
        static void Destruct(Element* item) { item->~Element(); }
        static void CopyArrayForward(Element* to, const Element* from, unsigned __int64 elementCount)
        {
            memmove(to, from, elementCount * sizeof(Element));
        }
    };

    // src: PDB 1.10.155 (bases)
    template <class Element, int Id>
    struct AllocatorLH : AllocatorBaseLH<Id>, ConstructorMov<Element>
    {
    };

    // src: PDB 1.10.155 (members, ResizeNoConstruct)
    template <class Element, class Store, class Growth>
    struct ArrayDataBase
    {
        void ResizeNoConstruct(const void* heapOwner, unsigned __int64 elementCount);

        Element* Data;
        unsigned __int64 Size;
        Growth Policy;
    };

    // src: PDB 1.10.155 (base, Resize): the array itself is the address that names its heap
    template <class Element, class Store, class Growth>
    struct ArrayData : public ArrayDataBase<Element, Store, Growth>
    {
        void Resize(unsigned __int64 elementCount) { this->ResizeNoConstruct(this, elementCount); }
    };

    template <class Contents> class ArrayBase;

    // src: PDB 1.10.155 (member, GetSize, operator[], Clear, RemoveAt)
    template <class Element, class Store, class Growth>
    class ArrayBase<ArrayData<Element, Store, Growth> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        Element& operator[](unsigned __int64 slot) { return Data.Data[slot]; }

        void Clear() { Data.Resize(0); }

        // takes out one element; the ones after it move down
        void RemoveAt(unsigned __int64 slot)
        {
            if (Data.Size == 1)
            {
                Clear();
            }
            else
            {
                Store::Destruct(Data.Data + slot);
                Store::CopyArrayForward(Data.Data + slot, Data.Data + slot + 1, Data.Size - 1 - slot);
                --Data.Size;
            }
        }

    private:
        ArrayData<Element, Store, Growth> Data;
    };

    // src: PDB 1.10.155 (base)
    template <class Element, int Id, class Growth>
    class ArrayLH : public ArrayBase<ArrayData<Element, AllocatorLH<Element, Id>, Growth> >
    {
    };

    // src: PDB 1.10.155 (operator()): the key itself
    template <class KeyType>
    class IdentityHash
    {
    public:
        unsigned __int64 operator()(const KeyType& value) const { return (unsigned __int64)value; }
    };

    // src: PDB 1.10.155 (members, GetHash, CalcHash, operator==, NodeHashF, NodeAltHashF): a key and its value
    template <class KeyType, class MappedType, class HashFunction>
    struct HashNode
    {
        template <class Wanted>
        bool operator==(const Wanted& other) const { return First == other; }

        template <class Wanted>
        static unsigned __int64 CalcHash(const Wanted& lookup) { return HashFunction()(lookup); }

        unsigned __int64 GetHash() const { return HashFunction()(First); }

        struct NodeHashF
        {
            template <class Item>
            unsigned __int64 operator()(const Item& item) const { return item.GetHash(); }
        };

        struct NodeAltHashF
        {
            template <class Item>
            unsigned __int64 operator()(const Item& item) const { return HashNode::CalcHash(item); }
        };

        KeyType First;
        MappedType Second;
    };

    // src: PDB 1.10.155 (members, IsEmpty, GetCachedHash): an entry that recomputes its hash; -2 marks it unused
    template <class KeyedNode, class HashFunction>
    class HashsetNodeEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        unsigned __int64 GetCachedHash(unsigned __int64 mask) const { return HashFunction()(Value) & mask; }

        __int64 NextInChain;
        KeyedNode Value;
    };

    // src: PDB 1.10.155 (member, TableType with its members, GetAlt, findIndexAlt, findIndexCore, E): an open hash
    // table; the entries follow the table header in memory
    template <class Element, class HashFunction, class AltHashFunction, class Store, class EntryType>
    class HashSetBase
    {
    public:
        template <class Wanted>
        Element* GetAlt(const Wanted& wanted)
        {
            __int64 found = findIndexAlt(wanted);
            if (found >= 0)
            {
                return &E(found).Value;
            }
            return 0;
        }

    private:
        template <class Wanted>
        __int64 findIndexAlt(const Wanted& wanted) const
        {
            if (pTable == 0)
            {
                return -1;
            }
            unsigned __int64 hash = AltHashFunction()(wanted) & pTable->SizeMask;
            return findIndexCore(wanted, hash);
        }

        // the entry holding the key, found through the chain that starts at its own bucket
        template <class Wanted>
        __int64 findIndexCore(const Wanted& wanted, unsigned __int64 hash) const
        {
            unsigned __int64 position = hash;
            const EntryType* entry = &E(position);

            if (entry->IsEmpty() || (entry->GetCachedHash(pTable->SizeMask) != position))
            {
                return -1;
            }

            for (;;)
            {
                if (entry->GetCachedHash(pTable->SizeMask) == hash && entry->Value == wanted)
                {
                    return position;
                }

                position = entry->NextInChain;
                if (position == (unsigned __int64)-1)
                {
                    break;
                }

                entry = &E(position);
            }
            return -1;
        }

        EntryType& E(unsigned __int64 position) { return *(((EntryType*)(pTable + 1)) + position); }
        const EntryType& E(unsigned __int64 position) const { return *(((EntryType*)(pTable + 1)) + position); }

        struct TableType
        {
            unsigned __int64 EntryCount;
            unsigned __int64 SizeMask;
        };

        TableType* pTable;
    };

    // src: PDB 1.10.155 (base)
    template <class Element, class HashFunction, class AltHashFunction, class Store, class EntryType>
    class HashSet : public HashSetBase<Element, HashFunction, AltHashFunction, Store, EntryType>
    {
    };

    // src: PDB 1.10.155 (member, Get): a map from keys to values
    template <class KeyType, class MappedType, class HashFunction, class Store, class KeyedNode, class EntryType,
              class ContainerType = HashSet<KeyedNode, typename KeyedNode::NodeHashF, typename KeyedNode::NodeAltHashF,
                                            Store, EntryType> >
    class Hash
    {
    public:
        // the value under the key, none without one
        MappedType* Get(const KeyType& wanted)
        {
            KeyedNode* node = mHash.GetAlt(wanted);
            return node ? &node->Second : 0;
        }

    private:
        ContainerType mHash;
    };

    // src: PDB 1.10.155 (base)
    template <class KeyType, class MappedType, class HashFunction, int Id, class KeyedNode, class EntryType>
    class HashLH : public Hash<KeyType, MappedType, HashFunction, AllocatorLH<KeyType, Id>, KeyedNode, EntryType>
    {
    };

    // src: PDB 1.10.155 (base)
    template <class KeyType, class MappedType, class HashFunction, int Id>
    class HashUncachedLH
        : public HashLH<KeyType, MappedType, HashFunction, Id, HashNode<KeyType, MappedType, HashFunction>,
                        HashsetNodeEntry<HashNode<KeyType, MappedType, HashFunction>,
                                         typename HashNode<KeyType, MappedType, HashFunction>::NodeHashF> >
    {
    };

    // src: PDB 1.10.155 (base)
    template <class KeyType, class MappedType, int Id, class HashFunction>
    class HashIdentityLH : public HashUncachedLH<KeyType, MappedType, HashFunction, Id>
    {
    };

    // src: PDB 1.10.155 (member, constructor)
    class KeyModifiers
    {
    public:
        KeyModifiers() : States(0) {}

    private:
        unsigned char States;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (members, the event codes, constructor): an event and its input details
        class EventId
        {
        public:
            enum IdCode
            {
                Event_Invalid = 0
            };

            EventId(unsigned long id)
                : Id(id), WcharCode(0), KeyCode(0), AsciiCode(0), RollOverCnt(0), MouseWheelDelta(0)
            {
                ControllerIndex = -1;
            }

        private:
            unsigned long Id;
            unsigned long WcharCode;
            unsigned long KeyCode;
            union
            {
                unsigned char AsciiCode;
                unsigned char ButtonId;
                unsigned int TouchID;
            };
            unsigned char RollOverCnt;
            union
            {
                char ControllerIndex;
                char MouseIndex;
                char KeyboardIndex;
            };
            KeyModifiers KeysState;
            char MouseWheelDelta;
        };

        // src: PDB 1.10.155 (slot 0)
        class AvmDisplayObjBase
        {
        public:
            virtual ~AvmDisplayObjBase();
        };

        // src: PDB 1.10.155 (bases, member, GetAvmObjImpl): the display object's ActionScript side sits
        // AvmObjOffset four-byte units into it
        class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, 322>
        {
        public:
            AvmDisplayObjBase* GetAvmObjImpl()
            {
                return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned int*>(this) + AvmObjOffset);
            }

        private:
            uint8_t unknown018[0x55];
            unsigned char AvmObjOffset;
        };

        // src: PDB 1.10.155 (base)
        class DisplayObject : public DisplayObjectBase
        {
        };

        namespace AS3
        {
            // src: PDB 1.10.155 (bases, FireEvent)
            class AvmDisplayObj : public AvmDisplayObjBase, public NewOverrideBase<323>
            {
            public:
                void FireEvent(const EventId& id);
            };

            // src: PDB 1.10.155 (function name and parameter): the ActionScript side of a display object, none for
            // none
            inline AvmDisplayObj* ToAvmDisplayObj(DisplayObject* po)
            {
                if (!po)
                {
                    return 0;
                }
                return static_cast<AvmDisplayObj*>(po->GetAvmObjImpl());
            }

            // src: PDB 1.10.155 (member, Dispatch): the display objects listening to each event
            class EventChains
            {
            public:
                typedef ArrayLH<WeakPtr<DisplayObject>, 2, ArrayDefaultPolicy> Chain;

                void Dispatch(EventId::IdCode evtId);

            private:
                HashIdentityLH<int, AutoPtr<Chain>, 2, IdentityHash<int> > Chains;
            };

            // Fires the event at every display object of its chain still alive; the entries of dead ones are taken
            // out on the way.
            void EventChains::Dispatch(EventId::IdCode evtId)
            {
                AutoPtr<Chain>* listeners = Chains.Get(evtId);
                if (listeners)
                {
                    Chain* entries = listeners->GetPtr();
                    for (unsigned __int64 position = 0; position < entries->GetSize();)
                    {
                        if ((*entries)[position] == 0)
                        {
                            entries->RemoveAt(position);
                            continue;
                        }
                        EventId evt(evtId);
                        Ptr<DisplayObject> target = (*entries)[position];
                        ToAvmDisplayObj(target)->FireEvent(evt);
                        ++position;
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_EventChains_Dispatch

// @f4 0x14209a680  Scaleform/gfx/as3/as3_movieroot.cpp:2777
namespace ns_Scaleform_GFx_AS3_MovieRoot_FindExtensionContexts {
namespace Scaleform {

struct MemoryHeap
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Free(void* pMem);   // slot 0x60 (placeholders above are unused slots)
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap
typedef unsigned __int64 UPInt;

namespace GFx {

struct ASStringManager;

struct ASStringNode
{
    const char*      pData;
    ASStringManager* pManager;
    uint64_t         uiUnknown10;   // meaning unknown
    uint64_t         uiUnknown18;   // meaning unknown
    uint32_t         Size;
};

struct ASStringManager
{
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;
    uint64_t uiUnknown10;
    uint64_t uiUnknown18;
    uint64_t uiUnknown20;
    uint64_t uiUnknown28;
    uint64_t uiUnknown30;
    uint64_t uiUnknown38;
    uint64_t uiUnknown40;
    uint64_t uiUnknown48;
    uint64_t uiUnknown50;
    uint64_t uiUnknown58;
    uint64_t uiUnknown60;
    ASStringNode EmptyStringNode;   // shared empty-string node, at 0x68
};

struct ASConstString
{
    ASStringNode* pNode;
};

struct ASString : ASConstString
{
};

namespace AS3 {

namespace Instances { namespace fl_external {
struct ExtensionContext
{
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;
    uint64_t uiUnknown10;
    uint64_t uiUnknown18;
    uint64_t uiUnknown20;
    uint64_t uiUnknown28;
    uint64_t uiUnknown30;
    uint64_t uiUnknown38;
    uint64_t uiUnknown40;
    uint64_t uiUnknown48;
    uint64_t uiUnknown50;
    ASString ExtensionID;
    ASString ContextType;
};
} }

} // namespace AS3
} // namespace GFx

// Reduced form of the Scaleform SDK array templates (Kernel/SF_Array.h).
struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void  SetCapacity(UPInt capacity) { Capacity = capacity; }
    UPInt Capacity;
};

template<class T>
struct ArrayDataLH
{
    void Reserve(UPInt newCapacity)
    {
        if (newCapacity == 0) {
            if (Data) {
                Scaleform_Memory_pGlobalHeap->Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
    }

    void Resize(UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(newSize);
        }
        Size = newSize;
    }

    T*                 Data;
    UPInt              Size;
    ArrayDefaultPolicy Policy;
};

template<class T>
struct ArrayLH
{
    UPInt GetSize() const { return Data.Size; }
    T& operator[](UPInt index) { return Data.Data[index]; }
    void Clear() { Data.Resize(0); }

    void RemoveAt(UPInt index)
    {
        if (Data.Size == 1) {
            Clear();
        } else {
            memmove(Data.Data + index, Data.Data + index + 1, sizeof(T) * (Data.Size - 1 - index));
            --Data.Size;
        }
    }

    ArrayDataLH<T> Data;
};

template<class C>
struct AutoPtr
{
    C*   GetPtr() const     { return pObject; }
    C*   operator->() const { return pObject; }
    C&   operator*() const  { return *pObject; }

    C*   pObject;
    bool Owner;
};

namespace GFx {
namespace AS3 {

namespace Instances { namespace fl_sensors {
struct Accelerometer;
struct Geolocation;
} }

struct MovieRoot
{
    // Bases ASMovieRootBase, FlashUI, KeyboardState::IListener and the members MemContext .. Flags
    // (pdb offsets 0x40 .. 0x470); none of them is used here.
    uint8_t Base[0x478];
    AutoPtr<ArrayLH<Instances::fl_sensors::Accelerometer*> >         AccelerometerArray;
    AutoPtr<ArrayLH<Instances::fl_sensors::Geolocation*> >           GeolocationArray;
    AutoPtr<ArrayLH<Instances::fl_external::ExtensionContext*> >     ExtensionContextArray;

    unsigned __int64 FindExtensionContexts(ASString const& extensionID, ASString const& contextType);
};

} } }


// src: PC_PDB_2019 0x14209a680
unsigned __int64 Scaleform::GFx::AS3::MovieRoot::FindExtensionContexts(Scaleform::GFx::ASString const& extensionID, Scaleform::GFx::ASString const& contextType)
{
    if (ExtensionContextArray.GetPtr()) {
        for (__int64 i = (__int64)ExtensionContextArray->GetSize() - 1; i >= 0; i--) {
            Instances::fl_external::ExtensionContext* ctx = (*ExtensionContextArray)[i];
            if (!ctx) {
                ExtensionContextArray->RemoveAt(i);
            } else if (extensionID.pNode == ctx->ExtensionID.pNode) {
                ASStringNode* node = ctx->ContextType.pNode;
                if (contextType.pNode == node)
                    return i;
                if (contextType.pNode->Size == 0 && node == &node->pManager->EmptyStringNode)
                    return i;
            }
        }
    }
    return (unsigned __int64)-1;
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_FindExtensionContexts

// @f4 0x14209ef90  Scaleform/gfx/as3/as3_movieroot.cpp:467
namespace ns_Scaleform_GFx_AS3_MovieRoot_GenerateMouseEvents {
// src: PC_PDB_2019 0x14209ef90 (function name, parameter name, the locals st, evt and mouseUpEvt)
// src: PDB 1.10.155 (class, struct, enumeration, member, method names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
struct AllocInfo;
class SysAllocPaged;

// src: PDB 1.10.155 (class and its slots up to Free)
class MemoryHeap
{
public:
struct HeapDesc;
struct LimitHandler;

virtual ~MemoryHeap();
virtual void CreateArena(size_t, SysAllocPaged*) = 0;
virtual void DestroyArena(size_t) = 0;
virtual bool ArenaIsEmpty(size_t) = 0;
virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&) = 0;
virtual void SetLimitHandler(LimitHandler*) = 0;
virtual void SetLimit(size_t) = 0;
virtual void AddRef() = 0;
virtual void Release() = 0;
virtual void* Alloc(size_t, const AllocInfo*) = 0;
virtual void* Alloc(size_t, size_t, const AllocInfo*) = 0;
virtual void* Realloc(void*, size_t) = 0;
virtual void Free(void*) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

// src: PDB 1.10.155 (Free)
class Memory
{
public:
static void Free(void* memory) { Scaleform_Memory_pGlobalHeap->Free(memory); }
};

// src: PDB 1.10.155 (class template, the delete operator)
template <int Tag>
class NewOverrideBase
{
public:
static void operator delete(void* ptr) { Memory::Free(ptr); }
};

// src: PDB 1.10.155 (class template, member pObject, the constructors, the destructor, the assignments, the accessors); the library declares every member SF_INLINE (forced inline), written here as the plain keyword
template <class Elem>
class Ptr
{
public:
__forceinline Ptr() : pObject(0) {}
__forceinline Ptr(Elem& r) : pObject(&r) {}
__forceinline Ptr(Elem* pobj)
{
    if (pobj)
        pobj->AddRef();
    pObject = pobj;
}
__forceinline Ptr(const Ptr& src)
{
    if (src.pObject)
        src.pObject->AddRef();
    pObject = src.pObject;
}

__forceinline ~Ptr()
{
    if (pObject)
        pObject->Release();
}

__forceinline bool operator==(const Ptr& other) const { return pObject == other.pObject; }
__forceinline bool operator!=(const Ptr& other) const { return pObject != other.pObject; }
__forceinline bool operator==(Elem* pother) const { return pObject == pother; }
__forceinline bool operator!=(Elem* pother) const { return pObject != pother; }

__forceinline const Ptr& operator=(const Ptr& src)
{
    if (src.pObject)
        src.pObject->AddRef();
    if (pObject)
        pObject->Release();
    pObject = src.pObject;
    return *this;
}

__forceinline const Ptr& operator=(Elem* psrc)
{
    if (psrc)
        psrc->AddRef();
    if (pObject)
        pObject->Release();
    pObject = psrc;
    return *this;
}

__forceinline const Ptr& operator=(Elem& src)
{
    if (pObject)
        pObject->Release();
    pObject = &src;
    return *this;
}

__forceinline void Clear()
{
    if (pObject)
        pObject->Release();
    pObject = 0;
}

__forceinline Elem* GetPtr() const { return pObject; }
__forceinline Elem& operator*() const { return *pObject; }
__forceinline Elem* operator->() const { return pObject; }
__forceinline operator Elem*() const { return pObject; }

private:
Elem* pObject;
};

// src: PDB 1.10.155 (class template, members pObject and Owner, the accessors)
template <class Elem>
class AutoPtr
{
public:
Elem* GetPtr() const { return pObject; }

private:
Elem* pObject;
bool Owner;
};

// src: PDB 1.10.155 (struct, member Capacity)
struct ArrayDefaultPolicy
{
ArrayDefaultPolicy() : Capacity(0) {}

size_t Capacity;
};

// src: PDB 1.10.155 (class template, the construction, the destruction and the moves of an element)
template <class T>
class ConstructorMov
{
public:
static void Construct(void* p) { ::new (p) T; }
static void Construct(void* p, const T& source) { ::new (p) T(source); }

static void ConstructArray(void* p, size_t count)
{
    unsigned char* pdata = static_cast<unsigned char*>(p);

    for (size_t i = 0; i < count; ++i, pdata += sizeof(T))
        Construct(pdata);
}

static void CopyArrayBackward(T* dst, const T* src, size_t count) { memmove(dst, src, count * sizeof(T)); }
};

// src: PDB 1.10.155 (class template, the local-heap array allocator; its members are not used here)
template <int StatTag>
class AllocatorBaseLH
{
};

// src: PDB 1.10.155 (struct template, bases)
template <class T, int StatTag>
struct AllocatorLH : public AllocatorBaseLH<StatTag>, public ConstructorMov<T>
{
};

// src: PDB 1.10.155 (struct template, members Data, Size and Policy, ResizeNoConstruct)
template <class T, class AllocType, class PolicyType>
struct ArrayDataBase
{
typedef T ValueType;

ArrayDataBase() : Data(0), Size(0) {}

void ResizeNoConstruct(const void* pheapAddr, size_t newSize);

T* Data;
size_t Size;
PolicyType Policy;
};

// src: PDB 1.10.155 (struct template, base, Resize)
template <class T, class AllocType, class PolicyType>
struct ArrayData : ArrayDataBase<T, AllocType, PolicyType>
{
void Resize(size_t newSize)
{
    size_t oldSize = this->Size;

    this->ResizeNoConstruct(this, newSize);

    if (newSize > oldSize)
        AllocType::ConstructArray(this->Data + oldSize, newSize - oldSize);
}
};

// src: PDB 1.10.155 (class template, member Data, GetSize, Clear, PopBack, InsertAt, operator[])
template <class DataType>
class ArrayBase
{
public:
typedef typename DataType::ValueType ValueType;
typedef ConstructorMov<ValueType> AllocatorType;

size_t GetSize() const { return Data.Size; }
void Clear() { Data.Resize(0); }
void PopBack(size_t count = 1) { Data.Resize(Data.Size - count); }

void InsertAt(size_t index, const ValueType& val)
{
    Data.Resize(Data.Size + 1);

    if (index < Data.Size - 1)
        AllocatorType::CopyArrayBackward(Data.Data + index + 1, Data.Data + index, Data.Size - 1 - index);

    AllocatorType::Construct(Data.Data + index, val);
}

ValueType& operator[](size_t index) { return Data.Data[index]; }

protected:
DataType Data;
};

// src: PDB 1.10.155 (class template, base)
template <class T, int StatTag, class Policy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, StatTag>, Policy> >
{
};

// src: PDB 1.10.155 (class, the reference count with its virtual destructor; the non-thread-safe counter is released out of line)
class RefCountNTSImplCore
{
public:
virtual ~RefCountNTSImplCore();

int GetRefCount() const { return RefCount; }

protected:
int RefCount;
};

// src: PDB 1.10.155 (class, base, AddRef, Release)
class RefCountNTSImpl : public RefCountNTSImplCore
{
public:
__forceinline void AddRef() const { const_cast<RefCountNTSImpl*>(this)->RefCount++; }
void Release() const;
};

// src: PDB 1.10.155 (class, the thread-safe reference count with its virtual destructor)
class RefCountImplCore
{
public:
virtual ~RefCountImplCore();

protected:
volatile int RefCount;
};

// src: PDB 1.10.155 (class, base)
class RefCountImpl : public RefCountImplCore
{
};

class WeakPtrProxy;

// src: PDB 1.10.155 (class, base, member pWeakProxy, CreateWeakProxy)
class RefCountWeakSupportImpl : public RefCountNTSImpl
{
public:
virtual ~RefCountWeakSupportImpl();

WeakPtrProxy* CreateWeakProxy() const;

protected:
WeakPtrProxy* pWeakProxy;
};

// src: PDB 1.10.155 (class template, base)
template <class ParentT, int StatTag>
class RefCountBaseStatImpl : public ParentT
{
};

// src: PDB 1.10.155 (class template, bases)
template <class T, int StatTag>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatTag>
{
};

// src: PDB 1.10.155 (class template, base)
template <class T, int StatTag>
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, StatTag>
{
};

// src: PDB 1.10.155 (class, base, members RefCount and pObject, AddRef, Release, the object accessors); the library declares the AddRef and Release SF_INLINE
class WeakPtrProxy : public NewOverrideBase<2>
{
public:
__forceinline bool IsAlive() const { return pObject != 0; }
RefCountWeakSupportImpl* GetObject() const { return pObject; }

__forceinline void AddRef() { RefCount++; }

__forceinline void Release()
{
    RefCount--;

    if (RefCount == 0)
        delete this;
}

private:
int RefCount;
RefCountWeakSupportImpl* pObject;
};

// src: PDB 1.10.155 (class template, member pProxy, the conversion to a strong pointer)
template <class Elem>
class WeakPtr
{
public:
WeakPtr() {}

__forceinline void operator=(Elem* ptr)
{
    if (ptr)
        pProxy = *ptr->CreateWeakProxy();
    else
        pProxy.Clear();
}

operator Ptr<Elem>() const { return Ptr<Elem>(GetObjectThroughProxy()); }

private:
__forceinline Elem* GetObjectThroughProxy() const
{
    Elem* pobject = 0;

    if (pProxy)
    {
        if (pProxy->IsAlive())
        {
            pobject = static_cast<Elem*>(pProxy->GetObject());

            if (pobject->GetRefCount() == 0)
                pobject = 0;
        }
        else
            pProxy.Clear();
    }

    return pobject;
}

mutable Ptr<WeakPtrProxy> pProxy;
};

// src: PDB 1.10.155 (class, member States, the constructors)
class KeyModifiers
{
public:
enum
{
    Initialized_Bit = 0x80
};

KeyModifiers() : States(0) {}
KeyModifiers(unsigned char st) : States(static_cast<unsigned char>(st | Initialized_Bit)) {}

unsigned char States;
};

// src: PDB 1.10.155 (class, the tick counter)
class Timer
{
public:
static unsigned __int64 GetTicks();
};

namespace Render
{
// src: PDB 1.10.155 (class template, members x and y)
template <class T>
class Point
{
public:
Point() : x(0), y(0) {}
Point(T v) : x(v), y(v) {}
Point(const Point& p) : x(p.x), y(p.y) {}

Point& operator=(const Point& p)
{
x = p.x;
y = p.y;
return *this;
}

T x, y;
};
}

namespace GFx
{
class InteractiveObject;
class AvmInteractiveObjBase;
class ASMovieRootBase;
class ASSupport;

// src: PDB 1.10.155 (class template, the logging base of a display object)
template <class T>
class LogBase
{
public:
virtual ~LogBase();
virtual bool IsVerboseActionErrors() const;
};

// src: PDB 1.10.155 (class, the event identifier with its mouse and keyboard members)
class EventId
{
public:
enum IdCode
{
Event_Invalid,
Event_MouseMove = 0x000008,
Event_MouseDown = 0x000010,
Event_MouseUp = 0x000020,
Event_ReleaseOutside = 0x001000,
Event_RollOver = 0x002000,
Event_RollOut = 0x004000,
Event_DragOver = 0x008000,
Event_DragOut = 0x010000,
Event_MouseOver = 0x100000A,
Event_MouseOut = 0x100000B,
Event_Click = 0x100000C,
Event_DoubleClick = 0x100000D,
Event_MouseWheel = 0x100000E
};

EventId(unsigned long id) : Id(id), WcharCode(0), KeyCode(0), AsciiCode(0), RollOverCnt(0), MouseWheelDelta(0)
{
ControllerIndex = -1;
}

unsigned long Id;
unsigned long WcharCode;
unsigned long KeyCode;

union
{
unsigned char AsciiCode;
unsigned char ButtonId;
unsigned int TouchID;
};

unsigned char RollOverCnt;

union
{
char ControllerIndex;
char MouseIndex;
char KeyboardIndex;
};

KeyModifiers KeysState;
char MouseWheelDelta;
};

// src: PDB 1.10.155 (class, base, the constructor)
class ButtonEventId : public EventId
{
public:
ButtonEventId(unsigned long id, int mouseIndex = -1, unsigned rollOverCnt = 0, unsigned char buttonId = 0) : EventId(id)
{
ButtonId = buttonId;
MouseIndex = static_cast<char>(mouseIndex);
RollOverCnt = static_cast<unsigned char>(rollOverCnt);
}
};

// src: PDB 1.10.155 (class, base, the listener interface and its slots, the members pListener, KeyboardIndex, Keymap and Toggled; the key queue is a gap; the modifiers accessor is called out of line)
class KeyboardState : public RefCountBase<KeyboardState, 2>
{
public:
class IListener
{
public:
virtual ~IListener();
virtual void OnKeyDown(InteractiveObject* pmovie, const EventId& evt, int keyMask) = 0;
virtual void OnKeyUp(InteractiveObject* pmovie, const EventId& evt, int keyMask) = 0;
virtual void Update(const EventId& evt) = 0;
};

KeyModifiers GetKeyModifiers() const;

IListener* pListener;
unsigned char gap018[0x64c];
unsigned char KeyboardIndex;
unsigned char Keymap[29];
bool Toggled[3];
};

// src: PDB 1.10.155 (class, the mouse state with the members the events read)
class MouseState
{
public:
enum MouseButtonMask
{
MouseButton_Left = 1
};

Ptr<InteractiveObject> GetActiveEntity() const { return *const_cast<WeakPtr<InteractiveObject>*>(&ActiveEntity); }
Ptr<InteractiveObject> GetTopmostEntity() const { return *const_cast<WeakPtr<InteractiveObject>*>(&TopmostEntity); }
Ptr<InteractiveObject> GetMouseButtonDownEntity(unsigned buttonIdx) const;

void SetActiveEntity(InteractiveObject* pch) { ActiveEntity = pch; }
void SetMouseButtonDownEntity(unsigned buttonIdx, InteractiveObject* pch);

bool IsMouseMoved() const { return MouseMoved; }
void SetMouseInsideEntityLast(bool f) { MouseInsideEntityLast = f; }
bool IsMouseInsideEntityLast() const { return MouseInsideEntityLast; }
void ResetMouseMovedState()
{
MouseMoved = false;
WheelDelta = 0;
}

unsigned GetButtonsState() const { return CurButtonsState; }
unsigned GetPrevButtonsState() const { return PrevButtonsState; }
Render::Point<float> GetLastPosition() const { return LastPosition; }
int GetWheelDelta() const { return WheelDelta; }

WeakPtr<InteractiveObject> TopmostEntity;
WeakPtr<InteractiveObject> PrevTopmostEntity;
WeakPtr<InteractiveObject> ActiveEntity;
ArrayLH<WeakPtr<InteractiveObject>, 2, ArrayDefaultPolicy> MouseButtonDownEntities;
unsigned int CurButtonsState;
unsigned int PrevButtonsState;
Render::Point<float> LastPosition;
unsigned int mPresetCursorType;
unsigned int CursorType;
int WheelDelta;
bool TopmostEntityIsNull : 1;
bool PrevTopmostEntityWasNull : 1;
bool MouseInsideEntityLast : 1;
bool MouseMoved : 1;
bool Activated : 1;
};

// src: PDB 1.10.155 (class, vtable of the interface to the script machine)
class AvmDisplayObjBase
{
public:
virtual ~AvmDisplayObjBase();
virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase() = 0;
virtual void unknown010() = 0;
virtual void unknown018() = 0;
virtual void unknown020() = 0;
virtual void unknown028() = 0;
virtual void unknown030() = 0;
virtual void unknown038() = 0;
virtual void unknown040() = 0;
virtual void unknown048() = 0;
virtual void unknown050() = 0;
virtual void unknown058() = 0;
};

// src: PDB 1.10.155 (class, base)
class AvmInteractiveObjBase : public AvmDisplayObjBase
{
public:
virtual void unknown060() = 0;
virtual void unknown068() = 0;
virtual void unknown070() = 0;
virtual void unknown078() = 0;
virtual void unknown080() = 0;
virtual void unknown088() = 0;
virtual void unknown090() = 0;
virtual void unknown098() = 0;
virtual void unknown0a0() = 0;
virtual void unknown0a8() = 0;
};

// src: PDB 1.10.155 (class, bases, members, the slots up to GetType and the members the mouse events read)
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, 322>, public LogBase<DisplayObjectBase>
{
public:
enum
{
Mask_Unloaded = 0x10
};

virtual void unknown008();
virtual void unknown010();
virtual void unknown018();
virtual void unknown020();
virtual void unknown028();
virtual void unknown030();
virtual void unknown038();
virtual void unknown040();
virtual void unknown048();
virtual void unknown050();
virtual void unknown058();
virtual void unknown060();
virtual void unknown068();
virtual void unknown070();
virtual void unknown078();
virtual void unknown080();
virtual void unknown088();
virtual void unknown090();
virtual void unknown098();
virtual void unknown0a0();
virtual void unknown0a8();
virtual void unknown0b0();
virtual void unknown0b8();
virtual void unknown0c0();
virtual void unknown0c8();
virtual void unknown0d0();
virtual void unknown0d8();
virtual void unknown0e0();
virtual void unknown0e8();
virtual void unknown0f0();
virtual void unknown0f8();
virtual void unknown100();
virtual void unknown108();
virtual void unknown110();
virtual void unknown118();
virtual void unknown120();
virtual void unknown128();
virtual void unknown130();
virtual void unknown138();
virtual void unknown140();
virtual void unknown148();
virtual void unknown150();
virtual void unknown158();
virtual void unknown160();
virtual void unknown168();
virtual void unknown170();
virtual void unknown178();
virtual void unknown180();
virtual void unknown188();
virtual void unknown190();
virtual void unknown198();
virtual void unknown1a0();
virtual void unknown1a8();
virtual void unknown1b0();
virtual void unknown1b8();
virtual void unknown1c0();
virtual void unknown1c8();
virtual void unknown1d0();
virtual void unknown1d8();
virtual void unknown1e0();
virtual void unknown1e8();
virtual void unknown1f0();
virtual void unknown1f8();
virtual void unknown200();
virtual void unknown208();
virtual void unknown210();
virtual void unknown218();
virtual void unknown220();
virtual void unknown228();
virtual void unknown230();
virtual void unknown238();
virtual void unknown240();
virtual void unknown248();
virtual void unknown250();
virtual void unknown258();
virtual void unknown260();
virtual void unknown268();
virtual void unknown270();
virtual void unknown278();
virtual void unknown280();
virtual int GetType() const;

bool IsUnloaded() const { return (Flags & Mask_Unloaded) != 0; }
bool IsAncestor(DisplayObjectBase* ch) const;
InteractiveObject* GetParent() const { return pParent; }

AvmDisplayObjBase* GetAvmObjImpl()
{
return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned int*>(this) + AvmObjOffset);
}

ASMovieRootBase* pASRoot;
unsigned int Id;
int Depth;
unsigned int CreateFrame;
InteractiveObject* pParent;
unsigned char gap040[0x2a];
unsigned short Flags;
unsigned char BlendMode;
unsigned char AvmObjOffset;
unsigned char gap06e[2];
};

// src: PDB 1.10.155 (class, base, members)
class DisplayObject : public DisplayObjectBase
{
public:
virtual void unknown290();
virtual void unknown298();
virtual void unknown2a0();

unsigned char gap070[0x20];
};

// src: PDB 1.10.155 (class, base, the slots after GetType, the flags, the roll-over counter and the mouse event slots)
class InteractiveObject : public DisplayObject
{
public:
enum
{
Mask_MouseDisabled = 0x001000
};

virtual void unknown2a8();
virtual void unknown2b0();
virtual void unknown2b8();
virtual void unknown2c0();
virtual void unknown2c8();
virtual void unknown2d0();
virtual void unknown2d8();
virtual void unknown2e0();
virtual void unknown2e8();
virtual void unknown2f0();
virtual void unknown2f8();
virtual void unknown300();
virtual void unknown308();
virtual void unknown310();
virtual void PropagateMouseEvent(const EventId& id);
virtual bool OnMouseEvent(const EventId& id);

bool IsMouseDisabledFlagSet() const { return (Flags & Mask_MouseDisabled) != 0; }
unsigned IncrementRollOverCnt() { return RollOverCnt++; }
unsigned DecrementRollOverCnt() { return (RollOverCnt != 0) ? --RollOverCnt : ~0u; }

AvmInteractiveObjBase* GetAvmIntObj() { return GetAvmObjImpl()->ToAvmInteractiveObjBase(); }

unsigned char gap090[0x28];
unsigned long Flags;
unsigned char gap0bc[4];
unsigned char RollOverCnt;
unsigned char gap0c1[0x17];
};

class MovieImpl;
}
}

namespace Scaleform
{
namespace GFx
{
// src: PDB 1.10.155 (class, the empty constants base)
class FileTypeConstants
{
};

// src: PDB 1.10.155 (class, base, the state bag interface: its vtable, GetStateBagImpl and the virtual destructor named)
class StateBag : public FileTypeConstants
{
public:
virtual StateBag* GetStateBagImpl() const;
virtual ~StateBag();
virtual void unknown010() = 0;
virtual void unknown018() = 0;
virtual void unknown020() = 0;
};

// src: PDB 1.10.155 (class, bases, the member pASMovieRoot and the vtable slots 1 to 67, unused ones by offset)
class Movie : public RefCountBase<Movie, 327>, public StateBag
{
public:
virtual ~Movie();
virtual void unknown008() = 0;
virtual void unknown010() = 0;
virtual void unknown018() = 0;
virtual void unknown020() = 0;
virtual void unknown028() = 0;
virtual void unknown030() = 0;
virtual void unknown038() = 0;
virtual void unknown040() = 0;
virtual void unknown048() = 0;
virtual void unknown050() = 0;
virtual void unknown058() = 0;
virtual void unknown060() = 0;
virtual void unknown068() = 0;
virtual void unknown070() = 0;
virtual void unknown078() = 0;
virtual void unknown080() = 0;
virtual void unknown088() = 0;
virtual void unknown090() = 0;
virtual void unknown098() = 0;
virtual void unknown0a0() = 0;
virtual void unknown0a8() = 0;
virtual void unknown0b0() = 0;
virtual void unknown0b8() = 0;
virtual void unknown0c0() = 0;
virtual void unknown0c8() = 0;
virtual void unknown0d0() = 0;
virtual void unknown0d8() = 0;
virtual void unknown0e0() = 0;
virtual void unknown0e8() = 0;
virtual void unknown0f0() = 0;
virtual void unknown0f8() = 0;
virtual void unknown100() = 0;
virtual void unknown108() = 0;
virtual void unknown110() = 0;
virtual void unknown118() = 0;
virtual void unknown120() = 0;
virtual void unknown128() = 0;
virtual void unknown130() = 0;
virtual void unknown138() = 0;
virtual void unknown140() = 0;
virtual void unknown148() = 0;
virtual void unknown150() = 0;
virtual void unknown158() = 0;
virtual void unknown160() = 0;
virtual void unknown168() = 0;
virtual void unknown170() = 0;
virtual void unknown178() = 0;
virtual void unknown180() = 0;
virtual void unknown188() = 0;
virtual void unknown190() = 0;
virtual void unknown198() = 0;
virtual void unknown1a0() = 0;
virtual void unknown1a8() = 0;
virtual void unknown1b0() = 0;
virtual void unknown1b8() = 0;
virtual void unknown1c0() = 0;
virtual void unknown1c8() = 0;
virtual void unknown1d0() = 0;
virtual void unknown1d8() = 0;
virtual void unknown1e0() = 0;
virtual void unknown1e8() = 0;
virtual void unknown1f0() = 0;
virtual void unknown1f8() = 0;
virtual void unknown200() = 0;
virtual void unknown208() = 0;
virtual void unknown210() = 0;
virtual void unknown218() = 0;

Ptr<ASMovieRootBase> pASMovieRoot;
};

// src: PDB 1.10.155 (class, base, the members the mouse events read, GetMouseState and GetKeyboardState, the drag state)
class MovieImpl : public Movie
{
public:
// src: PDB 1.10.155 (class, the drag state with its constructor)
class DragState
{
public:
DragState() : pCharacter(0), pTopmostEntity(0), LockCenter(false), Bound(false), BoundLT(0.0f), BoundRB(0.0f), CenterDelta(0.0f), MouseIndex(~0u)
{
}

InteractiveObject* pCharacter;
InteractiveObject* pTopmostEntity;
bool LockCenter;
bool Bound;
Render::Point<float> BoundLT;
Render::Point<float> BoundRB;
Render::Point<float> CenterDelta;
unsigned int MouseIndex;
};

MouseState* GetMouseState(unsigned mouseIndex)
{
if (mouseIndex >= 1)
    return 0;

return &mMouseState[mouseIndex];
}

KeyboardState* GetKeyboardState(unsigned keyboardIndex)
{
if (keyboardIndex < 1)
    return &KeyboardStates[keyboardIndex];

return 0;
}

void GetDragState(unsigned mouseIndex, DragState* st);
void SetDragStateTopmostEntity(unsigned mouseIndex, InteractiveObject* topmostEntity);

unsigned char gap020[0x21b0];
MouseState mMouseState[1];
unsigned char gap2220[0x10];
KeyboardState KeyboardStates[1];
};
}
}

namespace Scaleform
{
namespace GFx
{
// src: PDB 1.10.155 (class, base, the slots up to SetMovie, the members pMovieImpl, pASSupport and AVMVersion)
class ASMovieRootBase : public RefCountBase<ASMovieRootBase, 327>
{
public:
virtual ~ASMovieRootBase();
virtual void SetMovie(MovieImpl* pmovie);
virtual void unknown010() = 0;
virtual void unknown018() = 0;
virtual void unknown020() = 0;
virtual void unknown028() = 0;
virtual void unknown030() = 0;
virtual void unknown038() = 0;
virtual void unknown040() = 0;
virtual void unknown048() = 0;
virtual void unknown050() = 0;
virtual void unknown058() = 0;
virtual void unknown060() = 0;
virtual void GenerateMouseEvents(unsigned int mouseIndex) = 0;

MovieImpl* pMovieImpl;
Ptr<ASSupport> pASSupport;
unsigned char AVMVersion;
};

// src: PDB 1.10.155 (class, base)
class DisplayObjContainer : public InteractiveObject
{
public:
unsigned char gap0d8[0x38];
};

namespace AS3
{
// src: PDB 1.10.155 (class, the interface object of a display object; its stage test is called out of line)
class AvmDisplayObj : public AvmDisplayObjBase, public NewOverrideBase<323>
{
public:
bool IsStageAccessible() const;

unsigned char gap008[0x30];
};

// src: PDB 1.10.155 (class, bases, the double-click test)
class AvmInteractiveObj : public AvmDisplayObj, public AvmInteractiveObjBase
{
public:
bool IsDoubleClickEnabled() const { return (Flags & 2) != 0; }
unsigned IncrementMouseOverCnt() { return MouseOverCnt++; }
unsigned DecrementMouseOverCnt() { return (MouseOverCnt != 0) ? --MouseOverCnt : ~0u; }

unsigned char MouseOverCnt;
unsigned char Flags;
};

// the library's conversion from an interactive object to its script interface (null stays null); the library declares it SF_INLINE (forced inline), written as the plain keyword
__forceinline AvmInteractiveObj* ToAvmInteractiveObj(InteractiveObject* po)
{
if (!po)
return 0;

return static_cast<AvmInteractiveObj*>(po->GetAvmIntObj());
}

// src: PDB 1.10.155 (class, base, the stage of the movie)
class Stage : public DisplayObjContainer
{
public:
unsigned char gap110[0x20];
};

// src: PDB 1.10.155 (class, base, the member that enables the extensions)
class VM
{
public:
unsigned char gap000[0x2d0];
};

// src: PDB 1.10.155 (class, base, the member that enables the extensions)
class ASVM : public VM
{
public:
unsigned char gap2d0[0xf0];
bool ExtensionsEnabled;
};

// src: PDB 1.10.155 (class, the interface of the interpreter to the user interface, the output and op-code hooks)
class FlashUI
{
public:
enum StateType
{
sError = 0,
sBreakpoint = 1,
sPreStep = 2,
sStep = 3
};

virtual ~FlashUI();
virtual void unknown008() = 0;
virtual bool OnOpCode(unsigned __int64 opCode) = 0;

StateType State;
bool NeedToCheck;
};

// src: PDB 1.10.155 (class, bases, the interpreter root with its mouse state and the mouse event generation)
class MovieRoot : public ASMovieRootBase, public FlashUI, public KeyboardState::IListener
{
public:
// src: PDB 1.10.155 (struct, the per-mouse roll-over stack, the last mouse-over object and the double-click table)
struct MouseState
{
// src: PDB 1.10.155 (struct, members PrevClickTime and PrevPosition)
struct DoubleClickInfo
{
unsigned long PrevClickTime;
Render::Point<float> PrevPosition;
};

DoubleClickInfo& GetDoubleClickInfo(unsigned buttonMask);

ArrayLH<Ptr<InteractiveObject>, 323, ArrayDefaultPolicy> RolloverStack;
Ptr<InteractiveObject> LastMouseOverObj;
DoubleClickInfo DblClick[16];
};

virtual ~MovieRoot();
virtual void GenerateMouseEvents(unsigned int mouseIndex);

// the library declares GetAVM, GetStage and GetMovieImpl SF_INLINE-less members: plain accessors
ASVM* GetAVM() const { return pAVM.GetPtr(); }
Stage* GetStage() const { return pStage.GetPtr(); }
GFx::MovieImpl* GetMovieImpl() const { return pMovieImpl; }

unsigned char gap040[8];
AutoPtr<ASVM> pAVM;
unsigned char gap058[0x100];
Ptr<Stage> pStage;
unsigned char gap160[0x220];
MouseState mMouseState[1];
};

inline float TwipsToPixels(float x) { return x * 0.05f; }

// @f4-second-body 0x1420a5930
// written after the Scaleform GFx 4.3 source (the library defines it in the interpreter root's source file)
MovieRoot::MouseState::DoubleClickInfo& MovieRoot::MouseState::GetDoubleClickInfo(unsigned buttonMask)
{
unsigned idx;

if (buttonMask > 4)
    idx = (unsigned)logf((float)buttonMask);
else
{
    static const unsigned ll[] = { 0, 1, 2, 0, 3 };

    idx = ll[buttonMask];
}

return DblClick[idx];
}

// src: PC_PDB_2019 0x14209ef90 (function name, parameter name, the locals st, evt and mouseUpEvt)
// written after the Scaleform GFx 4.3 source
void MovieRoot::GenerateMouseEvents(unsigned int mouseIndex)
{
GFx::MouseState& mouse = *pMovieImpl->GetMouseState(mouseIndex);
Ptr<InteractiveObject> activeObj = mouse.GetActiveEntity();
Ptr<InteractiveObject> topObj = mouse.GetTopmostEntity();

GFx::MovieImpl::DragState st;
pMovieImpl->GetDragState(mouseIndex, &st);

if (st.MouseIndex == mouseIndex)
{
if (st.pCharacter)
{
if (!st.pCharacter->IsMouseDisabledFlagSet())
{
    if (!st.pTopmostEntity || !ToAvmInteractiveObj(st.pTopmostEntity)->IsStageAccessible())
        pMovieImpl->SetDragStateTopmostEntity(mouseIndex, topObj);
    else
        topObj = st.pTopmostEntity;
}
}
}

if (activeObj && activeObj->IsUnloaded())
activeObj = 0;

if (topObj && topObj->IsUnloaded())
topObj = 0;

Ptr<InteractiveObject> prevActiveObj = activeObj;

KeyModifiers keyMods = 0;
KeyboardState* keyboard = GetMovieImpl()->GetKeyboardState(mouseIndex);
keyMods = keyboard->GetKeyModifiers();

unsigned char checkCount = GetAVM()->ExtensionsEnabled ? 16 : 1;
unsigned changeMask = mouse.GetPrevButtonsState() ^ mouse.GetButtonsState();

InteractiveObject* topSafe = topObj ? topObj.GetPtr() : pStage.GetPtr();

if (mouse.GetPrevButtonsState() & GFx::MouseState::MouseButton_Left)
{
if (!mouse.IsMouseInsideEntityLast())
{
if (topObj == activeObj)
{
    if (activeObj)
    {
        ButtonEventId evt(EventId::Event_DragOver, mouseIndex, activeObj->IncrementRollOverCnt());
        evt.KeysState = keyMods;
        activeObj->OnMouseEvent(evt);
    }

    mouse.SetMouseInsideEntityLast(true);
}
}
else
{
if (topObj != activeObj)
{
    if (activeObj)
    {
        ButtonEventId evt(EventId::Event_DragOut, mouseIndex, activeObj->DecrementRollOverCnt());
        evt.KeysState = keyMods;
        activeObj->OnMouseEvent(evt);
    }

    mouse.SetMouseInsideEntityLast(false);
}
}
}

if (topObj != activeObj)
{
size_t stackSize = mMouseState[mouseIndex].RolloverStack.GetSize();
ptrdiff_t i;

for (i = static_cast<ptrdiff_t>(stackSize) - 1; i >= 0; --i)
{
if (!topObj || (mMouseState[mouseIndex].RolloverStack[i] != topObj && !mMouseState[mouseIndex].RolloverStack[i]->IsAncestor(topObj)))
{
    ButtonEventId evt(EventId::Event_RollOut, mouseIndex, mMouseState[mouseIndex].RolloverStack[i]->DecrementRollOverCnt());
    evt.KeysState = keyMods;
    mMouseState[mouseIndex].RolloverStack[i]->OnMouseEvent(evt);
}
else
    break;
}

mMouseState[mouseIndex].RolloverStack.PopBack(stackSize - i - 1);

if (activeObj)
{
mMouseState[mouseIndex].LastMouseOverObj = activeObj;
ButtonEventId evt(EventId::Event_MouseOut, mouseIndex, ToAvmInteractiveObj(activeObj)->DecrementMouseOverCnt());
evt.KeysState = keyMods;
activeObj->OnMouseEvent(evt);

mMouseState[mouseIndex].LastMouseOverObj = 0;
}
}

for (unsigned char buttonIdx = 0; buttonIdx < checkCount; ++buttonIdx)
{
unsigned buttonMask = 1 << buttonIdx;

if (((changeMask >> buttonIdx) & 0x1) != 0)
{
if (mouse.GetPrevButtonsState() & buttonMask)
{
    MovieRoot::MouseState::DoubleClickInfo& dci = mMouseState[mouseIndex].GetDoubleClickInfo(buttonIdx);

    if (mouse.GetMouseButtonDownEntity(buttonIdx))
    {
        ButtonEventId evt(EventId::Event_ReleaseOutside, mouseIndex, 0, buttonIdx);
        evt.KeysState = keyMods;
        mouse.GetMouseButtonDownEntity(buttonIdx)->OnMouseEvent(evt);
    }

    ButtonEventId mouseUpEvt(EventId::Event_MouseUp, mouseIndex, 0, buttonIdx);
    mouseUpEvt.KeysState = keyMods;
    topSafe->OnMouseEvent(mouseUpEvt);

    if (mouse.IsMouseInsideEntityLast())
    {
        bool dblClick = false;
        unsigned long tm = static_cast<unsigned long>(Timer::GetTicks() / 1000);

        if (dci.PrevClickTime != 0)
        {
            Render::Point<float> pt = mouse.GetLastPosition();
            int ax = static_cast<int>(TwipsToPixels(pt.x));
            int ay = static_cast<int>(TwipsToPixels(pt.y));

            if (tm <= dci.PrevClickTime + 300 && static_cast<int>(TwipsToPixels(dci.PrevPosition.x)) == ax && static_cast<int>(TwipsToPixels(dci.PrevPosition.y)) == ay)
                dblClick = true;
        }

        if (dblClick && ToAvmInteractiveObj(topSafe)->IsDoubleClickEnabled())
        {
            ButtonEventId evt(EventId::Event_DoubleClick, mouseIndex, 0, buttonIdx);
            evt.KeysState = keyMods;
            topSafe->OnMouseEvent(evt);
        }
        else if (topSafe == mouse.GetMouseButtonDownEntity(buttonIdx))
        {
            ButtonEventId evt(EventId::Event_Click, mouseIndex, 0, buttonIdx);
            evt.KeysState = keyMods;
            topSafe->OnMouseEvent(evt);
        }

        if (dblClick)
            dci.PrevClickTime = 0;
        else
            dci.PrevClickTime = tm;

        dci.PrevPosition = mouse.GetLastPosition();
    }

    mouse.SetMouseButtonDownEntity(buttonIdx, 0);
}
}
}

if (mouse.GetWheelDelta() != 0)
{
ButtonEventId evt(EventId::Event_MouseWheel, mouseIndex);
evt.KeysState = keyMods;
evt.MouseWheelDelta = static_cast<char>(mouse.GetWheelDelta());
topSafe->OnMouseEvent(evt);
}

if (mouse.IsMouseMoved())
{
ButtonEventId evt(EventId::Event_MouseMove, mouseIndex);
evt.KeysState = keyMods;
evt.MouseWheelDelta = static_cast<char>(mouse.GetWheelDelta());
topSafe->OnMouseEvent(evt);

if (mouse.GetMouseButtonDownEntity(0) && mouse.GetMouseButtonDownEntity(0) != topSafe)
{
if (mouse.GetMouseButtonDownEntity(0)->GetType() == 4)
{
    ButtonEventId evt(EventId::Event_MouseMove, mouseIndex, 0, 0);
    evt.KeysState = keyMods;
    mouse.GetMouseButtonDownEntity(0)->PropagateMouseEvent(evt);
}
}
}

if (topObj != activeObj)
{
activeObj = topObj;

if (activeObj)
{
bool fireRollover = true;
size_t stackSize = mMouseState[mouseIndex].RolloverStack.GetSize();

if (stackSize)
{
    for (ptrdiff_t i = static_cast<ptrdiff_t>(stackSize) - 1; i >= 0; --i)
    {
        if (mMouseState[mouseIndex].RolloverStack[i] == activeObj)
        {
            fireRollover = false;
            break;
        }
    }
}

if (fireRollover)
{
    Ptr<InteractiveObject> cur = activeObj;
    InteractiveObject* stage = GetStage();
    size_t idx = mMouseState[mouseIndex].RolloverStack.GetSize();

    for (; cur && cur != stage; cur = cur->GetParent())
    {
        if (idx != 0)
        {
            if (mMouseState[mouseIndex].RolloverStack[idx - 1] == cur)
                break;
        }

        ButtonEventId evt(EventId::Event_RollOver, mouseIndex, cur->IncrementRollOverCnt());
        evt.KeysState = keyMods;
        cur->OnMouseEvent(evt);
        mMouseState[mouseIndex].RolloverStack.InsertAt(idx, cur);
    }
}

ButtonEventId evt(EventId::Event_MouseOver, mouseIndex, ToAvmInteractiveObj(activeObj)->IncrementMouseOverCnt());
evt.KeysState = keyMods;
activeObj->OnMouseEvent(evt);
mMouseState[mouseIndex].LastMouseOverObj = 0;
}

mouse.SetMouseInsideEntityLast(true);
}
else if (!topObj)
{
mMouseState[mouseIndex].RolloverStack.Clear();
}

for (unsigned char buttonIdx = 0; buttonIdx < checkCount; ++buttonIdx)
{
unsigned buttonMask = 1 << buttonIdx;

if (((changeMask >> buttonIdx) & 0x1) != 0)
{
if ((mouse.GetPrevButtonsState() & buttonMask) == 0)
{
    ButtonEventId evt(EventId::Event_MouseDown, mouseIndex);
    evt.KeysState = keyMods;
    InteractiveObject* activeSafe = activeObj ? activeObj.GetPtr() : pStage.GetPtr();
    evt.ButtonId = buttonIdx;
    activeSafe->OnMouseEvent(evt);
    mouse.SetMouseButtonDownEntity(buttonIdx, activeSafe);

    mouse.SetMouseInsideEntityLast(true);
}
}
}

mouse.SetActiveEntity(activeObj);
mouse.ResetMouseMovedState();
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_GenerateMouseEvents

// @f4 0x1420ae2b0  Scaleform/gfx/as3/as3_vm.cpp:4558
namespace ns_Scaleform_GFx_AS3_VM_GetUserDefinedTraits {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;
    typedef unsigned long UInt32;
    typedef long SInt32;

    class StringDataPtr
    {
    public:
        const char* pStr;
        UPInt Size;
    };

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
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
            ~ASString() { pNode->Release(); }

            bool operator==(const ASString& other) const { return pNode == other.pNode; }

            ASStringNode* pNode;
        };

        namespace AS3
        {
            class VMAppDomain;

            namespace Instances
            {
                namespace fl
                {
                    // stand-in: only the URI string is reached here
                    class Namespace
                    {
                    public:
                        const ASString& GetUri() const { return Uri; }

                        void* unk00;
                        void* unk08;
                        void* unk10;
                        void* unk18;
                        void* unk20;
                        void* unk28;
                        void* unk30;
                        ASString Uri;
                    };
                }
            }

            namespace Abc
            {
                // stand-in: only the name index is reached here
                class Instance
                {
                public:
                    SInt32 GetNameInd() const { return name_ind; }

                    void* unk00;
                    UPInt unk08;
                    UPInt unk10;
                    UInt32 unk18;
                    SInt32 unk1c;
                    SInt32 unk20;
                    SInt32 name_ind;
                };

                class ClassInfo
                {
                public:
                    const Instance& GetInstanceInfo() const { return inst_info; }

                    Instance inst_info;
                };

                class Multiname
                {
                public:
                    bool IsAnyType() const { return Kind == 0 && NameIndex == 0 && Ind == 0; }
                    SInt32 GetNamespaceInd() const { return Ind; }
                    SInt32 GetNextMultinameIndex() const { return NextIndex; }
                    SInt32 GetNameInd() const { return NameIndex; }

                    long Ind;
                    long NextIndex;
                    long NameIndex;
                    int Kind;
                };
            }

            class StringManager
            {
            public:
                const ASString& GetBuiltin(int ind) const { return reinterpret_cast<const ASString&>(Builtins[ind]); }

                ASStringNode* Builtins[65];
            };

            enum BuiltinType
            {
                // index of the "*" type name in the builtin string table
                AS3Builtin_any = 3
            };

            class Class;

            namespace ClassTraits
            {
                class Traits;
            }

            // stand-in: only the lookup is reached here
            template <class T, int SID>
            class MultinameHash
            {
            public:
                T* Get(const ASString& name, const Instances::fl::Namespace& ns);

                void* unk00;
                void* unk08;
            };

            // stand-in: GASRefCountBase fields are not reached here
            class VMAppDomain
            {
            public:
                ClassTraits::Traits** GetClassTrait(const ASString& name, const Instances::fl::Namespace& ns)
                {
                    ClassTraits::Traits** ptr = NULL;
                    if (ParentDomain)
                        ptr = ParentDomain->GetClassTrait(name, ns);
                    if (ptr == NULL)
                        ptr = ClassTraitsSet.Get(name, ns);
                    return ptr;
                }

                void* unk00;
                void* unk08;
                void* unk10;
                void* unk18;
                void* unk20;
                VMAppDomain* ParentDomain;
                MultinameHash<ClassTraits::Traits*, 329> ClassTraitsSet;
            };

            class Traits
            {
            public:
                // Traits::GetClass: no decorated name in the symbol map
                Class& Scaleform_GFx_AS3_Traits_GetClass_AS3_All() const;
            };

            namespace InstanceTraits
            {
                class Traits : public AS3::Traits
                {
                };
            }

            namespace ClassTraits
            {
                // stand-in: only the instance traits pointer is reached here
                class Traits
                {
                public:
                    InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits; }
                    bool HasInstanceTraits() const { return ITraits != NULL; }

                    void* unk00[25];
                    InstanceTraits::Traits* ITraits;
                };
            }

            namespace Classes
            {
                namespace fl_vec
                {
                    // the Vector class object; a shared header owns the name Vector, so its
                    // Resolve2Vector is reached through the address placeholder
                    class VectorClass
                    {
                    public:
                        const ClassTraits::Traits& Scaleform_GFx_AS3_Classes_fl_vec_Vector_Resolve2Vector(const ClassTraits::Traits& elem) const;
                    };
                }
            }

            // stand-in: vtable slot 3 is GetMultiname; the app domain follows the VM reference
            class VMFile
            {
            public:
                virtual void vf00();
                virtual void vf08();
                virtual void vf10();
                virtual const Abc::Multiname& GetMultiname(UPInt ind) const;

                ASString GetInternedString(UPInt ind);
                Instances::fl::Namespace& GetInternedNamespace(UPInt ind);
                VMAppDomain& GetAppDomain() const { return *AppDomain; }

                void* unk08[5];
                VMAppDomain* AppDomain;
            };

            // stand-in: only the fields reached here
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                const ClassTraits::Traits* Resolve2ClassTraits(VMFile& file, const Abc::Multiname& mn);
                const ClassTraits::Traits* GetUserDefinedTraits(VMFile& file, const Abc::ClassInfo& ci);
                const ClassTraits::Traits* Resolve2ClassTraits(const ASString& name, const Instances::fl::Namespace& ns, VMAppDomain& appDomain);

                void* unk00[2];
                StringManager& StringManagerRef;
                void* unk18[55];
                ClassTraits::Traits* TraitsClassClass;
                ClassTraits::Traits* TraitsObject;
                ClassTraits::Traits* TraitsNamespace;
                ClassTraits::Traits* TraitsFunction;
                ClassTraits::Traits* TraitsBoolean;
                ClassTraits::Traits* TraitsNumber;
                ClassTraits::Traits* TraitsInt;
                ClassTraits::Traits* TraitsUint;
                ClassTraits::Traits* TraitsString;
                ClassTraits::Traits* TraitsArray;
                ClassTraits::Traits* TraitsQName;
                ClassTraits::Traits* TraitsCatch;
                ClassTraits::Traits* TraitsVector;
                ClassTraits::Traits* TraitsVector_int;
                ClassTraits::Traits* TraitsVector_uint;
                ClassTraits::Traits* TraitsVector_Number;
                ClassTraits::Traits* TraitsVector_String;
            };

            // src: reasoned (VM user-defined class traits lookup by the ClassInfo instance name)
            const ClassTraits::Traits* VM::GetUserDefinedTraits(VMFile& file, const Abc::ClassInfo& ci)
            {
            const Abc::Multiname& mn = file.GetMultiname(ci.GetInstanceInfo().GetNameInd());
            const ASString t_name = file.GetInternedString(mn.GetNameInd());
            const Instances::fl::Namespace& ns = file.GetInternedNamespace(mn.GetNamespaceInd());
            ClassTraits::Traits** ptr = file.GetAppDomain().GetClassTrait(t_name, ns);
            if (ptr == NULL)
            {
                StringDataPtr uri;
                uri.pStr = ns.GetUri().pNode->pData;
                uri.Size = ns.GetUri().pNode->Size;
                if (uri.Size >= 13 && strncmp(uri.pStr, "scaleform.gfx", 13) == 0)
                    return Resolve2ClassTraits(file, mn);
            }
            return *ptr;
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_VM_GetUserDefinedTraits

// @f4 0x1420b9a40  Scaleform/gfx/as3/as3_movieroot.cpp:2801
#pragma push_macro("SF_MAX_UPINT")
namespace ns_Scaleform_GFx_AS3_MovieRoot_NotifyStatusEvent {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_MovieRoot.cpp:2786-2834 (MovieRoot::FindExtensionContexts, MovieRoot::NotifyStatusEvent)
// src: PC_PDB_2019 0x1420b9a40, 0x14209a680

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef __int64          SPInt;
typedef long             SInt32;
typedef unsigned long    UInt32;
typedef unsigned short   UInt16;
typedef unsigned char    UInt8;
typedef unsigned char    UByte;
typedef signed char      SInt8;

#define SF_MAX_UPINT ((UPInt)-1)

// src: Scaleform GFx 4.3.28, Src/Kernel/SF_Atomic.h:166-171,699,713 (ExchangeAdd_NoSync, 4-byte form)
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    typedef long T;
    typedef T* InterlockTPtr;
    inline static T ExchangeAdd_NoSync(T* p, T val) { return _InterlockedExchangeAdd((InterlockTPtr)p, val); }
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<>
struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
{
};
template<class C>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(C)> Ops;
    typedef typename Ops::T         T;
    typedef typename Ops::T*        PT;
    union C2T_union { C c; T t; };
public:
    inline static C ExchangeAdd_NoSync(C* p, C val) { C2T_union u; u.c = val; u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t); return u.c; }
};

template<class T>
struct ListNode
{
};

class SysAllocPaged;
struct AllocInfo;

// src: Scaleform GFx 4.3.28, Src/Kernel/SF_MemoryHeap.h:84,389-414 (virtual order; Free is slot 12)
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
    };
    struct LimitHandler
    {
    };
    virtual ~MemoryHeap();
    virtual void        CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void        DestroyArena(UPInt arena) = 0;
    virtual bool        ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void        SetLimitHandler(LimitHandler* handler) = 0;
    virtual void        SetLimit(UPInt newLimit) = 0;
    virtual void        AddRef() = 0;
    virtual void        Release() = 0;
    virtual void*       Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*       Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*       Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void        Free(void* ptr) = 0;
};

// src: Scaleform GFx 4.3.28, Src/Kernel/SF_Memory.h:107,151
class Memory
{
public:
    static MemoryHeap* pGlobalHeap;
    static void        Free(void* p) { pGlobalHeap->Free(p); }
};

// src: Scaleform GFx 4.3.28, Src/Kernel/SF_String.h:60,77-109,131-137,181-204
class String
{
protected:
    struct DataDesc
    {
        UPInt   Size;
        SInt32  RefCount;
        char    Data[1];

        void Release()
        {
            if ((AtomicOps<SInt32>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                Memory::Free(this);
        }
        UPInt GetSize() const { return Size & ~(UPInt(1) << (sizeof(UPInt) * 8 - 1)); }
    };
    enum HeapType
    {
        HT_Global  = 0,
        HT_Local   = 1,
        HT_Dynamic = 2,
        HT_Mask    = 3
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
    typedef union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    } DataDescUnion;
    inline DataDesc* GetData() const
    {
        DataDescUnion u;
        u.pData = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HT_Mask);
        return u.pData;
    }

public:
    ~String()
    {
        GetData()->Release();
    }
    const char* ToCStr() const { return GetData()->Data; }
    UPInt       GetSize() const { return GetData()->GetSize(); }
};

// src: Scaleform GFx 4.3.28, Src/Kernel/SF_KeyCodes.h:172 (layout only)
class KeyModifiers
{
public:
    UInt8 States;
};

// src: Scaleform GFx 4.3.28, Src/Kernel/SF_AutoPtr.h:32
template<class T>
class AutoPtr
{
public:
    T&  operator*() const { return *pObject; }
    T*  operator->() const { return pObject; }
    T*  GetPtr() const { return pObject; }
    operator bool() const { return pObject != 0; }
private:
    T*   pObject;
    bool Owner;
};

// src: Scaleform GFx 4.3.28, Src/Kernel/SF_Array.h:33-46,78-198,455,575-591
struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void  SetCapacity(UPInt capacity) { Capacity = capacity; }
    UPInt Capacity;
};

template<class T>
class ArrayLH
{
public:
    UPInt    GetSize() const { return Size; }
    T&       operator[](UPInt index) { return Data[index]; }
    const T& operator[](UPInt index) const { return Data[index]; }

    void Clear()
    {
        if (0 < (Policy.GetCapacity() >> 1))
        {
            if (Data)
            {
                Memory::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        Size = 0;
    }

    void RemoveAt(UPInt index)
    {
        if (Size == 1)
        {
            Clear();
        }
        else
        {
            memmove(Data + index, Data + index + 1, (Size - 1 - index) * sizeof(T));
            --Size;
        }
    }

private:
    T*                 Data;
    UPInt              Size;
    ArrayDefaultPolicy Policy;
};

namespace GFx {

class DisplayObject;
class DisplayObjContainer;
class InteractiveObject;
class MovieDefImpl;
class MovieImpl;
class MemoryContext;
class ASStringManager;
struct InputEventsQueueEntry;
struct MouseState;

// src: Scaleform GFx 4.3.28, Src/GFx/GFx_Input.h:466-585 (fields only)
class EventId
{
public:
    UInt32 Id;
    UInt32 WcharCode;
    UInt32 KeyCode;
    union
    {
        UByte    AsciiCode;
        UInt8    ButtonId;
        unsigned TouchID;
    };
    UInt8        RollOverCnt;
    union
    {
        SInt8 ControllerIndex;
        SInt8 MouseIndex;
        SInt8 KeyboardIndex;
    };
    KeyModifiers KeysState;
    SInt8        MouseWheelDelta;
};

// src: Scaleform GFx 4.3.28, Src/GFx/GFx_Input.h:762-774
class StatusEventId : public EventId
{
public:
    String* Code;
    String* Level;
    String* ExtensionId;
    String* ContextId;
};

// src: Scaleform GFx 4.3.28, Src/GFx/GFx_ASString.h:51-100
struct ASStringNode
{
    const char*      pData;
    ASStringManager* pManager;
    union {
        ASStringNode* pLower;
        ASStringNode* pNextAlloc;
    };
    UInt32           RefCount;
    UInt32           HashFlags;
    unsigned         Size;

    ASStringManager* GetManager() const { return pManager; }
    void             AddRef() { RefCount++; }
    void             Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();
    bool IsNull() const;
};

struct ASStringNodeHolder
{
    ASStringNodeHolder(ASStringNode* pnode = 0) : pNode(pnode) {}
    ASStringNodeHolder(const ASStringNodeHolder& other) : pNode(other.pNode) {}
    ASStringNode* pNode;
};

class ASString;

// src: Scaleform GFx 4.3.28, Src/GFx/GFx_ASString.h:130-241
class ASConstString : protected ASStringNodeHolder
{
public:
    explicit ASConstString(ASStringNode* pnode)
    : ASStringNodeHolder(pnode)
    {
    }
    explicit ASConstString(const ASString& other);
    ASConstString(const ASConstString& other)
    : ASStringNodeHolder(other)
    {
    }
    ASStringNode* GetNode() const { return pNode; }
    ASStringManager* GetManager() const { return pNode->GetManager(); }
    bool IsEmpty() const { return pNode->Size == 0; }
    bool IsNull() const;
    bool operator == (const ASConstString& str) const { return pNode == str.pNode; }
};

// src: Scaleform GFx 4.3.28, Src/GFx/GFx_ASString.h:366-394
class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode* pnode)
    : ASConstString(pnode)
    {
        pNode->AddRef();
    }
    ASString(const ASString& src)
    : ASConstString(src)
    {
        pNode->AddRef();
    }
    ~ASString()
    {
        pNode->Release();
    }
};

inline
ASConstString::ASConstString(const ASString& other)
: ASStringNodeHolder(other.GetNode())
{
}

// src: Scaleform GFx 4.3.28, Src/GFx/GFx_ASString.h:668,725,789-826
class ASStringManager
{
    char         pad_0[0x68];
    ASStringNode NullStringNode;
public:
    ASString      CreateString(const String& str)
    {
        return ASString(CreateStringNode(str.ToCStr(), str.GetSize()));
    }
    ASStringNode* CreateStringNode(const char* pstr, UPInt length);
    ASStringNode* GetNullStringNode() { return &NullStringNode; }
};

inline
bool ASStringNode::IsNull() const
{
    return this == pManager->GetNullStringNode();
}

inline
bool ASConstString::IsNull() const
{
    return pNode == GetManager()->GetNullStringNode();
}

// src: Scaleform GFx 4.3.28, Src/GFx/GFx_ASString.h:884-911
template<class Builtin_Type, unsigned Builtin_Count>
class ASStringBuiltinManagerT
{
    ASStringNodeHolder Builtins[Builtin_Count];
    ASStringManager*   pStringManager;
    const char**       pStaticStrings;
public:
    ASString CreateString(const String& str) const { return pStringManager->CreateString(str); }
};

// src: Scaleform GFx 4.3.28, Src/GFx/GFx_ASMovieRootBase.h:41-192 (virtual list, in order)
class ASMovieRootBase
{
public:
    virtual ~ASMovieRootBase();
    virtual void        SetMovie(MovieImpl* pmovie);
    virtual void        AdvanceFrame(bool nextFrame);
    virtual void        ChangeMouseCursorType(unsigned mouseIdx);
    virtual bool        CheckAvm();
    virtual void        ClearDisplayList();
    virtual void*       CreateMovieDefRootNode(void* pheap, MovieDefImpl* pdefImpl, bool importFlag);
    virtual void        DoActions();
    virtual InteractiveObject* FindTarget(const void* path) const;
    virtual void        ForceCollect(unsigned gcFlags);
    virtual void        ForceEmergencyCollect();
    virtual void        SuspendGC(bool suspend);
    virtual void        ScheduleGC(unsigned gcFlags);
    virtual void        GenerateMouseEvents(unsigned mouseIndex);
    virtual void        GenerateTouchEvents(unsigned mouseStateIndex);
    virtual void        GenerateGestureEvents(void* topmost, unsigned phase, const void* pos, const void* scale, float rotation, unsigned gestureMask);
    virtual DisplayObjContainer* GetRootMovie(DisplayObject* dobj) const;
    virtual bool        Init(MovieDefImpl* pmovieDef);
    virtual void        NotifyMouseEvent(const InputEventsQueueEntry* qe, const MouseState& ms, int mi);
    virtual void        NotifyOnResize();
    virtual void        NotifyQueueSetFocus(InteractiveObject* ch, unsigned controllerIdx, unsigned fmt);
    virtual void        NotifyTransferFocus(InteractiveObject* curFocused, InteractiveObject* pNewFocus, unsigned controllerIdx);
    virtual bool        NotifyOnFocusChange(InteractiveObject* curFocused, InteractiveObject* toBeFocused, unsigned controllerIdx, unsigned fmt, void* pfocusKeyInfo);
    virtual void        NotifyGamePadAnalogEvent(const EventId* id);
    virtual void        NotifyStatusEvent(const EventId* id);
    virtual void        NotifyAccelerometerEvent(const EventId* id, int evtIdAvv);
    virtual void        NotifyGeolocationEvent(const EventId* id, int evtIdAvv);
    virtual void        OnMovieFocus(bool set);
    virtual void        OnNextFrame();
    virtual void        OnDeviceOrientationChanged(const void* orient);
    virtual void        OnAppLifecycleEvent(const void* evt);
    virtual void        OnAccelerometerEvent(const void* evt);
    virtual void        OnGeolocationEvent(const void* evt);
    virtual void        PrintObjectsReport(unsigned flags, void* log);
    virtual void        GetObjectsTree(void* rootObjects, void* heap);
    virtual void*       GetDisplayObjectsTree(void* heap) const;
    virtual void        ProcessLoadQueueEntry(void* pentry, void* pls);
    virtual void        ProcessLoadVarsMT(void* pentry, void* pls, const String& data, UPInt fileLen, bool succeeded);
    virtual void        ProcessLoadBinaryMT(void* pentry, void* pls, const void* data, UPInt fileLen, bool succeeded);
    virtual void        RegisterAuxASClasses();
    virtual void        ResolveStickyVariables(InteractiveObject* pcharacter);
    virtual void        SetExternalInterfaceRetVal(const void* val);
    virtual void        SetMemoryParams(unsigned frameBetweenCollections, unsigned maxRootCount);
    virtual void        Shutdown();
    virtual void        CreateString(void* pvalue, const char* pstring);
    virtual void        CreateStringW(void* pvalue, const wchar_t* pstring);
    virtual void        CreateObject(void* pvalue, const char* className, const void* pargs, unsigned nargs);
    virtual void        CreateArray(void* pvalue);
    virtual void        CreateFunction(void* pvalue, void* pfc, void* puserData);
    virtual bool        SetVariable(const char* ppathToVar, const char* value, unsigned setType);
    virtual bool        GetVariable(void* pval, const char* ppathToVar) const;
    virtual bool        SetVariableArray(void* pval, const char* ppathToVar, unsigned setType, const void* pargs, unsigned count);
    virtual bool        SetVariableArraySize(const char* ppathToVar, unsigned count, unsigned setType);
    virtual unsigned    GetVariableArraySize(const char* ppathToVar);
    virtual bool        GetVariableArray(void* pval, const char* ppathToVar, unsigned index, void* pdata, unsigned count);
    virtual bool        IsAvailable(const char* ppathToVar) const;
    virtual bool        Invoke(const char* ppathToMethod, void* presult, const char* pargFmt, unsigned numArgs);
    virtual bool        Invoke(const char* ppathToMethod, void* presult, const char* pargFmt, ...);
    virtual bool        InvokeArgs(const char* ppathToMethod, void* presult, const char* pargFmt, void* args);
    virtual MemoryContext* GetMemoryContext() const;
    virtual ASStringManager* GetStringManager() const;
    virtual void*       GetTextAllocator();

protected:
    int        RefCount;
    MovieImpl* pMovieImpl;
    void*      pASSupport;
    UByte      AVMVersion;
};

namespace AS3 {

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_StringManager.h:49-152
enum BuiltinType
{
    AS3Builtin_empty_,
    AS3Builtin_undefined,
    AS3Builtin_null,
    AS3Builtin_void,
    AS3Builtin_true,
    AS3Builtin_false,
    AS3Builtin_boolean,
    AS3Builtin_number,
    AS3Builtin_string,
    AS3Builtin_function,
    AS3Builtin_object,
    AS3Builtin_xml,
    AS3Builtin_unknown,
    AS3Builtin_hitArea,
    AS3Builtin_comma,
    AS3Builtin_zero,
    AS3Builtin_NaN,
    AS3Builtin_Infinity,
    AS3Builtin_minusInfinity_,
    AS3Builtin_objPrefix,
    AS3Builtin_squareBracketClose,
    AS3Builtin_namespace,
    AS3Builtin_global,
    AS3Builtin_length,
    AS3Builtin_toString,
    AS3Builtin_valueOf,
    AS3Builtin_Class,
    AS3Builtin_Date,
    AS3Builtin_activate,
    AS3Builtin_added,
    AS3Builtin_addedToStage,
    AS3Builtin_removed,
    AS3Builtin_removedFromStage,
    AS3Builtin_deactivate,
    AS3Builtin_enterFrame,
    AS3Builtin_frameConstructed,
    AS3Builtin_exitFrame,
    AS3Builtin_timer,
    AS3Builtin_timerComplete,
    AS3Builtin_complete,
    AS3Builtin_progress,
    AS3Builtin_socketData,
    AS3Builtin_open,
    AS3Builtin_init,
    AS3Builtin_render,
    AS3Builtin_resize,
    AS3Builtin_mouseCursorChange,
    AS3Builtin_click,
    AS3Builtin_doubleClick,
    AS3Builtin_mouseDown,
    AS3Builtin_mouseMove,
    AS3Builtin_mouseOut,
    AS3Builtin_mouseOver,
    AS3Builtin_mouseUp,
    AS3Builtin_mouseWheel,
    AS3Builtin_rollOut,
    AS3Builtin_rollOver,
    AS3Builtin_keyDown,
    AS3Builtin_keyUp,
    AS3Builtin_gamePadAnalogChange,
    AS3Builtin_update,
    AS3Builtin_status,
    AS3Builtin_textInput,
    AS3Builtin_change,
    AS3Builtin_scroll,
    AS3BuiltinConst_Count_
};

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_StringManager.h:156-163
class StringManager
    : public ASStringBuiltinManagerT<BuiltinType, AS3BuiltinConst_Count_>
{
public:
    StringManager(ASStringManager* pstrMgr);
    ~StringManager() { }
};

namespace Instances {
namespace fl_events {

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/Events/AS3_Obj_Events_EventDispatcher.h:103,202
class EventDispatcher
{
public:
    bool Dispatch(const GFx::EventId& evtId, GFx::DisplayObject* dispObject);
};

}
namespace fl_external {

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/External/AS3_Obj_External_ExtensionContext.h:62
class ExtensionContext : public fl_events::EventDispatcher
{
public:
    char     pad_0[0x58];
    ASString ExtensionID;
    ASString ContextID;
};

}
}

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_MovieRoot.h:411,616,676,805,808,951,953
class MovieRoot : public ASMovieRootBase
{
public:
    virtual void NotifyStatusEvent(const GFx::EventId* id);
    virtual void BroadcastGeolocationStatusEvent(const GFx::EventId* id);

    // src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_MovieRoot.h:676
    StringManager* GetStringManager() { return &BuiltinsMgr; }

    UPInt FindExtensionContexts(const ASString& extensionID, const ASString& contextType);

private:
    char pad_28[0x160 - 0x28];
    StringManager BuiltinsMgr;
    char pad_378[0x498 - 0x378];
    AutoPtr<ArrayLH<Instances::fl_external::ExtensionContext*> > ExtensionContextArray;
};

// @f4-second-body 0x14209a680
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_MovieRoot.cpp:2786
UPInt MovieRoot::FindExtensionContexts(const ASString& extensionID, const ASString& contextType)
{
    if (ExtensionContextArray)
    {
        for (SPInt i = ExtensionContextArray->GetSize() - 1; i >= 0; --i)
        {
            Instances::fl_external::ExtensionContext* pTempExtCtx = (*ExtensionContextArray)[i];
            if (pTempExtCtx == NULL)
            {
                ExtensionContextArray->RemoveAt(i);
                continue;
            }
            if (extensionID == pTempExtCtx->ExtensionID)
            {
                if ((contextType == pTempExtCtx->ContextID) || (contextType.IsEmpty() && pTempExtCtx->ContextID.IsNull()))
                    return i;
            }
        }
    }

    return SF_MAX_UPINT;
}

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_MovieRoot.cpp:2810
void MovieRoot::NotifyStatusEvent(const GFx::EventId* id)
{
    const GFx::StatusEventId& seid = static_cast<const GFx::StatusEventId&>(*id);

    if (seid.ExtensionId == NULL)
        this->BroadcastGeolocationStatusEvent(id);
    else
    {
        ASString extensionId = GetStringManager()->CreateString(*seid.ExtensionId);
        ASString contextId = GetStringManager()->CreateString(*seid.ContextId);

        UPInt i = this->FindExtensionContexts(extensionId, contextId);
        if (i != SF_MAX_UPINT)
            (*ExtensionContextArray)[i]->Dispatch(*id, NULL);

        delete seid.ExtensionId;
        delete seid.ContextId;
    }

    delete seid.Code;
    delete seid.Level;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_NotifyStatusEvent
#pragma pop_macro("SF_MAX_UPINT")

// @f4 0x1420c32c0  Scaleform/gfx/as3/as3_movieroot.cpp:3027
namespace ns_Scaleform_GFx_AS3_EventChains_QueueEvents {
// src: PC_PDB_2019 0x1420c32c0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, struct, member, method, enumerator and parameter names, layouts, base classes, template
// arguments)
namespace Scaleform
{
    class SysAllocPaged;
    struct AllocInfo;

    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(size_t, SysAllocPaged*) = 0;
        virtual void DestroyArena(size_t) = 0;
        virtual bool ArenaIsEmpty(size_t) = 0;
        virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&) = 0;
        virtual void SetLimitHandler(LimitHandler*) = 0;
        virtual void SetLimit(size_t) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t, const AllocInfo*) = 0;
        virtual void* Alloc(size_t, size_t, const AllocInfo*) = 0;
        virtual void* Realloc(void*, size_t) = 0;
        virtual void Free(void*) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (Free)
    class Memory
    {
    public:
        static void Free(void* memory) { Scaleform_Memory_pGlobalHeap->Free(memory); }
    };

    // src: PDB 1.10.155 (operator delete)
    template <int Id>
    class NewOverrideBase
    {
    public:
        void operator delete(void* block) { Memory::Free(block); }
    };

    // src: PDB 1.10.155 (member, constructors, destructor, Clear, the conversion to a pointer, the member access)
    template <class Element>
    class Ptr
    {
    public:
        Ptr(Element* object)
        {
            if (object)
            {
                object->AddRef();
            }
            pObject = object;
        }

        Ptr(const Ptr& src)
        {
            if (src.pObject)
            {
                src.pObject->AddRef();
            }
            pObject = src.pObject;
        }

        ~Ptr()
        {
            if (pObject)
            {
                pObject->Release();
            }
        }

        void Clear()
        {
            if (pObject)
            {
                pObject->Release();
            }
            pObject = 0;
        }

        operator Element*() const { return pObject; }
        Element* operator->() const { return pObject; }

    private:
        Element* pObject;
    };

    // src: PDB 1.10.155 (slot 0, member, GetRefCount)
    class RefCountNTSImplCore
    {
    public:
        virtual ~RefCountNTSImplCore();

        int GetRefCount() const { return RefCount; }

    protected:
        mutable int RefCount;
    };

    // src: PDB 1.10.155 (base, AddRef, Release)
    class RefCountNTSImpl : public RefCountNTSImplCore
    {
    public:
        void AddRef() const { RefCount++; }
        void Release() const;
    };

    class WeakPtrProxy;

    // src: PDB 1.10.155 (base, member)
    class RefCountWeakSupportImpl : public RefCountNTSImpl
    {
    private:
        WeakPtrProxy* pWeakProxy;
    };

    // src: PDB 1.10.155 (base, members, IsAlive, GetObject, AddRef, Release): stays behind when its object dies
    class WeakPtrProxy : public NewOverrideBase<2>
    {
    public:
        bool IsAlive() const { return pObject != 0; }
        RefCountWeakSupportImpl* GetObject() const { return pObject; }

        void AddRef() { RefCount++; }
        void Release()
        {
            if (--RefCount == 0)
            {
                delete this;
            }
        }

    private:
        int RefCount;
        RefCountWeakSupportImpl* pObject;
    };

    // src: PDB 1.10.155 (member, comparison with a pointer, the conversion to a Ptr, GetObjectThroughProxy)
    template <class Element>
    class WeakPtr
    {
    public:
        bool operator==(Element* ptr) { return GetObjectThroughProxy() == ptr; }

        operator Ptr<Element>() const { return Ptr<Element>(GetObjectThroughProxy()); }

    private:
        // the object, or none once it has died (the proxy is then let go) or is dying
        Element* GetObjectThroughProxy() const
        {
            Element* object = 0;

            if (pProxy)
            {
                if (pProxy->IsAlive())
                {
                    object = (Element*)pProxy->GetObject();
                    if (object->GetRefCount() == 0)
                    {
                        object = 0;
                    }
                }
                else
                {
                    pProxy.Clear();
                }
            }
            return object;
        }

        mutable Ptr<WeakPtrProxy> pProxy;
    };

    // src: PDB 1.10.155 (base)
    template <class Parent, int Id>
    class RefCountBaseStatImpl : public Parent
    {
    };

    // src: PDB 1.10.155 (base)
    template <class Owner, int Id>
    class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Id>
    {
    };

    // src: PDB 1.10.155 (members, GetPtr)
    template <class Element>
    class AutoPtr
    {
    public:
        Element* GetPtr() const { return pObject; }

    private:
        Element* pObject;
        bool Owner;
    };

    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <int Id>
    class AllocatorBaseLH
    {
    };

    // src: PDB 1.10.155 (Destruct, CopyArrayForward): elements that may be moved in memory
    template <class Element>
    class ConstructorMov
    {
    public:
        static void Destruct(Element* item) { item->~Element(); }
        static void CopyArrayForward(Element* to, const Element* from, unsigned __int64 elementCount)
        {
            memmove(to, from, elementCount * sizeof(Element));
        }
    };

    // src: PDB 1.10.155 (bases)
    template <class Element, int Id>
    struct AllocatorLH : AllocatorBaseLH<Id>, ConstructorMov<Element>
    {
    };

    // src: PDB 1.10.155 (members, ResizeNoConstruct)
    template <class Element, class Store, class Growth>
    struct ArrayDataBase
    {
        void ResizeNoConstruct(const void* heapOwner, unsigned __int64 elementCount);

        Element* Data;
        unsigned __int64 Size;
        Growth Policy;
    };

    // src: PDB 1.10.155 (base, Resize): the array itself is the address that names its heap
    template <class Element, class Store, class Growth>
    struct ArrayData : public ArrayDataBase<Element, Store, Growth>
    {
        void Resize(unsigned __int64 elementCount) { this->ResizeNoConstruct(this, elementCount); }
    };

    template <class Contents> class ArrayBase;

    // src: PDB 1.10.155 (member, GetSize, operator[], Clear, RemoveAt)
    template <class Element, class Store, class Growth>
    class ArrayBase<ArrayData<Element, Store, Growth> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        Element& operator[](unsigned __int64 slot) { return Data.Data[slot]; }

        void Clear() { Data.Resize(0); }

        // takes out one element; the ones after it move down
        void RemoveAt(unsigned __int64 slot)
        {
            if (Data.Size == 1)
            {
                Clear();
            }
            else
            {
                Store::Destruct(Data.Data + slot);
                Store::CopyArrayForward(Data.Data + slot, Data.Data + slot + 1, Data.Size - 1 - slot);
                --Data.Size;
            }
        }

    private:
        ArrayData<Element, Store, Growth> Data;
    };

    // src: PDB 1.10.155 (base)
    template <class Element, int Id, class Growth>
    class ArrayLH : public ArrayBase<ArrayData<Element, AllocatorLH<Element, Id>, Growth> >
    {
    };

    // src: PDB 1.10.155 (operator()): the key itself
    template <class KeyType>
    class IdentityHash
    {
    public:
        unsigned __int64 operator()(const KeyType& value) const { return (unsigned __int64)value; }
    };

    // src: PDB 1.10.155 (members, GetHash, CalcHash, operator==, NodeHashF, NodeAltHashF): a key and its value
    template <class KeyType, class MappedType, class HashFunction>
    struct HashNode
    {
        template <class Wanted>
        bool operator==(const Wanted& other) const { return First == other; }

        template <class Wanted>
        static unsigned __int64 CalcHash(const Wanted& lookup) { return HashFunction()(lookup); }

        unsigned __int64 GetHash() const { return HashFunction()(First); }

        struct NodeHashF
        {
            template <class Item>
            unsigned __int64 operator()(const Item& item) const { return item.GetHash(); }
        };

        struct NodeAltHashF
        {
            template <class Item>
            unsigned __int64 operator()(const Item& item) const { return HashNode::CalcHash(item); }
        };

        KeyType First;
        MappedType Second;
    };

    // src: PDB 1.10.155 (members, IsEmpty, GetCachedHash): an entry that recomputes its hash; -2 marks it unused
    template <class KeyedNode, class HashFunction>
    class HashsetNodeEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        unsigned __int64 GetCachedHash(unsigned __int64 mask) const { return HashFunction()(Value) & mask; }

        __int64 NextInChain;
        KeyedNode Value;
    };

    // src: PDB 1.10.155 (member, TableType with its members, GetAlt, findIndexAlt, findIndexCore, E): an open hash
    // table; the entries follow the table header in memory
    template <class Element, class HashFunction, class AltHashFunction, class Store, class EntryType>
    class HashSetBase
    {
    public:
        template <class Wanted>
        Element* GetAlt(const Wanted& wanted)
        {
            __int64 found = findIndexAlt(wanted);
            if (found >= 0)
            {
                return &E(found).Value;
            }
            return 0;
        }

    private:
        template <class Wanted>
        __int64 findIndexAlt(const Wanted& wanted) const
        {
            if (pTable == 0)
            {
                return -1;
            }
            unsigned __int64 hash = AltHashFunction()(wanted) & pTable->SizeMask;
            return findIndexCore(wanted, hash);
        }

        // the entry holding the key, found through the chain that starts at its own bucket
        template <class Wanted>
        __int64 findIndexCore(const Wanted& wanted, unsigned __int64 hash) const
        {
            unsigned __int64 position = hash;
            const EntryType* entry = &E(position);

            if (entry->IsEmpty() || (entry->GetCachedHash(pTable->SizeMask) != position))
            {
                return -1;
            }

            for (;;)
            {
                if (entry->GetCachedHash(pTable->SizeMask) == hash && entry->Value == wanted)
                {
                    return position;
                }

                position = entry->NextInChain;
                if (position == (unsigned __int64)-1)
                {
                    break;
                }

                entry = &E(position);
            }
            return -1;
        }

        EntryType& E(unsigned __int64 position) { return *(((EntryType*)(pTable + 1)) + position); }
        const EntryType& E(unsigned __int64 position) const { return *(((EntryType*)(pTable + 1)) + position); }

        struct TableType
        {
            unsigned __int64 EntryCount;
            unsigned __int64 SizeMask;
        };

        TableType* pTable;
    };

    // src: PDB 1.10.155 (base)
    template <class Element, class HashFunction, class AltHashFunction, class Store, class EntryType>
    class HashSet : public HashSetBase<Element, HashFunction, AltHashFunction, Store, EntryType>
    {
    };

    // src: PDB 1.10.155 (member, Get): a map from keys to values
    template <class KeyType, class MappedType, class HashFunction, class Store, class KeyedNode, class EntryType,
              class ContainerType = HashSet<KeyedNode, typename KeyedNode::NodeHashF, typename KeyedNode::NodeAltHashF,
                                            Store, EntryType> >
    class Hash
    {
    public:
        // the value under the key, none without one
        MappedType* Get(const KeyType& wanted)
        {
            KeyedNode* node = mHash.GetAlt(wanted);
            return node ? &node->Second : 0;
        }

    private:
        ContainerType mHash;
    };

    // src: PDB 1.10.155 (base)
    template <class KeyType, class MappedType, class HashFunction, int Id, class KeyedNode, class EntryType>
    class HashLH : public Hash<KeyType, MappedType, HashFunction, AllocatorLH<KeyType, Id>, KeyedNode, EntryType>
    {
    };

    // src: PDB 1.10.155 (base)
    template <class KeyType, class MappedType, class HashFunction, int Id>
    class HashUncachedLH
        : public HashLH<KeyType, MappedType, HashFunction, Id, HashNode<KeyType, MappedType, HashFunction>,
                        HashsetNodeEntry<HashNode<KeyType, MappedType, HashFunction>,
                                         typename HashNode<KeyType, MappedType, HashFunction>::NodeHashF> >
    {
    };

    // src: PDB 1.10.155 (base)
    template <class KeyType, class MappedType, int Id, class HashFunction>
    class HashIdentityLH : public HashUncachedLH<KeyType, MappedType, HashFunction, Id>
    {
    };

    // src: PDB 1.10.155 (member, constructor)
    class KeyModifiers
    {
    public:
        KeyModifiers() : States(0) {}

    private:
        unsigned char States;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (members, the event codes, constructor): an event and its input details
        class EventId
        {
        public:
            enum IdCode
            {
                Event_Invalid = 0
            };

            EventId(unsigned long id)
                : Id(id), WcharCode(0), KeyCode(0), AsciiCode(0), RollOverCnt(0), MouseWheelDelta(0)
            {
                ControllerIndex = -1;
            }

        private:
            unsigned long Id;
            unsigned long WcharCode;
            unsigned long KeyCode;
            union
            {
                unsigned char AsciiCode;
                unsigned char ButtonId;
                unsigned int TouchID;
            };
            unsigned char RollOverCnt;
            union
            {
                char ControllerIndex;
                char MouseIndex;
                char KeyboardIndex;
            };
            KeyModifiers KeysState;
            char MouseWheelDelta;
        };

        // src: PDB 1.10.155 (slot 0)
        class AvmDisplayObjBase
        {
        public:
            virtual ~AvmDisplayObjBase();
        };

        // src: PDB 1.10.155 (bases, member, GetAvmObjImpl): the display object's ActionScript side sits
        // AvmObjOffset four-byte units into it
        class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, 322>
        {
        public:
            AvmDisplayObjBase* GetAvmObjImpl()
            {
                return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned int*>(this) + AvmObjOffset);
            }

        private:
            uint8_t unknown018[0x55];
            unsigned char AvmObjOffset;
        };

        // src: PDB 1.10.155 (base)
        class DisplayObject : public DisplayObjectBase
        {
        };

        namespace AS3
        {
            // src: PDB 1.10.155 (bases, virtual slot 8 with its name); the slots this function does not call are named
            // by their vtable offsets
            class AvmDisplayObj : public AvmDisplayObjBase, public NewOverrideBase<323>
            {
            public:
                virtual void unknown008();
                virtual void unknown010();
                virtual void unknown018();
                virtual void unknown020();
                virtual void unknown028();
                virtual void unknown030();
                virtual void unknown038();
                virtual bool OnEvent(const EventId& id);
            };

            // src: PDB 1.10.155 (function name and parameter): the ActionScript side of a display object, none for
            // none
            inline AvmDisplayObj* ToAvmDisplayObj(DisplayObject* po)
            {
                if (!po)
                {
                    return 0;
                }
                return static_cast<AvmDisplayObj*>(po->GetAvmObjImpl());
            }

            // src: PDB 1.10.155 (member, QueueEvents): the display objects listening to each event
            class EventChains
            {
            public:
                typedef ArrayLH<WeakPtr<DisplayObject>, 2, ArrayDefaultPolicy> Chain;

                void QueueEvents(EventId::IdCode evtId);

            private:
                HashIdentityLH<int, AutoPtr<Chain>, 2, IdentityHash<int> > Chains;
            };

            // Queues the event on every display object of its chain still alive; the entries of dead ones are taken
            // out on the way.
            void EventChains::QueueEvents(EventId::IdCode evtId)
            {
                AutoPtr<Chain>* listeners = Chains.Get(evtId);
                if (listeners)
                {
                    Chain* entries = listeners->GetPtr();
                    for (unsigned __int64 position = 0; position < entries->GetSize();)
                    {
                        if ((*entries)[position] == 0)
                        {
                            entries->RemoveAt(position);
                            continue;
                        }
                        EventId evt(evtId);
                        Ptr<DisplayObject> target = (*entries)[position];
                        ToAvmDisplayObj(target)->OnEvent(evt);
                        ++position;
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_EventChains_QueueEvents

// @f4 0x1420c52a0  Scaleform/gfx/as3/as3_vm.cpp:736
namespace ns_Scaleform_GFx_AS3_VMAbcFile_RegisterUserDefinedClassTraits {
// src: PC_PDB_2019 0x1420c52a0 (function name, local name)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
struct AllocInfo;

// src: PDB 1.10.155 (class and its first slots; the two Alloc overloads take their slots in the reverse order of
// their declaration)
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(unsigned __int64, void*) = 0;
    virtual void DestroyArena(unsigned __int64) = 0;
    virtual bool ArenaIsEmpty(unsigned __int64) = 0;
    virtual MemoryHeap* CreateHeap(const char*, const void*) = 0;
    virtual void SetLimitHandler(void*) = 0;
    virtual void SetLimit(unsigned __int64) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(unsigned __int64, const AllocInfo* = 0) = 0;
    virtual void* Alloc(unsigned __int64, unsigned __int64, const AllocInfo* = 0) = 0;
    virtual void* Realloc(void*, unsigned __int64) = 0;
    virtual void Free(void*) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

// src: PDB 1.10.155 (class, AllocInHeap, Free)
class Memory
{
public:
    static void* AllocInHeap(MemoryHeap* heap, unsigned __int64 bytes) { return heap->Alloc(bytes); }
    static void Free(void* block) { Scaleform_Memory_pGlobalHeap->Free(block); }
};

// src: PDB 1.10.155 (class template; the operator new that takes a heap and a statistics id, and its matching
// operator delete)
template <int StatTag>
class NewOverrideBase
{
public:
    void* operator new(unsigned __int64 bytes, MemoryHeap* heap, int)
    {
        void* block = Memory::AllocInHeap(heap, bytes);
        return block;
    }
    void operator delete(void* block, MemoryHeap*, int)
    {
        Memory::Free(block);
    }
};

// src: PDB 1.10.155 (class template, member pV, the constructor from a pointer, GetPtr)
template <class Held>
class Pickable
{
public:
    explicit Pickable(Held* held) : pV(held) {}

public:
    Held* GetPtr() const { return pV; }

private:
    Held* pV;
};

// src: PDB 1.10.155 (class template, the construction of movable objects in place)
template <class ElemT>
class ConstructorMov
{
public:
    static void Construct(void* where)
    {
        ::new (where) ElemT;
    }

    static void Construct(void* where, const ElemT& item)
    {
        ::new (where) ElemT(item);
    }

    static void ConstructArray(void* where, unsigned __int64 count)
    {
        unsigned char* place = (unsigned char*)where;
        for (unsigned __int64 made = 0; made < count; ++made, place += sizeof(ElemT))
            Construct(place);
    }
};

// src: PDB 1.10.155 (class template, the base of the allocators of the local heap)
template <int StatTag>
class AllocatorBaseLH
{
};

// src: PDB 1.10.155 (struct template, the allocator of movable objects in the local heap)
template <class ElemT, int StatTag>
struct AllocatorLH : AllocatorBaseLH<StatTag>, ConstructorMov<ElemT>
{
};

// src: PDB 1.10.155 (struct, member Capacity); the access line is the library's
struct ArrayDefaultPolicy
{
private:
    unsigned __int64 Capacity;
};

// src: PDB 1.10.155 (struct template, the array data base: Data, Size and Policy; ResizeNoConstruct)
template <class ElemT, class AllocT, class PolicyT>
struct ArrayDataBase
{
    typedef ElemT ItemType;

    void ResizeNoConstruct(const void*, unsigned __int64);

    ElemT* Data;
    unsigned __int64 Size;
    PolicyT Policy;
};

// src: PDB 1.10.155 (struct template, base, Resize, PushBack)
template <class ElemT, class AllocT, class PolicyT>
struct ArrayData : ArrayDataBase<ElemT, AllocT, PolicyT>
{
    void Resize(unsigned __int64 wanted)
    {
        unsigned __int64 had = this->Size;
        ArrayDataBase<ElemT, AllocT, PolicyT>::ResizeNoConstruct(this, wanted);
        if (wanted > had)
            AllocT::ConstructArray(this->Data + had, wanted - had);
    }

    void PushBack(const ElemT& item)
    {
        ArrayDataBase<ElemT, AllocT, PolicyT>::ResizeNoConstruct(this, this->Size + 1);
        AllocT::Construct(this->Data + this->Size - 1, item);
    }
};

// src: PDB 1.10.155 (class template, member Data, GetSize, Resize, operator[], PushBack); the access lines are the
// library's
template <class DataT>
class ArrayBase
{
public:
    unsigned __int64 GetSize() const { return Data.Size; }
    void Resize(unsigned __int64 wanted) { Data.Resize(wanted); }

    typename DataT::ItemType& operator[](unsigned __int64 at) { return Data.Data[at]; }
    const typename DataT::ItemType& operator[](unsigned __int64 at) const { return Data.Data[at]; }

    void PushBack(const typename DataT::ItemType& item) { Data.PushBack(item); }

protected:
    DataT Data;
};

// src: PDB 1.10.155 (class template, base)
template <class ElemT, int StatTag, class PolicyT>
class ArrayLH : public ArrayBase<ArrayData<ElemT, AllocatorLH<ElemT, StatTag>, PolicyT> >
{
};

// src: PDB 1.10.155 (class template, the construction of plain objects in place)
template <class ElemT>
class ConstructorPOD
{
};

// src: PDB 1.10.155 (struct template, the allocator of plain objects in the local heap)
template <class ElemT, int StatTag>
struct AllocatorLH_POD : AllocatorBaseLH<StatTag>, ConstructorPOD<ElemT>
{
};

// src: PDB 1.10.155 (class template, base)
template <class ElemT, int StatTag, class PolicyT>
class ArrayLH_POD : public ArrayBase<ArrayData<ElemT, AllocatorLH_POD<ElemT, StatTag>, PolicyT> >
{
};

// src: PDB 1.10.155 (class template, member pObject, operator-> with the library's force-inline marker)
template <class T>
class Ptr
{
public:
    __forceinline T* operator->() const { return pObject; }

protected:
    T* pObject;
};

// src: PDB 1.10.155 (class, the virtual destructor); the reference count is one gap
class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();

protected:
    unsigned char unknown008[8];
};

// src: PDB 1.10.155 (class, base)
class RefCountImpl : public RefCountImplCore
{
};

// src: PDB 1.10.155 (inline functions)
inline unsigned __int64 SFstrlen(const char* text)
{
    return strlen(text);
}

// src: PDB 1.10.155 (inline functions)
inline int SFstrncmp(const char* left, const char* right, unsigned __int64 count)
{
    return strncmp(left, right, count);
}

// src: PDB 1.10.155 (class, members pStr and Size, the constructors from a pointer and a size and from a C string,
// ToCStr, GetSize)
class StringDataPtr
{
public:
    StringDataPtr(const char* text, unsigned __int64 count)
        : pStr(text), Size(count) {}
    StringDataPtr(const char* text)
        : pStr(text), Size((text != NULL) ? SFstrlen(text) : 0) {}

public:
    const char* ToCStr() const { return pStr; }
    unsigned __int64 GetSize() const { return Size; }

protected:
    const char* pStr;
    unsigned __int64 Size;
};

// src: PDB 1.10.155 (struct template; the allocator that takes the heap as an argument)
template <class T, int Id>
struct AllocatorDH
{
};

// src: PDB 1.10.155 (struct template of the library's hash node, its nested reference and functors)
template <class KeyT, class ValT, class HashT>
struct HashNode
{
    KeyT First;
    ValT Second;

    struct NodeRef
    {
        const KeyT* pFirst;
        const ValT* pSecond;

        NodeRef(const KeyT& firstItem, const ValT& secondItem) : pFirst(&firstItem), pSecond(&secondItem) {}
        NodeRef(const NodeRef& other) : pFirst(other.pFirst), pSecond(other.pSecond) {}

        unsigned __int64 GetHash() const { return HashT()(*pFirst); }
    };

    HashNode(const HashNode& from) : First(from.First), Second(from.Second) {}
    HashNode(const NodeRef& from) : First(*from.pFirst), Second(*from.pSecond) {}

    void operator=(const NodeRef& from)
    {
        First = *from.pFirst;
        Second = *from.pSecond;
    }

    struct NodeHashF
    {
        template <class QueryT>
        unsigned __int64 operator()(const QueryT& probe) const { return probe.GetHash(); }
    };

    struct NodeAltHashF
    {
        template <class QueryT>
        unsigned __int64 operator()(const QueryT& probe) const { return HashNode<KeyT, ValT, HashT>::CalcHash(probe); }
    };

    template <class QueryT>
    bool operator==(const QueryT& probe) const { return (First == probe); }

    template <class QueryT>
    static unsigned __int64 CalcHash(const QueryT& probe) { return HashT()(probe); }
};

// src: PDB 1.10.155 (class template, the chained table entry that caches the hash)
template <class NodeT, class HashT>
class HashsetCachedNodeEntry
{
public:
    __int64 NextInChain;
    unsigned __int64 HashValue;
    NodeT Value;

    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}
    HashsetCachedNodeEntry(const typename NodeT::NodeRef& ref, __int64 chain) : NextInChain(chain), Value(ref) {}

    bool IsEmpty() const { return NextInChain == -2; }
    bool IsEndOfChain() const { return NextInChain == -1; }
    unsigned __int64 GetCachedHash(unsigned __int64) const { return HashValue; }
    void SetCachedHash(unsigned __int64 hash) { HashValue = hash; }

    void Clear()
    {
        Value.~NodeT();
        NextInChain = -2;
    }
};

// src: PDB 1.10.155 (class template, Add, RemoveAlt, CheckExpand, add, E, setRawCapacity, the table and the member
// pTable); the access lines are the library's
template <class ValT, class HashT, class AltHashT, class AllocT, class EntryT>
class HashSetBase
{
public:
    template <class RefT>
    void Add(void* heapAt, const RefT& item)
    {
        unsigned __int64 keyHash = HashT()(item);
        add(heapAt, item, keyHash);
    }

    template <class QueryT>
    void RemoveAlt(const QueryT& wanted)
    {
        if (pTable == NULL)
            return;

        unsigned __int64 wantedHash = AltHashT()(wanted);
        __int64 at = wantedHash & pTable->SizeMask;

        EntryT* entry = &E(at);

        // An empty entry, or one another chain holds: nothing to remove
        if (entry->IsEmpty() || (entry->GetCachedHash(pTable->SizeMask) != (unsigned __int64)at))
            return;

        __int64 home = at;
        __int64 previous = -1;

        while ((entry->GetCachedHash(pTable->SizeMask) != (unsigned __int64)home) || !(entry->Value == wanted))
        {
            // Walk the chain; its end means the key is not there
            previous = at;
            at = entry->NextInChain;
            if (at == -1)
                return;
            entry = &E(at);
        }

        if (home == at)
        {
            // The entry heads its chain: its follower moves up into it, and the follower's entry is cleared
            if (!entry->IsEndOfChain())
            {
                EntryT* follower = &E(entry->NextInChain);
                entry->Clear();
                new (entry) EntryT(*follower);
                entry = follower;
            }
        }
        else
        {
            // The entry before it in the chain is linked past it
            E(previous).NextInChain = entry->NextInChain;
        }

        entry->Clear();
        pTable->EntryCount--;
    }

    void CheckExpand(void* pmemAddr)
    {
        if (pTable == 0)
        {
            setRawCapacity(pmemAddr, 8);
        }
        else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4)
        {
            setRawCapacity(pmemAddr, (pTable->SizeMask + 1) * 2);
        }
    }

private:
    template <class RefT>
    void add(void* pmemAddr, const RefT& key, unsigned __int64 hashValue)
    {
        CheckExpand(pmemAddr);
        hashValue &= pTable->SizeMask;

        pTable->EntryCount++;

        __int64 home = hashValue;
        EntryT* homeEntry = &(E(home));

        if (homeEntry->IsEmpty())
        {
            new (homeEntry) EntryT(key, -1);
        }
        else
        {
            __int64 vacant = home;
            do
            {
                vacant = (vacant + 1) & pTable->SizeMask;
            } while (!E(vacant).IsEmpty());

            EntryT* vacantEntry = &E(vacant);

            if (homeEntry->GetCachedHash(pTable->SizeMask) == (unsigned __int64)home)
            {
                // The occupant belongs here: it moves to the vacant entry and the new node heads the chain
                new (vacantEntry) EntryT(*homeEntry);

                homeEntry->Value = key;
                homeEntry->NextInChain = vacant;
            }
            else
            {
                // The occupant belongs to another chain: the link to it is moved to the vacant entry
                __int64 walk = homeEntry->GetCachedHash(pTable->SizeMask);
                for (;;)
                {
                    EntryT* link = &E(walk);
                    if (link->NextInChain == home)
                    {
                        new (vacantEntry) EntryT(*homeEntry);
                        link->NextInChain = vacant;
                        break;
                    }
                    walk = link->NextInChain;
                }

                homeEntry->Value = key;
                homeEntry->NextInChain = -1;
            }
        }

        homeEntry->SetCachedHash(hashValue);
    }

    EntryT& E(unsigned __int64 pos)
    {
        return *(((EntryT*)(pTable + 1)) + pos);
    }

    void setRawCapacity(void*, unsigned __int64);

    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

    TableType* pTable;
};

// src: PDB 1.10.155 (class template, member pHeap, Add); the access lines are the library's
template <class ValT, class HashT, class AltHashT, int Id, class EntryT>
class HashSetDH : public HashSetBase<ValT, HashT, AltHashT, AllocatorDH<ValT, Id>, EntryT>
{
    void* pHeap;

public:
    template <class RefT>
    void Add(const RefT& item)
    {
        HashSetBase<ValT, HashT, AltHashT, AllocatorDH<ValT, Id>, EntryT>::Add(pHeap, item);
    }
};

// src: PDB 1.10.155 (class template, member mHash, Add, Remove)
template <class KeyT, class ValT, class HashT, class AllocT, class NodeT, class EntryT, class ContainerT>
class Hash
{
public:
    ContainerT mHash;

public:
    void Add(const KeyT& key, const ValT& value)
    {
        typename NodeT::NodeRef e(key, value);
        mHash.Add(e);
    }

    inline void Remove(const KeyT& doomed)
    {
        mHash.RemoveAlt(doomed);
    }
};

// src: PDB 1.10.155 (class template, the hash of the heap-argument allocator)
template <class KeyT, class ValT, class HashT, int Id>
class HashDH
    : public Hash<KeyT, ValT, HashT, AllocatorDH<KeyT, Id>, HashNode<KeyT, ValT, HashT>,
        HashsetCachedNodeEntry<HashNode<KeyT, ValT, HashT>, typename HashNode<KeyT, ValT, HashT>::NodeHashF>,
        HashSetDH<HashNode<KeyT, ValT, HashT>, typename HashNode<KeyT, ValT, HashT>::NodeHashF,
            typename HashNode<KeyT, ValT, HashT>::NodeAltHashF, Id,
            HashsetCachedNodeEntry<HashNode<KeyT, ValT, HashT>, typename HashNode<KeyT, ValT, HashT>::NodeHashF> > >
{
};

namespace GFx
{
class ASStringManager;

// src: PDB 1.10.155 (struct, members, AddRef, Release, ReleaseNode)
struct ASStringNode
{
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
        {
            ReleaseNode();
        }
    }
    void ReleaseNode();

    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pNextAlloc;
    unsigned long RefCount;
    unsigned long HashFlags;
    unsigned int Size;
};

// src: PDB 1.10.155 (struct, member pNode, the constructor from a node)
struct ASStringNodeHolder
{
    ASStringNodeHolder(ASStringNode* node) : pNode(node) {}

    ASStringNode* pNode;
};

// src: PDB 1.10.155 (class, protected base, the constructor from a node, the copy constructor, ToCStr, GetSize,
// GetHashFlags, GetHash, GetNode); the hash is the low 24 bits of the node's flags
class ASConstString : protected ASStringNodeHolder
{
public:
    explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}
    ASConstString(const ASConstString& from) : ASStringNodeHolder(from.pNode) {}

public:
    const char* ToCStr() const { return pNode->pData; }
    unsigned GetSize() const { return pNode->Size; }

    unsigned GetHashFlags() const { return pNode->HashFlags; }
    unsigned GetHash() const { return GetHashFlags() & 0xffffff; }

    ASStringNode* GetNode() const { return pNode; }
};

// src: PDB 1.10.155 (class, base, the constructor from a node, the copy constructor, the destructor, operator=,
// operator==, AssignNode)
class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
    ASString(const ASString& from) : ASConstString(from) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    void operator=(const ASString& src) { AssignNode(src.pNode); }

    bool operator==(const ASString& that) const { return pNode == that.pNode; }

    void AssignNode(ASStringNode* pnode)
    {
        pnode->AddRef();
        pNode->Release();
        pNode = pnode;
    }
};

namespace AS3
{
class Value;
class VM;
class VMAbcFile;
class VMAppDomain;

template <int Id>
class RefCountCollector;

class ASRefCountCollector;
class STPtr;

template <class Pointee>
class SPtr;

// src: PDB 1.10.155 (class template, base, member RefCount, the first slots, AddRef, Release, ReleaseInternal,
// the States enumerators); the reference count is the low 22 bits, the state bits are 28 to 30 and the
// to-be-finalized flag is 0x400000 (literals, the PDB lacks the enumerators); the collector links before it are
// one gap; the access and friend lines are the library's
template <int Id>
class RefCountBaseGC : public NewOverrideBase<Id>
{
    friend class RefCountCollector<Id>;
    friend class ASRefCountCollector;
    friend class Value;
    friend class STPtr;
    template <class Pointee>
    friend class SPtr;
    template <class Pointee>
    friend class APtr;
    template <class Picked>
    friend class Scaleform::Pickable;

private:
    enum States
    {
        State_InUse,
        State_InCycle,
        State_Garbage,
        State_Root,
        State_Removed,
        State_TempInUse
    };

    unsigned char unknown008[0x18];
    mutable unsigned long RefCount;

    void Increment() const { ++RefCount; }
    unsigned Decrement() const { return --RefCount & 0x3fffffu; }

    virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;

    bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
    void SetState(States newState) const { RefCount = (RefCount & ~(7u << 28)) | ((newState & 7u) << 28); }
    void ReleaseInternal() const;

protected:
    virtual ~RefCountBaseGC();
    virtual void Finalize_GC();

private:
    void AddRef() const
    {
        Increment();
        SetState(State_InUse);
        RefCount &= ~0x400000u;
    }

    void Release() const;
};

// src: PC_PDB_2019 0x1420c5aa0 (function name; kept copy); defined after its class, as the library's header does
template <int Id>
inline void RefCountBaseGC<Id>::Release() const
{
    if (IsRefCntZero())
        return;

    Decrement();
    ReleaseInternal();
}

// src: PDB 1.10.155 (class, base)
class GASRefCountBase : public RefCountBaseGC<328>
{
};

namespace Abc
{
// src: PDB 1.10.155 (enumeration and enumerators)
enum NamespaceKind
{
    NS_Undefined = -1,
    NS_Public,
    NS_Protected,
    NS_StaticProtected,
    NS_Private,
    NS_Explicit,
    NS_PackageInternal
};

// src: PDB 1.10.155 (class, members Ind, NextIndex and NameIndex, GetNameInd, GetNamespaceInd); the kind is one gap
class Multiname
{
public:
    long GetNameInd() const { return NameIndex; }
    long GetNamespaceInd() const { return Ind; }

public:
    long Ind;
    long NextIndex;
    long NameIndex;
    unsigned char unknown00c[4];
};

// src: PDB 1.10.155 (class, base, member const_multiname, GetMultiname); the members before and after it are gaps
class ConstPool : public NewOverrideBase<339>
{
public:
    const Multiname& GetMultiname(unsigned __int64 at) const { return const_multiname[at]; }

private:
    unsigned char unknown000[0x88];
    ArrayLH<Multiname, 339, ArrayDefaultPolicy> const_multiname;
    unsigned char unknown0a0[0x18];
};

// src: PDB 1.10.155 (class); its base and members are one gap
class HasCode
{
    unsigned char unknown000[0x20];
};

// src: PDB 1.10.155 (class, base, member name_ind, GetName); the members around name_ind are gaps
class Instance : public HasCode
{
public:
    const Multiname& GetName(const ConstPool& pool) const;

private:
    unsigned char unknown020[4];
    long name_ind;
    unsigned char unknown028[0x20];
};

// src: PDB 1.10.155 (the instance's name, defined after the classes in the library's header)
inline const Multiname& Instance::GetName(const ConstPool& pool) const
{
    const Multiname& qname = pool.GetMultiname(name_ind);

    return qname;
}

// src: PDB 1.10.155 (class, base, member inst_info, GetName, GetInstanceInfo); the static part is one gap
class ClassInfo : public NewOverrideBase<338>
{
public:
    const Multiname& GetName(const ConstPool& pool) const
    {
        return GetInstanceInfo().GetName(pool);
    }

public:
    const Instance& GetInstanceInfo() const
    {
        return inst_info;
    }

private:
    Instance inst_info;
    unsigned char unknown048[0x20];
};

// src: PDB 1.10.155 (class, base, member Info, GetSize, Get)
class ClassTable : public NewOverrideBase<338>
{
public:
    unsigned __int64 GetSize() const
    {
        return Info.GetSize();
    }
    const ClassInfo& Get(unsigned __int64 at) const
    {
        return *Info[at];
    }

private:
    ArrayLH_POD<ClassInfo*, 338, ArrayDefaultPolicy> Info;
};

// src: PDB 1.10.155 (class, bases, members Const_Pool and AS3_Classes, GetConstPool, GetClasses); the members
// between are gaps
class File : public NewOverrideBase<338>, public RefCountImpl
{
public:
    const ConstPool& GetConstPool() const
    {
        return Const_Pool;
    }
    const ClassTable& GetClasses() const
    {
        return AS3_Classes;
    }

private:
    unsigned char unknown010[0x18];
    ConstPool Const_Pool;
    unsigned char unknown0e0[0x48];
    ClassTable AS3_Classes;
    unsigned char unknown140[0x30];
};
}

namespace ClassTraits
{
class Traits;
class UserDefined;
}

namespace Instances
{
namespace fl
{
// src: PDB 1.10.155 (class, base, members Kind, IsInterface, VMRef and Uri, operator==, GetUri, GetKind, CalcHash,
// GetHash); the members after Uri are one gap
class Namespace : public GASRefCountBase
{
public:
    bool operator==(const Namespace& that) const
    {
        return (Uri == that.Uri) && (Kind == that.Kind);
    }

    const ASString& GetUri() const { return Uri; }
    Abc::NamespaceKind GetKind() const { return static_cast<Abc::NamespaceKind>(Kind); }

    static unsigned CalcHash(Abc::NamespaceKind nsKind, const ASString& uriText)
    {
        return (uriText.GetHash() << 2) ^ nsKind;
    }
    unsigned GetHash() const
    {
        return CalcHash(GetKind(), Uri);
    }

private:
    __int64 Kind : 4;
    unsigned __int64 IsInterface : 1;
    VM& VMRef;
    ASString Uri;
    unsigned char unknown040[0x28];
};

// src: PDB 1.10.155 (class, base, GetClassTraits)
class GlobalObjectCPP : public GASRefCountBase
{
public:
    ClassTraits::Traits* GetClassTraits(const ASString& name, const Namespace& ns);

private:
    unsigned char unknown028[0x40];
};
}
}

// src: PDB 1.10.155 (class, member Result, the constructors, the destructor, the conversion to bool)
class CheckResult
{
public:
    CheckResult(bool passed) : Result(passed) {}
    CheckResult(const CheckResult& from) : Result(from.Result) {}
    ~CheckResult() {}

    operator bool() const { return Result; }

private:
    bool Result;
};

// src: PDB 1.10.155 (class template, member pObject; the constructors from a pointer and from a pickable pointer, the
// copy constructor, the destructor, the assignment, SetPtr, Set, operator->, operator*, GetPtr, the conversion to a
// pointer, AddRef and Release); the access and friend lines are the library's
template <class Pointee>
class SPtr
{
public:
    friend class Value;
    template <class Held>
    friend class APtr;

public:
    SPtr(Pointee* target = NULL)
        : pObject(target)
    {
        AddRef();
    }
    SPtr(const SPtr<Pointee>& from)
        : pObject(from.pObject)
    {
        AddRef();
    }
    ~SPtr()
    {
        Release();
    }

public:
    SPtr(Pickable<Pointee> picked)
        : pObject(picked.GetPtr())
    {
    }

public:
    SPtr<Pointee>& operator=(const SPtr<Pointee>& from)
    {
        return Set(from);
    }

public:
    SPtr<Pointee>& SetPtr(Pointee* target)
    {
        if (target != pObject)
        {
            if (target)
                target->AddRef();
            Release();

            pObject = target;
        }

        return *this;
    }
    SPtr<Pointee>& Set(const SPtr<Pointee>& from)
    {
        if (&from != this)
        {
            from.AddRef();
            Release();

            pObject = from.pObject;
        }

        return *this;
    }

public:
    Pointee* operator->() const { return pObject; }
    Pointee& operator*() const { return *pObject; }
    Pointee* GetPtr() const { return pObject; }
    operator Pointee*() const { return pObject; }

private:
    void AddRef() const
    {
        if (pObject)
            pObject->AddRef();
    }
    void Release()
    {
        if (pObject)
        {
            // A pointer with its low bit set holds no reference: the bit is cleared, nothing is released
            if ((unsigned __int64)pObject & 1)
                pObject = (Pointee*)((unsigned __int64)pObject - 1);
            else
                pObject->Release();
        }
    }

private:
    mutable Pointee* pObject;
};

// src: PDB 1.10.155 (class); its members are one gap
class Slots
{
    unsigned char unknown000[0x50];
};

// src: PDB 1.10.155 (class, bases, the virtual members up to GetFilePtr, the name format enumeration); the members
// after the slots are one gap
class Traits : public GASRefCountBase, public Slots
{
public:
    virtual bool IsGlobal() const;

public:
    enum QNameFormat { qnfWithColons, qnfWithDot };
    virtual ASString GetName() const = 0;
    virtual ASString GetQualifiedName(QNameFormat = qnfWithColons) const = 0;

public:
    virtual unsigned GetFixedMemSize() const;

public:
    virtual VMAbcFile* GetFilePtr() const;

private:
    unsigned char unknown078[0x50];
};

namespace ClassTraits
{
// src: PDB 1.10.155 (class, base, the overrides of the collector walk and the names); its member is one gap
class Traits : public AS3::Traits
{
public:
    virtual void ForEachChild_GC(RefCountCollector<328>*, void (*)(RefCountCollector<328>*, const RefCountBaseGC<328>**)) const;

public:
    virtual ASString GetName() const;
    virtual ASString GetQualifiedName(QNameFormat = qnfWithColons) const;

private:
    unsigned char unknown0c8[8];
};

// src: PDB 1.10.155 (class, base, members File and class_info, the constructor, the destructor, GetFile, Initialize)
class UserDefined : public Traits
{
public:
    UserDefined(VMAbcFile&, VM&, const Abc::ClassInfo&);
    ~UserDefined();

public:
    VMAbcFile& GetFile() const { return *File; }

    CheckResult Initialize();

private:
    SPtr<VMAbcFile> File;
    const Abc::ClassInfo& class_info;
};
}

// src: PDB 1.10.155 (class template, nested struct Key with its hash functor, the container, Get, Add, Remove); the
// access and friend lines are the library's
template <class MappedT, int Id>
class MultinameHash
{
    friend class VM;

    struct Key
    {
        ASString Name;
        SPtr<const Instances::fl::Namespace> pNs;

        Key(const ASString& keyName, const Instances::fl::Namespace* keySpace) : Name(keyName), pNs(keySpace) {}
        Key(const Key& from) : Name(from.Name), pNs(from.pNs) {}

        bool operator==(const Key& that) const
        {
            return (Name == that.Name) && (*pNs == *that.pNs);
        }

        struct HashFunctor
        {
            unsigned __int64 operator()(const Key& data) const { return data.Name.GetHash() ^ data.pNs->GetHash(); }
        };
    };

    HashDH<Key, MappedT, typename Key::HashFunctor, Id> Entries;

public:
    MappedT* Get(const ASString&, const Instances::fl::Namespace&);

    void Add(const ASString& name, const Instances::fl::Namespace& ns, const MappedT& val)
    {
        Entries.Add(Key(name, &ns), val);
    }
    void Remove(const ASString& name, const Instances::fl::Namespace& ns)
    {
        Entries.Remove(Key(name, &ns));
    }
};

class NamespaceSet;

namespace InstanceTraits
{
class Traits;
}

namespace Abc
{
class MbiInd;
}

// src: PDB 1.10.155 (class, base, members VMRef, AppDomain, IntStrings and LoadedClasses, the interned look-ups,
// GetMultiname, RegisterLoadedClass, GetAppDomain, GetVM, the virtual makers of the interned entries,
// AddClassTrait, RemoveClassTrait, UnregisterUserDefinedClassTraits); the members between are gaps
class VMFile : public GASRefCountBase
{
public:
    Instances::fl::Namespace& GetInternedNamespace(unsigned __int64);
    ASString GetInternedString(unsigned __int64);

    virtual const Abc::Multiname& GetMultiname(unsigned __int64) const = 0;

    void RegisterLoadedClass(const SPtr<ClassTraits::Traits>& loaded)
    {
        LoadedClasses.PushBack(loaded);
    }

public:
    VMAppDomain& GetAppDomain() const
    {
        return *AppDomain;
    }

    VM& GetVM() const
    {
        return VMRef;
    }

protected:
    virtual Pickable<Instances::fl::Namespace> MakeInternedNamespace(const Abc::Multiname&) const = 0;
    virtual Pickable<Instances::fl::Namespace> MakeInternedNamespace(unsigned __int64) const = 0;
    virtual Pickable<NamespaceSet> MakeInternedNamespaceSet(unsigned __int64) = 0;
    virtual Pickable<InstanceTraits::Traits> MakeActivationInstanceTraits(const Abc::MbiInd) = 0;
    virtual ASString MakeInternedString(unsigned __int64) const = 0;

    void AddClassTrait(const ASString& name, const Instances::fl::Namespace& ns, ClassTraits::Traits* val);
    void RemoveClassTrait(const ASString& name, const Instances::fl::Namespace& ns);

    void UnregisterUserDefinedClassTraits();

private:
    VM& VMRef;
    SPtr<VMAppDomain> AppDomain;
    unsigned char unknown038[0x20];
    ArrayLH<SPtr<ASStringNode>, 340, ArrayDefaultPolicy> IntStrings;
    unsigned char unknown070[8];
    ArrayLH<SPtr<ClassTraits::Traits>, 340, ArrayDefaultPolicy> LoadedClasses;
    unsigned char unknown090[8];
};

// src: PDB 1.10.155 (class, base, members File and Children, GetConstPool, GetClasses,
// RegisterUserDefinedClassTraits); the members between and after are gaps
class VMAbcFile : public VMFile
{
public:
    const Abc::ConstPool& GetConstPool() const { return File->GetConstPool(); }
    const Abc::ClassTable& GetClasses() const { return File->GetClasses(); }

private:
    bool RegisterUserDefinedClassTraits();

private:
    Ptr<Abc::File> File;
    unsigned char unknown0a0[0x10];
    ArrayLH<SPtr<VMAbcFile>, 340, ArrayDefaultPolicy> Children;
    unsigned char unknown0c8[0x20];
};

bool IsScaleformGFx(const Instances::fl::Namespace& ns);

// src: PDB 1.10.155 (class, base, members ParentDomain and ClassTraitsSet, GetClassTrait, AddClassTrait,
// RemoveClassTrait); the child domains are one gap
class VMAppDomain : public GASRefCountBase
{
public:
    ClassTraits::Traits** GetClassTrait(const ASString& name, const Instances::fl::Namespace& ns);
    void AddClassTrait(const ASString& name, const Instances::fl::Namespace& ns, ClassTraits::Traits* val);
    void RemoveClassTrait(const ASString& name, const Instances::fl::Namespace& ns);

private:
    VMAppDomain* ParentDomain;
    MultinameHash<ClassTraits::Traits*, 329> ClassTraitsSet;
    unsigned char unknown040[0x18];
};

// src: PC_PDB_2019 0x14207b380 (function name, parameter names; kept copy); defined after the domain class, as the
// library's header does
inline void VMFile::AddClassTrait(const ASString& name, const Instances::fl::Namespace& ns, ClassTraits::Traits* val)
{
    GetAppDomain().AddClassTrait(name, ns, val);
}

// src: PDB 1.10.155 (method); defined after the domain class, as the library's header does
inline void VMFile::RemoveClassTrait(const ASString& name, const Instances::fl::Namespace& ns)
{
    GetAppDomain().RemoveClassTrait(name, ns);
}

// src: PDB 1.10.155 (class, members MHeap, HandleException, SystemDomain and GlobalObject, the class traits look-ups,
// GetMemoryHeap, IsException, OutputAndIgnoreException, GetGlobalObjectCPP, GetSystemAppDomain); the members between
// are gaps; the access and friend lines are the library's
class VM
{
    friend class VMAbcFile;

public:
    const ClassTraits::Traits* GetRegisteredClassTraits(const ASString& name, const Instances::fl::Namespace& ns, VMAppDomain& appDomain);
    const ClassTraits::Traits* Resolve2ClassTraits(const ASString& name, const Instances::fl::Namespace& ns, VMAppDomain& appDomain);

public:
    MemoryHeap* GetMemoryHeap() const
    {
        return MHeap;
    }

public:
    bool IsException() const
    {
        return HandleException;
    }

    void OutputAndIgnoreException();

public:
    Instances::fl::GlobalObjectCPP& GetGlobalObjectCPP()
    {
        return *GlobalObject;
    }

private:
    // src: PDB 1.10.155 (VM::GetUserDefinedTraits, at this address; the shared map has no name for it)
    ClassTraits::UserDefined& GetUserDefinedTraits(VMFile&, const Abc::ClassInfo&);

public:
    VMAppDomain& GetSystemAppDomain() const
    {
        return *SystemDomain;
    }

private:
    unsigned char unknown000[0x30];
    MemoryHeap* const MHeap;
    unsigned char unknown038[0x70];
    bool HandleException;
    unsigned char unknown0a9[0xef];
    SPtr<VMAppDomain> SystemDomain;
    unsigned char unknown1a0[0xf0];
    SPtr<Instances::fl::GlobalObjectCPP> GlobalObject;
    unsigned char unknown298[0x38];
};

// src: PC_PDB_2019 0x1420a7ab0 (function name, parameter name)
// @f4-second-body 0x1420a7ab0
// The interned string of an index: the table grows to hold the index, an empty entry is made by the file
// written after the Scaleform GFx 4.3 source
ASString VMFile::GetInternedString(unsigned __int64 strIndex)
{
    if (strIndex >= IntStrings.GetSize())
        IntStrings.Resize(strIndex + 1);

    if (IntStrings[strIndex].GetPtr() == NULL)
        IntStrings[strIndex].SetPtr(MakeInternedString(strIndex).GetNode());

    return ASString(IntStrings[strIndex]);
}

// The classes of the file are registered as user-defined class traits, then initialized; a class another file
// already defines makes that file a child of this one. False when classes were found but none was registered, or
// when one failed to initialize (the whole file is then unregistered).
// src: PC_PDB_2019 0x1420c52a0 (function name, local name)
// written after the Scaleform GFx 4.2 source
bool VMAbcFile::RegisterUserDefinedClassTraits()
{
    const Abc::ClassTable& table = GetClasses();
    unsigned __int64 registered = 0;
    VM& machine = GetVM();

    // Register the traits of the classes no file has registered yet
    for (unsigned __int64 at = 0; at < table.GetSize(); ++at)
    {
        const Abc::ClassInfo& info = table.Get(at);
        const Abc::Multiname& qname = info.GetName(GetConstPool());
        const ASString str_name = GetInternedString(qname.GetNameInd());
        const Instances::fl::Namespace& space = GetInternedNamespace(qname.GetNamespaceInd());

        // The scaleform extension packages are skipped
        if (IsScaleformGFx(space))
            continue;

        const ClassTraits::Traits* known = machine.Resolve2ClassTraits(str_name, space, GetAppDomain());
        if (known == NULL)
        {
            // 334: the statistics id of class traits memory (a literal, the PDB lacks the enumerator)
            Pickable<ClassTraits::Traits> created(new (machine.GetMemoryHeap(), 334) ClassTraits::UserDefined(*this, machine, info));
            AddClassTrait(str_name, space, created.GetPtr());
            ++registered;
            RegisterLoadedClass(created);
        }
        else
        {
            // Another file defines the class: that file becomes a child of this one, once
            VMAbcFile* owner = known->GetFilePtr();
            if (owner)
            {
                bool listed = false;
                const unsigned __int64 count = Children.GetSize();
                for (unsigned __int64 k = 0; k < count; ++k)
                {
                    if (Children[k].GetPtr() == owner)
                    {
                        listed = true;
                        break;
                    }
                }

                if (!listed)
                    Children.PushBack(owner);
            }
        }
    }

    if (registered == 0 && table.GetSize() != 0)
        return false;

    bool failed = false;

    // Initialize the traits this file registered
    for (unsigned __int64 at = 0; at < table.GetSize(); ++at)
    {
        const Abc::ClassInfo& info = table.Get(at);
        const Abc::Multiname& qname = info.GetName(GetConstPool());
        const ASString str_name = GetInternedString(qname.GetNameInd());
        const Instances::fl::Namespace& space = GetInternedNamespace(qname.GetNamespaceInd());

        if (IsScaleformGFx(space))
            continue;

        ClassTraits::UserDefined& traits = machine.GetUserDefinedTraits(*this, info);

        // A class another file defines is left to that file
        if (&traits.GetFile() != this)
            continue;

        // Initialize() can throw: the traits are then removed and the whole file is unregistered
        if (!traits.Initialize())
        {
            if (machine.IsException())
                machine.OutputAndIgnoreException();

            RemoveClassTrait(str_name, space);
            --registered;
            failed = true;
            break;
        }
    }

    if (failed)
    {
        UnregisterUserDefinedClassTraits();
        return false;
    }

    return (table.GetSize() == 0 || (table.GetSize() != 0 && registered != 0));
}

// src: PC_PDB_2019 0x1420a3420 (function name, parameter names)
// @f4-second-body 0x1420a3420
// The class traits of a name and namespace: the parent domain's first, else this domain's own
// written after the Scaleform GFx 4.3 source
ClassTraits::Traits** VMAppDomain::GetClassTrait(const ASString& name, const Instances::fl::Namespace& ns)
{
    ClassTraits::Traits** found = NULL;

    if (ParentDomain != NULL)
        found = ParentDomain->GetClassTrait(name, ns);

    if (found == NULL)
        found = ClassTraitsSet.Get(name, ns);

    return found;
}

// src: PC_PDB_2019 0x14207b360 (function name, parameter names)
// @f4-second-body 0x14207b360
// The class traits of a name and namespace are added to the domain's set
// written after the Scaleform GFx 4.3 source
void VMAppDomain::AddClassTrait(const ASString& name, const Instances::fl::Namespace& ns, ClassTraits::Traits* val)
{
    ClassTraitsSet.Add(name, ns, val);
}

// The class traits of a name and namespace are removed from the domain's set
// written after the Scaleform GFx 4.3 source
void VMAppDomain::RemoveClassTrait(const ASString& name, const Instances::fl::Namespace& ns)
{
    ClassTraitsSet.Remove(name, ns);
}

// src: PC_PDB_2019 0x1420b52e0 (function name, parameter names)
// @f4-second-body 0x1420b52e0
// True when the namespace's uri starts with the scaleform extension package name
// written after the Scaleform GFx 4.3 source
// The function-local static string view of the package name is written out (its guard word and the object), because
// the shared map names neither; the human form's failed test is kept
bool IsScaleformGFx(const Instances::fl::Namespace& ns)
{
    // The static, written out: its guard word (bit 0) and the string view of the package name
    extern unsigned int S11_AS3_All;
    extern StringDataPtr scaleform_gfx;

    if ((S11_AS3_All & 1) == 0)
    {
        S11_AS3_All |= 1;
        scaleform_gfx = StringDataPtr("scaleform.gfx");
    }

    const ASString& uriString = ns.GetUri();
    const StringDataPtr uriText(uriString.ToCStr(), uriString.GetSize());

    return (uriText.GetSize() >= scaleform_gfx.GetSize() && SFstrncmp(uriText.ToCStr(), scaleform_gfx.ToCStr(), scaleform_gfx.GetSize()) == 0);
}

// src: PC_PDB_2019 0x1420ab800 (function name, parameter names)
// @f4-second-body 0x1420ab800
// The class traits registered under a name and namespace in a domain, or null
// written after the Scaleform GFx 4.3 source
const ClassTraits::Traits* VM::GetRegisteredClassTraits(const ASString& name, const Instances::fl::Namespace& ns, VMAppDomain& appDomain)
{
    ClassTraits::Traits** slot = appDomain.GetClassTrait(name, ns);
    return slot ? *slot : NULL;
}

// src: PC_PDB_2019 0x1420cc770 (function name, parameter names)
// @f4-second-body 0x1420cc770
// The class traits of a name and namespace: the registered ones first, else the global object's, which are then
// registered in the system domain
// written after the Scaleform GFx 4.3 source
const ClassTraits::Traits* VM::Resolve2ClassTraits(const ASString& name, const Instances::fl::Namespace& ns, VMAppDomain& appDomain)
{
    const ClassTraits::Traits* found = GetRegisteredClassTraits(name, ns, appDomain);

    if (found == NULL)
    {
        ClassTraits::Traits* traits = GetGlobalObjectCPP().GetClassTraits(name, ns);
        found = traits;

        if (found)
            GetSystemAppDomain().AddClassTrait(name, ns, traits);
    }

    return found;
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_VMAbcFile_RegisterUserDefinedClassTraits

// @f4 0x1420cd380  Scaleform/gfx/as3/as3_value.cpp:759
namespace ns_Scaleform_GFx_AS3_SF_ECMA_dtostr {
// src: PC_PDB_2019 0x1420cd380 (function name, parameter and local names)
// src: PDB 1.10.155 (the helpers' names, parameters and the local u)
namespace Scaleform
{
    // src: PDB 1.10.155 (function name and parameters)
    inline char* SFitoa(int val, char* dest, unsigned __int64 destsize, int radix)
    {
        _itoa_s(val, dest, destsize, radix);
        return dest;
    }

    // src: PDB 1.10.155 (function name and parameter)
    inline unsigned __int64 SFstrlen(const char* str)
    {
        return strlen(str);
    }

    namespace Alg
    {
        // src: PDB 1.10.155 (class, Copy)
        class MemUtil
        {
        public:
            static void* Copy(void* to, const void* from, unsigned __int64 size) { return memcpy(to, from, size); }
        };
    }

    // src: PDB 1.10.155 (function name)
    unsigned __int64 SFsprintf(char* dest, unsigned __int64 destsize, const char* format, ...);

    namespace GFx
    {
        namespace NumberUtil
        {
            // src: PDB 1.10.155 (function name, parameter, the local u): all exponent bits set and a fraction
            inline bool IsNaN(double v)
            {
                union
                {
                    unsigned __int64 bits;
                    double number;
                } u;
                u.number = v;
                return (u.bits & 0x7FF0000000000000ull) == 0x7FF0000000000000ull && (u.bits & 0xFFFFFFFFFFFFFull) != 0;
            }

            // src: PDB 1.10.155 (function name, parameter, the local u)
            inline bool IsPOSITIVE_INFINITY(double v)
            {
                union
                {
                    unsigned __int64 bits;
                    double number;
                } u;
                u.number = v;
                return u.bits == 0x7FF0000000000000ull;
            }

            // src: PDB 1.10.155 (function name, parameter, the local u)
            inline bool IsNEGATIVE_INFINITY(double v)
            {
                union
                {
                    unsigned __int64 bits;
                    double number;
                } u;
                u.number = v;
                return u.bits == 0xFFF0000000000000ull;
            }
        }

        namespace AS3
        {
            // Writes val into buffer the way ECMA-262 9.8.1 turns a number into a string and returns its length:
            // integers directly; otherwise with up to 16 significant digits (more for large values), a point for a
            // comma, no leading zeros in the exponent, and small negative exponents (down to e-6) written out as
            // leading zeros.
            unsigned __int64 SF_ECMA_dtostr(char* buffer, int bufflen, double val)
            {
                const int whole = static_cast<int>(val);
                if (val == whole)
                {
                    SFitoa(whole, buffer, bufflen, 10);
                    return SFstrlen(buffer);
                }

                if (NumberUtil::IsNaN(val))
                {
                    Alg::MemUtil::Copy(buffer, "NaN", 4);
                    return 3;
                }
                if (NumberUtil::IsPOSITIVE_INFINITY(val))
                {
                    Alg::MemUtil::Copy(buffer, "Infinity", sizeof("Infinity"));
                    return sizeof("Infinity") - 1;
                }
                if (NumberUtil::IsNEGATIVE_INFINITY(val))
                {
                    Alg::MemUtil::Copy(buffer, "-Infinity", sizeof("-Infinity"));
                    return sizeof("-Infinity") - 1;
                }

                char temp[40] = { 0 };
                char* out;
                char* in;

                // values from 1e16 up to 1e21 keep all their integer digits (17 to 21); the others 16 at most, the
                // digits a double holds exactly
                char format[] = "%.16g";
                const double magnitude = fabs(val);
                if (magnitude >= 1.0e16 && magnitude < 1.0e21)
                {
                    format[3] = '7';
                    if (magnitude >= 1.0e17)
                    {
                        format[3] = '8';
                        if (magnitude >= 1.0e18)
                        {
                            format[3] = '9';
                            if (magnitude >= 1.0e19)
                            {
                                format[2] = '2';
                                format[3] = '0';
                                if (magnitude >= 1.0e20)
                                {
                                    format[2] = '2';
                                    format[3] = '1';
                                }
                            }
                        }
                    }
                }

                const int length = static_cast<int>(SFsprintf(temp, sizeof(temp), format, val));

                // without an exponent, a last digit that follows zeros after the point is rounding noise: cut it off
                // with the zeros
                {
                    bool hasExponent = false;
                    for (int at = 0; at < length; ++at)
                    {
                        if (temp[at] == 'e')
                        {
                            hasExponent = true;
                            break;
                        }
                    }

                    if (!hasExponent)
                    {
                        int dotAt = 0;
                        bool hasDot = false;
                        for (; temp[dotAt] != 0; ++dotAt)
                        {
                            const char ch = temp[dotAt];
                            if (ch == '.' || ch == ',')
                            {
                                hasDot = true;
                                break;
                            }
                        }

                        if (hasDot && temp[length - 1] != '0')
                        {
                            int at = length - 2;
                            for (; at > dotAt; --at)
                            {
                                if (temp[at] != '0')
                                {
                                    break;
                                }
                            }

                            // at least one digit other than zero stays after the point
                            if (at < length - 2 && at != dotAt)
                            {
                                temp[at + 1] = 0;
                            }
                        }
                    }
                }

                // copy to buffer: a comma (from the locale) becomes a point, the exponent loses its leading zeros
                bool exponentNegative = false;
                int exponent = 0;
                for (out = buffer, in = temp; *in != 0; in++)
                {
                    if (*in == ',')
                    {
                        *out++ = '.';
                        continue;
                    }

                    if (*in == 'e')
                    {
                        *out++ = *in++;

                        if (*in == '-' || *in == '+')
                        {
                            if (*in == '-')
                            {
                                exponentNegative = true;
                            }
                            *out++ = *in++;
                        }

                        while (*in == '0')
                        {
                            in++;
                        }

                        while (*in >= '0' && *in <= '9')
                        {
                            exponent = exponent * 10 + (*in - '0');
                            *out++ = *in++;
                        }
                        break;
                    }

                    *out++ = *in;
                }

                // an exponent from e-1 to e-6 is written out instead: "0.", the zeros, then the digits without the point
                if (exponentNegative && exponent > 0 && exponent <= 6)
                {
                    in = temp;
                    out = buffer;
                    if (*in == '-')
                    {
                        in++;
                        out++;
                    }

                    // a single digit before the point, as printf writes an exponent
                    if (*in >= '1' && *in <= '9' && out[1] == '.')
                    {
                        *out++ = '0';
                        *out++ = '.';
                        for (int zeros = 1; zeros < exponent; zeros++)
                        {
                            *out++ = '0';
                        }

                        while (*in != 'e')
                        {
                            if (*in >= '0' && *in <= '9')
                            {
                                *out++ = *in;
                            }
                            in++;
                        }
                    }
                }

                *out = 0;
                return out - buffer;
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_SF_ECMA_dtostr

// @f4 0x1420da0c0  Scaleform/gfx/as3/as3_movieroot.cpp:4076
#pragma push_macro("GFX_MAX_MICE_SUPPORTED")
namespace ns_Scaleform_GFx_AS3_MovieRoot_UnloadMovie {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_MovieRoot.cpp:4104, MovieRoot::UnloadMovie

namespace Scaleform {

typedef unsigned char       UInt8;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
typedef short               SInt16;
typedef __int64             SPInt;
typedef unsigned __int64    UPInt;

enum StatBasicValues
{
    StatGroup_Default = 0,
    StatGroup_Core    = 16,
    Stat_Mem          = StatGroup_Default + 1,
    Stat_Default_Mem  = Stat_Mem + 1,
};

class MemoryHeap
{
public:
    virtual void* v00();
    virtual void* v01();
    virtual void* v02();
    virtual void* v03();
    virtual void* v04();
    virtual void* v05();
    virtual void* v06();
    virtual void* v07();
    virtual void* v08();
    virtual void* v09();
    virtual void* Alloc(UPInt size, const void* info = 0);
    virtual void* v11();
    virtual void  Free(void* ptr);
};

} // Scaleform

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap; // src: Scaleform::Memory::pGlobalHeap, Kernel/SF_Memory.h:107
extern char Scaleform_GFx_AS3_MovieRoot_UnloadMovie_TextFormatVisitor_vftable; // src: local TextFormatVisitor vftable in MovieRoot::UnloadMovie, GFx/AS3/AS3_MovieRoot.cpp:4199

namespace Scaleform {

// src: Kernel/SF_Memory.h:165 (SF_MEMORY_REDEFINE_NEW_IMPL)
template<int Stat>
class NewOverrideBase
{
public:
    enum { StatType = Stat };
    void* operator new(UPInt sz) { return Scaleform_Memory_pGlobalHeap->Alloc(sz, 0); }
    void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

class String
{
    void* pData;
};

// src: Kernel/SF_RefCount.h:67
class RefCountImplCore
{
protected:
    volatile int RefCount; // src: Kernel/SF_RefCount.h:70
public:
    RefCountImplCore() : RefCount(1) { }
    virtual ~RefCountImplCore();
    int GetRefCount() const { return RefCount; }
};

// src: Kernel/SF_RefCount.h:143
class RefCountImpl : public RefCountImplCore
{
public:
    void AddRef();
    void Release();
};

// src: Kernel/SF_RefCount.h:103
class RefCountNTSImplCore
{
protected:
    mutable int RefCount;
public:
    RefCountNTSImplCore() : RefCount(1) { }
    virtual ~RefCountNTSImplCore();
    int GetRefCount() const { return RefCount; }
};

// src: Kernel/SF_RefCount.h:166
class RefCountNTSImpl : public RefCountNTSImplCore
{
public:
    void AddRef() const { RefCount++; }
    void Release() const;
};

// src: Kernel/SF_RefCount.h:185 (RefCountBaseWeakSupport backing store)
class RefCountWeakSupportImpl : public RefCountNTSImpl
{
};

// src: Kernel/SF_RefCount.h:364 (Ptr)
template<class C>
class Ptr
{
protected:
    C* pObject;
public:
    Ptr() : pObject(0) { }
    Ptr(C& robj) : pObject(&robj) { }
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
    const Ptr<C>& operator = (const Ptr<C>& src)
    {
        if (src.pObject) src.pObject->AddRef();
        if (pObject) pObject->Release();
        pObject = src.pObject;
        return *this;
    }
    const Ptr<C>& operator = (C* psrc)
    {
        if (psrc) psrc->AddRef();
        if (pObject) pObject->Release();
        pObject = psrc;
        return *this;
    }
    const Ptr<C>& operator = (C& src)
    {
        if (pObject) pObject->Release();
        pObject = &src;
        return *this;
    }
    bool operator == (C* pother) const { return pObject == pother; }
    void Clear()
    {
        if (pObject) pObject->Release();
        pObject = 0;
    }
    C* GetPtr() const { return pObject; }
    C& operator * () const { return *pObject; }
    C* operator -> () const { return pObject; }
    operator C* () const { return pObject; }
};

// src: Kernel/SF_RefCount.h:623
class WeakPtrProxy : public NewOverrideBase<Stat_Default_Mem>
{
public:
    WeakPtrProxy() : RefCount(1), pObject(0) { }
    bool IsAlive() const { return (pObject != 0); }
    RefCountWeakSupportImpl* GetObject() const { return pObject; }
    void AddRef() { RefCount++; }
    void Release()
    {
        RefCount--;
        if (RefCount == 0)
            delete this;
    }
private:
    int                         RefCount;
    RefCountWeakSupportImpl*    pObject;
};

// src: Kernel/SF_RefCount.h:672
template<class C>
class WeakPtr
{
public:
    WeakPtr() { }
    operator Ptr<C>() const
    {
        return Ptr<C>(GetObjectThroughProxy());
    }
private:
    C* GetObjectThroughProxy() const
    {
        C* pobject = 0;
        if (pProxy)
        {
            if (pProxy->IsAlive())
            {
                pobject = (C*)pProxy->GetObject();
                if (pobject->GetRefCount() == 0)
                    pobject = 0;
            }
            else
            {
                pProxy.Clear();
            }
        }
        return pobject;
    }
    mutable Ptr<WeakPtrProxy> pProxy;
};

// src: Kernel/SF_AutoPtr.h:32
template<class T>
class AutoPtr
{
public:
    AutoPtr(T* p = 0) : pObject(p), Owner(true) { }
    ~AutoPtr() { }
    T* GetPtr() const { return pObject; }
    operator bool() const { return pObject != 0; }
private:
    T*   pObject;
    bool Owner;
};

// src: Kernel/SF_Allocator.h:120 (AllocatorBaseLH)
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
public:
    enum { StatId = SID };
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

// src: Kernel/SF_Allocator.h:300 (ConstructorMov)
template<class T>
class ConstructorMov
{
public:
    static void Construct(void* p) { new(p) T; }
    static void Construct(void* p, const T& source) { new(p) T(source); }
    static void Destruct(T* p) { p->~T(); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
    static void CopyArrayForward(T* dst, const T* src, UPInt count)
    {
        memmove(dst, src, count * sizeof(T));
    }
    static bool IsMovable() { return true; }
};

template<class T, int SID = Stat_Default_Mem>
struct AllocatorLH : AllocatorBaseLH<SID>, ConstructorMov<T> { };

// src: Kernel/SF_Allocator.h:190 (AllocatorBaseGH)
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
public:
    enum { StatId = SID };
    static void Free(void* p) { if (p) Scaleform_Memory_pGlobalHeap->Free(p); }
};

template<class T, int SID = Stat_Default_Mem>
struct AllocatorGH : AllocatorBaseGH<SID>, ConstructorMov<T> { };

// src: Kernel/SF_Array.h:45 (ArrayDefaultPolicy)
struct ArrayDefaultPolicy
{
    UPInt Capacity;
    ArrayDefaultPolicy() : Capacity(0) { }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt c) { Capacity = c; }
    bool NeverShrinking() const { return false; }
    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const { return 1; }
};

// src: Kernel/SF_Array.h:78
template<class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;
    typedef Allocator AllocatorType;
    ArrayDataBase() : Data(0), Size(0), Policy() { }
    ~ArrayDataBase()
    {
        Allocator::DestructArray(Data, Size);
        Allocator::Free(Data);
    }
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);
    T*     Data;
    UPInt  Size;
    SizePolicy Policy;
};

// src: Kernel/SF_Array.h:208
template<class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;
    ArrayData() : BaseType() { }
    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
        {
            T* p = this->Data + oldSize;
            for (UPInt i = oldSize; i < newSize; ++i, ++p)
                Allocator::Construct(p);
        }
    }
};

// src: Kernel/SF_Array.h:418
template<class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;
    ArrayBase() : Data() { }
    UPInt GetSize() const { return Data.Size; }
    void Clear() { Data.Resize(0); }
    ValueType& operator [] (UPInt index) { return Data.Data[index]; }
    const ValueType& operator [] (UPInt index) const { return Data.Data[index]; }
    void RemoveAt(UPInt index)
    {
        if (Data.Size == 1)
        {
            Clear();
        }
        else
        {
            typedef typename ArrayData::AllocatorType AllocatorType;
            AllocatorType::Destruct(Data.Data + index);
            AllocatorType::CopyArrayForward(
                Data.Data + index,
                Data.Data + index + 1,
                Data.Size - 1 - index);
            --Data.Size;
        }
    }
protected:
    ArrayData Data;
};

// src: Kernel/SF_Array.h:790 (Array)
template<class T, int SID = Stat_Default_Mem, class SizePolicy = ArrayDefaultPolicy>
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> >
{
public:
    typedef ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> > BaseType;
    Array() : BaseType() { }
};

// src: Kernel/SF_Array.h:861 (ArrayLH)
template<class T, int SID = Stat_Default_Mem, class SizePolicy = ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
public:
    typedef ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> > BaseType;
    ArrayLH() : BaseType() { }
};

} // Scaleform

namespace Scaleform { namespace GFx {

enum StatMovieView
{
    StatMV_Default           = 5 << 6,
    StatMV_Mem,
    StatMV_MovieClip_Mem,
    StatMV_ActionScript_Mem,
    StatMV_ASString_Mem,
    StatMV_Text_Mem,
    StatMV_XML_Mem,
    StatMV_Other_Mem,
    StatMV_VM,
};

class MovieDefImpl;
class MovieImpl;
class ASStringManager;
class AvmDisplayObjContainerBase;

// src: GFx/GFx_DisplayObject.h:59
class AvmDisplayObjBase
{
public:
    virtual ~AvmDisplayObjBase() { }
    virtual void* ToAvmInteractiveObjBase() = 0;
    virtual void* ToAvmSpriteBase() = 0;
    virtual void* ToAvmButttonBase() = 0;
    virtual void* ToAvmTextFieldBase() = 0;
    virtual AvmDisplayObjContainerBase* ToAvmDispContainerBase() = 0;
};

// src: GFx/GFx_DisplayObjContainer.h:24
class AvmDisplayObjContainerBase
{
public:
    virtual ~AvmDisplayObjContainerBase() { }
};

class ResourceLibBase;
struct ResourceKey { };
class ResourceReport;

// src: GFx/GFx_Resource.h:357
class Resource
{
    int              RefCount;
    ResourceLibBase* pLib;
public:
    Resource() : RefCount(1), pLib(0) { }
    virtual ~Resource();
    virtual ResourceKey GetKey();
    virtual unsigned    GetResourceTypeCode() const;
    virtual ResourceReport* GetResourceReport();
    void AddRef();
    void Release();
};

// src: GFx/GFx_Player.h:177
class MovieDef : public Resource
{
};

// src: GFx/GFx_MovieDef.h:1159
class MovieDefImpl : public MovieDef
{
};

// src: GFx/GFx_ASString.h:48
struct ASStringNode
{
    const char*         pData;
    ASStringManager*    pManager;
    union
    {
        ASStringNode*   pLower;
        ASStringNode*   pNextAlloc;
    };
    UInt32              RefCount;
    UInt32              HashFlags;
    unsigned            Size;
    ASStringManager* GetManager() const { return pManager; }
    void AddRef() { RefCount++; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();
};

struct ASStringNodeHolder
{
    ASStringNodeHolder(ASStringNode* pnode = NULL) : pNode(pnode) { }
    ASStringNodeHolder(const ASStringNodeHolder& other) : pNode(other.pNode) { }
    ASStringNode* pNode;
};

// src: GFx/GFx_ASString.h:117 (ASConstString)
class ASConstString : protected ASStringNodeHolder
{
public:
    explicit ASConstString(ASStringNode* pnode) : ASStringNodeHolder(pnode) { }
    ASConstString(const ASStringNodeHolder& holder) : ASStringNodeHolder(holder) { }
    ASConstString(const ASConstString& other) : ASStringNodeHolder(other) { }
    ASStringNode* GetNode() const { return pNode; }
};

// src: GFx/GFx_ASString.h:318 (ASString)
class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode* pnode) : ASConstString(pnode) { pNode->AddRef(); }
    ASString(const ASString& src) : ASConstString(src) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }
};

// src: GFx/GFx_ASString.h:793 (CreateConstString)
class ASStringManager
{
public:
    ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, UInt32 stringFlags);
    ASString CreateConstString(const char* pstr, UPInt length, UInt32 stringFlags = 0)
    {
        return ASString(CreateConstStringNode(pstr, length, stringFlags));
    }
    ASString CreateConstString(const char* pstr)
    {
        return ASString(CreateConstStringNode(pstr, strlen(pstr), 0));
    }
};

// src: GFx/GFx_PlayerTasks.h:34
class LoadQueueEntry
{
    LoadQueueEntry* pNext;
public:
    virtual ~LoadQueueEntry() { }
    int    Type;
    int    Method;
    String URL;
    UInt32 EntryTime;
    bool   QuietOpen;
    bool   Canceled;
    LoadQueueEntry* GetNext() const { return pNext; }
};

// src: GFx/GFx_PlayerTasks.h:114
class LoadQueueEntryMT
{
public:
    virtual ~LoadQueueEntryMT();
    LoadQueueEntryMT* pNext;
    LoadQueueEntryMT* pPrev;
    MovieImpl*        pMovieImpl;
    LoadQueueEntry*   pQueueEntry;
    LoadQueueEntry* GetQueueEntry() const { return pQueueEntry; }
    LoadQueueEntryMT* GetNext() const { return pNext; }
};

class DisplayObject;
class DisplayObjContainer;

// src: GFx/GFx_DisplayObject.h:118 (DisplayObjectBase)
class DisplayObjectBase : public RefCountWeakSupportImpl
{
public:
    virtual void* v01();
    virtual void* v02();
    virtual void* v03();
    virtual void* v04();
    virtual void* v05();
    virtual void* v06();
    virtual void* v07();
    virtual void* v08();
    virtual void* v09();
    virtual void* v10();
    virtual void* v11();
    virtual void* v12();
    virtual void* v13();
    virtual void* v14();
    virtual void* v15();
    virtual void* v16();
    virtual void* v17();
    virtual void* v18();
    virtual void* v19();
    virtual void* v20();
    virtual void* v21();
    virtual void* v22();
    virtual void* v23();
    virtual void* v24();
    virtual void* v25();
    virtual void* v26();
    virtual void* v27();
    virtual void* v28();
    virtual void* v29();
    virtual void* v30();
    virtual void* v31();
    virtual void* v32();
    virtual void* v33();
    virtual void* v34();
    virtual void* v35();
    virtual void* v36();
    virtual void* v37();
    virtual void* v38();
    virtual void* v39();
    virtual void* v40();
    virtual void* v41();
    virtual void* v42();
    virtual void* v43();
    virtual void* v44();
    virtual void* v45();
    virtual void* v46();
    virtual void* v47();
    virtual void* v48();
    virtual void* v49();
    virtual void* v50();
    virtual void* v51();
    virtual void* v52();
    virtual void* v53();
    virtual void* v54();
    virtual void* v55();
    virtual void* v56();
    virtual void* v57();
    virtual void* v58();
    virtual void* v59();
    virtual void ForceShutdown() { }
    virtual void* v61();
    virtual void* v62();
    virtual void* v63();
    virtual void* v64();
    virtual void* v65();
    virtual MovieDefImpl* GetResourceMovieDef() const;
    virtual void* v67();
    virtual void* v68();
    virtual void* v69();
    virtual void* v70();
    virtual void* v71();
    virtual void* v72();
    virtual void* v73();
    virtual void* v74();
    virtual void OnEventUnload();
    DisplayObject* CharToScriptableObject_Unsafe();
    DisplayObjContainer* CharToDisplayObjContainer_Unsafe();
    AvmDisplayObjBase* GetAvmObjImpl()
    {
        return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<UInt32*>(this) + AvmObjOffset);
    }
    void SetDirtyFlag();
    char padToAvm[0x6d - 0x10];
    UInt8 AvmObjOffset;
};

// src: GFx/GFx_DisplayObject.h:814 (DisplayObject)
class DisplayObject : public DisplayObjectBase
{
};

// src: GFx/GFx_InteractiveObject.h:180 (InteractiveObject)
class InteractiveObject : public DisplayObject
{
};

// src: GFx/GFx_DisplayList.h:36
class DisplayList
{
public:
    class DisplayEntry
    {
        DisplayObjectBase* pCharacter;
    public:
        unsigned TreeIndex;
        unsigned MaskTreeIndex;
        DisplayEntry() : pCharacter(NULL), TreeIndex(~0u), MaskTreeIndex(~0u) { }
        ~DisplayEntry() { }
    };
    Array<DisplayEntry> DisplayObjectArray;
    UPInt GetCount() const { return DisplayObjectArray.GetSize(); }
    void Clear(DisplayObjectBase* pob);
};

inline DisplayObject* DisplayObjectBase::CharToScriptableObject_Unsafe()
{
    return static_cast<DisplayObject*>(this);
}

// src: GFx/GFx_DisplayObjContainer.h:37
class DisplayObjContainer : public InteractiveObject
{
    char padToList[0xd8 - 0x70];
public:
    DisplayList mDisplayList;
    void ClearDisplayList()
    {
        mDisplayList.Clear(this);
        SetDirtyFlag();
    }
    DisplayObjectBase* GetChildAt(unsigned index) const;
    unsigned GetNumChildren() const { return (unsigned)mDisplayList.GetCount(); }
};

inline DisplayObjContainer* DisplayObjectBase::CharToDisplayObjContainer_Unsafe()
{
    return static_cast<DisplayObjContainer*>(this);
}

// src: GFx/GFx_PlayerImpl.h:670 (load queue heads)
class MovieImpl
{
public:
    char pad0[0x20];
    LoadQueueEntry*   pLoadQueueHead;
    char pad1[0x2f90 - 0x28];
    LoadQueueEntryMT* pLoadQueueMTHead;
    void ShutdownTimersForMovieDef(MovieDefImpl* defimpl);
    void UnregisterFonts(MovieDefImpl* defimpl);
};

// src: GFx/GFx_Player.h:2145 (GCFlags)
class Movie
{
public:
    enum GCFlags
    {
        GCF_Full = 2
    };
};

}} // Scaleform::GFx

namespace Scaleform { namespace Render {

struct PointF
{
    float x;
    float y;
};

namespace Text {

class TextFormat;

// src: Render/Text/Text_Core.h:85 (FontHandle base)
class FontHandle
{
public:
    virtual ~FontHandle() { }
};

// src: Render/Text/Text_Core.h:526 (Allocator)
class Allocator
{
public:
    struct TextFormatVisitor
    {
        virtual ~TextFormatVisitor() { }
        virtual bool Visit(const TextFormat& tf) = 0;
    };
    void VisitTextFormatCache(TextFormatVisitor& visitor);
};

// src: Render/Text/Text_Core.h:137 (TextFormat, font handle access)
class TextFormat
{
public:
    FontHandle* GetFontHandle() const;
};

}}} // Scaleform::Render::Text

namespace Scaleform { namespace GFx {

class FontHandle;

// src: GFx/GFx_FontManager.h:33 (FontHandle, source movie def)
class FontHandle : public Render::Text::FontHandle
{
public:
    Ptr<MovieDef> pSourceMovieDef;
};

}} // Scaleform::GFx

namespace Scaleform { namespace GFx { namespace AS3 {

// src: GFx/AS3/AS3_GC.h:66 (RefCountBaseGC)
template<int Stat>
class RefCountBaseGC
{
    template<typename T> friend class SPtr;
    enum OperationGC { Operation_Release };
    enum Generation { Gen_NewBorn = 0, Gen_Young = 1, Gen_Old = 2, Gen_Max = Gen_Old };
    enum
    {
        Flag_InRootList     = 0x80000000u,
        Mask_State          = 0x7,
        Shift_State         = 28,
        Flag_DeleteLast     = 0x8000000,
        Flag_HasWeakRef     = 0x4000000,
        Flag_HasFinalize    = 0x2000000,
        Flag_InList         = 0x1000000,
        Flag_DelayedRelease = 0x0800000,
        Flag_ToBeFinalized  = 0x0400000,
        Mask_RefCount       = 0x03FFFFF
    };
    enum States
    {
        State_InUse     = 0,
        State_InCycle   = 1,
        State_Garbage   = 2,
        State_Root      = 3,
        State_Removed   = 4,
        State_TempInUse = 5
    };
    union
    {
        void*   _pRCC;
        UPInt   pRCCRaw;
    };
    union
    {
        const RefCountBaseGC* pNext;
        const RefCountBaseGC* pNextRoot;
    };
    union
    {
        const RefCountBaseGC* pPrev;
        const RefCountBaseGC* pPrevRoot;
    };
    mutable UInt32 RefCount;
    void Increment() const { ++RefCount; }
    unsigned Decrement() const { return ((--RefCount) & Mask_RefCount); }
    bool IsRefCntZero() const { return (RefCount & Mask_RefCount) == 0; }
    void SetState(States c) const
    {
        RefCount = (RefCount & ~(Mask_State << Shift_State)) |
                   (((UInt32)c & Mask_State) << Shift_State);
    }
    void ReleaseInternal() const;
    void AddRef() const
    {
        Increment();
        SetState(State_InUse);
        RefCount &= ~Flag_ToBeFinalized;
    }
    void Release() const
    {
        if (IsRefCntZero())
            return;
        Decrement();
        ReleaseInternal();
    }
protected:
    virtual ~RefCountBaseGC() { }
    virtual void Finalize_GC() { }
    virtual void ForEachChild_GC() const = 0;
};

typedef RefCountBaseGC<StatMV_VM> GASRefCountBaseType;

// src: GFx/AS3/AS3_GC.h:1432 (GASRefCountBase)
class GASRefCountBase : public GASRefCountBaseType
{
public:
    GASRefCountBase() : GASRefCountBaseType() { }
};

// src: GFx/AS3/Abc/AS3_Abc_Type.h:134 (SPtr)
template<typename T>
class SPtr
{
public:
    typedef T ObjType;
    SPtr(ObjType* v = NULL) : pObject(v) { AddRef(); }
    SPtr(const SPtr<ObjType>& other) : pObject(other.pObject) { AddRef(); }
    ~SPtr() { Release(); }
    SPtr& operator = (const SPtr& other) { return Set(other); }
    SPtr& operator = (ObjType* p) { return SetPtr(p); }
    SPtr& SetPtr(ObjType* p)
    {
        if (p != pObject)
        {
            if (p) p->AddRef();
            Release();
            pObject = p;
        }
        return *this;
    }
    SPtr& Set(const SPtr& other)
    {
        if (&other != this)
        {
            other.AddRef();
            Release();
            pObject = other.pObject;
        }
        return *this;
    }
    ObjType* operator -> () const { return pObject; }
    ObjType& operator * () const { return *pObject; }
    ObjType* GetPtr() const { return pObject; }
    operator ObjType*() const { return pObject; }
private:
    void AddRef() const
    {
        if (pObject) pObject->AddRef();
    }
    void Release()
    {
        if (pObject)
        {
            if ((UPInt)pObject & 1)
                pObject = (ObjType*)((UPInt)pObject - 1);
            else
            {
                pObject->Release();
            }
        }
    }
    mutable ObjType* pObject;
};

class Traits;
class VMAbcFile;
class ASVM;
class MovieRoot;

namespace Abc {
// src: GFx/AS3/Abc/AS3_Abc_File.h (Abc::File, size from pDefImpl offset in AbcFileWithMovieDef)
class File
{
    char pad[0x170];
};
} // Abc

// src: GFx/AS3/AS3_Object.h:700 (Object, traits pointer)
class Object : public GASRefCountBase
{
    SPtr<Traits> pTraits;
    char padTo60[0x60 - 0x30];
public:
    const Traits& GetTraits() const;
    Traits& GetTraits();
};

namespace Instances {
namespace fl_events {

class Event;

// src: GFx/AS3/Obj/Events/AS3_Obj_Events_Event.h (Event)
class Event : public Object
{
};

// src: GFx/AS3/Obj/Events/AS3_Obj_Events_EventDispatcher.h:103
class EventDispatcher : public Object
{
public:
    SPtr<Event> CreateEventObject(const ASString& type, bool bubbles = false, bool cancellable = false);
    bool Dispatch(Event* evtObj, GFx::DisplayObject* dispObject);
    void RemoveListenersForMovieDef(MovieDefImpl* defimpl);
};

} // fl_events

namespace fl_display {

class Loader;
class LoaderInfo;

// src: GFx/AS3/Obj/Display/AS3_Obj_Display_DisplayObject.h (DisplayObject)
class DisplayObject : public fl_events::EventDispatcher
{
public:
    GFx::DisplayObject* pDispObj;
};

// src: GFx/AS3/Obj/Display/AS3_Obj_Display_InteractiveObject.h (InteractiveObject)
class InteractiveObject : public DisplayObject
{
};

// src: GFx/AS3/Obj/Display/AS3_Obj_Display_DisplayObjectContainer.h:83
class DisplayObjectContainer : public InteractiveObject
{
public:
    GFx::DisplayObjContainer* GetDisplayObjContainer() const
    {
        return pDispObj->CharToDisplayObjContainer_Unsafe();
    }
};

// src: GFx/AS3/Obj/Display/AS3_Obj_Display_Loader.h:101
class Loader : public DisplayObjectContainer
{
public:
    LoaderInfo* GetContentLoaderInfo() const;
    void ResetContent();
};

// src: GFx/AS3/Obj/Display/AS3_Obj_Display_LoaderInfo.h:104
class LoaderInfo : public fl_events::EventDispatcher
{
public:
    GFx::DisplayObject* GetContentDispObj() const;
    void VerifyAppDomain();
};

} // fl_display
} // Instances

// src: GFx/AS3/AS3_MovieRoot.h:112 (LoadQueueEntry, loader at +0x28)
class LoadQueueEntry : public GFx::LoadQueueEntry
{
public:
    SPtr<Instances::fl_display::Loader> mLoader;
};

// src: GFx/AS3/AS3_VM.h:440 (VMFile, VMAbcFile file pointer at +0x98)
class VMFile
{
    char pad[0x98];
};

class VMAbcFile : public VMFile
{
    Ptr<Abc::File> File;
public:
    const Abc::File& GetAbcFile() const { return *File; }
};

// src: GFx/AS3/AS3_Traits.h:333 (Traits)
class Traits : public GASRefCountBase
{
public:
    virtual bool IsGlobal() const;
    virtual void* GetName() const;
    virtual void* GetQualifiedName() const;
    virtual unsigned GetFixedMemSize() const;
    virtual VMAbcFile* GetFilePtr() const;
};

inline const Traits& Object::GetTraits() const { return *pTraits; }
inline Traits& Object::GetTraits() { return *pTraits; }

// src: GFx/AS3/AS3_GC.h:1278 (ASRefCountCollector, scheduled flags at +0xe0)
class ASRefCountCollector
{
public:
    enum
    {
        Collect_UpgradeGens = 0x4,
        Collect_Quick       = 0x8
    };
    char pad[0xe0];
    unsigned CollectionScheduledFlags;
    void ScheduleCollect(unsigned flags)
    {
        CollectionScheduledFlags = (flags | Collect_Quick);
        CollectionScheduledFlags &= ~Collect_UpgradeGens;
    }
};

// src: GFx/AS3/AS3_MovieRoot.h:270 (ASVM, GC pointer at +0x18)
class ASVM
{
    char pad[0x18];
public:
    ASRefCountCollector* pGC;
    class AbcFileWithMovieDef : public Abc::File
    {
    public:
        Ptr<MovieDefImpl> pDefImpl;
    };
    ASRefCountCollector& GetGC() const { return *pGC; }
};

// src: GFx/AS3/AS3_StringManager.h:49 (BuiltinType)
enum BuiltinType
{
    AS3Builtin_empty_,
    AS3Builtin_undefined,
    AS3Builtin_null,
    AS3Builtin_void,
    AS3Builtin_true,
    AS3Builtin_false,
    AS3Builtin_boolean,
    AS3Builtin_number,
    AS3Builtin_string,
    AS3Builtin_function,
    AS3Builtin_object,
    AS3Builtin_xml,
    AS3Builtin_unknown,
    AS3Builtin_hitArea,
    AS3Builtin_comma,
    AS3Builtin_zero,
    AS3Builtin_NaN,
    AS3Builtin_Infinity,
    AS3Builtin_minusInfinity_,
    AS3Builtin_objPrefix,
    AS3Builtin_squareBracketClose,
    AS3Builtin_namespace,
    AS3Builtin_global,
    AS3Builtin_length,
    AS3Builtin_toString,
    AS3Builtin_valueOf,
    AS3Builtin_Class,
    AS3Builtin_Date,
    AS3Builtin_activate,
    AS3Builtin_added,
    AS3Builtin_addedToStage,
    AS3Builtin_removed,
    AS3Builtin_removedFromStage,
    AS3Builtin_deactivate,
    AS3Builtin_enterFrame,
    AS3Builtin_frameConstructed,
    AS3Builtin_exitFrame,
    AS3Builtin_timer,
    AS3Builtin_timerComplete,
    AS3Builtin_complete,
    AS3Builtin_progress,
    AS3Builtin_socketData,
    AS3Builtin_outputProgress,
    AS3Builtin_open,
    AS3Builtin_init,
    AS3Builtin_render,
    AS3Builtin_resize,
    AS3Builtin_mouseCursorChange,
    AS3Builtin_click,
    AS3Builtin_doubleClick,
    AS3Builtin_mouseDown,
    AS3Builtin_mouseMove,
    AS3Builtin_mouseOut,
    AS3Builtin_mouseOver,
    AS3Builtin_mouseUp,
    AS3Builtin_mouseWheel,
    AS3Builtin_rollOut,
    AS3Builtin_rollOver,
    AS3Builtin_keyDown,
    AS3Builtin_keyUp,
    AS3Builtin_update,
    AS3Builtin_status,
    AS3Builtin_textInput,
    AS3Builtin_change,
    AS3Builtin_scroll,
    AS3BuiltinConst_Count_
};

// src: GFx/GFx_ASString.h:884 (ASStringBuiltinManagerT)
template<class Builtin_Type, unsigned Builtin_Count>
class ASStringBuiltinManagerT
{
    ASStringNodeHolder Builtins[Builtin_Count];
    ASStringManager*   pStringManager;
    const char**       pStaticStrings;
public:
    ASString CreateConstString(const char* pstr) const { return pStringManager->CreateConstString(pstr); }
    ASStringManager* GetStringManager() const { return pStringManager; }
};

// src: GFx/AS3/AS3_StringManager.h:156 (StringManager)
class StringManager : public ASStringBuiltinManagerT<BuiltinType, AS3BuiltinConst_Count_>
{
};

// src: GFx/AS3/AS3_AvmDisplayObj.h:48 (AvmDisplayObj)
class AvmDisplayObj : public GFx::AvmDisplayObjBase
{
    SPtr<Instances::fl_display::DisplayObject> pAS3CollectiblePtr;
    Instances::fl_display::DisplayObject*       pAS3RawPtr;
protected:
    GFx::DisplayObject* pDispObj;
    const char*         pClassName;
    void*               AppDomain;
    UInt8               Flags;
    char padTo48[0x48 - 0x31];
public:
    enum AS3ObjPtrType { Raw, Collectible };
    Instances::fl_display::DisplayObject* GetAS3Obj() const;
    void SetAS3ObjRaw(Instances::fl_display::DisplayObject* p);
    void SetAS3ObjCollectible(Instances::fl_display::DisplayObject* p);
    void SwitchAS3ObjPtrType(AS3ObjPtrType t);
    void OnDetachFromTimeline();
    bool DoesAbcBelongTo(MovieDefImpl* defImpl);
};

inline Instances::fl_display::DisplayObject* AvmDisplayObj::GetAS3Obj() const
{
    union
    {
        UPInt v;
        Instances::fl_display::DisplayObject* p;
    } u;
    u.p = (pAS3RawPtr) ? pAS3RawPtr : pAS3CollectiblePtr.GetPtr();
    if (u.v & 1)
        u.v -= 1;
    return u.p;
}

inline void AvmDisplayObj::SetAS3ObjRaw(Instances::fl_display::DisplayObject* p)
{
    pAS3RawPtr = p;
    pAS3CollectiblePtr = NULL;
}

inline void AvmDisplayObj::SetAS3ObjCollectible(Instances::fl_display::DisplayObject* p)
{
    pAS3CollectiblePtr = p;
    pAS3RawPtr = NULL;
}

inline void AvmDisplayObj::SwitchAS3ObjPtrType(AS3ObjPtrType t)
{
    if (t == Collectible)
        SetAS3ObjCollectible(GetAS3Obj());
    else
        SetAS3ObjRaw(GetAS3Obj());
}

inline void AvmDisplayObj::OnDetachFromTimeline()
{
    SwitchAS3ObjPtrType(Raw);
}

inline bool AvmDisplayObj::DoesAbcBelongTo(MovieDefImpl* defImpl)
{
    Instances::fl_display::DisplayObject* as3 = GetAS3Obj();
    if (as3)
    {
        const VMAbcFile* abc = as3->GetTraits().GetFilePtr();
        if (abc)
        {
            if (static_cast<const ASVM::AbcFileWithMovieDef&>(abc->GetAbcFile()).pDefImpl == defImpl)
            {
                return true;
            }
        }
    }
    return false;
}

// src: GFx/AS3/AS3_AvmDisplayObjContainer.h:29 (AvmDisplayObjContainer, container base at +0x48)
class AvmDisplayObjContainer : public AvmDisplayObj, public GFx::AvmDisplayObjContainerBase
{
public:
    virtual GFx::AvmDisplayObjContainerBase* ToAvmDispContainerBase() { return this; }
};

// src: GFx/AS3/AS3_AvmDisplayObj.h:267
inline AvmDisplayObj* ToAvmDisplayObj(GFx::DisplayObject* po)
{
    if (!po)
        return NULL;
    return static_cast<AvmDisplayObj*>(po->GetAvmObjImpl());
}

// src: GFx/AS3/AS3_AvmDisplayObjContainer.h:195
inline AvmDisplayObjContainer* ToAvmDisplayObjContainer(GFx::DisplayObjContainer* po)
{
    if (!po)
        return NULL;
    return static_cast<AvmDisplayObjContainer*>(po->GetAvmObjImpl()->ToAvmDispContainerBase());
}

// src: GFx/AS3/AS3_AvmStage.h:48 (Stage)
class Stage : public GFx::DisplayObjContainer
{
};

// src: GFx/AS3/AS3_MovieRoot.h:222 (MemoryContextImpl, TextAllocator at +0x28)
class MemoryContextImpl
{
    char pad[0x10];
public:
    MemoryHeap*                     Heap;
    Ptr<ASStringManager>            StringMgr;
    Ptr<ASRefCountCollector>        ASGC;
    Ptr<Render::Text::Allocator>    TextAllocator;
};

// src: GFx/AS3/AS3_MovieRoot.h:374 (EventChains)
class EventChains
{
public:
    typedef ArrayLH<WeakPtr<GFx::DisplayObject> > Chain;
    struct ChainHash
    {
        struct Node
        {
            int First;
            AutoPtr<Chain> Second;
        };
        struct Entry
        {
            SPInt NextInChain;
            Node Value;
            bool IsEmpty() const { return NextInChain == -2; }
        };
        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };
        TableType* pTable;
        Entry& E(UPInt index) const
        {
            return *(((Entry*)(pTable + 1)) + index);
        }
        struct Iterator
        {
            const ChainHash* pHash;
            SPInt Index;
            Iterator() : pHash(NULL), Index(0) { }
            Iterator(const ChainHash* h, SPInt index) : pHash(h), Index(index) { }
            Node* operator -> () const { return &pHash->E(Index).Value; }
            void operator ++ ()
            {
                if (Index <= (SPInt)pHash->pTable->SizeMask)
                {
                    Index++;
                    while ((UPInt)Index <= pHash->pTable->SizeMask &&
                        pHash->E(Index).IsEmpty())
                    {
                        Index++;
                    }
                }
            }
            bool IsEnd() const
            {
                return (pHash == NULL) ||
                    (pHash->pTable == NULL) ||
                    (Index > (SPInt)pHash->pTable->SizeMask);
            }
            bool operator == (const Iterator& it) const
            {
                if (IsEnd() && it.IsEnd())
                {
                    return true;
                }
                else
                {
                    return (pHash == it.pHash) && (Index == it.Index);
                }
            }
            bool operator != (const Iterator& it) const { return !(*this == it); }
        };
        Iterator Begin()
        {
            if (pTable == 0)
                return Iterator(NULL, 0);
            UPInt i0 = 0;
            while (i0 <= pTable->SizeMask && E(i0).IsEmpty())
            {
                i0++;
            }
            return Iterator(this, i0);
        }
        Iterator End() { return Iterator(NULL, 0); }
    };
    ChainHash Chains;
};

#define GFX_MAX_MICE_SUPPORTED 1

// src: GFx/AS3/AS3_MovieRoot.h:411 (MovieRoot)
class MovieRoot
{
    char pad0[0x10];
public:
    GFx::MovieImpl* pMovieImpl;
    char pad1[0x40 - 0x18];
    Ptr<MemoryContextImpl> MemContext;
    AutoPtr<ASVM> pAVM;
    char pad2[0x150 - 0x58];
    EventChains mEventChains;
    Ptr<Stage> pStage;
    StringManager BuiltinsMgr;
    unsigned ASFramesToExecute;
    // src: GFx/AS3/AS3_MovieRoot.h:450 (MouseState)
    struct MouseState
    {
        ArrayLH<Ptr<GFx::InteractiveObject>, StatMV_ActionScript_Mem> RolloverStack;
        Ptr<GFx::InteractiveObject> LastMouseOverObj;
        struct DoubleClickInfo
        {
            UInt32 PrevClickTime;
            Render::PointF PrevPosition;
            DoubleClickInfo() : PrevClickTime(0) { }
        } DblClick[3];
    };
    MouseState mMouseState[GFX_MAX_MICE_SUPPORTED];
    GFx::MovieImpl* GetMovieImpl() const { return pMovieImpl; }
    StringManager* GetStringManager() { return &BuiltinsMgr; }
    Stage* GetStage() const { return pStage; }
    ASVM* GetAVM() const { return pAVM.GetPtr(); }
    bool RemoveLoadedMovieDef(MovieDefImpl* defImpl);
    bool CancelMovieLoading(Instances::fl_display::Loader* ploader);
    void UnloadMovie(Instances::fl_display::Loader* ploader, bool stop, bool gc);
};

inline bool MovieRoot::CancelMovieLoading(Instances::fl_display::Loader* ploader)
{
    bool rv = false;

    GFx::LoadQueueEntryMT* plentry = pMovieImpl->pLoadQueueMTHead;
    while (plentry)
    {
        LoadQueueEntry* plqentry = static_cast<LoadQueueEntry*>(plentry->GetQueueEntry());
        if (plqentry->mLoader == ploader)
        {
            plqentry->Canceled = true;
            rv = true;
        }
        plentry = plentry->GetNext();
    }

    LoadQueueEntry* plqentry2 = static_cast<LoadQueueEntry*>(pMovieImpl->pLoadQueueHead);
    while (plqentry2)
    {
        if (plqentry2->mLoader == ploader)
        {
            plqentry2->Canceled = true;
            rv = true;
        }
        plqentry2 = static_cast<LoadQueueEntry*>(plqentry2->GetNext());
    }

    return rv;
}

// src: GFx/AS3/AS3_MovieRoot.cpp:4104
void MovieRoot::UnloadMovie(Instances::fl_display::Loader* ploader, bool stop, bool gc)
{
    SPtr<Instances::fl_display::LoaderInfo> loaderInfo = ploader->GetContentLoaderInfo();

    SPtr<GFx::DisplayObject> contentDisplayObj;

    if (loaderInfo)
    {
        contentDisplayObj = loaderInfo->GetContentDispObj();

        SPtr<Instances::fl_events::Event> evt = loaderInfo->CreateEventObject
            (GetStringManager()->CreateConstString("unload"), false, false);
        loaderInfo->Dispatch(evt.GetPtr(), loaderInfo->GetContentDispObj());

        loaderInfo->VerifyAppDomain();
    }

    ploader->ResetContent();

    CancelMovieLoading(ploader);

    GFx::DisplayObjContainer* doc = ploader->GetDisplayObjContainer();

    if (!contentDisplayObj && doc && doc->GetNumChildren() > 0)
    {
        contentDisplayObj = doc->GetChildAt(0)->CharToScriptableObject_Unsafe();
    }
    if (contentDisplayObj)
    {
        contentDisplayObj->OnEventUnload();
        contentDisplayObj->ForceShutdown();

        Ptr<MovieDefImpl> defimpl = contentDisplayObj->GetResourceMovieDef();

        if (defimpl)
        {
            bool removed = RemoveLoadedMovieDef(defimpl);
            if (stop)
            {
                if (removed)
                {
                    EventChains::ChainHash::Iterator iter = mEventChains.Chains.Begin();
                    for (; iter != mEventChains.Chains.End(); ++iter)
                    {
                        EventChains::Chain* chain = iter->Second.GetPtr();
                        if (chain)
                        {
                            for (UPInt i = 0; i < chain->GetSize(); )
                            {
                                Ptr<GFx::DisplayObject> dob = (*chain)[i];
                                if (dob)
                                {
                                    if (dob->GetResourceMovieDef() == defimpl)
                                    {
                                        chain->RemoveAt(i);
                                        continue;
                                    }
                                }
                                ++i;
                            }
                        }
                    }
                    Instances::fl_display::DisplayObject* as3obj = ToAvmDisplayObjContainer(GetStage())->GetAS3Obj();
                    if (as3obj != NULL)
                    {
                        as3obj->RemoveListenersForMovieDef(defimpl);
                    }

                    GetMovieImpl()->ShutdownTimersForMovieDef(defimpl);

                    GetMovieImpl()->UnregisterFonts(defimpl);

                    if (MemContext->TextAllocator)
                    {
                        struct TextFormatVisitor : public Render::Text::Allocator::TextFormatVisitor
                        {
                            MovieDefImpl* pDefImpl;
                            TextFormatVisitor(MovieDefImpl* md) : pDefImpl(md)
                            {
                                *reinterpret_cast<char**>(this) = &Scaleform_GFx_AS3_MovieRoot_UnloadMovie_TextFormatVisitor_vftable;
                            }
                            virtual bool Visit(const Render::Text::TextFormat& tf)
                            {
                                GFx::FontHandle* fh = static_cast<GFx::FontHandle*>(tf.GetFontHandle());
                                if (fh && fh->pSourceMovieDef == pDefImpl)
                                    return false;
                                return true;
                            }
                        } vis(defimpl);
                        MemContext->TextAllocator->VisitTextFormatCache(vis);
                    }

                    for (unsigned i = 0; i < GFX_MAX_MICE_SUPPORTED; ++i)
                    {
                        for (UPInt j = 0; j < mMouseState[i].RolloverStack.GetSize();)
                        {
                            Ptr<GFx::InteractiveObject> obj = mMouseState[i].RolloverStack[j];
                            if (obj && ToAvmDisplayObj(obj)->DoesAbcBelongTo(defimpl))
                            {
                                mMouseState[i].RolloverStack.RemoveAt(j);
                            }
                            else
                                ++j;
                        }

                        if (mMouseState[i].LastMouseOverObj)
                        {
                            if (ToAvmDisplayObj(mMouseState[i].LastMouseOverObj)->DoesAbcBelongTo(defimpl))
                                mMouseState[i].LastMouseOverObj = 0;
                        }
                    }
                }
            }
        }

        ToAvmDisplayObj(contentDisplayObj)->OnDetachFromTimeline();
        if (doc)
            doc->ClearDisplayList();
    }

    if (gc)
        GetAVM()->GetGC().ScheduleCollect(GFx::Movie::GCF_Full);
}

}}} // namespace Scaleform::GFx::AS3
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_UnloadMovie
#pragma pop_macro("GFX_MAX_MICE_SUPPORTED")

// @f4 0x1420e95a0  Scaleform/gfx/as3/as3_vm.cpp:3706
namespace ns_Scaleform_GFx_AS3_VM_exec_newclass {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_All.cpp:
//      AS3_Object.cpp:116 (Value::AddRefInternal), :154 (Value::AddRefWeakRef), :160 (Value::ReleaseWeakRef),
//      AS3_Object.cpp:471 (Multiname(Instances::fl::Namespace&, const Value&)),
//      AS3_Object.cpp:612 (Multiname::SetFromQName), :635 (Multiname::SetRTNameUnsafe), :653 (Multiname::PostProcessName),
//      AS3_Traits.cpp:1282 (Traits::GetConstructor),
//      AS3_Value.cpp:61 (Value(const ASString&)), :234 (Value::AssignUnsafe), :1572 (IsQNameObject),
//      AS3_VM.cpp:3811 (VM::exec_newclass), :4663 (VM::GetUserDefinedTraits),
//      AS3_VM.cpp:5844 (VM::ThrowReferenceError), :5859 (VM::ThrowTypeError),
//      AS3_Value.h, AS3_ValueStack.h, AS3_GC.h, AS3_Object.h, AS3_Traits.h, AS3_VM.h,
//      Abc/AS3_Abc.h, Abc/AS3_Abc_ConstPool.h, Abc/AS3_Abc_Type.h,
//      GFx_ASString.h, Kernel/SF_Memory.h, Kernel/SF_MemoryHeap.h, Kernel/SF_String.h,
//      Kernel/SF_Std.h, Kernel/SF_SIMD_SSE.h, Obj/AS3_Obj_QName.h, Obj/AS3_Obj_UserDefined.h
// src: PC_PDB_2019 0x1420e95a0

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef __int64          SPInt;
typedef unsigned long    UInt32;
typedef unsigned short   UInt16;
typedef long             SInt32;
typedef unsigned char    UInt8;
typedef unsigned char    UByte;

inline UPInt SFstrlen(const char* str)
{
    return strlen(str);
}

// src: Scaleform GFx 4.3.28, Src/Kernel/SF_Std.h:231 (SFstrncmp)
inline int SFstrncmp(const char* ws1, const char* ws2, UPInt size)
{
    return strncmp(ws1, ws2, size);
}

// src: Scaleform GFx 4.3.28, Src/Kernel/SF_MemoryHeap.h:301 (MemoryHeap; Free at slot 12)
class MemoryHeap
{
protected:
    virtual ~MemoryHeap();
public:
    virtual void CreateArena(UPInt arena, void* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const void* desc) = 0;
    virtual void SetLimitHandler(void* handler) = 0;
    virtual void SetLimit(UPInt newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(UPInt size, const void* info = 0) = 0;
    virtual void* Alloc(UPInt size, UPInt align, const void* info = 0) = 0;
    virtual void* Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void Free(void* ptr) = 0;
};

// src: Scaleform GFx 4.3.28, Src/Kernel/SF_Memory.h:104 (Memory)
class Memory
{
public:
    static MemoryHeap* pGlobalHeap;
    static void Free(void* p)
    {
        pGlobalHeap->Free(p);
    }
};

enum PickType { PickValue };

template <typename T>
class Pickable
{
public:
    Pickable() : pV(NULL) {}
    explicit Pickable(T* p) : pV(p) {}
    Pickable(T* p, PickType) : pV(p)
    {
        if (pV)
            pV->AddRef();
    }
    template <typename OT>
    Pickable(const Pickable<OT>& other) : pV(other.GetPtr()) {}
    T* GetPtr() const { return pV; }
private:
    T* pV;
};

template<class C>
class Ptr
{
    C* pObject;
public:
    C* operator->() const { return pObject; }
    operator C*() const { return pObject; }
};

// src: Scaleform GFx 4.3.28, Src/Kernel/SF_String.h:617 (StringDataPtr)
class StringDataPtr
{
public:
    StringDataPtr() : pStr(NULL), Size(0) {}
    StringDataPtr(const StringDataPtr& p)
        : pStr(p.pStr), Size(p.Size) {}
    StringDataPtr(const char* pstr, UPInt sz)
        : pStr(pstr), Size(sz) {}
    StringDataPtr(const char* pstr)
        : pStr(pstr), Size((pstr != NULL) ? SFstrlen(pstr) : 0) {}
    const char* ToCStr() const { return pStr; }
    UPInt GetSize() const { return Size; }
private:
    const char* pStr;
    UPInt       Size;
};

// src: Scaleform GFx 4.3.28, Src/Kernel/SF_SIMD_SSE.h:270 (SIMD::IS::Prefetch/PrefetchObj)
namespace SIMD {
struct IS
{
    static void Prefetch(const void* p, int offset)
    {
        _mm_prefetch((const char*)p + offset, _MM_HINT_T1);
    }
    template<class T>
    static void PrefetchObj(const T* obj)
    {
        static const int cacheLineSize = 32;
        switch ((sizeof(T) - 1) / cacheLineSize)
        {
        default:
        case 7: Prefetch(obj, 7 * cacheLineSize);
        case 6: Prefetch(obj, 6 * cacheLineSize);
        case 5: Prefetch(obj, 5 * cacheLineSize);
        case 4: Prefetch(obj, 4 * cacheLineSize);
        case 3: Prefetch(obj, 3 * cacheLineSize);
        case 2: Prefetch(obj, 2 * cacheLineSize);
        case 1: Prefetch(obj, 1 * cacheLineSize);
        case 0: Prefetch(obj, 0 * cacheLineSize);
        }
    }
};
} // namespace SIMD

// src: Scaleform GFx 4.3.28, Src/Kernel/SF_Memory.h (NewOverrideBase)
template <int Stat>
class NewOverrideBase
{
public:
    enum { StatType = Stat };
    void operator delete(void* p)
    {
        Memory::Free(p);
    }
};

class RefCountImplCore
{
protected:
    int RefCount; // src: Scaleform GFx 4.3.28, Src/Kernel/SF_RefCount.h:70
public:
    RefCountImplCore() : RefCount(1) {}
    virtual ~RefCountImplCore();
};

class RefCountImpl : public RefCountImplCore
{
};

// src: Scaleform GFx 4.3.28, Src/Kernel/SF_String.h (String handle layout)
class String
{
protected:
    struct DataDesc { };
    union { DataDesc* pData; UPInt HeapTypeBits; };
};

template<class T, int SID> struct AllocatorLH { };
template<class T, int SID> struct AllocatorLH_POD { };
struct ArrayDefaultPolicy
{
    UPInt Capacity;
};

template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T ValueType;
    ValueType* Data;
    UPInt Size;
    SizePolicy Policy;
};

template<class T, class Allocator, class SizePolicy> struct ArrayData
    : ArrayDataBase<T, Allocator, SizePolicy>
{
};

template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;
    UPInt GetSize() const { return Data.Size; }
    const ValueType& operator[](UPInt index) const { return Data.Data[index]; }
    ValueType& operator[](UPInt index) { return Data.Data[index]; }
    void Resize(UPInt newSize);
protected:
    ArrayData Data;
};

template<class T, int SID, class SizePolicy = ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};

template<class T, int SID, class SizePolicy = ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
{
};

enum
{
    StatMV_VM_AbcFile_Mem = 0,
    StatMV_VM_AbcConstPool_Mem = 0,
    Mem_Stat = 328,
    StatMV_VM_VMAbcFile_Mem = 0,
    StatMV_VM_Instance_Mem = 0,
    Stat_Default_Mem = 0,
    StatMV_VM_SlotInfo_Mem = 0,
    StatMV_VM_SlotInfoHash_Mem = 0,
    StatMV_VM_VM_Mem = 329
};

} // namespace Scaleform

namespace Scaleform { namespace GFx {

class ASStringManager;

// src: Scaleform GFx 4.3.28, Src/GFx/GFx_ASString.h:51 (ASStringNode)
struct ASStringNode
{
    const char*         pData;
    ASStringManager*    pManager;
    union {
        ASStringNode*   pLower;
        ASStringNode*   pNextAlloc;
    };
    UInt32              RefCount;
    UInt32              HashFlags;
    unsigned            Size;

    ASStringManager* GetManager() const { return pManager; }
    void AddRef() { RefCount++; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();
};

struct ASStringNodeHolder
{
    ASStringNodeHolder(ASStringNode* pnode = 0) : pNode(pnode) {}
    ASStringNodeHolder(const ASStringNodeHolder& other) : pNode(other.pNode) {}
    ASStringNode* pNode;
};

class ASString;

// src: Scaleform GFx 4.3.28, Src/GFx/GFx_ASString.h:122 (ASConstString)
class ASConstString : protected ASStringNodeHolder
{
public:
    enum FlagConstants
    {
        Flag_HashMask = 0x00FFFFFF
    };
    explicit ASConstString(ASStringNode* pnode)
        : ASStringNodeHolder(pnode)
    {
    }
    explicit ASConstString(const ASString& other);
    ASConstString(const ASConstString& other)
        : ASStringNodeHolder(other)
    {
    }
    char operator [](unsigned index) const
    {
        return pNode->pData[index];
    }
    const char* ToCStr() const { return pNode->pData; }
    unsigned GetSize() const { return pNode->Size; }
    bool IsEmpty() const { return pNode->Size == 0; }
    bool IsNull() const;
    unsigned GetHashFlags() const { return pNode->HashFlags; }
    unsigned GetHash() const { return GetHashFlags() & Flag_HashMask; }
    ASStringNode* GetNode() const { return pNode; }
    ASStringManager* GetManager() const { return pNode->GetManager(); }
    ASStringNode* SubstringNode(int start, int end) const;
};

// src: Scaleform GFx 4.3.28, Src/GFx/GFx_ASString.h:279 (ASString)
class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode* pnode)
        : ASConstString(pnode)
    {
        pNode->AddRef();
    }
    ASString(const ASString& src)
        : ASConstString(src)
    {
        pNode->AddRef();
    }
    ~ASString()
    {
        pNode->Release();
    }
    ASString Substring(int start, int end) const { return ASString(SubstringNode(start, end)); }
    bool operator == (const ASString& str) const
    {
        return pNode == str.pNode;
    }
};

inline ASConstString::ASConstString(const ASString& other)
    : ASStringNodeHolder(other.GetNode())
{
}

class ASStringManager
{
public:
    char pad[0x40];
    ASStringNode EmptyStringNode;
    ASStringNode NullStringNode;
    ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }
    ASStringNode* GetNullStringNode() { return &NullStringNode; }
};

// src: Scaleform GFx 4.3.28, Src/GFx/GFx_ASString.h:841 (ASConstString::IsNull)
inline bool ASConstString::IsNull() const
{
    return pNode == GetManager()->GetNullStringNode();
}

class ASStringBuiltinManager;

namespace AS3 {

typedef GFx::ASStringBuiltinManager StringManager;

class Object;
class Class;
class WeakProxy;
class Value;
class Multiname;
class VMAbcFile;
class VMFile;
class VM;
class VMAppDomain;
class NamespaceInstanceFactory;

namespace Instances
{
    class Function;
    class ThunkFunction;
    namespace fl
    {
        class Object;
        class Namespace;
        class QName;
        class GlobalObjectCPP;
        class GlobalObjectScript;
        class XMLList;
    }
}

namespace Classes
{
    class UserDefined;
}

namespace Abc
{
    enum NamespaceKind
    {
        NS_Undefined = -1,
        NS_Public,
        NS_Protected,
        NS_StaticProtected,
        NS_Private,
        NS_Explicit,
        NS_PackageInternal
    };
}

struct TypeInfo
{
    UInt32 Flags;
    UInt16 InstanceSize;
    UInt16 ClassMethodNum;
    UInt16 ClassMemberNum;
    UInt16 InstanceMethodNum;
    UInt16 InstanceMemberNum;
    const char* Name;
    const char* PkgName;
    const TypeInfo* Parent;
    const TypeInfo** Implements;
};

struct ThunkInfo
{
    void* Method;
    const TypeInfo** ArgType;
    const char* Name;
    const char* NamespaceName;
};

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Object.h:406 (BuiltinTraitsType;
//      Traits_QName is 12 in this build as proved by retail listing +0x0197)
enum BuiltinTraitsType
{
    Traits_Unknown,
    Traits_Boolean,
    Traits_SInt,
    Traits_UInt,
    Traits_Number,
    Traits_String,
    Traits_Namespace,
    Traits_Array,
    Traits_ByteArray,
    Traits_Date,
    Traits_Function,
    Traits_Dictionary,
    Traits_QName,
    Traits_XML,
    Traits_XMLList,
    Traits_Activation,
    Traits_Catch
};

namespace Abc {

typedef SInt32 SInd;

class AbsoluteIndex
{
public:
    SPInt Index;
};

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Abc/AS3_Abc_ConstPool.h:174 (MultinameKind)
enum MultinameKind
{
    MN_QName        = 0,
    MN_NS_Runtime   = 1,
    MN_NS_Multi     = 2,
    MN_NameLate     = 4,
    MN_Attr         = 8
};

class Multiname
{
public:
    SInd GetNameInd() const { return NameIndex; }
    SInd GetNamespaceInd() const { return Ind; }
public:
    SInd            Ind;
    SInd            NextIndex;
    SInd            NameIndex;
    MultinameKind   Kind;
};

class StringView
{
    const UInt8* Data;
};

class NamespaceInfo
{
public:
    NamespaceKind GetKind() const { return Kind; }
    const StringDataPtr& GetNameURI() const { return NameURI; }
private:
    NamespaceKind   Kind;
    StringDataPtr   NameURI;
};

class NamespaceSetInfo
{
    const UInt8* Data;
};

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Abc/AS3_Abc_ConstPool.h:376 (ConstPool)
class ConstPool : public NewOverrideBase<StatMV_VM_AbcConstPool_Mem>
{
public:
    typedef ArrayLH_POD<SInt32, StatMV_VM_AbcConstPool_Mem> IntType;
    typedef ArrayLH_POD<UInt32, StatMV_VM_AbcConstPool_Mem> UIntType;
    typedef ArrayLH<Multiname, StatMV_VM_AbcConstPool_Mem> MultinamesType;
    typedef ArrayLH<StringView, StatMV_VM_AbcConstPool_Mem> StringsType;
    typedef ArrayLH<NamespaceInfo, StatMV_VM_AbcConstPool_Mem> NamespaceType;
    typedef ArrayLH_POD<NamespaceSetInfo, StatMV_VM_AbcConstPool_Mem> NamespaceSetType;
    const Multiname& GetMultiname(UPInt ind) const { return const_multiname[ind]; }
private:
    UInt32              DoubleCount;
    const UInt8*        Doubles;
    IntType             ConstInt;
    UIntType            ConstUInt;
    StringsType         ConstStr;
    NamespaceType       ConstNamespace;
    NamespaceSetType    const_ns_set;
    MultinamesType      const_multiname;
    const NamespaceInfo any_namespace;
};

class TraitInfo;
class MethodInfo;
class MetadataInfo;
class ScriptInfo;
class MethodBodyInfo;

class HasTraits : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
public:
    typedef ArrayLH_POD<SInd, StatMV_VM_AbcFile_Mem> ObjectTraits;
private:
    ObjectTraits obj_traits;
};

class HasCode : public HasTraits
{
private:
    SInd method_info_ind;
};

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Abc/AS3_Abc.h:914 (Instance)
class Instance : public HasCode
{
public:
    bool HasSuperClass() const { return super_name_ind != 0; }
    SInd GetNameInd() const { return name_ind; }
    const Multiname& GetName(const ConstPool& cp) const { return cp.GetMultiname(name_ind); }
private:
    class Interfaces : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
    {
    private:
        ArrayLH_POD<int, StatMV_VM_AbcFile_Mem> info;
    };
    UInt8       flags;
    SInd        name_ind;
    SInd        super_name_ind;
    SInd        protected_namespace_ind;
    Interfaces  implemented_interfaces;
};

class StaticInfo : public HasCode
{
};

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Abc/AS3_Abc.h:1013 (ClassInfo)
class ClassInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
public:
    bool HasSuperClass() const { return GetInstanceInfo().HasSuperClass(); }
    SInd GetNameInd() const { return GetInstanceInfo().GetNameInd(); }
    const Multiname& GetName(const ConstPool& cp) const { return GetInstanceInfo().GetName(cp); }
    const Instance& GetInstanceInfo() const { return inst_info; }
private:
    Instance    inst_info;
    StaticInfo  stat_info;
};

class ClassTable : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
public:
    const ClassInfo& Get(UPInt num) const { return *Info[num]; }
private:
    ArrayLH_POD<ClassInfo*, StatMV_VM_AbcFile_Mem> Info;
};

class MethodTable : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
private:
    ArrayLH_POD<MethodInfo*, StatMV_VM_AbcFile_Mem> Info;
};
class MetadataTable : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
private:
    ArrayLH_POD<MetadataInfo*, StatMV_VM_AbcFile_Mem> Info;
};
class TraitTable : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
private:
    ArrayLH_POD<TraitInfo*, StatMV_VM_AbcFile_Mem> Info;
};
class ScriptTable : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
private:
    ArrayLH_POD<ScriptInfo*, StatMV_VM_AbcFile_Mem> Info;
};
class MethodBodyTable : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
private:
    ArrayLH_POD<MethodBodyInfo*, StatMV_VM_AbcFile_Mem> Info;
};

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Abc/AS3_Abc.h:1624 (File)
class File : public NewOverrideBase<StatMV_VM_AbcFile_Mem>, public RefCountImpl
{
public:
    const ConstPool& GetConstPool() const { return Const_Pool; }
    const ClassTable& GetClasses() const { return AS3_Classes; }
private:
    UInt32          DataSize;
    String          Source;
    UInt16          MinorVersion;
    UInt16          MajorVersion;
    ConstPool       Const_Pool;
    MethodTable     Methods;
    MetadataTable   Metadata;
    TraitTable      Traits;
    ClassTable      AS3_Classes;
    ScriptTable     Scripts;
    MethodBodyTable MethodBodies;
};

} // namespace Abc

template <int Stat> class RefCountCollector;

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_GC.h:66 (RefCountBaseGC)
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
    friend class Value;
    template <typename T> friend class SPtr;

    enum
    {
        Mask_State = 0x7,
        Shift_State = 28,
        Flag_ToBeFinalized = 0x0400000,
        Mask_RefCount = 0x03FFFFF
    };
    enum States
    {
        State_InUse = 0
    };
    void Increment() const
    {
        ++RefCount;
    }
    void SetState(States c) const
    {
        RefCount = (RefCount & ~(Mask_State << Shift_State)) |
                   (((UInt32)c & Mask_State) << Shift_State);
    }
public:
    void AddRef() const
    {
        Increment();
        SetState(State_InUse);
        RefCount &= ~Flag_ToBeFinalized;
    }
    inline void Release() const;
private:
    bool IsRefCntZero() const { return (RefCount & Mask_RefCount) == 0; }
    unsigned Decrement() const
    {
        return ((--RefCount) & Mask_RefCount);
    }
    void ReleaseInternal() const;
    typedef RefCountCollector<Stat>* Collector;
    typedef void (*GcOp)(Collector* prcc, const RefCountBaseGC<Stat>** pchild);
    virtual void ForEachChild_GC(Collector* prcc, GcOp op) const = 0;
protected:
    virtual ~RefCountBaseGC();
    virtual void Finalize_GC();
    union
    {
        mutable RefCountCollector<Stat>* _pRCC;
        mutable UPInt pRCCRaw;
    };
    union
    {
        mutable const RefCountBaseGC* pNext;
        mutable const RefCountBaseGC* pNextRoot;
    };
    mutable const RefCountBaseGC* pPrev;
    mutable UInt32 RefCount;
};

template <int Stat>
inline void RefCountBaseGC<Stat>::Release() const
{
    if (IsRefCntZero())
        return;
    Decrement();
    ReleaseInternal();
}

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_GC.h:1432 (GASRefCountBase)
class GASRefCountBase : public RefCountBaseGC<Mem_Stat>
{
};

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Abc/AS3_Abc_Type.h:133 (SPtr)
template <typename T>
class SPtr
{
public:
    typedef T ObjType;
    typedef SPtr<T> SelfType;
    SPtr(ObjType* v = 0)
        : pObject(v)
    {
        AddRef();
    }
    SPtr(const SPtr<ObjType>& other)
        : pObject(other.pObject)
    {
        AddRef();
    }
    ~SPtr()
    {
        Release();
    }
    SPtr(Pickable<ObjType> v)
        : pObject(v.GetPtr())
    {
    }
    SelfType& operator =(const SelfType& other) { return Set(other); }
    SelfType& operator =(ObjType* p) { return SetPtr(p); }
    SelfType& operator =(Pickable<ObjType> v) { return Pick(v); }
    SelfType& SetPtr(ObjType* p);
    SelfType& Set(const SelfType& other)
    {
        if (&other != this)
        {
            other.AddRef();
            Release();
            pObject = other.pObject;
        }
        return *this;
    }
    ObjType* operator->() const { return pObject; }
    ObjType& operator*() const { return *pObject; }
    ObjType* GetPtr() const { return pObject; }
    operator ObjType*() const { return pObject; }
private:
    void AddRef() const
    {
        if (pObject)
            pObject->AddRef();
    }
    void Release()
    {
        if (pObject)
        {
            if ((UPInt)pObject & 1)
                pObject = (ObjType*)((UPInt)pObject - 1);
            else
                pObject->Release();
        }
    }
private:
    mutable ObjType* pObject;
};

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Value.h:102 (CheckResult)
class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    CheckResult(const CheckResult& other) : Result(other.Result) {}
    ~CheckResult() {}
    operator bool() const { return Result; }
    bool operator ==(bool v) const { return Result == v; }
    bool operator !() const { return !Result; }
    CheckResult& operator =(bool v) { Result = v; return *this; }
private:
    bool Result;
};

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_GC.h:1378 (WeakProxy)
class WeakProxy : public NewOverrideBase<Mem_Stat>
{
public:
    void AddRef() const
    {
        ++RefCount;
    }
    void Release() const
    {
        if (--RefCount == 0)
            delete this;
    }
private:
    mutable int RefCount;
    GASRefCountBase* pObject;
};

class Traits;

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Object.h:595 (Object virtual order)
class Object : public GASRefCountBase
{
public:
    virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);
    virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);
    virtual void GetDynamicProperty(Abc::AbsoluteIndex ind, Value& value);
    virtual bool HasProperty(const Multiname& prop_name, bool check_prototype);
    virtual void GetDescendants(Instances::fl::XMLList& list, const Multiname& prop_name);
    virtual CheckResult DeleteProperty(const Multiname& prop_name);
    virtual void Call(const Value& _this, Value& result, unsigned argc, const Value* const argv);
    virtual CheckResult ExecutePropertyUnsafe(const Multiname& prop_name, Value& result, unsigned argc, const Value* argv);
    virtual void AS3Constructor(unsigned argc, const Value* argv);
    virtual void Construct(Value& result, unsigned argc, const Value* argv, bool extCall = false) = 0;
    virtual void InitInstance(bool extCall = false) {}
    Traits& GetTraits() { return *pTraits; }
    const Traits& GetTraits() const { return *pTraits; }
private:
    SPtr<Traits>    pTraits;
    char            padDynAttrs[0x10];
};

namespace Instances { namespace fl {

class Object : public AS3::Object
{
};

class Namespace;

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_QName.h (QName)
class QName : public Object
{
public:
    const ASString& GetLocalName() const { return LocalName; }
    ASString            LocalName;
    SPtr<Namespace>     Ns;
};

} }

class Class
{
};

namespace Classes
{
    class UserDefined : public Class
    {
    };
}

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Traits.h:370 (Traits)
class Traits : public GASRefCountBase
{
public:
    enum QNameFormat { qnfWithColons, qnfWithDot };
    virtual bool IsGlobal() const;
    virtual ASString GetName() const = 0;
    virtual ASString GetQualifiedName(QNameFormat f = qnfWithColons) const = 0;
    virtual unsigned GetFixedMemSize() const;
    virtual VMAbcFile* GetFilePtr() const;
    virtual CheckResult SetupSlotValues(Object& for_obj) const;
    virtual Instances::fl::GlobalObjectScript* GetGlobalObjectScript() const;
    virtual void InitOnDemand() const;
    BuiltinTraitsType GetTraitsType() const { return TraitsType; }
    bool IsInstanceTraits() const { return (Flags & IsClassMask) == 0; }
    bool HasConstructorSetup() const { return pConstructor.GetPtr() != NULL; }
    inline Class& GetConstructor();
private:
    enum
    {
        IsClassOffset = 5,
        IsClassMask = 1 << IsClassOffset
    };
    char                padSlots[0x58 - 0x28];
    Abc::AbsoluteIndex  FirstOwnSlotInd;
    UPInt               FixedValueSlotNumber;
    unsigned            MemSize;
    mutable SPInt       Flags;
    BuiltinTraitsType   TraitsType;
    VM*                 pVM;
    SPtr<Class>         pConstructor;
    char                padTail[0xc8 - 0x90];
};

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Traits.cpp:1282 (Traits::GetConstructor)
inline Class& Traits::GetConstructor()
{
    if (!pConstructor.GetPtr())
    {
        InitOnDemand();
    }
    return *pConstructor;
}

namespace InstanceTraits
{
    // src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Instance.h:59 (InstanceTraits::Traits)
    class Traits : public AS3::Traits
    {
    };
}

namespace ClassTraits
{
    // src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Traits.h:787 (ClassTraits::Traits)
    class Traits : public AS3::Traits
    {
    public:
        SPtr<InstanceTraits::Traits> ITraits;
        InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits; }
    };
    // src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_UserDefined.h:98 (ClassTraits::UserDefined)
    class UserDefined : public Traits
    {
    public:
        Pickable<Classes::UserDefined> MakeClass();
    };
}

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Value.h:250 (Value)
class Value
{
public:
    enum KindType
    {
        kUndefined = 0,
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kThunk,
        kMethodInd,
        kVTableInd,
        kInstanceTraits,
        kClassTraits,
        kString,
        kNamespace,
        kObject,
        kClass,
        kFunction,
        kThunkFunction,
        kThunkClosure,
        kVTableIndClosure
    };
    enum { kindMask = 0x1F, weakRefMask = 0x200 };

    union Extra
    {
        Extra() : pWeakProxy(0) {}
        WeakProxy* pWeakProxy;
    };
    union V1U
    {
        bool VBool;
        SInt32 VInt;
        UInt32 VUInt;
        ASStringNode* VStr;
        Object* VObj;
        Class* VClass;
        Instances::Function* VFunct;
        const ThunkInfo* VThunk;
        Instances::ThunkFunction* VThunkFunct;
        Instances::fl::Namespace* VNs;
        InstanceTraits::Traits* ITr;
        ClassTraits::Traits* CTr;
    };
    union V2U
    {
        Object* VObj;
        const AS3::Traits* pTraits;
    };
    struct VStruct
    {
        V1U _1;
        V2U _2;
    };
    union VU
    {
        VU() {}
        VU(SInt32 v) { VS._1.VInt = v; }
        VU(ASStringNode* v) { VS._1.VStr = v; }
        operator ASStringNode*() const { return VS._1.VStr; }
        double VNumber;
        VStruct VS;
    };

    __forceinline Value(const Value& other)
        : Flags(other.Flags)
        , Bonus(other.Bonus)
        , value(other.value)
    {
        other.AddRef();
    }
    __forceinline Value() : Flags(kUndefined)
    {
    }
    Value(const ASString& v);
    ~Value()
    {
        Release();
    }
    Value& operator =(const Value& other) { Assign(other); return *this; }
    Value& operator =(const ASString& v) { Assign(v); return *this; }
    Value& operator =(Class* v) { Assign(v); return *this; }
    template <typename OT>
    Value& operator =(Pickable<OT> v) { Pick(v); return *this; }

    void AssignUnsafe(const Value& other);
    void Assign(const Value& other);
    void Assign(const ASString& v);
    void Assign(Class* v);
    void Pick(Class* v);
    template <typename OT>
    void Pick(Pickable<OT> v) { Pick(v.GetPtr()); }

    ASString AsString() const { return ASString(value); }
    Object* GetObject() const { return value.VS._1.VObj; }
    KindType GetKind() const { return static_cast<KindType>(Flags & kindMask); }
    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
    bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }
    bool IsNull() const
    {
        const KindType k = GetKind();
        return (IsObject(k) || IsString(k)) && value.VS._1.VObj == NULL;
    }
    static bool IsString(const KindType k) { return k == kString; }
    bool IsString() const { return IsString(GetKind()); }
    static bool IsUndefined(const KindType k) { return k == kUndefined; }
    bool IsUndefined() const { return IsUndefined(GetKind()); }
    bool IsNullOrUndefined() const { return IsUndefined(GetKind()) || IsNull(); }
    static bool IsClass(const KindType k) { return k == kClass; }
    bool IsClass() const { return IsClass(GetKind()); }
    static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }
    bool IsObject() const { return IsObject(GetKind()); }

    __forceinline void AddRef() const
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                AddRefWeakRef();
            else
                AddRefInternal();
        }
    }
    __forceinline void Release()
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }
    static const Value& GetUndefined();
private:
    __forceinline void AddRefString() const { value.VS._1.VStr->AddRef(); }
    void AddRefInternal() const;
    void AddRefWeakRef() const;
    inline void AddRefObject() const;
    inline void AddRefClosure() const;
    void ReleaseInternal();
    void ReleaseWeakRef();
    __forceinline void SetKind(KindType v)
    {
        Flags = (Flags & ~kindMask) | (static_cast<UInt32>(v));
    }
    void SetWeakRef(bool v = true)
    {
        Flags = (Flags & ~weakRefMask) | (-static_cast<SInt32>(v) & weakRefMask);
    }

    UInt32 Flags;
    Extra Bonus;
    VU value;
};

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Object.h:980 (AddRefObject, AddRefClosure)
inline void Value::AddRefObject() const
{
    if (value.VS._1.VObj)
        value.VS._1.VObj->AddRef();
}

inline void Value::AddRefClosure() const
{
    if (value.VS._2.VObj)
        value.VS._2.VObj->AddRef();
}

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_ValueStack.h:27 (VSBase)
class VSBase
{
public:
    __forceinline Value& Top0() const
    {
        return *pCurrent;
    }
protected:
    Value*  pCurrent;
    Value*  pStack;
};

class ValueStack : public VSBase
{
    struct Page;
    Page* pCurrentPage;
    Page* pReserved;
};

namespace Instances { namespace fl {

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_Namespace.h (Instances::fl::Namespace)
class Namespace : public GASRefCountBase
{
public:
    Abc::NamespaceKind GetKind() const { return static_cast<Abc::NamespaceKind>(Kind); }
    const ASString& GetUri() const { return Uri; }
private:
    SPInt Kind:4;
    UPInt IsInterface:1;
    VM& VMRef;
    ASString Uri;
    Ptr<NamespaceInstanceFactory> pFactory;
    Value Prefix;
};

class GlobalObjectCPP : public Object
{
};

} }

bool IsQNameObject(const Value& v);

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Object.h:97 (Multiname)
class Multiname
{
public:
    Multiname(Instances::fl::Namespace& ns, const Value& name);
    ~Multiname();
    Abc::MultinameKind GetKind() const { return Kind; }
    void SetAttr(bool flag = true)
    {
        Kind = static_cast<Abc::MultinameKind>((Kind & ~Abc::MN_Attr) | (-static_cast<int>(flag) & Abc::MN_Attr));
    }
protected:
    void SetRTNameUnsafe(const Value& nameVal);
private:
    void SetFromQName(const Value& nameVal);
    void PostProcessName(const bool fromQName);
    void setKind(Abc::MultinameKind kind) { Kind = kind; }

    Abc::MultinameKind Kind;
    SPtr<GASRefCountBase> Obj;
    Value Name;
};

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_VM.h:367 (VMFile)
class VMFile : public GASRefCountBase
{
public:
    Instances::fl::Namespace& GetInternedNamespace(UPInt nsIndex);
    ASString GetInternedString(UPInt strIndex);
protected:
    virtual ASString MakeInternedString(UPInt strIndex) const = 0;
private:
    VM& VMRef;
    char pad0[0x28];
    ArrayLH<SPtr<ASStringNode>, StatMV_VM_VMAbcFile_Mem> IntStrings;
    char pad1[0x28];
};

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_VM.h:466 (VMAbcFile)
class VMAbcFile : public VMFile
{
public:
    const Abc::File& GetAbcFile() const { return *File; }
    const Abc::ConstPool& GetConstPool() const { return File->GetConstPool(); }
    const Abc::ClassTable& GetClasses() const { return File->GetClasses(); }
private:
    Ptr<Abc::File> File;
};

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_VM.cpp:4663 (VM::GetUserDefinedTraits, unmapped in symbols)
ClassTraits::UserDefined& Scaleform_GFx_AS3_VM_GetUserDefinedTraits(VM* vm, VMFile& file, const Abc::ClassInfo& ci);

namespace fl
{
    // src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_TypeError.h:31 (fl::TypeErrorTI),
    //      Src/GFx/AS3/Obj/AS3_Obj_ReferenceError.h:31 (fl::ReferenceErrorTI)
    extern const TypeInfo Scaleform_GFx_AS3_fl_TypeErrorTI;
    extern const TypeInfo Scaleform_GFx_AS3_fl_ReferenceErrorTI;
}

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_VM.h (VM)
class VM
{
public:
    virtual ~VM();

    enum ErrorID
    {
        eConvertNullToObjectError = 1009,
        ePropertyNotFoundError = 1069
    };

    // src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_VM.h:1699 (VM::Error)
    class Error
    {
    public:
        Error(ErrorID id, VM& vm);
        const ASString& GetMessage() const { return Message; }
        ErrorID GetErrorID() const { return ID; }
    private:
        ErrorID ID;
        ASString Message;
    };

    void ThrowReferenceError(const Error& e);
    void ThrowTypeError(const Error& e);

    Instances::fl::GlobalObjectCPP& GetGlobalObjectCPP() const
    {
        return *GlobalObject;
    }

    void exec_newclass(VMAbcFile& file, unsigned long v);

private:
    void ThrowErrorInternal(const Error& e, const TypeInfo& ti);

    bool                Initialized;
    bool                InDestructor;
    bool                LoadingAbcFile;
    StringManager&      StringManagerRef;
    void*               pASRefCountCollector;
    void*               UI;
    int                 InInitializer;
    MemoryHeap* const   MHeap;
    void*               XMLSupport_;
    ValueStack          OpStack;
    char                pad[0x290 - 0x60];
    SPtr<Instances::fl::GlobalObjectCPP> GlobalObject;
};

// --- AS3_Object.cpp (included before AS3_Value.cpp and AS3_VM.cpp in AS3_All.cpp) ---

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Object.cpp:116
// @f4-second-body 0x14207dae0
void Value::AddRefInternal() const
{
    KindType k = GetKind();
    switch (k)
    {
    case kString:
        AddRefString();
        break;
    case kClass:
    case kFunction:
    case kThunkFunction:
    case kObject:
    case kNamespace:
        AddRefObject();
        break;
    case kThunkClosure:
    case kVTableIndClosure:
        AddRefClosure();
        break;
    default:
        break;
    }
}

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Object.cpp:154
// @f4-second-body 0x14207db50
void Value::AddRefWeakRef() const
{
    Bonus.pWeakProxy->AddRef();
}

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Object.cpp:160
// @f4-second-body 0x1420c6b30
void Value::ReleaseWeakRef()
{
    Bonus.pWeakProxy->Release();
    Bonus.pWeakProxy = NULL;
    value.VS._1.VObj = NULL;
    value.VS._2.VObj = NULL;
    SetWeakRef(false);
    SetKind(kUndefined);
}

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Object.cpp:174
// @f4-second-body 0x1420c6890
void Value::ReleaseInternal()
{
    const Value::KindType kind = GetKind();
    switch (kind)
    {
    case kString:
        value.VS._1.VStr->Release();
        break;
    case kNamespace:
        {
            Instances::fl::Namespace* ns = value.VS._1.VNs;

            if ((UPInt)ns & 1)
                value.VS._1.VNs = (Instances::fl::Namespace*)((UPInt)ns - 1);
            else if (ns)
                ns->Release();
        }
        break;
    case kClass:
    case kFunction:
    case kThunkFunction:
    case kObject:
        {
            Object* obj = value.VS._1.VObj;

            if ((UPInt)obj & 1)
                value.VS._1.VObj = (Object*)((UPInt)obj - 1);
            else if (obj)
                obj->Release();
        }
        break;
    case kThunkClosure:
    case kVTableIndClosure:
        {
            Object* obj = value.VS._2.VObj;

            if ((UPInt)obj & 1)
                value.VS._2.VObj = (Object*)((UPInt)obj - 1);
            else if (obj)
                obj->Release();
        }
        break;
    default:
        break;
    }
}

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Object.cpp:471
// @f4-second-body 0x142061100
Multiname::Multiname(Instances::fl::Namespace& ns, const Value& name)
    : Kind(Abc::MN_QName)
    , Obj(&ns)
{
    SetRTNameUnsafe(name);
}

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Object.cpp:612
// @f4-second-body 0x1420cfcc0
void Multiname::SetFromQName(const Value& nameVal)
{
    Instances::fl::QName* qn = static_cast<Instances::fl::QName*>(nameVal.GetObject());

    Name = qn->GetLocalName();
    PostProcessName(true);

    Obj = qn->Ns;

    setKind((Abc::MultinameKind)(GetKind() & ~Abc::MN_NameLate & ~Abc::MN_NS_Multi));
}

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Object.cpp:635
// @f4-second-body 0x1420d1dc0
void Multiname::SetRTNameUnsafe(const Value& nameVal)
{
    if (IsQNameObject(nameVal))
        SetFromQName(nameVal);
    else
    {
        Name.AssignUnsafe(nameVal);
        PostProcessName(false);
    }
}

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Object.cpp:653
// @f4-second-body 0x1420bee50
void Multiname::PostProcessName(const bool fromQName)
{
    if (Name.IsString() && !fromQName)
    {
        const ASString name = Name.AsString();

        if (!name.IsEmpty() && name[0] == '@')
        {
            SetAttr();
            Name = name.Substring(1, name.GetSize());
        }
    }
}

// --- AS3_Value.cpp (included before AS3_VM.cpp in AS3_All.cpp) ---

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Value.cpp:61
// @f4-second-body 0x142065bd0
Value::Value(const ASString& v)
    : Flags(kString)
    , value(v.GetNode())
{
    if (v.IsNull())
    {
        value = (ASStringNode*)NULL;
        SetKind(kObject);
    }
    else
        AddRefString();
}

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Value.cpp:234
// @f4-second-body 0x142081400
void Value::AssignUnsafe(const Value& other)
{
    if (&other != this)
    {
        SIMD::IS::PrefetchObj(&other);
        memcpy(this, &other, sizeof(Value));
        AddRef();
    }
}

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Value.cpp:246
// @f4-second-body 0x1420810c0
void Value::Assign(const ASString& v)
{
    Release();
    if (v.IsNull())
    {
        value = (ASStringNode*)NULL;
        SetKind(kObject);
    }
    else
    {
        SetKind(kString);
        value = v.GetNode();
        AddRefString();
    }
}

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Value.cpp:1572
// @f4-second-body 0x1420b5180
bool IsQNameObject(const Value& v)
{
    bool result = false;

    if (v.IsObject() && v.GetObject())
    {
        Traits& tr = v.GetObject()->GetTraits();

        if (tr.GetTraitsType() == Traits_QName && tr.IsInstanceTraits())
            result = true;
    }

    return result;
}

// --- AS3_VM.cpp ---

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_VM.cpp:520
// @f4-second-body 0x1420a7ab0
ASString VMFile::GetInternedString(UPInt strIndex)
{
    if (strIndex >= IntStrings.GetSize())
        IntStrings.Resize(strIndex + 1);

    if (IntStrings[strIndex].GetPtr() == NULL)
        IntStrings[strIndex].SetPtr(MakeInternedString(strIndex).GetNode());

    return ASString(IntStrings[strIndex]);
}

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_VM.cpp:3811
void VM::exec_newclass(VMAbcFile& file, unsigned long v)
{
    const Abc::ClassInfo& class_info = file.GetClasses().Get(v);

    Value& value = OpStack.Top0();

    if (value.IsNullOrUndefined())
    {
        if (class_info.HasSuperClass())
            return ThrowTypeError(VM::Error(VM::eConvertNullToObjectError, *this));
    }
    else
    {
        if (!value.IsClass())
            return ThrowTypeError(VM::Error(VM::eConvertNullToObjectError, *this));
    }

    const Abc::Multiname& name = class_info.GetName(file.GetConstPool());
    Instances::fl::Namespace& t_ns = file.GetInternedNamespace(name.GetNamespaceInd());
    const ASString& t_uri = t_ns.GetUri();
    const StringDataPtr t_str(t_uri.ToCStr(), t_uri.GetSize());
    const StringDataPtr scaleform_gfx("scaleform.gfx");

    if (t_str.GetSize() >= scaleform_gfx.GetSize() && SFstrncmp(t_str.ToCStr(), scaleform_gfx.ToCStr(), scaleform_gfx.GetSize()) == 0)
    {
        const ASString t_name = file.GetInternedString(name.GetNameInd());

        if (!GetGlobalObjectCPP().GetProperty(Multiname(t_ns, t_name), value))
        {
            return ThrowReferenceError(VM::Error(VM::ePropertyNotFoundError, *this));
        }
    }
    else
    {
        ClassTraits::UserDefined& cud = Scaleform_GFx_AS3_VM_GetUserDefinedTraits(this, file, class_info);

        if (cud.GetInstanceTraits().HasConstructorSetup())
            value = &cud.GetInstanceTraits().GetConstructor();
        else
            value = cud.MakeClass();
    }
}

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_VM.cpp:5844
// @f4-second-body 0x1420d87d0
void VM::ThrowReferenceError(const Error& e)
{
    ThrowErrorInternal(e, fl::Scaleform_GFx_AS3_fl_ReferenceErrorTI);
}

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_VM.cpp:5859
// @f4-second-body 0x1420d87e0
void VM::ThrowTypeError(const Error& e)
{
    ThrowErrorInternal(e, fl::Scaleform_GFx_AS3_fl_TypeErrorTI);
}

} } } // namespace Scaleform::GFx::AS3
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_newclass
