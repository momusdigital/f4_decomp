// Functions of Scaleform/gfx/GFx_FontGlyphPacker in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <string.h>
#include "shared/Matrix3x4.h"
#include "shared/HandleManager.h"
#include "shared/MemoryHeap.h"

// @f4 0x14239e310  Scaleform/kernel/SF_RefCount.h:438
// An object that counts its references through its second and third virtual functions.
class RefCountedInterface {
public:
    virtual void Unknown0();
    virtual void AddRef();
    virtual void Release();
};

// A counted reference to such an object.
struct InterfacePointer {
    InterfacePointer& Scaleform_Ptr_Scaleform_Render_Image_operator_assign_RawImage(const InterfacePointer& source);

    RefCountedInterface* object;
};

// Assignment: takes a reference to the source's object, lets go of the old one, and returns this pointer.
InterfacePointer& InterfacePointer::Scaleform_Ptr_Scaleform_Render_Image_operator_assign_RawImage(const InterfacePointer& source)
{
    if (source.object) {
        source.object->AddRef();
    }
    if (object) {
        object->Release();
    }
    object = source.object;
    return *this;
}

// @f4 0x14239e350  Scaleform/kernel/sf_hash.h:1156
extern "C" {
    bool Scaleform_GFx_IsEqualGeometry(void* param_rcx, void* param_rdx);
}

bool Scaleform_HashNode_operator_eq_FontGlyphPacker(void* self, void** src)
{
    void* ptr_rcx = *(void**)self;
    void* ptr_rdx = *src;

    if (ptr_rcx == ptr_rdx)
    {
        void* arg_rcx = *(void**)((uint8_t*)self + 8);
        void* arg_rdx = *(void**)((uint8_t*)src + 8);

        if (Scaleform_GFx_IsEqualGeometry(arg_rcx, arg_rdx))
        {
            return true;
        }
    }

    return false;
}

// @f4 0x14239e470  Scaleform/kernel/sf_hash.h:383
namespace ns_Scaleform_HashSetBase_GetAlt_FontGlyphPacker {
// src: reasoned (a key: a pointer and a 32-bit id)
struct GlyphGeometryKey
{
    uint64_t pointer; // 0x00
    uint64_t unk08;
    uint32_t id;      // 0x10
};

// src: reasoned (the table block: mask at 0x08, 0x30-byte entries from 0x20)
struct Table
{
    uint64_t unk00;
    uint64_t mask;    // 0x08
    uint8_t  unk10[0x10];
    uint8_t  entries[1]; // 0x20
};

// src: reasoned
struct Map
{
    void*   Scaleform_HashSetBase_GetAlt_FontGlyphPacker(const GlyphGeometryKey* key);
    int64_t Scaleform_HashSetBase_findIndexCore_FontGlyphPacker(const GlyphGeometryKey* key, uint64_t hash);

    Table* table; // 0x00
};

// The entry for the key, or NULL.
void* Map::Scaleform_HashSetBase_GetAlt_FontGlyphPacker(const GlyphGeometryKey* key)
{
    if (table)
    {
        int64_t index = Scaleform_HashSetBase_findIndexCore_FontGlyphPacker(key, (key->id ^ (key->pointer >> 6) ^ key->pointer) & table->mask);
        if (index >= 0)
            return table->entries + index * 0x30;
    }
    return NULL;
}
}   // namespace ns_Scaleform_HashSetBase_GetAlt_FontGlyphPacker

// @f4 0x14239e4d0  Scaleform/kernel/sf_hash.h:741
namespace ns_Scaleform_HashSetBase_add_FontGlyphPacker_GlyphGeometryKey_uint_HashsetCachedNodeEntry {
namespace Scaleform {

template <class T, int SID> struct AllocatorLH {};
template <class T, int SID> struct AllocatorGH {};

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

    __forceinline void operator=(const NodeRef& src) {
        First = *src.pFirst;
        Second = *src.pSecond;
    }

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

namespace GFx {
class FontGlyphPacker {
public:
    struct GlyphGeometryKey {
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
    };
};
}

typedef GFx::FontGlyphPacker::GlyphGeometryKey KeyT;
typedef HashNode<KeyT, uint32_t, KeyT> ValT;
typedef HashsetCachedNodeEntry<ValT, ValT::NodeHashF> EntryT;
typedef HashSetBase<ValT, ValT::NodeHashF, ValT::NodeAltHashF, AllocatorLH<KeyT, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x14239e4d0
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
}   // namespace ns_Scaleform_HashSetBase_add_FontGlyphPacker_GlyphGeometryKey_uint_HashsetCachedNodeEntry

// @f4 0x14239e670  Scaleform/kernel/sf_hash.h:741
namespace ns_Scaleform_HashSetBase_add_FontGlyphPacker_GlyphGeometryKey_uint_NodeRef {
namespace Scaleform {

template <class T, int SID> struct AllocatorLH {};
template <class T, int SID> struct AllocatorGH {};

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
        const uint8_t* p = reinterpret_cast<const uint8_t*>(&data);
        uint64_t h = 5381;
        uint64_t n = sizeof(T);
        while (n > 0) {
            h = h * 65599 + p[--n];
        }
        return h;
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

    __forceinline void operator=(const NodeRef& src) {
        First = *src.pFirst;
        Second = *src.pSecond;
    }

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

namespace GFx {
class FontGlyphPacker {
public:
    struct GlyphGeometryKey {
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
    };
};
}

typedef GFx::FontGlyphPacker::GlyphGeometryKey KeyT;
typedef HashNode<KeyT, uint32_t, KeyT> ValT;
typedef HashsetCachedNodeEntry<ValT, ValT::NodeHashF> EntryT;
typedef HashSetBase<ValT, ValT::NodeHashF, ValT::NodeAltHashF, AllocatorLH<KeyT, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x14239e670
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
}   // namespace ns_Scaleform_HashSetBase_add_FontGlyphPacker_GlyphGeometryKey_uint_NodeRef

// @f4 0x14239e880  Scaleform/kernel/sf_hash.h:700
namespace ns_Scaleform_HashSetBase_findIndexCore_FontGlyphPacker {
namespace Scaleform
{
namespace Render
{
class ShapeDataInterface;
}

namespace GFx
{
class FontResource;

bool IsEqualGeometry(const Render::ShapeDataInterface& shape1,
                     const Render::ShapeDataInterface& shape2);

namespace FontGlyphPacker
{
class GlyphGeometryKey
{
public:
    bool operator==(const GlyphGeometryKey& other) const
    {
        return pFont == other.pFont && IsEqualGeometry(*pShape, *other.pShape);
    }

private:
    const FontResource* pFont;
    const Render::ShapeDataInterface* pShape;
    unsigned long Hash;
};
}
}

template <class Key, int SID>
struct AllocatorLH
{
};

template <class Key, class Value, class Hash>
struct HashNode
{
    struct NodeHashF
    {
        size_t operator()(const HashNode& node) const { return Hash()(node.First); }
    };

    struct NodeAltHashF;

    Key First;
    Value Second;
};

template <class Node, class Hash>
class HashsetCachedNodeEntry
{
public:
    enum { Empty = -2, EndOfChain = -1 };

    intptr_t NextInChain;
    size_t HashValue;
    Node Value;
};

template <class Node, class Hash, class AltHash, class Allocator, class Entry>
class HashSetBase
{
private:
    template <class Key>
    intptr_t findIndexCore(const Key& key, size_t hashValue) const;

    struct TableType
    {
        size_t EntryCount;
        size_t SizeMask;

        Entry* Entries() { return reinterpret_cast<Entry*>(this + 1); }
    };

    TableType* pTable;
};

typedef GFx::FontGlyphPacker::GlyphGeometryKey GeometryKey;
typedef HashNode<GeometryKey, unsigned int, GeometryKey> GeometryNode;
typedef HashsetCachedNodeEntry<GeometryNode, GeometryNode::NodeHashF> GeometryEntry;
typedef HashSetBase<GeometryNode, GeometryNode::NodeHashF, GeometryNode::NodeAltHashF,
                    AllocatorLH<GeometryKey, 2>, GeometryEntry> GeometryHashSet;

// src: PC_PDB_2019 0x14239e880
template <>
template <>
intptr_t GeometryHashSet::findIndexCore<GeometryKey>(const GeometryKey& key, size_t hashValue) const
{
    intptr_t index = hashValue;
    const GeometryEntry* entry = &pTable->Entries()[index];

    if (entry->NextInChain != GeometryEntry::Empty && entry->HashValue == hashValue)
    {
        for (;;)
        {
            if (entry->HashValue == hashValue && entry->Value.First == key)
                return index;

            index = entry->NextInChain;
            if (index == GeometryEntry::EndOfChain)
                break;
            entry = &pTable->Entries()[index];
        }
    }

    return GeometryEntry::EndOfChain;
}
}
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_FontGlyphPacker

// @f4 0x14239eb20  Scaleform/gfx/GFx_FontGlyphPacker.cpp:168
namespace ns_Scaleform_GFx_FontGlyphPacker_ctor {
struct FontGlyphPacker;
struct FontPackParams;

struct FontGlyphPacker
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    FontPackParams* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
    int m24; // +0x24
    void* m28; // +0x28
    void* m30; // +0x30
    void* m38; // +0x38
    void* m40; // +0x40
    int m48; // +0x48
    int m4c; // +0x4c
    uint8_t pad50[0xd8];
    unsigned char m128; // +0x128
    uint8_t pad129[0x2cf];
    void* m3f8; // +0x3f8
    unsigned char m400; // +0x400
};

struct FontPackParams
{
    uint8_t pad0[0x18];
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
    int m24; // +0x24
};

extern unsigned char Scaleform_GFx_FontGlyphPacker_vftable[];
extern void* Scaleform_Memory_pGlobalHeap;
void* Scaleform_RefCountImpl_AddRef(void*);
void* Scaleform_Render_RectPacker_ctor(void*);
void* Scaleform_Render_Rasterizer_ctor(void*, void*);

FontGlyphPacker* Scaleform_GFx_FontGlyphPacker_ctor(FontGlyphPacker* apArg1, void* params, void* pimageCreator, void* plog, void* ptextureIdGen, void* fontHeap, bool threadedLoading)
{
    apArg1->m8 = 1;
    apArg1->m10 = (FontPackParams*)params;
    apArg1->m0 = Scaleform_GFx_FontGlyphPacker_vftable;
    (&apArg1->m18)[0] = 0x30;
    (&apArg1->m1c)[0] = 3;
    apArg1->m20 = 0x400;
    apArg1->m24 = 0x400;
    (&apArg1->m28)[0] = ptextureIdGen;
    if (pimageCreator != 0)
    {
        Scaleform_RefCountImpl_AddRef(pimageCreator);
    }
    apArg1->m30 = pimageCreator;
    if (plog != 0)
    {
        Scaleform_RefCountImpl_AddRef(plog);
    }
    (&apArg1->m38)[0] = plog;
    apArg1->m40 = fontHeap;
    Scaleform_Render_RectPacker_ctor(&apArg1->m48);
    Scaleform_Render_Rasterizer_ctor(&apArg1->m128, Scaleform_Memory_pGlobalHeap);
    apArg1->m3f8 = 0;
    FontPackParams* value5 = (&apArg1->m10)[0];
    apArg1->m400 = threadedLoading;
    if (0 != value5)
    {
        apArg1->m18 = value5->m18;
        apArg1->m1c = value5->m1c;
        apArg1->m20 = value5->m20;
        apArg1->m24 = value5->m24;
    }
    apArg1->m48 = apArg1->m20;
    apArg1->m4c = apArg1->m24;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_FontGlyphPacker_ctor

// @f4 0x14239eda0  Scaleform/kernel/sf_hash.h:1284
namespace ns_Scaleform_Hash_dtor_FontGlyphPacker {
struct Entry
{
    uint8_t unknown000[8];
    uint64_t count;
    int64_t unknown010;
    uint8_t unknown018[0x18];
};

struct Object
{
    Entry* buffer;
};

struct MemoryHeap
{
    virtual void unknown000() = 0;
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
    virtual void unknown060(Entry* buffer) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_Hash_dtor_FontGlyphPacker(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer[i].unknown010 != -2)
                object->buffer[i].unknown010 = -2;
        }
        Entry* buffer = object->buffer;
        Scaleform_Memory_pGlobalHeap->unknown060(buffer);
        object->buffer = NULL;
    }
}
}   // namespace ns_Scaleform_Hash_dtor_FontGlyphPacker

// @f4 0x14239ee00  Scaleform/kernel/sf_hash.h:1414
namespace ns_Scaleform_HashLH_dtor_FontGlyphPacker {
struct Entry
{
    uint8_t unknown000[8];
    uint64_t count;
    int64_t unknown010;
    uint8_t unknown018[0x18];
};

struct Object
{
    Entry* buffer;
};

struct MemoryHeap
{
    virtual void unknown000() = 0;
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
    virtual void unknown060(Entry* buffer) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashLH_dtor_FontGlyphPacker(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer[i].unknown010 != -2)
                object->buffer[i].unknown010 = -2;
        }
        Entry* buffer = object->buffer;
        Scaleform_Memory_pGlobalHeap->unknown060(buffer);
        object->buffer = NULL;
    }
}
}   // namespace ns_Scaleform_HashLH_dtor_FontGlyphPacker

// @f4 0x14239ee60  Scaleform/kernel/sf_hash.h:919
namespace ns_Scaleform_HashSet_dtor_FontGlyphPacker {
struct Entry
{
    uint8_t unknown000[8];
    uint64_t count;
    int64_t unknown010;
    uint8_t ArenaIsEmpty[0x18];
};

struct Object
{
    Entry* buffer;
};

struct MemoryHeap
{
    virtual void unknown000() = 0;
    virtual void CreateArena() = 0;
    virtual void DestroyArena() = 0;
    virtual void ArenaIsEmpty() = 0;
    virtual void CreateHeap() = 0;
    virtual void SetLimitHandler() = 0;
    virtual void SetLimit() = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void Realloc() = 0;
    virtual void Free(Entry* buffer) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashSet_dtor_FontGlyphPacker(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer[i].unknown010 != -2)
                object->buffer[i].unknown010 = -2;
        }
        Entry* buffer = object->buffer;
        Scaleform_Memory_pGlobalHeap->Free(buffer);
        object->buffer = NULL;
    }
}
}   // namespace ns_Scaleform_HashSet_dtor_FontGlyphPacker

// @f4 0x14239eec0  Scaleform/kernel/sf_hash.h:202
namespace ns_Scaleform_HashSetBase_dtor_FontGlyphPacker {
struct Entry
{
    uint8_t unknown000[8];
    uint64_t count;
    int64_t unknown010;
    uint8_t unknown018[0x18];
};

struct Object
{
    Entry* buffer;
};

struct MemoryHeap
{
    virtual void unknown000() = 0;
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
    virtual void unknown060(Entry* buffer) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashSetBase_dtor_FontGlyphPacker(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer[i].unknown010 != -2)
                object->buffer[i].unknown010 = -2;
        }
        Entry* buffer = object->buffer;
        Scaleform_Memory_pGlobalHeap->unknown060(buffer);
        object->buffer = NULL;
    }
}
}   // namespace ns_Scaleform_HashSetBase_dtor_FontGlyphPacker

// @f4 0x14239ef40  Scaleform/gfx/GFx_FontGlyphPacker.cpp:177
namespace ns_Scaleform_GFx_FontGlyphPacker_dtor {

class MemoryHeap
{
public:
    virtual void unk00();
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
    virtual void unk60(void* block);
};

extern HandleManager* Scaleform_Memory_pGlobalHeap;

struct TableEntry
{
    int64_t key;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct Table
{
    uint64_t unk00;
    uint64_t lastIndex;
    TableEntry entries[1];
};

struct TableRef
{
    Table* table;

    void Clear()
    {
        if (table)
        {
            uint64_t last = table->lastIndex;
            for (uint64_t index = 0; index <= last; ++index)
            {
                if (table->entries[index].key != -2)
                    table->entries[index].key = -2;
            }
            ((MemoryHeap*)Scaleform_Memory_pGlobalHeap)->unk60(table);
            table = 0;
        }
    }
};

struct FontGlyphPacker
{
    const void* vtable;
    uint64_t unk08;
    void* unk10;
    void* unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
    void* unk38;
    uint8_t unk40[0x20];
    uint64_t unk60;
    uint8_t unk68[0x20];
    uint8_t unk88[0x28];
    uint64_t unkB0;
    uint8_t unkB8[0x20];
    uint64_t unkD8;
    uint8_t unkE0[0x20];
    void* unk100;
    void* unk108;
    void* unk110;
    uint8_t unk118[0x10];
    const void* vtable128;
    uint8_t unk130[0x2c8];
    TableRef tableRef;
    uint8_t unk400[0x38];
};

extern const char Scaleform_GFx_FontGlyphPacker_vftable;
extern void* Scaleform_Render_TessBase_vftable;

void Scaleform_Render_LinearHeap_ClearAndRelease(void* member);
void Scaleform_ArrayPagedBase_ClearAndRelease_uint(void* member);
void Scaleform_ArrayPagedBase_ClearAndRelease_NodeType(void* member);
void Scaleform_ArrayPagedBase_ClearAndRelease_PackType(void* member);
void Scaleform_ArrayPagedBase_ClearAndRelease_RectType(void* member);
void Scaleform_RefCountImpl_Release(void* object);
void Scaleform_RefCountNTSImplCore_dtor(void* object);

void Scaleform_GFx_FontGlyphPacker_dtor(FontGlyphPacker* object)
{
    object->vtable = &Scaleform_GFx_FontGlyphPacker_vftable;
    object->tableRef.Clear();

    Scaleform_Render_LinearHeap_ClearAndRelease(&object->unk130);

    object->vtable128 = &Scaleform_Render_TessBase_vftable;
    Scaleform_ArrayPagedBase_ClearAndRelease_uint(&object->unk100);
    Scaleform_ArrayPagedBase_ClearAndRelease_NodeType(&object->unkD8);
    Scaleform_ArrayPagedBase_ClearAndRelease_PackType(&object->unkB0);
    Scaleform_ArrayPagedBase_ClearAndRelease_RectType(&object->unk88);
    Scaleform_ArrayPagedBase_ClearAndRelease_RectType(&object->unk60);

    if (object->unk38)
        Scaleform_RefCountImpl_Release(object->unk38);
    if (object->unk30)
        Scaleform_RefCountImpl_Release(object->unk30);

    Scaleform_RefCountNTSImplCore_dtor(object);
}
}   // namespace ns_Scaleform_GFx_FontGlyphPacker_dtor

// @f4 0x14239f030
namespace ns_Scaleform_Render_Rasterizer_dtor {
struct LinearHeap
{
	char data[0x8];
};

struct Rasterizer
{
	void** pVtable;
	LinearHeap LHeap;
};
void Scaleform_Render_LinearHeap_ClearAndRelease(void* apThis);
extern void* Scaleform_Render_TessBase_vftable[];

void Scaleform_Render_Rasterizer_dtor(Rasterizer* apThis)
{
	Scaleform_Render_LinearHeap_ClearAndRelease(&apThis->LHeap);
	apThis->pVtable = Scaleform_Render_TessBase_vftable;
}
}   // namespace ns_Scaleform_Render_Rasterizer_dtor

// @f4 0x14239f060
namespace ns_Scaleform_Render_RectPacker_dtor {
struct RectPacker;

struct Member18_Object
{
	char data[0x28];
};

struct Member40_Object
{
	char data[0x28];
};

struct Member68_Object
{
	char data[0x28];
};

struct Member90_Object
{
	char data[0x28];
};

struct Memberb8_Object
{
	char data[0x8];
};

struct RectPacker
{
	char pad00[0x18];
	Member18_Object k18;
	Member40_Object k40;
	Member68_Object k68;
	Member90_Object k90;
	Memberb8_Object kb8;
};

void Scaleform_ArrayPagedBase_ClearAndRelease_uint(void*);
void Scaleform_ArrayPagedBase_ClearAndRelease_NodeType(void*);
void Scaleform_ArrayPagedBase_ClearAndRelease_PackType(void*);
void Scaleform_ArrayPagedBase_ClearAndRelease_RectType(void*);

void Scaleform_Render_RectPacker_dtor(RectPacker* apThis)
{
	Scaleform_ArrayPagedBase_ClearAndRelease_uint(&apThis->kb8);
	Scaleform_ArrayPagedBase_ClearAndRelease_NodeType(&apThis->k90);
	Scaleform_ArrayPagedBase_ClearAndRelease_PackType(&apThis->k68);
	Scaleform_ArrayPagedBase_ClearAndRelease_RectType(&apThis->k40);
	Scaleform_ArrayPagedBase_ClearAndRelease_RectType(&apThis->k18);
}
}   // namespace ns_Scaleform_Render_RectPacker_dtor

// @f4 0x14239f0e0  Scaleform/gfx/GFx_FontGlyphPacker.h:86
extern "C" {
    bool Scaleform_GFx_IsEqualGeometry(void* param_rcx, void* param_rdx);
}

bool Scaleform_GFx_FontGlyphPacker_GlyphGeometryKey_operator_eq(void* param_rcx, void** param_rdx)
{
    void* ptr_rcx = *(void**)param_rcx;
    void* ptr_rdx = *param_rdx;

    if (ptr_rcx == ptr_rdx)
    {
        void* arg_rcx = *(void**)((uint8_t*)param_rcx + 8);
        void* arg_rdx = *(void**)((uint8_t*)param_rdx + 8);

        if (Scaleform_GFx_IsEqualGeometry(arg_rcx, arg_rdx))
        {
            return true;
        }
    }

    return false;
}

// @f4 0x14239f1a0
namespace ns_Scaleform_RefCountBaseNTS_scalar_deleting_dtor_FontGlyphPacker {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountNTSImplCore_dtor(void* apThis);

void* Scaleform_RefCountBaseNTS_scalar_deleting_dtor_FontGlyphPacker(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountNTSImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_RefCountBaseNTS_scalar_deleting_dtor_FontGlyphPacker

// @f4 0x14239f1e0
namespace ns_Scaleform_GFx_FontGlyphPacker_scalar_deleting_dtor {
struct MemoryHeap
{
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual void Slot09() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Free(void* object) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_FontGlyphPacker_dtor(void* object);

// src: REASONED (destruction followed by optional storage release)
void* DestroyAndMaybeFreeObject(void* object, unsigned int flags)
{
    Scaleform_GFx_FontGlyphPacker_dtor(object);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(object);
    }
    return object;
}
}   // namespace ns_Scaleform_GFx_FontGlyphPacker_scalar_deleting_dtor

// @f4 0x14239f220  Scaleform/kernel/sf_hash.h:1300
struct Input {
  uint64_t value;
  uint64_t extraData;
  uint32_t extra;
};

struct LocalData {
  Input *input;
  void *data;
};

void Scaleform_HashSetBase_add_FontGlyphPacker(void *object, void *sameObject, LocalData *local,
                   uint64_t hash);

void Scaleform_Hash_Add_FontGlyphPacker(void *object, Input *input, void *data) {
  LocalData local;
  local.input = input;
  local.data = data;
  uint64_t hash = input->extra;
  hash ^= input->value >> 6;
  hash ^= input->value;
  Scaleform_HashSetBase_add_FontGlyphPacker(object, object, &local, hash);
}

// @f4 0x14239f260  Scaleform/render/Render_RectPacker.h:75
namespace ns_Scaleform_Render_RectPacker_AddRect {
// src: PC_PDB_2019 0x14239f260

namespace Scaleform {
typedef unsigned __int64 UPInt;
class MemoryHeap;

template <class T, int SID> struct AllocatorPagedLH_POD { MemoryHeap* pHeap; };

template <class T, int PageSh, int PtrPoolInc, class Allocator>
class ArrayPagedBase : public Allocator {
public:
    enum { PageSize = 1 << PageSh, PageMask = PageSize - 1 };
    void PushBack(const T& val)
    {
        UPInt page = Size >> PageSh;
        if (page >= NumPages)
            allocatePage(page);
        Pages[page][Size & PageMask] = val;
        ++Size;
    }
private:
    void allocatePage(UPInt nb);
    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T** Pages;
};

template <class T, int PageSh, int PtrPoolInc, int SID>
class ArrayPagedLH_POD : public ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedLH_POD<T, SID> > {};

namespace Render {
class RectPacker {
public:
    struct RectType { unsigned x; unsigned y; unsigned Id; };
    struct PackType { unsigned Width; unsigned Height; unsigned StartRect; unsigned NumRects; };
    struct NodeType { unsigned x, y, w, h, id, Child; };
    void AddRect(unsigned w, unsigned h, unsigned id);

    unsigned Width;
    unsigned Height;
    unsigned NumPacked;
    unsigned MinWidth;
    unsigned MinHeight;
    ArrayPagedLH_POD<RectType, 8, 64, 2> SrcRects;
    ArrayPagedLH_POD<RectType, 8, 64, 2> PackedRects;
    ArrayPagedLH_POD<PackType, 4, 16, 2> Packs;
    ArrayPagedLH_POD<NodeType, 8, 64, 2> PackTree;
    ArrayPagedLH_POD<unsigned, 6, 64, 2> Failed;
};

void RectPacker::AddRect(unsigned w, unsigned h, unsigned id)
{
    if (w && h && w <= Width && h <= Height)
    {
        RectType r;
        r.x = w;
        r.y = h;
        r.Id = id;
        SrcRects.PushBack(r);
    }
    else
    {
        Failed.PushBack(id);
    }
}
}
}
}   // namespace ns_Scaleform_Render_RectPacker_AddRect

// @f4 0x14239f330  Scaleform/kernel/sf_hash.h:414
namespace ns_Scaleform_HashSetBase_CheckExpand_FontGlyphPacker {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void Scaleform_HashSetBase_setRawCapacity_FontGlyphPacker(Container* object, void* context, uint64_t size);

void Scaleform_HashSetBase_CheckExpand_FontGlyphPacker(Container* object, void* pmemAddr)
{
    Data* data = object->data;
    if (data == NULL)
    {
        Scaleform_HashSetBase_setRawCapacity_FontGlyphPacker(object, pmemAddr, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    Scaleform_HashSetBase_setRawCapacity_FontGlyphPacker(object, pmemAddr, capacity * 2 + 2);
}
}   // namespace ns_Scaleform_HashSetBase_CheckExpand_FontGlyphPacker

// @f4 0x14239f380  Scaleform/kernel/sf_arraypaged.h:175
void Scaleform_ArrayPagedBase_Clear_uint(void* rcx)
{
    *(uintptr_t*)((uintptr_t)rcx + 8) = 0;
}

// @f4 0x14239f390  Scaleform/kernel/sf_arraypaged.h:175
void Scaleform_ArrayPagedBase_Clear_NodeType(void* rcx)
{
    *(uintptr_t*)((uintptr_t)rcx + 8) = 0;
}

// @f4 0x14239f3a0  Scaleform/kernel/sf_arraypaged.h:175
void Scaleform_ArrayPagedBase_Clear_PackType(void* rcx)
{
    *(uintptr_t*)((uintptr_t)rcx + 8) = 0;
}

// @f4 0x14239f3b0  Scaleform/kernel/sf_arraypaged.h:175
void Scaleform_ArrayPagedBase_Clear_RectType(void* rcx)
{
    *(uintptr_t*)((uintptr_t)rcx + 8) = 0;
}

// @f4 0x14239f3c0  Scaleform/kernel/sf_hash.h:1289
namespace ns_Scaleform_Hash_Clear_GFx {
struct Entry
{
    uint8_t unknown000[8];
    uint64_t count;
    int64_t unknown010;
    uint8_t unknown018[0x18];
};

struct Object
{
    Entry* buffer;
};

struct MemoryHeap
{
    virtual void unknown000() = 0;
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
    virtual void unknown060(Entry* buffer) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_Hash_Clear_GFx(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer[i].unknown010 != -2)
                object->buffer[i].unknown010 = -2;
        }
        Entry* buffer = object->buffer;
        Scaleform_Memory_pGlobalHeap->unknown060(buffer);
        object->buffer = NULL;
    }
}
}   // namespace ns_Scaleform_Hash_Clear_GFx

// @f4 0x14239f420  Scaleform/kernel/sf_hash.h:236
namespace ns_Scaleform_HashSetBase_Clear_FontGlyphPacker {

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// One hash set slot: chain link (-2 when empty), hash and a trivially destructible value.
struct HashEntry
{
    intptr_t nextInChain;
    uint64_t hashValue;   // 0x08
    uint8_t value[0x20];  // 0x10

    bool IsEmpty() const { return nextInChain == -2; }
    void Clear() { nextInChain = -2; }
};

// Entry table of a Scaleform hash set.
struct HashTable
{
    size_t entryCount;
    size_t sizeMask;      // 0x08
    HashEntry entries[1]; // 0x10

    HashEntry& E(size_t index) { return entries[index]; }
};

// Scaleform HashSetBase: a pointer to the entry table.
struct HashSetBase
{
    HashTable* table;

    void Clear();
};

// Clears every used entry, frees the table and leaves the set empty.
void HashSetBase::Clear()
{
    if (table)
    {
        for (size_t i = 0, n = table->sizeMask; i <= n; ++i)
        {
            HashEntry& entry = table->E(i);
            if (!entry.IsEmpty())
                entry.Clear();
        }
        Scaleform_Memory_pGlobalHeap->Free(table);
        table = 0;
    }
}
}   // namespace ns_Scaleform_HashSetBase_Clear_FontGlyphPacker

// @f4 0x14239f4b0  Scaleform/kernel/sf_arraypaged.h:155
namespace ns_Scaleform_ArrayPagedBase_ClearAndRelease_uint {
// The heap the engine allocates from.  src: reasoned name (the global heap the
// allocation helpers in this build share); its Free entry sits at vtable 0x60.
class IMemoryHeap {
public:
    virtual void* Allocate(size_t size, uint32_t alignment);
    virtual void* Reallocate(void* memory, size_t size, uint32_t alignment);
    virtual size_t GetSize();
    virtual size_t GetFreeSize();
    virtual size_t GetLargestFreeBlock();
    virtual size_t GetTotalFreeSize();
    virtual void SetFull();
    virtual void ClearFull();
    virtual const char* GetName();
    virtual void SetName(const char* name);
    virtual void* GetHandle();
    virtual void* GetParent();
    virtual void Free(void* memory);
};

extern IMemoryHeap* Scaleform_Memory_pGlobalHeap;

struct HeapPointerBlock {
    void* link00;
    void* link08;
    size_t count;
    void* link18;
    void** items;
};

void Scaleform_ArrayPagedBase_ClearAndRelease_uint(HeapPointerBlock* self)
{
    if (self->count != 0) {
        void** item = self->items + self->count - 1;
        for (; self->count != 0; --item) {
            --self->count;
            Scaleform_Memory_pGlobalHeap->Free(*item);
        }
        --self->count;
        Scaleform_Memory_pGlobalHeap->Free(self->items);
    }
    self->link18 = 0;
    self->count = 0;
    self->link08 = 0;
    self->items = 0;
}
}   // namespace ns_Scaleform_ArrayPagedBase_ClearAndRelease_uint

// @f4 0x14239f540  Scaleform/kernel/sf_arraypaged.h:155
namespace ns_Scaleform_ArrayPagedBase_ClearAndRelease_NodeType {
// The heap the engine allocates from.  src: reasoned name (the global heap the
// allocation helpers in this build share); its Free entry sits at vtable 0x60.
class IMemoryHeap {
public:
    virtual void* Allocate(size_t size, uint32_t alignment);
    virtual void* Reallocate(void* memory, size_t size, uint32_t alignment);
    virtual size_t GetSize();
    virtual size_t GetFreeSize();
    virtual size_t GetLargestFreeBlock();
    virtual size_t GetTotalFreeSize();
    virtual void SetFull();
    virtual void ClearFull();
    virtual const char* GetName();
    virtual void SetName(const char* name);
    virtual void* GetHandle();
    virtual void* GetParent();
    virtual void Free(void* memory);
};

extern IMemoryHeap* Scaleform_Memory_pGlobalHeap;

struct HeapPointerBlock {
    void* link00;
    void* link08;
    size_t count;
    void* link18;
    void** items;
};

void Scaleform_ArrayPagedBase_ClearAndRelease_NodeType(HeapPointerBlock* self)
{
    if (self->count != 0) {
        void** item = self->items + self->count - 1;
        for (; self->count != 0; --item) {
            --self->count;
            Scaleform_Memory_pGlobalHeap->Free(*item);
        }
        --self->count;
        Scaleform_Memory_pGlobalHeap->Free(self->items);
    }
    self->link18 = 0;
    self->count = 0;
    self->link08 = 0;
    self->items = 0;
}
}   // namespace ns_Scaleform_ArrayPagedBase_ClearAndRelease_NodeType

// @f4 0x14239f5d0  Scaleform/kernel/sf_arraypaged.h:155
namespace ns_Scaleform_ArrayPagedBase_ClearAndRelease_PackType {
// The heap the engine allocates from.  src: reasoned name (the global heap the
// allocation helpers in this build share); its Free entry sits at vtable 0x60.
class IMemoryHeap {
public:
    virtual void* Allocate(size_t size, uint32_t alignment);
    virtual void* Reallocate(void* memory, size_t size, uint32_t alignment);
    virtual size_t GetSize();
    virtual size_t GetFreeSize();
    virtual size_t GetLargestFreeBlock();
    virtual size_t GetTotalFreeSize();
    virtual void SetFull();
    virtual void ClearFull();
    virtual const char* GetName();
    virtual void SetName(const char* name);
    virtual void* GetHandle();
    virtual void* GetParent();
    virtual void Free(void* memory);
};

extern IMemoryHeap* Scaleform_Memory_pGlobalHeap;

struct HeapPointerBlock {
    void* link00;
    void* link08;
    size_t count;
    void* link18;
    void** items;
};

void Scaleform_ArrayPagedBase_ClearAndRelease_PackType(HeapPointerBlock* self)
{
    if (self->count != 0) {
        void** item = self->items + self->count - 1;
        for (; self->count != 0; --item) {
            --self->count;
            Scaleform_Memory_pGlobalHeap->Free(*item);
        }
        --self->count;
        Scaleform_Memory_pGlobalHeap->Free(self->items);
    }
    self->link18 = 0;
    self->count = 0;
    self->link08 = 0;
    self->items = 0;
}
}   // namespace ns_Scaleform_ArrayPagedBase_ClearAndRelease_PackType

// @f4 0x14239f660  Scaleform/kernel/sf_arraypaged.h:155
namespace ns_Scaleform_ArrayPagedBase_ClearAndRelease_RectType {
class MemoryHeap
{
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V10();
    virtual void V11();
    virtual void Free(void* memory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct PageArray
{
    void* unk00;
    size_t size;
    size_t numPages;
    size_t maxPages;
    void** pages;

    void Scaleform_ArrayPagedBase_ClearAndRelease_RectType();
};

void PageArray::Scaleform_ArrayPagedBase_ClearAndRelease_RectType()
{
    if (numPages)
    {
        void** page = pages + numPages - 1;
        while (numPages--)
        {
            Scaleform_Memory_pGlobalHeap->Free(*page);
            --page;
        }
        Scaleform_Memory_pGlobalHeap->Free(pages);
    }
    size = numPages = maxPages = 0;
    pages = 0;
}
}   // namespace ns_Scaleform_ArrayPagedBase_ClearAndRelease_RectType

// @f4 0x14239fa60  Scaleform/gfx/GFx_FontGlyphPacker.cpp:614
namespace ns_Scaleform_GFx_GFx_GenerateFontBitmaps {
// The engine's generic allocator singleton.  src: reasoned name
struct AllocatorVtbl {
    void* entries[10];                                                  // 0x00..0x48
    void* (__fastcall* allocate)(void* self, uint32_t size, uint32_t align);  // 0x50
};

struct Allocator {
    AllocatorVtbl* vtbl;  // 0x00
};

extern "C" Allocator* Scaleform_Memory_pGlobalHeap;

// Builds the request object and returns it (or null).  src: reasoned name
extern "C" void* Scaleform_GFx_FontGlyphPacker_ctor(void* self, void* target, void* a3, void* a4,
                               void* a5, void* a6, uint8_t a7);
// Dispatches the finished request.  src: reasoned name
extern "C" void Scaleform_GFx_FontGlyphPacker_GenerateFontBitmaps(void* request, void* a2);
// Drops one reference on the request.  src: reasoned name
extern "C" void Scaleform_RefCountNTSImpl_Release(void* request);

// Creates a request object for the caller and hands it to the dispatcher.
// src: reasoned name
void Scaleform_GFx_GFx_GenerateFontBitmaps(void* params, void* fonts, void* pimageCreator, void* plog, void* pidGenerator, void* fontHeap, bool threadedLoading)
{
    if (params == NULL)
        return;
    if (pimageCreator == NULL)
        return;

    Allocator* allocator = Scaleform_Memory_pGlobalHeap;
    void* request = allocator->vtbl->allocate(allocator, 0x408, 0);
    if (request != NULL)
        request = Scaleform_GFx_FontGlyphPacker_ctor(request, params, pimageCreator, plog, pidGenerator, fontHeap, threadedLoading);
    else
        request = NULL;

    Scaleform_GFx_FontGlyphPacker_GenerateFontBitmaps(request, fonts);
    if (request != NULL)
        Scaleform_RefCountNTSImpl_Release(request);
}
}   // namespace ns_Scaleform_GFx_GFx_GenerateFontBitmaps

// @f4 0x14239fd20  Scaleform/kernel/sf_hash.h:1349
namespace ns_Scaleform_Hash_Get_FontGlyphPacker {
struct GlyphGeometryKey
{
    uint64_t id;            // 0x00
    uint64_t pad08;         // 0x08
    uint32_t extra;         // 0x10
};

struct Entry
{
    char pad00[0x18];
    uint64_t value;         // 0x18
    char pad20[0x10];
};

struct Header
{
    uint64_t pad00;
    uint64_t mask;          // 0x08
    char pad10[0x10];
    Entry entries[1]; // 0x20
};

struct Table;
int64_t Scaleform_HashSetBase_findIndexCore_FontGlyphPacker(Table* self, const GlyphGeometryKey* key, uint64_t hash);

struct Table
{
    void* Scaleform_Hash_Get_FontGlyphPacker(const GlyphGeometryKey* key);

    Header* header;   // 0x00
};

void* Table::Scaleform_Hash_Get_FontGlyphPacker(const GlyphGeometryKey* key)
{
    if (header)
    {
        int64_t index = Scaleform_HashSetBase_findIndexCore_FontGlyphPacker(this, key, (key->extra ^ (key->id >> 6) ^ key->id) & header->mask);
        if (index >= 0)
        {
            Entry* e = header->entries + index;
            if (e)
                return &e->value;
        }
    }
    return 0;
}
}   // namespace ns_Scaleform_Hash_Get_FontGlyphPacker

// @f4 0x1423a00f0  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_FontGlyphPacker {
// Scaleform is built against the static C runtime: memmove is called directly, not through the import table, so this
// unit declares it itself instead of including the CRT headers (f4_common.h includes <string.h>, whose dllimport
// declaration gives the import-table call). Placement new is declared here for the same reason.
extern "C" void* __cdecl memmove(void* dst, const void* src, size_t count);

inline void* __cdecl operator new(size_t, void* where) { return where; }
inline void __cdecl operator delete(void*, void*) {}

// Scaleform array storage (SF_Array.h): appending one packed-glyph record.
namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned char UByte;

struct AllocInfo
{
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
    unsigned StatId;
};

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAligned(UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

class Memory
{
public:
    static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
    {
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info);
    }
    static void* Alloc(UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }
    static void* AllocInHeap(MemoryHeap* heap, UPInt size, const AllocInfo& info) { return heap->Alloc(size, &info); }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

class RefCountNTSImpl
{
public:
    virtual ~RefCountNTSImpl();
    void AddRef() const { ++RefCount; }
    void Release() const;

    mutable int RefCount;
};

template <class C>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    Ptr(const Ptr& src)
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

    C* pObject;
};

template <class T>
struct ConstructorMov
{
    static void Construct(void* p) { ::new (p) T(); }
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        UByte* pdata = (UByte*)p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void Destruct(T* p) { p->~T(); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
    static void CopyArrayForward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
    static void CopyArrayBackward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
};

template <class T, int SID = 2>
struct AllocatorGH : ConstructorMov<T>
{
    static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorDH : ConstructorMov<T>
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap(pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorDH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Construct(void* p) {}
    static void Construct(void* p, const T& source) { *(T*)p = source; }
    static void ConstructArray(void*, UPInt) {}
    static void Destruct(T*) {}
    static void DestructArray(T*, UPInt) {}
    static void CopyArrayForward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
    static void CopyArrayBackward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
};

template <class T, int SID = 2>
struct AllocatorLH : ConstructorMov<T>
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const { return 4; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return 0; }

    UPInt Capacity;
};

template <int MinCapacity = 0, int Granularity = 4, int NeverShrink = 0>
struct ArrayConstPolicy
{
    ArrayConstPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return MinCapacity; }
    UPInt GetGranularity() const { return Granularity; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return NeverShrink != 0; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;
    typedef Allocator AllocatorType;

    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
            return;

        if (newCapacity < Policy.GetMinCapacity())
            newCapacity = Policy.GetMinCapacity();

        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
            }
            Policy.SetCapacity(newCapacity);
        }
    }

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }

    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(pHeap, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }

    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }

    const void* pHeap;
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::BaseType::ValueType ValueType;

    void Clear() { Data.ResizeNoConstruct(&Data, 0); }

    void PushBack(const ValueType& val) { Data.PushBack(val); }

    void InsertAt(UPInt index, const ValueType& val)
    {
        Data.Resize(Data.Size + 1);
        if (index < Data.Size - 1)
        {
            ArrayData::AllocatorType::CopyArrayBackward(Data.Data + index + 1, Data.Data + index, Data.Size - 1 - index);
        }
        ArrayData::AllocatorType::Construct(Data.Data + index, val);
    }

    void InsertMultipleAt(UPInt index, UPInt num, const ValueType& val)
    {
        Data.Resize(Data.Size + num);
        if (index < Data.Size - num)
        {
            ArrayData::AllocatorType::CopyArrayBackward(Data.Data + index + num, Data.Data + index, Data.Size - num - index);
        }
        for (UPInt i = 0; i < num; ++i)
            ArrayData::AllocatorType::Construct(Data.Data + index + i, val);
    }

    void RemoveAt(UPInt index)
    {
        if (Data.Size == 1)
        {
            Clear();
        }
        else
        {
            ArrayData::AllocatorType::Destruct(Data.Data + index);
            ArrayData::AllocatorType::CopyArrayForward(Data.Data + index, Data.Data + index + 1, Data.Size - 1 - index);
            --Data.Size;
        }
    }

    void RemoveMultipleAt(UPInt index, UPInt num)
    {
        if (Data.Size == num)
        {
            Clear();
        }
        else
        {
            ArrayData::AllocatorType::DestructArray(Data.Data + index, num);
            ArrayData::AllocatorType::CopyArrayForward(Data.Data + index, Data.Data + index + num, Data.Size - num - index);
            Data.Size -= num;
        }
    }

    ArrayData Data;
};

namespace Render {
template <class T>
class Point
{
public:
    Point() {}
    Point(const Point& pt) { SetPoint(pt.x, pt.y); }
    void SetPoint(T x_, T y_) { x = x_; y = y_; }
    T x;
    T y;
};

template <class T>
class Rect
{
public:
    Rect() {}
    Rect(const Rect& r) { SetRect(r.x1, r.y1, r.x2, r.y2); }
    void SetRect(T l, T t, T r_, T b) { x1 = l; y1 = t; x2 = r_; y2 = b; }
    T x1;
    T y1;
    T x2;
    T y2;
};
}

namespace GFx {
class FontGlyphPacker
{
public:
    struct GlyphInfo
    {
        GlyphInfo(const GlyphInfo& g) : pGlyph(g.pGlyph), Index(g.Index), Flags(g.Flags), TextureId(g.TextureId), Bounds(g.Bounds), Origin(g.Origin) {}

        void* pGlyph;   // field names not known
        unsigned Index;
        unsigned Flags;
        unsigned TextureId;
        unsigned Unk14;
        UPInt Unk18;
        Render::Rect<float> Bounds;
        Render::Point<float> Origin;
        UPInt Unk38;
    };
};
}

// src: PC_PDB_2019 0x1423a00f0
template void ArrayData<GFx::FontGlyphPacker::GlyphInfo, AllocatorGH<GFx::FontGlyphPacker::GlyphInfo, 2>, ArrayDefaultPolicy>::PushBack(const GFx::FontGlyphPacker::GlyphInfo& val);

}
}   // namespace ns_Scaleform_ArrayData_PushBack_FontGlyphPacker

// @f4 0x1423a01b0  Scaleform/kernel/sf_arraypaged.h:181
namespace ns_Scaleform_ArrayPagedBase_PushBack_uint {
struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t blockCount;
    uint8_t unknown018[0x8];
    uint32_t** blocks;
};

void Scaleform_ArrayPagedBase_allocatePage_uint(Object* object, uint64_t blockIndex);

void Scaleform_ArrayPagedBase_PushBack_uint(Object* object, const uint32_t* val)
{
    uint64_t blockIndex = object->count >> 6;
    if (blockIndex >= object->blockCount)
        Scaleform_ArrayPagedBase_allocatePage_uint(object, blockIndex);
    uint32_t slot = (uint32_t)object->count & 0x3f;
    object->blocks[blockIndex][slot] = *val;
    object->count++;
}
}   // namespace ns_Scaleform_ArrayPagedBase_PushBack_uint

// @f4 0x1423a0210  Scaleform/kernel/sf_arraypaged.h:181
extern void Scaleform_ArrayPagedBase_allocatePage_RectType(uint64_t, uint64_t);

void Scaleform_ArrayPagedBase_PushBack_RectType(int64_t self,uint32_t *val)
{
  uint32_t *value1;
  uint64_t value2;

  value2 = *(uint64_t *)(self + 8) >> 8;
  if (value2 >= *(uint64_t *)(self + 0x10)) {
    Scaleform_ArrayPagedBase_allocatePage_RectType((uint64_t)(self), (uint64_t)(value2));
  }
  value1 = (uint32_t *)
           (*(int64_t *)(*(int64_t *)(self + 0x20) + value2 * 8) +
           (uint64_t)*(uint8_t *)(self + 8) * 0xc);
  *value1 = *val;
  value1[1] = val[1];
  value1[2] = val[2];
  *(int64_t *)(self + 8) = *(int64_t *)(self + 8) + 1;
  return;
}

// @f4 0x1423a02b0  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_FontGlyphPacker {
namespace Scaleform {

typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
    unsigned StatId;
};

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAligned(UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

class Memory
{
public:
    static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
    {
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info);
    }
    static void* Alloc(UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }
    static void* AllocInHeap(MemoryHeap* heap, UPInt size, const AllocInfo& info) { return heap->Alloc(size, &info); }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class T, int SID = 2>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return 4; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return 0; }

    UPInt Capacity;
};

template <int MinCapacity = 0, int Granularity = 4, int NeverShrink = 0>
struct ArrayConstPolicy
{
    ArrayConstPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return Granularity; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return NeverShrink != 0; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
            return;

        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
            }
            Policy.SetCapacity(newCapacity);
        }
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

}

namespace Scaleform { namespace GFx { namespace FontGlyphPacker { struct GlyphInfo { char pad[64]; }; }}}
namespace Scaleform {

// src: PC_PDB_2019 0x1423a02b0
template void ArrayDataBase<GFx::FontGlyphPacker::GlyphInfo, AllocatorGH<GFx::FontGlyphPacker::GlyphInfo, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity);

}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_FontGlyphPacker

// @f4 0x1423a0350  Scaleform/kernel/sf_array.h:176
// Sets the element count of a growable buffer, reallocating when it outgrows or shrinks well below its capacity.
struct GrowBuffer
{
    void* data;
    unsigned long long size;
    unsigned long long capacity;
};

void Scaleform_ArrayDataBase_Reserve_FontGlyphPacker(GrowBuffer* buffer, void* context, unsigned long long newCapacity);

void Scaleform_ArrayDataBase_ResizeNoConstruct_FontGlyphPacker(GrowBuffer* buffer, void* context, unsigned long long count)
{
    if (count < buffer->size) {
        if (count < (buffer->capacity >> 1)) {
            Scaleform_ArrayDataBase_Reserve_FontGlyphPacker(buffer, context, count);
        }
    } else if (count > buffer->capacity) {
        Scaleform_ArrayDataBase_Reserve_FontGlyphPacker(buffer, context, count + (count >> 2));
    }
    buffer->size = count;
}

// @f4 0x1423a0430  Scaleform/kernel/sf_arraypaged.h:394
namespace ns_Scaleform_ArrayPagedBase_acquireDataPtr_uint {
struct Element
{
    uint32_t unknown000;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    Element** blocks;
};

void Scaleform_ArrayPagedBase_allocatePage_uint(Object* object, uint64_t blockIndex);

Element* Scaleform_ArrayPagedBase_acquireDataPtr_uint(Object* object)
{
    uint64_t blockIndex = object->count >> 6;
    if (blockIndex >= object->capacity)
    {
        Scaleform_ArrayPagedBase_allocatePage_uint(object, blockIndex);
    }
    uint32_t count = (uint32_t)object->count;
    Element* block = object->blocks[blockIndex];
    return &block[count & 0x3f];
}
}   // namespace ns_Scaleform_ArrayPagedBase_acquireDataPtr_uint

// @f4 0x1423a0470  Scaleform/kernel/sf_arraypaged.h:394
namespace ns_Scaleform_ArrayPagedBase_acquireDataPtr_RectType {
struct Table {
    char pad00[8];
    uint64_t key;
    uint64_t count;
    char pad18[8];
    void** slots;
};

void Scaleform_ArrayPagedBase_allocatePage_RectType(Table*, uint64_t);

void* Scaleform_ArrayPagedBase_acquireDataPtr_RectType(Table* self)
{
    uint64_t index = self->key >> 8;
    if (index >= self->count)
        Scaleform_ArrayPagedBase_allocatePage_RectType(self, index);
    uint64_t part = (uint8_t)self->key;
    return (uint8_t*)self->slots[index] + part * 12;
}
}   // namespace ns_Scaleform_ArrayPagedBase_acquireDataPtr_RectType

// @f4 0x1423a04c0  Scaleform/kernel/sf_arraypaged.h:372
namespace ns_Scaleform_ArrayPagedBase_allocatePage_uint {
class MemoryHeap
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10();
    virtual void* Reallocate(void* data, uint64_t size);                    // 0x58
    virtual void v12(); virtual void v13();
    virtual void* Allocate(void* owner, uint64_t size, uint32_t* event);    // 0x70
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct PagedArray
{
    uint64_t pad00;
    uint64_t pad08;
    uint64_t count;         // 0x10
    uint64_t capacity;      // 0x18
    void** pages;           // 0x20

    void Scaleform_ArrayPagedBase_allocatePage_uint(uint64_t index);
};

void PagedArray::Scaleform_ArrayPagedBase_allocatePage_uint(uint64_t nb)
{
    uint32_t event;
    if (nb >= capacity)
    {
        if (pages)
        {
            pages = (void**)Scaleform_Memory_pGlobalHeap->Reallocate(pages, capacity * 8 + 0x200);
        }
        else
        {
            event = 2;
            pages = (void**)Scaleform_Memory_pGlobalHeap->Allocate(this, 0x200, &event);
        }
        capacity += 0x40;
    }
    event = 2;
    pages[nb] = Scaleform_Memory_pGlobalHeap->Allocate(this, 0x100, &event);
    ++count;
}
}   // namespace ns_Scaleform_ArrayPagedBase_allocatePage_uint

// @f4 0x1423a0560  Scaleform/kernel/sf_arraypaged.h:372
namespace ns_Scaleform_ArrayPagedBase_allocatePage_RectType {
// src: PC_PDB_2019 0x1423a0560
namespace Scaleform {

struct AllocInfo
{
    unsigned int StatId;
    AllocInfo(unsigned int statId) : StatId(statId) {}
};

class MemoryHeap
{
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4();
    virtual void V5(); virtual void V6(); virtual void V7(); virtual void V8(); virtual void V9();
    virtual void V10();
    virtual void* Realloc(void* oldPtr, unsigned __int64 newSize);                               // slot 11 (+0x58)
    virtual void V12(); virtual void V13();
    virtual void* AllocAutoHeap(const void* paddr, unsigned __int64 size, const AllocInfo& info); // slot 14 (+0x70)
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap; // Memory::pGlobalHeap

namespace Scaleform {

namespace Render { class RectPacker { public: struct RectType { unsigned int x, y, Id; }; }; }

template <class T, int SID> class AllocatorPagedLH_POD
{
public:
    static void* Alloc(const void* pheapAddr, unsigned __int64 size) { return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, unsigned __int64 newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
};

template <class T, int PageSh, int PtrPoolInc, class Allocator> class ArrayPagedBase : public Allocator
{
public:
    enum { PageSize = 1 << PageSh };
    void* pad00[2];
    unsigned __int64 NumPages;  // +0x10
    unsigned __int64 MaxPages;  // +0x18
    T** Pages;                  // +0x20
private:
    void allocatePage(unsigned __int64 nb);
};

template <class T, int PageSh, int PtrPoolInc, class Allocator>
void ArrayPagedBase<T, PageSh, PtrPoolInc, Allocator>::allocatePage(unsigned __int64 nb)
{
    if (nb >= MaxPages)
    {
        if (Pages)
            Pages = (T**)Allocator::Realloc(Pages, (MaxPages + PtrPoolInc) * sizeof(T*));
        else
            Pages = (T**)Allocator::Alloc(this, PtrPoolInc * sizeof(T*));
        MaxPages += PtrPoolInc;
    }
    Pages[nb] = (T*)Allocator::Alloc(this, PageSize * sizeof(T));
    ++NumPages;
}

template class ArrayPagedBase<Render::RectPacker::RectType, 8, 64, AllocatorPagedLH_POD<Render::RectPacker::RectType, 2> >;

}
}   // namespace ns_Scaleform_ArrayPagedBase_allocatePage_RectType

// @f4 0x1423a1280  Scaleform/gfx/GFx_FontGlyphPacker.cpp:255
namespace ns_Scaleform_GFx_FontGlyphPacker_packGlyphRects_uint {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_FontGlyphPacker.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1423a1280
extern "C" float floorf(float x);
extern "C" float ceilf(float x);
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned long       UInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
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
class Stat
{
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
template<class T>
class ConstructorCPP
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
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    ValueType& operator [] (UPInt index)
    {
        return Data.Data[index];
    }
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
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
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
namespace Scaleform { namespace Render {
template <class T>
class Point
{
public:
    T   x;
    T   y;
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
    float y1, x2, y2;
};
}}
namespace Scaleform {
class Log : public RefCountBase<Log, Stat_Default_Mem>
{
};
}
namespace Scaleform {
class String
{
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
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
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
namespace Scaleform { namespace GFx {
class ResourceId
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
};
}}
namespace Scaleform { namespace Render { namespace Text {
class WordWrapHelper
{
};
}}}
namespace Scaleform { namespace Render {
class Image;
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
}}
namespace Scaleform { namespace Render {
struct ShapePosInfo
{
};
enum ShapePathType
{
    Shape_NewPath  = 1,
    Shape_NewLayer = 2,
    Shape_EndShape = 0
};
enum PathEdgeType
{
    Edge_LineTo  = 1,
    Edge_QuadTo  = 2,
    Edge_CubicTo = 3,
    Edge_EndPath = 0,
    Edge_MaxCoord = 6
};
class ShapeDataInterface : public RefCountBase<ShapeDataInterface, StatRender_TreeCache_Mem>
{
};
}}
namespace Scaleform { namespace Render {
class Font : public RefCountBase<Font, StatRender_Font_Mem>
{
};
}}
namespace Scaleform {
namespace GFx {
class   ImageCreator;
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class FontPackParams : public State
{
public:
    struct TextureConfig
    {
        int     NominalSize;
        int     TextureWidth, TextureHeight;
    };
};
}}
namespace Scaleform { namespace Render {
struct TextureGlyph : public RefCountBase<TextureGlyph, Stat_Default_Mem>
{
};
}}
namespace Scaleform {
template<class T>
class ConstructorPagedPOD : public ConstructorPOD<T>
{
public:
    static void DestructArrayPaged (T**, UPInt, UPInt, UPInt, UPInt) {}
};
template<class T, int SID> struct AllocatorPagedLH_POD : AllocatorBaseLH<SID>, ConstructorPagedPOD<T> {};
template<class T, int PageSh, int PtrPoolInc, class Allocator>
class ArrayPagedBase : public Allocator
{
public:
    enum PageConsts
    {
        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };
    void Clear()
    {
        Allocator::DestructArrayPaged(Pages, 0, Size, PageShift, PageMask);
        Size = 0;
    }
    UPInt GetSize() const
    {
        return Size;
    }
    const T& operator [] (UPInt i) const
    {
        return Pages[i >> PageShift][i & PageMask];
    }
private:
    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T**   Pages;
};
template<class T, int PageSh=6, int PtrPoolInc=64, int SID=Stat_Default_Mem>
class ArrayPagedLH_POD :
    public ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedLH_POD<T, SID> >
{
};
}
namespace Scaleform {
namespace GFx {
class FontResource : public Resource
{
};
}}
namespace Scaleform { namespace Render {
class RectPacker
{
    enum { SID = Stat_Default_Mem };
public:
    struct RectType
    {
        unsigned x, y, Id;
    };
    struct PackType
    {
        unsigned StartRect;
        unsigned NumRects;
    };
    void Clear()
    {
        SrcRects.Clear();
        PackedRects.Clear();
        Packs.Clear();
        PackTree.Clear();
        Failed.Clear();
    }
    void AddRect(unsigned w, unsigned h, unsigned id);
    void Pack();
    UPInt           GetNumPacks()          const { return Packs.GetSize(); }
    const PackType& GetPack(UPInt packIdx) const { return Packs[packIdx]; }
    const RectType& GetRect(const PackType& pack, unsigned rectIdx) const
    {
        return PackedRects[pack.StartRect + rectIdx];
    }
private:
    struct NodeType
    {
    };
    unsigned                                Width;
    unsigned                                Height;
    unsigned                                NumPacked;
    unsigned                                MinWidth;
    unsigned                                MinHeight;
    ArrayPagedLH_POD<RectType, 8, 64, SID>  SrcRects;
    ArrayPagedLH_POD<RectType, 8, 64, SID>  PackedRects;
    ArrayPagedLH_POD<PackType, 4, 16, SID>  Packs;
    ArrayPagedLH_POD<NodeType, 8, 64, SID>  PackTree;
    ArrayPagedLH_POD<unsigned, 6, 64, SID>  Failed;
};
}}
namespace Scaleform { namespace Render {
class TessBase
{
};
}}
namespace Scaleform { namespace GFx {
using namespace Render;
}}
namespace Scaleform { namespace GFx {
class FontGlyphPacker : public RefCountBaseNTS<FontGlyphPacker, Stat_Default_Mem>
{
    struct GlyphInfo
    {
        FontResource*   pFont;
        unsigned        GlyphIndex;
        unsigned        GlyphReuse;
        unsigned        TextureIdx;
        RectF           Bounds;
        Render::PointF  Origin;
    };
private:
    unsigned packGlyphRects(Array<GlyphInfo>* glyphs,
                        unsigned start, unsigned end, unsigned texIdx);
    FontPackParams*                 pFontPackParams;
    FontPackParams::TextureConfig   PackTextureConfig;
    ResourceId*                     pTextureIdGen;
    Ptr<ImageCreator>               pImageCreator;
    Ptr<Log>                        pLog;
    MemoryHeap*                     pFontHeap;
    Render::RectPacker              Packer;
};
}}
namespace Scaleform { namespace GFx {
unsigned FontGlyphPacker::packGlyphRects(Array<GlyphInfo>* glyphs,
                                         unsigned start, unsigned end, unsigned texIdx)
{
    Packer.Clear();
    unsigned i, j, w, h;
    for (i = start; i < end; i++)
    {
        const GlyphInfo& gi = (*glyphs)[i];
        if(gi.GlyphReuse == ~0U)
        {
            w = int(ceilf(gi.Bounds.x2) - floorf(gi.Bounds.x1));
            h = int(ceilf(gi.Bounds.y2) - floorf(gi.Bounds.y1));
            Packer.AddRect(w, h, i);
        }
    }
    Packer.Pack();
    for (i = 0; i < Packer.GetNumPacks(); i++)
    {
        const Render::RectPacker::PackType& pack = Packer.GetPack(i);
        for(j = 0; j < pack.NumRects; j++)
        {
            const Render::RectPacker::RectType& rect = Packer.GetRect(pack, j);
            GlyphInfo& gi = (*glyphs)[rect.Id];
            w = unsigned(ceilf(gi.Bounds.x2) - floorf(gi.Bounds.x1));
            h = unsigned(ceilf(gi.Bounds.y2) - floorf(gi.Bounds.y1));
            gi.Origin.x   = float(rect.x) - gi.Bounds.x1;
            gi.Origin.y   = float(rect.y) - gi.Bounds.y1;
            gi.Bounds.x1  = float(rect.x);
            gi.Bounds.y1  = float(rect.y);
            gi.Bounds.x2  = float(rect.x + w);
            gi.Bounds.y2  = float(rect.y + h);
            gi.TextureIdx = texIdx + i;
        }
    }
    return (unsigned)(texIdx + Packer.GetNumPacks());
}
}}
}   // namespace ns_Scaleform_GFx_FontGlyphPacker_packGlyphRects_uint

// @f4 0x1423a18c0  Scaleform/kernel/sf_hash.h:829
namespace ns_Scaleform_HashSetBase_setRawCapacity_FontGlyphPacker {
// src: PC_PDB_2019 0x1423a18c0

extern "C" void Scaleform_RefCountImpl_Release(void* p);

namespace Scaleform {
namespace Alg {
uint8_t UpperBit(size_t val);
}

struct AllocInfo {
    uint32_t StatId;
    __forceinline AllocInfo(uint32_t id) : StatId(id) {}
};

class MemoryHeap {
public:
    virtual void vfn00();
    virtual void vfn01();
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void vfn05();
    virtual void vfn06();
    virtual void vfn07();
    virtual void vfn08();
    virtual void vfn09();
    virtual void* Alloc(size_t size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, size_t newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAutoHeapAlign(const void* pthis, size_t size, size_t align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* pthis, size_t size, const AllocInfo* info = 0);
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

template <class T, int SID>
struct AllocatorLH {
    __forceinline static void* Alloc(const void* pheapAddr, size_t size) {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    __forceinline static void Free(void* ptr) {
        Scaleform_Memory_pGlobalHeap->Free(ptr);
    }
};

template <class T, int SID>
struct AllocatorGH {
    __forceinline static void* Alloc(void*, size_t size) {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
    }
    __forceinline static void Free(void* ptr) {
        if (ptr) {
            Scaleform_Memory_pGlobalHeap->Free(ptr);
        }
    }
};

template <class T, int SID>
struct AllocatorDH {
    __forceinline static void* Alloc(void* pheapAddr, size_t size) {
        AllocInfo info(SID);
        return pheapAddr->Alloc(size, &info);
    }
    __forceinline static void Free(void* ptr) {
        Scaleform_Memory_pGlobalHeap->Free(ptr);
    }
};

template <class C>
class Ptr {
public:
    C* pObject;
    __forceinline ~Ptr() {
        if (pObject) {
            Scaleform_RefCountImpl_Release(pObject);
        }
    }
};

template <class T>
class FixedSizeHash {
public:
    __forceinline size_t operator()(const T& data) const {
        size_t size = sizeof(T);
        const uint8_t* p = reinterpret_cast<const uint8_t*>(&data);
        size_t hash = 5381;
        while (size > 0) {
            --size;
            hash = hash * 65599 + p[size];
        }
        return hash;
    }
};

template <class T>
class IdentityHash {
public:
    __forceinline size_t operator()(const T& data) const {
        return (size_t)data;
    }
};

template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;

    struct NodeHashF {
        __forceinline size_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class C, class HashF>
class HashsetCachedNodeEntry {
public:
    ptrdiff_t NextInChain;
    size_t HashValue;
    C Value;

    __forceinline bool IsEmpty() const { return NextInChain == -2; }
    __forceinline void Free() {
        Value.~C();
        NextInChain = -2;
    }
};

template <class C, class HashF>
class HashsetCachedEntry {
public:
    ptrdiff_t NextInChain;
    size_t HashValue;
    C Value;

    __forceinline bool IsEmpty() const { return NextInChain == -2; }
    __forceinline void Free() {
        Value.~C();
        NextInChain = -2;
    }
};

template <class C, class HashF>
class HashsetNodeEntry {
public:
    ptrdiff_t NextInChain;
    C Value;

    __forceinline bool IsEmpty() const { return NextInChain == -2; }
    __forceinline void Free() {
        Value.~C();
        NextInChain = -2;
    }
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    enum { HashMinSize = 8 };
    struct TableType {
        size_t EntryCount;
        size_t SizeMask;
    };

    TableType* pTable;

    __forceinline HashSetBase() : pTable(0) {}

    __forceinline Entry& E(size_t index) {
        return *(reinterpret_cast<Entry*>(pTable + 1) + index);
    }

    void Clear();

private:
    template <class CRef>
    void add(void* pheapAddr, const CRef& key, size_t hashValue);
    void setRawCapacity(void* pheapAddr, size_t newSize);
};
}

namespace Scaleform { namespace GFx {
struct FontGlyphPacker {
    struct GlyphGeometryKey {
        uint64_t pFont;
        uint64_t glyphIndex;
        uint32_t hintHash;
        __forceinline size_t operator()(const GlyphGeometryKey& k) const {
            return (size_t(k.hintHash) ^ (k.pFont >> 6)) ^ k.pFont;
        }
    };
};
}}

typedef Scaleform::GFx::FontGlyphPacker::GlyphGeometryKey GGKey;
typedef Scaleform::HashNode<GGKey, uint32_t, GGKey> NodeT;
typedef NodeT::NodeHashF HashFT;
typedef Scaleform::AllocatorLH<GGKey, 2> AllocT;
typedef Scaleform::HashsetCachedNodeEntry<NodeT, HashFT> EntryT;
typedef Scaleform::HashSetBase<NodeT, HashFT, NodeT::NodeAltHashF, AllocT, EntryT> SelfSet;

template <>
void SelfSet::setRawCapacity(void* pheapAddr, size_t newSize) {

    if (newSize == 0) {
        Clear();
        return;
    }
    if (newSize < HashMinSize) {
        newSize = HashMinSize;
    } else {
        newSize = size_t(1) << (Scaleform::Alg::UpperBit(newSize - 1) + 1);
    }
    SelfSet newHash;
    newHash.pTable = static_cast<TableType*>(
        AllocT::Alloc(pheapAddr, sizeof(TableType) + sizeof(EntryT) * newSize));
    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;
    for (size_t i = 0; i < newSize; ++i) {
        newHash.E(i).NextInChain = -2;
    }
    if (pTable) {
        for (size_t i = 0, n = pTable->SizeMask; i <= n; ++i) {
            EntryT* e = &E(i);
            if (!e->IsEmpty()) {
                size_t hv = HashFT()(e->Value);
                newHash.add<NodeT>(pheapAddr, e->Value, hv);
                e->Free();
            }
        }
        AllocT::Free(pTable);
    }
    pTable = newHash.pTable;
}
}   // namespace ns_Scaleform_HashSetBase_setRawCapacity_FontGlyphPacker

// @f4 0x142b31a80  Scaleform/kernel/sf_hash.h:1244
extern Matrix3x4 Scaleform_Render_Matrix3x4_float_Identity;

// src: reasoned name, twin of 0x142b212d0 (zeroes a 3x4 float matrix and sets its diagonal to 1)
void InitIdentityMatrix()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.rows[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.rows[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.rows[2][2] = 1.0f;
}
