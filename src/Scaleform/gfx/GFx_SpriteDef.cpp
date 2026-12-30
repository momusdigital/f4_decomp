// Functions of Scaleform/gfx/GFx_SpriteDef in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include "BSSpinLock.h"
#include <stdint.h>
#include <new>
#include "shared/ArrayData.h"
#include "shared/Member38_Object.h"
#include "shared/ObjectSlot.h"
#include "shared/MemoryHeap.h"
#include "shared/ASStringNode.h"

// @f4 0x142314030  Scaleform/kernel/SF_RefCount.h:409
void Scaleform_RefCountImpl_AddRef(void* object);

ObjectSlot* Scaleform_Ptr_Scaleform_Render_FilterSet_ctor_GFx_SpriteDef(ObjectSlot* destination, ObjectSlot* source)
{
    void* object = source->object;
    if (object)
        Scaleform_RefCountImpl_AddRef(object);
    destination->object = source->object;
    return destination;
}

// @f4 0x142314180  Scaleform/kernel/sf_hash.h:374
namespace ns_Scaleform_HashSetBase_GetAlt_StringLH_HashNode_uint {
// src: PC_PDB_2019 0x142314180
// Scaleform HashSetBase<StringLH_HashNode<unsigned int, NoCaseHashFunctor>>::GetAlt<String> (const): hashes the
// key case-insensitively and returns the matching node, or null when the table is empty or the key is absent.

namespace Scaleform
{
class String
{
public:
    struct DataDesc
    {
        unsigned __int64 Size;
        volatile int RefCount;
        char Data[1];
    };

    struct NoCaseHashFunctor
    {
        unsigned __int64 operator()(const String& data) const
        {
            unsigned __int64 size = data.GetSize();
            const char* chr = data.ToCStr();
            return String::BernsteinHashFunctionCIS(chr, size);
        }
    };

    static unsigned __int64 BernsteinHashFunctionCIS(const void* pdataIn, unsigned __int64 size,
                                                     unsigned __int64 seed = 5381);

    DataDesc* GetData() const { return (DataDesc*)(pData & ~(unsigned __int64)3); }
    unsigned __int64 GetSize() const { return GetData()->Size & 0x7FFFFFFFFFFFFFFF; }
    const char* ToCStr() const { return GetData()->Data; }

    unsigned __int64 pData;
};

class StringLH : public String
{
};

template <class T, int SID>
struct AllocatorLH
{
};

template <class U, class HashF>
struct StringLH_HashNode
{
    struct NodeHashF
    {
    };

    struct NodeAltHashF
    {
        template <class K>
        unsigned __int64 operator()(const K& data) const
        {
            return HashF()(data);
        }
    };

    StringLH First;
    U Second;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

    template <class K>
    const C* GetAlt(const K& key) const;

private:
    template <class K>
    __int64 findIndexCore(const K& key, unsigned __int64 hashValue) const;

    TableType* pTable;
};

typedef StringLH_HashNode<unsigned int, String::NoCaseHashFunctor> ClassNode;
typedef HashsetCachedNodeEntry<ClassNode, ClassNode::NodeHashF> ClassEntry;

template <>
template <>
const ClassNode* HashSetBase<ClassNode, ClassNode::NodeHashF, ClassNode::NodeAltHashF, AllocatorLH<unsigned int, 2>,
                             ClassEntry>::GetAlt<String>(const String& key) const
{
    if (pTable)
    {
        const unsigned __int64 hashValue = ClassNode::NodeAltHashF()(key);
        const TableType* ptable = pTable;
        __int64 index = findIndexCore(key, hashValue & ptable->SizeMask);
        if (index >= 0)
            return &reinterpret_cast<const ClassEntry*>(ptable + 1)[index].Value;
    }
    return 0;
}
}
}   // namespace ns_Scaleform_HashSetBase_GetAlt_StringLH_HashNode_uint

// @f4 0x142314210  Scaleform/kernel/sf_stringhash.h:245
extern "C" void* Scaleform_HashSetBase_GetAlt_StringLH_HashNode_uint(void* self, void* arg2);

// src: reasoned name
struct Result
{
    uint8_t  m_auGap00[8];
    uint32_t m_uField8;  // 0x08
};

// src: reasoned name — copies the found value into the optional out parameter.
bool Scaleform_StringHashLH_GetAlt_uint(void* self, void* key, uint32_t* out)
{
    Result* result = (Result*)Scaleform_HashSetBase_GetAlt_StringLH_HashNode_uint(self, key);
    if (result)
    {
        if (out)
            *out = result->m_uField8;
        return true;
    }

    return false;
}

// @f4 0x142314250  Scaleform/kernel/sf_hash.h:263
namespace ns_Scaleform_HashSetBase_Set_uint {
// src: PC_PDB_2019 0x142314250 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types; names of the library's hash table templates)
namespace Scaleform
{
    typedef size_t UPInt;
    typedef ptrdiff_t SPInt;

    // src: PDB 1.10.155 (struct template, the allocator argument)
    template <class ValT, int StatTag>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (class String: the data word, the string data header, the size, the hash function)
    class String
    {
    public:
        struct DataDesc
        {
            UPInt Size;
            int RefCount;
            char Data[1];

            static UPInt GetLengthFlagBit() { return UPInt(1) << 63; }
            UPInt GetSize() const { return Size & ~GetLengthFlagBit(); }
        };

        DataDesc* GetData() const
        {
            union DataWord
            {
                DataDesc* pData;
                UPInt HeapTypeBits;
            } word;
            word.pData = pData;
            word.HeapTypeBits = word.HeapTypeBits & ~(UPInt)3;
            return word.pData;
        }
        UPInt GetSize() const { return GetData()->GetSize(); }
        operator const char*() const { return GetData()->Data; }

        void operator=(const String& src);
        bool operator==(const String& other) const { return strcmp(GetData()->Data, other.GetData()->Data) == 0; }

        static UPInt BernsteinHashFunctionCIS(const void* pdataIn, UPInt size, UPInt seed = 5381);

        // src: PDB 1.10.155 (struct, the case-insensitive hash functor)
        struct NoCaseHashFunctor
        {
            UPInt operator()(const String& data) const
            {
                UPInt size = data.GetSize();
                return String::BernsteinHashFunctionCIS(data, size);
            }
        };

        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
    };

    // src: PDB 1.10.155 (class StringLH: assignment forwards to the base)
    class StringLH : public String
    {
    public:
        void operator=(const String& src) { String::operator=(src); }
    };

    // src: PDB 1.10.155 (struct template of the library's string hash node, its nested reference and functors)
    template <class ValT, class HashT>
    struct StringLH_HashNode
    {
        StringLH First;
        ValT Second;

        struct NodeRef
        {
            const String* pFirst;
            const ValT* pSecond;

            NodeRef(const String& f, const ValT& s) : pFirst(&f), pSecond(&s) {}

            UPInt GetHash() const { return HashT()(*pFirst); }
            operator const String&() const { return *pFirst; }
        };

        template <class QueryT>
        bool operator==(const QueryT& src) const { return First == src; }

        void operator=(const NodeRef& src)
        {
            First = *src.pFirst;
            Second = *src.pSecond;
        }

        template <class QueryT>
        static UPInt CalcHash(const QueryT& data) { return HashT()(data); }
        UPInt GetHash() const { return HashT()(First); }

        struct NodeHashF
        {
            template <class QueryT>
            UPInt operator()(const QueryT& data) const { return data.GetHash(); }
        };
        struct NodeAltHashF
        {
            template <class QueryT>
            UPInt operator()(const QueryT& data) const { return StringLH_HashNode<ValT, HashT>::CalcHash(data); }
        };
    };

    // src: PDB 1.10.155 (class template, the chained table entry that caches the hash)
    template <class ValT, class HashT>
    class HashsetCachedNodeEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        UPInt GetCachedHash(UPInt maskValue) const { return HashValue; }

        SPInt NextInChain;
        UPInt HashValue;
        ValT Value;
    };

    // src: PDB 1.10.155 (class template, members pTable, Set, findIndexCore, add)
    template <class ValT, class HashT, class AltHashT, class AllocT, class EntryT>
    class HashSetBase
    {
    public:
        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        EntryT& E(UPInt index) const
        {
            return *(((EntryT*)(pTable + 1)) + index);
        }

    private:
        template <class QueryT>
        SPInt findIndexCore(const QueryT& key, UPInt hashValue) const
        {
            UPInt index = hashValue;
            const EntryT* e = &E(index);

            if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
                return -1;

            while (1)
            {
                if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key)
                    return index;

                index = e->NextInChain;
                if (index == (UPInt)-1)
                    break;

                e = &E(index);
            }
            return -1;
        }

        template <class QueryT>
        void add(void* pmemAddr, const QueryT& key, UPInt hashValue);

    public:
        template <class RefT>
        void Set(void* pmemAddr, const RefT& key)
        {
            UPInt hashValue = HashT()(key);
            SPInt index = (SPInt)-1;

            if (pTable != 0)
                index = findIndexCore(key, hashValue & pTable->SizeMask);

            if (index >= 0)
            {
                E(index).Value = key;
            }
            else
            {
                add(pmemAddr, key, hashValue);
            }
        }

        TableType* pTable;
    };

    typedef StringLH_HashNode<unsigned int, String::NoCaseHashFunctor> NoCaseNode;
    typedef HashSetBase<NoCaseNode, NoCaseNode::NodeHashF, NoCaseNode::NodeAltHashF,
        AllocatorLH<unsigned int, 2>, HashsetCachedNodeEntry<NoCaseNode, NoCaseNode::NodeHashF> > NoCaseSetBase;

    template void NoCaseSetBase::Set<NoCaseNode::NodeRef>(void*, const NoCaseNode::NodeRef&);
}
}   // namespace ns_Scaleform_HashSetBase_Set_uint

// @f4 0x142314310  Scaleform/kernel/sf_alg.h:635
namespace ns_Scaleform_Alg_UpperBound {
struct Object
{
    uint8_t unknown000[8];
    void* unknown008;
};

void Scaleform_Alg_UpperBoundSliced(void* object, void* reserved, void* data, void* source, void* context);

void Scaleform_Alg_UpperBound(Object* arr, void* val, void* less)
{
    Scaleform_Alg_UpperBoundSliced(arr, 0, arr->unknown008, val, less);
}
}   // namespace ns_Scaleform_Alg_UpperBound

// @f4 0x142314330  Scaleform/kernel/sf_alg.h:586
namespace ns_Scaleform_Alg_UpperBoundSliced {
namespace Scaleform {

typedef uint64_t UPInt;
typedef int64_t SPInt;

struct ArrayDefaultPolicy {};

template <class T, int SID, class SizePolicy>
class ArrayDH_POD
{
public:
    const T& operator[](UPInt index) const { return Data.Data[index]; }

    struct ArrayDataType
    {
        T* Data;
        UPInt Size;
        SizePolicy Policy;
    } Data;
};

namespace GFx { namespace TimelineSnapshot { struct SnapshotElement; } }

namespace Alg {

template <class Array, class Value, class Less>
UPInt UpperBoundSliced(const Array& arr, UPInt start, UPInt end, const Value& val, Less less);

// src: PC_PDB_2019 0x142314330
template <>
UPInt UpperBoundSliced(const ArrayDH_POD<GFx::TimelineSnapshot::SnapshotElement*, 2, ArrayDefaultPolicy>& arr, UPInt start, UPInt end,
    const int& val, int (*less)(int, const GFx::TimelineSnapshot::SnapshotElement*))
{
    SPInt first = (SPInt)start;
    SPInt len = (SPInt)(end - start);
    SPInt half;
    SPInt middle;

    while (len > 0)
    {
        half = len >> 1;
        middle = first + half;
        if (less(val, arr[middle]))
        {
            len = half;
        }
        else
        {
            first = middle + 1;
            len = len - half - 1;
        }
    }
    return (UPInt)first;
}

} }
}   // namespace ns_Scaleform_Alg_UpperBoundSliced

// @f4 0x1423143d0  Scaleform/kernel/sf_hash.h:690
extern uint64_t Scaleform_String_BernsteinHashFunctionCIS(uint64_t, uint64_t, uint64_t);
extern uint64_t Scaleform_HashSetBase_findIndexCore_StringLH_HashNode_uint(uint64_t, uint64_t, uint64_t);

uint64_t Scaleform_HashSetBase_findIndexAlt_StringLH_HashNode_uint(int64_t *self,uint64_t *key)
{
  uint64_t bernsteinHashFunctionCIS;
  uint64_t uint;

  if (*self == 0) {
    return 0xffffffffffffffff;
  }
  bernsteinHashFunctionCIS = Scaleform_String_BernsteinHashFunctionCIS((uint64_t)((int64_t)(*key & 0xfffffffffffffffc) + 0xc), (uint64_t)(*(uint64_t *)(*key & 0xfffffffffffffffc) & 0x7fffffffffffffff), (uint64_t)(0x1505));
  uint = Scaleform_HashSetBase_findIndexCore_StringLH_HashNode_uint((uint64_t)(self), (uint64_t)(key), (uint64_t)(*(uint64_t *)(*self + 8) & bernsteinHashFunctionCIS));
  return uint;
}

// @f4 0x142314440  Scaleform/kernel/sf_hash.h:700
namespace ns_Scaleform_HashSetBase_findIndexCore_StringLH_HashNode_uint_NodeRef {
// Scaleform::String: tagged pointer to the shared data block (low two bits = heap type).
struct StringData_142314440
{
    uint64_t size;          // 0x00
    int32_t refCount;       // 0x08
    char data[1];           // 0x0c
};

struct String
{
    const char* ToCStr() const { return ((StringData_142314440*)(heapTypeBits & ~(uintptr_t)3))->data; }

    uintptr_t heapTypeBits;
};

struct StringKey_142314440
{
    const String* string;
};

inline bool operator==(const String& value, const StringKey_142314440& key)
{
    return strcmp(value.ToCStr(), key.string->ToCStr()) == 0;
}

struct Entry_142314440
{
    bool IsEmpty() const { return nextInChain == -2; }
    uint64_t GetCachedHash(uint64_t) const { return hashValue; }

    int64_t nextInChain;            // 0x00: -2 empty, -1 end of chain
    uint64_t hashValue;             // 0x08
    String value;         // 0x10
    void* data;                     // 0x18
};

struct TableType_142314440
{
    uint64_t entryCount;            // 0x00
    uint64_t sizeMask;              // 0x08
    Entry_142314440 entries[1];     // 0x10
};

// Scaleform HashSetBase::findIndexCore over a string-keyed set.
struct HashSet_142314440
{
    Entry_142314440& E(uint64_t index) const { return pTable->entries[index]; }

    int64_t Scaleform_HashSetBase_findIndexCore_uint_NodeRef(const StringKey_142314440& key, uint64_t hashValue) const;

    TableType_142314440* pTable;
};

int64_t HashSet_142314440::Scaleform_HashSetBase_findIndexCore_uint_NodeRef(const StringKey_142314440& key, uint64_t hashValue) const
{
    uint64_t index = hashValue;
    const Entry_142314440* e = &E(index);
    if (e->IsEmpty() || e->GetCachedHash(pTable->sizeMask) != index)
        return -1;
    for (;;)
    {
        if (e->GetCachedHash(pTable->sizeMask) == hashValue && e->value == key)
            return index;
        index = e->nextInChain;
        if (index == (uint64_t)-1)
            break;
        e = &E(index);
    }
    return -1;
}
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_StringLH_HashNode_uint_NodeRef

// @f4 0x1423144e0  Scaleform/kernel/sf_hash.h:700
namespace ns_Scaleform_HashSetBase_findIndexCore_StringLH_HashNode_uint_String {
// One slot of a chained name table: the next slot of its chain (-1 ends it, -2 marks a free slot), the chain's
// home index, and a tagged pointer to the name.
struct NameSlot {
    int64_t next;
    int64_t home;
    uintptr_t name;
    uint64_t value;
};

// A name table: a header, then its slots.
struct NameTable {
    uint64_t unk00;
    uint64_t unk08;
    NameSlot slots[1];
};

// The text of a tagged name pointer.
inline const char* GetText(uintptr_t name) {
    return reinterpret_cast<const char*>(name & ~static_cast<uintptr_t>(3)) + 0xC;
}

struct NameTableRef {
    NameTable* table;
};

// Returns the slot that holds name in the chain starting at home, or -1.
int64_t Scaleform_HashSetBase_findIndexCore_StringLH_HashNode_uint(NameTableRef* ref, const uintptr_t* key, int64_t hashValue) {
    NameTable* table = ref->table;
    NameSlot* slot = &table->slots[hashValue];
    int64_t index = hashValue;
    if (slot->next == -2 || slot->home != hashValue) {
        return -1;
    }
    for (;;) {
        if (slot->home == hashValue && strcmp(GetText(slot->name), GetText(*key)) == 0) {
            return index;
        }
        index = slot->next;
        if (index == -1) {
            return -1;
        }
        slot = &table->slots[index];
    }
}
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_StringLH_HashNode_uint_String

// @f4 0x142314600  Scaleform/gfx/GFx_SpriteDef.cpp:539
namespace ns_Scaleform_GFx_PlaceObjectTag_ctor {
struct PlaceObjectTag
{
	void** pVtable;
	unsigned char u8;
};
extern void* Scaleform_GFx_PlaceObjectTag_vftable[];

PlaceObjectTag* Scaleform_GFx_PlaceObjectTag_ctor(PlaceObjectTag* apThis)
{
	apThis->u8 = 0;
	apThis->pVtable = Scaleform_GFx_PlaceObjectTag_vftable;
	return apThis;
}
}   // namespace ns_Scaleform_GFx_PlaceObjectTag_ctor

// @f4 0x142314620  Scaleform/gfx/GFx_SpriteDef.h:262
// The initialised object.  src: reasoned name
struct InitialisedObject {
    uint8_t m_pad000[0x10];
    int32_t m_nField10;    // +0x10
    uint64_t m_uField18;   // +0x18
    uint64_t m_uField20;   // +0x20
    uint64_t m_uField28;   // +0x28
    uint64_t m_uField30;   // +0x30
    uint64_t m_uField38;   // +0x38
    uint64_t m_uField40;   // +0x40
    uint64_t m_uField48;   // +0x48
    uint64_t m_uField50;   // +0x50
    uint64_t m_uField58;   // +0x58
    uint64_t m_uField60;   // +0x60
    uint8_t m_ucField68;   // +0x68
    uint8_t m_ucField69;   // +0x69
};

// Initialises the object's counters and pointers.  src: reasoned name
InitialisedObject* Scaleform_GFx_TimelineSnapshot_SnapshotElement_ctor(InitialisedObject* self)
{
    self->m_nField10 = -1;
    self->m_uField18 = 0;
    self->m_uField20 = 0;
    self->m_uField28 = 0;
    self->m_uField30 = 0;
    self->m_uField38 = 0;
    self->m_uField40 = 0;
    self->m_uField48 = 0;
    self->m_uField50 = 0;
    self->m_uField58 = 0;
    self->m_uField60 = 0;

    uint8_t* pucFlags = &self->m_ucField68;
    pucFlags[0] = 0xff;
    pucFlags[1] = 0;

    return self;
}

// @f4 0x142314660  Scaleform/gfx/GFx_SpriteDef.h:228
struct Object_142314660
{
    Object_142314660* Scaleform_GFx_TimelineSnapshot_SourceTags_ctor();

    void* values[10]; // 0x00
};

// Constructor: clears every pointer.
Object_142314660* Object_142314660::Scaleform_GFx_TimelineSnapshot_SourceTags_ctor()
{
    for (int i = 0; i < 10; ++i)
    {
        values[i] = NULL;
    }
    return this;
}

// @f4 0x142314690  Scaleform/gfx/GFx_SpriteDef.cpp:39
namespace ns_Scaleform_GFx_SpriteDef_ctor {
extern void* const Scaleform_GFx_Resource_vftable[];
extern void* const Scaleform_GFx_SpriteDef_vftable[];

struct CounterView_142314690
{
    uint32_t unk00;
    BSSpinLock counter;
};

struct SpriteDef
{
    void* vfptr;
    uint32_t refCount;
    uint64_t unk10;
    uint32_t flags;
    void* source;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint8_t unk58;
};

// src: placeholder name; the PDB names this Scaleform::GFx::SpriteDef::SpriteDef
SpriteDef* Scaleform_GFx_SpriteDef_ctor(SpriteDef* object, void* pmd)
{
    object->vfptr = (void*)Scaleform_GFx_Resource_vftable;

    CounterView_142314690* view = (CounterView_142314690*)object;
    uint32_t first = view->counter.lockCount;
    uint32_t second;
    second = view->counter.lockCount;
    view->counter.lockCount = 1;

    object->unk10 = 0;
    object->flags = 262144;
    (&object->source)[0] = pmd;

    (&object->vfptr)[0] = (void*)Scaleform_GFx_SpriteDef_vftable;
    object->unk28 = 0;
    (&object->unk30)[0] = 0;
    object->unk38 = 0;
    object->unk40 = 0;
    object->unk48 = 0;
    object->unk50 = 0;
    object->unk58 = 0;

    return object;
}
}   // namespace ns_Scaleform_GFx_SpriteDef_ctor

// @f4 0x1423146f0  Scaleform/gfx/gfx_streamcontext.h:47
namespace ns_Scaleform_GFx_StreamContext_ctor {
struct StreamContext;

struct StreamContext
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned int u18;
};

StreamContext* Scaleform_GFx_StreamContext_ctor(StreamContext* apThis, unsigned __int64 pdata, unsigned __int64 sz)
{
	apThis->u0 = pdata;
	apThis->u8 = sz;
	apThis->u10 = 0;
	apThis->u18 = 0;
	return apThis;
}
}   // namespace ns_Scaleform_GFx_StreamContext_ctor

// @f4 0x142314710
namespace ns_Scaleform_GFx_TimelineIODef_ctor {
extern uint8_t Scaleform_GFx_Resource_vftable[];   // vtable of the base papyrus type
extern uint8_t Scaleform_GFx_TimelineIODef_vftable[];   // vtable of this type

// A papyrus VM type: vtable, a state word shared with the VM, the owning object and its flags.  src: reasoned name
struct VMType {
    void* vtable;             // 0x00
    volatile int32_t state;   // 0x08
    void* owner;              // 0x10
    uint32_t flags;           // 0x18
};

typedef volatile int32_t StateWord;

// Initialises the type: installs the base vtable, seeds the state word and then the derived vtable.
// src: reasoned name (RTTI: "[class ThunkClosure]" beside the base vtable)
VMType* initializeVMType(VMType* self)
{
    void** vtable = &self->vtable;
    StateWord* state = &self->state;
    self->vtable = Scaleform_GFx_Resource_vftable;
    (void)*state;
    (void)*state;
    *state = 1;
    self->owner = 0;
    self->flags = 0x40000;
    *vtable = Scaleform_GFx_TimelineIODef_vftable;
    return self;
}
}   // namespace ns_Scaleform_GFx_TimelineIODef_ctor

// @f4 0x142314750
void Scaleform_Render_Cxform_ctor(void* object);

struct Settings_142314750
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3c;
    uint64_t unk40;
    uint64_t unk48;
    uint32_t unk50;
    uint32_t unk54;
    uint64_t unk58;
    uint32_t unk60;
    uint8_t unk64;
    uint8_t unk64_hi;
};

Settings_142314750* Scaleform_GFx_GFxPlaceObjectBase_UnpackedData_ctor(Settings_142314750* self)
{
    Scaleform_Render_Cxform_ctor(self);

    self->unk28 = 0;
    self->unk30 = 0;
    self->unk3c = 0;
    self->unk40 = 0;
    self->unk20 = 0x3f800000;
    *(uint64_t*)&self->unk34 = 0x3f800000;
    (&self->unk50)[0] = 0x40000;
    self->unk60 = 0;
    self->unk48 = 0;
    self->unk58 = 0;
    self->unk64 = 0x0; self->unk64_hi = 0x1;

    return self;
}

// @f4 0x142314820  Scaleform/gfx/GFx_SpriteDef.cpp:639
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char Scaleform_GFx_ExecuteTag_vftable[];
}

void Scaleform_GFx_PlaceObject2Tag_dtor(void* self)
{
    *(void**)self = Scaleform_GFx_ExecuteTag_vftable;
}

// @f4 0x142314830  Scaleform/gfx/GFx_SpriteDef.cpp:936
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char Scaleform_GFx_ExecuteTag_vftable[];
}

void Scaleform_GFx_PlaceObject3Tag_dtor(void* self)
{
    *(void**)self = Scaleform_GFx_ExecuteTag_vftable;
}

// @f4 0x142314840  Scaleform/gfx/GFx_SpriteDef.cpp:541
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char Scaleform_GFx_ExecuteTag_vftable[];
}

void Scaleform_GFx_PlaceObjectTag_dtor(void* self)
{
    *(void**)self = Scaleform_GFx_ExecuteTag_vftable;
}

// @f4 0x142314850  Scaleform/gfx/GFx_SpriteDef.cpp:44
namespace ns_Scaleform_GFx_SpriteDef_dtor {
extern "C" {
void Scaleform_GFx_TimelineDef_Frame_DestroyTags(void* element);
void Scaleform_HashSetBase_dtor_StringLH_HashNode_uint(void* base);
extern void* Scaleform_Memory_pGlobalHeap;
extern char Scaleform_GFx_SpriteDef_vftable;
extern char Scaleform_GFx_Resource_vftable;
}

struct AllocVtbl {
    void* reserved[12];
    void (*deallocate)(void* self, void* ptr);
};

struct Allocator {
    AllocVtbl* vtbl;
};

struct Frame {
    char bytes[16];
};

struct SpriteDef {
    void* vtable;
    char reserved0[0x20];
    BSSpinLock lock;
    char reserved1[0x08];
    Frame* elements;
    size_t count;
    char reserved2[0x08];
    void* spare;
};

// The scalar deleting destructor takes an unused flags argument.
void Scaleform_GFx_SpriteDef_dtor(SpriteDef* self, unsigned int destructorFlags)
{
    unsigned int i = 0;
    self->vtable = &Scaleform_GFx_SpriteDef_vftable;
    for (; i < self->count; ++i) {
        Scaleform_GFx_TimelineDef_Frame_DestroyTags(&self->elements[i]);
    }
    ((Allocator*)Scaleform_Memory_pGlobalHeap)->vtbl->deallocate(Scaleform_Memory_pGlobalHeap, self->spare);
    ((Allocator*)Scaleform_Memory_pGlobalHeap)->vtbl->deallocate(Scaleform_Memory_pGlobalHeap, self->elements);
    Scaleform_HashSetBase_dtor_StringLH_HashNode_uint(&self->lock);
    self->vtable = &Scaleform_GFx_Resource_vftable;
}
}   // namespace ns_Scaleform_GFx_SpriteDef_dtor

// @f4 0x142314970
namespace ns_Scaleform_GFx_PlaceObjectTag_scalar_deleting_dtor {
void operator_delete_BGSAIWorldLocation(void *object);

extern void *Scaleform_GFx_ExecuteTag_vftable;

struct PlaceObjectTag {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
PlaceObjectTag *Scaleform_GFx_PlaceObjectTag_scalar_deleting_dtor(PlaceObjectTag *object, unsigned char flags)
{
    object->vftable = &Scaleform_GFx_ExecuteTag_vftable;
    if (flags & 1)
        operator_delete_BGSAIWorldLocation(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_PlaceObjectTag_scalar_deleting_dtor

// @f4 0x1423149a0
namespace ns_Scaleform_GFx_SpriteDef_scalar_deleting_dtor {

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct SpriteDef;
void Scaleform_GFx_SpriteDef_dtor(SpriteDef* object);

// Object allocated from the global heap.
struct SpriteDef
{
    SpriteDef* Scaleform_GFx_SpriteDef_scalar_deleting_dtor(uint32_t flags);
};

// Deleting destructor: destroys the object, then returns it to the global heap when asked to.
SpriteDef* SpriteDef::Scaleform_GFx_SpriteDef_scalar_deleting_dtor(uint32_t flags)
{
    Scaleform_GFx_SpriteDef_dtor(this);
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);
    return this;
}
}   // namespace ns_Scaleform_GFx_SpriteDef_scalar_deleting_dtor

// @f4 0x1423149e0
namespace ns_Scaleform_GFx_TimelineIODef_scalar_deleting_dtor {
class MemoryHeap {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern unsigned char Scaleform_GFx_Resource_vftable[];
extern uint64_t Scaleform_Memory_pGlobalHeap;

uint64_t Scaleform_GFx_TimelineIODef_scalar_deleting_dtor(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(Scaleform_GFx_Resource_vftable);
    if ((static_cast<uint8_t>(arg2) & 1) == 0) {
        return arg1;
    }
    const uint64_t value2 = Scaleform_Memory_pGlobalHeap;
    reinterpret_cast<MemoryHeap*>(value2)->Invoke(arg1);
    return arg1;
}
}   // namespace ns_Scaleform_GFx_TimelineIODef_scalar_deleting_dtor

// @f4 0x142314b50  Scaleform/gfx/GFx_SpriteDef.cpp:62
namespace ns_Scaleform_GFx_SpriteDef_AddFrameName {
// src: PC_PDB_2019 0x142314b50 (function name, class names)
// src: PDB 1.10.155 (members, parameter and helper names, layouts, base classes, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (SFstrcmp)
    inline int SFstrcmp(const char* dest, const char* src)
    {
        return strcmp(dest, src);
    }

    // src: PDB 1.10.155 (member, DataDesc, GetData, ToCStr, GetLength, operator[], operator==)
    class String
    {
    public:
        struct DataDesc
        {
            unsigned __int64 Size;
            uint8_t unknown008[0x4];
            char Data[1];
        };

        struct NoCaseHashFunctor
        {
        };

        // the two low bits of the pointer tell the heap kind
        DataDesc* GetData() const
        {
            return reinterpret_cast<DataDesc*>(reinterpret_cast<unsigned __int64>(pData) & ~static_cast<unsigned __int64>(3));
        }
        const char* ToCStr() const { return GetData()->Data; }
        unsigned __int64 GetLength() const;

        const char& operator[](int index) const { return GetData()->Data[index]; }
        bool operator==(const char* str) const { return SFstrcmp(GetData()->Data, str) == 0; }

        DataDesc* pData;
    };

    // src: PDB 1.10.155 (size)
    class StringLH : public String
    {
    };

    template <class T, int Id>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (members, NodeRef, NodeHashF, NodeAltHashF)
    template <class Item, class Hashing>
    struct StringLH_HashNode
    {
        struct NodeRef
        {
            NodeRef(const String& first, const Item& second) : pFirst(&first), pSecond(&second) {}

            const String* pFirst;
            const Item* pSecond;
        };

        struct NodeHashF
        {
        };

        struct NodeAltHashF
        {
        };

        StringLH First;
        Item Second;
    };

    template <class Node, class Hashing>
    class HashsetCachedNodeEntry
    {
    };

    // src: PDB 1.10.155 (member, GetAlt, Set)
    template <class T, class Hasher, class AltHasher, class Allocation, class EntryType>
    class HashSetBase
    {
    public:
        template <class Arg>
        const T* GetAlt(const Arg& key) const;

        template <class Ref>
        void Set(void* heapAddress, const Ref& key);

        void* pTable;
    };

    // src: PDB 1.10.155 (base, Set)
    template <class T, class Hasher, class AltHasher, class Allocation, class EntryType>
    class HashSet : public HashSetBase<T, Hasher, AltHasher, Allocation, EntryType>
    {
    public:
        template <class Ref>
        void Set(const Ref& key) { HashSetBase<T, Hasher, AltHasher, Allocation, EntryType>::Set(this, key); }
    };

    // src: PDB 1.10.155 (member, GetAlt, Set)
    template <class Item, int Id, class Hashing, class Node, class EntryType>
    class StringHashLH
    {
    public:
        bool GetAlt(const String& key, Item* valueOut) const
        {
            const Node* p = mHash.GetAlt(key);
            if (p)
            {
                if (valueOut)
                {
                    *valueOut = p->Second;
                }
                return true;
            }
            return false;
        }

        void Set(const String& key, const Item& value)
        {
            typename Node::NodeRef ref(key, value);
            mHash.Set(ref);
        }

        HashSet<Node, typename Node::NodeHashF, typename Node::NodeAltHashF, AllocatorLH<Item, Id>, EntryType> mHash;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (slot, LogError)
        template <class T>
        class LogBase
        {
        public:
            virtual ~LogBase();

            void LogError(const char* fmt, ...) const;
        };

        // src: PDB 1.10.155 (slot, size)
        class State
        {
        public:
            virtual ~State();

            uint8_t unknown008[0x10];
        };

        // src: PDB 1.10.155 (bases)
        class LogState : public State, public LogBase<LogState>
        {
        };

        typedef StringLH_HashNode<unsigned int, String::NoCaseHashFunctor> FrameNameNode;

        // src: PDB 1.10.155 (members, AddFrameName)
        class SpriteDef
        {
        public:
            virtual void AddFrameName(const String& name, LogState* plog);

            uint8_t unknown008[0x20];
            StringHashLH<unsigned int, 2, String::NoCaseHashFunctor, FrameNameNode,
                         HashsetCachedNodeEntry<FrameNameNode, FrameNameNode::NodeHashF> > NamedFrames;
            int FrameCount;
            int LoadingFrame;
            uint8_t unknown038[0x20];
            unsigned char Flags;
        };

        void SpriteDef::AddFrameName(const String& name, LogState* plog)
        {
            if (LoadingFrame < 0 || LoadingFrame >= FrameCount)
            {
                if (plog)
                {
                    plog->LogError("AddFrameName(%d, '%s') -- frame is out of range (frameCount = %d; skipping",
                                   LoadingFrame, name.ToCStr(), FrameCount);
                }
                return;
            }

            unsigned int previousFrame = 0;
            if (NamedFrames.GetAlt(name, &previousFrame))
            {
                if (plog)
                {
                    plog->LogError("AddFrameName(%d, '%s') -- frame name already assigned to frame %d; overriding",
                                   LoadingFrame, name.ToCStr(), previousFrame);
                }
            }

            // labels that start with an underscore may name a button state
            if (name.GetLength() > 0 && name[0] == '_')
            {
                if (name == "_up")
                {
                    Flags |= 1;
                }
                else if (name == "_down")
                {
                    Flags |= 2;
                }
                else if (name == "_over")
                {
                    Flags |= 4;
                }
            }
            NamedFrames.Set(name, LoadingFrame);
        }
    }
}
}   // namespace ns_Scaleform_GFx_SpriteDef_AddFrameName

// @f4 0x142314ce0  Scaleform/gfx/GFx_SpriteDef.cpp:447
namespace ns_Scaleform_GFx_GFxPlaceObjectUnpacked_AddToTimelineSnapshot {
// src: PC_PDB_2019 0x142314ce0

extern "C" {
extern char str_empty_12[];
}

namespace Scaleform {
namespace GFx {

class TimelineSnapshot;
class GFxPlaceObjectUnpacked;

struct PlaceObjectVtblBase {
    virtual void tag0() {}
    virtual void tag1() {}
    virtual void tag2() {}
    virtual void tag3() {}
    virtual void tag4() {}
    virtual void tag5() {}
    virtual void tag6() {}
    virtual void tag7(void* arg) {}
    void* basePad;
};

struct CharPosInfo {
    unsigned char gap[0x4c];
    __int32 key;
};

class TimelineSnapshot {
public:
    struct SourceTags {
        GFxPlaceObjectUnpacked* tags[10];
        unsigned char clearByte;
        unsigned char flags;
        void SetType(unsigned char t) { clearByte = t; }
        void SetFlag() { flags |= 1; }
        void Assign(GFxPlaceObjectUnpacked* tag) {
            tags[9] = tag;
            tags[8] = tag;
            tags[7] = tag;
            tags[6] = tag;
            tags[5] = tag;
            tags[4] = tag;
            tags[3] = tag;
            tags[2] = tag;
            tags[1] = tag;
            tags[0] = tag;
        }
    };
    struct SnapshotElement {
        unsigned char pad0[0x10];
        unsigned int storedFrame;
        __int32 sortKey;
        SourceTags Tags;
    };

    SnapshotElement* Add(int key);
    unsigned char snapshotHeap[0x28];
    SnapshotElement** sortedData;
    __int64 sortedCount;
};

typedef TimelineSnapshot::SnapshotElement SnapshotElement;

class GFxPlaceObjectUnpacked : public PlaceObjectVtblBase {
public:
    virtual void AddToTimelineSnapshot(TimelineSnapshot* psnapshot, unsigned int frame);
    CharPosInfo Pos;
};

void GFxPlaceObjectUnpacked::AddToTimelineSnapshot(TimelineSnapshot* psnapshot, unsigned int frame)
{
    tag7(&str_empty_12);

    const __int32 key = Pos.key;
    __int64 count = psnapshot->sortedCount;
    __int64 low = 0;

    while (count > 0) {
        __int64 half = count >> 1;
        __int64 idx = low + half;
        SnapshotElement* mid = psnapshot->sortedData[idx];
        if (key < mid->sortKey) {
            count = half;
        } else {
            low = idx + 1;
            count = count - half - 1;
        }
    }

    SnapshotElement* pse = 0;
    if (low != 0) {
        SnapshotElement* element = psnapshot->sortedData[low - 1];
        if (psnapshot->sortedData[low-1]->sortKey == key && psnapshot->sortedData[low-1] && !(element->Tags.flags & 2))
            pse = element;
    }
    if (!pse) {
        pse = psnapshot->Add(key);
        pse->Tags.Assign(this);
        pse->storedFrame = frame;
        pse->Tags.SetType(0);
        pse->Tags.SetFlag();
        return;
    }
    pse->Tags.Assign(this);
    pse->storedFrame = frame;
    pse->Tags.SetFlag();
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_GFxPlaceObjectUnpacked_AddToTimelineSnapshot

// @f4 0x142314e00  Scaleform/gfx/GFx_SpriteDef.cpp:1274
namespace ns_Scaleform_GFx_PlaceObject2Tag_AddToTimelineSnapshot {
// Note: SourceTags::Assign/Union use __forceinline, which is what the library's SF_INLINE expands to on MSVC (Kernel/SF_Types.h:388).
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_SpriteDef.cpp, PlaceObject2Tag::AddToTimelineSnapshot
// src: PC_PDB_2019 0x142314e00

typedef unsigned __int64 UPInt;
typedef __int64 SPInt;
typedef unsigned char UByte;
typedef unsigned char UInt8;
typedef unsigned short UInt16;
typedef unsigned int UInt32;

namespace Scaleform {

namespace Alg {

template<class Array, class Value, class Less>
UPInt UpperBoundSliced(const Array& arr, UPInt start, UPInt end, const Value& val, Less less)
{
    SPInt first = (SPInt)start;
    SPInt len   = (SPInt)(end - start);
    SPInt half;
    SPInt middle;

    while(len > 0)
    {
        half = len >> 1;
        middle = first + half;
        if(less(val, arr[middle]))
        {
            len = half;
        }
        else
        {
            first = middle + 1;
            len   = len - half - 1;
        }
    }
    return (UPInt)first;
}

template<class Array, class Value, class Less>
UPInt UpperBound(const Array& arr, const Value& val, Less less)
{
    return UpperBoundSliced(arr, 0, arr.GetSize(), val, less);
}

}

template<class T>
struct ListNode {
    T* pPrev;
    T* pNext;
};

template<class T>
class ArrayDH_POD {
public:
    T* Data;
    UPInt Size;
    UPInt Capacity;
    void* pHeap;

    UPInt GetSize() const { return Size; }
    const T& operator[](UPInt index) const { return Data[index]; }
    T& operator[](UPInt index) { return Data[index]; }
};

namespace GFx {

struct StreamContext
{
    const UByte*    pData;
    UPInt           DataSize;
    UPInt           CurByteIndex;
    unsigned        CurBitIndex;

    StreamContext(const UByte* pdata, UPInt sz = (UPInt)-1) :
    pData(pdata), DataSize(sz), CurByteIndex(0), CurBitIndex(0) {}

    UInt16      ReadU16();
    UInt8       ReadU8();
    void        Align();
    void        Skip(UInt32 d);
};

inline void StreamContext::Align()
{
    if (CurBitIndex != 0)
        ++CurByteIndex;
    CurBitIndex = 0;
}

inline UInt16 StreamContext::ReadU16()
{
    Align();
    UInt16 v = (UInt16((pData[CurByteIndex]) | (UInt32(pData[CurByteIndex+1])<<8)));
    CurByteIndex += sizeof(UInt16);
    return v;
}

inline UInt8 StreamContext::ReadU8()
{
    Align();
    return pData[CurByteIndex++];
}

inline void StreamContext::Skip(UInt32 d)
{
    Align();
    CurByteIndex += d;
}

struct CharPosInfoFlags
{
    enum
    {
        Flags_HasDepth          = 0x001,
        Flags_HasCharacterId    = 0x002,
        Flags_HasMatrix         = 0x004,
        Flags_HasCxform         = 0x008,
        Flags_HasRatio          = 0x010,
        Flags_HasFilters        = 0x020,
        Flags_HasClipDepth      = 0x040,
        Flags_HasBlendMode      = 0x080,
        Flags_HasClassName      = 0x100,
        Flags_HasVisibility     = 0x200
    };

    UInt16               Flags;

    CharPosInfoFlags() : Flags(0) {}
    CharPosInfoFlags(UInt16 flags) : Flags(flags) {}

    bool HasMatrix() const      { return (Flags & Flags_HasMatrix) != 0; }
    bool HasCxform() const      { return (Flags & Flags_HasCxform) != 0; }
    bool HasBlendMode() const   { return (Flags & Flags_HasBlendMode) != 0; }
    bool HasFilters() const     { return (Flags & Flags_HasFilters) != 0; }
    bool HasDepth() const       { return (Flags & Flags_HasDepth) != 0; }
    bool HasClipDepth() const   { return (Flags & Flags_HasClipDepth) != 0; }
    bool HasRatio() const       { return (Flags & Flags_HasRatio) != 0; }
    bool HasCharacterId() const { return (Flags & Flags_HasCharacterId) != 0; }
    bool HasClassName() const   { return (Flags & Flags_HasClassName) != 0; }
};

class GFxPlaceObjectBase {
public:
    enum PlaceActionType
    {
        Place_Add       = 0x00,
        Place_Move      = 0x01,
        Place_Replace   = 0x02
    };

    virtual ~GFxPlaceObjectBase();
    virtual void s01();
    virtual void s02();
    virtual void s03();
    virtual void s04();
    virtual void s05();
    virtual void s06();
    virtual void Trace(const char* str);
    virtual void s08();
    virtual void s09();
    virtual CharPosInfoFlags GetFlags() const;
};

class TimelineSnapshot {
public:
    enum PlaceType
    {
        Place_Add       = GFxPlaceObjectBase::Place_Add,
        Place_Move      = GFxPlaceObjectBase::Place_Move,
        Place_Replace   = GFxPlaceObjectBase::Place_Replace
    };
    enum FlagsType
    {
        Flags_NoReplaceAllowed = 0x1,
        Flags_DeadOnArrival    = 0x2
    };
    struct SourceTags
    {
        GFxPlaceObjectBase*         pMainTag;
        GFxPlaceObjectBase*         pMatrixTag;
        GFxPlaceObjectBase*         pCxFormTag;
        GFxPlaceObjectBase*         pFiltersTag;
        GFxPlaceObjectBase*         pBlendModeTag;
        GFxPlaceObjectBase*         pDepthTag;
        GFxPlaceObjectBase*         pClipDepthTag;
        GFxPlaceObjectBase*         pRatioTag;
        GFxPlaceObjectBase*         pCharIdTag;
        GFxPlaceObjectBase*         pClassNameTag;

        __forceinline void Assign(GFxPlaceObjectBase* ptag)
        {
            pMainTag = pMatrixTag = pCxFormTag = pFiltersTag =
                pBlendModeTag = pDepthTag = pClipDepthTag = pRatioTag =
                pCharIdTag = pClassNameTag = ptag;
        }
        __forceinline void Union(GFxPlaceObjectBase* ptag)
        {
            CharPosInfoFlags flags = ptag->GetFlags();
            if (flags.HasMatrix())      pMatrixTag = ptag;
            if (flags.HasCxform())      pCxFormTag = ptag;
            if (flags.HasFilters())     pFiltersTag = ptag;
            if (flags.HasBlendMode())   pBlendModeTag = ptag;
            if (flags.HasDepth())       pDepthTag = ptag;
            if (flags.HasClipDepth())   pClipDepthTag = ptag;
            if (flags.HasRatio())       pRatioTag = ptag;
            if (flags.HasCharacterId()) pCharIdTag = ptag;
            if (flags.HasClassName())   pClassNameTag = ptag;
        }
    };
    struct SnapshotElement : public ListNode<SnapshotElement>
    {
        unsigned                    CreateFrame;
        int                         Depth;
        SourceTags                  Tags;
        UInt8                       PlaceType;
        UInt8                       Flags;
    };

    char SnapshotHeap[0x28];
    ArrayDH_POD<SnapshotElement*>       SnapshotSortedArray;
    ListNode<SnapshotElement>           SnapshotList;
    void*                               pOwnerSprite;

    SnapshotElement* FindDepth(int depth, UPInt* pidx = 0)
    {
        UPInt i = Alg::UpperBound(SnapshotSortedArray, depth, DepthLess);
        if (i != 0)
        {
            --i;
            if (SnapshotSortedArray[UPInt(i)]->Depth == depth)
            {
                if (pidx)
                    *pidx = i;
                return SnapshotSortedArray[UPInt(i)];
            }
        }
        return 0;
    }
private:
    static int DepthLess(int depth, const SnapshotElement* pse)
    {
        return (depth < pse->Depth);
    }
public:
    SnapshotElement* Scaleform_GFx_TimelineSnapshot_Add(int depth);
    SnapshotElement* Add(int depth) { return Scaleform_GFx_TimelineSnapshot_Add(depth); }
};

class PlaceObject2Tag : public GFxPlaceObjectBase {
public:
    enum PlaceObject2Flags
    {
        PO2_HasActions      = 0x80,
        PO2_HasClipBracket  = 0x40,
        PO2_HasName         = 0x20,
        PO2_HasRatio        = 0x10,
        PO2_HasCxform       = 0x08,
        PO2_HasMatrix       = 0x04,
        PO2_HasChar         = 0x02,
        PO2_FlagMove        = 0x01
    };

    UByte               pData[1];

    void                AddToTimelineSnapshot(TimelineSnapshot* snapshot, unsigned frame);

protected:
    UInt16              GetDepth() const;
    PlaceActionType     GetPlaceType() const;
};

inline UInt16 PlaceObject2Tag::GetDepth() const
{
    StreamContext    sc(pData);
    UByte po2Flags = sc.ReadU8();
    if (po2Flags & PO2_HasActions)
        sc.Skip(sizeof(void*));
    return (sc.ReadU16());
}

inline GFxPlaceObjectBase::PlaceActionType PlaceObject2Tag::GetPlaceType() const
{
    StreamContext    sc(pData);
    UByte po2Flags = sc.ReadU8();
    bool    hasChar         = (po2Flags & PO2_HasChar) != 0;
    bool    flagMove        = (po2Flags & PO2_FlagMove) != 0;
    if (hasChar && flagMove)
        return Place_Replace;
    else if (!hasChar && flagMove)
        return Place_Move;
    return Place_Add;
}

void PlaceObject2Tag::AddToTimelineSnapshot(TimelineSnapshot* psnapshot, unsigned frame)
{
    Trace("\n");
    UInt16 depth = GetDepth();
    UInt8  placeType = (UInt8)GetPlaceType();
    TimelineSnapshot::SnapshotElement* pse = psnapshot->FindDepth(depth);
    if (pse && pse->Flags & TimelineSnapshot::Flags_DeadOnArrival)
        pse = 0;

    if (!pse)
    {
        pse = psnapshot->Add(depth);
        pse->PlaceType   = placeType;
        pse->Tags.Assign(this);
        pse->CreateFrame = frame;
    }
    else
    {
        switch(placeType)
        {
        case Place_Move:
            pse->Tags.Union(this);
            break;
        case Place_Replace:
            if (pse->PlaceType != TimelineSnapshot::Place_Add)
                pse->PlaceType = Place_Replace;
            pse->Tags.Union(this);
            pse->CreateFrame = frame;
            break;
        default:
            pse->Tags.Assign(this);
            pse->CreateFrame = frame;
        }
    }
}

}}
}   // namespace ns_Scaleform_GFx_PlaceObject2Tag_AddToTimelineSnapshot

// @f4 0x1423150b0  Scaleform/gfx/GFx_SpriteDef.cpp:1348
namespace ns_Scaleform_GFx_PlaceObject3Tag_AddToTimelineSnapshot {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_SpriteDef.cpp, PlaceObject3Tag::AddToTimelineSnapshot
// src: PC_PDB_2019 0x1423150b0
// Note: SourceTags::Assign/Union use __forceinline, which is what the library's SF_INLINE expands to on MSVC (Kernel/SF_Types.h:388).

extern "C" const char str_empty_12[];

namespace Scaleform {

typedef unsigned char  UInt8;
typedef unsigned char  UByte;
typedef unsigned short UInt16;
typedef size_t         UPInt;
typedef ptrdiff_t      SPInt;

template<class T>
class ListNode
{
public:
    T* pPrev;
    T* pNext;
};

namespace GFx {

struct CharPosInfoFlags
{
    enum
    {
        Flags_HasDepth          = 0x001,
        Flags_HasCharacterId    = 0x002,
        Flags_HasMatrix         = 0x004,
        Flags_HasCxform         = 0x008,
        Flags_HasRatio          = 0x010,
        Flags_HasFilters        = 0x020,
        Flags_HasClipDepth      = 0x040,
        Flags_HasBlendMode      = 0x080,
        Flags_HasClassName      = 0x100
    };

    UInt16 Flags;

    CharPosInfoFlags() : Flags(0) {}
    CharPosInfoFlags(UInt16 flags) : Flags(flags) {}

    bool HasMatrix() const      { return (Flags & Flags_HasMatrix) != 0; }
    bool HasCxform() const      { return (Flags & Flags_HasCxform) != 0; }
    bool HasBlendMode() const   { return (Flags & Flags_HasBlendMode) != 0; }
    bool HasFilters() const     { return (Flags & Flags_HasFilters) != 0; }
    bool HasDepth() const       { return (Flags & Flags_HasDepth) != 0; }
    bool HasClipDepth() const   { return (Flags & Flags_HasClipDepth) != 0; }
    bool HasRatio() const       { return (Flags & Flags_HasRatio) != 0; }
    bool HasCharacterId() const { return (Flags & Flags_HasCharacterId) != 0; }
    bool HasClassName() const   { return (Flags & Flags_HasClassName) != 0; }
};

class TimelineSnapshot;

class ExecuteTag
{
public:
    virtual ~ExecuteTag();
    virtual void ex1(); virtual void ex2(); virtual void ex3();
    virtual void ex4(); virtual void ex5();
    virtual void AddToTimelineSnapshot(TimelineSnapshot* psnapshot, unsigned frame);
};

class GFxPlaceObjectBase : public ExecuteTag
{
public:
    enum PlaceActionType
    {
        Place_Add       = 0x00,
        Place_Move      = 0x01,
        Place_Replace   = 0x02
    };

    virtual void             Trace(const char* str) = 0;
    virtual void             pb1(); virtual void pb2();
    virtual CharPosInfoFlags GetFlags() const = 0;
};

class StreamContext
{
public:
    const UByte* pData;
    UPInt        DataSize;
    UPInt        CurByteIndex;
    UByte        CurBitIndex;

    StreamContext(const UByte* pdata, UPInt sz = ~(UPInt)0) :
        pData(pdata), DataSize(sz), CurByteIndex(0), CurBitIndex(0) {}

    UInt16 ReadU16()
    {
        Align();
        UInt16 v = (UInt16((pData[CurByteIndex]) | (unsigned(pData[CurByteIndex+1])<<8)));
        CurByteIndex += sizeof(UInt16);
        return v;
    }
    UInt8 ReadU8()
    {
        Align();
        return pData[CurByteIndex++];
    }
    void Skip(unsigned d)
    {
        Align();
        CurByteIndex += d;
    }
    void Align()
    {
        if (CurBitIndex != 0)
            ++CurByteIndex;
        CurBitIndex = 0;
    }
};

class TimelineSnapshot
{
public:
    enum PlaceType
    {
        Place_Add       = 0,
        Place_Move      = 1,
        Place_Replace   = 2,
        Place_Remove,
        Place_RemoveAndAdd,
        Place_Unknown = 255
    };
    enum FlagsType
    {
        Flags_NoReplaceAllowed = 0x1,
        Flags_DeadOnArrival    = 0x2
    };
    struct SourceTags
    {
        GFxPlaceObjectBase*         pMainTag;
        GFxPlaceObjectBase*         pMatrixTag;
        GFxPlaceObjectBase*         pCxFormTag;
        GFxPlaceObjectBase*         pFiltersTag;
        GFxPlaceObjectBase*         pBlendModeTag;
        GFxPlaceObjectBase*         pDepthTag;
        GFxPlaceObjectBase*         pClipDepthTag;
        GFxPlaceObjectBase*         pRatioTag;
        GFxPlaceObjectBase*         pCharIdTag;
        GFxPlaceObjectBase*         pClassNameTag;
        __forceinline void Assign(GFxPlaceObjectBase* ptag)
        {
            pMainTag = pMatrixTag = pCxFormTag = pFiltersTag =
                pBlendModeTag = pDepthTag = pClipDepthTag = pRatioTag =
                pCharIdTag = pClassNameTag = ptag;
        }
        __forceinline void Union(GFxPlaceObjectBase* ptag)
        {
            CharPosInfoFlags flags = ptag->GetFlags();
            if (flags.HasMatrix())      pMatrixTag = ptag;
            if (flags.HasCxform())      pCxFormTag = ptag;
            if (flags.HasFilters())     pFiltersTag = ptag;
            if (flags.HasBlendMode())   pBlendModeTag = ptag;
            if (flags.HasDepth())       pDepthTag = ptag;
            if (flags.HasClipDepth())   pClipDepthTag = ptag;
            if (flags.HasRatio())       pRatioTag = ptag;
            if (flags.HasCharacterId()) pCharIdTag = ptag;
            if (flags.HasClassName())   pClassNameTag = ptag;
        }
    };
    struct SnapshotElement : public ListNode<SnapshotElement>
    {
        unsigned                    CreateFrame;
        int                         Depth;
        SourceTags                  Tags;
        UInt8                       PlaceType;
        UInt8                       Flags;
    };

    char                       pad0[40];
    struct SortedArray
    {
        SnapshotElement** Data;
        UPInt             Size;
        UPInt             Policy;
        UPInt GetSize() const { return Size; }
        SnapshotElement* const& operator[](UPInt i) const { return Data[i]; }
    } SnapshotSortedArray;

    SnapshotElement* FindDepth(int depth, UPInt* pidx = 0)
    {
        UPInt i = UpperBound(SnapshotSortedArray, depth);
        if (i != 0)
        {
            --i;
            if (SnapshotSortedArray[UPInt(i)]->Depth == depth)
            {
                if (pidx)
                    *pidx = i;
                return SnapshotSortedArray[UPInt(i)];
            }
        }
        return 0;
    }
    SnapshotElement* Add(int depth);

private:
    static int DepthLess(int depth, const SnapshotElement* pse)
    {
        return (depth < pse->Depth);
    }
    template<class Array, class Value>
    static UPInt UpperBound(const Array& arr, const Value& val)
    {
        SPInt first = 0;
        SPInt len   = (SPInt)arr.GetSize();
        SPInt half;
        SPInt middle;
        while(len > 0)
        {
            half = len >> 1;
            middle = first + half;
            if(DepthLess(val, arr[middle]))
            {
                len = half;
            }
            else
            {
                first = middle + 1;
                len   = len - half - 1;
            }
        }
        return (UPInt)first;
    }
};

class PlaceObject3Tag : public GFxPlaceObjectBase
{
public:
    UByte pData[1];

    virtual void             Trace(const char* str);
    virtual CharPosInfoFlags GetFlags() const;
    virtual void             AddToTimelineSnapshot(TimelineSnapshot* psnapshot, unsigned frame);

protected:
    UInt16          GetDepth() const;
    PlaceActionType GetPlaceType() const;
};

inline UInt16 PlaceObject3Tag::GetDepth() const
{
    StreamContext sc(pData);
    UByte po2Flags = sc.ReadU8();
    if (po2Flags & 0x80)
        sc.Skip(sizeof(void*));
    sc.Skip(1);
    return (sc.ReadU16());
}

inline GFxPlaceObjectBase::PlaceActionType PlaceObject3Tag::GetPlaceType() const
{
    StreamContext sc(pData);
    UByte po2Flags = sc.ReadU8();
    bool hasChar  = (po2Flags & 0x02) != 0;
    bool flagMove = (po2Flags & 0x01) != 0;
    if (hasChar && flagMove)
        return Place_Replace;
    else if (!hasChar && flagMove)
        return Place_Move;
    return Place_Add;
}

void PlaceObject3Tag::AddToTimelineSnapshot(TimelineSnapshot* psnapshot, unsigned frame)
{
    Trace(str_empty_12);
    UInt16 depth = GetDepth();
    UInt8 placeType = (UInt8)GetPlaceType();
    TimelineSnapshot::SnapshotElement* pse = psnapshot->FindDepth(depth);
    if (pse && pse->Flags & TimelineSnapshot::Flags_DeadOnArrival)
        pse = 0;
    if (!pse)
    {
        pse = psnapshot->Add(depth);
        pse->PlaceType   = placeType;
        pse->Tags.Assign(this);
        pse->CreateFrame = frame;
    }
    else
    {
        switch(placeType)
        {
        case Place_Move:
            pse->Tags.Union(this);
            break;
        case Place_Replace:
            if (pse->PlaceType != TimelineSnapshot::Place_Add)
                pse->PlaceType = Place_Replace;
            pse->Tags.Union(this);
            pse->CreateFrame = frame;
            break;
        default:
            pse->Tags.Assign(this);
            pse->CreateFrame = frame;
        }
    }
}

}}
}   // namespace ns_Scaleform_GFx_PlaceObject3Tag_AddToTimelineSnapshot

// @f4 0x142315360  Scaleform/gfx/GFx_SpriteDef.cpp:482
namespace ns_Scaleform_GFx_PlaceObjectTag_AddToTimelineSnapshot {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_SpriteDef.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142315360
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
typedef unsigned __int64    UInt64;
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH_POD : AllocatorBaseDH<SID>, ConstructorPOD<T> {};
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
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH_POD : public ArrayBase<ArrayDataDH<T, AllocatorDH_POD<T, SID>, SizePolicy> >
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
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
{
};
}
namespace Scaleform { namespace Alg {
template<class Array, class Value, class Less>
UPInt UpperBoundSliced(const Array& arr, UPInt start, UPInt end, const Value& val, Less less)
{
    SPInt first = (SPInt)start;
    SPInt len   = (SPInt)(end - start);
    SPInt half;
    SPInt middle;
    while(len > 0)
    {
        half = len >> 1;
        middle = first + half;
        if(less(val, arr[middle]))
        {
            len = half;
        }
        else
        {
            first = middle + 1;
            len   = len - half - 1;
        }
    }
    return (UPInt)first;
}
template<class Array, class Value, class Less>
UPInt UpperBound(const Array& arr, const Value& val, Less less)
{
    return UpperBoundSliced(arr, 0, arr.GetSize(), val, less);
}
}}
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
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
}}
namespace Scaleform { namespace GFx {
class Resource : public NewOverrideBase<Stat_Default_Mem>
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
namespace Scaleform { namespace Render {
class Image;
}}
namespace Scaleform {
template<class T, int PageSize, class Allocator> class ListAllocBase
{
private:
    struct PageType
    {
    };
    struct NodeType
    {
    };
private:
    PageType*   FirstPage;
    PageType*   LastPage;
    unsigned    NumElementsInPage;
    NodeType*   FirstEmptySlot;
    void*       pHeapOrPtr;
};
template<class T, int PageSize=127, int SID=Stat_Default_Mem>
class ListAllocDH :
    public ListAllocBase<T, PageSize, AllocatorDH<T, SID> >
{
};
}
namespace Scaleform { namespace GFx {
struct StreamContext
{
    const UByte*    pData;
    UPInt           DataSize;
    UPInt           CurByteIndex;
    unsigned        CurBitIndex;
    StreamContext(const UByte* pdata, UPInt sz = Scaleform::UInt64(0xFFFFFFFFFFFFFFFF)) :
    pData(pdata), DataSize(sz), CurByteIndex(0), CurBitIndex(0) {}
    UInt16      ReadU16();
    void        Align();
    void        Skip(UInt32 d);
};
inline void StreamContext::Align()
{
    if (CurBitIndex != 0)
        ++CurByteIndex;
    CurBitIndex = 0;
}
inline UInt16 StreamContext::ReadU16()
{
    Align();
    UInt16 v = (UInt16((pData[CurByteIndex]) | (UInt32(pData[CurByteIndex+1])<<8)));
    CurByteIndex += sizeof(UInt16);
    return v;
}
inline void StreamContext::Skip(UInt32 d)
{
    Align();
    CurByteIndex += d;
}
}}
namespace Scaleform {
namespace GFx {
class DisplayObjContainer;
class TimelineSnapshot;
class ActionPriority
{
public:
    enum Priority
    {
        AP_Highest      = 0,
        AP_Initialize      ,
        AP_InitClip        ,
        AP_Construct       ,
        AP_Frame           ,
        AP_Normal = AP_Frame,
        AP_Load            ,
        AP_Count
    };
};
class ExecuteTag
{
public:
    virtual ~ExecuteTag() ;
    virtual void    Execute(DisplayObjContainer* m)                           ;
    virtual void    ExecuteWithPriority(DisplayObjContainer* m, ActionPriority::Priority prio) ;
    virtual bool    IsRemoveTag() const ;
    virtual bool    IsActionTag() const ;
    virtual bool    IsInitImportActionsTag() const ;
    virtual void AddToTimelineSnapshot(TimelineSnapshot*, unsigned) ;
    virtual void Trace(const char*) ;
};
class GFxPlaceObjectBase : public ExecuteTag
{
public:
    enum PlaceActionType
    {
        Place_Add       = 0x00,
        Place_Move      = 0x01,
        Place_Replace   = 0x02,
    };
};
class PlaceObjectTag : public GFxPlaceObjectBase
{
public:
    bool            HasCxForm;
    UByte           pData[1];
    void            AddToTimelineSnapshot(TimelineSnapshot*, unsigned frame);
protected:
    UInt16          GetDepth() const;
};
}}
namespace Scaleform { namespace GFx {
class TimelineSnapshot
{
public:
    enum FlagsType
    {
        Flags_NoReplaceAllowed = 0x1,
        Flags_DeadOnArrival    = 0x2
    };
    struct SourceTags
    {
        GFxPlaceObjectBase*         pMainTag;
        GFxPlaceObjectBase*         pMatrixTag;
        GFxPlaceObjectBase*         pCxFormTag;
        GFxPlaceObjectBase*         pFiltersTag;
        GFxPlaceObjectBase*         pBlendModeTag;
        GFxPlaceObjectBase*         pDepthTag;
        GFxPlaceObjectBase*         pClipDepthTag;
        GFxPlaceObjectBase*         pRatioTag;
        GFxPlaceObjectBase*         pCharIdTag;
        GFxPlaceObjectBase*         pClassNameTag;
        inline void Assign(GFxPlaceObjectBase* ptag)
        {
            pMainTag = pMatrixTag = pCxFormTag = pFiltersTag =
                pBlendModeTag = pDepthTag = pClipDepthTag = pRatioTag =
                pCharIdTag = pClassNameTag = ptag;
        }
    };
    struct SnapshotElement : public ListNode<SnapshotElement>
    {
        unsigned                    CreateFrame;
        int                         Depth;
        SourceTags                  Tags;
        UInt8                       PlaceType;
        UInt8                       Flags;
    };
    ListAllocDH<SnapshotElement, 50>    SnapshotHeap;
    ArrayDH_POD<SnapshotElement*>       SnapshotSortedArray;
    SnapshotElement* FindDepth(int depth, UPInt* pidx = 0)
    {
        UPInt i = Alg::UpperBound(SnapshotSortedArray, depth, DepthLess);
        if (i != 0)
        {
            --i;
            if (SnapshotSortedArray[UPInt(i)]->Depth == depth)
            {
                if (pidx)
                    *pidx = i;
                return SnapshotSortedArray[UPInt(i)];
            }
        }
        return 0;
    }
private:
    static int DepthLess(int depth, const SnapshotElement* pse)
    {
        return (depth < pse->Depth);
    }
public:
    SnapshotElement* Add(int depth);
};
}}
namespace Scaleform { namespace GFx {
void PlaceObjectTag::AddToTimelineSnapshot(TimelineSnapshot* psnapshot, unsigned frame)
{
    Trace("\n");
    UInt16 depth = GetDepth();
    TimelineSnapshot::SnapshotElement* pse = psnapshot->FindDepth(depth);
    if (pse && pse->Flags & TimelineSnapshot::Flags_DeadOnArrival)
        pse = 0;
    if (!pse)
    {
        pse = psnapshot->Add(depth);
        pse->PlaceType   = (UInt8)PlaceObjectTag::Place_Add;
        pse->Tags.Assign(this);
        pse->CreateFrame = frame;
    }
    else
    {
        pse->Tags.Assign(this);
        pse->CreateFrame = frame;
    }
    pse->Flags |= TimelineSnapshot::Flags_NoReplaceAllowed;
}
UInt16 PlaceObjectTag::GetDepth() const
{
    StreamContext    sc(pData);
    sc.Skip(2);
    return (sc.ReadU16());
}
}}
}   // namespace ns_Scaleform_GFx_PlaceObjectTag_AddToTimelineSnapshot

// @f4 0x142315490  Scaleform/gfx/GFx_SpriteDef.cpp:1463
namespace ns_Scaleform_GFx_RemoveObject2Tag_AddToTimelineSnapshot {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_SpriteDef.cpp, RemoveObject2Tag::AddToTimelineSnapshot;
//      Src/GFx/GFx_SpriteDef.h (TimelineSnapshot), Kernel/SF_Alg.h (UpperBound), Kernel/SF_ListAlloc.h, Kernel/SF_List.h
// src: PC_PDB_2019 0x142315490
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;
typedef unsigned char UByte;
typedef unsigned char UInt8;
typedef unsigned short UInt16;
typedef unsigned int UInt32;

namespace Scaleform {

namespace Alg {

template<class Array, class Value, class Less>
UPInt UpperBoundSliced(const Array& arr, UPInt start, UPInt end, const Value& val, Less less)
{
    SPInt first = (SPInt)start;
    SPInt len   = (SPInt)(end - start);
    SPInt half;
    SPInt middle;

    while(len > 0)
    {
        half = len >> 1;
        middle = first + half;
        if(less(val, arr[middle]))
        {
            len = half;
        }
        else
        {
            first = middle + 1;
            len   = len - half - 1;
        }
    }
    return (UPInt)first;
}

template<class Array, class Value, class Less>
UPInt UpperBound(const Array& arr, const Value& val, Less less)
{
    return UpperBoundSliced(arr, 0, arr.GetSize(), val, less);
}

}

template<class T>
struct ListNode {
    T* pPrev;
    T* pNext;
};

struct ArrayDefaultPolicy { UPInt Capacity; };
template<class T, int SID> struct AllocatorDH_POD { void* pHeap; };

template<class T, class Allocator, class SizePolicy>
struct ArrayDataDH
{
    typedef T value_type;
    T* Data;
    UPInt Size;
    SizePolicy Policy;
    void* pHeap;
};

template<class ArrayData>
class ArrayBase
{
public:
    ArrayData Data;
    UPInt GetSize() const { return Data.Size; }
    const typename ArrayData::value_type& operator[](UPInt index) const { return Data.Data[index]; }
    void RemoveAt(UPInt index);
};

template<class T, int SID>
class ArrayDH_POD : public ArrayBase<ArrayDataDH<T, AllocatorDH_POD<T, SID>, ArrayDefaultPolicy> >
{
};

namespace GFx {

class GFxPlaceObjectBase {
public:
    enum PlaceActionType
    {
        Place_Add       = 0x00,
        Place_Move      = 0x01,
        Place_Replace   = 0x02,
        Place_Remove    = 0x03
    };
    typedef void* EventArrayType;

    virtual ~GFxPlaceObjectBase();
    virtual void s01();
    virtual void s02();
    virtual void s03();
    virtual void s04();
    virtual void s05();
    virtual void s06();
    virtual void s07();
    virtual void s08();
    virtual EventArrayType* UnpackEventHandlers() const;
};

class ExecuteTag
{
public:
    typedef GFxPlaceObjectBase::EventArrayType EventArrayType;
    virtual ~ExecuteTag();
    virtual void e1();
    virtual void e2();
    virtual void e3();
    virtual void e4();
    virtual void e5();
    virtual void e6();
    virtual void Trace(const char* str);
    virtual void e8();
    virtual void CheckEventHandlers(void** ppse, EventArrayType* pEventHandlers);
};

class TimelineSnapshot {
public:
    enum PlaceType
    {
        Place_Add       = GFxPlaceObjectBase::Place_Add,
        Place_Move      = GFxPlaceObjectBase::Place_Move,
        Place_Replace   = GFxPlaceObjectBase::Place_Replace,
        Place_Remove    = GFxPlaceObjectBase::Place_Remove
    };
    enum FlagsType
    {
        Flags_NoReplaceAllowed = 0x1,
        Flags_DeadOnArrival    = 0x2
    };
    struct SourceTags
    {
        GFxPlaceObjectBase*         pMainTag;
        GFxPlaceObjectBase*         pMatrixTag;
        GFxPlaceObjectBase*         pCxFormTag;
        GFxPlaceObjectBase*         pFiltersTag;
        GFxPlaceObjectBase*         pBlendModeTag;
        GFxPlaceObjectBase*         pDepthTag;
        GFxPlaceObjectBase*         pClipDepthTag;
        GFxPlaceObjectBase*         pRatioTag;
        GFxPlaceObjectBase*         pCharIdTag;
        GFxPlaceObjectBase*         pClassNameTag;
        bool HasMainTag() const { return pMainTag != 0; }
    };
    struct SnapshotElement : public ListNode<SnapshotElement>
    {
        unsigned                    CreateFrame;
        int                         Depth;
        SourceTags                  Tags;
        UInt8                       PlaceType;
        UInt8                       Flags;
    };

    struct ListAllocDH
    {
        struct NodeType { NodeType* pNext; };
        void* FirstPage;
        void* LastPage;
        UPInt NumElementsInPage;
        NodeType* FirstEmptySlot;
        void* pHeapOrPtr;
        void Free(SnapshotElement* ptr)
        {
            NodeType* p = (NodeType*)ptr;
            p->pNext = FirstEmptySlot;
            FirstEmptySlot = p;
        }
    };
    struct SnapshotList_ : ListNode<SnapshotElement>
    {
        void Remove(SnapshotElement* pnode)
        {
            pnode->pPrev->pNext = pnode->pNext;
            pnode->pNext->pPrev = pnode->pPrev;
        }
    };

    ListAllocDH                         SnapshotHeap;
    ArrayDH_POD<SnapshotElement*, 2>    SnapshotSortedArray;
    SnapshotList_                       SnapshotList;
    void*                               pOwnerSprite;
    enum DirectionType
    {
        Direction_Forward,
        Direction_Backward
    } Direction;

    SnapshotElement* FindDepth(int depth, UPInt* pidx = 0)
    {
        UPInt i = Alg::UpperBound(SnapshotSortedArray, depth, DepthLess);
        if (i != 0)
        {
            --i;
            if (SnapshotSortedArray[UPInt(i)]->Depth == depth)
            {
                if (pidx)
                    *pidx = i;
                return SnapshotSortedArray[UPInt(i)];
            }
        }
        return 0;
    }
private:
    static int DepthLess(int depth, const SnapshotElement* pse)
    {
        return (depth < pse->Depth);
    }
public:
    SnapshotElement* Add(int depth);

    void RemoveAtIndex(UPInt idx)
    {
        SnapshotElement* pe = SnapshotSortedArray[idx];
        SnapshotList.Remove(pe);
        SnapshotSortedArray.RemoveAt(idx);
        SnapshotHeap.Free(pe);
    }
};

class RemoveObject2Tag : public ExecuteTag
{
public:
    UInt16 Depth;
    void AddToTimelineSnapshot(TimelineSnapshot* psnapshot, unsigned);
};

void RemoveObject2Tag::AddToTimelineSnapshot(TimelineSnapshot* psnapshot, unsigned)
{
    Trace("\n");
    UPInt index;
    TimelineSnapshot::SnapshotElement* pse = psnapshot->FindDepth(Depth, &index);
    if (pse && pse->PlaceType != TimelineSnapshot::Place_Add)
    {
        psnapshot->RemoveAtIndex(index);
        pse = 0;
    }
    if (pse)
    {
        if (pse->Tags.HasMainTag() && psnapshot->Direction == TimelineSnapshot::Direction_Forward)
        {
            GFxPlaceObjectBase::EventArrayType* pEventHandlers =
                pse->Tags.pMainTag->UnpackEventHandlers();

            if (pEventHandlers)
            {
                CheckEventHandlers((void**)&pse, pEventHandlers);
            }
        }
        if (pse)
            psnapshot->RemoveAtIndex(index);
    }
    if (!pse)
    {
        if (psnapshot->Direction == TimelineSnapshot::Direction_Forward)
        {
            pse = psnapshot->Add(Depth);
            pse->Depth  = Depth;
            pse->PlaceType  = TimelineSnapshot::Place_Remove;
            pse->Flags |= TimelineSnapshot::Flags_DeadOnArrival;
        }
    }
}

}}
}   // namespace ns_Scaleform_GFx_RemoveObject2Tag_AddToTimelineSnapshot

// @f4 0x142315630  Scaleform/kernel/sf_listalloc.h:122
namespace ns_Scaleform_ListAllocBase_Alloc_GFx {
struct SnapshotElement {
    uint8_t unk00[0x10];
    uint32_t id;
    uint32_t pad14;
    uint64_t values[10];
    uint8_t index;
    uint8_t flags;
};

SnapshotElement* Scaleform_ListAllocBase_allocate_GFx();

// Allocates and resets a slot.
SnapshotElement* Scaleform_ListAllocBase_Alloc_GFx() {
    SnapshotElement* slot = Scaleform_ListAllocBase_allocate_GFx();
    if (slot) {
        slot->id = 0xffffffff;
        for (int i = 0; i < 10; ++i) {
            slot->values[i] = 0;
        }
        slot->index = 0xff;
        slot->flags = 0;
    }
    return slot;
}
}   // namespace ns_Scaleform_ListAllocBase_Alloc_GFx

// @f4 0x142315750  Scaleform/kernel/sf_array.h:457
namespace ns_Scaleform_ArrayBase_Clear_TimelineSnapshot {
struct MemoryHeap
{
    virtual void unknown000();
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
    virtual void unknown060(void* pointer);
};

struct Object
{
    void* pointer;
    uint64_t unknown008;
    uint64_t unknown010;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayBase_Clear_TimelineSnapshot(Object* object)
{
    if (object->unknown008 <= 0ull || (object->unknown010 & ~1ull) <= 0ull)
    {
        object->unknown008 = 0ull;
        return;
    }
    if (object->pointer != NULL)
    {
        Scaleform_Memory_pGlobalHeap->unknown060(object->pointer);
        object->pointer = NULL;
    }
    object->unknown010 = 0ull;
    object->unknown008 = 0ull;
}
}   // namespace ns_Scaleform_ArrayBase_Clear_TimelineSnapshot

// @f4 0x1423157b0  Scaleform/gfx/GFx_SpriteDef.cpp:643
namespace ns_Scaleform_GFx_PlaceObject2Tag_ComputeDataSize {
struct Stream
{
    uint8_t unknown000[0x4c];
    uint32_t Pos;
    uint32_t DataSize;
    uint32_t FilePos;
};

int32_t Scaleform_GFx_Stream_GetTagEndPosition();

int64_t Scaleform_GFx_PlaceObject2Tag_ComputeDataSize(Stream* pin)
{
    int32_t value = pin->FilePos - pin->DataSize + pin->Pos;
    return Scaleform_GFx_Stream_GetTagEndPosition() - value;
}
}   // namespace ns_Scaleform_GFx_PlaceObject2Tag_ComputeDataSize

// @f4 0x1423157d0  Scaleform/gfx/GFx_SpriteDef.cpp:940
namespace ns_Scaleform_GFx_PlaceObject3Tag_ComputeDataSize {
struct Stream
{
    uint8_t unknown000[0x4c];
    uint32_t field04c;
    uint32_t field050;
    uint32_t field054;
};

int32_t Scaleform_GFx_Stream_GetTagEndPosition();

int64_t Scaleform_GFx_PlaceObject3Tag_ComputeDataSize(Stream* pin)
{
    int32_t value = pin->field054 - pin->field050 + pin->field04c;
    return Scaleform_GFx_Stream_GetTagEndPosition() - value;
}
}   // namespace ns_Scaleform_GFx_PlaceObject3Tag_ComputeDataSize

// @f4 0x1423157f0  Scaleform/gfx/GFx_SpriteDef.cpp:544
namespace ns_Scaleform_GFx_PlaceObjectTag_ComputeDataSize {
struct Stream
{
    uint8_t unknown000[0x4c];
    uint32_t field04c;
    uint32_t field050;
    uint32_t field054;
};

int32_t Scaleform_GFx_Stream_GetTagEndPosition();

int64_t Scaleform_GFx_PlaceObjectTag_ComputeDataSize(Stream* pin)
{
    int32_t value = pin->field054 - pin->field050 + pin->field04c;
    return Scaleform_GFx_Stream_GetTagEndPosition() - value;
}
}   // namespace ns_Scaleform_GFx_PlaceObjectTag_ComputeDataSize

// @f4 0x142315890  Scaleform/gfx/GFx_SpriteDef.cpp:189
// Always false (a trivial override).
bool Scaleform_GFx_SpriteDef_DefPointTestLocal()
{
    return false;
}

// @f4 0x1423158a0  Scaleform/gfx/GFx_SpriteDef.h:302
namespace ns_Scaleform_GFx_TimelineSnapshot_DepthLess {
struct SnapshotElement {
    char pad[0x14];
    int value;
};

int Scaleform_GFx_TimelineSnapshot_DepthLess(int depth, const SnapshotElement* pse) {
    return depth < pse->value;
}
}   // namespace ns_Scaleform_GFx_TimelineSnapshot_DepthLess

// @f4 0x1423158b0  Scaleform/kernel/sf_allocator.h:295
// Does nothing (an empty override or callback).
void Scaleform_ConstructorPOD_Destruct()
{
}

// @f4 0x1423158c0  Scaleform/gfx/GFx_LoadProcess.h:402
namespace ns_Scaleform_GFx_LoadProcess_EnterSpriteDef {
struct LoadProcess;

struct LoadProcess
{
	char pad00[0x3b8];
	unsigned int u3b8;
	char pad3bc[0x4];
	unsigned __int64 u3c0;
    void EnterSpriteDef(unsigned __int64 auiArg1);
};

void LoadProcess::EnterSpriteDef(unsigned __int64 psprite)
{
	u3b8 = 1;
	u3c0 = psprite;
}
}   // namespace ns_Scaleform_GFx_LoadProcess_EnterSpriteDef

// @f4 0x1423158e0  Scaleform/gfx/GFx_SpriteDef.cpp:527
namespace ns_Scaleform_GFx_GFxPlaceObjectUnpacked_Execute {

struct ASStringManager {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t StringSet;
    uint64_t pHeap;
    uint64_t pFreeStringNodes;
    uint64_t pStringNodePages;
    uint64_t pFreeTextBuffers;
    uint64_t pTextBufferPages;
    ASStringNode EmptyStringNode;
};

class DisplayObjContainer {
public:
    virtual void Slot0();
    virtual void CreateRenderNode();
    virtual void GetMatrix();
    virtual void SetMatrix();
    virtual void GetMatrix3D();
    virtual void SetMatrix3D();
    virtual void GetProjectionMatrix3D();
    virtual void SetProjectionMatrix3D();
    virtual void ClearProjectionMatrix3D();
    virtual void GetViewMatrix3D();
    virtual void SetViewMatrix3D();
    virtual void ClearViewMatrix3D();
    virtual void UpdateViewAndPerspective();
    virtual void UpdateTransform3D();
    virtual void Has3D();
    virtual void GetBlendMode();
    virtual void SetBlendMode();
    virtual void GetRatio();
    virtual void SetRatio();
    virtual void SetScale9Grid();
    virtual void PropagateScale9GridExists();
    virtual void SetX();
    virtual void GetX();
    virtual void SetY();
    virtual void GetY();
    virtual void SetZ();
    virtual void GetZ();
    virtual void SetXScale();
    virtual void GetXScale();
    virtual void SetYScale();
    virtual void GetYScale();
    virtual void SetZScale();
    virtual void GetZScale();
    virtual void SetRotation();
    virtual void GetRotation();
    virtual void SetXRotation();
    virtual void GetXRotation();
    virtual void SetYRotation();
    virtual void GetYRotation();
    virtual void SetFOV();
    virtual void GetFOV();
    virtual void SetFocalLength();
    virtual void GetFocalLength();
    virtual void SetProjectionCenter();
    virtual void GetProjectionCenter();
    virtual void SetWidth();
    virtual void GetWidth();
    virtual void SetHeight();
    virtual void GetHeight();
    virtual void GetMouseX();
    virtual void GetMouseY();
    virtual void GetAcceptAnimMoves();
    virtual void GetContinueAnimationFlag();
    virtual void SetAcceptAnimMoves();
    virtual void GetCacheAsBitmap();
    virtual void SetCacheAsBitmap();
    virtual void SetFilters();
    virtual void GetFilters();
    virtual void SetVisible();
    virtual void GetVisible();
    virtual void ForceShutdown();
    virtual void GetBounds();
    virtual void GetRectBounds();
    virtual void PointTestLocal();
    virtual void GetTopMostMouseEntity();
    virtual void GetCharacterDef();
    virtual void GetResourceMovieDef();
    virtual void GetFontManager();
    virtual void GetTopParent();
    virtual void GetRenderContainer();
    virtual void Restart();
    virtual void AdvanceFrame();
    virtual void OnEvent();
    virtual void OnEventLoad();
    virtual void OnUnloading();
    virtual void OnEventUnload();
    virtual void GetLog();
    virtual void IsVerboseAction();
    virtual void IsUsedAsMask();
    virtual void SetStateChangeFlags();
    virtual void GetStateChangeFlags();
    virtual void GetType();
    virtual void CreateNewInstanceName();
    virtual void GetDrawingContext();
    virtual void DoDisplayCallback();
    virtual void Slot85();
    virtual void Slot86();
    virtual void IsTabable();
    virtual void IsFocusRectEnabled();
    virtual void IsFocusEnabled();
    virtual void OnFocus();
    virtual void OnGettingKeyboardFocus();
    virtual void OnLosingKeyboardFocus();
    virtual void GetFocusRect();
    virtual void CloneInternalData();
    virtual void SetPause();
    virtual void OnKeyEvent();
    virtual void OnCharEvent();
    virtual void OnMouseWheelEvent();
    virtual void PropagateMouseEvent();
    virtual void OnMouseEvent();
    virtual void PropagateKeyEvent();
    virtual void SetDisplayCallback();
    virtual void CheckAdvanceStatus();
    virtual void PropagateNoAdvanceGlobalFlag();
    virtual void PropagateNoAdvanceLocalFlag();
    virtual void PropagateFocusGroupMask();
    virtual void GetCurrentFrame();
    virtual void GetLabeledFrame();
    virtual void GetFrameLabel();
    virtual void GotoFrame();
    virtual void GetLoadingFrame();
    virtual void ExecuteFrame0Events();
    virtual void HasLooped();
    virtual void SetPlayState();
    virtual void GetPlayState();
    virtual void GetCursorType();
    virtual void RemoveDisplayObject();
    virtual void AddDisplayObject(void* a, ASStringNode** held, uint64_t b, uint64_t c, int32_t d, int32_t e, uint64_t f, uint64_t g);
};

struct GFxPlaceObjectUnpacked {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

ASStringManager* Scaleform_GFx_InteractiveObject_GetStringManager(DisplayObjContainer* obj);
void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* c);

void Scaleform_GFx_GFxPlaceObjectUnpacked_Execute(GFxPlaceObjectUnpacked* self, DisplayObjContainer* m)
{
    ASStringNode* held = &Scaleform_GFx_InteractiveObject_GetStringManager(m)->EmptyStringNode;
    ++held->RefCount;
    m->AddDisplayObject(&self->unk10, &held, 0, 0, -1, 4, 0, 0);
    ASStringNode* part = held;
    if (--part->RefCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(part);
}
}   // namespace ns_Scaleform_GFx_GFxPlaceObjectUnpacked_Execute

// @f4 0x142315d00  Scaleform/gfx/GFx_SpriteDef.cpp:1458
uint64_t Scaleform_GFx_DisplayObjContainer_RemoveDisplayObject_int(uint64_t, uint32_t, uint64_t);

uint64_t Scaleform_GFx_RemoveObject2Tag_Execute(uint64_t self, uint64_t m)
{
    uint32_t outputValue1;
    const uint16_t value1 = *reinterpret_cast<const uint16_t*>(self + 0x8);
    outputValue1 = 0x40000;
    const uint64_t callResult1 = Scaleform_GFx_DisplayObjContainer_RemoveDisplayObject_int(m, static_cast<uint32_t>(value1), reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult1;
}

// @f4 0x142315d30  Scaleform/gfx/GFx_SpriteDef.cpp:1432
namespace ns_Scaleform_GFx_RemoveObjectTag_Execute {
struct RemoveObjectTag
{
    uint8_t unknown000[8];
    uint16_t unknown008;
    uint8_t unknown00a[6];
    uint16_t unknown010;
};

void Scaleform_GFx_DisplayObjContainer_RemoveDisplayObject_int(uint64_t object, uint16_t first, uint32_t* out);

void Scaleform_GFx_RemoveObjectTag_Execute(RemoveObjectTag* object, uint64_t m)
{
    uint32_t result = object->unknown010;
    Scaleform_GFx_DisplayObjContainer_RemoveDisplayObject_int(m, object->unknown008, &result);
}
}   // namespace ns_Scaleform_GFx_RemoveObjectTag_Execute

// @f4 0x142315d60  Scaleform/gfx/GFx_SpriteDef.cpp:1528
namespace ns_Scaleform_GFx_SetBackgroundColorTag_Execute {
struct MovieImpl
{
    virtual void unk00() = 0;
    virtual void GetMovieDef() = 0;
    virtual void GetCurrentFrame() = 0;
    virtual void HasLooped() = 0;
    virtual void GotoFrame() = 0;
    virtual void GotoLabeledFrame() = 0;
    virtual void SetPlayState() = 0;
    virtual void GetPlayState() = 0;
    virtual void IsValid() = 0;
    virtual void SetVisible() = 0;
    virtual void GetVisible() = 0;
    virtual void GetASTimerMs() = 0;
    virtual void SetViewport() = 0;
    virtual void GetViewport() = 0;
    virtual void SetViewScaleMode() = 0;
    virtual void GetViewScaleMode() = 0;
    virtual void SetViewAlignment() = 0;
    virtual void GetViewAlignment() = 0;
    virtual void GetVisibleFrameRect() = 0;
    virtual void GetSafeRect() = 0;
    virtual void SetSafeRect() = 0;
    virtual void SetEdgeAAMode() = 0;
    virtual void GetEdgeAAMode() = 0;
    virtual void Restart() = 0;
    virtual void Advance() = 0;
    virtual void Capture() = 0;
    virtual void GetDisplayHandle() = 0;
    virtual void SetCaptureThread() = 0;
    virtual void ShutdownRendering() = 0;
    virtual void IsShutdownRenderingComplete() = 0;
    virtual void SetPause() = 0;
    virtual void IsPaused() = 0;
    virtual void SetBackgroundColor(uint32_t* value) = 0;
    virtual void SetBackgroundAlpha() = 0;
    virtual float GetBackgroundAlpha() = 0;
    uint8_t unk08Data[0x2f78];
    uint32_t Flags;
};

union Color
{
    uint32_t value;
    uint8_t bytes[4];
};

struct SetBackgroundColorTag
{
    uint64_t unk00;
    Color color;
};

struct ASMovieRootBase
{
    uint8_t unk00[0x10];
    MovieImpl* pMovieImpl;
};

struct DisplayObjContainer
{
    uint8_t unk00[0x20];
    ASMovieRootBase* pASRoot;
};

void Scaleform_GFx_SetBackgroundColorTag_Execute(SetBackgroundColorTag* output, DisplayObjContainer* context)
{
    MovieImpl* target = context->pASRoot->pMovieImpl;
    if ((uint8_t)(target->Flags >> 17) & 1)
        return;

    float scaled = target->GetBackgroundAlpha() * 255.0f;
    double adjusted;
    if (scaled > 0.0f)
        adjusted = scaled + 0.5;
    else
        adjusted = scaled - 0.5;
    int rounded = (int)adjusted;

    output->color.bytes[3] = (uint8_t)rounded;
    uint32_t packed = output->color.value;
    target->SetBackgroundColor(&packed);
    target->Flags |= 0x20000;
}
}   // namespace ns_Scaleform_GFx_SetBackgroundColorTag_Execute

// @f4 0x1423163b0  Scaleform/gfx/GFx_SpriteDef.h:286
namespace ns_Scaleform_GFx_TimelineSnapshot_FindDepth {
namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

namespace Alg {
    // src: Scaleform SDK (Kernel/SF_Alg.h)
    template <class Array, class Value, class Less>
    UPInt UpperBoundSliced(const Array& arr, UPInt start, UPInt end, const Value& val, Less less)
    {
        SPInt first = (SPInt)start;
        SPInt len = (SPInt)(end - start);
        SPInt half;
        SPInt middle;

        while (len > 0) {
            half = len >> 1;
            middle = first + half;
            if (less(val, arr[middle])) {
                len = half;
            } else {
                first = middle + 1;
                len = len - half - 1;
            }
        }
        return (UPInt)first;
    }

    template <class Array, class Value, class Less>
    UPInt UpperBound(const Array& arr, const Value& val, Less less)
    {
        return UpperBoundSliced(arr, 0, arr.GetSize(), val, less);
    }
}

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

// src: Scaleform SDK (class shape): a POD array on a dynamic heap.  Reasoned layout.
template <class T, int SID, class SizePolicy>
class ArrayDH_POD {
public:
    UPInt GetSize() const { return Size; }
    const T& operator[](UPInt index) const { return Data[index]; }
    T& operator[](UPInt index) { return Data[index]; }

    T* Data;            // 00
    UPInt Size;         // 08
    SizePolicy Policy;  // 10
    const void* pHeap;  // 18
};

namespace GFx {

    class TimelineSnapshot {
    public:
        // src: PC_PDB_2019 (class and member names, layout)
        struct SnapshotElement {
            char pad00[0x10];
            unsigned int CreateFrame;  // 10
            int Depth;                 // 14
        };

        static bool DepthLess(int depth, const SnapshotElement* pe) { return depth < pe->Depth; }

        SnapshotElement* FindDepth(int depth, UPInt* pidx);

        char SnapshotHeap[0x28];                                                // 00
        ArrayDH_POD<SnapshotElement*, 2, ArrayDefaultPolicy> SnapshotSortedArray;  // 28
    };

    // src: PC_PDB_2019 0x1423163b0
    TimelineSnapshot::SnapshotElement* TimelineSnapshot::FindDepth(int depth, UPInt* pidx)
    {
        UPInt i = Alg::UpperBound(SnapshotSortedArray, depth, DepthLess);
        if (i > 0 && SnapshotSortedArray[--i]->Depth == depth) {
            if (pidx)
                *pidx = i;
            return SnapshotSortedArray[i];
        }
        return 0;
    }

}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_TimelineSnapshot_FindDepth

// @f4 0x1423164e0  Scaleform/gfx/GFx_SpriteDef.h:117
namespace ns_Scaleform_GFx_SpriteDef_GetFileBytes {
struct SpriteDef;
struct MovieDataDef;
struct LoadTaskData;

struct SpriteDef
{
	char pad00[0x20];
	MovieDataDef* p20;
};

struct MovieDataDef
{
	char pad00[0x40];
	LoadTaskData* pData;
};

struct LoadTaskData
{
	char pad00[0x50];
	unsigned int Header_FileLength;
};

unsigned int Scaleform_GFx_SpriteDef_GetFileBytes(SpriteDef* apThis)
{

	return apThis->p20->pData->Header_FileLength;
}
}   // namespace ns_Scaleform_GFx_SpriteDef_GetFileBytes

// @f4 0x1423164f0  Scaleform/gfx/GFx_LoadProcess.h:200
namespace ns_Scaleform_GFx_LoadProcess_GetFileURL {
struct LoadProcess;
struct LoadTaskData;

struct LoadProcess
{
	char pad00[0x38];
	LoadTaskData* p38;
    unsigned __int64 GetFileURL();
};

struct LoadTaskData
{
	char pad00[0x48];
	unsigned __int64 FileURL;
};

unsigned __int64 LoadProcess::GetFileURL()
{

	return (p38->FileURL & 0xfffffffffffffffc) + 0xc;
}
}   // namespace ns_Scaleform_GFx_LoadProcess_GetFileURL

// @f4 0x142316510  Scaleform/gfx/GFx_SpriteDef.h:118
// Record reached through a tagged pointer (low two bits are flags).
struct TaggedRecord
{
    uint8_t pad00[0xc];
    uint32_t value;  // 0x0c
};

struct RecordHolder
{
    uint8_t pad00[0x48];
    uintptr_t taggedRecord;  // 0x48
};

struct RecordLink
{
    uint8_t pad00[0x40];
    RecordHolder* holder;  // 0x40
};

struct RecordOwner
{
    uint8_t pad00[0x20];
    RecordLink* link;  // 0x20

    uint32_t* Scaleform_GFx_SpriteDef_GetFileURL();
};

// Returns the address of the value in the holder's record, with the pointer's tag bits cleared.
uint32_t* RecordOwner::Scaleform_GFx_SpriteDef_GetFileURL()
{
    TaggedRecord* record = (TaggedRecord*)(link->holder->taggedRecord & ~(uintptr_t)3);
    return &record->value;
}

// @f4 0x142316530  Scaleform/gfx/GFx_SpriteDef.cpp:747
uint64_t Scaleform_GFx_PlaceObject2Tag_GetFlags(uint64_t arg1, uint64_t arg2)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x8);
    *reinterpret_cast<uint16_t*>(arg2) = static_cast<uint16_t>(static_cast<uint32_t>((static_cast<uint8_t>(static_cast<uint32_t>(value1)) & 0x5f)));
    return arg2;
}

// @f4 0x142316540  Scaleform/gfx/GFx_SpriteDef.cpp:1075
namespace ns_Scaleform_GFx_PlaceObject3Tag_GetFlags {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_SpriteDef.cpp, PlaceObject3Tag::GetFlags
// src: PC_PDB_2019 0x142316540
typedef unsigned char UByte;
typedef unsigned char UInt8;
typedef unsigned short UInt16;
typedef unsigned int UInt32;
typedef unsigned __int64 UPInt;

namespace Scaleform {
namespace GFx {

struct CharPosInfoFlags
{
    UInt16 Flags;
    CharPosInfoFlags() : Flags(0) {}
    CharPosInfoFlags(UInt16 flags) : Flags(flags) {}
};

struct PlaceObject2Tag
{
    enum PlaceObject2Flags
    {
        PO2_HasActions      = 0x80,
    };
};

struct PlaceObject3Flags
{
    enum
    {
        PO3_HasBlendMode    = 0x02,
        PO3_HasFilters      = 0x01,
    };
};

class GFxPlaceObjectBase
{
public:
    virtual ~GFxPlaceObjectBase() {}
};

struct StreamContext
{
    const UByte* pData;
    UPInt        DataSize;
    UPInt        CurByteIndex;
    unsigned     CurBitIndex;

    StreamContext(const UByte* pdata, UPInt sz = (UPInt)-1) :
        pData(pdata), DataSize(sz), CurByteIndex(0), CurBitIndex(0) {}

    UInt8 ReadU8()
    {
        Align();
        return pData[CurByteIndex++];
    }
    void Skip(UInt32 d)
    {
        Align();
        CurByteIndex += d;
    }
    void Align()
    {
        if (CurBitIndex != 0)
            ++CurByteIndex;
        CurBitIndex = 0;
    }
};

class PlaceObject3Tag : public GFxPlaceObjectBase
{
public:
    virtual CharPosInfoFlags GetFlags() const;
private:
    UByte pData[1];
};

CharPosInfoFlags PlaceObject3Tag::GetFlags() const
{
    StreamContext    sc(pData);
    UByte po2Flags = sc.ReadU8();
    if (po2Flags & PlaceObject2Tag::PO2_HasActions)
        sc.Skip(sizeof(void*));
    UByte po3Flags = sc.ReadU8();
    return (UInt8)((po2Flags & 0x5f) | ((po3Flags & PlaceObject3Flags::PO3_HasFilters) << 5) | ((po3Flags & PlaceObject3Flags::PO3_HasBlendMode) << 6));
}

}}
}   // namespace ns_Scaleform_GFx_PlaceObject3Tag_GetFlags

// @f4 0x142316580  Scaleform/gfx/GFx_SpriteDef.cpp:578
struct Settings {
    uint8_t pad0[0x8];
    uint8_t enabled;
};

uint16_t* Scaleform_GFx_PlaceObjectTag_GetFlags(Settings* settings, uint16_t* result)
{
    uint8_t mask = settings->enabled != 0 ? 0xFF : 0x00;
    *result = (uint16_t)((mask & 8) | 7);
    return result;
}

// @f4 0x1423165a0  Scaleform/gfx/GFx_SpriteDef.h:110
namespace ns_Scaleform_GFx_SpriteDef_GetFrameCount {
struct SpriteDef
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
};
int Scaleform_GFx_SpriteDef_GetFrameCount(const SpriteDef* record)
{
    return record->unk30;
}
}   // namespace ns_Scaleform_GFx_SpriteDef_GetFrameCount

// @f4 0x1423165b0  Scaleform/gfx/GFx_SpriteDef.h:127
namespace ns_Scaleform_GFx_SpriteDef_GetFrameLabel {
struct SpriteDef;

struct SpriteDef
{
    uint8_t pad0[0x28];
    unsigned char m28; // +0x28
};

void Scaleform_GFx_MovieDataDef_TranslateNumberToFrameString(void*);

void Scaleform_GFx_SpriteDef_GetFrameLabel(SpriteDef* apArg1)
{
    Scaleform_GFx_MovieDataDef_TranslateNumberToFrameString(&apArg1->m28);
}
}   // namespace ns_Scaleform_GFx_SpriteDef_GetFrameLabel

// @f4 0x142316710  Scaleform/gfx/GFx_SpriteDef.h:111
namespace ns_Scaleform_GFx_SpriteDef_GetFrameRate {
struct SpriteDef;
struct MovieDataDef;
struct LoadTaskData;

struct SpriteDef
{
	char pad00[0x20];
	MovieDataDef* p20;
};

struct MovieDataDef
{
	char pad00[0x40];
	LoadTaskData* pData;
};

struct LoadTaskData
{
	char pad00[0x70];
	float Header_FPS;
};

float Scaleform_GFx_SpriteDef_GetFrameRate(SpriteDef* apThis)
{

	return apThis->p20->pData->Header_FPS;
}
}   // namespace ns_Scaleform_GFx_SpriteDef_GetFrameRate

// @f4 0x142316720  Scaleform/gfx/GFx_SpriteDef.h:112
struct Point2 {
    void* unk00;
    float x;
    float y;
};

Point2* Scaleform_GFx_SpriteDef_GetFrameRect(Point2* point, Point2* result)
{
    uint32_t zero = 0;
    result->x = 1.0f;
    result->y = 1.0f;
    *(uint32_t*)&result->unk00 = zero;
    ((uint32_t*)&result->unk00)[1] = zero;
    return result;
}

// @f4 0x142316740  Scaleform/gfx/GFx_SpriteDef.h:107
float Scaleform_GFx_SpriteDef_GetHeight()
{
    return 1.0f;
}

// @f4 0x142316750  Scaleform/gfx/GFx_SpriteDef.h:158
// Always false (a trivial override).
bool Scaleform_GFx_SpriteDef_GetInitActions()
{
    return false;
}

// @f4 0x142316760  Scaleform/gfx/GFx_SpriteDef.h:123
namespace ns_Scaleform_GFx_SpriteDef_GetLabeledFrame {
struct SpriteDef;

struct SpriteDef
{
    uint8_t pad0[0x28];
    unsigned char m28; // +0x28
};

void Scaleform_GFx_MovieDataDef_TranslateFrameString(void*);

void Scaleform_GFx_SpriteDef_GetLabeledFrame(SpriteDef* apArg1)
{
    Scaleform_GFx_MovieDataDef_TranslateFrameString(&apArg1->m28);
}
}   // namespace ns_Scaleform_GFx_SpriteDef_GetLabeledFrame

// @f4 0x142316770  Scaleform/gfx/GFx_SpriteDef.h:113
namespace ns_Scaleform_GFx_SpriteDef_GetLoadingFrame {
struct SpriteDef
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
};
int Scaleform_GFx_SpriteDef_GetLoadingFrame(const SpriteDef* record)
{
    return record->unk34;
}
}   // namespace ns_Scaleform_GFx_SpriteDef_GetLoadingFrame

// @f4 0x142316780  Scaleform/kernel/sf_list.h:157
namespace ns_Scaleform_List_GetNext_GFx_SpriteDef {
// Scaleform_List_GetNext_GFx_SpriteDef: getter at offset 0x8 (src: reasoned from mov rax,[rcx+0x8]; ret).
struct SnapshotElement {
    long long unk00;
    long long value;
};

long long Scaleform_List_GetNext_GFx_SpriteDef(SnapshotElement* p)
{
    return p->value;
}
}   // namespace ns_Scaleform_List_GetNext_GFx_SpriteDef

// @f4 0x142316790  Scaleform/gfx/GFx_SpriteDef.cpp:763
namespace ns_Scaleform_GFx_PlaceObject2Tag_GetPlaceType {
// src: PC_PDB_2019 0x142316790

namespace Scaleform
{
namespace GFx
{

class GFxPlaceObjectBase
{
public:
    enum PlaceActionType
    {
        PlaceActionType_Place = 0,
        PlaceActionType_Move = 1,
        PlaceActionType_Replace = 2
    };

    char m_base[8];
};

class PlaceObject3Tag : public GFxPlaceObjectBase
{
public:
    PlaceActionType GetPlaceType() const;

    unsigned char pData[1];
};

} // namespace GFx
} // namespace Scaleform

using namespace Scaleform::GFx;

Scaleform::GFx::GFxPlaceObjectBase::PlaceActionType
Scaleform::GFx::PlaceObject3Tag::GetPlaceType() const
{
    const unsigned char po2Flags = pData[0];
    const bool hasChar = (po2Flags & 2) != 0;
    const bool flagMove = (po2Flags & 1) != 0;

    if (hasChar && flagMove)
        return PlaceActionType_Replace;
    else if (!hasChar && flagMove)
        return PlaceActionType_Move;
    return PlaceActionType_Place;
}
}   // namespace ns_Scaleform_GFx_PlaceObject2Tag_GetPlaceType

// @f4 0x1423167c0  Scaleform/gfx/GFx_SpriteDef.cpp:1094
namespace ns_Scaleform_GFx_PlaceObject3Tag_GetPlaceType {
// src: PC_PDB_2019 0x1423167c0
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

namespace Scaleform
{
namespace GFx
{

class GFxPlaceObjectBase
{
public:
    enum PlaceActionType
    {
        PlaceActionType_Place = 0,
        PlaceActionType_Move = 1,
        PlaceActionType_Replace = 2
    };

    char m_base[8];
};

class PlaceObject3Tag : public GFxPlaceObjectBase
{
public:
    PlaceActionType GetPlaceType() const;

    unsigned char pData[1];
};

} // namespace GFx
} // namespace Scaleform

using namespace Scaleform::GFx;

Scaleform::GFx::GFxPlaceObjectBase::PlaceActionType
Scaleform::GFx::PlaceObject3Tag::GetPlaceType() const
{
    const unsigned char po2Flags = pData[0];
    const bool hasChar = (po2Flags & 2) != 0;
    const bool flagMove = (po2Flags & 1) != 0;

    if (hasChar && flagMove)
        return PlaceActionType_Replace;
    else if (!hasChar && flagMove)
        return PlaceActionType_Move;
    return PlaceActionType_Place;
}
}   // namespace ns_Scaleform_GFx_PlaceObject3Tag_GetPlaceType

// @f4 0x1423167f0  Scaleform/gfx/GFx_SpriteDef.h:154
namespace ns_Scaleform_GFx_SpriteDef_GetPlaylist {
struct Entry
{
    uint64_t value;
    uint32_t tag;
};

struct Object
{
    uint8_t unknown000[0x38];
    Entry* entries;
};

Entry* Scaleform_GFx_SpriteDef_GetPlaylist(Object* object, Entry* result, int32_t frameNumber)
{
    Entry* entry = &object->entries[frameNumber];
    result->value = entry->value;
    result->tag = entry->tag;
    return result;
}
}   // namespace ns_Scaleform_GFx_SpriteDef_GetPlaylist

// @f4 0x142316810  Scaleform/gfx/GFx_SpriteDef.h:173
int Scaleform_GFx_SpriteDef_GetResourceTypeCode(void* self) { return 33792; }

// @f4 0x142316820  Scaleform/gfx/GFx_SpriteDef.h:115
namespace ns_Scaleform_GFx_SpriteDef_GetSWFFlags {
struct MovieDataDef {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void a10();
    virtual void a11();
    virtual void a12();
    virtual void a13();
    virtual void a14();
    virtual void a15();
    virtual void a16();
    virtual void target();
};
struct SpriteDef {
    char m_pad[0x20];
    MovieDataDef* m_obj;
};

void Scaleform_GFx_SpriteDef_GetSWFFlags(SpriteDef* self) { self->m_obj->target(); }
}   // namespace ns_Scaleform_GFx_SpriteDef_GetSWFFlags

// @f4 0x142316830  Scaleform/kernel/sf_array.h:451
namespace ns_Scaleform_ArrayBase_GetSize_TimelineDef {
// Scaleform_ArrayBase_GetSize_TimelineDef: getter at offset 0x8 (src: reasoned from mov rax,[rcx+0x8]; ret).
struct Self {
    long long unk00;
    long long value;
};

long long Scaleform_ArrayBase_GetSize_TimelineDef(Self* self)
{
    return self->value;
}
}   // namespace ns_Scaleform_ArrayBase_GetSize_TimelineDef

// @f4 0x142316840  Scaleform/kernel/sf_array.h:451
namespace ns_Scaleform_ArrayBase_GetSize_TimelineSnapshot {
// Scaleform_ArrayBase_GetSize_TimelineSnapshot: getter at offset 0x8 (src: reasoned from mov rax,[rcx+0x8]; ret).
struct Self {
    long long unk00;
    long long value;
};

long long Scaleform_ArrayBase_GetSize_TimelineSnapshot(Self* self)
{
    return self->value;
}
}   // namespace ns_Scaleform_ArrayBase_GetSize_TimelineSnapshot

// @f4 0x142316850  Scaleform/gfx/GFx_SpriteDef.h:116
// Returns zero.
int Scaleform_GFx_SpriteDef_GetTagCount() { return 0; }

// @f4 0x142316860  Scaleform/gfx/GFx_SpriteDef.h:98
int Scaleform_GFx_SpriteDef_GetType(void* self) { return 3; }

// @f4 0x142316870  Scaleform/gfx/GFx_SpriteDef.h:114
namespace ns_Scaleform_GFx_SpriteDef_GetVersion {
// Scaleform_GFx_SpriteDef_GetVersion: calls virtual function 9 of the object held at +0x20.
// src: reasoned (name unknown)
class MovieDataDef {
public:
    virtual void Unk00();
    virtual void GetKey();
    virtual void GetResourceTypeCode();
    virtual void GetResourceReport();
    virtual void GetType();
    virtual void Display();
    virtual void DefPointTestLocal();
    virtual void GetBoundsLocal();
    virtual void GetRectBoundsLocal();
    virtual void GetVersion();  // 48
};

struct SpriteDef {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    MovieDataDef* inner;  // 20

    void Scaleform_GFx_SpriteDef_GetVersion();
};

void SpriteDef::Scaleform_GFx_SpriteDef_GetVersion()
{
    inner->GetVersion();
}
}   // namespace ns_Scaleform_GFx_SpriteDef_GetVersion

// @f4 0x142316880  Scaleform/gfx/GFx_SpriteDef.h:106
float Scaleform_GFx_SpriteDef_GetWidth()
{
    return 1.0f;
}

// @f4 0x142316890  Scaleform/gfx/gfx_charposinfo.h:69
// src: reasoned - extracts bit one from a 16-bit flag value.
unsigned int GetWordSecondFlag(const unsigned short* flags)
{
    return (*flags >> 1) & 1;
}

// @f4 0x1423168a0  Scaleform/gfx/gfx_charposinfo.h:67
namespace ns_Scaleform_GFx_CharPosInfoFlags_HasClipDepth {
struct CharPosInfoFlags;

struct CharPosInfoFlags
{
	unsigned short u0;
    unsigned int HasClipDepth();
};

unsigned int CharPosInfoFlags::HasClipDepth()
{

	return (u0 >> 6) & 1;
}
}   // namespace ns_Scaleform_GFx_CharPosInfoFlags_HasClipDepth

// @f4 0x1423168b0  Scaleform/gfx/gfx_charposinfo.h:66
unsigned int Scaleform_GFx_CharPosInfoFlags_HasDepth(const unsigned short* value)
{
    return static_cast<unsigned int>(*value) & 0x1u;
}

// @f4 0x1423168c0  Scaleform/gfx/GFx_SpriteDef.cpp:831
struct ByteStreamReader {
    char pad0[0x29];
    bool pendingBits;
    char pad2a[0x22];
    uint32_t position;
    uint32_t bufferEnd;
    uint32_t streamEnd;
    char pad58[8];
    uint8_t* buffer;
};

void Scaleform_GFx_Stream_PopulateBuffer1(ByteStreamReader* reader);
void Scaleform_GFx_Stream_SetPosition(ByteStreamReader* reader, uint32_t offset);

// Reads one byte and returns its top bit
// src: reasoned name
uint32_t Scaleform_GFx_PlaceObject2Tag_HasEventHandlers(ByteStreamReader* reader)
{
    reader->pendingBits = false;
    if (static_cast<int>(reader->bufferEnd - reader->position) < 1) {
        Scaleform_GFx_Stream_PopulateBuffer1(reader);
    }
    uint8_t value = reader->buffer[reader->position];
    reader->position++;
    Scaleform_GFx_Stream_SetPosition(reader, reader->position + (reader->streamEnd - reader->bufferEnd - 1));
    return value >> 7;
}

// @f4 0x142316950  Scaleform/gfx/GFx_SpriteDef.cpp:182
namespace ns_Scaleform_GFx_SpriteDef_InitEmptyClipDef {
struct SpriteDef;

struct SpriteDef
{
	char pad00[0x30];
	unsigned int u30;
	char pad34[0x4];
	Member38_Object k38;
    void InitEmptyClipDef();
};

void Scaleform_ArrayData_Resize_TimelineDef_264(void*, unsigned int);

void SpriteDef::InitEmptyClipDef()
{
	u30 = 1;
	Scaleform_ArrayData_Resize_TimelineDef_264(&k38, 1);
}
}   // namespace ns_Scaleform_GFx_SpriteDef_InitEmptyClipDef

// @f4 0x142316970  Scaleform/kernel/sf_array.h:597
namespace ns_Scaleform_ArrayBase_InsertAt_TimelineSnapshot {
// The executable's own statically linked memmove (not the DLL import).
void* memmove_2(void* destination, const void* source, size_t size);

struct PointerVector;
void Scaleform_ArrayDataDH_Resize_TimelineSnapshot(PointerVector* vector, size_t size);

struct PointerVector {
    void** data;
    size_t size;
};

// Inserts item at index, shifting the tail up by one.
void Scaleform_ArrayBase_InsertAt_TimelineSnapshot(PointerVector* vector, size_t index, void* const& val) {
    Scaleform_ArrayDataDH_Resize_TimelineSnapshot(vector, vector->size + 1);
    size_t size = vector->size;
    if (index < size - 1) {
        memmove_2(&vector->data[index + 1], &vector->data[index], (size - index - 1) * sizeof(void*));
    }
    vector->data[index] = val;
}
}   // namespace ns_Scaleform_ArrayBase_InsertAt_TimelineSnapshot

// @f4 0x142316a30  Scaleform/gfx/GFx_SpriteDef.cpp:263
namespace ns_Scaleform_GFx_TimelineSnapshot_MakeSnapshot {
struct ExecuteTag {
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk30(void* arg, uint32_t index);
};

struct ElementArray {
    ExecuteTag** data;
    uint32_t size;
    uint32_t unk0c;
};

struct TimelineDef {
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0a();
    virtual void unk58(ElementArray* out, uint32_t index);
};

void Scaleform_GFx_TimelineSnapshot_MakeSnapshot(void* arg, TimelineDef* pdef, uint32_t startFrame, uint32_t endFrame)
{
    if (startFrame > endFrame)
        return;

    for (uint32_t index = startFrame; index <= endFrame; ++index) {
        ElementArray elements;
        pdef->unk58(&elements, index);
        for (uint32_t i = 0; i < elements.size; ++i) {
            elements.data[i]->unk30(arg, index);
        }
    }
}
}   // namespace ns_Scaleform_GFx_TimelineSnapshot_MakeSnapshot

// @f4 0x142316ae0  Scaleform/gfx/GFx_SpriteDef.cpp:1453
namespace ns_Scaleform_GFx_RemoveObject2Tag_Read {
// src: PC_PDB_2019 0x142316ae0

namespace Scaleform {
namespace GFx {

class Stream {
private:
    bool PopulateBuffer(int size);

public:
    virtual ~Stream();

    char pad08[0x20];
    unsigned char CurrentByte; // 0x28
    unsigned char UnusedBits;   // 0x29
    char pad2A[0x22];
    unsigned int Pos;          // 0x4C
    int DataSize;              // 0x50
    char pad54[0x0C];
    unsigned char* pBuffer;    // 0x60

    inline unsigned short ReadU16() {
        UnusedBits = 0;
        if (DataSize - (int)Pos < 2) {
            PopulateBuffer(2);
        }
        unsigned short v = (unsigned short)(pBuffer[Pos] | (pBuffer[Pos + 1] << 8));
        Pos += 2;
        return v;
    }
};

class LoadProcess {
public:
    char pad00[0x50];
    Stream ProcessInfo;        // 0x50
    char padProcessInfo[0x418 - (0x50 + sizeof(Stream))];
    Stream* pAltStream;        // 0x418

    inline Stream* GetStream() {
        return pAltStream ? pAltStream : &ProcessInfo;
    }

    inline unsigned short ReadU16() {
        return GetStream()->ReadU16();
    }
};

class ExecuteTag {
public:
    virtual ~ExecuteTag();
};

class RemoveObject2Tag : public ExecuteTag {
public:
    unsigned short Depth; // offset 0x08

    virtual void Read(LoadProcess* p);
};

void RemoveObject2Tag::Read(LoadProcess* p) {
    Depth = p->ReadU16();
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_RemoveObject2Tag_Read

// @f4 0x142316b50  Scaleform/gfx/GFx_SpriteDef.cpp:1426
namespace ns_Scaleform_GFx_RemoveObjectTag_Read {
namespace Scaleform {
namespace GFx {

class Stream {
public:
    uint8_t pad00[0x29];
    bool ResyncFile;        // +0x29
    uint8_t pad2a[0x22];
    unsigned int Pos;       // +0x4c
    unsigned int DataSize;  // +0x50
    uint8_t pad54[0x0c];
    uint8_t* pBuffer;       // +0x60

private:
    bool PopulateBuffer(int size);

public:

    uint16_t ReadU16() {
        ResyncFile = false;
        if (static_cast<int>(DataSize - Pos) < 2) {
            PopulateBuffer(2);
        }
        uint16_t val = static_cast<uint16_t>((static_cast<uint16_t>(pBuffer[Pos + 1]) << 8) | pBuffer[Pos]);
        Pos += 2;
        return val;
    }
};

class LoadProcess {
public:
    uint8_t pad00[0x50];
    Stream ProcessStream;   // +0x50
    uint8_t padb8[0x418 - 0xb8];
    Stream* pAltStream;     // +0x418

    Stream* GetStream() {
        return pAltStream ? pAltStream : &ProcessStream;
    }

    uint16_t ReadU16() {
        return GetStream()->ReadU16();
    }
};

class RemoveObject2Tag {
public:
    virtual ~RemoveObject2Tag();
    virtual void Read(LoadProcess* p);
    uint16_t Depth;         // +0x08
};

class RemoveObjectTag : public RemoveObject2Tag {
public:
    uint16_t Id;            // +0x10
    virtual void Read(LoadProcess* p);
};

} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x142316b50
void Scaleform::GFx::RemoveObjectTag::Read(LoadProcess* p) {
    Id = p->ReadU16();
    Depth = p->ReadU16();
}
}   // namespace ns_Scaleform_GFx_RemoveObjectTag_Read

// @f4 0x142316c30  Scaleform/gfx/GFx_SpriteDef.cpp:1540
// Three one-byte colour components, stored blue-first; the trace below names them
// red-first.
struct ColorBgr
{
    uint8_t blue;  // +0x00
    uint8_t green; // +0x01
    uint8_t red;   // +0x02
};

// The pending operation: a small vtable object carrying one colour at +0x08.
struct ColorOperation
{
    void* vtable;   // +0x00
    ColorBgr color; // +0x08
};

// The object the operation is applied to. It owns a trace stream at +0x20, an embedded
// change sink at +0x50 and, at +0x418, the sink actually in use when there is one.
struct StateOwner
{
    uint64_t field00;     // +0x00
    uint64_t field08;     // +0x08
    uint64_t field10;     // +0x10
    uint64_t field18;     // +0x18
    uint64_t traceStream; // +0x20
    uint8_t gap28[0x28];  // +0x28
    uint64_t defaultSink; // +0x50
    uint8_t gap58[0x3c0]; // +0x58
    uint64_t* sink;       // +0x418
};

void Scaleform_GFx_Stream_ReadRgb(uint64_t* sink, const ColorBgr* color);
void Scaleform_GFx_LogBase_Scaleform_GFx_LoadProcess_LogParse(void* stream, const char* format, int first, int second, int third);

// Hands the operation's colour to the owner's change sink and notes it on the owner's
// trace stream.
// src: STRING "  SetBackgroundColor: (%d %d %d)\n"
void TraceSetBackgroundColor(ColorOperation* operation, StateOwner* owner)
{
    uint64_t* sink = owner->sink;
    if (sink == 0) {
        sink = &owner->defaultSink;
    }

    Scaleform_GFx_Stream_ReadRgb(sink, &operation->color);

    Scaleform_GFx_LogBase_Scaleform_GFx_LoadProcess_LogParse(&owner->traceStream, "  SetBackgroundColor: (%d %d %d)\n",
                  operation->color.red, operation->color.green, operation->color.blue);
}

// @f4 0x142317070  Scaleform/gfx/GFx_SpriteDef.cpp:250
namespace ns_Scaleform_GFx_TimelineSnapshot_Remove {
namespace Scaleform {
namespace GFx {

struct SnapshotElement  // src: PDB 1.10.155
{
    SnapshotElement* prev;  // +0x00
    SnapshotElement* next;  // +0x08
    char pad10[4];          // +0x10
    int32_t depth;          // +0x14
};

struct TimelineSnapshot  // src: PDB 1.10.155
{
    char snapshotHeap[0x18];          // +0x00
    SnapshotElement* firstEmptySlot;  // +0x18
    char heapTail[8];                 // +0x20
    SnapshotElement** sortedData;     // +0x28
    int64_t sortedCount;              // +0x30
    char tail[0x30];                  // +0x38

    void Remove(int depth);  // src: PC_PDB_2019 0x142317070
};

}  // namespace GFx
}  // namespace Scaleform

void Scaleform_ArrayBase_RemoveAt_TimelineSnapshot(Scaleform::GFx::SnapshotElement*** array, int64_t index);

void Scaleform::GFx::TimelineSnapshot::Remove(int depth)  // src: PC_PDB_2019 0x142317070
{
    int64_t size = sortedCount;
    int64_t low = 0;
    if (size > 0)
    {
        SnapshotElement** data = sortedData;
        do
        {
            int64_t half = size >> 1;
            int64_t mid = half + low;
            SnapshotElement* node = data[mid];
            if (depth < node->depth)
                size = half;
            else
            {
                low = mid + 1;
                size += -1 - half;
            }
        } while (size > 0);

        if (low != 0)
        {
            int64_t index = low - 1;
            SnapshotElement* found = data[index];
            if (found->depth == depth)
            {
                if (data[index] != nullptr)
                {
                    found->prev->next = found->next;
                    found->next->prev = found->prev;
                    Scaleform_ArrayBase_RemoveAt_TimelineSnapshot(&sortedData, index);
                    found->prev = firstEmptySlot;
                    firstEmptySlot = found;
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_TimelineSnapshot_Remove

// @f4 0x142317110  Scaleform/kernel/sf_array.h:578
namespace ns_Scaleform_ArrayBase_RemoveAt_TimelineSnapshot {
struct MemoryHeap
{
    virtual void unknown000();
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
    virtual void unknown060(void* pointer);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern void* memmove_2(void* destination, const void* source, uint64_t size);

void Scaleform_ArrayBase_RemoveAt_TimelineSnapshot(ArrayData* object, uint64_t index)
{
    uint64_t count = object->count;
    if (count == 1)
    {
        if ((object->unknown010 & ~1ull) > 0ull)
        {
            uint64_t* elements = object->elements;
            if (elements != NULL)
            {
                MemoryHeap* allocator = Scaleform_Memory_pGlobalHeap;
                allocator->unknown060(elements);
                object->elements = NULL;
            }
            object->unknown010 = 0;
        }
        object->count = 0;
    }
    else
    {
        uint64_t* elements = object->elements;
        memmove_2(elements + index, elements + index + 1, (count - index) * 8 - 8);
        --object->count;
    }
}
}   // namespace ns_Scaleform_ArrayBase_RemoveAt_TimelineSnapshot

// @f4 0x142317190  Scaleform/gfx/GFx_SpriteDef.h:327
uint64_t Scaleform_ArrayBase_RemoveAt_TimelineSnapshot(uint64_t, uint64_t, uint64_t);

uint64_t Scaleform_GFx_TimelineSnapshot_RemoveAtIndex(uint64_t self, uint64_t idx)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x28);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + (idx * 8));
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value2 + 0x8);
    *reinterpret_cast<uint64_t*>(value3 + 0x8) = value4;
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value2 + 0x8);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value2);
    *reinterpret_cast<uint64_t*>(value6) = value7;
    Scaleform_ArrayBase_RemoveAt_TimelineSnapshot((self + 0x28), idx, value6);
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(self + 0x18);
    *reinterpret_cast<uint64_t*>(value2) = value10;
    *reinterpret_cast<uint64_t*>(self + 0x18) = value2;
    return value10;
}

// @f4 0x1423171e0  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_TimelineSnapshot {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorDH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return ((MemoryHeap*)pheapAddr)->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
namespace GFx {
class TimelineSnapshot
{
public:
    struct SnapshotElement;
};
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1423171e0
template <>
void ArrayDataBase<Scaleform::GFx::TimelineSnapshot::SnapshotElement*, AllocatorDH_POD<Scaleform::GFx::TimelineSnapshot::SnapshotElement*, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorDH_POD<Scaleform::GFx::TimelineSnapshot::SnapshotElement*, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::GFx::TimelineSnapshot::SnapshotElement**)Allocator::Realloc(Data, sizeof(Scaleform::GFx::TimelineSnapshot::SnapshotElement*) * newCapacity);
        } else {
            Data = (Scaleform::GFx::TimelineSnapshot::SnapshotElement**)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::TimelineSnapshot::SnapshotElement*) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_TimelineSnapshot

// @f4 0x142317290  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_TimelineDef_Frame_264 {
namespace Scaleform {
	typedef unsigned __int64 UPInt;

	struct AllocInfo {
		unsigned StatId;
		AllocInfo(unsigned statId = 0) : StatId(statId) {}
	};

	class MemoryHeap {
	public:
		virtual void v0();
		virtual void v1();
		virtual void v2();
		virtual void v3();
		virtual void v4();
		virtual void v5();
		virtual void v6();
		virtual void v7();
		virtual void v8();
		virtual void v9();
		virtual void v10();
		virtual void* Realloc(void* oldPtr, UPInt newSize);
		virtual void Free(void* ptr);
		virtual void v13();
		virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
	};
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap; // Scaleform::Memory::pGlobalHeap

namespace Scaleform {
	class Memory {
	public:
		static void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(thisPtr, size, &info); }
		static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
		static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
	};

	template <int Stat>
	class AllocatorBaseLH {
	public:
		static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(Stat)); }
		static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
		static void Free(void* p) { Memory::Free(p); }
	};

	namespace GFx { namespace TimelineDef { struct Frame { char data[16]; }; } }

	template <class T, int Stat>
	struct AllocatorLH : AllocatorBaseLH<Stat> {
		static bool IsMovable() { return true; }
	};

	struct ArrayDefaultPolicy {
		UPInt Capacity;
		UPInt GetMinCapacity() const { return 0; }
		UPInt GetGranularity() const { return 4; }
		bool NeverShrinking() const { return false; }
		UPInt GetCapacity() const { return Capacity; }
		void SetCapacity(UPInt capacity) { Capacity = capacity; }
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataBase {
		T* Data;
		UPInt Size;
		SizePolicy Policy;

		void Reserve(const void* pheapAddr, UPInt newCapacity);
	};

	// src: PC_PDB_2019 0x142317290
	template <>
	void ArrayDataBase<GFx::TimelineDef::Frame, AllocatorLH<GFx::TimelineDef::Frame, 264>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
	{
		typedef AllocatorLH<GFx::TimelineDef::Frame, 264> Alloc;
		if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
			return;
		if (newCapacity < Policy.GetMinCapacity())
			newCapacity = Policy.GetMinCapacity();
		if (newCapacity == 0) {
			if (Data) {
				Alloc::Free(Data);
				Data = 0;
			}
			Policy.SetCapacity(0);
		} else {
			UPInt gran = Policy.GetGranularity();
			UPInt capacity = (newCapacity + gran - 1) / gran * gran;
			if (Data)
				Data = (GFx::TimelineDef::Frame*)Alloc::Realloc(Data, sizeof(GFx::TimelineDef::Frame) * capacity);
			else
				Data = (GFx::TimelineDef::Frame*)Alloc::Alloc(pheapAddr, sizeof(GFx::TimelineDef::Frame) * capacity);
			Policy.SetCapacity(capacity);
		}
	}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_TimelineDef_Frame_264

// @f4 0x142317340  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_TimelineDef_264 {
// Stand-in for the engine's dynamic array: 16-byte elements, data/size/capacity at 0/8/0x10.
struct Frame {
    uint64_t field0;
    uint32_t field1;
};

struct Array {
    Frame* data;   // 0x00
    size_t size;          // 0x08
    size_t capacity;      // 0x10

    void Scaleform_ArrayData_Resize_TimelineDef_264(size_t newSize);
};

void Scaleform_ArrayDataBase_Reserve_TimelineDef_264(Array* array, Array* owner, size_t newCapacity);

// Resize the array to newSize, zero-initialising any new elements.
void Array::Scaleform_ArrayData_Resize_TimelineDef_264(size_t newSize) {
    size_t size = this->size;
    if (newSize < size) {
        if (newSize < this->capacity / 2) {
            size_t newCap = newSize;
            Scaleform_ArrayDataBase_Reserve_TimelineDef_264(this, this, newCap);
        }
    } else {
        if (newSize > this->capacity) {
            size_t newCap = newSize + newSize / 4;
            Scaleform_ArrayDataBase_Reserve_TimelineDef_264(this, this, newCap);
        }
    }
    this->size = newSize;
    if (newSize > size) {
        Frame* p = this->data + size;
        size_t count = newSize - size;
        while (count != 0) {
            if (p != nullptr) {
                p->field0 = 0;
                p->field1 = 0;
            }
            ++p;
            --count;
        }
    }
}
}   // namespace ns_Scaleform_ArrayData_Resize_TimelineDef_264

// @f4 0x1423173d0  Scaleform/kernel/sf_array.h:298
uint64_t Scaleform_ArrayDataBase_Reserve_TimelineSnapshot(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayDataDH_Resize_TimelineSnapshot(uint64_t self, uint64_t newSize)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x18);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    if (!(newSize >= value2)) {
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self + 0x10);
        if (!(newSize >= (value3 >> 1))) {
            const uint64_t callResult1 = Scaleform_ArrayDataBase_Reserve_TimelineSnapshot(self, value1, newSize);
            *reinterpret_cast<uint64_t*>(self + 0x8) = newSize;
            return;
        }
        *reinterpret_cast<uint64_t*>(self + 0x8) = newSize;
        return;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    if (!(newSize <= value3)) {
        const uint64_t callResult1 = Scaleform_ArrayDataBase_Reserve_TimelineSnapshot(self, value1, ((newSize >> 2) + newSize));
        *reinterpret_cast<uint64_t*>(self + 0x8) = newSize;
        return;
    }
    *reinterpret_cast<uint64_t*>(self + 0x8) = newSize;
    return;
}

// @f4 0x142317440  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_TimelineSnapshot {
// Sets the element count of a growable buffer, reallocating when it outgrows or shrinks well below its capacity.
struct GrowBuffer
{
    void* data;
    unsigned long long size;
    unsigned long long capacity;
};

void Scaleform_ArrayDataBase_Reserve_TimelineSnapshot(GrowBuffer* buffer, void* context, unsigned long long newCapacity);

void Scaleform_ArrayDataBase_ResizeNoConstruct_TimelineSnapshot(GrowBuffer* buffer, void* pheapAddr, unsigned long long newSize)
{
    if (newSize < buffer->size) {
        if (newSize < (buffer->capacity >> 1)) {
            Scaleform_ArrayDataBase_Reserve_TimelineSnapshot(buffer, pheapAddr, newSize);
        }
    } else if (newSize > buffer->capacity) {
        Scaleform_ArrayDataBase_Reserve_TimelineSnapshot(buffer, pheapAddr, newSize + (newSize >> 2));
    }
    buffer->size = newSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_TimelineSnapshot

// @f4 0x1423174a0  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_TimelineDef_Frame_264 {
// Container of 0x10-byte items: the item block at +0, the item count at +8 and the
// allocated capacity (in items, rounded up to a multiple of four by the allocator)
// at +0x10.
struct Container {
    void* data;         // +0x00
    uint64_t size;      // +0x08
    uint64_t capacity;  // +0x10
};

// Grows or frees the item block to hold `count` items.
void Scaleform_ArrayDataBase_Reserve_TimelineDef_264(Container* self, void* allocator, uint64_t count);

// Sets the item count, reallocating the block when the new count leaves too little
// room (below half the capacity) or does not fit (above the capacity; the block then
// grows by 25%).
void Scaleform_ArrayDataBase_ResizeNoConstruct_TimelineDef(Container* self, void* pheapAddr, uint64_t newSize)
{
    if (newSize < self->size) {
        if (newSize < (self->capacity >> 1))
            Scaleform_ArrayDataBase_Reserve_TimelineDef_264(self, pheapAddr, newSize);
    } else if (newSize > self->capacity) {
        Scaleform_ArrayDataBase_Reserve_TimelineDef_264(self, pheapAddr, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_TimelineDef_Frame_264

// @f4 0x142317500  Scaleform/gfx/GFx_SpriteDef.cpp:838
uint32_t Scaleform_GFx_PlaceObject2Tag_RestructureForEventHandlers(uint64_t pdata)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(pdata + 0x8);
    *reinterpret_cast<uint64_t*>(pdata + 0x1) = 0;
    *reinterpret_cast<uint8_t*>(pdata) = static_cast<uint8_t>(static_cast<uint32_t>(value1));
    return static_cast<uint32_t>(value1);
}

// @f4 0x142317510  Scaleform/kernel/sf_stringhash.h:207
void Scaleform_HashSetBase_Set_uint(uint64_t* object, uint64_t* other, uint64_t* values);

void Scaleform_StringHashLH_Set_uint(uint64_t* object, uint64_t first, uint64_t second)
{
    uint64_t values[2] = { first, second };
    Scaleform_HashSetBase_Set_uint(object, object, values);
}

// @f4 0x142317530  Scaleform/gfx/GFx_PlayerImpl.h:783
class DispatchInterface_17 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual void ReservedSlot26() = 0;
    virtual void ReservedSlot27() = 0;
    virtual void ReservedSlot28() = 0;
    virtual void ReservedSlot29() = 0;
    virtual void ReservedSlot30() = 0;
    virtual void ReservedSlot31() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint64_t Scaleform_GFx_MovieImpl_SetBackgroundColorByTag(uint64_t self, uint64_t color)
{
    uint32_t outputValue1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(color);
    outputValue1 = value1;
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_17*>(self)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1));
    *reinterpret_cast<uint32_t*>(self + 0x2f80) = (*reinterpret_cast<const uint32_t*>(self + 0x2f80) | 0x20000);
    return callResult1;
}

// @f4 0x142317610  Scaleform/gfx/GFx_SpriteDef.h:138
namespace ns_Scaleform_GFx_SpriteDef_SetLoadingPlaylistFrame {
extern const char str_Invalid_SWF_file_failed_to_load_sprite_s[];

namespace Scaleform {

class Log
{
public:
    void LogError(const char* fmt, ...);
};

Log* Scaleform_Log_GetGlobalLog();   // Log::GetGlobalLog

namespace GFx {

class ExecuteTag;

struct TimelineDef
{
    struct Frame
    {
        ExecuteTag** pTagPtrList;
        unsigned int TagCount;
    };
};

class LogState
{
public:
    Log* GetLog() const
    {
        return pLog ? pLog : Scaleform_Log_GetGlobalLog();
    }

    char pad00[0x20];
    Log* pLog;              // 0x20
};

class TimelineIODef
{
public:
    virtual void Dummy0();
    virtual void Dummy1();
    virtual void Dummy2();
    virtual void Dummy3();
    virtual void Dummy4();
    virtual void Dummy5();
    virtual void Dummy6();
    virtual void Dummy7();
    virtual void Dummy8();
    virtual void Dummy9();
    virtual void Dummy10();
    virtual void Dummy11();
    virtual void Dummy12();
    virtual void Dummy13();
    virtual void Dummy14();
    virtual void Dummy15();
    virtual void Dummy16();
    virtual void Dummy17();
    virtual void Dummy18();
    virtual void Dummy19();
    virtual void Dummy20();

    char pad08[0x18];
};

class SpriteDef : public TimelineIODef
{
public:
    virtual void SetLoadingPlaylistFrame(const TimelineDef::Frame& frame, LogState* plog);

    void* pMovieDef;                        // 0x20
    void* NamedFrames;                      // 0x28
    int FrameCount;                         // 0x30
    int LoadingFrame;                       // 0x34
    TimelineDef::Frame* PlaylistData;       // 0x38
    uint64_t PlaylistSize;                  // 0x40
};

// src: PC_PDB_2019 0x142317610
void SpriteDef::SetLoadingPlaylistFrame(const TimelineDef::Frame& frame, LogState* plog)
{
    if ((int)PlaylistSize <= LoadingFrame)
    {
        if (plog && plog->GetLog())
        {
            uint64_t count = PlaylistSize;
            plog->GetLog()->LogError(str_Invalid_SWF_file_failed_to_load_sprite_s, LoadingFrame + 1, (unsigned int)count);
        }
        return;
    }
    TimelineDef::Frame& dst = PlaylistData[LoadingFrame];
    dst.pTagPtrList = frame.pTagPtrList;
    dst.TagCount = frame.TagCount;
}

} }
}   // namespace ns_Scaleform_GFx_SpriteDef_SetLoadingPlaylistFrame

// @f4 0x142317720  Scaleform/gfx/GFx_SpriteDef.cpp:469
// Does nothing (an empty override or callback).
void Scaleform_GFx_GFxPlaceObjectUnpacked_Trace()
{
}

// @f4 0x142317730  Scaleform/gfx/GFx_SpriteDef.cpp:1384
// Does nothing (an empty override or callback).
void Scaleform_GFx_PlaceObject3Tag_Trace()
{
}

// @f4 0x142317740  Scaleform/gfx/GFx_SpriteDef.cpp:506
// Does nothing (an empty override or callback).
void Scaleform_GFx_PlaceObjectTag_Trace()
{
}

// @f4 0x142317750  Scaleform/gfx/GFx_SpriteDef.cpp:1513
// Does nothing (an empty override or callback).
void Scaleform_GFx_RemoveObject2Tag_Trace()
{
}

// @f4 0x142317760  Scaleform/gfx/GFx_SpriteDef.cpp:1437
// Does nothing (an empty override or callback).
void Scaleform_GFx_RemoveObjectTag_Trace()
{
}

// @f4 0x142317770  Scaleform/gfx/GFx_SpriteDef.cpp:1311
// Does nothing (an empty override or callback).
void Scaleform_GFx_PlaceObject2Tag_TraceBase()
{
}

// @f4 0x142317780  Scaleform/gfx/GFx_SpriteDef.h:237
namespace ns_Scaleform_GFx_TimelineSnapshot_SourceTags_Union {
// src: PC_PDB_2019 0x142317780
// Records the place-object tag as the source of every property its flags say it carries.

namespace Scaleform
{
namespace GFx
{
    struct PlaceFlags
    {
        enum
        {
            Flag_Move = 0x01,
            Flag_HasCharacter = 0x02,
            Flag_HasMatrix = 0x04,
            Flag_HasCxform = 0x08,
            Flag_HasRatio = 0x10,
            Flag_HasName = 0x20,
            Flag_HasClipDepth = 0x40,
            Flag_HasClipActions = 0x80,
            Flag_HasFilterList = 0x100
        };

        PlaceFlags() : Flags(0) {}

        bool Test(int shift) const { return (static_cast<uint8_t>(Flags >> shift) & 1) != 0; }

        uint16_t Flags;
    };

    class ExecuteTag
    {
    public:
        virtual ~ExecuteTag();
        virtual void Execute1();
        virtual void Execute2();
        virtual void Execute3();
        virtual void Execute4();
        virtual void Execute5();
        virtual void Execute6();
        virtual void Execute7();
        virtual void Execute8();
        virtual void Execute9();
        virtual PlaceFlags GetFlags() const;
    };

    class GFxPlaceObjectBase : public ExecuteTag
    {
    };

    class TimelineSnapshot
    {
    public:
        struct SourceTags
        {
            GFxPlaceObjectBase* pMainTag;
            GFxPlaceObjectBase* pMatrixTag;
            GFxPlaceObjectBase* pCxFormTag;
            GFxPlaceObjectBase* pFiltersTag;
            GFxPlaceObjectBase* pBlendModeTag;
            GFxPlaceObjectBase* pDepthTag;
            GFxPlaceObjectBase* pClipDepthTag;
            GFxPlaceObjectBase* pRatioTag;
            GFxPlaceObjectBase* pCharIdTag;
            GFxPlaceObjectBase* pClassNameTag;

            void Union(GFxPlaceObjectBase* ptag);
        };
    };

    void TimelineSnapshot::SourceTags::Union(GFxPlaceObjectBase* ptag)
    {
        PlaceFlags flags = ptag->GetFlags();
        if (flags.Test(2))
            pMatrixTag = ptag;
        if (flags.Test(3))
            pCxFormTag = ptag;
        if (flags.Test(5))
            pFiltersTag = ptag;
        if (flags.Test(7))
            pBlendModeTag = ptag;
        if (flags.Test(0))
            pDepthTag = ptag;
        if (flags.Test(6))
            pClipDepthTag = ptag;
        if (flags.Test(4))
            pRatioTag = ptag;
        if (flags.Test(1))
            pCharIdTag = ptag;
        if (flags.Test(8))
            pClassNameTag = ptag;
    }
}
}
}   // namespace ns_Scaleform_GFx_TimelineSnapshot_SourceTags_Union

// @f4 0x142317c50  Scaleform/gfx/GFx_SpriteDef.cpp:606
namespace ns_Scaleform_GFx_PlaceObjectTag_Unpack {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_SpriteDef.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142317c50
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
typedef unsigned __int64    UInt64;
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
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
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
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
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
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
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
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
public:
    static const unsigned Rows = 2;
    T   M[Rows][4];
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
typedef Matrix2x4<float> Matrix2F;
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
namespace Scaleform { namespace Render {
class Cxform
{
public:
    __declspec(align(16)) float M[2][4];
};
}}
namespace Scaleform {
namespace GFx {
using Render::Cxform;
using Render::Matrix2F;
}}
namespace Scaleform { namespace GFx {
class ResourceId
{
    UInt32    Id;
public:
    inline explicit ResourceId(UInt32 resId)                  { Id = resId; }
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
};
}}
namespace Scaleform { namespace Render {
class Image;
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
public:
    typedef ContextImpl::Entry          Entry;
};
}}}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry
{
};
}}
namespace Scaleform { namespace Render {
class FilterSet : public RefCountBase<FilterSet, Stat_Default_Mem>
{
};
}}
namespace Scaleform { namespace GFx {
struct StreamContext
{
    const UByte*    pData;
    UPInt           DataSize;
    UPInt           CurByteIndex;
    unsigned        CurBitIndex;
    StreamContext(const UByte* pdata, UPInt sz = Scaleform::UInt64(0xFFFFFFFFFFFFFFFF)) :
    pData(pdata), DataSize(sz), CurByteIndex(0), CurBitIndex(0) {}
    UInt16      ReadU16();
    void        ReadMatrix(Render::Matrix2F *pm);
    void        ReadCxformRgb(Render::Cxform *pcxform);
    void        Align();
};
inline void StreamContext::Align()
{
    if (CurBitIndex != 0)
        ++CurByteIndex;
    CurBitIndex = 0;
}
inline UInt16 StreamContext::ReadU16()
{
    Align();
    UInt16 v = (UInt16((pData[CurByteIndex]) | (UInt32(pData[CurByteIndex+1])<<8)));
    CurByteIndex += sizeof(UInt16);
    return v;
}
}}
namespace Scaleform { namespace GFx {
struct CharPosInfoFlags
{
    enum
    {
        Flags_HasDepth          = 0x001,
        Flags_HasCharacterId    = 0x002,
        Flags_HasMatrix         = 0x004,
        Flags_HasCxform         = 0x008,
        Flags_HasRatio          = 0x010,
        Flags_HasFilters        = 0x020,
        Flags_HasClipDepth      = 0x040,
        Flags_HasBlendMode      = 0x080,
        Flags_HasClassName      = 0x100,
        Flags_HasVisibility     = 0x200,
    };
    UInt16               Flags;
    inline void SetMatrixFlag()        { Flags |= Flags_HasMatrix; }
    inline void SetCxFormFlag()        { Flags |= Flags_HasCxform; }
    inline void SetDepthFlag()         { Flags |= Flags_HasDepth; }
    inline void SetCharacterIdFlag()   { Flags |= Flags_HasCharacterId; }
};
class CharPosInfo
{
public:
    Cxform              ColorTransform;
    Matrix2F            Matrix_1;
    Ptr<Render::FilterSet> pFilters;
    float               Ratio;
    int                 Depth;
    ResourceId          CharacterId;
    const char*         ClassName;
    UInt16              ClipDepth;
    CharPosInfoFlags    Flags;
    inline void SetMatrixFlag()        { Flags.SetMatrixFlag(); }
    inline void SetCxFormFlag()        { Flags.SetCxFormFlag(); }
    inline void SetDepthFlag()         { Flags.SetDepthFlag(); }
    inline void SetCharacterIdFlag()   { Flags.SetCharacterIdFlag(); }
};
}}
namespace Scaleform {
namespace GFx {
class SwfEvent;
class ExecuteTag
{
};
class GFxPlaceObjectBase : public ExecuteTag
{
public:
    typedef ArrayLH<SwfEvent*, StatMD_Tags_Mem> EventArrayType;
    enum PlaceActionType
    {
        Place_Add       = 0x00,
        Place_Move      = 0x01,
        Place_Replace   = 0x02,
    };
    struct UnpackedData
    {
        CharPosInfo         Pos;
        EventArrayType*     pEventHandlers;
        const char*         Name;
        PlaceActionType     PlaceType;
    };
    virtual void                Unpack(UnpackedData& data) = 0;
};
class PlaceObjectTag : public GFxPlaceObjectBase
{
public:
    bool            HasCxForm;
    UByte           pData[1];
    void            Unpack(GFxPlaceObjectBase::UnpackedData& data);
};
}}
namespace Scaleform { namespace GFx {
void PlaceObjectTag::Unpack(GFxPlaceObjectBase::UnpackedData& data)
{
    StreamContext    sc(pData);
    data.Name           = 0;
    data.pEventHandlers = 0;
    data.PlaceType      = Place_Add;
    data.Pos.SetCharacterIdFlag();
    data.Pos.CharacterId= ResourceId(sc.ReadU16());
    data.Pos.SetDepthFlag();
    data.Pos.Depth      = sc.ReadU16();
    data.Pos.SetMatrixFlag();
    sc.ReadMatrix(&data.Pos.Matrix_1);
    if (HasCxForm)
    {
        data.Pos.SetCxFormFlag();
        sc.ReadCxformRgb(&data.Pos.ColorTransform);
    }
}
}}
}   // namespace ns_Scaleform_GFx_PlaceObjectTag_Unpack

// @f4 0x1423181e0  Scaleform/gfx/GFx_SpriteDef.cpp:868
namespace ns_Scaleform_GFx_PlaceObject2Tag_UnpackBase {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_SpriteDef.cpp, PlaceObject2Tag::UnpackBase
// src: PC_PDB_2019 0x1423181e0

namespace Scaleform { namespace Render {
struct Matrix2F { float M[2][4]; };
struct Cxform { float M[2][4]; };
}}

namespace Scaleform { namespace GFx {

typedef unsigned char UByte;
typedef unsigned char UInt8;
typedef unsigned short UInt16;
typedef unsigned int UInt32;
typedef size_t UPInt;

struct StreamContext
{
    const UByte*    pData;
    UPInt           DataSize;
    UPInt           CurByteIndex;
    unsigned        CurBitIndex;

    StreamContext(const UByte* pdata, UPInt sz = (UPInt)-1) :
        pData(pdata), DataSize(sz), CurByteIndex(0), CurBitIndex(0) {}

    UInt16      ReadU16()
    {
        Align();
        UInt16 v = (UInt16((pData[CurByteIndex]) | (UInt32(pData[CurByteIndex + 1]) << 8)));
        CurByteIndex += sizeof(UInt16);
        return v;
    }
    UInt8       ReadU8()
    {
        Align();
        return pData[CurByteIndex++];
    }
    void        Scaleform_GFx_StreamContext_ReadMatrix(Render::Matrix2F* pm);
    void        Scaleform_GFx_StreamContext_ReadCxformRgba(Render::Cxform* pcxform);
    void        ReadMatrix(Render::Matrix2F* pm) { Scaleform_GFx_StreamContext_ReadMatrix(pm); }
    void        ReadCxformRgba(Render::Cxform* pcxform) { Scaleform_GFx_StreamContext_ReadCxformRgba(pcxform); }
    void        Align()
    {
        if(CurBitIndex != 0)
            ++CurByteIndex;
        CurBitIndex = 0;
    }
    void        Skip(UInt32 d)
    {
        Align();
        CurByteIndex += d;
    }
};

struct CharPosInfo
{
    enum
    {
        Flag_CharacterId = 0x02,
        Flag_Matrix      = 0x04,
        Flag_CxForm      = 0x08,
        Flag_Ratio       = 0x10,
        Flag_ClipDepth   = 0x40
    };
    Render::Cxform  ColorTransform;
    Render::Matrix2F Matrix_1;
    char            pad0[8];
    float           Ratio;
    unsigned        Depth;
    unsigned        CharacterId;
    char            pad1[12];
    UInt16          ClipDepth;
    UInt16          Flags;
    char            pad2[12];

    void SetCharacterIdFlag() { Flags |= Flag_CharacterId; }
    void SetMatrixFlag()      { Flags |= Flag_Matrix; }
    void SetCxFormFlag()      { Flags |= Flag_CxForm; }
    void SetRatioFlag()       { Flags |= Flag_Ratio; }
    void SetClipDepthFlag()   { Flags |= Flag_ClipDepth; }
};

struct UnpackedData
{
    enum PlaceActionType { Place_Add = 0, Place_Move = 1, Place_Replace = 2 };
    CharPosInfo     Pos;
    void*           pEventHandlers;
    const char*     Name;
    int             PlaceType;
    char            pad[12];
};

class PlaceObject2Tag
{
public:
    enum
    {
        PO2_FlagMove     = 0x01,
        PO2_HasChar      = 0x02,
        PO2_HasMatrix    = 0x04,
        PO2_HasCxform    = 0x08,
        PO2_HasRatio     = 0x10,
        PO2_HasName      = 0x20,
        PO2_HasClipBracket = 0x40,
        PO2_HasActions   = 0x80
    };

    virtual ~PlaceObject2Tag();
    virtual void FUN_s1();
    virtual void FUN_s2();
    virtual void FUN_s3();
    virtual void FUN_s4();
    virtual void FUN_s5();
    virtual void FUN_s6();
    virtual void FUN_s7();
    virtual void FUN_s8();
    virtual void FUN_s9();
    virtual void FUN_s10();
    virtual void ProcessEventHandlers(UnpackedData& data, StreamContext& sc, const UByte* pdata, UInt8 version);

    void UnpackBase(UnpackedData& data, UInt8 version);

    UByte pData[1];
};

void PlaceObject2Tag::UnpackBase(UnpackedData& data, UInt8 version)
{
    StreamContext sc(pData);
    UByte po2Flags = sc.ReadU8();
    if(po2Flags & PO2_HasActions)
        sc.Skip(sizeof(void*));
    data.Pos.Depth = sc.ReadU16();
    if(po2Flags & PO2_HasChar)
    {
        data.Pos.SetCharacterIdFlag();
        data.Pos.CharacterId = sc.ReadU16();
    }
    if(po2Flags & PO2_HasMatrix)
    {
        data.Pos.SetMatrixFlag();
        sc.ReadMatrix(&data.Pos.Matrix_1);
    }
    if(po2Flags & PO2_HasCxform)
    {
        data.Pos.SetCxFormFlag();
        sc.ReadCxformRgba(&data.Pos.ColorTransform);
    }
    if(po2Flags & PO2_HasRatio)
    {
        data.Pos.SetRatioFlag();
        data.Pos.Ratio = (float)sc.ReadU16() / (float)65535;
    }
    if(po2Flags & PO2_HasName)
    {
        sc.Align();
        data.Name = (const char*)pData + sc.CurByteIndex;
        char c;
        while((c = sc.ReadU8()) != 0) {}
    }
    else
        data.Name = 0;
    if(po2Flags & PO2_HasClipBracket)
    {
        data.Pos.SetClipDepthFlag();
        data.Pos.ClipDepth = sc.ReadU16();
    }
    if(po2Flags & PO2_HasActions)
    {
        ProcessEventHandlers(data, sc, pData, version);
    }
    else
        data.pEventHandlers = 0;

    bool hasChar = (po2Flags & PO2_HasChar) != 0;
    bool flagMove = (po2Flags & PO2_FlagMove) != 0;
    data.PlaceType = UnpackedData::Place_Add;
    if(hasChar && flagMove)
    {
        data.PlaceType = UnpackedData::Place_Replace;
    }
    else if(!hasChar && flagMove)
    {
        data.PlaceType = UnpackedData::Place_Move;
    }
}

}}
}   // namespace ns_Scaleform_GFx_PlaceObject2Tag_UnpackBase

// @f4 0x1423185f0  Scaleform/kernel/sf_listalloc.h:156
namespace ns_Scaleform_ListAllocBase_allocate_GFx {
struct AllocInfo
{
	AllocInfo(uint32_t a_statId) : statId(a_statId) {}

	uint32_t statId;  // 00
};

class MemoryHeap
{
public:
	virtual void Unk00();
	virtual void Size();
	virtual void GetMemoryStats();
	virtual void ContainsBlockImpl();
	virtual void AllocateAlignImpl();
	virtual void DeallocateAlignImpl();
	virtual void TryAllocateImpl();
	virtual void GetName();
	virtual void Allocate();
	virtual void Deallocate();
	virtual void* Alloc(size_t a_size, const AllocInfo* a_info);  // 50

	void* AllocWithInfo(size_t a_size, uint32_t a_statId) { AllocInfo info(a_statId); return Alloc(a_size, &info); }
};

struct SnapshotElement
{
	uint8_t data[0x70];
};

struct PoolPage
{
	SnapshotElement elements[50];  // 0000
	PoolPage*   next;          // 15E0
};

struct PagedPool
{
	SnapshotElement* Scaleform_ListAllocBase_allocate_GFx();

	PoolPage*    firstPage;          // 00
	PoolPage*    lastPage;           // 08
	uint32_t     numElementsInPage;  // 10
	uint32_t     pad14;              // 14
	SnapshotElement* freeList;           // 18
	MemoryHeap*  heap;               // 20
};

SnapshotElement* PagedPool::Scaleform_ListAllocBase_allocate_GFx()
{
	SnapshotElement* element = freeList;
	if (element) {
		freeList = *reinterpret_cast<SnapshotElement**>(element);
		return element;
	}
	if (numElementsInPage < 50)
		return &lastPage->elements[numElementsInPage++];

	PoolPage* page = static_cast<PoolPage*>(heap->AllocWithInfo(sizeof(PoolPage), 2));
	page->next = 0;
	if (lastPage)
		lastPage->next = page;
	else
		firstPage = page;
	lastPage = page;
	numElementsInPage = 1;
	return page->elements;
}
}   // namespace ns_Scaleform_ListAllocBase_allocate_GFx

// @f4 0x142b24530  Scaleform/kernel/sf_hash.h:518
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Scaleform_Render_Matrix3x4_float_Identity;

// Sets the global matrix to identity.
void init_Scaleform_Render_Matrix3x4_float_Identity_GFx_SpriteDef()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.entry[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[2][2] = 1.0f;
}
