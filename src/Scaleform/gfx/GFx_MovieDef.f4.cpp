// Functions of Scaleform/gfx/GFx_MovieDef in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <windows.h>
#include <intrin.h>
#include <string.h>

// @f4 0x1421ee6a0  Scaleform/kernel/sf_hash.h:741
namespace ns_Scaleform_HashSetBase_add_ResourceId_StringLH_FixedSizeHash_HashsetCachedNodeEntry {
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
    __forceinline Ptr(T* p) : pObject(p) {
        if (p) {
            p->AddRef();
        }
    }
    __forceinline Ptr(const Ptr& o) : pObject(o.pObject) {
        if (pObject) {
            pObject->AddRef();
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
class HashsetEntry {
public:
    int64_t NextInChain;
    T Value;

    template <class K>
    __forceinline HashsetEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetEntry(const HashsetEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(uint64_t) {}
};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    template <class K>
    __forceinline HashsetCachedEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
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
    __forceinline HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}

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

template <class U, class HashF>
struct StringLH_HashNode {
    struct NodeRef {
        const String* pFirst;
        const U* pSecond;
    };

    StringLH First;
    U Second;

    __forceinline StringLH_HashNode(const StringLH_HashNode& src) : First(src.First), Second(src.Second) {}
    __forceinline StringLH_HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    __forceinline void operator=(const NodeRef& src) { First = *src.pFirst; Second = *src.pSecond; }

    struct NodeHashF {
        __forceinline uint64_t operator()(const StringLH_HashNode& data) const {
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

namespace GFx { class ResourceId { public: uint32_t Id; }; }

typedef HashNode<GFx::ResourceId, StringLH, FixedSizeHash<GFx::ResourceId> > ValT;
typedef HashsetCachedNodeEntry<ValT, ValT::NodeHashF> EntryT;
typedef HashSetBase<ValT, ValT::NodeHashF, ValT::NodeAltHashF, AllocatorLH<GFx::ResourceId, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1421ee6a0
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

        if (naturalEntry->GetCachedHash(pTable->SizeMask) == index) {
            new (blankEntry) EntryT(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        } else {
            int64_t collidedIndex = naturalEntry->GetCachedHash(pTable->SizeMask);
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
}   // namespace ns_Scaleform_HashSetBase_add_ResourceId_StringLH_FixedSizeHash_HashsetCachedNodeEntry

// @f4 0x1421ee810  Scaleform/kernel/sf_hash.h:741
namespace ns_Scaleform_HashSetBase_add_HashNode_String_bool_GFx_MovieDef {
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
    __forceinline Ptr(T* p) : pObject(p) {
        if (p) {
            p->AddRef();
        }
    }
    __forceinline Ptr(const Ptr& o) : pObject(o.pObject) {
        if (pObject) {
            pObject->AddRef();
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
class HashsetEntry {
public:
    int64_t NextInChain;
    T Value;

    template <class K>
    __forceinline HashsetEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetEntry(const HashsetEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(uint64_t) {}
};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    template <class K>
    __forceinline HashsetCachedEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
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

template <class U, class HashF>
struct StringLH_HashNode {
    struct NodeRef {
        const String* pFirst;
        const U* pSecond;
    };

    StringLH First;
    U Second;

    __forceinline StringLH_HashNode(const StringLH_HashNode& src) : First(src.First), Second(src.Second) {}
    __forceinline StringLH_HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    __forceinline void operator=(const NodeRef& src) { First = *src.pFirst; Second = *src.pSecond; }

    struct NodeHashF {
        __forceinline uint64_t operator()(const StringLH_HashNode& data) const {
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

typedef HashNode<String, bool, String::NoCaseHashFunctor> ValT;
typedef HashsetCachedNodeEntry<ValT, ValT::NodeHashF> EntryT;
typedef HashSetBase<ValT, ValT::NodeHashF, ValT::NodeAltHashF, AllocatorGH<bool, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1421ee810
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

        if (naturalEntry->GetCachedHash(pTable->SizeMask) == index) {
            new (blankEntry) EntryT(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        } else {
            int64_t collidedIndex = naturalEntry->GetCachedHash(pTable->SizeMask);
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
}   // namespace ns_Scaleform_HashSetBase_add_HashNode_String_bool_GFx_MovieDef

// @f4 0x1421ee960  Scaleform/kernel/sf_hash.h:741
namespace ns_Scaleform_HashSetBase_add_StringLH_HashNode_uint_String_GFx_MovieDef {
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
    __forceinline Ptr(T* p) : pObject(p) {
        if (p) {
            p->AddRef();
        }
    }
    __forceinline Ptr(const Ptr& o) : pObject(o.pObject) {
        if (pObject) {
            pObject->AddRef();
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
class HashsetEntry {
public:
    int64_t NextInChain;
    T Value;

    template <class K>
    __forceinline HashsetEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetEntry(const HashsetEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(uint64_t) {}
};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    template <class K>
    __forceinline HashsetCachedEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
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

template <class U, class HashF>
struct StringLH_HashNode {
    struct NodeRef {
        const String* pFirst;
        const U* pSecond;
    };

    StringLH First;
    U Second;

    __forceinline StringLH_HashNode(const StringLH_HashNode& src) : First(src.First), Second(src.Second) {}
    __forceinline StringLH_HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    __forceinline void operator=(const NodeRef& src) { First = *src.pFirst; Second = *src.pSecond; }

    struct NodeHashF {
        __forceinline uint64_t operator()(const StringLH_HashNode& data) const {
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

typedef StringLH_HashNode<uint32_t, String::NoCaseHashFunctor> ValT;
typedef HashsetCachedNodeEntry<ValT, ValT::NodeHashF> EntryT;
typedef HashSetBase<ValT, ValT::NodeHashF, ValT::NodeAltHashF, AllocatorLH<uint32_t, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1421ee960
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

        if (naturalEntry->GetCachedHash(pTable->SizeMask) == index) {
            new (blankEntry) EntryT(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        } else {
            int64_t collidedIndex = naturalEntry->GetCachedHash(pTable->SizeMask);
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
}   // namespace ns_Scaleform_HashSetBase_add_StringLH_HashNode_uint_String_GFx_MovieDef

// @f4 0x1421eeab0  Scaleform/kernel/sf_hash.h:741
namespace ns_Scaleform_HashSetBase_add_StringLH_HashNode_GFx_ResourceHandle_GFx_MovieDef {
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
    __forceinline Ptr(T* p) : pObject(p) {
        if (p) {
            p->AddRef();
        }
    }
    __forceinline Ptr(const Ptr& o) : pObject(o.pObject) {
        if (pObject) {
            pObject->AddRef();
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
class HashsetEntry {
public:
    int64_t NextInChain;
    T Value;

    template <class K>
    __forceinline HashsetEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetEntry(const HashsetEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(uint64_t) {}
};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    template <class K>
    __forceinline HashsetCachedEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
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

template <class U, class HashF>
struct StringLH_HashNode {
    struct NodeRef {
        const String* pFirst;
        const U* pSecond;
    };

    StringLH First;
    U Second;

    __forceinline StringLH_HashNode(const StringLH_HashNode& src) : First(src.First), Second(src.Second) {}
    __forceinline StringLH_HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    StringLH_HashNode& operator=(const StringLH_HashNode& src);
    __forceinline void operator=(const NodeRef& src) { First = *src.pFirst; Second = *src.pSecond; }

    struct NodeHashF {
        __forceinline uint64_t operator()(const StringLH_HashNode& data) const {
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

namespace GFx {
class Resource {
public:
    void AddRef();
    void Release();
};
class ResourceHandle {
public:
    uint32_t HType;
    uint32_t unk04;
    Resource* pResource;
    __forceinline ResourceHandle(const ResourceHandle& src) : HType(src.HType), pResource(src.pResource) {
        if (HType == 0 && pResource) {
            pResource->AddRef();
        }
    }
};
class ResourceId {
public:
    uint32_t Id;
    class HashOp {};
};
}

typedef StringLH_HashNode<GFx::ResourceHandle, String::NoCaseHashFunctor> ValT;
typedef HashsetCachedNodeEntry<ValT, ValT::NodeHashF> EntryT;
typedef HashSetBase<ValT, ValT::NodeHashF, ValT::NodeAltHashF, AllocatorLH<GFx::ResourceHandle, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1421eeab0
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

        if (naturalEntry->GetCachedHash(pTable->SizeMask) == index) {
            new (blankEntry) EntryT(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        } else {
            int64_t collidedIndex = naturalEntry->GetCachedHash(pTable->SizeMask);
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
}   // namespace ns_Scaleform_HashSetBase_add_StringLH_HashNode_GFx_ResourceHandle_GFx_MovieDef

// @f4 0x1421eefd0  Scaleform/kernel/sf_hash.h:741
namespace ns_Scaleform_HashSetBase_add_ResourceId_StringLH_FixedSizeHash_NodeRef {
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
    __forceinline Ptr(T* p) : pObject(p) {
        if (p) {
            p->AddRef();
        }
    }
    __forceinline Ptr(const Ptr& o) : pObject(o.pObject) {
        if (pObject) {
            pObject->AddRef();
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
class HashsetEntry {
public:
    int64_t NextInChain;
    T Value;

    template <class K>
    __forceinline HashsetEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetEntry(const HashsetEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(uint64_t) {}
};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    template <class K>
    __forceinline HashsetCachedEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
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
    __forceinline HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}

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

template <class U, class HashF>
struct StringLH_HashNode {
    struct NodeRef {
        const String* pFirst;
        const U* pSecond;
    };

    StringLH First;
    U Second;

    __forceinline StringLH_HashNode(const StringLH_HashNode& src) : First(src.First), Second(src.Second) {}
    __forceinline StringLH_HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    __forceinline void operator=(const NodeRef& src) { First = *src.pFirst; Second = *src.pSecond; }

    struct NodeHashF {
        __forceinline uint64_t operator()(const StringLH_HashNode& data) const {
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

namespace GFx { class ResourceId { public: uint32_t Id; }; }

typedef HashNode<GFx::ResourceId, StringLH, FixedSizeHash<GFx::ResourceId> > ValT;
typedef HashsetCachedNodeEntry<ValT, ValT::NodeHashF> EntryT;
typedef HashSetBase<ValT, ValT::NodeHashF, ValT::NodeAltHashF, AllocatorLH<GFx::ResourceId, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1421eefd0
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

        if (naturalEntry->GetCachedHash(pTable->SizeMask) == index) {
            new (blankEntry) EntryT(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        } else {
            int64_t collidedIndex = naturalEntry->GetCachedHash(pTable->SizeMask);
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
}   // namespace ns_Scaleform_HashSetBase_add_ResourceId_StringLH_FixedSizeHash_NodeRef

// @f4 0x1421ef180  Scaleform/kernel/sf_hash.h:741
namespace ns_Scaleform_HashSetBase_add_HashNode_String_bool_GFx_MovieDef_2 {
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
    __forceinline Ptr(T* p) : pObject(p) {
        if (p) {
            p->AddRef();
        }
    }
    __forceinline Ptr(const Ptr& o) : pObject(o.pObject) {
        if (pObject) {
            pObject->AddRef();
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
class HashsetEntry {
public:
    int64_t NextInChain;
    T Value;

    template <class K>
    __forceinline HashsetEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetEntry(const HashsetEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(uint64_t) {}
};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    template <class K>
    __forceinline HashsetCachedEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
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

template <class U, class HashF>
struct StringLH_HashNode {
    struct NodeRef {
        const String* pFirst;
        const U* pSecond;
    };

    StringLH First;
    U Second;

    __forceinline StringLH_HashNode(const StringLH_HashNode& src) : First(src.First), Second(src.Second) {}
    __forceinline StringLH_HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    __forceinline void operator=(const NodeRef& src) { First = *src.pFirst; Second = *src.pSecond; }

    struct NodeHashF {
        __forceinline uint64_t operator()(const StringLH_HashNode& data) const {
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

typedef HashNode<String, bool, String::NoCaseHashFunctor> ValT;
typedef HashsetCachedNodeEntry<ValT, ValT::NodeHashF> EntryT;
typedef HashSetBase<ValT, ValT::NodeHashF, ValT::NodeAltHashF, AllocatorGH<bool, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1421ef180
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

        if (naturalEntry->GetCachedHash(pTable->SizeMask) == index) {
            new (blankEntry) EntryT(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        } else {
            int64_t collidedIndex = naturalEntry->GetCachedHash(pTable->SizeMask);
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
}   // namespace ns_Scaleform_HashSetBase_add_HashNode_String_bool_GFx_MovieDef_2

// @f4 0x1421ef310  Scaleform/kernel/sf_hash.h:741
namespace ns_Scaleform_HashSetBase_add_StringLH_HashNode_uint_String_GFx_MovieDef_2 {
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
    __forceinline Ptr(T* p) : pObject(p) {
        if (p) {
            p->AddRef();
        }
    }
    __forceinline Ptr(const Ptr& o) : pObject(o.pObject) {
        if (pObject) {
            pObject->AddRef();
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
class HashsetEntry {
public:
    int64_t NextInChain;
    T Value;

    template <class K>
    __forceinline HashsetEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetEntry(const HashsetEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(uint64_t) {}
};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    template <class K>
    __forceinline HashsetCachedEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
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

template <class U, class HashF>
struct StringLH_HashNode {
    struct NodeRef {
        const String* pFirst;
        const U* pSecond;
    };

    StringLH First;
    U Second;

    __forceinline StringLH_HashNode(const StringLH_HashNode& src) : First(src.First), Second(src.Second) {}
    __forceinline StringLH_HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    __forceinline void operator=(const NodeRef& src) { First = *src.pFirst; Second = *src.pSecond; }

    struct NodeHashF {
        __forceinline uint64_t operator()(const StringLH_HashNode& data) const {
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

typedef StringLH_HashNode<uint32_t, String::NoCaseHashFunctor> ValT;
typedef HashsetCachedNodeEntry<ValT, ValT::NodeHashF> EntryT;
typedef HashSetBase<ValT, ValT::NodeHashF, ValT::NodeAltHashF, AllocatorLH<uint32_t, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1421ef310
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

        if (naturalEntry->GetCachedHash(pTable->SizeMask) == index) {
            new (blankEntry) EntryT(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        } else {
            int64_t collidedIndex = naturalEntry->GetCachedHash(pTable->SizeMask);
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
}   // namespace ns_Scaleform_HashSetBase_add_StringLH_HashNode_uint_String_GFx_MovieDef_2

// @f4 0x1421ef4a0  Scaleform/kernel/sf_hash.h:741
namespace ns_Scaleform_HashSetBase_add_StringLH_HashNode_GFx_ResourceHandle_GFx_MovieDef_2 {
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
    __forceinline Ptr(T* p) : pObject(p) {
        if (p) {
            p->AddRef();
        }
    }
    __forceinline Ptr(const Ptr& o) : pObject(o.pObject) {
        if (pObject) {
            pObject->AddRef();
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
class HashsetEntry {
public:
    int64_t NextInChain;
    T Value;

    template <class K>
    __forceinline HashsetEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetEntry(const HashsetEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(uint64_t) {}
};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    template <class K>
    __forceinline HashsetCachedEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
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

template <class U, class HashF>
struct StringLH_HashNode {
    struct NodeRef {
        const String* pFirst;
        const U* pSecond;
    };

    StringLH First;
    U Second;

    __forceinline StringLH_HashNode(const StringLH_HashNode& src) : First(src.First), Second(src.Second) {}
    __forceinline StringLH_HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    void operator=(const NodeRef& src);

    struct NodeHashF {
        __forceinline uint64_t operator()(const StringLH_HashNode& data) const {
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

namespace GFx {
class Resource {
public:
    void AddRef();
    void Release();
};
class ResourceHandle {
public:
    uint32_t HType;
    uint32_t unk04;
    Resource* pResource;
    __forceinline ResourceHandle(const ResourceHandle& src) : HType(src.HType), pResource(src.pResource) {
        if (HType == 0 && pResource) {
            pResource->AddRef();
        }
    }
};
class ResourceId {
public:
    uint32_t Id;
    class HashOp {};
};
}

typedef StringLH_HashNode<GFx::ResourceHandle, String::NoCaseHashFunctor> ValT;
typedef HashsetCachedNodeEntry<ValT, ValT::NodeHashF> EntryT;
typedef HashSetBase<ValT, ValT::NodeHashF, ValT::NodeAltHashF, AllocatorLH<GFx::ResourceHandle, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1421ef4a0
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

        if (naturalEntry->GetCachedHash(pTable->SizeMask) == index) {
            new (blankEntry) EntryT(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        } else {
            int64_t collidedIndex = naturalEntry->GetCachedHash(pTable->SizeMask);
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
}   // namespace ns_Scaleform_HashSetBase_add_StringLH_HashNode_GFx_ResourceHandle_GFx_MovieDef_2

// @f4 0x1421ef630  Scaleform/kernel/sf_hash.h:741
namespace ns_Scaleform_HashSetBase_add_String_NoCaseHashFunctor_HashsetCachedEntry {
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
    __forceinline Ptr(T* p) : pObject(p) {
        if (p) {
            p->AddRef();
        }
    }
    __forceinline Ptr(const Ptr& o) : pObject(o.pObject) {
        if (pObject) {
            pObject->AddRef();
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
class HashsetEntry {
public:
    int64_t NextInChain;
    T Value;

    template <class K>
    __forceinline HashsetEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetEntry(const HashsetEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(uint64_t) {}
};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    template <class K>
    __forceinline HashsetCachedEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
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
    __forceinline HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}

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

template <class U, class HashF>
struct StringLH_HashNode {
    struct NodeRef {
        const String* pFirst;
        const U* pSecond;
    };

    StringLH First;
    U Second;

    __forceinline StringLH_HashNode(const StringLH_HashNode& src) : First(src.First), Second(src.Second) {}
    __forceinline StringLH_HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    __forceinline void operator=(const NodeRef& src) { First = *src.pFirst; Second = *src.pSecond; }

    struct NodeHashF {
        __forceinline uint64_t operator()(const StringLH_HashNode& data) const {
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

typedef String ValT;
typedef String::NoCaseHashFunctor HashT;
typedef HashsetCachedEntry<ValT, HashT> EntryT;
typedef HashSetBase<ValT, HashT, HashT, AllocatorGH<String, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1421ef630
template <>
template <>
void TargetHashSet::add<String >(void* pmemAddr, const String& key, uint64_t hashValue)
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

        if (naturalEntry->GetCachedHash(pTable->SizeMask) == index) {
            new (blankEntry) EntryT(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        } else {
            int64_t collidedIndex = naturalEntry->GetCachedHash(pTable->SizeMask);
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
}   // namespace ns_Scaleform_HashSetBase_add_String_NoCaseHashFunctor_HashsetCachedEntry

// @f4 0x1421ef780  Scaleform/kernel/sf_hash.h:741
namespace ns_Scaleform_HashSetBase_add_String_StringLH {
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
    __forceinline Ptr(T* p) : pObject(p) {
        if (p) {
            p->AddRef();
        }
    }
    __forceinline Ptr(const Ptr& o) : pObject(o.pObject) {
        if (pObject) {
            pObject->AddRef();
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
class HashsetEntry {
public:
    int64_t NextInChain;
    T Value;

    template <class K>
    __forceinline HashsetEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetEntry(const HashsetEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(uint64_t) {}
};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    template <class K>
    __forceinline HashsetCachedEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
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
    __forceinline HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}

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

template <class U, class HashF>
struct StringLH_HashNode {
    struct NodeRef {
        const String* pFirst;
        const U* pSecond;
    };

    StringLH First;
    U Second;

    __forceinline StringLH_HashNode(const StringLH_HashNode& src) : First(src.First), Second(src.Second) {}
    __forceinline StringLH_HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    __forceinline void operator=(const NodeRef& src) { First = *src.pFirst; Second = *src.pSecond; }

    struct NodeHashF {
        __forceinline uint64_t operator()(const StringLH_HashNode& data) const {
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

typedef String ValT;
typedef String::NoCaseHashFunctor HashT;
typedef HashsetCachedEntry<ValT, HashT> EntryT;
typedef HashSetBase<ValT, HashT, HashT, AllocatorGH<String, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1421ef780
template <>
template <>
void TargetHashSet::add<StringLH >(void* pmemAddr, const StringLH& key, uint64_t hashValue)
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

        if (naturalEntry->GetCachedHash(pTable->SizeMask) == index) {
            new (blankEntry) EntryT(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        } else {
            int64_t collidedIndex = naturalEntry->GetCachedHash(pTable->SizeMask);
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
}   // namespace ns_Scaleform_HashSetBase_add_String_StringLH

// @f4 0x1421f11d0  Scaleform/gfx/GFx_MovieDef.cpp:1847
#pragma push_macro("SF_NOVTABLE")
namespace ns_Scaleform_GFx_MovieDefImpl_BindTaskData_ctor {
#define SF_NOVTABLE __declspec(novtable)

// GFx::MovieDefImpl::BindTaskData vftable (no symbol-map name)
extern const void* const Scaleform_GFx_MovieDefImpl_BindTaskData_vftable[];
// GFx::LoadUpdateSync vftable (no symbol-map name)
extern const void* const Scaleform_GFx_LoadUpdateSync_vftable[];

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
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        explicit RefCountImplCore(const void* const* vt) : RefCount(1) { *reinterpret_cast<const void* const**>(this) = vt; }
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class SF_NOVTABLE RefCountVImpl : public RefCountImplCore
    {
    public:
        RefCountVImpl() {}
        explicit RefCountVImpl(const void* const* vt) : RefCountImplCore(vt) {}
        void AddRef();
        void Release();
    };

    template <class Base, int StatType>
    class SF_NOVTABLE RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
        explicit RefCountBaseStatImpl(const void* const* vt) : Base(vt) {}
        void* operator new(UPInt size) { return Scaleform_Memory_pGlobalHeap->Alloc(size, 0); }
        void operator delete(void* p);
    };

    template <class C, int StatType>
    class SF_NOVTABLE RefCountBase : public RefCountBaseStatImpl<RefCountVImpl, StatType>
    {
    public:
        RefCountBase() {}
        explicit RefCountBase(const void* const* vt) : RefCountBaseStatImpl<RefCountVImpl, StatType>(vt) {}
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

    class String
    {
    public:
        struct DataDesc
        {
            UPInt Size;
            volatile long RefCount;

            void Release()
            {
                if (_InterlockedDecrement(&RefCount) == 0)
                    Scaleform_Memory_pGlobalHeap->Free(this);
            }
        };

        String(const char* pdata);
        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(reinterpret_cast<UPInt>(pData) & ~UPInt(3)); }
        const char* ToCStr() const { return reinterpret_cast<const char*>(GetData()) + 12; }

        DataDesc* pData;
    };

    class Lock
    {
    public:
        Lock(unsigned spinCount = 0);
        void DoLock() { ::EnterCriticalSection(&cs); }
        void Unlock() { ::LeaveCriticalSection(&cs); }

        class Locker
        {
        public:
            Locker(Lock* plock) : pLock(plock) { pLock->DoLock(); }
            ~Locker() { pLock->Unlock(); }

            Lock* pLock;
        };

        CRITICAL_SECTION cs;
    };

    class Mutex
    {
    public:
        Mutex(bool recursive = true, bool multiWait = false);

        char Data[40];
    };

    class WaitCondition
    {
    public:
        WaitCondition();

        void* pImpl;
    };

    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        UPInt Capacity;
    };

    template <class T, int SID>
    class ArrayLH
    {
    public:
        ArrayLH() : Data(0), Size(0) {}

        T* Data;
        UPInt Size;
        ArrayDefaultPolicy Policy;
    };

    template <class K, class V, int SID>
    class HashLH
    {
    public:
        HashLH() : pTable(0) {}

        void* pTable;
    };

    namespace Render
    {
        class ShapeMeshProvider;
    }

    namespace GFx
    {
        class MovieDefImpl;
        class Resource
        {
        public:
            virtual ~Resource();
            void AddRef();
            void Release();
        };

        class ResourceBinding
        {
        public:
            ResourceBinding(MemoryHeap* pheap);
            void SetOwnerDefImpl(MovieDefImpl* powner)
            {
                Lock::Locker lock(&ResourceLock);
                pOwnerDefImpl = powner;
            }

            MemoryHeap* pHeap;
            unsigned ResourceCount;
            void* pResources;
            Lock ResourceLock;
            bool Frozen;
            MovieDefImpl* pOwnerDefImpl;
        };

        class LoaderImpl
        {
        public:
            static bool IsProtocolImage(const String& path, bool* usebilinearSmoothing = 0, bool* pisVideo = 0);
        };

        class MovieDataDef : public Resource
        {
        public:
            enum MovieDataType
            {
                MT_Empty,
                MT_Flash,
                MT_Image
            };

            struct LoadTaskData
            {
                char Pad[72];
                String FileURL;
                unsigned FileBytes;
            };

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
            virtual void vf60();
            virtual void vf68();
            virtual void vf70();
            virtual void vf78();
            virtual unsigned GetLoadingFrame() const;

            const char* GetFileURL() const { return pData->FileURL.ToCStr(); }

            char Pad[48];
            MovieDataType MovieType;
            LoadTaskData* pData;
        };

        class SF_NOVTABLE LoadUpdateSync : public RefCountBase<LoadUpdateSync, 264>
        {
        public:
            LoadUpdateSync() : RefCountBase<LoadUpdateSync, 264>(Scaleform_GFx_LoadUpdateSync_vftable), LoadFinished(false) {}

            Mutex mMutex;
            WaitCondition WC;
            bool LoadFinished;
        };

        class MovieDefImpl
        {
        public:
            class SF_NOVTABLE BindTaskData : public RefCountBase<BindTaskData, 2>
            {
            public:
                BindTaskData(MemoryHeap* pheap, MovieDataDef* pdataDef, MovieDefImpl* pdefImpl, unsigned loadFlags, bool fullyLoaded);

                MemoryHeap* pHeap;
                Ptr<MovieDataDef> pDataDef;
                MovieDefImpl* pDefImpl_Unsafe;
                unsigned LoadFlags;
                ResourceBinding mResourceBinding;
                ArrayLH<Ptr<MovieDefImpl>, 264> ImportSourceMovies;
                Lock ImportSourceLock;
                ArrayLH<Ptr<MovieDefImpl>, 264> ResourceImports;
                HashLH<Render::ShapeMeshProvider*, Ptr<Render::ShapeMeshProvider>, 2> BoundShapeMeshProviders;
                volatile unsigned BindState;
                Ptr<LoadUpdateSync> pBindUpdate;
                volatile unsigned BindingFrame;
                volatile unsigned long BytesLoaded;
                volatile bool BindingCanceled;
            };
        };

        // src: PC_PDB_2019 0x1421f11d0
        MovieDefImpl::BindTaskData::BindTaskData(MemoryHeap* pheap, MovieDataDef* pdataDef, MovieDefImpl* pdefImpl, unsigned loadFlags, bool fullyLoaded)
            : RefCountBase<BindTaskData, 2>(Scaleform_GFx_MovieDefImpl_BindTaskData_vftable), pHeap(pheap), pDataDef(pdataDef), pDefImpl_Unsafe(pdefImpl), mResourceBinding(pheap)
        {
            mResourceBinding.SetOwnerDefImpl(pdefImpl);
            LoadFlags = loadFlags;
            BindingCanceled = false;
            BindingFrame = 0;
            BytesLoaded = 0;
            BindState = 0;

            if (pdataDef->MovieType != MovieDataDef::MT_Image || !LoaderImpl::IsProtocolImage(pdataDef->GetFileURL()))
                pBindUpdate = *new LoadUpdateSync();

            if (fullyLoaded)
            {
                BindingFrame = pDataDef->GetLoadingFrame();
                BytesLoaded = pDataDef->pData->FileBytes;
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_BindTaskData_ctor
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x1421f1600  Scaleform/gfx/GFx_MovieDef.cpp:1068
namespace ns_Scaleform_GFx_GFxMovieDataDefFileKeyData_ctor {
// src: PC_PDB_2019 0x1421f1600
// Scaleform/GFx/GFx_MovieDef.cpp: the key of a loaded movie data definition (file name, modify time, file opener
// and image creator).

namespace Scaleform
{
    class RefCountVImpl;
}

void Scaleform_RefCountImpl_AddRef(Scaleform::RefCountVImpl* object);   // Scaleform::RefCountVImpl::AddRef (not bound yet)
void Scaleform_RefCountImpl_Release(Scaleform::RefCountVImpl* object);   // Scaleform::RefCountVImpl::Release (not bound yet)
extern const void* const Scaleform_GFx_GFxMovieDataDefFileKeyData_vftable[];               // GFxMovieDataDefFileKeyData vtable

namespace Scaleform
{
    // src: PC_PDB_2019 (Scaleform::String, reduced)
    class String
    {
    public:
        String();
        void operator=(const char* pstr);

        void* pData;
    };

    // src: Scaleform (RefCountImplCore)
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;          // 08
    };

    // src: Scaleform (RefCountVImpl: AddRef/Release of virtually released objects)
    class RefCountVImpl : public RefCountImplCore
    {
    public:
        void AddRef() { Scaleform_RefCountImpl_AddRef(this); }
        void Release() { Scaleform_RefCountImpl_Release(this); }
    };

    // src: Scaleform (Ptr<C>)
    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}

        Ptr& operator=(C* pobj)
        {
            if (pobj)
                pobj->AddRef();
            if (pObject)
                pObject->Release();
            pObject = pobj;
            return *this;
        }

        C* pObject;
    };

namespace GFx
{
    // src: PC_PDB_2019 (reduced)
    class FileOpener : public RefCountVImpl
    {
    };

    // src: PC_PDB_2019 (reduced)
    class ImageCreator : public RefCountVImpl
    {
    };

    // src: Scaleform (RefCountBase<C, Stat>); the final class's vtable has no name in the map, so the store the
    // compiler makes once the bases are built is written here.
    template <class C, int Stat>
    class __declspec(novtable) RefCountBase : public RefCountImplCore
    {
    public:
        RefCountBase() { *reinterpret_cast<const void* const**>(this) = Scaleform_GFx_GFxMovieDataDefFileKeyData_vftable; }
    };

    // src: PC_PDB_2019
    class __declspec(novtable) GFxMovieDataDefFileKeyData : public RefCountBase<GFxMovieDataDefFileKeyData, 2>
    {
    public:
        GFxMovieDataDefFileKeyData(const char* pfilename, __int64 modifyTime, FileOpener* pfileOpener,
                                   ImageCreator* pimageCreator);

        String FileName;                    // 10
        Ptr<FileOpener> pFileOpener;        // 18
        __int64 ModifyTime;                 // 20
        Ptr<ImageCreator> pImageCreator;    // 28
    };

    GFxMovieDataDefFileKeyData::GFxMovieDataDefFileKeyData(const char* pfilename, __int64 modifyTime,
                                                           FileOpener* pfileOpener, ImageCreator* pimageCreator)
    {
        FileName = pfilename;
        ModifyTime = modifyTime;
        pFileOpener = pfileOpener;
        pImageCreator = pimageCreator;
    }
}
}
}   // namespace ns_Scaleform_GFx_GFxMovieDataDefFileKeyData_ctor

// @f4 0x1421f16e0  Scaleform/gfx/GFx_MovieDef.cpp:2271
namespace ns_Scaleform_GFx_GFxMovieDefImplKey_ctor {
extern void* Scaleform_GFx_GFxMovieDefImplKey_vftable;

namespace Scaleform {

class RefCountImplCore
{
public:
    RefCountImplCore() : RefCount(1) { }
    virtual ~RefCountImplCore();
    volatile int RefCount;
};

class __declspec(novtable) RefCountImpl : public RefCountImplCore
{
public:
    RefCountImpl() { *reinterpret_cast<void**>(this) = &Scaleform_GFx_GFxMovieDefImplKey_vftable; }
};

namespace GFx {

class Resource
{
public:
    void AddRef();
};

class MovieDataDef : public Resource
{
};

class MovieDefBindStates
{
public:
    void Scaleform_RefCountImpl_AddRef();
    void AddRef() { Scaleform_RefCountImpl_AddRef(); }
};

}

template <class C>
class Ptr
{
public:
    Ptr(C* p) { if (p) p->AddRef(); pObject = p; }
    C* pObject;
};

namespace GFx {

class __declspec(novtable) GFxMovieDefImplKey : public RefCountImpl
{
public:
    GFxMovieDefImplKey(MovieDataDef* pdataDef, MovieDefBindStates* pbindStates);

    Ptr<MovieDataDef> pDataDef;
    Ptr<MovieDefBindStates> pBindStates;
};

// src: PC_PDB_2019 0x1421f16e0
GFxMovieDefImplKey::GFxMovieDefImplKey(MovieDataDef* pdataDef, MovieDefBindStates* pbindStates)
    : pDataDef(pdataDef), pBindStates(pbindStates)
{
}

}
}
}   // namespace ns_Scaleform_GFx_GFxMovieDefImplKey_ctor

// @f4 0x1421f18f0  Scaleform/gfx/GFx_MovieDef.cpp:284
#pragma push_macro("SF_NOVTABLE")
namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_ctor {
#define SF_NOVTABLE __declspec(novtable)

// GFx::MovieDataDef::LoadTaskData vftable (no symbol-map name)
extern const void* const Scaleform_GFx_MovieDataDef_LoadTaskData_vftable[];
// GFx::LoadUpdateSync vftable (no symbol-map name)
extern const void* const Scaleform_GFx_LoadUpdateSync_vftable[];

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
        virtual void Free(void* p);
        void AddRef();
        void Release();
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        explicit RefCountImplCore(const void* const* vt) : RefCount(1) { *reinterpret_cast<const void* const**>(this) = vt; }
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class SF_NOVTABLE RefCountVImpl : public RefCountImplCore
    {
    public:
        RefCountVImpl() {}
        explicit RefCountVImpl(const void* const* vt) : RefCountImplCore(vt) {}
        void AddRef();
        void Release();
    };

    template <class Base, int StatType>
    class SF_NOVTABLE RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
        explicit RefCountBaseStatImpl(const void* const* vt) : Base(vt) {}
        void* operator new(UPInt size) { return Scaleform_Memory_pGlobalHeap->Alloc(size, 0); }
        void operator delete(void* p);
    };

    template <class C, int StatType>
    class SF_NOVTABLE RefCountBase : public RefCountBaseStatImpl<RefCountVImpl, StatType>
    {
    public:
        RefCountBase() {}
        explicit RefCountBase(const void* const* vt) : RefCountBaseStatImpl<RefCountVImpl, StatType>(vt) {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(C* p) { if (p) p->AddRef(); pObject = p; }
        Ptr(C& robj) : pObject(&robj) {}
        // takes ownership of an already AddRef'd object
        Ptr& operator=(C& robj)
        {
            if (pObject)
                pObject->Release();
            pObject = &robj;
            return *this;
        }
        ~Ptr() { if (pObject) pObject->Release(); }
        C* operator->() const { return pObject; }
        operator C*() const { return pObject; }

        C* pObject;
    };

    class String
    {
    public:
        struct DataDesc
        {
            UPInt Size;
            volatile long RefCount;

            void Release()
            {
                if (_InterlockedDecrement(&RefCount) == 0)
                    Scaleform_Memory_pGlobalHeap->Free(this);
            }
        };

        String(const char* pdata);
        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(reinterpret_cast<UPInt>(pData) & ~UPInt(3)); }
        const char* ToCStr() const { return reinterpret_cast<const char*>(GetData()) + 12; }

        DataDesc* pData;
    };

    class Lock
    {
    public:
        Lock(unsigned spinCount = 0);
        void DoLock() { ::EnterCriticalSection(&cs); }
        void Unlock() { ::LeaveCriticalSection(&cs); }

        class Locker
        {
        public:
            Locker(Lock* plock) : pLock(plock) { pLock->DoLock(); }
            ~Locker() { pLock->Unlock(); }

            Lock* pLock;
        };

        CRITICAL_SECTION cs;
    };

    class Mutex
    {
    public:
        Mutex(bool recursive = true, bool multiWait = false);

        char Data[40];
    };

    class WaitCondition
    {
    public:
        WaitCondition();

        void* pImpl;
    };

    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        UPInt Capacity;
    };

    template <class T, int SID>
    class ArrayLH
    {
    public:
        ArrayLH() : Data(0), Size(0) {}

        T* Data;
        UPInt Size;
        ArrayDefaultPolicy Policy;
    };

    template <class K, class V, int SID>
    class HashLH
    {
    public:
        HashLH() : pTable(0) {}

        void* pTable;
    };


    class StringLH : public String
    {
    public:
        StringLH(const char* pdata);
    };

    template <class T>
    class AtomicValueBase
    {
    public:
        AtomicValueBase() {}
        volatile T Value;
    };

    template <class T>
    class AtomicPtr : public AtomicValueBase<T*>
    {
    public:
        AtomicPtr() { this->Value = 0; }
    };

    template <class T>
    class AutoPtr
    {
    public:
        AutoPtr() : pObject(0), Owner(true) {}

        T* pObject;
        bool Owner;
    };

    template <class K, class V>
    class HashUncachedLH
    {
    public:
        HashUncachedLH() : pTable(0) {}

        void* pTable;
    };

    template <int StatType>
    class NewOverrideBase
    {
    public:
        void* operator new(UPInt size, MemoryHeap* pheap) { return pheap->Alloc(size, 0); }
        void operator delete(void* p, MemoryHeap* pheap);
        void operator delete(void* p);
    };

    namespace Render
    {
        class SF_NOVTABLE ShapeDataInterface : public RefCountBase<ShapeDataInterface, 2>
        {
        public:
            void* operator new(UPInt size, MemoryHeap* pheap) { return pheap->Alloc(size, 0); }
            void operator delete(void* p, MemoryHeap* pheap);
            void operator delete(void* p);
        };
    }

    namespace GFx
    {
        class Resource
        {
        public:
            virtual ~Resource();
            void AddRef();
            void Release();
            void* operator new(UPInt size, MemoryHeap* pheap) { return pheap->Alloc(size, 0); }
            void operator delete(void* p, MemoryHeap* pheap);
            void operator delete(void* p);
        };

        class ResourceId
        {
        public:
            enum IdTypeConstants
            {
                IdType_InternalConstant = 0x10000,
                IdType_GradientImage = 0x50000
            };

            ResourceId(unsigned id) : Id(id) {}
            ResourceId(const ResourceId& src) : Id(src.Id) {}

            unsigned long Id;
        };

        class CharacterDef : public Resource
        {
        public:
            enum
            {
                CharId_EmptyMovieClip = ResourceId::IdType_InternalConstant | 1,
                CharId_EmptyTextField = ResourceId::IdType_InternalConstant | 2,
                CharId_EmptyButton = ResourceId::IdType_InternalConstant | 3,
                CharId_EmptyShape = ResourceId::IdType_InternalConstant | 4
            };
        };

        class MovieDataDef;

        class SpriteDef : public CharacterDef
        {
        public:
            SpriteDef(MovieDataDef* pdataDef);
            void InitEmptyClipDef();

            char Pad[0x58];
        };

        class TextFieldDef : public CharacterDef
        {
        public:
            TextFieldDef();
            void InitEmptyTextDef();

            char Pad[0x88];
        };

        class ButtonDef : public CharacterDef
        {
        public:
            ButtonDef();

            char Pad[0x58];
        };

        class ShapeDataBase : public Render::ShapeDataInterface
        {
        public:
            enum EmptyShape
            {
                Empty_Shape
            };

            ShapeDataBase(EmptyShape);

            const unsigned char* Paths;
            unsigned char Flags;
        };

        class ConstShapeNoStyles : public ShapeDataBase
        {
        public:
            ConstShapeNoStyles() : ShapeDataBase(Empty_Shape) {}
            virtual ~ConstShapeNoStyles();
        };

        class SwfShapeCharacterDef : public CharacterDef
        {
        public:
            SwfShapeCharacterDef(ShapeDataBase* shapeData);

            char Pad[0x28];
        };

        class PathAllocator : public NewOverrideBase<258>
        {
        public:
            PathAllocator(unsigned pageSize = 0x2000);

            void* pFirstPage;
            void* pLastPage;
            unsigned short FreeBytes;
            unsigned short DefaultPageSize;
        };

        class DataAllocator
        {
        public:
            DataAllocator(MemoryHeap* pheap) : pHeap(pheap)
            {
                pAllocations = 0;
                pCurrent = 0;
                BytesLeft = 0;
            }

            unsigned char* pCurrent;
            UPInt BytesLeft;
            void* pAllocations;
            MemoryHeap* pHeap;
        };

        class MovieHeaderData
        {
        public:
            MovieHeaderData();

            char Data[128];
        };

        class LoaderImpl
        {
        public:
            static bool IsProtocolImage(const String& path, bool* usebilinearSmoothing = 0, bool* pisVideo = 0);
        };

        class SF_NOVTABLE LoadUpdateSync : public RefCountBase<LoadUpdateSync, 264>
        {
        public:
            LoadUpdateSync() : RefCountBase<LoadUpdateSync, 264>(Scaleform_GFx_LoadUpdateSync_vftable), LoadFinished(false) {}

            Mutex mMutex;
            WaitCondition WC;
            bool LoadFinished;
        };

        class MovieDef : public Resource
        {
        };
        struct FrameBindData;
        struct ImportData;
        struct FontDataUseNode;
        struct ResourceDataNode;

        class MovieDataDef : public Resource
        {
        public:
            enum MovieDataType
            {
                MT_Empty,
                MT_Flash,
                MT_Image
            };

            enum MovieLoadState
            {
                LS_Uninitialized,
                LS_LoadingFrames,
                LS_LoadFinished,
                LS_LoadCanceled,
                LS_LoadError
            };

            struct DefBindingData
            {
                AtomicPtr<FrameBindData> pFrameData;
                FrameBindData* pFrameDataLast;
                AtomicPtr<ImportData> pImports;
                ImportData* pImportsLast;
                AtomicPtr<FontDataUseNode> pFonts;
                FontDataUseNode* pFontsLast;
                AtomicPtr<ResourceDataNode> pResourceNodes;
                ResourceDataNode* pResourceNodesLast;

                DefBindingData() : pFrameDataLast(0), pImportsLast(0), pFontsLast(0), pResourceNodesLast(0) {}
            };

            class SF_NOVTABLE LoadTaskDataBase : public RefCountBase<LoadTaskDataBase, 2>
            {
            public:
                LoadTaskDataBase(MemoryHeap* pheap) : TagMemAllocator(pheap), pPathAllocator(0) {}

                DataAllocator TagMemAllocator;
                PathAllocator* pPathAllocator;
            };

            struct Frame
            {
                void* pTagPtrList;
                UPInt TagCount;
            };

            struct SceneInfo;

            class SF_NOVTABLE LoadTaskData : public LoadTaskDataBase
            {
            public:
                LoadTaskData(MovieDataDef* pdataDef, const char* purl, MemoryHeap* pheap);

                void AddResource(ResourceId rid, Resource* pres);

                MemoryHeap* pHeap;
                Ptr<MemoryHeap> pImageHeap;
                StringLH FileURL;
                MovieHeaderData Header;
                unsigned FileAttributes;
                unsigned char* pMetadata;
                unsigned MetadataSize;
                MovieLoadState LoadState;
                unsigned LoadingFrame;
                volatile bool LoadingCanceled;
                unsigned TagCount;
                Ptr<LoadUpdateSync> pFrameUpdate;
                DefBindingData BindData;
                unsigned ResIndexCounter;
                Lock ResourceLock;
                Ptr<MovieDef> pExtMovieDef;
                HashUncachedLH<ResourceId, void*> Resources;
                HashLH<String, void*, 2> Exports;
                HashLH<ResourceId, StringLH, 2> InvExports;
                Lock PlaylistLock;
                ArrayLH<Frame, 2> Playlist;
                ArrayLH<Frame, 2> InitActionList;
                int InitActionsCnt;
                HashLH<String, unsigned, 2> NamedFrames;
                ResourceId GradientIdGenerator;
                unsigned long SwdHandle;
                AutoPtr<ArrayLH<SceneInfo, 2> > Scenes;
            };

            char Pad[48];
            MovieDataType MovieType;
        };

        // src: PC_PDB_2019 0x1421f18f0
        MovieDataDef::LoadTaskData::LoadTaskData(MovieDataDef* pdataDef, const char* purl, MemoryHeap* pheap)
            : LoadTaskDataBase(pheap), pHeap((*reinterpret_cast<const void* const**>(this) = Scaleform_GFx_MovieDataDef_LoadTaskData_vftable, pheap)), FileURL(purl),
              GradientIdGenerator(ResourceId::IdType_GradientImage)
        {
            FileAttributes = 0;
            pMetadata = 0;
            MetadataSize = 0;
            pPathAllocator = new (pHeap) PathAllocator();
            LoadState = LS_Uninitialized;
            LoadingFrame = 0;
            TagCount = 0;
            LoadingCanceled = false;
            ResIndexCounter = 0;
            InitActionsCnt = 0;

            if (pdataDef->MovieType != MT_Image || !LoaderImpl::IsProtocolImage(purl))
                pFrameUpdate = *new LoadUpdateSync();

            Ptr<SpriteDef> pemptySprite = *new (pHeap) SpriteDef(pdataDef);
            pemptySprite->InitEmptyClipDef();
            AddResource(ResourceId(CharacterDef::CharId_EmptyMovieClip), pemptySprite);

            Ptr<TextFieldDef> pemptyTextField = *new (pHeap) TextFieldDef();
            pemptyTextField->InitEmptyTextDef();
            AddResource(ResourceId(CharacterDef::CharId_EmptyTextField), pemptyTextField);

            Ptr<ButtonDef> pemptyButton = *new (pHeap) ButtonDef();
            AddResource(ResourceId(CharacterDef::CharId_EmptyButton), pemptyButton);

            Ptr<SwfShapeCharacterDef> pemptyShape = *new (pHeap) SwfShapeCharacterDef(Ptr<ShapeDataBase>(*new (pHeap) ConstShapeNoStyles()));
            AddResource(ResourceId(CharacterDef::CharId_EmptyShape), pemptyShape);
        }
    }
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_ctor
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x1421f1dc0  Scaleform/gfx/GFx_MovieDef.cpp:1228
namespace ns_Scaleform_GFx_MovieBindProcess_ctor {
extern void* Scaleform_GFx_MovieBindProcess_vftable;

namespace Scaleform {

class MemoryHeap {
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
    virtual void* Alloc(size_t size, void* pinfo = 0);
    virtual void vf58();
    virtual void Free(void* ptr);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

class RefCountVImpl {
public:
    void AddRef();
};

class RefCountNTSImpl {
public:
    virtual void vf00();
    void Release() const;
};

template <class C>
class Ptr {
public:
    C* pObject;

    Ptr() : pObject(0) {}
    Ptr(const Ptr<C>& src) {
        if (src.pObject) {
            src.pObject->AddRef();
        }
        pObject = src.pObject;
    }

    Ptr<C>& operator=(C* psrc) {
        if (pObject) {
            pObject->Release();
        }
        pObject = psrc;
        return *this;
    }

    C* operator->() const { return pObject; }
    operator C*() const { return pObject; }
};

class String {
public:
    struct DataDesc {
        size_t Size;
        volatile long RefCount;
        char Data[1];
    };

    union {
        DataDesc* pData;
        size_t HeapTypeBits;
    };

    String();
    ~String() {
        DataDesc* pdata = reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<size_t>(3));
        if (_InterlockedDecrement(&pdata->RefCount) == 0) {
            Scaleform_Memory_pGlobalHeap->Free(pdata);
        }
    }
};

class Log;

namespace GFx {

class LoadStates;
class MovieDefImpl;
class MovieDataDef;
class FrameBindData;
class ImagePacker;
class MovieDefBindStates;
class LogState;
class TempBindData;
class ImageFileHandlerRegistry;
class FileOpenerBase;
class ImageCreator;
class ResourceId {
public:
    uint32_t Id;
    ResourceId(uint32_t id) : Id(id) {}
};

class ImageCreateInfo {
public:
    uint32_t Type;
    uint32_t pad04;
    MemoryHeap* pHeap;
    uint32_t Use;
    uint32_t RUse;
    Log* pLog;
    FileOpenerBase* pFileOpener;
    ImageFileHandlerRegistry* pImageFileHandlerRegistry;
    void* pRenderSync;
    uint64_t unk38;
    uint64_t unk40;
    String ExportName;
    uint64_t unk50;

    ImageCreateInfo(uint32_t type)
        : Type(type), pHeap(0), Use(1), RUse(1), pLog(0),
          pFileOpener(0), pImageFileHandlerRegistry(0), pRenderSync(0) {}

    void SetStates(Log* plog, FileOpenerBase* pfo, ImageFileHandlerRegistry* pifhr) {
        pLog = plog;
        pFileOpener = pfo;
        pImageFileHandlerRegistry = pifhr;
    }
};

class Task {
public:
    enum TaskId {
        Id_MovieBind = 0x20003
    };
};

class LoaderTask {
public:
    void* pVtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;

    LoaderTask(LoadStates* pls, Task::TaskId id);
};

class LoaderImpl {
public:
    struct LoadStackItem {
        MovieDefImpl* pDefImpl;
        LoadStackItem* pNext;
    };
};

class ImagePacker : public RefCountNTSImpl {
public:
    virtual void SetBindData(void* pbindData);
};

class ImagePackParamsBase {
public:
    virtual void vf00();
    virtual void vf08();
    virtual ImagePacker* Begin(ResourceId* pidGen, ImageCreator* pcreator, ImageCreateInfo* pinfo);
};

class MovieDataDef {
public:
    virtual void vf00(); virtual void vf08(); virtual void vf10(); virtual void vf18();
    virtual void vf20(); virtual void vf28(); virtual void vf30(); virtual void vf38();
    virtual void vf40(); virtual void vf48(); virtual void vf50(); virtual void vf58();
    virtual void vf60(); virtual void vf68(); virtual void vf70(); virtual void vf78();
    virtual void vf80();
    virtual uint32_t GetSWFFlags();
};

class MovieDefBindStates {
public:
    uint64_t unk00;
    uint64_t unk08;
    FileOpenerBase* pFileOpener;
    uint64_t unk18;
    ImageCreator* pImageCreator;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    ImagePackParamsBase* pImagePackParams;
};

class LogState {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Log* pLog;
};

class LoadStates {
public:
    uint64_t unk00;
    uint64_t unk08;
    MovieDefBindStates* pBindStates;
    LogState* pLog;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    ImageFileHandlerRegistry* pImageFileHandlerRegistry;

    Log* GetLog() const;
};

class MovieDefImpl {
public:
    class BindTaskData : public RefCountVImpl {
    public:
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        MovieDataDef* pDataDef;
    };

    virtual void vf00(); virtual void vf08(); virtual void vf10(); virtual void vf18();
    virtual void vf20(); virtual void vf28(); virtual void vf30(); virtual void vf38();
    virtual void vf40(); virtual void vf48(); virtual void vf50(); virtual void vf58();
    virtual void vf60(); virtual void vf68(); virtual void vf70(); virtual void vf78();
    virtual void vf80(); virtual void vf88();
    virtual MemoryHeap* GetHeap();

    uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20;
    uint64_t unk28; uint64_t unk30;
    Ptr<BindTaskData> pBindData;
};

class TempBindData {
public:
    uint64_t unk00;
    TempBindData() : unk00(0) {}
    void* operator new(size_t size) {
        return Scaleform_Memory_pGlobalHeap->Alloc(size, 0);
    }
};

class LoaderTaskVtable : public LoaderTask {
public:
    LoaderTaskVtable(LoadStates* pls, Task::TaskId id) : LoaderTask(pls, id) {
        pVtable = &Scaleform_GFx_MovieBindProcess_vftable;
    }
};

class MovieBindProcess : public LoaderTaskVtable {
public:
    FrameBindData* pFrameBindData;
    ResourceId GlyphTextureIdGen;
    Ptr<ImagePacker> pImagePacker;
    Ptr<MovieDefImpl::BindTaskData> pBindData;
    MovieDataDef* pDataDef;
    bool Stripped;
    LoaderImpl::LoadStackItem* pLoadStack;
    TempBindData* pTempBindData;

    MovieBindProcess(LoadStates* pls, MovieDefImpl* pdefImpl, LoaderImpl::LoadStackItem* ploadStack);
};

}
}

extern Scaleform::Log* Scaleform_Log_GetGlobalLog();

inline Scaleform::Log* Scaleform::GFx::LoadStates::GetLog() const {
    if (pLog) {
        return pLog->pLog ? pLog->pLog : Scaleform_Log_GetGlobalLog();
    }
    return 0;
}

// src: PC_PDB_2019 0x1421f1dc0
Scaleform::GFx::MovieBindProcess::MovieBindProcess(Scaleform::GFx::LoadStates* pls,
                                                   Scaleform::GFx::MovieDefImpl* pdefImpl,
                                                   Scaleform::GFx::LoaderImpl::LoadStackItem* ploadStack)
    : LoaderTaskVtable(pls, Task::Id_MovieBind),
      pFrameBindData(0),
      GlyphTextureIdGen(0x90000),
      pImagePacker(),
      pBindData(pdefImpl->pBindData),
      pLoadStack(ploadStack)
{
    pDataDef = pBindData->pDataDef;
    Stripped = ((pDataDef->GetSWFFlags() >> 4) & 1) != 0;

    ImagePackParamsBase* ppackParams = pls->pBindStates->pImagePackParams;
    if (ppackParams && !Stripped) {
        ImageCreateInfo icreateInfo(2);
        ImageFileHandlerRegistry* pifhr = pls->pImageFileHandlerRegistry;
        FileOpenerBase* pfo = pls->pBindStates->pFileOpener;
        Log* plog = pls->GetLog();
        icreateInfo.SetStates(plog, pfo, pifhr);
        icreateInfo.pHeap = pdefImpl->GetHeap();

        ImageCreator* pcreator = pls->pBindStates->pImageCreator;
        pImagePacker = ppackParams->Begin(&GlyphTextureIdGen, pcreator, &icreateInfo);
        pImagePacker->SetBindData(pBindData);

        pTempBindData = new TempBindData();
    } else {
        pTempBindData = 0;
    }
}
}   // namespace ns_Scaleform_GFx_MovieBindProcess_ctor

// @f4 0x1421f2180  Scaleform/gfx/GFx_MovieDef.cpp:1178
namespace ns_Scaleform_GFx_MovieDefImpl_ctor {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_MovieDef.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: volatile is copied from the library's own declaration: ExchangeAdd_NoSync (Kernel/SF_Atomic.h:171), ExchangeAdd_NoSync (Kernel/SF_Atomic.h:713), Value (Kernel/SF_Atomic.h:733).
// src: PC_PDB_2019 0x1421f2180
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    typedef LONG T;
    typedef T* InterlockTPtr;
    inline static T     ExchangeAdd_NoSync(volatile T* p, T val)         { return _InterlockedExchangeAdd((InterlockTPtr)p, val); }
};
struct AtomicOpsRaw_8ByteImpl : public AtomicOpsRawBase
{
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
    typedef AtomicOpsRaw<sizeof(C)>       Ops;
    typedef typename Ops::T               T;
    typedef typename Ops::T*     PT;
    union C2T_union { C c; T t; };
public:
    inline static C     ExchangeAdd_NoSync(volatile C* p, C val)        { C2T_union u; u.c = val; u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t); return u.c; }
};
template<class T>
class AtomicValueBase
{
public:
    volatile T  Value;
    inline AtomicValueBase()                  { }
};
template<class T>
class AtomicInt : public AtomicValueBase<T>
{
};
class Lock
{
    CRITICAL_SECTION cs;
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
enum HeapId
{
    HeapId_Global      = HeapId_Default,
    HeapId_MovieDef,
    HeapId_MovieView,
    HeapId_MovieData,
    HeapId_Images,
    HeapId_OtherHeaps,
    HeapId_HUDHeaps,
    HeapId_Video,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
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
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    enum HeapFlags
    {
        Heap_ThreadUnsafe       = 0x0001,
        Heap_FastTinyBlocks     = 0x0002,
        Heap_FixedGranularity   = 0x0004,
        Heap_Root               = 0x0008,
        Heap_NoDebugInfo        = 0x0010,
        Heap_UserDebug          = 0x1000
    };
    struct HeapDesc
    {
        unsigned        Flags;
        UPInt           MinAlign;
        UPInt           Granularity;
        UPInt           Reserve;
        UPInt           Threshold;
        UPInt           Limit;
        UPInt           HeapId;
        UPInt           Arena;
        HeapDesc(unsigned  flags = 0,
                 UPInt minAlign = 16,
                 UPInt granularity = 8*1024,
                 UPInt reserve = 8*1024,
                 UPInt threshold=~UPInt(0),
                 UPInt limit = 0,
                 UPInt heapId = 0,
                 UPInt arena = 0)
            : Flags(flags), MinAlign(minAlign),
              Granularity(granularity), Reserve(reserve),
              Threshold(threshold), Limit(limit),
              HeapId(heapId), Arena(arena)
        { }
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
    void            ReleaseOnFree(void *ptr);
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *Scaleform_Memory_pGlobalHeap;
    static MemoryHeap*  __stdcall GetGlobalHeap()                 { return Scaleform_Memory_pGlobalHeap; }
    static void* __stdcall Alloc(UPInt size)                                       { return Scaleform_Memory_pGlobalHeap->Alloc(size); }
    static void* __stdcall AllocInHeap(MemoryHeap* heap, UPInt size)                                       { return heap->Alloc(size); }
    static void         __stdcall Free(void *p)                    { return Scaleform_Memory_pGlobalHeap->Free(p); }
};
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
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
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
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
public:
     void    AddRef();
     void    Release();
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
class RefCountWeakSupportImpl : public RefCountNTSImpl
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
public:
    void* operator new(UPInt sz) { void *p = Scaleform::Memory::Alloc(sz); return p; } void* operator new(UPInt sz, Scaleform::MemoryHeap* heap) { void *p = Scaleform::Memory::AllocInHeap((heap),(sz)); return p; }         void operator delete(void *p) ;   void operator delete(void *p, Scaleform::MemoryHeap*) ;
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
    inline Ptr() : pObject(0)
    { }
    inline const Ptr<C>& operator = (C *psrc)
    {
        if (psrc) psrc->AddRef();
        if (pObject) pObject->Release();
        pObject = psrc;
        return *this;
    }
    inline const Ptr<C>& operator = (C &src)
    {
        if (pObject) pObject->Release();
        pObject = &src;
        return *this;
    }
    inline C* GetPtr() const               { return pObject; }
    inline C* operator -> ()  const        { return pObject; }
};
}
namespace Scaleform { namespace Render {
template <class T>
class Size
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
namespace Scaleform { namespace GFx {
enum StatMovieData
{
    StatMD_Default = StatGroup_GFxMovieData,
    StatMD_Mem,
      StatMD_CharDefs_Mem,
      StatMD_ShapeData_Mem,
      StatMD_Tags_Mem,
      StatMD_Fonts_Mem,
      StatMD_Images_Mem,
      StatMD_ASBinaryData_Mem,
      StatMD_Other_Mem,
    StatMD_Time,
      StatMD_Load_Tks,
      StatMD_Bind_Tks
};
}}
namespace Scaleform {
class String
{
protected:
    struct DataDesc
    {
        UPInt   Size;
        SInt32 RefCount;
        char    Data[1];
        void    Release()
        {
            if ((AtomicOps<SInt32>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                Scaleform::Memory::Free(this);
        }
    };
    enum HeapType
    {
        HT_Global   = 0,
        HT_Local    = 1,
        HT_Dynamic  = 2,
        HT_Mask     = 3
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
    typedef union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    } DataDescUnion;
    inline DataDesc*   GetData() const
    {
        DataDescUnion u;
        u.pData    = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HT_Mask);
        return u.pData;
    }
public:
    String(const char* data1, const char* pdata2, const char* pdata3 = 0);
    ~String()
    {
        GetData()->Release();
    }
    const char* ToCStr() const          { return GetData()->Data; }
};
class StringLH : public String
{
};
}
namespace Scaleform {
template<class C>
class FixedSizeHash
{
};
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF>
class HashsetCachedEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
private:
    struct TableType
    {
    };
    TableType*  pTable;
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};
template<class C, class HashF>
class HashsetCachedNodeEntry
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
public:
    Container   mHash;
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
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
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
}}
namespace Scaleform { namespace GFx {
class ResourceId
{
};
class FileTypeConstants
{
};
class ResourceKey
{
public:
    typedef void*   KeyHandle;
    class KeyInterface
    {
    };
protected:
    KeyInterface* pKeyInterface;
    KeyHandle     hKeyData;
};
class ResourceLibBase : public RefCountBase<ResourceLibBase, Stat_Default_Mem>
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
private:
    AtomicInt<SInt32>  RefCount;
    ResourceLibBase* pLib;
public:
    Resource()
    {
        RefCount.Value = 1;
        pLib           = 0;
    }
    virtual ~Resource();
};
class ResourceReport
{
public:
    virtual ~ResourceReport() ;
};
}}
namespace Scaleform {
namespace GFx {
class CharacterDef : public Resource
{
    ResourceId        Id;
};
class TimelineDef : public CharacterDef
{
};
}}
namespace Scaleform { namespace GFx {
struct ResourceBindData
{
};
class ResourceBinding
{
    friend class MovieDefImpl;
private:
    MemoryHeap*                     pHeap;
    unsigned               ResourceCount;
    ResourceBindData* pResources;
    mutable Lock                    ResourceLock;
    bool                   Frozen;
    union {
        Resource*                   pOwnerDefRes;
        MovieDefImpl*               pOwnerDefImpl;
    };
};
}}
namespace Scaleform {
class FileConstants
{
};
const char* __cdecl GetShortFilename(const char* purl);
}
namespace Scaleform { namespace Render {
enum ImageTarget
{
    ImageTarget_Any       = 0,
    ImageTarget_X360      = 0x2000,
    ImageTarget_PS3       = 0x3000,
    ImageTarget_Wii       = 0x4000,
    ImageTarget_3DS       = 0x5000,
    ImageTarget_PSVita    = 0x6000,
    ImageTarget_WiiU      = 0x7000,
    ImageTarget_Adreno    = 0x8000,
    ImageTarget_DX11      = 0x9000,
    ImageTarget_Orbis     = 0xA000,
    ImageTarget_Mask      = 0xF000
};
enum ImageStorage
{
    ImageStorage_Linear   = 0,
    ImageStorage_Swizzle  = 0x10000,
    ImageStorage_Tile     = 0x20000,
    ImageStorage_Mask     = 0x30000
};
}}
namespace Scaleform {
namespace GFx {
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class StateBag : public FileTypeConstants
{
protected:
    virtual StateBag* GetStateBagImpl() const ;
};
class Loader : public StateBag
{
public:
    enum LoadConstants
    {
        LoadAll             = 0x00000000,
        LoadWaitCompletion  = 0x00000001,
        LoadWaitFrame1      = 0x00000002,
        LoadOrdered         = 0x00000010,
        LoadOnThread        = 0x00000040,
        LoadKeepBindData    = 0x00000080,
        LoadImageFiles      = 0x00010000,
        LoadDisableSWF      = 0x00080000,
        LoadDisableImports  = 0x00100000,
        LoadQuietOpen       = 0x00200000,
        LoadDebugHeap       = 0x10000000
    };
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
};
}}
namespace Scaleform { namespace GFx {
class Task : public RefCountBase<Task, Stat_Default_Mem>
{
};
}}
namespace Scaleform {
namespace GFx {
struct MovieHeaderData
{
};
class StateBagImpl : public RefCountBase<StateBagImpl, Stat_Default_Mem>,
    public StateBag,
    public LogBase<StateBagImpl>
{
protected:
    Ptr<StateBagImpl> pDelegate;
    struct StatePtr
    {
    };
    struct StatePtrHashOp
    {
    };
    typedef HashSet<StatePtr, StatePtrHashOp> StateHash;
    StateHash       States;
    mutable Lock   StateLock;
public:
    StateBagImpl(StateBagImpl *pdelegate);
};
class LoaderTask : public Task
{
};
class LoaderImpl : public RefCountBase<LoaderImpl, Stat_Default_Mem>, public StateBag, public LogBase<LoaderImpl>
{
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
}
    using ContextImpl::Context;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry
{
};
class Context
{
};
}}}
namespace Scaleform {
namespace GFx {
class MovieDef : public Resource, public StateBag
{
};
}}
namespace Scaleform {
namespace Render
{
    class ShapeMeshProvider;
}
namespace GFx {
class DataAllocator
{
    struct Block
    {
    };
    UByte*          pCurrent;
    UPInt           BytesLeft;
    Block*          pAllocations;
    MemoryHeap*     pHeap;
};
class LoadUpdateSync : public RefCountBase<LoadUpdateSync, StatMD_Other_Mem>
{
};
class MovieDataDef : public GFx::TimelineDef, public ResourceReport
{
public:
    ResourceKey         mResourceKey;
    enum MovieDataType
    {
        MT_Empty,
        MT_Flash,
        MT_Image
    };
    MovieDataType       MovieType;
    class LoadTaskDataBase : public RefCountBase<LoadTaskDataBase, StatMD_Other_Mem>
    {
    protected:
        DataAllocator        TagMemAllocator;
        class PathAllocator* pPathAllocator;
    };
    class LoadTaskData : public LoadTaskDataBase
    {
        MemoryHeap*         pHeap;
        Ptr<MemoryHeap>     pImageHeap;
        StringLH            FileURL;
    public:
        const char* GetFileURL() const                  { return FileURL.ToCStr(); }
    };
    Ptr<LoadTaskData>  pData;
    const char*         GetFileURL() const          { return pData->GetFileURL(); }
};
class  MovieDefBindStates : public RefCountBase<MovieDefBindStates, Stat_Default_Mem>
{
};
class MovieDefImpl : public MovieDef
{
public:
    Ptr<StateBagImpl>       pStateBag;
    Ptr<LoaderImpl>         pLoaderImpl;
    Ptr<MovieDefBindStates> pBindStates;
    class BindTaskData : public RefCountBase<BindTaskData, Stat_Default_Mem>
    {
        MemoryHeap*                 pHeap;
        Ptr<MovieDataDef>           pDataDef;
        MovieDefImpl*               pDefImpl_Unsafe;
        unsigned                    LoadFlags;
	    GFx::ResourceBinding        ResourceBinding;
        ArrayLH<Ptr<MovieDefImpl>, StatMD_Other_Mem>    ImportSourceMovies;
        Lock                                            ImportSourceLock;
        ArrayLH<Ptr<MovieDefImpl>, StatMD_Other_Mem>    ResourceImports;
        HashLH<Render::ShapeMeshProvider*, Ptr<Render::ShapeMeshProvider> > BoundShapeMeshProviders;
        unsigned           BindState;
        Ptr<LoadUpdateSync>         pBindUpdate;
        unsigned           BindingFrame;
        UInt32             BytesLoaded;
        bool               BindingCanceled;
    public:
        BindTaskData(MemoryHeap *pheap,
                     MovieDataDef *pdataDef,
                     MovieDefImpl *pdefImpl,
                     unsigned loadFlags, bool fullyLoaded);
    };
    Ptr<BindTaskData>  pBindData;
    MovieDefImpl(MovieDataDef* pdataDef,
                    MovieDefBindStates* pstates,
                    LoaderImpl* ploaderImpl,
                    unsigned loadConstantFlags,
                    StateBagImpl *pdelegateState = 0,
                    MemoryHeap* pargHeap = 0,
                    bool fullyLoaded = 0,
                    UPInt memoryArena = 0);
};
}}
namespace Scaleform { namespace GFx {
MovieDefImpl::MovieDefImpl(MovieDataDef* pdataDef,
                           MovieDefBindStates* pstates,
                           LoaderImpl* ploaderImpl,
                           unsigned loadConstantFlags,
                           StateBagImpl *pdelegateState,
                           MemoryHeap* pargHeap,
                           bool fullyLoaded,
                           UPInt memoryArena)
{
    MemoryHeap*  pheap = pargHeap;
    if (!pheap)
    {
        String heapName("MovieDef  \"", GetShortFilename(pdataDef->GetFileURL()), "\"");
        unsigned    heapFlags = (loadConstantFlags & Loader::LoadDebugHeap) ?
                            MemoryHeap::Heap_UserDebug : 0;
        MemoryHeap::HeapDesc desc(heapFlags, 16, 4*1024, 4*1024);
        desc.HeapId = HeapId_MovieDef;
        desc.Arena  = memoryArena;
        pheap = Memory::GetGlobalHeap()->CreateHeap(heapName.ToCStr(), desc);
    }
    pBindData = *new(pheap) BindTaskData(pheap, pdataDef, this,
                                               loadConstantFlags, fullyLoaded);
    if (!pargHeap)
        pheap->ReleaseOnFree(pBindData.GetPtr());
    pLoaderImpl = ploaderImpl;
    pBindStates  = pstates;
    pStateBag = *new StateBagImpl(pdelegateState);
}
}}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_ctor

// @f4 0x1421f36e0  Scaleform/gfx/GFx_MovieDef.cpp:156
namespace ns_Scaleform_GFx_MovieDataDef_DefBindingData_dtor {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_MovieDef.cpp, MovieDataDef::DefBindingData::~DefBindingData
// src: PC_PDB_2019 0x1421f36e0
// Note: volatile is copied from the library's own declaration: Value (Kernel/SF_Atomic.h:733).

namespace Scaleform { class MemoryHeap; }
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

namespace Scaleform {

typedef size_t UPInt;

class MemoryHeap
{
public:
    virtual ~MemoryHeap() {}
    virtual void  Slot1() {}
    virtual void  Slot2() {}
    virtual void  Slot3() {}
    virtual void  Slot4() {}
    virtual void  Slot5() {}
    virtual void  Slot6() {}
    virtual void  Slot7() {}
    virtual void  Slot8() {}
    virtual void  Slot9() {}
    virtual void  Slot10() {}
    virtual void  Slot11() {}
    virtual void  Free(void* p);                    // +0x60
};

template<class T>
class AtomicPtr
{
public:
    T* volatile Value;
    inline AtomicPtr() { Value = 0; }
    inline T* Load_Acquire() const { return Value; }
    inline T* operator -> () const { return this->Load_Acquire(); }
    inline operator T* () const { return this->Load_Acquire(); }
    inline T* operator = (T* val) { Value = val; return val; }
};

class String
{
public:
    struct DataDesc
    {
        UPInt Size;
        long  RefCount;
        char  Data[1];
        void Release()
        {
            if (_InterlockedDecrement(&RefCount) == 0)
                Scaleform_Memory_pGlobalHeap->Free(this);
        }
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
        u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)3);
        return u.pData;
    }
    ~String() { GetData()->Release(); }
};

class StringLH : public String {};

class RefCountVImpl
{
public:
    virtual ~RefCountVImpl() {}
    void Release();
};

template<class T>
class Ptr
{
public:
    T* pObject;
    ~Ptr() { if (pObject) pObject->Release(); }
};

struct AllocatorLH_Symbol;

template<class T>
struct ArrayLH
{
    T*    Data;
    UPInt Size;
    UPInt Policy;
    ~ArrayLH()
    {
        DestructArray(Data, Size);
        Scaleform_Memory_pGlobalHeap->Free(Data);
    }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

namespace GFx {

class Font : public RefCountVImpl {};
struct ResourceId { unsigned Id; };

class ResourceData
{
public:
    class DataInterface
    {
    public:
        virtual ~DataInterface() { }
        virtual void AddRef(void* hdata) { }
        virtual void Release(void* hdata) { }
    };
protected:
    DataInterface* pInterface;
    void*          hData;
public:
    ~ResourceData()
    {
        if (pInterface)
            pInterface->Release(hData);
    }
};

struct FrameBindData;
class ImportData;

class ImportData
{
public:
    struct Symbol
    {
        String   SymbolName;
        int      CharacterId;
        unsigned BindIndex;
    };

    ArrayLH<Symbol> Imports;
    StringLH        SourceUrl;
    unsigned        Frame;
    unsigned        ImportIndex;
    AtomicPtr<ImportData> pNext;
};

struct ResourceDataNode
{
    ResourceData      Data;
    unsigned          BindIndex;
    AtomicPtr<ResourceDataNode> pNext;
};

struct FontDataUseNode
{
    ResourceId      Id;
    Ptr<Font>       pFontData;
    unsigned        BindIndex;
    AtomicPtr<FontDataUseNode> pNext;
};

struct FrameBindData
{
    unsigned            Frame;
    unsigned            BytesLoaded;
    unsigned            FontCount;
    unsigned            ImportCount;
    unsigned            ResourceCount;
    ImportData*         pImportData;
    FontDataUseNode*    pFontData;
    ResourceDataNode*   pResourceData;
    AtomicPtr<FrameBindData> pNextFrame;
};

class MovieDataDef
{
public:
    struct DefBindingData
    {
        AtomicPtr<FrameBindData>   pFrameData;
        FrameBindData*             pFrameDataLast;
        AtomicPtr<ImportData>      pImports;
        ImportData*                pImportsLast;
        AtomicPtr<FontDataUseNode> pFonts;
        FontDataUseNode*           pFontsLast;
        AtomicPtr<ResourceDataNode> pResourceNodes;
        ResourceDataNode*          pResourceNodesLast;

        ~DefBindingData();
    };
};

MovieDataDef::DefBindingData::~DefBindingData()
{
    // Destroy bind frames.
    FrameBindData* pframeData = pFrameData;
    pFrameData = 0;
    while (pframeData)
    {
        FrameBindData* pframeNext = pframeData->pNextFrame;
        pframeData = pframeNext;
    }

    // Destroy imports.
    while (pImports)
    {
        ImportData* pimport = pImports;
        pImports = pImports->pNext;
        pimport->~ImportData();
    }

    // Destroy bind data.
    while (pResourceNodes)
    {
        ResourceDataNode* pnode = pResourceNodes;
        pResourceNodes = pResourceNodes->pNext;
        pnode->~ResourceDataNode();
    }

    // Destroy fonts data nodes.
    while (pFonts)
    {
        FontDataUseNode* pnode = pFonts;
        pFonts = pFonts->pNext;
        pnode->~FontDataUseNode();
    }
}

}}
}   // namespace ns_Scaleform_GFx_MovieDataDef_DefBindingData_dtor

// @f4 0x1421f39f0  Scaleform/gfx/GFx_MovieDef.cpp:333
#pragma push_macro("SF_NOVTABLE")
namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_dtor {
#define SF_NOVTABLE __declspec(novtable)

// GFx::MovieDataDef::LoadTaskData vftable (no symbol-map name)
extern const void* const Scaleform_GFx_MovieDataDef_LoadTaskData_vftable[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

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
        virtual void Release();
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
    class RefCountImplCore
    {
    public:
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
    public:
        void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    };

    template <int Stat>
    class NewOverrideBase
    {
    public:
        void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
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

    template <class C>
    class AutoPtr
    {
    public:
        ~AutoPtr()
        {
            if (pObject)
            {
                if (Owner)
                {
                    Owner = false;
                    delete pObject;
                }
                pObject = 0;
            }
            Owner = false;
        }

        C* pObject;
        bool Owner;
    };

    class String
    {
    public:
        struct DataDesc
        {
            void Release()
            {
                if (_InterlockedDecrement(&RefCount) == 0)
                    Scaleform_Memory_pGlobalHeap->Free(this);
            }

            UPInt Size;
            volatile long RefCount;
        };

        struct NoCaseHashFunctor
        {
        };

        ~String() { GetData()->Release(); }
        DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(UPInt)3); }

        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
    };

    class StringLH : public String
    {
    };

    class Lock
    {
    public:
        ~Lock();
        void DoLock() const { ::EnterCriticalSection(&cs); }
        void Unlock() const { ::LeaveCriticalSection(&cs); }

        mutable CRITICAL_SECTION cs;
    };

    class LockSafe
    {
    public:
        class Locker
        {
        public:
            Locker(Lock* plock, bool doLock)
            {
                pLock = 0;
                if (doLock)
                {
                    pLock = plock;
                    pLock->DoLock();
                }
            }
            ~Locker()
            {
                if (pLock)
                    pLock->Unlock();
            }

            Lock* pLock;
        };
    };
    template <class T>
    struct ConstructorMov
    {
        static void DestructArray(T* prange, UPInt count);
    };

    template <class T, int SID>
    struct AllocatorLH
    {
        static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    };

    template <class T, int SID>
    struct AllocatorLH_Mov
    {
        static void DestructArray(T* prange, UPInt count) { ConstructorMov<T>::DestructArray(prange, count); }
        static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    };

    template <class T, int SID>
    class ArrayLH
    {
    public:
        ~ArrayLH() { AllocatorLH<T, SID>::Free(Data); }

        T* Data;
        UPInt Size;
        UPInt Capacity;
    };

    template <class T, int SID>
    class ArrayLH_Mov : public NewOverrideBase<SID>
    {
    public:
        ~ArrayLH_Mov()
        {
            AllocatorLH_Mov<T, SID>::DestructArray(Data, Size);
            AllocatorLH_Mov<T, SID>::Free(Data);
        }

        T* Data;
        UPInt Size;
        UPInt Capacity;
    };

    template <class C, class HashF>
    struct StringLH_HashNode
    {
        struct NodeHashF
        {
        };
        struct NodeAltHashF
        {
        };

        StringLH First;
        C Second;
    };

    template <class C>
    class FixedSizeHash
    {
    };

    template <class C, class U, class HashF>
    struct HashNode
    {
        struct NodeHashF
        {
        };
        struct NodeAltHashF
        {
        };

        C First;
        U Second;
    };

    template <class C, class HashF>
    class HashsetCachedNodeEntry
    {
    public:
        SPInt NextInChain;
        UPInt HashValue;
        C Value;
    };

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    class HashSetBase
    {
    public:
        ~HashSetBase();

        void* pTable;
    };

    namespace GFx
    {
        class ResourceId
        {
        public:
            unsigned Id;
        };

        class Resource
        {
        public:
            void Release();
        };

        class ResourceHandle
        {
        public:
            enum HandleType
            {
                RH_Pointer,
                RH_Index
            };

            ~ResourceHandle()
            {
                if (HType == RH_Pointer && pResource)
                    pResource->Release();
            }

            HandleType HType;
            union
            {
                Resource* pResource;
                unsigned BindIndex;
            };
        };

        // HashUncachedLH<ResourceId, ResourceHandle, FixedSizeHash<ResourceId> > (inlined clear)
        class ResourceHash
        {
        public:
            struct Entry
            {
                bool IsEmpty() const { return NextInChain == -2; }
                void Free()
                {
                    Value.~ResourceHandle();
                    NextInChain = -2;
                }

                SPInt NextInChain;
                ResourceId Key;
                ResourceHandle Value;
            };

            struct TableType
            {
                UPInt EntryCount;
                UPInt SizeMask;
            };

            ~ResourceHash() { Clear(); }
            void Clear()
            {
                if (pTable)
                {
                    for (UPInt i = 0, n = pTable->SizeMask; i <= n; i++)
                    {
                        Entry* e = &E(i);
                        if (!e->IsEmpty())
                            e->Free();
                    }
                    AllocatorLH<ResourceId, 2>::Free(pTable);
                    pTable = 0;
                }
            }
            Entry& E(UPInt index) { return *(((Entry*)(pTable + 1)) + index); }

            TableType* pTable;
        };

        typedef StringLH_HashNode<unsigned int, String::NoCaseHashFunctor> NamedFrameNode;
        typedef HashSetBase<NamedFrameNode, NamedFrameNode::NodeHashF, NamedFrameNode::NodeAltHashF, AllocatorLH<unsigned int, 2>,
                            HashsetCachedNodeEntry<NamedFrameNode, NamedFrameNode::NodeHashF> >
            NamedFrameHash;
        typedef StringLH_HashNode<ResourceHandle, String::NoCaseHashFunctor> ExportNode;
        typedef HashSetBase<ExportNode, ExportNode::NodeHashF, ExportNode::NodeAltHashF, AllocatorLH<ResourceHandle, 2>,
                            HashsetCachedNodeEntry<ExportNode, ExportNode::NodeHashF> >
            ExportHash;
        typedef HashNode<ResourceId, StringLH, FixedSizeHash<ResourceId> > InvExportNode;
        typedef HashSetBase<InvExportNode, InvExportNode::NodeHashF, InvExportNode::NodeAltHashF, AllocatorLH<ResourceId, 2>,
                            HashsetCachedNodeEntry<InvExportNode, InvExportNode::NodeHashF> >
            InvExportHash;

        class PathAllocator : public NewOverrideBase<258>
        {
        public:
            ~PathAllocator();

            void* pFirstPage;
            void* pLastPage;
            unsigned short FreeBytes;
            unsigned short DefaultPageSize;
        };

        class DataAllocator
        {
        public:
            ~DataAllocator()
            {
                while (pAllocations)
                {
                    void* pnext = *reinterpret_cast<void**>(pAllocations);
                    Scaleform_Memory_pGlobalHeap->Free(pAllocations);
                    pAllocations = pnext;
                }
            }

            unsigned char* pCurrent;
            UPInt BytesLeft;
            void* pAllocations;
            MemoryHeap* pHeap;
        };

        class MovieHeaderData
        {
        public:
            struct ExporterInfoImpl
            {
                ~ExporterInfoImpl()
                {
                    if (pCodeOffsets)
                        Scaleform_Memory_pGlobalHeap->Free(pCodeOffsets);
                }

                StringLH Prefix;
                StringLH SWFName;
                unsigned* pCodeOffsets;
                UPInt CodeOffsetsSize;
                UPInt CodeOffsetsCap;
            };

            char Data[0x50];
            ExporterInfoImpl mExporterInfo;
            char Pad[8];
        };

        class MovieDef;
        class LoadUpdateSync : public RefCountBase<LoadUpdateSync, 264>
        {
        };

        class TimelineDef
        {
        public:
            class Frame
            {
            public:
                void DestroyTags();

                void* pTagPtrList;
                UPInt TagCount;
            };
        };

        class MovieDataDef
        {
        public:
            enum MovieLoadState
            {
                LS_Uninitialized,
                LS_LoadingFrames,
                LS_LoadFinished,
                LS_LoadCanceled,
                LS_LoadError
            };

            struct DefBindingData
            {
                ~DefBindingData();

                void* Data[8];
            };

            struct SceneInfo;

            class SF_NOVTABLE LoadTaskDataBase : public RefCountBase<LoadTaskDataBase, 2>
            {
            public:
                DataAllocator TagMemAllocator;
                PathAllocator* pPathAllocator;
            };

            class SF_NOVTABLE LoadTaskData : public LoadTaskDataBase
            {
            public:
                class ResourceLocker
                {
                public:
                    ResourceLocker(const LoadTaskData* ptaskData)
                    {
                        pTaskData = 0;
                        if (ptaskData->LoadState < LS_LoadFinished)
                        {
                            pTaskData = ptaskData;
                            pTaskData->ResourceLock.DoLock();
                        }
                    }
                    ~ResourceLocker()
                    {
                        if (pTaskData)
                            pTaskData->ResourceLock.Unlock();
                    }

                    const LoadTaskData* pTaskData;
                };

                ~LoadTaskData();

                MemoryHeap* pHeap;
                Ptr<MemoryHeap> pImageHeap;
                StringLH FileURL;
                MovieHeaderData Header;
                unsigned FileAttributes;
                unsigned char* pMetadata;
                unsigned MetadataSize;
                MovieLoadState LoadState;
                unsigned LoadingFrame;
                volatile bool LoadingCanceled;
                unsigned TagCount;
                Ptr<LoadUpdateSync> pFrameUpdate;
                DefBindingData BindData;
                unsigned ResIndexCounter;
                Lock ResourceLock;
                Ptr<Resource> pExtMovieDef;
                ResourceHash Resources;
                ExportHash Exports;
                InvExportHash InvExports;
                Lock PlaylistLock;
                ArrayLH<TimelineDef::Frame, 2> Playlist;
                ArrayLH<TimelineDef::Frame, 2> InitActionList;
                int InitActionsCnt;
                NamedFrameHash NamedFrames;
                ResourceId GradientIdGenerator;
                unsigned long SwdHandle;
                AutoPtr<ArrayLH_Mov<SceneInfo, 2> > Scenes;
            };
        };

        // src: PC_PDB_2019 0x1421f39f0
        MovieDataDef::LoadTaskData::~LoadTaskData()
        {
            *reinterpret_cast<const void* const**>(this) = Scaleform_GFx_MovieDataDef_LoadTaskData_vftable;

            {
                ResourceLocker lock(this);

                for (unsigned i = 0; i < Playlist.Size; i++)
                    Playlist.Data[i].DestroyTags();
                for (unsigned i = 0; i < InitActionList.Size; i++)
                    InitActionList.Data[i].DestroyTags();

                if (pPathAllocator)
                    delete pPathAllocator;
                if (pMetadata)
                {
                    Scaleform_Memory_pGlobalHeap->Free(pMetadata);
                    pMetadata = 0;
                }

            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_dtor
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x1421f6700  Scaleform/gfx/GFx_MovieDef.cpp:2222
namespace ns_Scaleform_GFx_MovieDefImpl_BindTaskData_AddShapeMeshProvider {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_MovieDef.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421f6700
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef long                SInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
class Lock
{
    CRITICAL_SECTION cs;
public:
    inline void DoLock()    { ::EnterCriticalSection(&cs); }
    inline void Unlock()    { ::LeaveCriticalSection(&cs); }
public:
    class Locker
    {
    public:
        Lock *pLock;
        inline Locker(Lock *plock)
        { pLock = plock; pLock->DoLock(); }
        inline ~Locker()
        { pLock->Unlock();  }
    };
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
};
}
namespace Scaleform {
struct AllocInfo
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
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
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
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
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
class RefCountWeakSupportImpl : public RefCountNTSImpl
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
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
};
}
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
namespace Scaleform { namespace GFx {
enum StatMovieData
{
    StatMD_Default = StatGroup_GFxMovieData,
    StatMD_Mem,
      StatMD_CharDefs_Mem,
      StatMD_ShapeData_Mem,
      StatMD_Tags_Mem,
      StatMD_Fonts_Mem,
      StatMD_Images_Mem,
      StatMD_ASBinaryData_Mem,
      StatMD_Other_Mem,
    StatMD_Time,
      StatMD_Load_Tks,
      StatMD_Bind_Tks
};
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
namespace Scaleform {
class String
{
};
}
namespace Scaleform {
template<class C>
class FixedSizeHash
{
};
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
public:
    template<class CRef>
    void Set(void* pmemAddr, const CRef& key);
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> BaseType;
    template<class CRef>
    void Set(const CRef& key)
    {
        BaseType::Set(this, key);
    }
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
    struct NodeRef
    {
        const C*   pFirst;
        const U*   pSecond;
        NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) { }
    };
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};
template<class C, class HashF>
class HashsetNodeEntry
{
};
template<class C, class HashF>
class HashsetCachedNodeEntry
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
public:
    Container   mHash;
public:
    inline void    Set(const C& key, const U& value)
    {
        typename HashNode::NodeRef e(key, value);
        mHash.Set(e);
    }
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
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
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
}}
namespace Scaleform { namespace GFx {
class FileTypeConstants
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
};
class ResourceReport
{
};
}}
namespace Scaleform {
namespace GFx {
class CharacterDef : public Resource
{
};
class TimelineDef : public CharacterDef
{
};
}}
namespace Scaleform { namespace GFx {
struct ResourceBindData
{
};
class ResourceBinding
{
    friend class MovieDefImpl;
private:
    MemoryHeap*                     pHeap;
    unsigned               ResourceCount;
    ResourceBindData* pResources;
    mutable Lock                    ResourceLock;
    bool                   Frozen;
    union {
        Resource*                   pOwnerDefRes;
        MovieDefImpl*               pOwnerDefImpl;
    };
};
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
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
}
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry
{
};
}}}
namespace Scaleform { namespace Render {
class MeshProvider
{
public:
    virtual ~MeshProvider() ;
    virtual void    AddRef() ;
    virtual void    Release() ;
};
class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, Stat_Default_Mem>,
    public MeshProvider
{
};
}}
namespace Scaleform {
namespace GFx {
class MovieDef : public Resource, public StateBag
{
};
}}
namespace Scaleform {
namespace Render
{
    class ShapeMeshProvider;
}
namespace GFx {
class MovieDataDef : public GFx::TimelineDef, public ResourceReport
{
};
class MovieDefImpl : public MovieDef
{
public:
    class BindTaskData : public RefCountBase<BindTaskData, Stat_Default_Mem>
    {
        MemoryHeap*                 pHeap;
        Ptr<MovieDataDef>           pDataDef;
        MovieDefImpl*               pDefImpl_Unsafe;
        unsigned                    LoadFlags;
	    GFx::ResourceBinding        ResourceBinding;
        ArrayLH<Ptr<MovieDefImpl>, StatMD_Other_Mem>    ImportSourceMovies;
        Lock                                            ImportSourceLock;
        ArrayLH<Ptr<MovieDefImpl>, StatMD_Other_Mem>    ResourceImports;
        HashLH<Render::ShapeMeshProvider*, Ptr<Render::ShapeMeshProvider> > BoundShapeMeshProviders;
    public:
        void                AddShapeMeshProvider(Render::ShapeMeshProvider* defMeshProv,
                                                 Render::ShapeMeshProvider* resolvedMeshProv);
    };
};
}}
namespace Scaleform { namespace Render {
class MeshProvider_KeySupport : public MeshProvider_RCImpl
{
};
}}
namespace Scaleform { namespace Render {
class ShapeMeshProvider : public MeshProvider_KeySupport
{
};
}}
namespace Scaleform { namespace GFx {
void MovieDefImpl::BindTaskData::AddShapeMeshProvider(Render::ShapeMeshProvider* defMeshProv,
                                                      Render::ShapeMeshProvider* resolvedMeshProv)
{
    Lock::Locker loc(&ImportSourceLock);
    BoundShapeMeshProviders.Set(defMeshProv, resolvedMeshProv);
}
}}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_BindTaskData_AddShapeMeshProvider

// @f4 0x1421f6b40  Scaleform/gfx/GFx_MovieDef.cpp:1304
namespace ns_Scaleform_GFx_MovieBindProcess_BindNextFrame {
// src: PC_PDB_2019 0x1421f6b40 (function name, local names loadStack, loc, bd, fonts and rbd)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
struct AllocInfo;
class SysAllocPaged;

// src: PDB 1.10.155 (struct, the intrusive list node base of the heap; its two link unions are one gap)
template <class Owner>
struct ListNode
{
    unsigned char unknown000[0x10];
};

// src: PDB 1.10.155 (class, base and its slots up to Free)
class MemoryHeap : public ListNode<MemoryHeap>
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
    virtual void* Alloc(size_t, const AllocInfo* = 0) = 0;
    virtual void* Alloc(size_t, size_t, const AllocInfo* = 0) = 0;
    virtual void* Realloc(void*, size_t) = 0;
    virtual void Free(void*) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155; no map name)

// src: PDB 1.10.155 (GetGlobalHeap, Alloc, Free)
class Memory
{
public:
    static MemoryHeap* GetGlobalHeap() { return Scaleform_Memory_pGlobalHeap; }
    static void* Alloc(size_t amount) { return Scaleform_Memory_pGlobalHeap->Alloc(amount); }
    static void Free(void* block) { Scaleform_Memory_pGlobalHeap->Free(block); }
};

// src: PDB 1.10.155 (class template, the new and delete operators in the global heap)
template <int Tag>
class NewOverrideBase
{
public:
    static void* operator new(size_t amount) { return Memory::Alloc(amount); }
    static void operator delete(void* block) { Memory::Free(block); }
};

// src: PDB 1.10.155 (class, GetGlobalLog)
class Log
{
public:
    // Log::GetGlobalLog (src: PDB 1.10.155): the shared map has no name at this address.
    static Log* GetGlobalLog();
};

// src: PDB 1.10.155 (class template, member pObject, the constructors, the destructor, the comparison, the assignments, the accessors); the library declares every member forced inline
template <class Elem>
class Ptr
{
protected:
    Elem* pObject;

public:
    __forceinline Ptr() : pObject(0) {}
    __forceinline Ptr(Elem& target) : pObject(&target) {}
    __forceinline Ptr(Elem* target)
    {
        if (target)
            target->AddRef();
        pObject = target;
    }
    __forceinline ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }
    __forceinline bool operator==(const Ptr& peer) const { return pObject == peer.pObject; }
    __forceinline const Ptr<Elem>& operator=(const Ptr<Elem>& from)
    {
        if (from)
            from->AddRef();
        if (pObject)
            pObject->Release();
        pObject = from;
        return *this;
    }
    __forceinline const Ptr<Elem>& operator=(Elem* from)
    {
        if (from)
            from->AddRef();
        if (pObject)
            pObject->Release();
        pObject = from;
        return *this;
    }
    __forceinline Elem* GetPtr() const { return pObject; }
    __forceinline Elem* operator->() const { return pObject; }
    __forceinline operator Elem*() const { return pObject; }
};

// src: PDB 1.10.155 (struct, member Capacity, the constructor, GetCapacity)
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    size_t GetCapacity() const { return Capacity; }

    size_t Capacity;
};

// src: PDB 1.10.155 (class template, the global-heap array allocator and its Free)
template <int StatTag>
class AllocatorBaseGH
{
public:
    // an empty array has no storage to give back
    static void Free(void* block)
    {
        if (block)
            Memory::Free(block);
    }
};

// src: PDB 1.10.155 (class template, the local-heap array allocator)
template <int StatTag>
class AllocatorBaseLH
{
};

// src: PDB 1.10.155 (class template, the copy into place and the destruction of movable elements, last to first)
template <class Elem>
class ConstructorMov
{
public:
    static void Construct(void* place, const Elem& from)
    {
        ::new (place) Elem(from);
    }
    static void DestructArray(Elem* last, size_t number)
    {
        last += number - 1;
        for (size_t done = 0; done < number; ++done, --last)
            last->~Elem();
    }
};

// src: PDB 1.10.155 (struct template, bases)
template <class Elem, int StatTag>
struct AllocatorGH : AllocatorBaseGH<StatTag>, ConstructorMov<Elem>
{
};

// src: PDB 1.10.155 (struct template, bases)
template <class Elem, int StatTag>
struct AllocatorLH : AllocatorBaseLH<StatTag>, ConstructorMov<Elem>
{
};

// src: PDB 1.10.155 (struct template, members Data, Size and Policy, the constructor, the destructor, Reserve, ResizeNoConstruct)
template <class Elem, class AllocType, class PolicyType>
struct ArrayDataBase
{
    ArrayDataBase() : Data(0), Size(0) {}
    ~ArrayDataBase()
    {
        AllocType::DestructArray(Data, Size);
        AllocType::Free(Data);
    }

    void Reserve(const void*, unsigned __int64);

    void ResizeNoConstruct(const void* owner, unsigned __int64 wanted)
    {
        unsigned __int64 before = Size;

        if (wanted < before)
        {
            AllocType::DestructArray(Data + wanted, before - wanted);
            if (wanted < (Policy.GetCapacity() >> 1))
            {
                Reserve(owner, wanted);
            }
        }
        else if (wanted > Policy.GetCapacity())
        {
            Reserve(owner, wanted + (wanted >> 2));
        }
        Size = wanted;
    }

    Elem* Data;
    size_t Size;
    PolicyType Policy;
};

// src: PDB 1.10.155 (struct template, base, the constructor, PushBack)
template <class Elem, class AllocType, class PolicyType>
struct ArrayData : ArrayDataBase<Elem, AllocType, PolicyType>
{
    typedef Elem Item;

    ArrayData() : ArrayDataBase<Elem, AllocType, PolicyType>() {}

    void PushBack(const Elem& item)
    {
        this->ResizeNoConstruct(this, this->Size + 1);
        AllocType::Construct(this->Data + this->Size - 1, item);
    }
};

// src: PDB 1.10.155 (class template, member Data, the constructor, GetSize, the element access, PushBack)
template <class DataType>
class ArrayBase
{
public:
    ArrayBase() : Data() {}

    size_t GetSize() const { return Data.Size; }
    const typename DataType::Item& operator[](size_t at) const { return Data.Data[at]; }
    void PushBack(const typename DataType::Item& item) { Data.PushBack(item); }

protected:
    DataType Data;
};

// src: PDB 1.10.155 (class template, base, the constructor)
template <class Elem, int StatTag = 2, class Policy = ArrayDefaultPolicy>
class Array : public ArrayBase<ArrayData<Elem, AllocatorGH<Elem, StatTag>, Policy> >
{
public:
    Array() : ArrayBase<ArrayData<Elem, AllocatorGH<Elem, StatTag>, Policy> >() {}
};

// src: PDB 1.10.155 (class template, base)
template <class Elem, int StatTag = 2, class Policy = ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<Elem, AllocatorLH<Elem, StatTag>, Policy> >
{
};

// src: PDB 1.10.155 (class, the thread-safe reference count with its virtual destructor)
class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();

protected:
    volatile int RefCount;
};

// src: PDB 1.10.155 (class, base, AddRef and Release, both out of line)
class RefCountImpl : public RefCountImplCore
{
public:
    void AddRef();
    void Release();
};

// src: PDB 1.10.155 (class template, base)
template <class ParentT, int StatTag>
class RefCountBaseStatImpl : public ParentT
{
};

// src: PDB 1.10.155 (class template, bases)
template <class Owner, int StatTag>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatTag>
{
};

// src: PDB 1.10.155 (struct, the base of the raw atomic operations)
struct AtomicOpsRawBase
{
};

// src: PDB 1.10.155 (struct, base, the four-byte exchange-add)
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    static long ExchangeAdd_NoSync(volatile long* target, long amount) { return _InterlockedExchangeAdd(target, amount); }
};

// src: PDB 1.10.155 (struct template, base)
template <class Ops4>
struct AtomicOpsRaw_DefImpl : public Ops4
{
};

// src: PDB 1.10.155 (struct template, the raw operations by size)
template <int Bytes>
struct AtomicOpsRaw;

// src: PDB 1.10.155 (struct, base)
template <>
struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
{
};

// src: PDB 1.10.155 (class template, the exchange-add through the union of the value and the raw word, the releasing store, the acquiring load)
template <class Elem>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(Elem)> RawOps;
    union Overlay
    {
        Elem typed;
        long raw;
    };

public:
    static Elem ExchangeAdd_NoSync(volatile Elem* target, Elem amount)
    {
        Overlay cell;
        cell.typed = amount;
        cell.raw = RawOps::ExchangeAdd_NoSync(target, cell.raw);
        return cell.typed;
    }
    static void Store_Release(volatile Elem* target, Elem value) { *target = value; }
    static Elem Load_Acquire(const volatile Elem* source) { return *source; }
};

// src: PDB 1.10.155 (class, the data pointer with the heap-type bits, the data union, the data descriptor with its size and release; the constructors, Clear, AppendString and CompareNoCase are out of line)
class String
{
protected:
    struct DataDesc
    {
        size_t Size;
        volatile long RefCount;
        char Data[1];
        void Release()
        {
            if ((AtomicOps<long>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                Memory::Free(this);
        }
        // the size without the top flag bit
        size_t GetSize() const { return Size & ~(static_cast<size_t>(1) << 63); }
    };

    union
    {
        DataDesc* pData;
        unsigned __int64 HeapTypeBits;
    };

    // the data pointer without the heap-type bits, read and masked through the class's data union
    union DataDescUnion
    {
        DataDesc* pData;
        unsigned __int64 HeapTypeBits;
    };
    DataDesc* GetData() const
    {
        DataDescUnion bits;
        bits.pData = pData;
        bits.HeapTypeBits = bits.HeapTypeBits & ~static_cast<unsigned __int64>(3);
        return bits.pData;
    }

public:
    String(const char*);
    String(const String&);
    ~String() { GetData()->Release(); }
    const char* ToCStr() const { return GetData()->Data; }
    size_t GetSize() const { return GetData()->GetSize(); }
    void Clear();
    void AppendString(const char*, __int64 = -1);
    void operator+=(const char* text) { AppendString(text); }
    bool operator==(const char* text) const { return strcmp(GetData()->Data, text) == 0; }
    static int CompareNoCase(const char*, const char*);
};

// src: PDB 1.10.155 (class, base)
class StringLH : public String
{
};

// src: PDB 1.10.155 (class template, the atomic value, its acquiring load)
template <class Elem>
class AtomicValueBase
{
public:
    Elem Load_Acquire() const { return AtomicOps<Elem>::Load_Acquire(&Value); }

    volatile Elem Value;
};

// src: PDB 1.10.155 (class template, base)
template <class Elem>
class AtomicInt : public AtomicValueBase<Elem>
{
};

// src: PDB 1.10.155 (class template, base, the pointer access)
template <class Elem>
class AtomicPtr : public AtomicValueBase<Elem*>
{
public:
    Elem* operator->() const { return this->Load_Acquire(); }
    operator Elem*() const { return this->Load_Acquire(); }
};

class MutexImpl;
class WaitConditionImpl;

// src: PDB 1.10.155 (class, its bases and member pImpl as one gap, DoLock, Unlock, the scoped locker)
class Mutex
{
    unsigned char unknown000[0x28];

public:
    void DoLock();
    void Unlock();

    // src: PDB 1.10.155 (class, member pMutex, the constructor, the destructor)
    class Locker
    {
    public:
        Mutex* pMutex;
        Locker(Mutex* target)
        {
            pMutex = target;
            pMutex->DoLock();
        }
        ~Locker() { pMutex->Unlock(); }
    };
};

// src: PDB 1.10.155 (class, member pImpl, Wait, NotifyAll)
class WaitCondition
{
    WaitConditionImpl* pImpl;

public:
    bool Wait(Mutex*, unsigned int = 0xffffffff);
    void NotifyAll();
};

namespace Render
{
template <class Coord>
class Rect;
template <class Coord>
class Point;
class Font;
}

namespace GFx
{
class ImageCreator;
class ImageFileHandlerRegistry;
class ParseControl;
class TaskManager;
class ZlibSupportBase;
class ASSupport;
class ResourceWeakLib;
class FileOpener;
class URLBuilder;
class FontPackParams;
class FontCompactorParams;
class ImagePackParamsBase;
class ResourceKey;
class ResourceLibBase;
class DisplayContext;
class DisplayObjectBase;
class MovieDefImpl;
class LoaderImpl;
class StateBagImpl;
class TempBindData;
class LoadStates;
class MovieBindProcess;

// src: PDB 1.10.155 (class template, the virtual destructor, LogError and LogWarning)
template <class Owner>
class LogBase
{
public:
    virtual ~LogBase();
    void LogError(const char*, ...) const;
    void LogWarning(const char*, ...) const;
};

// src: PDB 1.10.155 (class, the empty base of the file type constants)
class FileTypeConstants
{
};

// src: PDB 1.10.155 (class, base, the font library's state type, member SType)
class State : public RefCountBase<State, 2>
{
public:
    enum StateType
    {
        State_FontLib = 20
    };

protected:
    StateType SType;
};

class FontLib;

// src: PDB 1.10.155 (class, base, the first virtual slots, GetDefaultFontLibName, GetFontLib)
class StateBag : public FileTypeConstants
{
public:
    virtual StateBag* GetStateBagImpl() const;
    virtual ~StateBag();
    virtual void SetState(State::StateType, State*);
    virtual State* GetStateAddRef(State::StateType) const;

    inline Ptr<FontLib> GetFontLib() const;
    const char* GetDefaultFontLibName() const;
};

// src: PDB 1.10.155 (class, bases, member pLog, GetLog)
class LogState : public State, public LogBase<LogState>
{
    Ptr<Log> pLog;

public:
    Log* GetLog() const { return pLog ? pLog.GetPtr() : Log::GetGlobalLog(); }
};

// src: PDB 1.10.155 (class, base)
class FontLib : public State
{
};

// src: PDB 1.10.155 (StateBag::GetFontLib, defined after the font library's class)
inline Ptr<FontLib> StateBag::GetFontLib() const
{
    return *(FontLib*)GetStateAddRef(State::State_FontLib);
}

class ImportVisitor;

// src: PDB 1.10.155 (class, base, members pFileOpener, pURLBulider, pImageCreator, pImageFileHandlerRegistry, pImportVisitor, pFontPackParams, pFontCompactorParams and pImagePackParams)
class MovieDefBindStates : public RefCountBase<MovieDefBindStates, 2>
{
public:
    Ptr<FileOpener> pFileOpener;
    Ptr<URLBuilder> pURLBulider;
    Ptr<ImageCreator> pImageCreator;
    Ptr<ImageFileHandlerRegistry> pImageFileHandlerRegistry;
    Ptr<ImportVisitor> pImportVisitor;
    Ptr<FontPackParams> pFontPackParams;
    Ptr<FontCompactorParams> pFontCompactorParams;
    Ptr<ImagePackParamsBase> pImagePackParams;
};

// src: PDB 1.10.155 (class, base, the loader's constants)
class Loader : public StateBag
{
public:
    enum LoadConstants
    {
        LoadWaitCompletion = 1,
        LoadDisableImports = 0x100000
    };
};

// src: PDB 1.10.155 (class, base, the uses of a file, the location of a file)
class URLBuilder : public State
{
public:
    enum FileUse
    {
        File_Regular = 0,
        File_Import = 1
    };

    struct LocationInfo
    {
        FileUse Use;
        String FileName;
        String ParentPath;

        LocationInfo(FileUse kind, const String& name = "", const String& parent = "")
            : Use(kind), FileName(name), ParentPath(parent)
        {
        }
    };
};

// src: PDB 1.10.155 (class, the identifier of a resource)
class ResourceId
{
private:
    unsigned long Id;
};

class ResourceReport;

// src: PDB 1.10.155 (class, base, its friend ResourceWeakLib, the image type and the bitmap use, members RefCount and pLib, the first virtual slots, AddRef, Release, GetResourceType, GetResourceUse)
class Resource : public NewOverrideBase<2>
{
    friend class ResourceWeakLib;

public:
    enum ResourceType
    {
        RT_Image = 1
    };
    enum ResourceUse
    {
        Use_Bitmap = 1
    };

    virtual ~Resource();
    virtual ResourceKey GetKey();
    virtual unsigned int GetResourceTypeCode() const;
    virtual ResourceReport* GetResourceReport();

    void AddRef();
    void Release();

    // the type code's second byte
    ResourceType GetResourceType() const { return (ResourceType)((GetResourceTypeCode() & 0xff00) >> 8); }
    // the type code's low byte
    ResourceUse GetResourceUse() const { return (ResourceUse)(GetResourceTypeCode() & 0xff); }

private:
    AtomicInt<long> RefCount;
    ResourceLibBase* pLib;
};

// src: PDB 1.10.155 (class, base)
class ImageResource : public Resource
{
};

// src: PDB 1.10.155 (class, base, ResolveTextureGlyphs)
class FontResource : public Resource
{
public:
    void ResolveTextureGlyphs();
};

// src: PDB 1.10.155 (class, base, the definition type, the identifier, its virtual slots)
class CharacterDef : public Resource
{
    ResourceId Id;

public:
    enum CharacterDefType
    {
        Unknown = 0
    };

    virtual CharacterDefType GetType() const;
    virtual void Display(DisplayContext&, DisplayObjectBase*);
    virtual bool DefPointTestLocal(const Render::Point<float>&, bool, const DisplayObjectBase*) const;
    virtual Render::Rect<float> GetBoundsLocal(float) const;
    virtual Render::Rect<float> GetRectBoundsLocal(float) const;
};

// src: PDB 1.10.155 (class, base, GetVersion and GetFrameCount)
class TimelineDef : public CharacterDef
{
public:
    virtual unsigned int GetVersion() const;
    virtual unsigned int GetFrameCount() const;
};

// src: PDB 1.10.155 (class, vfptr)
class ResourceReport
{
public:
    virtual void unknown000();
};

// src: PDB 1.10.155 (class, bases, the import visitor interface, the ActionScript 3 attribute, the pure virtual slots up to GetFileAttributes)
class MovieDef : public Resource, public StateBag
{
public:
    // src: PDB 1.10.155 (struct, the virtual destructor and Visit)
    struct ImportVisitor
    {
        virtual ~ImportVisitor() {}
        virtual void Visit(MovieDef*, MovieDef*, const char*) = 0;
    };

    enum FileAttrFlags
    {
        FileAttr_UseActionScript3 = 0x8
    };

    virtual unsigned int GetVersion() const = 0;
    virtual unsigned int GetLoadingFrame() const = 0;
    virtual float GetWidth() const = 0;
    virtual float GetHeight() const = 0;
    virtual unsigned int GetFrameCount() const = 0;
    virtual float GetFrameRate() const = 0;
    virtual Render::Rect<float> GetFrameRect() const = 0;
    virtual unsigned int GetSWFFlags() const = 0;
    virtual const char* GetFileURL() const = 0;
    virtual void WaitForLoadFinish(bool) const = 0;
    virtual void WaitForFrame(unsigned int) const = 0;
    virtual unsigned int GetFileAttributesA() const = 0;
};

// src: PDB 1.10.155 (class, bases, Visit)
class ImportVisitor : public State, public MovieDef::ImportVisitor, public FileTypeConstants
{
public:
    virtual void Visit(MovieDef*, MovieDef*, const char*) = 0;
};

// src: PDB 1.10.155 (class, base, the progress information, ProgressUpdate)
class ProgressHandler : public State
{
public:
    // src: PDB 1.10.155 (struct, members FileUrl, BytesLoaded, TotalBytes, FrameLoading and TotalFrames, the constructor)
    struct Info
    {
        String FileUrl;
        unsigned int BytesLoaded;
        unsigned int TotalBytes;
        unsigned int FrameLoading;
        unsigned int TotalFrames;

        Info(const String& url, unsigned int loaded, unsigned int total, unsigned int loading, unsigned int frames)
            : FileUrl(url), BytesLoaded(loaded), TotalBytes(total), FrameLoading(loading), TotalFrames(frames)
        {
        }
    };

    virtual void ProgressUpdate(const Info&) = 0;
};

class ResourceBinding;

// src: PDB 1.10.155 (struct, members pResource and pBinding, the constructor, the assignment)
struct ResourceBindData
{
    Ptr<Resource> pResource;
    ResourceBinding* pBinding;

    ResourceBindData()
    {
        pBinding = 0;
    }
    ResourceBindData& operator=(const ResourceBindData& from)
    {
        pResource = from.pResource;
        pBinding = from.pBinding;
        return *this;
    }
};

// src: PDB 1.10.155 (class, members pHeap, ResourceCount, pResources and Frozen with the lock as a gap, its friend MovieDefImpl, SetBindData, GetResourceData_Locked, GetResourceData)
class ResourceBinding
{
    friend class MovieDefImpl;

private:
    MemoryHeap* pHeap;
    volatile unsigned int ResourceCount;
    ResourceBindData* volatile pResources;
    unsigned char unknown018[0x28];
    volatile bool Frozen;
    unsigned char unknown048[0x8];

public:
    void SetBindData(unsigned int, const ResourceBindData&);
    void GetResourceData_Locked(ResourceBindData*, unsigned int) const;
    inline void GetResourceData(ResourceBindData* into, unsigned int slot) const
    {
        if (Frozen && (slot < ResourceCount))
            *into = pResources[slot];
        else
            GetResourceData_Locked(into, slot);
    }
};

// src: PDB 1.10.155 (class, the data interface with its slots up to CreateResource, members pInterface and hData, IsValid, CreateResource)
class ResourceData
{
public:
    class DataInterface
    {
    public:
        virtual ~DataInterface() {}
        virtual void AddRef(void*);
        virtual void Release(void*);
        virtual bool CreateResource(void*, ResourceBindData*, LoadStates*, MemoryHeap*) const = 0;
    };

protected:
    DataInterface* pInterface;
    void* hData;

public:
    bool IsValid() const { return pInterface != 0; }
    bool CreateResource(ResourceBindData* into, LoadStates* states, MemoryHeap* heap) const
    {
        return pInterface ? pInterface->CreateResource(hData, into, states, heap) : 0;
    }
};

// src: PDB 1.10.155 (class, the imported symbol, members Imports, SourceUrl, Frame, ImportIndex and pNext)
class ImportData
{
public:
    struct Symbol
    {
        String SymbolName;
        int CharacterId;
        unsigned int BindIndex;
    };

    ArrayLH<Symbol> Imports;
    StringLH SourceUrl;
    unsigned int Frame;
    unsigned int ImportIndex;
    AtomicPtr<ImportData> pNext;
};

// src: PDB 1.10.155 (struct, members Data, BindIndex and pNext)
struct ResourceDataNode
{
    ResourceData Data;
    unsigned int BindIndex;
    AtomicPtr<ResourceDataNode> pNext;
};

// src: PDB 1.10.155 (struct, members Id, pFontData, BindIndex and pNext)
struct FontDataUseNode
{
    ResourceId Id;
    Ptr<Render::Font> pFontData;
    unsigned int BindIndex;
    AtomicPtr<FontDataUseNode> pNext;
};

// src: PDB 1.10.155 (struct, members Frame, BytesLoaded, FontCount, ImportCount, ResourceCount, pImportData, pFontData, pResourceData and pNextFrame)
struct FrameBindData
{
    unsigned int Frame;
    unsigned int BytesLoaded;
    unsigned int FontCount;
    unsigned int ImportCount;
    unsigned int ResourceCount;
    ImportData* pImportData;
    FontDataUseNode* pFontData;
    ResourceDataNode* pResourceData;
    AtomicPtr<FrameBindData> pNextFrame;
};

// src: PDB 1.10.155 (class, base, members mMutex, WC and LoadFinished, GetMutex, UpdateNotify, WaitForNotify, NotifyLoadFinished)
class LoadUpdateSync : public RefCountBase<LoadUpdateSync, 264>
{
    Mutex mMutex;
    WaitCondition WC;
    bool LoadFinished;

public:
    Mutex& GetMutex() { return mMutex; }
    void UpdateNotify() { WC.NotifyAll(); }
    void WaitForNotify() { WC.Wait(&mMutex); }
    void NotifyLoadFinished()
    {
        Mutex::Locker guard(&mMutex);
        LoadFinished = true;
        WC.NotifyAll();
    }
};

// src: PDB 1.10.155 (struct, the file length; the rest of the header as one gap)
struct MovieHeaderData
{
    unsigned long FileLength;
    unsigned char unknown004[0x7c];
};

// src: PDB 1.10.155 (class, bases, the load states, the binding data, member pData, its load data, GetFileBytes, GetFileAttributes)
class MovieDataDef : public TimelineDef, public ResourceReport
{
public:
    enum MovieLoadState
    {
        LS_Uninitialized = 0,
        LS_LoadingFrames = 1,
        LS_LoadFinished = 2,
        LS_LoadCanceled = 3
    };

    // src: PDB 1.10.155 (struct, members pFrameData, pFrameDataLast, pImports, pImportsLast, pFonts, pFontsLast, pResourceNodes and pResourceNodesLast)
    struct DefBindingData
    {
        AtomicPtr<FrameBindData> pFrameData;
        FrameBindData* pFrameDataLast;
        AtomicPtr<ImportData> pImports;
        ImportData* pImportsLast;
        AtomicPtr<FontDataUseNode> pFonts;
        FontDataUseNode* pFontsLast;
        AtomicPtr<ResourceDataNode> pResourceNodes;
        ResourceDataNode* pResourceNodesLast;
    };

    // src: PDB 1.10.155 (class, base; its members as one gap)
    class LoadTaskDataBase : public RefCountBase<LoadTaskDataBase, 264>
    {
    protected:
        unsigned char unknown010[0x28];
    };
    // src: PDB 1.10.155 (class, base, members FileURL, Header, FileAttributes, LoadState, pFrameUpdate and BindData with gaps, its friends, the public GetFirstFrameBindData)
    class LoadTaskData : public LoadTaskDataBase
    {
        friend class MovieDataDef;
        friend class LoadProcess;
        friend class MovieDefImpl;
        friend class MovieBindProcess;

        unsigned char unknown038[0x10];
        StringLH FileURL;
        MovieHeaderData Header;
        unsigned int FileAttributes;
        unsigned char unknown0d4[0x10];
        MovieLoadState LoadState;
        unsigned char unknown0e8[0x10];
        Ptr<LoadUpdateSync> pFrameUpdate;
        DefBindingData BindData;
        unsigned char unknown140[0xd0];

    public:
        FrameBindData* GetFirstFrameBindData() const { return BindData.pFrameData; }
    };

    unsigned long GetFileBytes() const { return pData->Header.FileLength; }
    unsigned int GetFileAttributesA() const { return pData->FileAttributes; }

    unsigned char unknown028[0x18];
    Ptr<LoadTaskData> pData;
};

// src: PDB 1.10.155 (class, base, the bind states, members pStateBag, pLoaderImpl, pBindStates and pBindData, the binding data)
class MovieDefImpl : public MovieDef
{
public:
    enum BindStateType
    {
        BS_NotStarted = 0,
        BS_InProgress = 1,
        BS_Finished = 2,
        BS_Canceled = 3,
        BS_Error = 4,
        BS_StateMask = 0xf,
        BSF_Frame1Loaded = 0x100,
        BSF_LastFrameLoaded = 0x200
    };

    // src: PDB 1.10.155 (class, base, its friends, members pHeap, pDataDef, pDefImpl_Unsafe, LoadFlags, ResourceBinding, BindState, pBindUpdate, BindingFrame, BytesLoaded and BindingCanceled with the import tables as one gap, the accessors, GetMovieDefImplAddRef, SetBindState, ResolveImport, ResolveImportThroughFontLib)
    class BindTaskData : public RefCountBase<BindTaskData, 2>
    {
        friend class MovieDefImpl;
        friend class MovieBindProcess;

        MemoryHeap* pHeap;
        Ptr<MovieDataDef> pDataDef;
        MovieDefImpl* pDefImpl_Unsafe;
        unsigned int LoadFlags;
        GFx::ResourceBinding ResourceBinding;
        unsigned char unknown080[0x60];
        volatile unsigned int BindState;
        Ptr<LoadUpdateSync> pBindUpdate;
        volatile unsigned int BindingFrame;
        volatile unsigned long BytesLoaded;
        volatile bool BindingCanceled;

    public:
        MemoryHeap* GetBindDataHeap() const { return pHeap; }
        MovieDataDef* GetDataDef() const { return pDataDef; }
        MovieDefImpl* GetMovieDefImplAddRef();
        void SetBindState(unsigned int);
        unsigned int GetBindState() const { return BindState; }
        BindStateType GetBindStateType() const { return (BindStateType)(BindState & BS_StateMask); }
        unsigned int GetBindStateFlags() const { return BindState & ~BS_StateMask; }
        LoadUpdateSync* GetBindUpdateSync() const { return pBindUpdate; }
        void ResolveImport(ImportData*, MovieDefImpl*, LoadStates*, bool);
        bool ResolveImportThroughFontLib(ImportData*);
    };

    Ptr<StateBagImpl> pStateBag;
    Ptr<LoaderImpl> pLoaderImpl;
    Ptr<MovieDefBindStates> pBindStates;
    Ptr<BindTaskData> pBindData;
};

// src: PDB 1.10.155 (class, base, members pBindStates, pLog, pProgressHandler, pTaskManager, RelativePath and ThreadedLoading with gaps, CloneForImport and the accessors)
class LoadStates : public RefCountBase<LoadStates, 2>
{
public:
    Ptr<MovieDefBindStates> pBindStates;
    Ptr<LogState> pLog;
    Ptr<ParseControl> pParseControl;
    Ptr<ProgressHandler> pProgressHandler;
    Ptr<TaskManager> pTaskManager;
    unsigned char unknown038[0x30];
    String RelativePath;
    bool ThreadedLoading;
    unsigned char unknown078[0x18];

    LoadStates* CloneForImport() const;

    MovieDefBindStates* GetBindStates() const { return pBindStates.GetPtr(); }
    LogState* GetLogState() const { return pLog; }
    Log* GetLog() const { return pLog ? pLog->GetLog() : 0; }
    ProgressHandler* GetProgressHandler() const { return pProgressHandler; }
    FontPackParams* GetFontPackParams() const { return pBindStates->pFontPackParams; }
    const String& GetRelativePath() const { return RelativePath; }
    bool IsThreadedLoading() const { return ThreadedLoading || pTaskManager; }
};

// src: PDB 1.10.155 (class, bases, the load stack item, CreateMovie_LoadState)
class LoaderImpl : public RefCountBase<LoaderImpl, 2>, public StateBag, public LogBase<LoaderImpl>
{
public:
    // src: PDB 1.10.155 (struct, members pDefImpl and pNext, the constructor)
    struct LoadStackItem
    {
        LoadStackItem(MovieDefImpl* owner) : pDefImpl(owner), pNext(NULL) {}
        MovieDefImpl* pDefImpl;
        LoadStackItem* pNext;
    };

    static MovieDefImpl* CreateMovie_LoadState(LoadStates*, const URLBuilder::LocationInfo&, unsigned int, LoadStackItem* = 0,
                                               size_t = 0);
};

// src: PDB 1.10.155 (class, base, the virtual destructor and Execute; the task id and state as one gap)
class Task : public RefCountBase<Task, 2>
{
public:
    virtual ~Task();
    virtual void Execute() = 0;

protected:
    unsigned char unknown010[0x8];
};

// src: PDB 1.10.155 (class, base, member pLoadStates)
class LoaderTask : public Task
{
protected:
    Ptr<LoadStates> pLoadStates;
};

// src: PDB 1.10.155 (class, its virtual slots up to AddResource; its reference-count base is not written, the function never counts it)
class ImagePacker
{
public:
    virtual ~ImagePacker();
    virtual void SetBindData(MovieDefImpl::BindTaskData*) = 0;
    virtual void AddImageFromResource(ImageResource*, const char*) = 0;
    virtual void AddResource(ResourceDataNode*, ImageResource*) = 0;
};

// src: PDB 1.10.155 (class, base, members pFrameBindData, GlyphTextureIdGen, pImagePacker, pBindData, pDataDef, Stripped, pLoadStack and pTempBindData, BindNextFrame, the bind state accessors, GetNextFrameBindData, FinishBinding)
class MovieBindProcess : public LoaderTask
{
    FrameBindData* pFrameBindData;
    ResourceId GlyphTextureIdGen;
    Ptr<ImagePacker> pImagePacker;
    Ptr<MovieDefImpl::BindTaskData> pBindData;
    MovieDataDef* pDataDef;
    bool Stripped;
    LoaderImpl::LoadStackItem* pLoadStack;
    TempBindData* pTempBindData;

public:
    MovieDefImpl::BindStateType BindNextFrame();

    void SetBindState(unsigned int state)
    {
        if (pBindData)
            pBindData->SetBindState(state);
    }
    unsigned int GetBindState() const { return pBindData->GetBindState(); }
    MovieDefImpl::BindStateType GetBindStateType() const { return pBindData->GetBindStateType(); }
    unsigned int GetBindStateFlags() const { return pBindData->GetBindStateFlags(); }

    FrameBindData* GetNextFrameBindData()
    {
        if (pFrameBindData)
            return pFrameBindData->pNextFrame;
        return pDataDef->pData->GetFirstFrameBindData();
    }

    void FinishBinding();
};

void GFx_GenerateFontBitmaps(FontPackParams*, const Array<FontResource*, 2, ArrayDefaultPolicy>&, ImageCreator*, Log*, ResourceId*,
                             MemoryHeap*, bool);

// MatchFileNames (src: PDB 1.10.155): the shared map's only name at this address is a placeholder-kind name, not the
// function's own.
bool MatchFileNames(const String&, const String&);

// src: PC_PDB_2019 0x1421f6b40
MovieDefImpl::BindStateType MovieBindProcess::BindNextFrame()
{
    // after a cancel the bind data may already be gone
    if (!pBindData)
        return MovieDefImpl::BS_Canceled;

    MovieDefImpl::BindStateType first = GetBindStateType();

    if (first != MovieDefImpl::BS_InProgress)
    {
        if (first == MovieDefImpl::BS_NotStarted)
        {
            SetBindState(MovieDefImpl::BS_InProgress | GetBindStateFlags());
        }
        else
        {
            return first;
        }
    }

    // the next frame's data, waiting for the loader when it is not there yet
    FrameBindData* frame = GetNextFrameBindData();

    if (!frame)
    {
        MovieDataDef::LoadTaskData* loading = pDataDef->pData;

        Mutex::Locker guard(&loading->pFrameUpdate->GetMutex());
        frame = GetNextFrameBindData();
        while ((frame == 0) &&
               (loading->LoadState == MovieDataDef::LS_LoadingFrames) &&
               !pBindData->BindingCanceled)
        {
            loading->pFrameUpdate->WaitForNotify();
            frame = GetNextFrameBindData();
        }
        if (loading->LoadState == MovieDataDef::LS_LoadCanceled)
            pBindData->BindingCanceled = true;
    }

    if (!frame || pBindData->BindingCanceled)
    {
        // a failed load ends the binding too
        FinishBinding();
        MovieDefImpl::BindStateType ending = pBindData->BindingCanceled ?
                        MovieDefImpl::BS_Canceled : MovieDefImpl::BS_Error;
        SetBindState(ending | GetBindStateFlags());
        Ptr<LoadUpdateSync> sync = pBindData->GetBindUpdateSync();
        pBindData = 0;
        sync->NotifyLoadFinished();
        return ending;
    }

    pFrameBindData = frame;

    LoadStates* states = pLoadStates;
    unsigned int flags = pBindData->LoadFlags;

    // the frame's imports
    if (!(flags & Loader::LoadDisableImports))
    {
        unsigned int index;
        ImportData* import = frame->pImportData;

        Ptr<FontLib> fontLib;
        Ptr<MovieDefImpl> self = *pBindData->GetMovieDefImplAddRef();
        if (self)
        {
            fontLib = self->GetFontLib();
        }

        for (index = 0; index < frame->ImportCount;
                        index++, import = import->pNext)
        {
            const String& url = import->SourceUrl;

            // the IME candidate list font, or a font library file, is taken from the font library
            if ((import->Imports.GetSize() > 0 && import->Imports[0].SymbolName == "$IMECandidateListFont") ||
                (fontLib && ((self && MatchFileNames(url, self->GetDefaultFontLibName())) ||
                             MatchFileNames(url, String("gfxfontlib.swf")))))
            {
                pBindData->ResolveImportThroughFontLib(import);
                continue;
            }

            MovieDefImpl* imported = 0;

            Ptr<LoadStates> importStates = *states->CloneForImport();
            unsigned int importFlags = flags | Loader::LoadWaitCompletion;

            // this file joins the load stack while its import loads
            LoaderImpl::LoadStackItem loadStack(pBindData->pDefImpl_Unsafe);
            if (!pLoadStack)
                pLoadStack = &loadStack;
            else
            {
                LoaderImpl::LoadStackItem* last = pLoadStack;
                while (last->pNext)
                    last = last->pNext;
                last->pNext = &loadStack;
            }

            // a stripped file tries the import's .gfx file first
            if (Stripped && (url.GetSize() > 4) &&
                    (String::CompareNoCase(url.ToCStr() +
                    (url.GetSize() - 4), ".swf") == 0))
            {
                URLBuilder::LocationInfo loc(URLBuilder::File_Import,
                                             url, states->GetRelativePath());
                loc.FileName.Clear();
                loc.FileName.AppendString(url.ToCStr(), url.GetSize() - 4);
                loc.FileName += ".gfx";

                imported = LoaderImpl::CreateMovie_LoadState(importStates,
                                                             loc, importFlags, pLoadStack);
            }

            if (!imported)
            {
                URLBuilder::LocationInfo loc(URLBuilder::File_Import,
                                             url, states->GetRelativePath());
                imported = LoaderImpl::CreateMovie_LoadState(importStates,
                                                             loc, importFlags, pLoadStack);
            }

            // and leaves it again
            if (pLoadStack == &loadStack)
                pLoadStack = NULL;
            else
            {
                LoaderImpl::LoadStackItem* last = pLoadStack;
                while (last->pNext)
                {
                    if (last->pNext == &loadStack)
                    {
                        last->pNext = last->pNext->pNext;
                        break;
                    }
                    last = last->pNext;
                }
            }

            // an import must use the same ActionScript version as this file
            if (imported &&
                ((imported->GetFileAttributesA() & MovieDef::FileAttr_UseActionScript3) !=
                 (pDataDef->GetFileAttributesA() & MovieDef::FileAttr_UseActionScript3)))
            {
                imported->Release();
                imported = NULL;
                if (states->GetLogState())
                    states->GetLogState()->LogError("ActionScript version mismatched between main and import '%s' files",
                        url.ToCStr());
            }

            if (!imported)
            {
                FinishBinding();
                SetBindState(MovieDefImpl::BS_Error | GetBindStateFlags());
                return MovieDefImpl::BS_Error;
            }
            else
            {
                bool itself = (imported->pBindData == pBindData);
                if (itself && states->GetLogState())
                    states->GetLogState()->LogWarning("Self recursive import detected in '%s'",
                                                      url.ToCStr());

                pBindData->ResolveImport(import, imported, states, itself);

                // the import visitor hears of each resolved import
                ImportVisitor* visitor = states->GetBindStates()->pImportVisitor;
                if (visitor)
                {
                    Ptr<MovieDefImpl> owner = *pBindData->GetMovieDefImplAddRef();
                    if (owner)
                        visitor->Visit(owner, imported, url.ToCStr());
                }

                imported->Release();
            }
        }
    }

    // the frame's resources
    ResourceDataNode* node = frame->pResourceData;
    unsigned int made;
    ResourceBinding& binding = pBindData->ResourceBinding;
    MemoryHeap* heap = pBindData->GetBindDataHeap();

    for (made = 0; made < frame->ResourceCount; made++, node = node->pNext)
    {
        // a node without data keeps its slot empty
        if (node->Data.IsValid())
        {
            ResourceBindData bd;
            bd.pBinding = &binding;
            bd.pResource = 0;

            if (!pBindData->BindingCanceled && node->Data.CreateResource(&bd, states, heap))
            {
                if (pImagePacker && bd.pResource->GetResourceType() == Resource::RT_Image)
                {
                    if (bd.pResource->GetResourceUse() == Resource::Use_Bitmap)
                    {
                        ImageResource* image = (ImageResource*)(Resource*)bd.pResource;
                        pImagePacker->AddResource(node, image);
                    }
                }

                binding.SetBindData(node->BindIndex, bd);
            }
            else
            {
                if (pBindData->BindingCanceled)
                {
                    FinishBinding();
                    SetBindState(MovieDefImpl::BS_Canceled | GetBindStateFlags());
                    Ptr<LoadUpdateSync> sync = pBindData->GetBindUpdateSync();
                    pBindData = 0;
                    sync->NotifyLoadFinished();
                    return MovieDefImpl::BS_Canceled;
                }

                binding.SetBindData(node->BindIndex, bd);
            }
        }
    }

    // the fonts of this frame
    if (frame->FontCount)
    {
        Array<FontResource*> fonts;

        FontDataUseNode* use = frame->pFontData;
        unsigned int seen;

        for (seen = 0; seen < frame->FontCount;
                       seen++, use = use->pNext)
        {
            ResourceBindData rbd;
            binding.GetResourceData(&rbd, use->BindIndex);

            if (rbd.pResource)
            {
                FontResource* font = (FontResource*)rbd.pResource.GetPtr();
                font->ResolveTextureGlyphs();
                fonts.PushBack(font);
            }
        }

        if (fonts.GetSize())
        {
            if (states->GetFontPackParams() != 0)
            {
                GFx_GenerateFontBitmaps(states->GetFontPackParams(), fonts,
                    states->GetBindStates()->pImageCreator,
                    states->GetLog(),
                    &GlyphTextureIdGen,
                    heap,
                    states->IsThreadedLoading());
            }
        }
    }

    // the frame is bound: advance
    pBindData->BytesLoaded = frame->BytesLoaded;

    AtomicOps<unsigned int>::Store_Release(&pBindData->BindingFrame, pBindData->BindingFrame + 1);

    if (pBindData->BindingFrame == 1)
    {
        SetBindState(GetBindState() | MovieDefImpl::BSF_Frame1Loaded);
    }

    if (pBindData->BindingFrame == pDataDef->GetFrameCount())
    {
        // the last frame counts the whole file
        pBindData->BytesLoaded = pDataDef->GetFileBytes();

        FinishBinding();
        SetBindState(MovieDefImpl::BS_Finished |
                     GetBindStateFlags() | MovieDefImpl::BSF_LastFrameLoaded);
    }

    ProgressHandler* progress = states->GetProgressHandler();
    if (progress)
    {
        progress->ProgressUpdate(ProgressHandler::Info(pBindData->GetDataDef()->pData->FileURL,
            pBindData->BytesLoaded, pBindData->GetDataDef()->GetFileBytes(),
            pBindData->BindingFrame, pBindData->GetDataDef()->GetFrameCount()));
    }

    return GetBindStateType();
}

// @f4-second-body 0x1421fddf0
// src: PC_PDB_2019 0x1421fddf0
void MovieDefImpl::BindTaskData::SetBindState(unsigned int state)
{
    if (pBindUpdate)
    {
        Mutex::Locker guard(&pBindUpdate->GetMutex());
        BindState = state;
        pBindUpdate->UpdateNotify();
    }
    else
        BindState = state;
}
}
}
}   // namespace ns_Scaleform_GFx_MovieBindProcess_BindNextFrame

// @f4 0x1421f7cf0  Scaleform/kernel/sf_hash.h:236
namespace ns_Scaleform_HashSetBase_Clear_StringLH_HashNode_ResourceHandle {
namespace Scaleform
{
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void HeapOperation08();
    virtual void HeapOperation10();
    virtual void HeapOperation18();
    virtual void HeapOperation20();
    virtual void HeapOperation28();
    virtual void HeapOperation30();
    virtual void HeapOperation38();
    virtual void HeapOperation40();
    virtual void HeapOperation48();
    virtual void HeapOperation50();
    virtual void HeapOperation58();
    virtual void Free(void* address);
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

class String
{
public:
    struct NoCaseHashFunctor
    {
        size_t operator()(const String& key) const
        {
            return static_cast<size_t>(key.HeapTypeBits);
        }
    };

    struct DataDesc
    {
        size_t Size;
        long RefCount;
        char Data[1];
    };

    const DataDesc* GetData() const
    {
        return reinterpret_cast<const DataDesc*>(HeapTypeBits & ~uintptr_t(3));
    }

private:
    uintptr_t HeapTypeBits;
};

class StringLH : public String
{
public:
    ~StringLH()
    {
        DataDesc* data = const_cast<DataDesc*>(GetData());
        if (_InterlockedDecrement(&data->RefCount) == 0)
            Scaleform_Memory_pGlobalHeap->Free(data);
    }
};

namespace GFx
{
class Resource
{
public:
    void Release();
};

class ResourceHandle
{
public:
    ~ResourceHandle()
    {
        if (Flags == 0 && pResource)
            pResource->Release();
    }

    unsigned int Flags;
    Resource* pResource;
};
}

template <class T, int SID>
struct AllocatorLH
{
    static void Free(void* address)
    {
        Scaleform_Memory_pGlobalHeap->Free(address);
    }
};

template <class V, class Hash>
struct StringLH_HashNode
{
    struct NodeHashF
    {
        size_t operator()(const StringLH_HashNode& node) const { return Hash()(node.First); }
    };

    struct NodeAltHashF;

    StringLH First;
    V Second;
};

template <class Node, class Hash>
class HashsetCachedNodeEntry
{
public:
    enum { Empty = -2 };

    void Clear()
    {
        if (NextInChain != Empty)
        {
            Value.~Node();
            NextInChain = Empty;
        }
    }

private:
    intptr_t NextInChain;
    size_t HashValue;
    Node Value;
};

template <class Node, class Hash, class AltHash, class Allocator, class Entry>
class HashSetBase
{
public:
    void Clear();

private:
    struct TableType
    {
        size_t EntryCount;
        size_t SizeMask;

        Entry* Entries() { return reinterpret_cast<Entry*>(this + 1); }
    };

    TableType* pTable;
};

typedef StringLH_HashNode<GFx::ResourceHandle, String::NoCaseHashFunctor> ResourceNode;
typedef HashsetCachedNodeEntry<ResourceNode, ResourceNode::NodeHashF> ResourceEntry;

// src: PC_PDB_2019 0x1421f7cf0
template <>
void HashSetBase<ResourceNode, ResourceNode::NodeHashF, ResourceNode::NodeAltHashF,
                 AllocatorLH<GFx::ResourceHandle, 2>, ResourceEntry>::Clear()
{
    if (pTable)
    {
        const size_t sizeMask = pTable->SizeMask;
        for (size_t index = 0; index <= sizeMask; ++index)
            pTable->Entries()[index].Clear();
        AllocatorLH<GFx::ResourceHandle, 2>::Free(pTable);
        pTable = 0;
    }
}
}
}   // namespace ns_Scaleform_HashSetBase_Clear_StringLH_HashNode_ResourceHandle

// @f4 0x1421f8190  Scaleform/gfx/GFx_MovieDef.cpp:1779
namespace ns_Scaleform_GFx_MovieDefImpl_CreateInstance_MemoryParams {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_MovieDef.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421f8190
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef long                SInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    typedef LONG T;
    typedef T* InterlockTPtr;
    inline static T     ExchangeAdd_NoSync(T* p, T val)         { return _InterlockedExchangeAdd((InterlockTPtr)p, val); }
};
struct AtomicOpsRaw_8ByteImpl : public AtomicOpsRawBase
{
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
    typedef AtomicOpsRaw<sizeof(C)>       Ops;
    typedef typename Ops::T               T;
    typedef typename Ops::T*     PT;
    union C2T_union { C c; T t; };
public:
    inline static C     ExchangeAdd_NoSync(C* p, C val)        { C2T_union u; u.c = val; u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t); return u.c; }
};
template<class T>
class AtomicValueBase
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
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *Scaleform_Memory_pGlobalHeap;
    static void         __stdcall Free(void *p)                    { return Scaleform_Memory_pGlobalHeap->Free(p); }
};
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
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
public:
     void    Release();
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
class RefCountWeakSupportImpl : public RefCountNTSImpl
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
public:
    inline C* operator -> ()  const        { return pObject; }
};
}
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
typedef Point<float> PointF;
typedef Rect<float>  RectF;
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
namespace Scaleform { namespace GFx {
enum StatMovieData
{
    StatMD_Default = StatGroup_GFxMovieData,
    StatMD_Mem,
      StatMD_CharDefs_Mem,
      StatMD_ShapeData_Mem,
      StatMD_Tags_Mem,
      StatMD_Fonts_Mem,
      StatMD_Images_Mem,
      StatMD_ASBinaryData_Mem,
      StatMD_Other_Mem,
    StatMD_Time,
      StatMD_Load_Tks,
      StatMD_Bind_Tks
};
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
namespace Scaleform {
class String
{
protected:
    struct DataDesc
    {
        UPInt   Size;
        SInt32 RefCount;
        char    Data[1];
        void    Release()
        {
            if ((AtomicOps<SInt32>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                Scaleform::Memory::Free((this));
        }
    };
    enum HeapType
    {
        HT_Global   = 0,
        HT_Local    = 1,
        HT_Dynamic  = 2,
        HT_Mask     = 3
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
    typedef union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    } DataDescUnion;
    inline DataDesc*   GetData() const
    {
        DataDescUnion u;
        u.pData    = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HT_Mask);
        return u.pData;
    }
public:
    String(const char* data1, const char* pdata2, const char* pdata3 = 0);
    ~String()
    {
        GetData()->Release();
    }
    const char* ToCStr() const          { return GetData()->Data; }
};
}
namespace Scaleform {
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix4x4;
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
}}
namespace Scaleform {
namespace GFx {
using Render::RectF;
}}
namespace Scaleform { namespace GFx {
class ResourceReport;
class FileTypeConstants
{
};
class ResourceKey
{
};
class ResourceLibBase : public RefCountBase<ResourceLibBase, Stat_Default_Mem>
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
private:
    ResourceLibBase* pLib;
public:
    virtual ~Resource();
    virtual ResourceKey  GetKey()                        ;
    virtual unsigned        GetResourceTypeCode() const  ;
    virtual ResourceReport* GetResourceReport()          ;
};
class ResourceReport
{
};
}}
namespace Scaleform {
namespace GFx {
class CharacterDef : public Resource
{
};
class TimelineDef : public CharacterDef
{
};
}}
namespace Scaleform {
const char* __cdecl GetShortFilename(const char* purl);
}
namespace Scaleform { namespace GFx {
enum TagType
{
    Tag_End                      = 0,
    Tag_EndFrame                 = 1,
    Tag_DefineShape              = 2,
    Tag_PlaceObject              = 4,
    Tag_RemoveObject             = 5,
    Tag_DefineBitsJpeg           = 6,
    Tag_ButtonCharacter          = 7,
    Tag_JpegTables               = 8,
    Tag_SetBackgroundColor       = 9,
    Tag_DefineFont               = 10,
    Tag_DefineText               = 11,
    Tag_DoAction                 = 12,
    Tag_DefineFontInfo           = 13,
    Tag_DefineSound              = 14,
    Tag_StartSound               = 15,
    Tag_ButtonSound              = 17,
    Tag_SoundStreamHead          = 18,
    Tag_SoundStreamBlock         = 19,
    Tag_DefineBitsLossless       = 20,
    Tag_DefineBitsJpeg2          = 21,
    Tag_DefineShape2             = 22,
    Tag_Protect                  = 24,
    Tag_PlaceObject2             = 26,
    Tag_RemoveObject2            = 28,
    Tag_DefineShape3             = 32,
    Tag_DefineText2              = 33,
    Tag_DefineEditText           = 37,
    Tag_ButtonCharacter2         = 34,
    Tag_DefineBitsJpeg3          = 35,
    Tag_DefineBitsLossless2      = 36,
    Tag_Sprite                   = 39,
    Tag_FrameLabel               = 43,
    Tag_SoundStreamHead2         = 45,
    Tag_DefineShapeMorph         = 46,
    Tag_DefineFont2              = 48,
    Tag_Export                   = 56,
    Tag_Import                   = 57,
    Tag_DoInitAction             = 59,
    Tag_DefineVideoStream        = 60,
    Tag_DefineFontInfo2          = 62,
    Tag_DebugID					 = 63,
    Tag_SetTabIndex              = 66,
    Tag_FileAttributes           = 69,
    Tag_PlaceObject3             = 70,
    Tag_Import2                  = 71,
    Tag_CSMTextSettings          = 74,
    Tag_DefineFont3              = 75,
    Tag_SymbolClass              = 76,
    Tag_Metadata                 = 77,
    Tag_DefineScale9Grid         = 78,
    Tag_DoAbc                    = 82,
    Tag_DefineShape4             = 83,
    Tag_DefineShapeMorph2        = 84,
    Tag_DefineSceneAndFrameLabelData = 86,
    Tag_DefineBinaryData         = 87,
    Tag_DefineFontName           = 88,
    Tag_StartSound2              = 89,
    Tag_DefineBitsJpeg4          = 90,
    Tag_DefineFont4              = 91,
    Tag_SWF_TagTableEnd,
    Tag_ExporterInfo             = 1000,
    Tag_FontTextureInfo          = 1002,
    Tag_DefineExternalGradient   = 1003,
    Tag_DefineGradientMap        = 1004,
    Tag_DefineCompactedFont      = 1005,
    Tag_DefineExternalSound      = 1006,
    Tag_DefineExternalStreamSound = 1007,
    Tag_DefineSubImage           = 1008,
    Tag_DefineExternalImage      = 1009,
    Tag_GFX_TagTableEnd,
    Tag_GFX_TagTableBegin        = 1000,
};
}}
namespace Scaleform { namespace Render {
class ThreadCommandQueue
{
};
}}
namespace Scaleform {
namespace GFx {
    class LoadProcess;
}
}
namespace Scaleform {
namespace GFx {
struct  MemoryParams;
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class ActionControl : public State
{
};
class UserEventHandler : public State
{
public:
    virtual void HandleEvent(class Movie* pmovie, const class Event& event) = 0;
};
class StateBag : public FileTypeConstants
{
protected:
    virtual StateBag* GetStateBagImpl() const ;
};
struct ExporterInfo
{
};
class Loader : public StateBag
{
public:
    enum LoadConstants
    {
        LoadAll             = 0x00000000,
        LoadWaitCompletion  = 0x00000001,
        LoadWaitFrame1      = 0x00000002,
        LoadOrdered         = 0x00000010,
        LoadOnThread        = 0x00000040,
        LoadKeepBindData    = 0x00000080,
        LoadImageFiles      = 0x00010000,
        LoadDisableSWF      = 0x00080000,
        LoadDisableImports  = 0x00100000,
        LoadQuietOpen       = 0x00200000,
        LoadDebugHeap       = 0x10000000
    };
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
};
}}
namespace Scaleform {
namespace GFx {
struct TagInfo
{
};
}}
namespace Scaleform { namespace GFx {
typedef void (__stdcall *TagLoaderFunctionType)(LoadProcess*, const TagInfo&);
}}
namespace Scaleform { namespace GFx {
class Task : public RefCountBase<Task, Stat_Default_Mem>
{
};
}}
namespace Scaleform {
namespace GFx {
class StateBagImpl : public RefCountBase<StateBagImpl, Stat_Default_Mem>,
    public StateBag,
    public LogBase<StateBagImpl>
{
};
class LoaderTask : public Task
{
};
class LoaderImpl : public RefCountBase<LoaderImpl, Stat_Default_Mem>, public StateBag, public LogBase<LoaderImpl>
{
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
}
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry
{
};
}}}
namespace Scaleform {
namespace GFx {
class MemoryContext : public RefCountBase<MemoryContext, Stat_Default_Mem>
{
};
class MovieDef : public Resource, public StateBag
{
public:
    virtual unsigned    GetVersion() const = 0;
    virtual unsigned    GetLoadingFrame() const = 0;
    virtual float       GetWidth() const = 0;
    virtual float       GetHeight() const = 0;
    virtual unsigned    GetFrameCount() const = 0;
    virtual float       GetFrameRate() const = 0;
    virtual RectF       GetFrameRect() const = 0;
    virtual unsigned    GetSWFFlags() const = 0;
    virtual const char* GetFileURL() const = 0;
    virtual void        WaitForLoadFinish(bool cancel = false) const = 0;
    virtual void        WaitForFrame(unsigned frame) const = 0;
    virtual unsigned    GetFileAttributesA() const = 0;
    virtual unsigned    GetMetadata(char *pbuff, unsigned buffSize) const = 0;
    virtual MemoryHeap* GetLoadDataHeap() const = 0;
    virtual MemoryHeap* GetBindDataHeap() const = 0;
    virtual MemoryHeap* GetImageHeap() const = 0;
    virtual Resource* GetMovieDataResource() const = 0;
    virtual const ExporterInfo*  GetExporterInfo() const  = 0;
    virtual MemoryContext* CreateMemoryContext(const char* heapName, const MemoryParams& memParams,
                                               bool debugHeap) = 0;
    virtual Movie*   CreateInstance(const MemoryParams& memParams, bool initFirstFrame,
                                    ActionControl* actionControl, Render::ThreadCommandQueue* queue = 0)  = 0;
    virtual Movie*   CreateInstance(MemoryContext* memContext, bool initFirstFrame,
                                    ActionControl* actionControl, Render::ThreadCommandQueue* queue = 0) = 0;
};
}}
namespace Scaleform {
namespace GFx {
class MovieDataDef : public GFx::TimelineDef, public ResourceReport
{
};
class  MovieDefBindStates : public RefCountBase<MovieDefBindStates, Stat_Default_Mem>
{
};
class MovieDefImpl : public MovieDef
{
public:
    Ptr<StateBagImpl>       pStateBag;
    Ptr<LoaderImpl>         pLoaderImpl;
    Ptr<MovieDefBindStates> pBindStates;
    class BindTaskData : public RefCountBase<BindTaskData, Stat_Default_Mem>
    {
        friend class MovieDefImpl;
        MemoryHeap*                 pHeap;
        Ptr<MovieDataDef>           pDataDef;
        MovieDefImpl*               pDefImpl_Unsafe;
        unsigned                    LoadFlags;
    };
    Ptr<BindTaskData>  pBindData;
    Movie*          CreateInstance(const MemoryParams& memParams, bool initFirstFrame, ActionControl* actionControl, Render::ThreadCommandQueue* renderQueue);
    Movie*          CreateInstance(MemoryContext* memContext, bool initFirstFrame, ActionControl* actionControl, Render::ThreadCommandQueue* renderQueue);
    inline unsigned     GetLoadFlags() const        { return pBindData->LoadFlags; }
};
}}
namespace Scaleform { namespace GFx {
Movie* MovieDefImpl::CreateInstance(const MemoryParams& memParams, bool initFirstFrame, ActionControl* actionControl, Render::ThreadCommandQueue* queue)
{
    String heapName("MovieView \"", GetShortFilename(GetFileURL()), "\"");
    MemoryContext* memContext = CreateMemoryContext(heapName.ToCStr(), memParams,
                                                (GetLoadFlags() & Loader::LoadDebugHeap) != 0);
    if (memContext)
    {
        Movie* movieView = CreateInstance(memContext, initFirstFrame, actionControl, queue);
        memContext->Release();
        return movieView;
    }
    return 0;
}
}}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_CreateInstance_MemoryParams

// @f4 0x1421f8270  Scaleform/gfx/GFx_MovieDef.cpp:1796
namespace ns_Scaleform_GFx_MovieDefImpl_CreateInstance_MemoryContext {
// src: PC_PDB_2019 0x1421f8270 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member and layout names of the stand-in types; gaps and unnamed virtual slots are named by offset)
namespace Scaleform
{
    class MemoryHeap;
    class AmpMovieObjectDesc;

    // src: PDB 1.10.155 (class, the count of the shared objects with the virtual destructor)
    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

    protected:
        volatile int RefCount;
    };

    // src: PDB 1.10.155 (class, base, AddRef, Release)
    class RefCountImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    // src: PDB 1.10.155 (class template, base)
    template <class ParentT, int StatTag>
    class RefCountBaseStatImpl : public ParentT
    {
    };

    // src: PDB 1.10.155 (class template, base)
    template <class Subject, int StatTag>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatTag>
    {
    };

    // src: PDB 1.10.155 (class template Ptr: the reference counted pointer)
    template <class Obj>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(Obj& robj) : pObject(&robj) {}
        Ptr(Obj* pobj)
        {
            if (pobj)
                pobj->AddRef();
            pObject = pobj;
        }
        Ptr(const Ptr<Obj>& source)
        {
            if (source.pObject)
                source.pObject->AddRef();
            pObject = source.pObject;
        }
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        Obj* operator->() const { return pObject; }
        operator Obj*() const { return pObject; }

    protected:
        Obj* pObject;
    };

    namespace Render
    {
        class ThreadCommandQueue;
    }

    namespace GFx
    {
        class MovieDef;
    }

    // src: PDB 1.10.155 (class, base, the slots up to SetMovieDef; the earlier ones are named by offset)
    class AmpStats : public RefCountBase<AmpStats, 2>
    {
    public:
        virtual void unknown008() = 0;
        virtual void unknown010() = 0;
        virtual void unknown018() = 0;
        virtual void unknown020() = 0;
        virtual void unknown028() = 0;
        virtual void SetMovieDef(GFx::MovieDef* pmovieDef) = 0;
    };

    namespace GFx
    {
        class MemoryContext;
        class MemoryParams;
        class ExporterInfo;
        class ResourceReport;
        class StateBagImpl;
        class LoaderImpl;
        class MovieDefBindStates;
        class ResourceBinding;
        class MovieDefImpl;
        class MovieImpl;

        // src: PDB 1.10.155 (class, base, the state type and the state kinds the text names)
        class State : public RefCountBase<State, 2>
        {
        public:
            enum StateType
            {
                State_ActionControl = 3,
                State_AS2Support = 0x26,
                State_AS3Support = 0x27
            };

            virtual ~State();

        protected:
            StateType SType;
        };

        // src: PDB 1.10.155 (class, base, the action flags)
        class ActionControl : public State
        {
        public:
            unsigned int ActionFlags;
        };

        // src: PDB 1.10.155 (class, base, the movie creation slot)
        class ASSupport : public State
        {
        public:
            virtual MovieImpl* CreateMovie(MemoryContext* memContext) = 0;
        };

        // src: PDB 1.10.155 (class, empty base)
        class FileTypeConstants
        {
        };

        // src: PDB 1.10.155 (class, base, the first four slots, the state accessors the text uses)
        class StateBag : public FileTypeConstants
        {
        protected:
            virtual StateBag* GetStateBagImpl() const;

        public:
            virtual ~StateBag();
            virtual void SetState(State::StateType state, State* pstate);
            virtual State* GetStateAddRef(State::StateType state) const;

            inline void SetActionControl(ActionControl* pac) { SetState(State::State_ActionControl, pac); }
            inline Ptr<ASSupport> GetAS2Support() const { return *static_cast<ASSupport*>(GetStateAddRef(State::State_AS2Support)); }
            inline Ptr<ASSupport> GetAS3Support() const { return *static_cast<ASSupport*>(GetStateAddRef(State::State_AS3Support)); }
        };

        // src: PDB 1.10.155 (class, the base of the interface to the movie definition)
        class MovieDef;
        class Movie;

        // src: PDB 1.10.155 (class, base, the root of the script side; the slots before Init are named by offset)
        class ASMovieRootBase : public RefCountBase<ASMovieRootBase, 327>
        {
        public:
            virtual ~ASMovieRootBase();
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
            virtual bool Init(MovieDefImpl* pmovieDef) = 0;

            MovieImpl* pMovieImpl;
            Ptr<ASSupport> pASSupport;
            unsigned char AVMVersion;
        };

        // src: PDB 1.10.155 (class, bases, members; the slots before Advance are named by offset)
        class Movie : public RefCountBase<Movie, 327>, public StateBag
        {
        public:
            virtual ~Movie();
            virtual MovieDef* GetMovieDef() const = 0;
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
            virtual float Advance(float deltaT, unsigned int frameCatchUpCount, bool capture) = 0;

            void Release();

            Ptr<ASMovieRootBase> pASMovieRoot;
        };

        // src: PDB 1.10.155 (class, base, members AdvanceStats and pRTCommandQueue, Init, SetThreadCommandQueue); the rest are gaps
        class MovieImpl : public Movie
        {
        public:
            bool Init(MovieDefImpl* pmovieDef)
            {
                return pASMovieRoot->Init(pmovieDef);
            }

            void SetThreadCommandQueue(Render::ThreadCommandQueue* p) { pRTCommandQueue = p; }

            unsigned char unknown020[0x10];
            Ptr<AmpStats> AdvanceStats;
            unsigned char unknown038[0x30c8];
            Render::ThreadCommandQueue* pRTCommandQueue;
            unsigned char unknown3108[0x38];
        };

        // src: PDB 1.10.155 (struct ResourceKey)
        struct ResourceKey
        {
            struct KeyInterface;

            KeyInterface* pKeyInterface;
            void* hKeyData;
        };

        // src: PDB 1.10.155 (class Resource: the first slots and the count)
        class Resource
        {
        public:
            virtual ~Resource();
            virtual ResourceKey GetKey();
            virtual unsigned int GetResourceTypeCode() const;
            virtual ResourceReport* GetResourceReport();

            unsigned char unknown008[0x8];
            void* pLib;
        };

        // src: PDB 1.10.155 (class MovieDataDef: the data pointer; its nested LoadTaskData holds the header and the file attributes)
        class MovieDataDef
        {
        public:
            class LoadTaskData
            {
                friend class MovieDataDef;

            public:
                enum FileAttrType
                {
                    FileAttr_UseActionScript3 = 8
                };

            private:
                unsigned char unknown000[0xd0];
                unsigned int FileAttributes;
                unsigned char unknown0d4[0x13c];
            };

            int GetASVersion() const { return (pData->FileAttributes & LoadTaskData::FileAttr_UseActionScript3) ? 3 : 2; }

            unsigned char unknown000[0x38];
            int MovieType;
            unsigned char unknown03c[0x4];
            Ptr<LoadTaskData> pData;
        };

        // src: PDB 1.10.155 (class MovieDef: the pure virtual slots 4 to 27, declared where the PDB declares them)
        class MovieDef : public Resource, public StateBag
        {
        public:
            class ImportVisitor;
            class ResourceVisitor;

            virtual unsigned int GetVersion() const = 0;
            virtual unsigned int GetLoadingFrame() const = 0;
            virtual float GetWidth() const = 0;
            virtual float GetHeight() const = 0;
            virtual unsigned int GetFrameCount() const = 0;
            virtual float GetFrameRate() const = 0;
            virtual unsigned int GetSWFFlags() const = 0;
            virtual const char* GetFileURL() const = 0;
            virtual void WaitForLoadFinish(bool cancel) const = 0;
            virtual void WaitForFrame(unsigned int frame) const = 0;
            virtual unsigned int GetFileAttributesA() const = 0;
            virtual unsigned int GetMetadata(char* pbuff, unsigned int buffSize) const = 0;
            virtual MemoryHeap* GetLoadDataHeap() const = 0;
            virtual MemoryHeap* GetBindDataHeap() const = 0;
            virtual MemoryHeap* GetImageHeap() const = 0;
            virtual Resource* GetMovieDataResource() const = 0;
            virtual const ExporterInfo* GetExporterInfo() const = 0;
            virtual MemoryContext* CreateMemoryContext(const char* heapName, const MemoryParams& memParams, bool debugHeap) = 0;
            virtual Movie* CreateInstance(MemoryContext* memContext, bool initFirstFrame, ActionControl* actionControl, Render::ThreadCommandQueue* queue) = 0;
            virtual Movie* CreateInstance(const MemoryParams& memParams, bool initFirstFrame, ActionControl* actionControl, Render::ThreadCommandQueue* queue) = 0;
        };

        // src: PDB 1.10.155 (class MovieDefImpl: the bind data holds the data definition)
        class MovieDefImpl : public MovieDef
        {
        public:
            class BindTaskData : public RefCountBase<BindTaskData, 2>
            {
            public:
                MovieDataDef* GetDataDef() const { return pDataDef; }

                MemoryHeap* pHeap;
                Ptr<MovieDataDef> pDataDef;
                unsigned char unknown020[0xe0];
            };

            virtual Movie* CreateInstance(MemoryContext* memContext, bool initFirstFrame, ActionControl* actionControl, Render::ThreadCommandQueue* queue);

            MovieDataDef* GetDataDef() const { return pBindData->GetDataDef(); }
            Ptr<ASSupport> GetASSupport() const;

            Ptr<StateBagImpl> pStateBag;
            Ptr<LoaderImpl> pLoaderImpl;
            Ptr<MovieDefBindStates> pBindStates;
            Ptr<BindTaskData> pBindData;
        };

        // src: PC_PDB_2019 0x1421f9400 (function name)
        // @f4-second-body 0x1421f9400
        Ptr<ASSupport> MovieDefImpl::GetASSupport() const
        {
            int avmVersion = GetDataDef()->GetASVersion();
            ASSupport* chosen = 0;
            if (avmVersion <= 2)
                chosen = GetAS2Support();
            else
                chosen = GetAS3Support();
            if (chosen == 0)
                return 0;
            return chosen;
        }

        // src: PC_PDB_2019 0x1421f8270
        Movie* MovieDefImpl::CreateInstance(MemoryContext* memContext, bool initFirstFrame, ActionControl* actionControl, Render::ThreadCommandQueue* queue)
        {
            ASSupport* scriptSupport = GetASSupport();
            if (scriptSupport == 0)
                return 0;

            MovieImpl* newMovie = scriptSupport->CreateMovie(memContext);
            if (newMovie == 0)
                return 0;

            if (actionControl != 0)
                newMovie->SetActionControl(actionControl);

            if (!newMovie->Init(this))
            {
                newMovie->Release();
                return 0;
            }

            if (newMovie->AdvanceStats)
                newMovie->AdvanceStats->SetMovieDef(newMovie->GetMovieDef());

            newMovie->SetThreadCommandQueue(queue);

            if (initFirstFrame)
                newMovie->Advance(0.0f, 0, true);

            return newMovie;
        }
    }
}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_CreateInstance_MemoryContext

// @f4 0x1421f83a0  Scaleform/gfx/GFx_MovieDef.cpp:1766
namespace ns_Scaleform_GFx_MovieDefImpl_CreateMemoryContext {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_MovieDef.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421f83a0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<class T>
class AtomicValueBase
{
public:
    T  Value;
};
template<class T>
class AtomicInt : public AtomicValueBase<T>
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
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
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
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
public:
     void    AddRef();
     void    Release();
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
class RefCountWeakSupportImpl : public RefCountNTSImpl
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
public:
    inline Ptr(C &robj) : pObject(&robj)
    { }
    inline Ptr(C *pobj)
    {
        if (pobj) pobj->AddRef();
        pObject = pobj;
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
typedef Point<float> PointF;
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
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
}}
namespace Scaleform { namespace GFx {
enum StatMovieData
{
    StatMD_Default = StatGroup_GFxMovieData,
    StatMD_Mem,
      StatMD_CharDefs_Mem,
      StatMD_ShapeData_Mem,
      StatMD_Tags_Mem,
      StatMD_Fonts_Mem,
      StatMD_Images_Mem,
      StatMD_ASBinaryData_Mem,
      StatMD_Other_Mem,
    StatMD_Time,
      StatMD_Load_Tks,
      StatMD_Bind_Tks
};
}}
namespace Scaleform {
class String
{
protected:
    struct DataDesc
    {
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
};
class StringLH : public String
{
};
}
namespace Scaleform {
template<class C, class HashF>
class HashsetEntry
{
};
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
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
}}
namespace Scaleform {
namespace GFx {
using Render::RectF;
}}
namespace Scaleform { namespace GFx {
class ResourceId
{
public:
    enum IdTypeConstants
    {
        IdType_Bit_IndexMask    = 0x0000FFFFu,
        IdType_Bit_TypeMask     = 0x0FFF0000u,
        IdType_Bit_SWF          = 0x00000,
        IdType_Bit_Static       = 0x10000,
        IdType_Bit_Export       = 0x20000,
        IdType_Bit_GenMask      = 0x30000,
        IdType_Bit_TypeShift    = 18,
        InvalidId               = (1 << IdType_Bit_TypeShift) | IdType_Bit_SWF
    };
};
class FileTypeConstants
{
public:
    enum FileFormatType
    {
        File_Unopened,
        File_Unknown,
        File_SWF,
        File_GFX,
        File_JPEG   = 10,
        File_PNG    = 11,
        File_GIF    = 12,
        File_TGA    = 13,
        File_DDS    = 14,
        File_HDR    = 15,
        File_BMP    = 16,
        File_DIB    = 17,
        File_PFM    = 18,
        File_TIFF   = 19,
        File_WAVE   = 20,
        File_PVR    = 21,
        File_ETC    = 22,
        File_SIF    = 23,
        File_GXT    = 24,
        File_GTX    = 25,
        File_GNF    = 26,
        File_KTX    = 27,
        File_NextAvail,
        File_DDSBC       = 65533,
        File_MultiFormat = 65534,
        File_Original  = 65535
    };
};
class ResourceKey
{
public:
    typedef void*   KeyHandle;
    class KeyInterface
    {
    };
protected:
    KeyInterface* pKeyInterface;
    KeyHandle     hKeyData;
};
class ResourceLibBase : public RefCountBase<ResourceLibBase, Stat_Default_Mem>
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
private:
    AtomicInt<SInt32>  RefCount;
    ResourceLibBase* pLib;
public:
    virtual ResourceKey  GetKey()                        ;
};
class ResourceReport
{
};
}}
namespace Scaleform {
namespace GFx {
class CharacterDef : public Resource
{
    ResourceId        Id;
};
class TimelineDef : public CharacterDef
{
};
}}
namespace Scaleform { namespace GFx {
enum TagType
{
    Tag_End                      = 0,
    Tag_EndFrame                 = 1,
    Tag_DefineShape              = 2,
    Tag_PlaceObject              = 4,
    Tag_RemoveObject             = 5,
    Tag_DefineBitsJpeg           = 6,
    Tag_ButtonCharacter          = 7,
    Tag_JpegTables               = 8,
    Tag_SetBackgroundColor       = 9,
    Tag_DefineFont               = 10,
    Tag_DefineText               = 11,
    Tag_DoAction                 = 12,
    Tag_DefineFontInfo           = 13,
    Tag_DefineSound              = 14,
    Tag_StartSound               = 15,
    Tag_ButtonSound              = 17,
    Tag_SoundStreamHead          = 18,
    Tag_SoundStreamBlock         = 19,
    Tag_DefineBitsLossless       = 20,
    Tag_DefineBitsJpeg2          = 21,
    Tag_DefineShape2             = 22,
    Tag_Protect                  = 24,
    Tag_PlaceObject2             = 26,
    Tag_RemoveObject2            = 28,
    Tag_DefineShape3             = 32,
    Tag_DefineText2              = 33,
    Tag_DefineEditText           = 37,
    Tag_ButtonCharacter2         = 34,
    Tag_DefineBitsJpeg3          = 35,
    Tag_DefineBitsLossless2      = 36,
    Tag_Sprite                   = 39,
    Tag_FrameLabel               = 43,
    Tag_SoundStreamHead2         = 45,
    Tag_DefineShapeMorph         = 46,
    Tag_DefineFont2              = 48,
    Tag_Export                   = 56,
    Tag_Import                   = 57,
    Tag_DoInitAction             = 59,
    Tag_DefineVideoStream        = 60,
    Tag_DefineFontInfo2          = 62,
    Tag_DebugID					 = 63,
    Tag_SetTabIndex              = 66,
    Tag_FileAttributes           = 69,
    Tag_PlaceObject3             = 70,
    Tag_Import2                  = 71,
    Tag_CSMTextSettings          = 74,
    Tag_DefineFont3              = 75,
    Tag_SymbolClass              = 76,
    Tag_Metadata                 = 77,
    Tag_DefineScale9Grid         = 78,
    Tag_DoAbc                    = 82,
    Tag_DefineShape4             = 83,
    Tag_DefineShapeMorph2        = 84,
    Tag_DefineSceneAndFrameLabelData = 86,
    Tag_DefineBinaryData         = 87,
    Tag_DefineFontName           = 88,
    Tag_StartSound2              = 89,
    Tag_DefineBitsJpeg4          = 90,
    Tag_DefineFont4              = 91,
    Tag_SWF_TagTableEnd,
    Tag_ExporterInfo             = 1000,
    Tag_FontTextureInfo          = 1002,
    Tag_DefineExternalGradient   = 1003,
    Tag_DefineGradientMap        = 1004,
    Tag_DefineCompactedFont      = 1005,
    Tag_DefineExternalSound      = 1006,
    Tag_DefineExternalStreamSound = 1007,
    Tag_DefineSubImage           = 1008,
    Tag_DefineExternalImage      = 1009,
    Tag_GFX_TagTableEnd,
    Tag_GFX_TagTableBegin        = 1000,
};
}}
namespace Scaleform {
namespace GFx {
    class MovieImpl;
    class LoadProcess;
}
}
namespace Scaleform {
namespace GFx {
class	ASIMEManager;
struct  MemoryParams;
class   MemoryContext;
class State :  public RefCountBase<State, Stat_Default_Mem>
{
public:
    enum StateType
    {
        State_None,
        State_Translator,
        State_Log,
        State_ActionControl,
        State_UserEventHandler,
        State_FSCommandHandler,
        State_ExternalInterface,
		State_MultitouchInterface,
		State_ExtensionContextInterface,
        State_VirtualKeyboardInterface,
		State_AccelerometerInterface,
		State_GeolocationInterface,
        State_FileOpener,
        State_URLBuilder,
        State_ImageCreator,
        State_ImageFileHandlerRegistry,
        State_ParseControl,
        State_ProgressHandler,
        State_ImportVisitor,
        State_FontPackParams,
        State_FontLib,
        State_DefaultFontLibName,
        State_FontProvider,
        State_FontMap,
        State_TaskManager,
        State_Clipboard,
        State_TextKeyMap,
        State_IMEManager,
        State_XMLSupport,
        State_ZlibSupport,
        State_FontCompactorParams,
        State_ImagePackerParams,
        State_Audio,
        State_Video,
        State_TestStream,
        State_SharedObject,
        State_UrlNavigator,
        State_LocSupport,
        State_AS2Support,
        State_AS3Support
    };
};
class ASSupport : public State
{
public:
    virtual MovieImpl* CreateMovie(MemoryContext*) =0;
	virtual Ptr<GFx::ASIMEManager> CreateASIMEManager() = 0;
    virtual MemoryContext* CreateMemoryContext(const char* heapName, const MemoryParams& memParams,
                                               bool debugHeap) = 0;
};
class StateBag : public FileTypeConstants
{
protected:
    virtual StateBag* GetStateBagImpl() const ;
public:
    virtual ~StateBag () ;
    virtual void        SetState(State::StateType state, State* pstate);
    virtual State*      GetStateAddRef(State::StateType state) const;
    inline Ptr<ASSupport>       GetAS2Support() const         { return *(ASSupport*) GetStateAddRef(State::State_AS2Support); }
    inline Ptr<ASSupport>       GetAS3Support() const         { return *(ASSupport*) GetStateAddRef(State::State_AS3Support); }
};
struct ExporterInfo
{
    FileTypeConstants::FileFormatType Format;
    const char*     pPrefix;
    const char*     pSWFName;
    UInt16          Version;
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
};
}}
namespace Scaleform {
namespace GFx {
struct TagInfo
{
};
}}
namespace Scaleform { namespace GFx {
typedef void (__stdcall *TagLoaderFunctionType)(LoadProcess*, const TagInfo&);
}}
namespace Scaleform { namespace GFx {
class Task : public RefCountBase<Task, Stat_Default_Mem>
{
public:
    enum TaskType
    {
        Type_Computation    = 0x00010000,
        Type_IO             = 0x00020000,
        Type_Mask           = 0x00FF0000,
    };
};
}}
namespace Scaleform {
namespace GFx {
class ExporterInfoImpl
{
    ExporterInfo SI;
    String Prefix;
    String SWFName;
public:
    Array<UInt32> CodeOffsets;
};
struct MovieHeaderData
{
    UInt32              FileLength;
    RectF               FrameRect;
    float               FPS;
    unsigned            FrameCount;
    unsigned            SWFFlags;
    ExporterInfoImpl    mExporterInfo;
};
class StateBagImpl : public RefCountBase<StateBagImpl, Stat_Default_Mem>,
    public StateBag,
    public LogBase<StateBagImpl>
{
};
class LoaderImpl : public RefCountBase<LoaderImpl, Stat_Default_Mem>, public StateBag, public LogBase<LoaderImpl>
{
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
}
    using ContextImpl::Context;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry
{
};
class Context
{
};
}}}
namespace Scaleform {
namespace GFx {
class MovieDef : public Resource, public StateBag
{
public:
    enum FileAttrFlags
    {
        FileAttr_UseNetwork         = 0x0001,
        FileAttr_UseActionScript3   = 0x0008,
        FileAttr_HasMetadata        = 0x0010
    };
    virtual MemoryContext* CreateMemoryContext(const char* heapName, const MemoryParams& memParams,
                                               bool debugHeap) = 0;
};
}}
namespace Scaleform {
namespace GFx {
class DataAllocator
{
    struct Block
    {
    };
    UPInt           BytesLeft;
    Block*          pAllocations;
    MemoryHeap*     pHeap;
};
class MovieDataDef : public GFx::TimelineDef, public ResourceReport
{
public:
    ResourceKey         mResourceKey;
    enum MovieDataType
    {
        MT_Empty,
        MT_Flash,
        MT_Image
    };
    MovieDataType       MovieType;
    class LoadTaskDataBase : public RefCountBase<LoadTaskDataBase, StatMD_Other_Mem>
    {
    protected:
        DataAllocator        TagMemAllocator;
        class PathAllocator* pPathAllocator;
    };
    class LoadTaskData : public LoadTaskDataBase
    {
        friend class MovieDataDef;
        MemoryHeap*         pHeap;
        Ptr<MemoryHeap>     pImageHeap;
        StringLH            FileURL;
        MovieHeaderData     Header;
        unsigned            FileAttributes;
    };
    Ptr<LoadTaskData>  pData;
    int                 GetASVersion() const
    {
        return (GetFileAttributesA() & MovieDef::FileAttr_UseActionScript3) ? 3 : 2;
    }
    unsigned            GetFileAttributesA() const   { return pData->FileAttributes; }
};
class  MovieDefBindStates : public RefCountBase<MovieDefBindStates, Stat_Default_Mem>
{
};
class MovieDefImpl : public MovieDef
{
public:
    Ptr<StateBagImpl>       pStateBag;
    Ptr<LoaderImpl>         pLoaderImpl;
    Ptr<MovieDefBindStates> pBindStates;
    class BindTaskData : public RefCountBase<BindTaskData, Stat_Default_Mem>
    {
        MemoryHeap*                 pHeap;
        Ptr<MovieDataDef>           pDataDef;
    public:
        MovieDataDef*       GetDataDef() const { return pDataDef; }
    };
    Ptr<BindTaskData>  pBindData;
    MemoryContext*  CreateMemoryContext(const char* heapName, const MemoryParams& memParams, bool debugHeap);
    MovieDataDef*       GetDataDef() const          { return pBindData->GetDataDef(); }
    Ptr<ASSupport>          GetASSupport() const;
};
}}
namespace Scaleform { namespace GFx {
MemoryContext* MovieDefImpl::CreateMemoryContext(const char* heapName,
                                                 const MemoryParams& memParams,
                                                 bool debugHeap)
{
    ASSupport* pASSupport = GetASSupport();
    if (pASSupport == 0)
    {
        return 0;
    }
    return pASSupport->CreateMemoryContext(heapName, memParams, debugHeap);
}
Ptr<ASSupport> MovieDefImpl::GetASSupport() const
{
    int asver = GetDataDef()->GetASVersion();
    ASSupport* pASSupport = 0;
    if (asver <= 2)
    {
        pASSupport = GetAS2Support();
    }
    else
    {
        pASSupport = GetAS3Support();
    }
    if (pASSupport == 0)
    {
        return 0;
    }
    return pASSupport;
}
}}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_CreateMemoryContext

// @f4 0x1421f8670  Scaleform/kernel/sf_allocator.h:365
namespace ns_Scaleform_ConstructorMov_DestructArray_SceneInfo {
// src: PC_PDB_2019 0x1421f8670
// Scaleform ConstructorMov<GFx::MovieDataDef::SceneInfo>::DestructArray: destroys count scene records (their frame
// labels, the label block and the scene name), last first.

namespace Scaleform
{
class MemoryHeap
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void Free(void* ptr);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

class String
{
public:
    struct DataDesc
    {
        void Release()
        {
            if (_InterlockedDecrement(&RefCount) == 0)
                Scaleform_Memory_pGlobalHeap->Free(this);
        }

        unsigned __int64 Size;
        volatile long RefCount;
    };

    ~String() { GetData()->Release(); }

    DataDesc* GetData() const { return (DataDesc*)(pData & ~(unsigned __int64)3); }

    unsigned __int64 pData;
};

template <class T>
struct ConstructorMov
{
    static void DestructArray(T* p, unsigned __int64 count);
};

template <class T, int SID>
struct AllocatorLH
{
    static void DestructArray(T* p, unsigned __int64 count)
    {
        p += count - 1;
        for (unsigned __int64 i = 0; i < count; ++i, --p)
            p->~T();
    }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

struct ArrayDefaultPolicy
{
    unsigned __int64 Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData
{
    ~ArrayData()
    {
        Allocator::DestructArray(Data, Size);
        Allocator::Free(Data);
    }

    T* Data;
    unsigned __int64 Size;
    SizePolicy Policy;
};

namespace GFx
{
class MovieDataDef
{
public:
    struct FrameLabelInfo
    {
        String Name;
        unsigned int Number;
        unsigned __int64 Pad;
    };

    struct SceneInfo
    {
        String Name;
        unsigned int Offset;
        unsigned int NumFrames;
        unsigned __int64 Pad10;
        ArrayData<FrameLabelInfo, AllocatorLH<FrameLabelInfo, 2>, ArrayDefaultPolicy> Labels;
        unsigned __int64 Pad30;
    };
};
}

template <>
void ConstructorMov<GFx::MovieDataDef::SceneInfo>::DestructArray(GFx::MovieDataDef::SceneInfo* p, unsigned __int64 count)
{
    p += count - 1;
    for (unsigned __int64 i = 0; i < count; ++i, --p)
        p->~SceneInfo();
}
}
}   // namespace ns_Scaleform_ConstructorMov_DestructArray_SceneInfo

// @f4 0x1421f8f00  Scaleform/gfx/GFx_MovieDef.cpp:1732
namespace ns_Scaleform_GFx_MovieBindProcess_FinishBinding {
extern "C" {
extern void (__stdcall * imp_EnterCriticalSection)(void*);
extern void (__stdcall * imp_LeaveCriticalSection)(void*);
extern void* Scaleform_GFx_MovieBindProcess_FinishBinding_ImagePackVisitor_vftable[];
extern void* Scaleform_GFx_MovieDef_ResourceVisitor_vftable[];
}

namespace Scaleform
{
namespace GFx
{

class Resource
{
public:
    virtual ~Resource();
    bool AddRef_NotZero();
    void Release();
};

class ImagePacker
{
public:
    virtual void Reset();
    virtual void AddImage();
    virtual void AddSubImage();
    virtual void SetParams();
    virtual void Pack();
    virtual void Finish();
};

class TempBindData;

// Stack-allocated visitor passed to MovieDefImpl::VisitResources during binding.
struct ResourceVisitor
{
    void** pVtable;
    ImagePacker* pImagePacker;
    TempBindData* pTempBindData;

    ~ResourceVisitor()
    {
        pVtable = Scaleform_GFx_MovieDef_ResourceVisitor_vftable;
    }
};

class MovieDefImpl : public Resource
{
public:
    virtual void VSlot01(); virtual void VSlot02(); virtual void VSlot03();
    virtual void VSlot04(); virtual void VSlot05(); virtual void VSlot06(); virtual void VSlot07();
    virtual void VSlot08(); virtual void VSlot09(); virtual void VSlot10(); virtual void VSlot11();
    virtual void VSlot12(); virtual void VSlot13(); virtual void VSlot14(); virtual void VSlot15();
    virtual void VSlot16(); virtual void VSlot17(); virtual void VSlot18(); virtual void VSlot19();
    virtual void VSlot20(); virtual void VSlot21(); virtual void VSlot22(); virtual void VSlot23();
    virtual void VSlot24(); virtual void VSlot25();
    virtual void VisitResources(ResourceVisitor* pVisitor, unsigned int visitMask);
};

// Shared cross-thread state for a background MovieBindProcess loader task.
class BindTaskData
{
public:
    uint8_t headerData[0x20];
    MovieDefImpl* pMovieDef;
    uint8_t stateData[0x48];
    volatile bool BindingComplete;
    uint8_t trailingData[0x27];
    uint8_t lockStorage[0x28];
};

// RAII critical-section guard for BindTaskData's lock.
struct CriticalSectionLocker
{
    void* pLock;

    explicit CriticalSectionLocker(void* pCriticalSection)
        : pLock(pCriticalSection)
    {
        imp_EnterCriticalSection(pLock);
    }

    ~CriticalSectionLocker()
    {
        imp_LeaveCriticalSection(pLock);
    }
};

// src: PC_PDB_2019 Scaleform::GFx::MovieBindProcess
class MovieBindProcess
{
public:
    uint8_t baseFields[0x30];
    ImagePacker* pImagePacker;
    BindTaskData* pBindData;
    uint8_t loaderFields[0x18];
    TempBindData* pTempBindData;

    void FinishBinding();
};

} // namespace GFx
} // namespace Scaleform

static inline Scaleform::GFx::MovieDefImpl* AcquireBoundMovieDef(Scaleform::GFx::BindTaskData* pBindData)
{
    Scaleform::GFx::CriticalSectionLocker lock(pBindData->lockStorage);
    if (pBindData->pMovieDef && pBindData->pMovieDef->AddRef_NotZero())
    {
        return pBindData->pMovieDef;
    }
    return 0;
}

// Finishes packing bound movie resources if an image packer is active, then marks
// the shared BindTaskData as complete for waiting threads.
// src: PC_PDB_2019 0x1421f8f00
void Scaleform::GFx::MovieBindProcess::FinishBinding()
{
    if (pImagePacker)
    {
        ResourceVisitor visitor;
        visitor.pVtable = Scaleform_GFx_MovieBindProcess_FinishBinding_ImagePackVisitor_vftable;
        visitor.pImagePacker = pImagePacker;
        visitor.pTempBindData = pTempBindData;

        MovieDefImpl* pMovieDef = AcquireBoundMovieDef(pBindData);
        pMovieDef->VisitResources(&visitor, 2);
        pImagePacker->Finish();
        if (pMovieDef)
        {
            pMovieDef->Release();
        }
    }
    pBindData->BindingComplete = true;
}
}   // namespace ns_Scaleform_GFx_MovieBindProcess_FinishBinding

// @f4 0x1421f8fe0  Scaleform/gfx/GFx_MovieDef.cpp:673
namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_FinishLoadingFrame {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_MovieDef.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: volatile is copied from the library's own declaration: Store_Release (Kernel/SF_Atomic.h:664), Load_Acquire (Kernel/SF_Atomic.h:666), Store_Release (Kernel/SF_Atomic.h:719), Load_Acquire (Kernel/SF_Atomic.h:720).
// src: PC_PDB_2019 0x1421f8fe0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
    struct AcquireSync {  };
    struct ReleaseSync {  };
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    typedef LONG T;
};
struct AtomicOpsRaw_8ByteImpl : public AtomicOpsRawBase
{
    typedef LONG64      T;
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
    typedef typename O::T O_T;
    typedef typename O::AcquireSync O_AcquireSync;
    typedef typename O::ReleaseSync O_ReleaseSync;
    inline static void  Store_Release(volatile O_T* p, O_T val)  { O_ReleaseSync sync; (sync); *p = val; }
    inline static O_T   Load_Acquire(const volatile O_T* p)      { O_AcquireSync sync; (sync); return *p; }
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<>
struct AtomicOpsRaw<8> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_8ByteImpl>
{
};
template<class C>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(C)>       Ops;
    typedef typename Ops::T               T;
    typedef typename Ops::T*     PT;
    union C2T_union { C c; T t; };
public:
    inline static void  Store_Release(volatile C* p, C val)             { C2T_union u; u.c = val; Ops::Store_Release((PT)p, u.t); }
    inline static C     Load_Acquire(const volatile C* p)               { C2T_union u; u.t = Ops::Load_Acquire((PT)p); return u.c; }
};
template<class T>
class AtomicValueBase
{
protected:
    typedef AtomicOps<T> Ops;
public:
    T  Value;
    inline void  Store_Release(T val)               { Ops::Store_Release(&Value, val); }
    inline T     Load_Acquire() const               { return Ops::Load_Acquire(&Value);  }
};
template<class T>
class AtomicPtr : public AtomicValueBase<T*>
{
public:
    inline operator T* () const        { return this->Load_Acquire(); }
    inline T* operator = (T* val)  { this->Store_Release(val); return val; }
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
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<int MinCapacity=0, int Granularity=4, bool NeverShrink=false>
struct ArrayConstPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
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
class RefCountWeakSupportImpl : public RefCountNTSImpl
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
public:
    inline C* operator -> ()  const        { return pObject; }
};
}
namespace Scaleform {
class   AcquireInterface
{
public:
     virtual bool    TryAcquireCancel();
};
class   Waitable : public RefCountBase<Waitable, Stat_Default_Mem>
{
protected:
    struct HandlerArray : public NewOverrideBase<Stat_Default_Mem>
    {
    };
    HandlerArray*      pHandlers;
};
class Mutex : public Waitable, public AcquireInterface
{
    friend class MutexImpl;
    MutexImpl  *pImpl;
public:
     void  DoLock();
     void  Unlock();
    class Locker
    {
    public:
        Mutex *pMutex;
        Locker(Mutex *pmutex)
            { pMutex = pmutex; pMutex->DoLock(); }
        ~Locker()
            { pMutex->Unlock(); }
    };
};
class WaitCondition
{
public:
     void    NotifyAll();
};
}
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
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
}}
namespace Scaleform { namespace GFx {
enum StatMovieData
{
    StatMD_Default = StatGroup_GFxMovieData,
    StatMD_Mem,
      StatMD_CharDefs_Mem,
      StatMD_ShapeData_Mem,
      StatMD_Tags_Mem,
      StatMD_Fonts_Mem,
      StatMD_Images_Mem,
      StatMD_ASBinaryData_Mem,
      StatMD_Other_Mem,
    StatMD_Time,
      StatMD_Load_Tks,
      StatMD_Bind_Tks
};
}}
namespace Scaleform {
class String
{
protected:
    struct DataDesc
    {
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
};
class StringLH : public String
{
};
class StringDH : public String
{
    MemoryHeap* pHeap;
};
}
namespace Scaleform {
template<class C, class HashF>
class HashsetEntry
{
};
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
template<class C, class U, class HashF>
struct HashNode
{
};
template<class C, class HashF>
class HashsetCachedNodeEntry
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
    class Matrix4x4;
    template <typename T>
    class Matrix3x4Data
    {
    };
}}
namespace Scaleform { namespace Render {
class Cxform
{
};
}}
namespace Scaleform {
namespace GFx {
using Render::RectF;
}}
namespace Scaleform { namespace GFx {
class FileTypeConstants
{
public:
    enum FileFormatType
    {
        File_Unopened,
        File_Unknown,
        File_SWF,
        File_GFX,
        File_JPEG   = 10,
        File_PNG    = 11,
        File_GIF    = 12,
        File_TGA    = 13,
        File_DDS    = 14,
        File_HDR    = 15,
        File_BMP    = 16,
        File_DIB    = 17,
        File_PFM    = 18,
        File_TIFF   = 19,
        File_WAVE   = 20,
        File_PVR    = 21,
        File_ETC    = 22,
        File_SIF    = 23,
        File_GXT    = 24,
        File_GTX    = 25,
        File_GNF    = 26,
        File_KTX    = 27,
        File_NextAvail,
        File_DDSBC       = 65533,
        File_MultiFormat = 65534,
        File_Original  = 65535
    };
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
};
class ResourceReport
{
};
}}
namespace Scaleform {
namespace GFx {
class CharacterDef : public Resource
{
};
class TimelineDef : public CharacterDef
{
};
class TimelineIODef : public TimelineDef
{
};
}}
namespace Scaleform { namespace GFx {
class LoadStates;
}}
namespace Scaleform {
class Log : public RefCountBase<Log, Stat_Default_Mem>
{
};
}
namespace Scaleform {
class FileConstants
{
};
class File : public RefCountBase<File, Stat_Default_Mem>, public FileConstants
{
};
}
namespace Scaleform {
namespace GFx {
    class LoadProcess;
}
}
namespace Scaleform { namespace Render {
class Font : public RefCountBase<Font, StatRender_Font_Mem>
{
};
}}
namespace Scaleform {
namespace GFx {
class   TaskManager;
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class ParseControl : public State
{
};
class StateBag : public FileTypeConstants
{
};
struct ExporterInfo
{
    FileTypeConstants::FileFormatType Format;
    const char*     pPrefix;
    const char*     pSWFName;
    UInt16          Version;
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
protected:
    virtual bool    IsVerboseActionErrors() const   ;
};
}}
namespace Scaleform {
namespace GFx {
struct TagInfo
{
};
class Stream : public LogBase<Stream>
{
public:
    inline int   Tell();
private:
    Log*            pLog;
    ParseControl*   pParseControl;
    unsigned        ParseFlags;
    Ptr<File>       pInput;
    UByte           CurrentByte;
    StringDH        FileName;
    enum {
        Stream_TagStackSize = 2,
        Stream_BufferSize   = 512,
    };
    int             TagStack[Stream_TagStackSize];
    unsigned        TagStackEntryCount;
    unsigned        Pos;
    unsigned        DataSize;
    unsigned        FilePos;
    bool            ResyncFile;
    UByte*          pBuffer;
    unsigned        BufferSize;
    UByte           BuiltinBuffer[Stream_BufferSize];
};
int         Stream::Tell()
{
    return FilePos - DataSize + Pos;
}
}}
namespace Scaleform { namespace GFx {
class Task : public RefCountBase<Task, Stat_Default_Mem>
{
public:
    enum TaskType
    {
        Type_Computation    = 0x00010000,
        Type_IO             = 0x00020000,
        Type_Mask           = 0x00FF0000,
    };
    enum TaskId
    {
        Id_Unknown          = Type_Computation | 1,
        Id_MovieDecoding    = Type_Computation | 2,
        Id_MovieDataLoad    = Type_IO | 1,
        Id_MovieImageLoad   = Type_IO | 2,
        Id_MovieBind        = Type_IO | 3,
    };
protected:
    TaskId               ThisTaskId;
};
}}
namespace Scaleform {
namespace GFx {
class ExporterInfoImpl
{
    ExporterInfo SI;
    String Prefix;
    String SWFName;
public:
    Array<UInt32> CodeOffsets;
};
struct MovieHeaderData
{
    int                 Version;
    RectF               FrameRect;
    float               FPS;
    unsigned            FrameCount;
    unsigned            SWFFlags;
    ExporterInfoImpl    mExporterInfo;
};
struct SWFProcessInfo
{
    GFx::Stream      Stream;
    UInt32           FileStartPos;
    MovieHeaderData  Header;
    UInt16           FileAttributes;
};
class LoaderTask : public Task
{
protected:
    Ptr<LoadStates>         pLoadStates;
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
}
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry
{
};
}}}
namespace Scaleform { namespace Render {
namespace JPEG {
struct ExtraData : public RefCountBase<ExtraData, Stat_Default_Mem>
{
};
struct TablesHeader : public ExtraData
{
};
}}}
namespace Scaleform {
namespace GFx {
struct TempBindData;
class ImportData
{
};
struct ResourceDataNode
{
};
struct FontDataUseNode
{
};
struct FrameBindData
{
    unsigned            Frame;
    unsigned            BytesLoaded;
    unsigned            FontCount;
    unsigned            ImportCount;
    unsigned            ResourceCount;
    ImportData*         pImportData;
    FontDataUseNode*    pFontData;
    ResourceDataNode*   pResourceData;
    AtomicPtr<FrameBindData> pNextFrame;
};
class DataAllocator
{
    struct Block
    {
    };
    UByte*          pCurrent;
    UPInt           BytesLeft;
    Block*          pAllocations;
    MemoryHeap*     pHeap;
};
class LoadUpdateSync : public RefCountBase<LoadUpdateSync, StatMD_Other_Mem>
{
    Mutex           mMutex;
    WaitCondition   WC;
public:
    Mutex&          GetMutex()      { return mMutex; }
    void            UpdateNotify()  { WC.NotifyAll(); }
};
class MovieDataDef : public GFx::TimelineDef, public ResourceReport
{
public:
    struct DefBindingData
    {
        AtomicPtr<FrameBindData>    pFrameData;
        FrameBindData*              pFrameDataLast;
    };
    enum MovieLoadState
    {
        LS_Uninitialized,
        LS_LoadingFrames,
        LS_LoadFinished,
        LS_LoadCanceled,
        LS_LoadError
    };
    class LoadTaskDataBase : public RefCountBase<LoadTaskDataBase, StatMD_Other_Mem>
    {
    protected:
        DataAllocator        TagMemAllocator;
    };
    class LoadTaskData : public LoadTaskDataBase
    {
        friend class MovieBindProcess;
        MemoryHeap*         pHeap;
        Ptr<MemoryHeap>     pImageHeap;
        StringLH            FileURL;
        MovieHeaderData     Header;
        unsigned            FileAttributes;
        UByte*              pMetadata;
        unsigned            MetadataSize;
        MovieLoadState      LoadState;
        unsigned            LoadingFrame;
        bool       LoadingCanceled;
        unsigned            TagCount;
        Ptr<LoadUpdateSync> pFrameUpdate;
        DefBindingData      BindData;
    public:
        bool                FinishLoadingFrame(LoadProcess* plp, bool finished = 0);
    };
};
class ExecuteTag
{
};
}}
namespace Scaleform {
namespace GFx {
class LoadProcess : public LoaderTask, public LogBase<LoadProcess>
{
public:
    typedef MovieDataDef::LoadTaskData LoadTaskData;
private:
    unsigned                ParseFlags;
    Ptr<MovieBindProcess>   pBindProcess;
    Ptr<LoadTaskData>       pLoadData;
    MovieDataDef*           pDataDef_Unsafe;
    SWFProcessInfo          ProcessInfo;
    Ptr<Render::JPEG::TablesHeader> pJpegTables;
    unsigned                LoadFlags;
    TempBindData*           pTempBindData;
    unsigned                ImportDataCount;
    unsigned                ResourceDataCount;
    unsigned                FontDataCount;
    ImportData*          pImportDataLast;
    ImportData*          pImportData;
    ResourceDataNode*    pResourceData;
    ResourceDataNode*    pResourceDataLast;
    FontDataUseNode*     pFontData;
    FontDataUseNode*     pFontDataLast;
    enum LoadStateType
    {
        LS_LoadingRoot      = 0,
        LS_LoadingSprite    = 1,
        LS_LoadState_Count
    };
    LoadStateType           LoadState;
    TimelineIODef*           pTimelineDef;
    typedef ArrayConstPolicy<32, 16, false> SizePolicyType;
    typedef Array<ExecuteTag*, Stat_Default_Mem, SizePolicyType> ExecuteTagArrayType;
    ExecuteTagArrayType     FrameTags[LS_LoadState_Count];
    ExecuteTagArrayType     InitActionTags;
    unsigned                ASInitActionTagsNum;
    Stream*                 pAltStream;
public:
    const SWFProcessInfo&   GetProcessInfo() const     { return ProcessInfo; }
    inline  Stream* GetStream()          { return !pAltStream ? &ProcessInfo.Stream : pAltStream; }
    FrameBindData* CreateFrameBindData();
    void            CommitFrameTags();
};
}}
namespace Scaleform { namespace GFx {
bool    MovieDataDef::LoadTaskData::FinishLoadingFrame(LoadProcess *plp, bool finished)
{
    plp->CommitFrameTags();
    bool    success = true;
    FrameBindData* pfdata = plp->CreateFrameBindData();
    if (pfdata)
    {
        pfdata->Frame       = LoadingFrame;
        pfdata->BytesLoaded = plp->GetStream()->Tell() -
                              plp->GetProcessInfo().FileStartPos;
    }
    Mutex::Locker lock(&pFrameUpdate->GetMutex());
    if (pfdata)
    {
        if (!BindData.pFrameData)
            BindData.pFrameData = pfdata;
        else
            BindData.pFrameDataLast->pNextFrame = pfdata;
        BindData.pFrameDataLast = pfdata;
        LoadingFrame++;
        if (finished)
            LoadState = LS_LoadFinished;
    }
    else
    {
        LoadState = LS_LoadError;
        success   = false;
    }
    if (finished || !success)
        pFrameUpdate->UpdateNotify();
    return success;
}
}}
}   // namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_FinishLoadingFrame
