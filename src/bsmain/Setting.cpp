// Functions of bsmain/Setting in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "Setting.h"
#include <new>
#include <stdlib.h>
#include <string.h>
#include "MemoryManager.h"
#include <stddef.h>
#include <xmmintrin.h>
#include "NiExtraData.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "shared/HashMap.h"
#include "shared/MapEntry.h"
#include "shared/PoolEntry.h"
#include "shared/PoolOwner.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTable.h"
#include "shared/ScatterTableEntry.h"
#include "shared/TableEntry.h"

// @f4 0x141c91bd0  bsmain/Setting.cpp:61
namespace ns_SettingHandlerMap_InstallSettingHandler {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void*, size_t, const void*, size_t);

__declspec(noalias) void BSCRC32_GenerateCRC_uint64(uint32_t* __restrict, uint64_t, uint32_t);
__int64 SettingHandlerMap_QSettingEventHandlers();
__declspec(noalias) bool BSTScatterTableKernel_SetAt_Setting_NoOpPreviousValueFunctor(__int64, __int64, uint32_t, Setting* const* __restrict, void (* const* __restrict)(const Setting&), __int64);
void BSTScatterTableBase_Rehash_Setting_BSTScatterTableHeapAllocator(__int64);

void SettingHandlerMap_InstallSettingHandler(Setting* pSetting, void (*apFn)(const Setting&))
{
    Setting* v1006;
    void (*v1005)(const Setting&);
    __int64 settingEventHandlers;
    unsigned int v1037;
    __int64 v1038;
    __int64 v1043;
    __int64 noOpPreviousValueFunctor;
    __int64 v1057;
    __int64 v1071;
    unsigned char noOpPreviousValueFunctor2;
    __int64 settingEventHandlers2;
    __int64 v1112;
    __int64 v1126;
    unsigned int v1127;
    unsigned int v1128;
    unsigned int v1129;
    __int64 v1130;
    __int64 v1131;
    __int64 v1132;
    __int64 v1133;
    __int64 v1134;
    __int64 v1138;
    __int64 v1139;
    __int64 v1144;
    __int64 t26;
    __int64 t27;
    if (pSetting == 0) return;
    v1005 = apFn;
    v1006 = pSetting;
    if (apFn != 0) {
        {
            uint32_t v_lh3;
            char v_lh2;
            settingEventHandlers = (__int64)SettingHandlerMap_QSettingEventHandlers();
            v1043 = (__int64)(settingEventHandlers + (__int64)8);
            BSCRC32_GenerateCRC_uint64(&v_lh3, (uint64_t)v1006, 0);
            v1037 = v_lh3;
            v1038 = (__int64)(*(__int64*)((char*)(v1043) + 32));
            noOpPreviousValueFunctor = BSTScatterTableKernel_SetAt_Setting_NoOpPreviousValueFunctor(v1043, v1038, v1037, &pSetting, &apFn, (__int64)&v_lh2);
            if ((unsigned char)(noOpPreviousValueFunctor) == (unsigned char)0) {
                do {
                    v1057 = (__int64)(v1043);
                    BSTScatterTableBase_Rehash_Setting_BSTScatterTableHeapAllocator((__int64)(v1057));
                    v1071 = (__int64)(*(__int64*)((char*)(v1043) + 32));
                    noOpPreviousValueFunctor2 = BSTScatterTableKernel_SetAt_Setting_NoOpPreviousValueFunctor(v1043, v1071, v1037, &pSetting, &apFn, (__int64)&v_lh2);
                } while (noOpPreviousValueFunctor2 == (unsigned char)0);
            }
        }
        v1005(*v1006);
        return;
    }
    settingEventHandlers2 = (__int64)SettingHandlerMap_QSettingEventHandlers();
    v1112 = (__int64)(settingEventHandlers2);
    BSCRC32_GenerateCRC_uint64((uint32_t*)&pSetting, (uint64_t)v1006, 0);
    v1126 = (__int64)(*(__int64*)((char*)(v1112) + 40));
    if (v1126 != (__int64)0) {
        v1127 = (unsigned int)(*(unsigned int*)((char*)(v1112) + 12));
        v1128 = (unsigned int)(*(uint32_t*)&pSetting);
        v1129 = (unsigned int)(v1127 - (unsigned int)1);
        v1130 = (__int64)(v1129 & v1128);
        t26 = (__int64)(v1130 << (int)1);
        v1131 = (__int64)(v1130 + t26);
        t27 = (__int64)(v1131 << (int)3);
        v1132 = (__int64)(v1126 + t27);
        if ((__int64)*(__int64*)((char*)(v1126) + (v1131)*8 + 16) != (__int64)0) {
            v1133 = 0;
            v1134 = 0;
            LocalL:;
            if ((__int64)*(__int64*)((char*)(v1132)) != (__int64)v1006) {
                v1134 = (__int64)(v1132);
                v1132 = (__int64)(*(__int64*)((char*)(v1132) + 16));
                if (v1132 != (__int64)*(__int64*)((char*)(v1112) + 24)) goto LocalL;
                return;
            }
            v1138 = (__int64)(*(__int64*)((char*)(v1132) + 16));
            v1139 = (__int64)(*(__int64*)((char*)(v1112) + 24));
            if (v1138 == v1139) {
                if (v1134 != (__int64)0) {
                    *(__int64*)((char*)(v1134) + 16) = (__int64)(v1139);
                }
                *(__int64*)((char*)(v1132) + 16) = (__int64)(v1133);
                *(int*)((char*)(v1112) + 16) += (int)1;
                return;
            }
            v1144 = (__int64)(v1138);
            *(__int64*)((char*)(v1132) + 16) = (__int64)(v1133);
            memcpy_s((void*)v1132, 24, (const void*)v1144, 24);
            *(__int64*)((char*)(v1138) + 16) = (__int64)(v1133);
            *(int*)((char*)(v1112) + 16) += (int)1;
        }
    }
}
}   // namespace ns_SettingHandlerMap_InstallSettingHandler

// @f4 0x141c91d60  bsmain/Setting.cpp:71
namespace ns_SettingHandlerMap_UninstallSettingHandler {
extern "C" int __cdecl atexit(void (__cdecl*)(void));
extern "C" void __cdecl atexit_SettingHandlerMap_anonymous_namespace_QSettingEventHandlers_mHandlers_address(void);

extern unsigned int S4_Setting;
extern volatile uint64_t mHandlers_uiSize;
extern uint32_t mHandlers_uiLastFree;
extern void* mHandlers_pTerminator;
extern void* __restrict mHandlers_pTable;
extern uint8_t mHandlers_at_8;
extern uint8_t BSTScatterTableKernel_deadbeef_Setting;

struct Object3;

struct MatchFunctor
{
    void* fn;
    ~MatchFunctor() throw() {}
};

void BSCRC32_GenerateCRC_uint64(uint32_t*, uint64_t, uint32_t);
void BSTScatterTableKernel_ConditionalRemoveAt_SettingHandlerMap(Object3*, void*, uint32_t, void*, void*);

__forceinline void Help_1()
{
    atexit(&atexit_SettingHandlerMap_anonymous_namespace_QSettingEventHandlers_mHandlers_address);
}

__forceinline void Help_2()
{
    mHandlers_uiSize = 0;
}

void SettingHandlerMap_UninstallSettingHandler(Setting* __restrict pSetting, void (__cdecl* apFn)(const Setting&))
{
    int64_t key;
    MatchFunctor functor;

    key = (uint64_t)pSetting;

    if ((int32_t)((S4_Setting & 1)) == 0)
    {
        Help_2();
        S4_Setting |= 1;
        mHandlers_uiLastFree = 0;
        mHandlers_pTerminator = &BSTScatterTableKernel_deadbeef_Setting;
        mHandlers_pTable = 0;
        Help_1();
    }


    (&functor.fn)[0] = apFn;


    uint32_t crc;
    BSCRC32_GenerateCRC_uint64(&crc, key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_SettingHandlerMap((Object3*)&mHandlers_at_8, mHandlers_pTable, (int)crc, (void*)&pSetting, (void*)&functor);
}
}   // namespace ns_SettingHandlerMap_UninstallSettingHandler

// @f4 0x141c91e10  bsmain/Setting.cpp:78
namespace ns_SettingHandlerMap_SettingUpdated {
namespace BSCRC32 {
void GenerateCRC(unsigned int& arCRC, unsigned __int64 aValue, unsigned int aStart);
}

// Handler invoked when a setting changes.
typedef void (*SettingHandler)(const Setting&);

// Minimal private view of the engine's scatter-table hash map keyed by setting address.
struct SettingHandlerEntry {
    const Setting* pKey;
    SettingHandler pHandler;
    SettingHandlerEntry* pNext;
};

extern char BSTScatterTableKernel_deadbeef_Setting;  // end-of-chain sentinel marker

struct SettingHandlerTable {
    unsigned int uiUnknown00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiLastFree;
    SettingHandlerEntry* pEOL;
    void* pUnknown18;
    SettingHandlerEntry* pEntries;

    SettingHandlerTable() : uiCapacity(0), uiFree(0), uiLastFree(0),
        pEOL((SettingHandlerEntry*)&BSTScatterTableKernel_deadbeef_Setting), pEntries(0) {}
    ~SettingHandlerTable();

    // inlined at its call sites in the game
    __forceinline bool Find(const Setting* const& arKey, SettingHandler& arOut) {
        SettingHandlerEntry* pEntry = FindEntry(arKey);
        bool bFound = pEntry != 0;
        if (bFound) arOut = pEntry->pHandler;
        return bFound;
    }
    __forceinline SettingHandlerEntry* FindEntry(const Setting* apKey) {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)apKey, 0);
        SettingHandlerEntry* pResult = 0;
        if (pEntries) {
            SettingHandlerEntry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                SettingHandlerEntry* pEnd = pEOL;
                do {
                    if (pEntry->pKey == apKey) {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pEnd);
            }
        }
        return pResult;
    }
    SettingHandlerEntry* End() { return 0; }
};

extern unsigned int S4_Setting;           // static-init guard bits (runtime-initialized)
extern SettingHandlerTable mHandlers_at_8;    // the handler table (runtime-initialized)
void atexit_SettingHandlerMap_anonymous_namespace_QSettingEventHandlers_mHandlers();                        // exit-time destructor of the handler table

namespace SettingHandlerMap {
// src: PC_PDB_2019 0x141c91e10
void SettingUpdated(const Setting& arSetting) {
    // The handler table is a function-local static in the game; its guard and object are bound by address here.
    if (!(S4_Setting & 1)) {
        S4_Setting |= 1;
        new (&mHandlers_at_8) SettingHandlerTable();
        atexit(atexit_SettingHandlerMap_anonymous_namespace_QSettingEventHandlers_mHandlers);
    }
    SettingHandlerTable& kHandlers = mHandlers_at_8;
    SettingHandler pHandler;
    if (kHandlers.Find(&arSetting, pHandler)) pHandler(arSetting);
}
}
}   // namespace ns_SettingHandlerMap_SettingUpdated

// @f4 0x141c91ef0  bsmain/Setting.cpp:31
namespace ns_Setting_dtor {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* Setting_vftable;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

struct Setting {
    void* vtable;
    uint64_t uValue;
    char* pKey;
};

extern "C" void Setting_dtor(Setting* self)
{
    char* name = self->pKey;
    self->vtable = &Setting_vftable;
    if (name != nullptr && *name == 'S') {
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, name, false);
    }
}
}   // namespace ns_Setting_dtor

// @f4 0x141c91f50  bsmain/Setting.cpp:181
namespace ns_Setting_operator_assign_char {
extern unsigned MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(uint64_t* manager, unsigned* state);
void* MemoryManager_Allocate(uint64_t* manager, size_t size, unsigned alignment, bool aligned);
void SettingHandlerMap_SettingUpdated(const Setting& setting);
void operator_delete_array(const char* buffer);

Setting& Setting_operator_assign_char(Setting* setting, const char* apString)
{
    const char* key = setting->pKey;
    const size_t keySize = key ? strlen(key) + 1 : 0;
    if (apString)
    {
        char* existing = const_cast<char*>(setting->uValue.str);
        if (!existing || strcmp(apString, existing) != 0)
        {
            const size_t valueSize = strlen(apString) + 1;
            if (key[0] != 'S' || !existing || valueSize > strlen(existing) + 1)
            {
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                char* storage = static_cast<char*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, valueSize + keySize, 0, false));
                if (storage)
                {
                    char* value = storage + keySize;
                    char* destination = value;
                    const char* source = apString;
                    do
                    {
                        *destination = *source;
                        ++source;
                    } while (*destination++ != '\0');
                    setting->uValue.str = value;
                    SettingHandlerMap_SettingUpdated(*setting);
                    if (keySize)
                    {
                        strcpy_s(storage, keySize, setting->pKey);
                        storage[0] = 'S';
                        if (setting->pKey[0] == 'S')
                            operator_delete_array(setting->pKey);
                        setting->pKey = storage;
                    }
                }
            }
            else
            {
                char byte;
                do
                {
                    byte = *apString++;
                    *existing++ = byte;
                } while (byte);
            }
        }
    }
    else
    {
        setting->uValue.str = 0;
    }
    return *setting;
}
}   // namespace ns_Setting_operator_assign_char

// @f4 0x141c920e0  bsmain/Setting.cpp:93
// A value described by a one-letter type code.
struct TypedValue {
    uint32_t Setting_DataSize() const;

    uint64_t unk00;
    const char* text;
    const char* typeCode;
};

// The number of bytes the value takes when stored: 1 for the byte-sized codes, 4 for the four-byte codes, the
// length with its terminator for strings, and 0 for anything else.
uint32_t TypedValue::Setting_DataSize() const
{
    uint32_t size = 0;
    if (typeCode) {
        switch (*typeCode) {
        case 'b':
        case 'c':
        case 'h':
            size = 1;
            break;
        case 'a':
        case 'f':
        case 'i':
        case 'r':
        case 'u':
            size = 4;
            break;
        case 'S':
        case 's':
            if (text) {
                size = static_cast<uint32_t>(strlen(text)) + 1;
            }
            break;
        }
    }
    return size;
}

// @f4 0x141c92250  bsmain/Setting.cpp:36


bool Setting::IsPrefSetting()
{
    return false;
}


// @f4 0x141c92260  bsmain/Setting.cpp:45
namespace ns_SettingHandlerMap_QSettingEventHandlers {
struct ResourceCache
{
    void* entries;
    uint32_t entryCount;
    uint32_t pendingRead;
    uint32_t pendingWrite;
    uint32_t pendingCount;
    const uint32_t* defaultKey;
    void* resourceOwner;
    void* pendingEntries;

    void Initialize(const uint32_t* key)
    {
        pendingRead = 0;
        pendingWrite = 0;
        pendingCount = 0;
        defaultKey = key;
        pendingEntries = 0;
    }
};

extern ResourceCache mHandlers;
extern uint32_t S4_Setting;
extern const uint32_t BSTScatterTableKernel_deadbeef_Setting;
void atexit_SettingHandlerMap_anonymous_namespace_QSettingEventHandlers_mHandlers();
int atexit_atonexit(void (*cleanup)());

ResourceCache* SettingHandlerMap_QSettingEventHandlers()
{
    if (!(S4_Setting & 1))
    {
        S4_Setting |= 1;
        mHandlers.Initialize(&BSTScatterTableKernel_deadbeef_Setting);
        atexit_atonexit(atexit_SettingHandlerMap_anonymous_namespace_QSettingEventHandlers_mHandlers);
    }
    return &mHandlers;
}
}   // namespace ns_SettingHandlerMap_QSettingEventHandlers

// @f4 0x141c922c0  bscore/BSTScatterTable.h:606
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}

// @f4 0x141c92390  bscore/bsthashmap.h:244
namespace ns_BSTHashMapBase_ConditionalRemoveAt_Setting {
struct HashTable;

void BSCRC32_GenerateCRC_uint64(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_ConditionalRemoveAt_SettingHandlerMap(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(hash, key, 0);
        return BSTScatterTableKernel_ConditionalRemoveAt_SettingHandlerMap(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool BSTHashMapBase_ConditionalRemoveAt_Setting(TableOwner* owner, void* const& arKey, void*& arFunctor)
{
    return owner->table.Lookup(arKey, arFunctor);
}
}   // namespace ns_BSTHashMapBase_ConditionalRemoveAt_Setting

// @f4 0x141c923f0  bscore/BSTScatterTable.h:606
struct RmEntry {
    uint64_t key;
    uint64_t val;
    RmEntry* next;
};

struct RemoveAtFunctor {
    uint64_t pFn;
};

struct RmTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    RmEntry* sentinel;

    // Conditionally removes a 64-bit keyed entry from the scatter table if its value matches the functor target.
    // src: PC_PDB_2019 0x141c923f0
    bool ConditionalRemoveAt(RmEntry* entries, uint32_t hash, const uint64_t& key, RemoveAtFunctor& matchFn);
};

bool RmTable::ConditionalRemoveAt(RmEntry* entries, uint32_t hash, const uint64_t& key, RemoveAtFunctor& matchFn) {
    bool removed = false;
    if (entries) {
        RmEntry* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            uint64_t k = key;
            RmEntry* prev = 0;
            do {
                if (cur->key == k) {
                    removed = (matchFn.pFn == cur->val);
                    if (removed) {
                        RmEntry* next = cur->next;
                        if (next == sentinel) {
                            if (prev) {
                                prev->next = sentinel;
                            }
                            cur->next = 0;
                        } else {
                            cur->next = 0;
                            memcpy_s(cur, sizeof(RmEntry), next, sizeof(RmEntry));
                            next->next = 0;
                        }
                        ++freeCount;
                    } else {
                        cur = sentinel;
                    }
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}

// @f4 0x141c924d0  bscore/BSTScatterTable.h:1167
namespace ns_BSTScatterTableBase_ConditionalRemoveAtImpl_Setting {
struct Table;
struct Value;

struct Map {
    uint8_t unk00[0x20];
    Table* table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const char* key, uint32_t seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_SettingHandlerMap(Map* map, Table* table, uint32_t hash, const char** key, Value* value);

// Hashes the key and looks it up in the map's table.
bool BSTScatterTableBase_ConditionalRemoveAtImpl_Setting(Map* map, const char** aKey, Value* arFunctor)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_SettingHandlerMap(map, map->table, hash, aKey, arFunctor);
}
}   // namespace ns_BSTScatterTableBase_ConditionalRemoveAtImpl_Setting

// @f4 0x141c92530  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_Setting {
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

    bool BSTScatterTableKernel_GetAt_Setting(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_Setting(Node* apTable, uint32_t auiHashValue, const uint64_t* aKey, uint64_t* aValue) {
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
}   // namespace ns_BSTScatterTableKernel_GetAt_Setting

// @f4 0x141c925a0  bscore/BSTScatterTable.h:962
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_Setting_BSTScatterTableHeapAllocator(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}

// @f4 0x141c92660  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_Setting_NoOpPreviousValueFunctor {
struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_Setting_BSTScatterTableHeapAllocator(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_Setting_NoOpPreviousValueFunctor(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_Setting_NoOpPreviousValueFunctor(
    ScatterTableEntry* entries,
    uint32_t           auiHashValue,
    const uint64_t*    aKey,
    const uint64_t*    aValue) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_Setting_BSTScatterTableHeapAllocator(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_Setting_NoOpPreviousValueFunctor

// @f4 0x141c927d0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_Setting_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_Setting_BSTScatterTableHeapAllocator(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_Setting_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_Setting_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_Setting_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_Setting_BSTScatterTableHeapAllocator(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_Setting_BSTScatterTableKernel

// @f4 0x141c929c0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_Setting_BSTScatterTableHeapAllocator {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

// Hash map with its bucket block on the game heap.
struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;   // 0x04
    uint32_t freeCount;  // 0x08
    uint32_t lastFree;   // 0x0c
    MapEntry* sentinel;  // 0x10
    uint64_t unk18;
    MapEntry* entries;   // 0x20
};

void BSTScatterTableKernel_NoOpFunctor_Setting_BSTScatterTableHeapAllocator(MapEntry* entry, uint64_t* value);

// clear: destroys every used bucket, frees the block and resets the counts.
void BSTScatterTableBase_dtor_Setting_BSTScatterTableHeapAllocator(HashMap* map)
{
    if (map->entries)
    {
        MapEntry* entry = map->entries;
        uint32_t remaining = map->capacity;
        while (remaining--)
        {
            if (entry->next)
            {
                BSTScatterTableKernel_NoOpFunctor_Setting_BSTScatterTableHeapAllocator(entry, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        GameHeapFree(map->entries);
        map->capacity = 0;
        map->freeCount = 0;
        map->entries = 0;
        map->lastFree = 0;
    }
    else
    {
        map->capacity = 0;
        map->freeCount = 0;
        map->lastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_Setting_BSTScatterTableHeapAllocator

// @f4 0x141c92ae0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_Setting_BSTScatterTableDefaultKVStorage {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

// Heap object allocated from the MemoryManager; its destructor clears one pointer.
class HeapObject
{
public:
    ~HeapObject() { owner = 0; }

    void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    void* unk00;    // 00
    void* unk08;    // 08
    void* owner;    // 10
};

void* BSTScatterTableEntry_scalar_deleting_dtor_Setting_BSTScatterTableDefaultKVStorage(HeapObject* object, unsigned int flags)
{
    object->~HeapObject();
    if (flags & 1)
        HeapObject::operator delete(object);
    return object;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_Setting_BSTScatterTableDefaultKVStorage

// @f4 0x141c92b30  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_Setting_BSTScatterTableDefaultKVStorage {
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_Setting_BSTScatterTableDefaultKVStorage(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_Setting_BSTScatterTableDefaultKVStorage

// @f4 0x141c92ba0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_Setting_BSTScatterTableDefaultKVStorage {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_Setting_BSTScatterTableDefaultKVStorage(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_Setting_BSTScatterTableDefaultKVStorage

// @f4 0x141c92c00  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_Setting_2 {
struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_Setting_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_Setting_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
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
}   // namespace ns_BSTScatterTableKernel_GetAt_Setting_2

// @f4 0x141c92c60  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_Setting_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl_Setting_BSTScatterTableHeapAllocator(HashTable *table, const void **aKey, uint64_t *aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *aValue = found->value;

    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_Setting_BSTScatterTableHeapAllocator

// @f4 0x141c92d00  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_Setting_BSTScatterTableHeapAllocator {
struct Bucket
{
    uintptr_t key;
    uintptr_t value;
    Bucket* next;
};

struct ScatterTable
{
    uint32_t mutationState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSearchIndex;

    Bucket* BSTScatterTableKernel_GetNewEntry_Setting_BSTScatterTableHeapAllocator(Bucket* buckets);
};

Bucket* ScatterTable::BSTScatterTableKernel_GetNewEntry_Setting_BSTScatterTableHeapAllocator(Bucket* apTable)
{
    Bucket* freeBucket = 0;
    const uint32_t available = freeCount;
    if (available)
    {
        const uint32_t mask = capacity - 1;
        size_t index = freeSearchIndex;
        do
        {
            const uint32_t nextIndex = static_cast<uint32_t>(index - 1) & mask;
            Bucket* candidate = apTable + nextIndex;
            index = nextIndex;
            freeSearchIndex = static_cast<uint32_t>(index);
            if (!candidate->next)
                freeBucket = candidate;
        } while (!freeBucket);
        freeCount = available - 1;
    }
    return freeBucket;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_Setting_BSTScatterTableHeapAllocator

// @f4 0x141c92dd0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_Setting_BSTScatterTableHeapAllocator {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_Setting_BSTScatterTableHeapAllocator()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_Setting_BSTScatterTableHeapAllocator

// @f4 0x141c92de0  bscore/BSTScatterTable.h:1615
// Returns its argument unchanged.
void* BSTScatterTableDefaultKVStorage_Setting_void_cdecl_Setting_QKey(void* object)
{
    return object;
}

// @f4 0x141c92df0  bscore/BSTScatterTable.h:77
void* BSTScatterTableEntry_QKey_Setting(void* value)
{
    return value;
}

// @f4 0x141c92e00  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_Setting {
// The scatter table's sentinel entry, filled with the DEADBEEF pattern.
extern unsigned char BSTScatterTableKernel_deadbeef_Setting[];

// Returns the address of the static terminator entry used to mark empty
// slots of a scatter table.
// BSTScatterTableKernel<BSTScatterTableTraits<...>>::QTerminatorAddr  // src: PDB 1.10.155
unsigned char* BSTScatterTableKernel_QTerminatorAddr_Setting()
{
    return BSTScatterTableKernel_deadbeef_Setting;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_Setting

// @f4 0x141c92e10  bscore/BSTScatterTable.h:1616
// lea rax, [rcx + 8]. // src: reasoned name

void* BSTScatterTableDefaultKVStorage_Setting_void_cdecl_Setting_QValue(void* self)
{
    return (char*)self + 8;
}

// @f4 0x141c92e20  bscore/BSTScatterTable.h:78
// lea rax, [rcx + 8]. // src: reasoned name

void* BSTScatterTableEntry_QValue_Setting(void* self)
{
    return (char*)self + 8;
}

// @f4 0x141c92e30  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_Setting_BSTScatterTableHeapAllocator {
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
void BSTScatterTableKernel_SetAt_Setting_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_Setting_BSTScatterTableHeapAllocator(ScatterTable* table)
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
			BSTScatterTableKernel_SetAt_Setting_BSTScatterTableHeapAllocator(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_Setting_BSTScatterTableHeapAllocator

// @f4 0x141c92f40  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_Setting {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_Setting_AlwaysMatchFunctor(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_Setting(UnkOwner* owner, uint64_t* aKey)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_Setting_AlwaysMatchFunctor(table, table->unk20, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_Setting

// @f4 0x141c92f90  bscore/BSTScatterTable.h:691
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_Setting_AlwaysMatchFunctor(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_Setting(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_Setting_AlwaysMatchFunctor(self, a, b, c, scratch);
}

// @f4 0x141c92fb0  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_Setting {
void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_Setting_AlwaysMatchFunctor(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_Setting(HashMap* a_map, void** aKey)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_Setting_AlwaysMatchFunctor(a_map, a_map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_Setting

// @f4 0x141c93010  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_Setting_BSTScatterTableHeapAllocator {
struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_Setting_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_Setting_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_Setting_BSTScatterTableHeapAllocator(table, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_Setting_BSTScatterTableHeapAllocator

// @f4 0x141c93160  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_Setting_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_Setting_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_Setting_BSTScatterTableHeapAllocator(HashMap* map);

void BSTScatterTableBase_SetAtImpl_Setting_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_Setting_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_Setting_BSTScatterTableHeapAllocator(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_Setting_BSTScatterTableHeapAllocator

// @f4 0x142bfe350
namespace ns_atexit_SettingHandlerMap_anonymous_namespace_QSettingEventHandlers_mHandlers {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char mHandlers_at_8;
void BSTScatterTableBase_dtor_Setting_BSTScatterTableHeapAllocator(void *object);

void atexit_SettingHandlerMap_anonymous_namespace_QSettingEventHandlers_mHandlers() { BSTScatterTableBase_dtor_Setting_BSTScatterTableHeapAllocator(&mHandlers_at_8); }
}   // namespace ns_atexit_SettingHandlerMap_anonymous_namespace_QSettingEventHandlers_mHandlers
