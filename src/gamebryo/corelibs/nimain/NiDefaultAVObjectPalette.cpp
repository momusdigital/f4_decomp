// Functions of gamebryo/corelibs/nimain/NiDefaultAVObjectPalette in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiObject.h"
#include "NiRefObject.h"
#include <stdint.h>
#include <string.h>
#include <new>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <stddef.h>
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include "shared/ChainTarget.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTable.h"
#include "shared/TableEntry.h"
#include "NiAVObject.h"
#include "shared/ScatterTableEntry.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "shared/NameString.h"
#include "MemoryManager.h"
#include "types/NiDefaultAVObjectPalette.h"
#include "types/NiAVObjectPalette.h"

// @f4 0x141bbf9d0  gamebryo/corelibs/nimain/NiDefaultAVObjectPalette.cpp:259
namespace ns_RecurseAndAddObjectsToPalette {
class NiAVObject;

class NiObjectNET
{
public:
    uint8_t pad00[0x10];
    uint8_t m_kName[0x10];
};

class NiAVObject : public NiObjectNET
{
public:
    uint8_t pad20[0x108];
    NiAVObject** m_ppkChildren;
    uint16_t pad130;
    uint16_t m_usNumChildren;
    uint8_t pad134[0x154];
};


extern "C" const char* BSFixedString_QString(void* name);
void RecurseAndAddObjectsToPalette_NiAVObject_NiDefaultAVObjectPalette(NiAVObject* apObj3D, NiDefaultAVObjectPalette* apPalette);

// src: PC_PDB_2019 0x141bbf9d0
void RecurseAndAddObjectsToPalette(NiAVObject* apObj3D, NiDefaultAVObjectPalette* apPalette)
{
    if (!apObj3D)
        return;
    if (!apPalette)
        return;

    if (BSFixedString_QString((uint8_t*)apObj3D + 0x10))
    {
        void** vtable = *(void***)apPalette;
        ((void (__fastcall *)(NiDefaultAVObjectPalette*, const char*, NiAVObject*))vtable[0x148 / 8])(
            apPalette, (const char*)((uint8_t*)apObj3D + 0x10), apObj3D);
    }

    void** objVtable = *(void***)apObj3D;
    NiAVObject* parent = ((NiAVObject* (__fastcall *)(NiAVObject*))objVtable[0x20 / 8])(apObj3D);
    if (parent)
    {
        uint32_t index = 0;
        uint32_t count = parent->m_usNumChildren;
        if (index < count)
        {
            do
            {
                RecurseAndAddObjectsToPalette_NiAVObject_NiDefaultAVObjectPalette(parent->m_ppkChildren[index], apPalette);
                ++index;
                count = parent->m_usNumChildren;
            } while (index < count);
        }
    }
}
}   // namespace ns_RecurseAndAddObjectsToPalette

// @f4 0x141bbfa70  gamebryo/corelibs/nimain/NiDefaultAVObjectPalette.cpp:275
namespace ns_RecurseAndRemoveObjectsFromPalette {
const char* BSFixedString_QString(NameString* name);

class NiNode;

class NiDefaultAVObjectPalette {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual void Unk04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void GetAVObject();
    virtual void VisitName(NameString* name, uint32_t flags);
};

class NiAVObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual NiNode* GetAsNiNode();

    uint64_t unk08;
    NameString* name;
};

class NiNode : public NiAVObject {
public:
    struct ChildArray {
        NiAVObject* GetAt(uint32_t index) const { return data[index]; }
        uint16_t GetSize() const { return size; }

        void* vtable;
        NiAVObject** data;
        uint16_t capacity;
        uint16_t size;
    };

    uint8_t unk018[0x108];
    ChildArray children;
};

// Visits the names of the object and its whole subtree.
void RecurseAndRemoveObjectsFromPalette(NiAVObject* apObj3D, NiDefaultAVObjectPalette* apPalette) {
    if (apObj3D && apPalette) {
        if (BSFixedString_QString(reinterpret_cast<NameString*>(&apObj3D->name))) {
            apPalette->VisitName(reinterpret_cast<NameString*>(&apObj3D->name), 0);
        }
        NiNode* node = apObj3D->GetAsNiNode();
        if (node) {
            for (uint32_t i = 0; i < node->children.GetSize(); ++i) {
                RecurseAndRemoveObjectsFromPalette(node->children.GetAt(i), apPalette);
            }
        }
    }
}
}   // namespace ns_RecurseAndRemoveObjectsFromPalette

// @f4 0x141bc02c0  gamebryo/corelibs/nimain/NiDefaultAVObjectPalette.cpp:152
namespace ns_NiDefaultAVObjectPalette_RegisterStreamables {
void NiAVObjectPalette_RegisterStreamables();

void NiDefaultAVObjectPalette_RegisterStreamables(void)
{
    NiAVObjectPalette_RegisterStreamables();
    return;
}
}   // namespace ns_NiDefaultAVObjectPalette_RegisterStreamables

// @f4 0x141bc0520  gamebryo/corelibs/nimain/NiDefaultAVObjectPalette.cpp:81
namespace ns_NiDefaultAVObjectPalette_CreateObject {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern char BSTScatterTableKernel_deadbeef_BSFixedString_NiAVObject[];

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    __declspec(nothrow) void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int
{
    kDefaultAVObjectPalette = 0x3b
};

extern __declspec(thread) char DAT_tls_pad_0[0x400];
extern __declspec(thread) char DAT_tls_pad_1[0x400];
extern __declspec(thread) char DAT_tls_pad_2[0x1c0];
extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext
{
public:
    __forceinline explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    __forceinline ~AutoMemContext()
    {
        etMemContextS = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }

protected:
    NiObject();
};

class NiDefaultAVObjectPalette;

extern "C" void NiDefaultAVObjectPalette_ResetAndFillFromScenegraph(NiDefaultAVObjectPalette* self);

struct ScatterEntry
{
    void* m_next;
    unsigned char m_pad[0x10];
};

struct ScatterKernel
{
    unsigned char m_traits;
    unsigned char m_hashPolicy;
    unsigned char m_pad02[2];
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    void* pTerminator;
};

struct ScatterBase
{
    ScatterKernel m_kernel;
    unsigned char m_heap[7];
    unsigned char m_pad1f;
    void* pTable;
};

class NiDefaultAVObjectPalette : public NiObject
{
public:
    static NiObject* CreateObject();
    virtual ~NiDefaultAVObjectPalette();

private:
    __declspec(nothrow) __forceinline NiDefaultAVObjectPalette()
    {
        void* table;
        unsigned int size = 1;
        int countdown = 0x1f;
        do
        {
            if (countdown-- == 0)
                break;
            size += size;
        } while (size < 0x25);

        m_table.m_kernel.uiSize = size;
        m_table.m_kernel.uiFree = size;
        m_table.m_kernel.pTerminator = BSTScatterTableKernel_deadbeef_BSFixedString_NiAVObject;
        m_table.m_kernel.uiLastFree = size;

        table = MemoryManager::Instance().Allocate((size_t)size * 24, 0, false);
        m_table.pTable = table;
        if (table != nullptr && m_table.m_kernel.uiSize != 0)
        {
            ScatterEntry* entry = reinterpret_cast<ScatterEntry*>(
                reinterpret_cast<char*>(table) + 0x10);
            unsigned int i = m_table.m_kernel.uiSize;
            while (i-- != 0)
            {
                entry->m_next = nullptr;
                ++entry;
            }
        }

        m_pkScene = nullptr;
        NiDefaultAVObjectPalette_ResetAndFillFromScenegraph(this);
    }

    unsigned char m_hashTraits[8];
    ScatterBase m_table;
    NiAVObject* m_pkScene;
};

// src: PC_PDB_2019 0x141bc0520
NiObject* NiDefaultAVObjectPalette::CreateObject()
{
    AutoMemContext context(kDefaultAVObjectPalette);
    return new NiDefaultAVObjectPalette;
}
}   // namespace ns_NiDefaultAVObjectPalette_CreateObject

// @f4 0x141bc08a0  gamebryo/corelibs/nimain/NiDefaultAVObjectPalette.cpp:291
namespace ns_NiDefaultAVObjectPalette_ResetAndFillFromScenegraph {
struct Entry
{
    void* key;
    void* value;
    Entry* next;
};

struct EntryPool;
struct NiDefaultAVObjectPalette
{
    void* owner;
    void* allocator;
    Entry* chainEnd;
    uint32_t allocationPolicy;
    uint32_t m_kHash_uiSize;
    uint32_t m_kHash_uiFree;
    uint32_t m_kHash_uiLastFree;
    void* m_kHash_pTerminator;
    void* valuePolicy;
    Entry* m_kHash_pTable;
    EntryPool* m_pkScene;
};

void BSTScatterTableKernel_NoOpFunctor_BSFixedString_NiAVObject(Entry* entry, void** value);
void BSFixedString_dtor(Entry* entry);
void RecurseAndAddObjectsToPalette_NiAVObject_NiDefaultAVObjectPalette(EntryPool* pool, NiDefaultAVObjectPalette* table);

void NiDefaultAVObjectPalette_ResetAndFillFromScenegraph(NiDefaultAVObjectPalette* table)
{
    if (table->m_pkScene)
    {
        Entry* entry = table->m_kHash_pTable;
        if (entry)
        {
            uint32_t remaining = table->m_kHash_uiSize;
            while (remaining)
            {
                --remaining;
                if (entry->next)
                {
                    BSTScatterTableKernel_NoOpFunctor_BSFixedString_NiAVObject(entry, &entry->value);
                    entry->next = 0;
                    BSFixedString_dtor(entry);
                }
                ++entry;
            }
        }
        else
        {
            table->m_kHash_uiSize = 0;
        }
        const uint32_t capacity = table->m_kHash_uiSize;
        uint32_t& freeCount = table->m_kHash_uiFree;
        uint32_t& freeHint = table->m_kHash_uiLastFree;
        freeCount = capacity;
        freeHint = capacity;
        RecurseAndAddObjectsToPalette_NiAVObject_NiDefaultAVObjectPalette(table->m_pkScene, table);
    }
}
}   // namespace ns_NiDefaultAVObjectPalette_ResetAndFillFromScenegraph

// @f4 0x141bc0930  gamebryo/corelibs/nimain/NiDefaultAVObjectPalette.cpp:305
namespace ns_NiDefaultAVObjectPalette_GetObjectCount {
struct NiDefaultAVObjectPalette {
    char m_pad_0x0[0x1c];
    int m_kHash_uiSize;
    int m_kHash_uiFree;
    int GetObjectCount();
};
int NiDefaultAVObjectPalette::GetObjectCount() { return m_kHash_uiSize - m_kHash_uiFree; }
}   // namespace ns_NiDefaultAVObjectPalette_GetObjectCount

// @f4 0x141bc0940  gamebryo/corelibs/nimain/NiDefaultAVObjectPalette.cpp:81
namespace ns_CreateNS_NiDefaultAVObjectPalette_Create {
void NiDefaultAVObjectPalette_CreateObject();

void CreateNS_NiDefaultAVObjectPalette_Create(void)
{
    NiDefaultAVObjectPalette_CreateObject();
    return;
}
}   // namespace ns_CreateNS_NiDefaultAVObjectPalette_Create

// @f4 0x141bc0950  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_NiAVObject_AlwaysMatchExtractValueFunctor {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (dtor name)
class BSFixedString {
public:
    BSFixedString(const char* string);
    ~BSFixedString();
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

struct ScatterTableEntry
{
    BSFixedString key;
    uint64_t value;
    ScatterTableEntry* next;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks and destroys the entry)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* apTable, uint32_t auiHashValue, const BSFixedString* arKey, uint64_t** arFunctor)
{
    bool removed = false;
    if (apTable) {
        ScatterTableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *arKey) {
                    removed = true;
                    **arFunctor = entry->value;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                        entry->key.~BSFixedString();
                    } else {
                        entry->next = 0;
                        entry->key.~BSFixedString();
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_NiAVObject_AlwaysMatchExtractValueFunctor

// @f4 0x141bc0a60  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_NiAVObject_NiDefaultAVObjectPalette {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_NiAVObject_NiDefaultAVObjectPalette(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_NiAVObject_NiDefaultAVObjectPalette(Node* apTable, uint32_t auiHashValue, const uint64_t* aKey, uint64_t* aValue) {
    Node* found = 0;
    if (apTable) {
        Node* nd = &apTable[(capacity - 1) & auiHashValue];
        if (nd && nd->next) {
            do {
                if (nd->key == *aKey) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *aValue = found->val;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_NiAVObject_NiDefaultAVObjectPalette

// @f4 0x141bc0ad0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSFixedString_NiAVObject {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct ScatterTable
{
    uint32_t allocatorState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    TableEntry* chainEnd;
    void* allocator;
    TableEntry* entries;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSFixedString_dtor(TableEntry* entry);

inline void FreeEntries(TableEntry* entries)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, entries, false);
}

void BSTScatterTableBase_KillTable_BSFixedString_NiAVObject(ScatterTable* table, void (*aFunctor)(void** key, void** value), bool abFreeMemory)
{
    TableEntry* entry = table->entries;
    if (entry)
    {
        uint32_t remaining = table->capacity;
        if (remaining)
        {
            do
            {
                --remaining;
                if (entry->next)
                {
                    aFunctor(&entry->key, &entry->value);
                    entry->next = 0;
                    BSFixedString_dtor(entry);
                }
                ++entry;
            } while (remaining);
        }
        if (abFreeMemory)
        {
            FreeEntries(table->entries);
            table->capacity = 0;
            table->entries = 0;
        }
    }
    else
    {
        table->capacity = 0;
    }

    table->freeCount = table->capacity;
    table->freeHint = table->capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSFixedString_NiAVObject

// @f4 0x141bc0b90  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSFixedString_char {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void BSFixedString_dtor(Slot* slot);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void BSTScatterTableBase_KillTable_BSFixedString_char(Container* container, void (*aFunctor)(Slot*, void**), bool abFreeMemory)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    aFunctor(slot, &slot->field_08);
                    slot->field_10 = 0;
                    BSFixedString_dtor(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            void* memory = container->data;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSFixedString_char

// @f4 0x141bc0c50  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_NiAVObject_NoOpPreviousValueFunctor {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry* m_next;     // 10

	ScatterEntry(const BSFixedString& a_key, void* const& a_value, ScatterEntry* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC_uint64(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry_BSFixedString_NiAVObject(ScatterEntry* a_entry, ScatterEntry* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry* m_eolPtr;   // 10

	ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSFixedString_NiAVObject(ScatterEntry* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry* Find(ScatterEntry* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt_BSFixedString_NiAVObject_NoOpPreviousValueFunctor(ScatterEntry* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable::BSTScatterTableKernel_SetAt_BSFixedString_NiAVObject_NoOpPreviousValueFunctor(ScatterEntry* a_entries, unsigned int auiHashValue, const BSFixedString& aKey, void* const& aValue)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry* entry = &a_entries[auiHashValue & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry(aKey, aValue, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry* found = Find(entry, aKey);
			if (found) {
				found->m_value = aValue;
				inserted = true;
			} else {
				ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSFixedString_NiAVObject(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC_uint64(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry_BSFixedString_NiAVObject(freeEntry, entry->m_next, aKey, aValue);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry_BSFixedString_NiAVObject(entry, m_eolPtr, aKey, aValue);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_NiAVObject_NoOpPreviousValueFunctor

// @f4 0x141bc0dc0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_char_NoOpPreviousValueFunctor {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry* m_next;     // 10

	ScatterEntry(const BSFixedString& a_key, void* const& a_value, ScatterEntry* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC_uint64(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry_BSFixedString_char(ScatterEntry* a_entry, ScatterEntry* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry* m_eolPtr;   // 10

	ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSFixedString_char(ScatterEntry* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry* Find(ScatterEntry* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt_BSFixedString_char_NoOpPreviousValueFunctor(ScatterEntry* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable::BSTScatterTableKernel_SetAt_BSFixedString_char_NoOpPreviousValueFunctor(ScatterEntry* a_entries, unsigned int auiHashValue, const BSFixedString& aKey, void* const& aValue)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry* entry = &a_entries[auiHashValue & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry(aKey, aValue, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry* found = Find(entry, aKey);
			if (found) {
				found->m_value = aValue;
				inserted = true;
			} else {
				ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSFixedString_char(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC_uint64(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry_BSFixedString_char(freeEntry, entry->m_next, aKey, aValue);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry_BSFixedString_char(entry, m_eolPtr, aKey, aValue);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_char_NoOpPreviousValueFunctor

// @f4 0x141bc0f30  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_NiAVObject_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_BSFixedString_NiAVObject(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSFixedString_NiAVObject_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSFixedString_NiAVObject_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSFixedString_NiAVObject_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BSFixedString_NiAVObject(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_NiAVObject_BSTScatterTableKernel

// @f4 0x141bc0fc0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_char_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_BSFixedString_char(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSFixedString_char_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSFixedString_char_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSFixedString_char_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BSFixedString_char(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_char_BSTScatterTableKernel

// @f4 0x141bc1050  bscore/BSTScatterTable.h:1679
namespace ns_BSTDefaultScatterTable_BSFixedString_NiAVObject_ctor {
void BSTScatterTableBase_ctor_NiAVObject_BSTScatterTableHeapAllocator(void* apThis);

void* BSTDefaultScatterTable_BSFixedString_NiAVObject_ctor(void* apThis)
{
	BSTScatterTableBase_ctor_NiAVObject_BSTScatterTableHeapAllocator(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScatterTable_BSFixedString_NiAVObject_ctor

// @f4 0x141bc1090  bscore/bsthashmap.h:455
namespace ns_BSTHashMap_BSFixedString_NiAVObject_BSTDefaultScatterTable_ctor {
void BSTScatterTableBase_ctor_NiAVObject_BSTScatterTableHeapAllocator(void*);

void* BSTHashMap_BSFixedString_NiAVObject_BSTDefaultScatterTable_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_NiAVObject_BSTScatterTableHeapAllocator(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMap_BSFixedString_NiAVObject_BSTDefaultScatterTable_ctor

// @f4 0x141bc10d0  bscore/bsthashmap.h:153
namespace ns_BSTHashMapBase_ctor_NiAVObject_BSTDefaultScatterTable {
void BSTScatterTableBase_ctor_NiAVObject_BSTScatterTableHeapAllocator(void*);

void* BSTHashMapBase_ctor_NiAVObject_BSTDefaultScatterTable(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_NiAVObject_BSTScatterTableHeapAllocator(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMapBase_ctor_NiAVObject_BSTDefaultScatterTable

// @f4 0x141bc1110  bscore/BSTScatterTable.h:1593
namespace ns_BSTScatterTable_ctor_BSFixedString_NiAVObject {
void BSTScatterTableBase_ctor_NiAVObject_BSTScatterTableHeapAllocator(void* apThis);

void* BSTScatterTable_ctor_BSFixedString_NiAVObject(void* apThis)
{
	BSTScatterTableBase_ctor_NiAVObject_BSTScatterTableHeapAllocator(apThis);
	return apThis;
}
}   // namespace ns_BSTScatterTable_ctor_BSFixedString_NiAVObject

// @f4 0x141bc1150  bscore/BSTScatterTable.h:1012
namespace ns_BSTScatterTableBase_ctor_NiAVObject_BSTScatterTableHeapAllocator {
extern char BSTScatterTableKernel_deadbeef_BSFixedString_NiAVObject;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* manager, void* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t capacity;
    uint32_t mask;
    void* field_10;
    uint64_t field_18;
    Entry* entries;
};

// Constructs a table with a power-of-two capacity and an entry array.
Table* BSTScatterTableBase_ctor_NiAVObject_BSTScatterTableHeapAllocator(Table* table, uint32_t auiSize)
{
    uint32_t capacity;
    if (auiSize != 0) {
        capacity = 1;
        uint32_t steps = 31;
        while (capacity < auiSize) {
            if (steps-- == 0)
                break;
            capacity += capacity;
        }
    } else {
        capacity = 0;
    }
    table->count = capacity;
    table->capacity = capacity;
    table->mask = capacity;
    table->field_10 = &BSTScatterTableKernel_deadbeef_BSFixedString_NiAVObject;
    Entry* entries;
    if (auiSize != 0) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        entries = static_cast<Entry*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, capacity * sizeof(Entry), 0, false));
    } else {
        entries = 0;
    }
    table->entries = entries;
    if (auiSize != 0 && entries != 0) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            Entry* entry = entries;
            do {
                entry->field_10 = 0;
                --remaining;
                ++entry;
            } while (remaining != 0);
        }
    }
    return table;
}
}   // namespace ns_BSTScatterTableBase_ctor_NiAVObject_BSTScatterTableHeapAllocator

// @f4 0x141bc1250  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_char_ctor {
void BSFixedString_ctor_2(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_BSFixedString_char_ctor(void* apArg1, void* aKey, void* aValue)
{
    BSFixedString_ctor_2(apArg1, aKey, aValue);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(aValue);
    return apArg1;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_char_ctor

// @f4 0x141bc1280  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_BSFixedString_char {
extern "C" {
void BSFixedString_ctor_2(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor_BSFixedString_char(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor_BSFixedString_char(uint64_t apNext, const void* aKey, const uint64_t& aValue) {
    BSFixedString_ctor_2(&name, aKey);
    val = aValue;
    unk10 = apNext;
    return this;
}
}   // namespace ns_BSTScatterTableEntry_ctor_BSFixedString_char

// @f4 0x141bc13e0  gamebryo/corelibs/nimain/NiAVObjectPalette.h:31
namespace ns_NiAVObjectPalette_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const NiAVObjectPalette_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* NiAVObjectPalette_ctor();
};
// Base class constructor.
void NiObject_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::NiAVObjectPalette_ctor()
{
    NiObject_ctor(this);
    vftable = NiAVObjectPalette_vftable;
    return this;
}
}   // namespace ns_NiAVObjectPalette_ctor

// @f4 0x141bc1410  gamebryo/corelibs/nimain/NiDefaultAVObjectPalette.inl:18
namespace ns_NiDefaultAVObjectPalette_ctor {
struct NiDefaultAVObjectPalette;

struct Member18_Object
{
	char data[0x28];
};

struct NiDefaultAVObjectPalette
{
	void** pVtable;
	char pad08[0x10];
	Member18_Object k18;
	unsigned __int64 m_pkScene;
};

extern void* NiDefaultAVObjectPalette_vftable[];
void NiObject_ctor();
void BSTScatterTableBase_ctor_NiAVObject_BSTScatterTableHeapAllocator(void*, unsigned int);
void NiDefaultAVObjectPalette_ResetAndFillFromScenegraph(NiDefaultAVObjectPalette*);

NiDefaultAVObjectPalette* NiDefaultAVObjectPalette_ctor(NiDefaultAVObjectPalette* apThis, unsigned __int64 pkScene, unsigned int uiHashSize)
{
	NiObject_ctor();
	apThis->pVtable = NiDefaultAVObjectPalette_vftable;
	BSTScatterTableBase_ctor_NiAVObject_BSTScatterTableHeapAllocator(&apThis->k18, (unsigned int)uiHashSize);
	apThis->m_pkScene = pkScene;
	NiDefaultAVObjectPalette_ResetAndFillFromScenegraph(apThis);
	return apThis;
}
}   // namespace ns_NiDefaultAVObjectPalette_ctor

// @f4 0x141bc14f0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSFixedString_NiAVObject {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void BSTScatterTableKernel_NoOpFunctor_BSFixedString_NiAVObject(TableEntry* entry, void** value);
void BSFixedString_dtor(TableEntry* entry);
void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool MemoryManager_Instance_cbuffer;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int MemoryManager_Instance_uiinitFence;

inline void FreeMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void BSTScatterTableBase_dtor_BSFixedString_NiAVObject(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                BSTScatterTableKernel_NoOpFunctor_BSFixedString_NiAVObject(entry, &entry->value);
                entry->next = NULL;
                BSFixedString_dtor(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BSFixedString_NiAVObject

// @f4 0x141bc15c0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSFixedString_char {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void BSTScatterTableKernel_NoOpFunctor_BSFixedString_char(TableEntry* entry, void** value);
void BSFixedString_dtor(TableEntry* entry);
void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool MemoryManager_Instance_cbuffer;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int MemoryManager_Instance_uiinitFence;

inline void FreeMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void BSTScatterTableBase_dtor_BSFixedString_char(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                BSTScatterTableKernel_NoOpFunctor_BSFixedString_char(entry, &entry->value);
                entry->next = NULL;
                BSFixedString_dtor(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BSFixedString_char

// @f4 0x141bc1820
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSFixedString_char {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_BSFixedString_char(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSFixedString_char

// @f4 0x141bc1880
namespace ns_NiAVObjectPalette_scalar_deleting_dtor {
extern volatile long NiRefObject_ms_uiObjects;
extern const void* const NiRefObject_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI NiAVObjectPalette; REASONED destroys the object and conditionally releases its storage.
void* DeleteNiAVObjectPalette(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = NiRefObject_vftable;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_NiAVObjectPalette_scalar_deleting_dtor

// @f4 0x141bc18e0
namespace ns_NiDefaultAVObjectPalette_scalar_deleting_dtor {
struct NiDefaultAVObjectPalette;

struct NiDefaultAVObjectPalette
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
};


extern int MemoryManager_Instance_uiinitFence;
extern int NiRefObject_ms_uiObjects;
extern unsigned char NiRefObject_vftable[];
extern unsigned char NiDefaultAVObjectPalette_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTScatterTableBase_dtor_BSFixedString_NiAVObject(void*, int);

void* NiDefaultAVObjectPalette_scalar_deleting_dtor(NiDefaultAVObjectPalette* apArg1, int apArg2)
{
    apArg1->m0 = NiDefaultAVObjectPalette_vftable;
    BSTScatterTableBase_dtor_BSFixedString_NiAVObject(&apArg1->m18, apArg2);
    apArg1->m0 = NiRefObject_vftable;
    _InterlockedDecrement((long*)&NiRefObject_ms_uiObjects);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_NiDefaultAVObjectPalette_scalar_deleting_dtor

// @f4 0x141bc1960  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSFixedString_NiAVObject {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSFixedString_NiAVObject(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSFixedString_NiAVObject

// @f4 0x141bc19b0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSFixedString_char {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSFixedString_char(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSFixedString_char

// @f4 0x141bc1b30  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_BSFixedString_NiAVObject {
void BSFixedString_ctor_2(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void BSTScatterTableKernel_ConstructEntry_BSFixedString_NiAVObject(ChainTarget* apEntry, void* apNext, void* aKey, void** aValue)
{
    if (apEntry == 0)
        return;
    BSFixedString_ctor_2(apEntry, aKey);
    apEntry->unk08 = *aValue;
    apEntry->unk10 = apNext;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BSFixedString_NiAVObject

// @f4 0x141bc1b80  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_BSFixedString_char {
extern "C" void BSFixedString_ctor_2(void* self, const void* other);


struct Target {
    BSFixedString str;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void BSTScatterTableKernel_ConstructEntry_BSFixedString_char(Target* apEntry, uint64_t apNext, const void* aKey, const uint64_t* aValue)
{
    if (apEntry == nullptr) {
        return;
    }
    BSFixedString_ctor_2(&apEntry->str, aKey);
    uint64_t v = *aValue;
    apEntry->unk10 = apNext;
    apEntry->unk08 = v;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BSFixedString_char

// @f4 0x141bc1bd0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSFixedString_NiAVObject {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSFixedString_NiAVObject(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSFixedString_NiAVObject

// @f4 0x141bc1c10  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSFixedString_char {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSFixedString_char(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSFixedString_char

// @f4 0x141bc1d30  gamebryo/corelibs/nimain/NiDefaultAVObjectPalette.inl:28
namespace ns_NiDefaultAVObjectPalette_GetAVObject {
namespace BSStringPool { struct Entry; }
namespace BSCRC32 { void GenerateCRC(uint32_t&, uint64_t, uint32_t); }

struct PaletteEntry
{
    BSFixedString key;
    NiAVObject* value;
    PaletteEntry* next;
};

struct PaletteMap
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    PaletteEntry* sentinel;
    uint64_t unk20;
    PaletteEntry* entries;

    const PaletteEntry* GetAt(const PaletteEntry* table, uint32_t hash, const BSFixedString& key) const
    {
        const PaletteEntry* result = 0;
        if (table) {
            const PaletteEntry* entry = &table[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key.pData == key.pData) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return result;
    }
};

class NiDefaultAVObjectPalette : public NiAVObjectPalette
{
public:
    virtual NiAVObject* GetAVObject(const BSFixedString& arName);
    PaletteMap m_kHash;
    NiAVObject* m_pkScene;
};

// src: PC_PDB_2019 0x141bc1d30
NiAVObject* NiDefaultAVObjectPalette::GetAVObject(const BSFixedString& arName)
{
    NiAVObject* result = 0;
    if (arName.QString()) {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(arName.pData), 0);
        const PaletteEntry* entry = m_kHash.GetAt(m_kHash.entries, hash, arName);
        if (entry)
            result = entry->value;
    }
    return result;
}
}   // namespace ns_NiDefaultAVObjectPalette_GetAVObject

// @f4 0x141bc1dd0  bscore/bsthashmap.h:388
namespace ns_BSTHashMapBase_GetAt_NiAVObject_BSTScatterTableHeapAllocator {
void BSFixedString_operator_assign(void* source, void* target);

struct TargetData
{
    uint8_t unknown000[8];
    void* unknown008;
};

struct HandleData
{
    TargetData* target;
};

void BSTHashMapBase_GetAt_NiAVObject_BSTScatterTableHeapAllocator(void* object, HandleData* aWhere, void* aKey, void** aValue)
{
    if (aWhere->target != NULL)
    {
        BSFixedString_operator_assign(aKey, aWhere->target);
        *aValue = aWhere->target->unknown008;
    }
}
}   // namespace ns_BSTHashMapBase_GetAt_NiAVObject_BSTScatterTableHeapAllocator

// @f4 0x141bc1e20  bscore/bsthashmap.h:388
namespace ns_BSTHashMapBase_GetAt_char_BSTScatterTableHeapAllocator {
void BSFixedString_operator_assign(void* source, void* target);

struct TargetData
{
    uint8_t unknown000[8];
    void* unknown008;
};

struct HandleData
{
    TargetData* target;
};

void BSTHashMapBase_GetAt_char_BSTScatterTableHeapAllocator(void* object, HandleData* aWhere, void* aKey, void** aValue)
{
    if (aWhere->target != NULL)
    {
        BSFixedString_operator_assign(aKey, aWhere->target);
        *aValue = aWhere->target->unknown008;
    }
}
}   // namespace ns_BSTHashMapBase_GetAt_char_BSTScatterTableHeapAllocator

// @f4 0x141bc1e60  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_NiAVObject_NiDefaultAVObjectPalette_2 {
struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_NiAVObject_NiDefaultAVObjectPalette_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_NiAVObject_NiDefaultAVObjectPalette_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = aKey;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_NiAVObject_NiDefaultAVObjectPalette_2

// @f4 0x141bc1ec0  bscore/BSTScatterTable.h:1406
namespace ns_BSTScatterTableBase_GetAtImpl_NiAVObject_ConstIterator {
void BSFixedString_operator_assign(void* source, void* target);

struct TargetData
{
    uint8_t unknown000[8];
    void* unknown008;
};

struct HandleData
{
    TargetData* target;
};

void BSTScatterTableBase_GetAtImpl_NiAVObject_ConstIterator(void* object, HandleData* aWhere, void* aKey, void** aValue)
{
    if (aWhere->target != NULL)
    {
        BSFixedString_operator_assign(aKey, aWhere->target);
        *aValue = aWhere->target->unknown008;
    }
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_NiAVObject_ConstIterator

// @f4 0x141bc1f00  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_NiAVObject {
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry* sentinel;
    uint64_t unk18;
    HashEntry* entries;
};

bool BSTScatterTableBase_GetAtImpl_BSFixedString_NiAVObject(HashMap* map, const uint64_t* aKey, uint64_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    HashEntry* found = nullptr;
    if (map->entries) {
        HashEntry* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *aValue = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_NiAVObject

// @f4 0x141bc1fa0  bscore/BSTScatterTable.h:1406
namespace ns_BSTScatterTableBase_GetAtImpl_char_ConstIterator {
void BSFixedString_operator_assign(void* source, void* target);

struct TargetData
{
    uint8_t unknown000[8];
    void* unknown008;
};

struct HandleData
{
    TargetData* target;
};

void BSTScatterTableBase_GetAtImpl_char_ConstIterator(void* object, HandleData* aWhere, void* aKey, void** aValue)
{
    if (aWhere->target != NULL)
    {
        BSFixedString_operator_assign(aKey, aWhere->target);
        *aValue = aWhere->target->unknown008;
    }
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_char_ConstIterator

// @f4 0x141bc1fe0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSFixedString_NiAVObject {
// BSTScatterTableEntry<BSFixedString, NiAVObject*>: one slot of the hash table.
struct BSFixedStringNiAVObjectEntry {
    void* key;
    void* value;
    BSFixedStringNiAVObjectEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values NiAVObject*: the counts of a hash table.
struct BSFixedStringNiAVObjectEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringNiAVObjectEntry* GetNewEntry(BSFixedStringNiAVObjectEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringNiAVObjectEntry* BSFixedStringNiAVObjectEntryKernel::GetNewEntry(BSFixedStringNiAVObjectEntry* apTable)
{
    BSFixedStringNiAVObjectEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSFixedString_NiAVObject

// @f4 0x141bc2040  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSFixedString_char {
// BSTScatterTableEntry<BSFixedString, char*>: one slot of the hash table.
struct BSFixedStringCharEntry {
    void* key;
    void* value;
    BSFixedStringCharEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values char*: the counts of a hash table.
struct BSFixedStringCharEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringCharEntry* GetNewEntry(BSFixedStringCharEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringCharEntry* BSFixedStringCharEntryKernel::GetNewEntry(BSFixedStringCharEntry* apTable)
{
    BSFixedStringCharEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSFixedString_char

// @f4 0x141bc20e0  gamebryo/corelibs/nimain/NiAVObjectPalette.h:25
namespace ns_NiAVObjectPalette_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiAVObjectPalette_ms_RTTI;

class NiAVObjectPalette {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiAVObjectPalette::GetRTTI() const
{
    return &NiAVObjectPalette_ms_RTTI;
}
}   // namespace ns_NiAVObjectPalette_GetRTTI

// @f4 0x141bc20f0  gamebryo/corelibs/nimain/NiDefaultAVObjectPalette.h:42
namespace ns_NiDefaultAVObjectPalette_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiDefaultAVObjectPalette_ms_RTTI;

class NiDefaultAVObjectPalette {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiDefaultAVObjectPalette::GetRTTI() const
{
    return &NiDefaultAVObjectPalette_ms_RTTI;
}
}   // namespace ns_NiDefaultAVObjectPalette_GetRTTI

// @f4 0x141bc2100  gamebryo/corelibs/nimain/NiDefaultAVObjectPalette.inl:56
namespace ns_NiDefaultAVObjectPalette_GetScene {
struct NiDefaultAVObjectPalette {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t m_kHash_pTerminator;
    uint64_t unk30;
    uint64_t m_kHash_pTable;
    NiAVObject* m_pkScene;
};

NiAVObject* NiDefaultAVObjectPalette_GetScene(NiDefaultAVObjectPalette* self) {
    return self->m_pkScene;
}
}   // namespace ns_NiDefaultAVObjectPalette_GetScene

// @f4 0x141bc2110  bscore/BSTScatterTable.h:217
namespace ns_BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_BSFixedString_NiAVObject_NiDefaultAVObjectPalette {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_BSFixedString_NiAVObject_NiDefaultAVObjectPalette(void* rcx, uint64_t apTable, uint32_t auiHashValue) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(auiHashValue);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return apTable + (offset * 8);
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_BSFixedString_NiAVObject_NiDefaultAVObjectPalette

// @f4 0x141bc2130  bscore/BSTScatterTable.h:215
namespace ns_BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_BSFixedString_NiAVObject_NiDefaultAVObjectPalette_2 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_BSFixedString_NiAVObject_NiDefaultAVObjectPalette_2(void* rcx, uint64_t apTable, uint32_t auiHashValue) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(auiHashValue);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return apTable + (offset * 8);
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_BSFixedString_NiAVObject_NiDefaultAVObjectPalette_2

// @f4 0x141bc2150  bscore/BSTScatterTable.h:217
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSFixedString_char(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}

// @f4 0x141bc2170  bscore/BSTScatterTable.h:213
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_BSFixedString_NiAVObject(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}

// @f4 0x141bc2180  bscore/BSTScatterTable.h:213
namespace ns_BSTScatterTableKernel_HashToIndex_BSFixedString_char {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_BSFixedString_char(unsigned int* ring, unsigned int auiHashValue)
{
    return (ring[1] - 1) & auiHashValue;
}
}   // namespace ns_BSTScatterTableKernel_HashToIndex_BSFixedString_char

// @f4 0x141bc2190  bscore/BSTScatterTable.h:701
namespace ns_BSTScatterTableKernel_InitializeTable_BSFixedString_NiAVObject {
struct ArrayObject
{
    int32_t unk0;
    int32_t count;
};

void BSTScatterTableKernel_InitializeTable_BSFixedString_NiAVObject(ArrayObject* obj, void** apTable)
{
    if (!apTable)
        return;
    if (obj->count == 0)
        return;

    void** p = (void**)((uint8_t*)apTable + 0x10);
    int count = obj->count;
    while (count--)
    {
        *p = nullptr;
        p = (void**)((uint8_t*)p + 0x18);
    }
}
}   // namespace ns_BSTScatterTableKernel_InitializeTable_BSFixedString_NiAVObject

// @f4 0x141bc21b0  bscore/BSTScatterTable.h:701
namespace ns_BSTScatterTableKernel_InitializeTable_char {
// BSTScatterTableKernel_InitializeTable_char: clears the pointer at +0x10 of each of the table's entries in the given block.
// src: reasoned (name unknown)

struct Entry {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    void*    value;  // 10
};
struct Table {
    uint32_t unk00;  // 00
    uint32_t count;  // 04

    void BSTScatterTableKernel_InitializeTable_char(Entry* a_entries);
};

void Table::BSTScatterTableKernel_InitializeTable_char(Entry* apTable)
{
    if (apTable) {
        for (uint32_t n = count; n; --n, ++apTable) {
            apTable->value = 0;
        }
    }
}
}   // namespace ns_BSTScatterTableKernel_InitializeTable_char

// @f4 0x141bc21d0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_NiAVObject {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSFixedString_NiAVObject()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_NiAVObject

// @f4 0x141bc21e0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_char {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSFixedString_char()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_char

// @f4 0x141bc21f0  bscore/BSTScatterTable.h:1615
namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_char_QKey {
// Returns its argument unchanged.
void* BSTScatterTableDefaultKVStorage_BSFixedString_char_QKey(void* object)
{
    return object;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_char_QKey

// @f4 0x141bc2200  bscore/BSTScatterTable.h:77
namespace ns_BSTScatterTableEntry_QKey_BSFixedString_char {
// Returns its argument unchanged.
void* BSTScatterTableEntry_QKey_BSFixedString_char(void* object)
{
    return object;
}
}   // namespace ns_BSTScatterTableEntry_QKey_BSFixedString_char

// @f4 0x141bc2210  bscore/bsthashmap.h:309
namespace ns_BSTHashMapBase_QSize_BSFixedString_NiAVObject {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int BSTHashMapBase_QSize_BSFixedString_NiAVObject(Obj* self) { return self->m_a - self->m_b; }
}   // namespace ns_BSTHashMapBase_QSize_BSFixedString_NiAVObject

// @f4 0x141bc2220  bscore/BSTScatterTable.h:1243
namespace ns_BSTScatterTableBase_QSizeImpl_BSFixedString_NiAVObject {
// A container header: a count at 0x04 and a capacity at 0x08.
struct ContainerHeader
{
    int unk00;
    int count;
    int capacity;
};

// src: reasoned name (how many slots are still free).
int BSTScatterTableBase_QSizeImpl_BSFixedString_NiAVObject(ContainerHeader* self)
{
    return self->count - self->capacity;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_BSFixedString_NiAVObject

// @f4 0x141bc2230  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSFixedString_NiAVObject {
extern char BSTScatterTableKernel_deadbeef_BSFixedString_NiAVObject;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_BSFixedString_NiAVObject() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_BSFixedString_NiAVObject() const
{
    return &BSTScatterTableKernel_deadbeef_BSFixedString_NiAVObject;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSFixedString_NiAVObject

// @f4 0x141bc2240  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSFixedString_char {
extern char BSTScatterTableKernel_deadbeef_BSFixedString_char;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_BSFixedString_char() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_BSFixedString_char() const
{
    return &BSTScatterTableKernel_deadbeef_BSFixedString_char;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSFixedString_char

// @f4 0x141bc2250  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_char_QValue {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_BSFixedString_char_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_char_QValue

// @f4 0x141bc2260  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BSFixedString_char {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BSFixedString_char(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BSFixedString_char

// @f4 0x141bc2270  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSFixedString_NiAVObject {

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_BSFixedString_NiAVObject_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_BSFixedString_NiAVObject(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_BSFixedString_NiAVObject_BSTScatterTableHeapAllocator(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSFixedString_NiAVObject

// @f4 0x141bc2380  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSFixedString_char {

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_BSFixedString_char_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_BSFixedString_char(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_BSFixedString_char_BSTScatterTableHeapAllocator(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSFixedString_char

// @f4 0x141bc2490  bscore/bsthashmap.h:228
namespace ns_BSTHashMapBase_RemoveAt_BSFixedString_NiAVObject {
// BSTHashMapBase_RemoveAt_BSFixedString_NiAVObject: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_uint64(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_NiAVObject_AlwaysMatchExtractValueFunctor(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner
{
	void*           vtbl;   // 00
	Table table;  // 08

	void BSTHashMapBase_RemoveAt_BSFixedString_NiAVObject(void* const& a_key, void* a_value);
};
void Owner::BSTHashMapBase_RemoveAt_BSFixedString_NiAVObject(void* const& aKey, void* a_value)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_NiAVObject_AlwaysMatchExtractValueFunctor(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_BSFixedString_NiAVObject

// @f4 0x141bc24f0  bscore/BSTScatterTable.h:681
namespace ns_BSTScatterTableKernel_RemoveAt_BSFixedString_NiAVObject {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_NiAVObject_AlwaysMatchExtractValueFunctor(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_BSFixedString_NiAVObject(Arg* a, Arg* apTable, Arg* auiHashValue, Arg* aKey, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_NiAVObject_AlwaysMatchExtractValueFunctor(a, apTable, auiHashValue, aKey, &value);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_BSFixedString_NiAVObject

// @f4 0x141bc2520  bscore/BSTScatterTable.h:1150
namespace ns_BSTScatterTableBase_RemoveAtImpl_BSFixedString_NiAVObject {
// BSTScatterTableBase_RemoveAtImpl_BSFixedString_NiAVObject: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_uint64(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_NiAVObject_AlwaysMatchExtractValueFunctor(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl_BSFixedString_NiAVObject(void* const& a_key, void* a_value);
};

void Table::BSTScatterTableBase_RemoveAtImpl_BSFixedString_NiAVObject(void* const& aKey, void* a_value)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_NiAVObject_AlwaysMatchExtractValueFunctor(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_BSFixedString_NiAVObject

// @f4 0x141bc2580  gamebryo/corelibs/nimain/NiAVObjectPalette.h:39


void NiAVObjectPalette::ResetAndFillFromScenegraph()
{
}


// @f4 0x141bc2590  bscore/BSTScatterTable.h:151
namespace ns_BSTScatterTableKernel_RoundUp_NiAVObject {
uint32_t BSTScatterTableKernel_RoundUp_NiAVObject(uint32_t auiSize)
{
    uint32_t result = 1;
    uint32_t attempts = result + 30;
    if (auiSize > result)
    {
        while (attempts-- != 0 && (result += result) < auiSize)
        {
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_RoundUp_NiAVObject

// @f4 0x141bc25c0  gamebryo/corelibs/nimain/NiDefaultAVObjectPalette.inl:39
namespace ns_NiDefaultAVObjectPalette_SetAVObject {

void BSCRC32_GenerateCRC_uint64(uint32_t& ruiCRC, uint64_t auiValue, uint32_t auiSeed);


// Receives the value an erased entry held.
struct PreviousValueReceiver
{
    NiAVObject** ppPrevious;
};


class ScatterTableKernel;

bool BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_NiAVObject_AlwaysMatchExtractValueFunctor(ScatterTableKernel* apTable, ScatterTableEntry* apEntries, uint32_t auiHash, const BSFixedString& arKey,
                   PreviousValueReceiver& arPrevious);
bool BSTScatterTableKernel_SetAt_BSFixedString_NiAVObject_NoOpPreviousValueFunctor(ScatterTableKernel* apTable, ScatterTableEntry* apEntries, uint32_t auiHash, const BSFixedString& arKey,
                   NiAVObject* const& arValue, NoOpPreviousValueFunctor& arPrevious);
void BSTScatterTableBase_Rehash_BSFixedString_NiAVObject(ScatterTableKernel* apTable);

class ScatterTableKernel
{
public:
    uint32_t uiPad00;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterTableEntry* pSentinel;
    void* pAllocatorReserved;
    ScatterTableEntry* pEntries;

    static uint32_t CalculateHash(const BSFixedString& arKey)
    {
        uint32_t uiHash;
        BSCRC32_GenerateCRC_uint64(uiHash, reinterpret_cast<uint64_t>(arKey.pData), 0);
        return uiHash;
    }

    bool Remove(const BSFixedString& arKey, NiAVObject*& arPrevious)
    {
        uint32_t uiHash = CalculateHash(arKey);
        PreviousValueReceiver kReceiver = {&arPrevious};
        return BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_NiAVObject_AlwaysMatchExtractValueFunctor(this, pEntries, uiHash, arKey, kReceiver);
    }

    void SetAt(const BSFixedString& arKey, NiAVObject* const& arValue)
    {
        uint32_t uiHash = CalculateHash(arKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!BSTScatterTableKernel_SetAt_BSFixedString_NiAVObject_NoOpPreviousValueFunctor(this, pEntries, uiHash, arKey, arValue, kFunctor))
        {
            BSTScatterTableBase_Rehash_BSFixedString_NiAVObject(this);
        }
    }
};

class BSTHashMap
{
public:
    void* pVTable;
    ScatterTableKernel kTable;
};

class NiDefaultAVObjectPalette
{
public:
    virtual void SetAVObject(BSFixedString const& arName, NiAVObject* pkObj);

    void* pReserved08;
    BSTHashMap m_kHash;
    NiAVObject* m_pkScene;
};

// src: PC_PDB_2019 0x141bc25c0
void NiDefaultAVObjectPalette::SetAVObject(BSFixedString const& arName, NiAVObject* pkObj)
{
    if (!pkObj)
    {
        m_kHash.kTable.Remove(arName, pkObj);
    }
    else
    {
        ScatterTableKernel& rTable = m_kHash.kTable;
        uint32_t uiHash = ScatterTableKernel::CalculateHash(arName);
        NoOpPreviousValueFunctor kFunctor;
        while (!BSTScatterTableKernel_SetAt_BSFixedString_NiAVObject_NoOpPreviousValueFunctor(&rTable, rTable.pEntries, uiHash, arName, pkObj, kFunctor))
        {
            BSTScatterTableBase_Rehash_BSFixedString_NiAVObject(&rTable);
        }
    }
}
}   // namespace ns_NiDefaultAVObjectPalette_SetAVObject

// @f4 0x141bc26d0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_NiAVObject_BSTScatterTableHeapAllocator {
struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSFixedString_NiAVObject(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSFixedString_NiAVObject_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSFixedString_NiAVObject(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_NiAVObject_BSTScatterTableHeapAllocator

// @f4 0x141bc2820  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_char_BSTScatterTableHeapAllocator {
struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSFixedString_char(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSFixedString_char_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSFixedString_char(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_char_BSTScatterTableHeapAllocator

// @f4 0x141bc2970  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_NiAVObject_BSTScatterTableHeapAllocator {
struct Entry
{
    const void* key;
    void* value;
    Entry* next;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const void* key, uint32_t seed);

struct PointerTable
{
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;

    bool BSTScatterTableKernel_SetAt_BSFixedString_NiAVObject_NoOpPreviousValueFunctor(Entry* storage, uint32_t hash, const void* const& key,
                       void* const& value, bool* inserted);
    void BSTScatterTableBase_Rehash_BSFixedString_NiAVObject();
    void BSTScatterTableBase_SetAtImpl_BSFixedString_NiAVObject_BSTScatterTableHeapAllocator(const void* const& key, void* const& value);
};

void PointerTable::BSTScatterTableBase_SetAtImpl_BSFixedString_NiAVObject_BSTScatterTableHeapAllocator(const void* const& aKey, void* const& aValue)
{
    uint32_t hashValue;
    BSCRC32_GenerateCRC_uint64(&hashValue, aKey, 0);
    const uint32_t hash = hashValue;
    bool functor;
    while (!BSTScatterTableKernel_SetAt_BSFixedString_NiAVObject_NoOpPreviousValueFunctor(entries, hash, aKey, aValue, &functor))
        BSTScatterTableBase_Rehash_BSFixedString_NiAVObject();
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_NiAVObject_BSTScatterTableHeapAllocator

// @f4 0x141bc2a00  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_char_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSFixedString_char_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BSFixedString_char(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSFixedString_char_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSFixedString_char_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BSFixedString_char(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_char_BSTScatterTableHeapAllocator

// @f4 0x141bc2a90  gamebryo/corelibs/nimain/NiDefaultAVObjectPalette.inl:51

void NiDefaultAVObjectPalette_SetScene(NiDefaultAVObjectPalette* self, NiAVObject* value) {
    self->m_pkScene = value;
}

// @f4 0x141bc2aa0  bscore/BSTScatterTable.h:221
namespace ns_BSTScatterTableKernel_SetTableCounters_NiAVObject {
struct ThreeInts {
    int first;
    int second;
    int third;
    int fourth;
};

void BSTScatterTableKernel_SetTableCounters_NiAVObject(ThreeInts* ptr, int auiSize)
{
    ptr->second = auiSize;
    ptr->third = auiSize;
    ptr->fourth = auiSize;
}
}   // namespace ns_BSTScatterTableKernel_SetTableCounters_NiAVObject

// @f4 0x141bc2ab0  bscore/BSTScatterTable.h:221
namespace ns_BSTScatterTableKernel_SetTableCounters_char {
struct ThreeInts {
    int first;
    int second;
    int third;
    int fourth;
};

void BSTScatterTableKernel_SetTableCounters_char(ThreeInts* ptr, int auiSize)
{
    ptr->second = auiSize;
    ptr->third = auiSize;
    ptr->fourth = auiSize;
}
}   // namespace ns_BSTScatterTableKernel_SetTableCounters_char

// @f4 0x141bc2ac0  bscore/BSTScatterTable.h:1617
namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_char_SetValue {
struct Object {
    uint8_t pad0[0x8];
    void* ptr;
};

void BSTScatterTableDefaultKVStorage_BSFixedString_char_SetValue(Object* obj, void** aValue)
{
    obj->ptr = *aValue;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_char_SetValue

// @f4 0x141bc2ad0  bscore/BSTScatterTable.h:79
namespace ns_BSTScatterTableEntry_SetValue_char {
struct Object {
    uint8_t pad0[0x8];
    void* ptr;
};

void BSTScatterTableEntry_SetValue_char(Object* obj, void** aValue)
{
    obj->ptr = *aValue;
}
}   // namespace ns_BSTScatterTableEntry_SetValue_char

// @f4 0x142aef4a0  gamebryo/corelibs/nimain/NiDefaultAVObjectPalette.cpp:25
namespace ns_init_NiDefaultAVObjectPalette_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiDefaultAVObjectPalette_ms_RTTI;
extern TypeInfo NiAVObjectPalette_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiDefaultAVObjectPalette type by name.  src: STRING "NiDefaultAVObjectPalette"
void init_NiDefaultAVObjectPalette_ms_RTTI()
{
    NiRTTI_ctor(&NiDefaultAVObjectPalette_ms_RTTI, "NiDefaultAVObjectPalette", &NiAVObjectPalette_ms_RTTI);
}
}   // namespace ns_init_NiDefaultAVObjectPalette_ms_RTTI
