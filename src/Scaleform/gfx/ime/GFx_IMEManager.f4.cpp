// Functions of Scaleform/gfx/ime/GFx_IMEManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "shared/TableType.h"

// @f4 0x1422e1f50  Scaleform/kernel/sf_hash.h:291
namespace ns_Scaleform_HashSetBase_RemoveAlt_Movie {
extern void Scaleform_RefCountImpl_Release(void* p);

struct HashNode {
    void* First;
    void* Second;
};

struct Entry;
extern void Scaleform_HashsetCachedNodeEntry_ctor_GFx_Movie_Ptr_ASIMEManager(Entry* dst, const Entry& src);

struct Entry {
    intptr_t NextInChain;
    uintptr_t CachedHash;
    HashNode Value;

    __forceinline Entry(const Entry& e) { Scaleform_HashsetCachedNodeEntry_ctor_GFx_Movie_Ptr_ASIMEManager(this, e); }
    __forceinline bool IsEmpty() const { return NextInChain == -2; }
    __forceinline uintptr_t GetCachedHash(uintptr_t) const { return CachedHash; }
    __forceinline void Clear() {
        if (Value.Second) { Scaleform_RefCountImpl_Release(Value.Second); }
        NextInChain = -2;
    }
};

struct HashSetBase {
    TableType* pTable;
    __forceinline Entry& E(uintptr_t i) { return *(((Entry*)(pTable + 1)) + i); }
    void RemoveAlt(void* const& key);
};

__forceinline uintptr_t SdbmHash8(const uint8_t* p) {
    uintptr_t sz = 8;
    uintptr_t h = 5381;
    while (sz) {
        sz--;
        h = p[sz] + (h * 65599);
    }
    return h;
}

// src: PC_PDB_2019 0x1422e1f50
void HashSetBase::RemoveAlt(void* const& key) {
    if (pTable == 0) return;
    uintptr_t hashValue = SdbmHash8((const uint8_t*)&key);
    intptr_t index = (intptr_t)(hashValue & pTable->SizeMask);
    Entry* e = &E((uintptr_t)index);
    if (e->IsEmpty() || e->GetCachedHash(pTable->SizeMask) != (uintptr_t)index) {
        return;
    }
    intptr_t naturalIndex = index;
    intptr_t prevIndex = -1;
    while (e->GetCachedHash(pTable->SizeMask) != (uintptr_t)naturalIndex || e->Value.First != key) {
        prevIndex = index;
        index = e->NextInChain;
        if (index == -1) return;
        e = &E((uintptr_t)index);
    }
    if (naturalIndex == index) {
        intptr_t nextIndex = e->NextInChain;
        if (nextIndex != -1) {
            Entry* nextEntry = &E((uintptr_t)nextIndex);
            e->Clear();
            new (e) Entry(*nextEntry);
            e = nextEntry;
        }
    } else {
        E((uintptr_t)prevIndex).NextInChain = e->NextInChain;
    }
    e->Clear();
    pTable->EntryCount--;
}
}   // namespace ns_Scaleform_HashSetBase_RemoveAlt_Movie

// @f4 0x1422e2080  Scaleform/kernel/sf_hash.h:741
namespace ns_Scaleform_HashSetBase_add_HashNode_GFx_Movie_GFx_IMEManager {
namespace Scaleform {

template <class T, int SID> struct AllocatorLH {};
template <class T, int SID> struct AllocatorGH {};

class String {
protected:
    struct NoInit {};
    __forceinline String(NoInit) {}
public:
    uintptr_t HeapTypeBits;
    String(const String& src);
    void operator=(const String& src);
    struct NoCaseHashFunctor {};
};

class StringLH : public String {
private:
    void CopyConstructHelper(const String& src);
public:
    __forceinline StringLH(const String& src) : String(NoInit()) {
        CopyConstructHelper(src);
    }
    __forceinline StringLH(const StringLH& src) : String(NoInit()) {
        CopyConstructHelper(src);
    }
    __forceinline void operator=(const String& src) {
        String::operator=(src);
    }
    __forceinline void operator=(const StringLH& src) {
        String::operator=(src);
    }
};

template <class T>
class IdentityHash {
public:
    __forceinline uint64_t operator()(const T& data) const {
        return reinterpret_cast<uint64_t>(data);
    }
};

template <class T>
class FixedSizeHash {
public:
    __forceinline uint64_t operator()(const T& data) const {
        const uint8_t* p = &data;
        uint64_t h = 5381;
        uint64_t n = sizeof(T);
        while (n > 0) {
            h = h * 65599 + p[--n];
        }
        return h;
    }
};

template <class T>
class Ptr {
public:
    T* pObject;
    __forceinline Ptr(T* p) {
        if (p) {
            p->AddRef();
        }
        pObject = p;
    }
    __forceinline Ptr(const Ptr& o) {
        if (o.pObject) {
            o.pObject->AddRef();
        }
        pObject = o.pObject;
    }
    __forceinline ~Ptr() {
        if (pObject) {
            pObject->Release();
        }
    }
    __forceinline Ptr& operator=(const Ptr& o) {
        if (o.pObject) {
            o.pObject->AddRef();
        }
        if (pObject) {
            pObject->Release();
        }
        pObject = o.pObject;
        return *this;
    }
    __forceinline Ptr& operator=(T* p) {
        if (p) {
            p->AddRef();
        }
        if (pObject) {
            pObject->Release();
        }
        pObject = p;
        return *this;
    }
};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    template <class K> __forceinline HashsetCachedEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetCachedEntry(const HashsetCachedEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t) const { return HashValue; }
    void SetCachedHash(uint64_t hashValue) { HashValue = hashValue; }
};

template <class T, class HashF>
class HashsetNodeEntry {
public:
    int64_t NextInChain;
    T Value;

    template <class K>
    __forceinline HashsetNodeEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetNodeEntry(const HashsetNodeEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(uint64_t) {}
};

template <class T, class HashF>
class HashsetCachedNodeEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    template <class K>
    __forceinline HashsetCachedNodeEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e);

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t) const { return HashValue; }
    void SetCachedHash(uint64_t hashValue) { HashValue = hashValue; }
};

template <class C, class U, class HashF>
struct HashNode {
    struct NodeRef {
        const C* pFirst;
        const U* pSecond;
    };

    C First;
    U Second;

    __forceinline HashNode(const HashNode& src) : First(src.First), Second(src.Second) {}
    __forceinline HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}
    __forceinline void operator=(const NodeRef& src) { First = *src.pFirst; Second = *src.pSecond; }

    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    TableType* pTable;

    Entry& E(uint64_t index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    void CheckExpand(void* pmemAddr);

private:
    void setRawCapacity(void* pheapAddr, uint64_t newSize);

    __forceinline void checkExpandInline(void* pmemAddr) {
        if (pTable == 0) {
            setRawCapacity(pmemAddr, 8);
        } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
            setRawCapacity(pmemAddr, (pTable->SizeMask + 1) * 2);
        }
    }

    template <class K>
    void add(void* pmemAddr, const K& key, uint64_t hashValue);
};

}
extern void Scaleform_RefCountImpl_AddRef(void* p);
extern void Scaleform_RefCountImpl_Release(void* p);
namespace Scaleform {
namespace GFx {
class Movie {};
class ASIMEManager {
public:
    __forceinline void AddRef() { Scaleform_RefCountImpl_AddRef(this); }
    __forceinline void Release() { Scaleform_RefCountImpl_Release(this); }
};
}

typedef GFx::Movie* KeyT;
typedef HashNode<KeyT, Ptr<GFx::ASIMEManager>, FixedSizeHash<KeyT> > ValT;
typedef HashsetCachedNodeEntry<ValT, ValT::NodeHashF> EntryT;
typedef HashSetBase<ValT, ValT::NodeHashF, ValT::NodeAltHashF, AllocatorGH<KeyT, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1422e2080
template <>
template <>
void TargetHashSet::add<ValT >(void* pmemAddr, const ValT& key, uint64_t hashValue)
{
    CheckExpand(pmemAddr);

    hashValue &= pTable->SizeMask;
    uint64_t index = hashValue;
    pTable->EntryCount++;

    EntryT* naturalEntry = &E(index);

    if (naturalEntry->IsEmpty()) {
        new (naturalEntry) EntryT(key, -1);
    } else {
        int64_t blankIndex = index;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (!E(blankIndex).IsEmpty());

        EntryT* blankEntry = &E(blankIndex);
        uint64_t mainIndex = naturalEntry->GetCachedHash(pTable->SizeMask);

        if (mainIndex == index) {
            new (blankEntry) EntryT(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        } else {
            int64_t collidedIndex = mainIndex;
            for (;;) {
                EntryT* e = &E(collidedIndex);
                if (e->NextInChain == static_cast<int64_t>(index)) {
                    new (blankEntry) EntryT(*naturalEntry);
                    e->NextInChain = blankIndex;
                    break;
                }
                collidedIndex = e->NextInChain;
            }
            naturalEntry->Value = key;
            naturalEntry->NextInChain = -1;
        }
    }

    naturalEntry->SetCachedHash(hashValue);
}
}
}   // namespace ns_Scaleform_HashSetBase_add_HashNode_GFx_Movie_GFx_IMEManager

// @f4 0x1422e2200  Scaleform/kernel/sf_hash.h:741
namespace ns_Scaleform_HashSetBase_add_HashNode_GFx_Movie_GFx_IMEManager_2 {
namespace Scaleform {

template <class T, int SID> struct AllocatorLH {};
template <class T, int SID> struct AllocatorGH {};

class String {
protected:
    struct NoInit {};
    __forceinline String(NoInit) {}
public:
    uintptr_t HeapTypeBits;
    String(const String& src);
    void operator=(const String& src);
    struct NoCaseHashFunctor {};
};

class StringLH : public String {
private:
    void CopyConstructHelper(const String& src);
public:
    __forceinline StringLH(const String& src) : String(NoInit()) {
        CopyConstructHelper(src);
    }
    __forceinline StringLH(const StringLH& src) : String(NoInit()) {
        CopyConstructHelper(src);
    }
    __forceinline void operator=(const String& src) {
        String::operator=(src);
    }
    __forceinline void operator=(const StringLH& src) {
        String::operator=(src);
    }
};

template <class T>
class IdentityHash {
public:
    __forceinline uint64_t operator()(const T& data) const {
        return reinterpret_cast<uint64_t>(data);
    }
};

template <class T>
class FixedSizeHash {
public:
    __forceinline uint64_t operator()(const T& data) const {
        const uint8_t* p = &data;
        uint64_t h = 5381;
        uint64_t n = sizeof(T);
        while (n > 0) {
            h = h * 65599 + p[--n];
        }
        return h;
    }
};

template <class T>
class Ptr {
public:
    T* pObject;
    __forceinline Ptr(T* p) {
        if (p) {
            p->AddRef();
        }
        pObject = p;
    }
    __forceinline Ptr(const Ptr& o) {
        if (o.pObject) {
            o.pObject->AddRef();
        }
        pObject = o.pObject;
    }
    __forceinline ~Ptr() {
        if (pObject) {
            pObject->Release();
        }
    }
    __forceinline Ptr& operator=(const Ptr& o) {
        if (o.pObject) {
            o.pObject->AddRef();
        }
        if (pObject) {
            pObject->Release();
        }
        pObject = o.pObject;
        return *this;
    }
    __forceinline Ptr& operator=(T* p) {
        if (p) {
            p->AddRef();
        }
        if (pObject) {
            pObject->Release();
        }
        pObject = p;
        return *this;
    }
};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    template <class K> __forceinline HashsetCachedEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetCachedEntry(const HashsetCachedEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t) const { return HashValue; }
    void SetCachedHash(uint64_t hashValue) { HashValue = hashValue; }
};

template <class T, class HashF>
class HashsetNodeEntry {
public:
    int64_t NextInChain;
    T Value;

    template <class K>
    __forceinline HashsetNodeEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetNodeEntry(const HashsetNodeEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(uint64_t) {}
};

template <class T, class HashF>
class HashsetCachedNodeEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    template <class K>
    __forceinline HashsetCachedNodeEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e);

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t) const { return HashValue; }
    void SetCachedHash(uint64_t hashValue) { HashValue = hashValue; }
};

template <class C, class U, class HashF>
struct HashNode {
    struct NodeRef {
        const C* pFirst;
        const U* pSecond;
    };

    C First;
    U Second;

    __forceinline HashNode(const HashNode& src) : First(src.First), Second(src.Second) {}
    __forceinline HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}
    __forceinline void operator=(const NodeRef& src) { First = *src.pFirst; Second = *src.pSecond; }

    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    TableType* pTable;

    Entry& E(uint64_t index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    void CheckExpand(void* pmemAddr);

private:
    void setRawCapacity(void* pheapAddr, uint64_t newSize);

    __forceinline void checkExpandInline(void* pmemAddr) {
        if (pTable == 0) {
            setRawCapacity(pmemAddr, 8);
        } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
            setRawCapacity(pmemAddr, (pTable->SizeMask + 1) * 2);
        }
    }

    template <class K>
    void add(void* pmemAddr, const K& key, uint64_t hashValue);
};

}
extern void Scaleform_RefCountImpl_AddRef(void* p);
extern void Scaleform_RefCountImpl_Release(void* p);
namespace Scaleform {
namespace GFx {
class Movie {};
class ASIMEManager {
public:
    __forceinline void AddRef() { Scaleform_RefCountImpl_AddRef(this); }
    __forceinline void Release() { Scaleform_RefCountImpl_Release(this); }
};
}

typedef GFx::Movie* KeyT;
typedef HashNode<KeyT, Ptr<GFx::ASIMEManager>, FixedSizeHash<KeyT> > ValT;
typedef HashsetCachedNodeEntry<ValT, ValT::NodeHashF> EntryT;
typedef HashSetBase<ValT, ValT::NodeHashF, ValT::NodeAltHashF, AllocatorGH<KeyT, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1422e2200
template <>
template <>
void TargetHashSet::add<ValT::NodeRef >(void* pmemAddr, const ValT::NodeRef& key, uint64_t hashValue)
{
    checkExpandInline(pmemAddr);

    hashValue &= pTable->SizeMask;
    uint64_t index = hashValue;
    pTable->EntryCount++;

    EntryT* naturalEntry = &E(index);

    if (naturalEntry->IsEmpty()) {
        new (naturalEntry) EntryT(key, -1);
    } else {
        int64_t blankIndex = index;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (!E(blankIndex).IsEmpty());

        EntryT* blankEntry = &E(blankIndex);
        uint64_t mainIndex = naturalEntry->GetCachedHash(pTable->SizeMask);

        if (mainIndex == index) {
            new (blankEntry) EntryT(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        } else {
            int64_t collidedIndex = mainIndex;
            for (;;) {
                EntryT* e = &E(collidedIndex);
                if (e->NextInChain == static_cast<int64_t>(index)) {
                    new (blankEntry) EntryT(*naturalEntry);
                    e->NextInChain = blankIndex;
                    break;
                }
                collidedIndex = e->NextInChain;
            }
            naturalEntry->Value = key;
            naturalEntry->NextInChain = -1;
        }
    }

    naturalEntry->SetCachedHash(hashValue);
}
}
}   // namespace ns_Scaleform_HashSetBase_add_HashNode_GFx_Movie_GFx_IMEManager_2

// @f4 0x1422e26e0  Scaleform/gfx/ime/GFx_IMEManager.cpp:10
namespace ns_Scaleform_GFx_IMEManagerBase_ctor {
// Scaleform::GFx::IMEManagerBase vftable
extern const void* const Scaleform_GFx_IMEManagerBase_vftable[];

namespace Scaleform
{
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

    class RefCountNTSImpl
    {
    public:
        void AddRef() const;
        void Release() const;

        void* vfptr;
        mutable int RefCount;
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

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(C* p) : pObject(p) { if (p) p->AddRef(); }
        Ptr& operator=(C* p)
        {
            if (p)
                p->AddRef();
            if (pObject)
                pObject->Release();
            pObject = p;
            return *this;
        }

        C* pObject;
    };

    class String
    {
    public:
        String();

        void* pData;
    };

    template <class K, class V>
    class Hash
    {
    public:
        Hash() : pTable(0) {}

        void* pTable;
    };

    namespace GFx
    {
        class Movie;
        class Loader;

        class ASIMEManager : public RefCountVImpl
        {
        };

        class TextField : public RefCountNTSImpl
        {
        };

        class State : public RefCountBase<State, 2>
        {
        public:
            enum StateType
            {
                State_IMEManager = 27
            };

            State(StateType st) : SType(st) {}
            virtual ~State();

            StateType SType;
        };

        // The game's IMEManagerBase vftable (Scaleform_GFx_IMEManagerBase_vftable) has no symbol-map name,
        // so the ctor stores it by hand (before the members are built, like the real one).
        class __declspec(novtable) IMEManagerBase : public State
        {
        public:
            IMEManagerBase();

            Ptr<ASIMEManager> pASIMEManager;
            Movie* pMovie;
            Loader* pLoader;
            Ptr<TextField> pTextField;
            __int64 CursorPosition;
            String CandidateSwfPath;
            bool IMEDisabled;
            Hash<Movie*, Ptr<ASIMEManager> > ASIMEManagerMap;
        };

        // src: PC_PDB_2019 0x1422e26e0
        IMEManagerBase::IMEManagerBase() : State(State_IMEManager), pASIMEManager((*reinterpret_cast<const void* const**>(this) = Scaleform_GFx_IMEManagerBase_vftable, (ASIMEManager*)0))
        {
            pASIMEManager = 0;
            IMEDisabled = false;
            pMovie = 0;
            pTextField = 0;
            CursorPosition = 0;
        }
    }
}
}   // namespace ns_Scaleform_GFx_IMEManagerBase_ctor

// @f4 0x1422e3c60  Scaleform/gfx/ime/GFx_IMEManager.cpp:38
namespace ns_Scaleform_GFx_IMEManagerBase_StartComposition {
// src: Scaleform GFx 4.3.28, Src/GFx/IME/GFx_IMEManager.cpp, IMEManagerBase::StartComposition
// src: PC_PDB_2019 0x1422e3c60

class IMemoryHeap {
public:
    virtual void* v00(); virtual void* Size(); virtual void* GetMemoryStats(); virtual void* ContainsBlockImpl();
    virtual void* AllocateAlignImpl(); virtual void* DeallocateAlignImpl(); virtual void* TryAllocateImpl(); virtual void* GetName();
    virtual void* Allocate(); virtual void* Deallocate(); virtual void* PointerInHeap(); virtual void* TotalSize();
    virtual void Free(void* memory);
};
extern IMemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

typedef unsigned char  UByte;
typedef size_t         UPInt;
typedef __int64        SPInt;

class RefCountNTSImpl {
public:
    virtual ~RefCountNTSImpl();
    mutable int RefCount;
    int  GetRefCount() const { return RefCount;  }
    void AddRef() const { RefCount++; }
    void Release() const;
};

class RefCountVImpl {
public:
    virtual ~RefCountVImpl();
    void Release();
};

template<class C>
class Ptr {
public:
    C* pObject;
    Ptr() : pObject(0) {}
    Ptr(C* pobj) { if (pobj) pobj->AddRef(); pObject = pobj; }
    Ptr(C& r) : pObject(&r) {}
    Ptr(const Ptr<C>& p) : pObject(p.pObject) { if (pObject) pObject->AddRef(); }
    ~Ptr() { if (pObject) pObject->Release(); }
    const Ptr<C>& operator=(const Ptr<C>& p) { return SetPtr(p.pObject); }
    const Ptr<C>& SetPtr(C* p)
    {
        if (p) p->AddRef();
        if (pObject) pObject->Release();
        pObject = p;
        return *this;
    }
    C* GetPtr() const { return pObject; }
    C* operator->() const { return pObject; }
    operator C*() const { return pObject; }
    void Clear() { if (pObject) pObject->Release(); pObject = 0; }
};

class WeakPtrProxy
{
public:
    void AddRef() { RefCount++; }
    void Release()
    {
        RefCount--;
        if (RefCount == 0)
            delete this;
    }
    bool IsAlive() const { return (pObject != 0); }
    RefCountNTSImpl* GetObject() const { return pObject; }
    static void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    int              RefCount;
    RefCountNTSImpl* pObject;
};

template<class C>
class WeakPtr
{
public:
    inline operator Ptr<C>() const
    {
        return Ptr<C>(GetObjectThroughProxy());
    }
private:
    inline C* GetObjectThroughProxy() const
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

namespace GFx {

class InteractiveObject : public RefCountNTSImpl
{
public:
    virtual void i01(); virtual void i02(); virtual void i03(); virtual void i04(); virtual void i05(); virtual void i06(); virtual void i07(); virtual void i08(); virtual void i09(); virtual void i10(); virtual void i11(); virtual void i12(); virtual void i13(); virtual void i14(); virtual void i15(); virtual void i16(); virtual void i17(); virtual void i18(); virtual void i19(); virtual void i20(); virtual void i21(); virtual void i22(); virtual void i23(); virtual void i24(); virtual void i25(); virtual void i26(); virtual void i27(); virtual void i28(); virtual void i29(); virtual void i30(); virtual void i31(); virtual void i32(); virtual void i33(); virtual void i34(); virtual void i35(); virtual void i36(); virtual void i37(); virtual void i38(); virtual void i39(); virtual void i40(); virtual void i41(); virtual void i42(); virtual void i43(); virtual void i44(); virtual void i45(); virtual void i46(); virtual void i47(); virtual void i48(); virtual void i49(); virtual void i50(); virtual void i51(); virtual void i52(); virtual void i53(); virtual void i54(); virtual void i55(); virtual void i56(); virtual void i57(); virtual void i58(); virtual void i59(); virtual void i60(); virtual void i61(); virtual void i62(); virtual void i63(); virtual void i64(); virtual void i65(); virtual void i66(); virtual void i67(); virtual void i68(); virtual void i69(); virtual void i70(); virtual void i71(); virtual void i72(); virtual void i73(); virtual void i74(); virtual void i75(); virtual void i76(); virtual void i77(); virtual void i78(); virtual void i79(); virtual void i80();
    virtual int GetType() const;
};

class TextField : public InteractiveObject
{
public:
    enum { TextFieldType = 4 };
    bool  IsIMEEnabled() const;
    UPInt GetBeginIndex() const;
    UPInt GetEndIndex() const;
    void  ReplaceTextA(const wchar_t* pnewText, UPInt startPos, UPInt endPos, UPInt len);
    void  SetSelection(SPInt beginIndex, SPInt endIndex);
    void  CreateCompositionString();
};

struct FocusGroupDescr
{
    mutable WeakPtr<InteractiveObject> LastFocused;
    char                               pad[0x60 - 8];
};

class MovieImpl
{
public:
    char             pad0[0x2978];
    FocusGroupDescr  FocusGroups[1];
    char             pad4[0x2f54 - 0x29d8];
    UByte            FocusGroupIndexes[1];

    FocusGroupDescr& GetFocusGroup(unsigned controllerIdx) { return FocusGroups[FocusGroupIndexes[controllerIdx]]; }
    Ptr<InteractiveObject> GetFocusedCharacter(unsigned controllerIdx)
    {
        return Ptr<InteractiveObject>(GetFocusGroup(controllerIdx).LastFocused);
    }
};

class Movie;

class ASIMEManager
{
public:
    char       pad[0x80];
    TextField* pTextField;
    void SetTextFieldPtr(TextField* ptextfield) { pTextField = ptextfield; }
};

class IMEManagerBase : public RefCountVImpl
{
public:
    void StartComposition();
    ASIMEManager* GetASIMEManager() const { return pASIMEManager; }
private:
    char            pad[0x18 - 8];
    ASIMEManager*   pASIMEManager;
    Movie*          pMovie;
    char            pad2[8];
    Ptr<TextField>  pTextField;
    SPInt           CursorPosition;
};

void IMEManagerBase::StartComposition()
{
    if (pMovie)
    {
        Ptr<InteractiveObject> pfocusedCh = ((MovieImpl*)(pMovie))->GetFocusedCharacter(0);
        if (pfocusedCh && pfocusedCh->GetType() == TextField::TextFieldType)
        {
            Ptr<TextField> ptextFld = static_cast<TextField*>(pfocusedCh.GetPtr());
            if (ptextFld->IsIMEEnabled())
            {
                pTextField = ptextFld;
                GetASIMEManager()->SetTextFieldPtr(pTextField);
                UPInt begin = pTextField->GetBeginIndex();
                UPInt end   = pTextField->GetEndIndex();
                pTextField->ReplaceTextA(L"", begin, end, end - begin);

                CursorPosition = begin;
                pTextField->SetSelection(begin, begin);
                pTextField->CreateCompositionString();
            }
        }
    }
}

}}
}   // namespace ns_Scaleform_GFx_IMEManagerBase_StartComposition
