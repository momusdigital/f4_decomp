// Functions of bsdevices/BSInputDevice in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <string.h>
#include <new>
#include <stdint.h>
#include <windows.h>
#include <stdio.h>
#include "shared/FixedStr.h"
#include "shared/HashMap.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTable.h"
#include "shared/TableEntry.h"
#include "shared/NoOpFunctor.h"
#include "shared/FixedString.h"
#include "types/BSFixedStringCS.h"
#include "types/BSInputEventQueue.h"

// @f4 0x141b2f9b0  bsdevices/BSInputDevice.cpp:118
namespace ns_BSInputDevice_GetButtonNameFromID {
struct HashEntry
{
    uint32_t key;                     // 0x00
    void* value;                      // 0x08
    HashEntry* next;        // 0x10: null when the slot is empty
};

struct HashTable
{
    uint32_t pad00;
    uint32_t capacity;                // 0x04: power of two
    uint32_t free;                    // 0x08
    uint32_t pad0c;
    HashEntry* sentinel;    // 0x10: end of a chain
    uint64_t pad18;
    HashEntry* entries;     // 0x20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
void BSFixedStringCS_operator_assign(void* out, void* value);

inline HashEntry* Find(HashTable* table, HashEntry* entries, uint32_t hash, uint32_t key)
{
    HashEntry* result = 0;
    if (entries)
    {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

struct BSInputDevice
{
    char pad00[0x18];
    HashTable table;        // 0x18

    bool BSInputDevice_GetButtonNameFromID(int id, void* out);
};

bool BSInputDevice::BSInputDevice_GetButtonNameFromID(int id, void* aOutName)
{
    uint32_t key = id;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    HashEntry* entry = Find(&table, table.entries, hash, key);
    bool found = entry != 0;
    if (found)
        BSFixedStringCS_operator_assign(aOutName, entry->value);
    return found;
}
}   // namespace ns_BSInputDevice_GetButtonNameFromID

// @f4 0x141b2fa50  bsdevices/BSInputDevice.cpp:132
namespace ns_BSInputDevice_GetButtonIDFromName {
namespace BSCRC32 {
void GenerateCRC(unsigned int& aCRC, unsigned __int64 auiData, unsigned int auiSeed);
} // namespace BSCRC32

namespace BSStringPool {
struct Entry;
}


struct ButtonNameIDEntry {
    BSFixedStringCS key;
    unsigned int value;
    ButtonNameIDEntry* pNext;
};

class ButtonNameIDHashMap {
public:
    __forceinline ButtonNameIDEntry* Find(const BSFixedStringCS& aKey) const {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(aKey.pData), 0);
        if (!pTable) {
            return nullptr;
        }
        ButtonNameIDEntry* pEntry = &pTable[uiHash & (uiCapacity - 1)];
        if (!pEntry || !pEntry->pNext) {
            return nullptr;
        }
        ButtonNameIDEntry* pFound = nullptr;
        do {
            if (pEntry->key.pData == aKey.pData) {
                pFound = pEntry;
                break;
            }
            pEntry = pEntry->pNext;
        } while (pEntry && pEntry != pSentinel);
        return pFound;
    }

    __forceinline bool GetAt(const BSFixedStringCS& aKey, unsigned int& arValue) const {
        const ButtonNameIDEntry* pEntry = Find(aKey);
        if (pEntry) {
            arValue = pEntry->value;
            return true;
        }
        return false;
    }

    void* pUnknown00;
    unsigned int uiUnknown08;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiLastFree;
    ButtonNameIDEntry* pSentinel;
    void* pUnknown20;
    ButtonNameIDEntry* pTable;
};

class BSInputDevice {
public:
    virtual ~BSInputDevice();

    unsigned int GetButtonIDFromName(const BSFixedStringCS& arButtonName) const;

    int eDeviceType;
    int _DeviceID;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    ButtonNameIDHashMap ButtonNameIDMap;
};

// src: PC_PDB_2019 0x141b2fa50
unsigned int BSInputDevice::GetButtonIDFromName(const BSFixedStringCS& arButtonName) const {
    unsigned int uiID = 0xFFFFFFFF;
    ButtonNameIDMap.GetAt(arButtonName, uiID);
    return uiID;
}
}   // namespace ns_BSInputDevice_GetButtonIDFromName

// @f4 0x141b2fae0  bsdevices/BSInputDevice.cpp:143
namespace ns_BSInputDevice_GetKeyCodeFromID {
struct BSInputDevice;
struct Arg2;
struct InputButton;

void BSCRC32_GenerateCRC_2(unsigned int*, unsigned int, unsigned int);

struct HashEntry0
{
	unsigned int key;
	InputButton* value;
	HashEntry0* next;
};

struct HashTable0
{
	char pad00[0xc];
	unsigned int capacity;
	char pad10[0x8];
	HashEntry0* sentinel;
	char pad20[0x8];
	HashEntry0* entries;
};

struct HashIter0
{
	HashEntry0* entry;
	bool operator!=(const HashIter0& aOther) const { return entry != aOther.entry; }
	HashEntry0* operator->() const { return entry; }
};

inline HashIter0 Find(HashTable0& aTable, const unsigned int& arKey)
{
	unsigned int hash;
	BSCRC32_GenerateCRC_2(&hash, arKey, 0);
	HashEntry0* result = 0;
	if (aTable.entries)
	{
		HashEntry0* entry = &aTable.entries[hash & (aTable.capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == arKey)
				{
					result = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != aTable.sentinel);
		}
	}
	HashIter0 it = { result };
	return it;
}

inline bool Get(HashTable0& aTable, unsigned int arKey, InputButton*& arValue)
{
	HashIter0 it = Find(aTable, arKey);
	HashIter0 end = { 0 };
	const bool found = it != end;
	if (found)
		arValue = it->value;
	return found;
}

#pragma pack(push, 1)
struct BSInputDevice
{
	char pad00[0x10];
	HashTable0 DeviceButtons;
    unsigned char GetKeyCodeFromID(int auiArg1, Arg2* apArg2);
};
#pragma pack(pop)

struct Arg2
{
	unsigned int u0;
};

struct InputButton
{
	char pad00[0xc];
	unsigned int uc;
};

unsigned char BSInputDevice::GetKeyCodeFromID(int aiButtonID, Arg2* auiOutCode)
{
	InputButton* hv0;
	bool r0 = Get(DeviceButtons, (unsigned int)aiButtonID, hv0);
	if (r0)
	{
	auiOutCode->u0 = hv0->uc;
	}
	return r0;
}
}   // namespace ns_BSInputDevice_GetKeyCodeFromID

// @f4 0x141b2fb80  bsdevices/BSInputDevice.cpp:23
extern "C" {
void memset_2(void* dst, int val, unsigned int count);
void BSInputDevice_ClearButtonMap(void* device);
void* NiBinaryStream_GetLine(void* stream, char* buffer, unsigned int size);
void BSInputDevice_ParseFileLine(void* device, char* line, int lineNumber);
}

// BSInputDevice::LoadButtonInfoFromStream  // src: PDB 1.10.155
char BSInputDevice_LoadButtonInfoFromStream(void* device, void* arStream)
{
	void** vtable = *(void***)arStream;
	if (((bool(__fastcall*)(void*))vtable[1])(arStream))
	{
		char buffer[1024];
		buffer[0] = 0;
		memset_2(&buffer[1], 0, 0x3ff);

		int lineNumber = 1;
		BSInputDevice_ClearButtonMap(device);

		if (NiBinaryStream_GetLine(arStream, buffer, 0x400) != nullptr)
		{
			long long mask = 0x100002600i64;
			do
			{
				unsigned char first = (unsigned char)buffer[0];
				if (first != 0)
				{
					if (first == '/')
					{
						if (buffer[1] == '/')
							goto nextLine;
					}
					else if (first <= 0x20 && (mask & (1i64 << first)) != 0)
					{
						goto nextLine;
					}
					BSInputDevice_ParseFileLine(device, buffer, lineNumber);
				}
			nextLine:
				++lineNumber;
			} while (NiBinaryStream_GetLine(arStream, buffer, 0x400) != nullptr);
		}
		return 1;
	}
	return 0;
}

// @f4 0x141b2fc90  bsdevices/BSInputDevice.cpp:55
struct Localm38;

struct Localm38
{
	char pad00[0x30];
};

void BSResourceNiBinaryStream_ctor_char(void*, unsigned __int64, unsigned int, unsigned int, unsigned char);
unsigned char BSInputDevice_LoadButtonInfoFromStream_NiBinaryStream(unsigned __int64, void*);
void BSResourceNiBinaryStream_dtor(void*);

unsigned char BSInputDevice_LoadButtonInfoFromFile(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	Localm38 kLocalm38;
	if (auiArg1)
	{
	BSResourceNiBinaryStream_ctor_char(&kLocalm38, auiArg1, 0, 0, 0);
	unsigned char niBinaryStream = BSInputDevice_LoadButtonInfoFromStream_NiBinaryStream(auiArg0, &kLocalm38);
	unsigned int v0 = (unsigned char)niBinaryStream;
	BSResourceNiBinaryStream_dtor(&kLocalm38);
	return (unsigned char)(unsigned char)v0;
	}
	return 0;
}

// @f4 0x141b2ffb0  bsdevices/BSInputDevice.cpp:155
namespace ns_BSInputDevice_ClearButtonMap {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, uint32_t*) throw();

class BSFixedStringCS
{
public:
    ~BSFixedStringCS() throw();
    const char* data;
};

struct InputButton
{
    BSFixedStringCS name;
    char rest[0x38];
};

void BSTScatterTableKernel_NoOpFunctor_BSFixedStringCS_uint(void* entry, void* value) throw();

struct ButtonEntry
{
    uint32_t key;
    InputButton* value;       // 0x08
    void* next;                         // 0x10
};

struct NameEntry
{
    BSFixedStringCS key;                // 0x00
    uint32_t value;                     // 0x08
    void* next;                         // 0x10
};

template <class Entry>
struct ScatterTable
{
    char pad00[0xc];
    uint32_t capacity;      // 0x0c
    uint32_t free;          // 0x10
    uint32_t freeIndex;     // 0x14
    Entry* sentinel;        // 0x18
    char allocator[8];      // 0x20
    Entry* entries;         // 0x28
};

class BSInputDevice
{
public:
    void ClearButtonMap();

    char pad00[0x10];
    ScatterTable<ButtonEntry> DeviceButtons;    // 0x10
    ScatterTable<NameEntry> ButtonNameIDMap;    // 0x40
};

// src: PC_PDB_2019 0x141b2ffb0
void BSInputDevice::ClearButtonMap()
{
    ScatterTable<ButtonEntry>* buttons = &DeviceButtons;
    ButtonEntry* entry = buttons->entries;
    if (entry)
    {
        uint32_t remaining = buttons->capacity;
        while (remaining)
        {
            --remaining;
            if (entry->next)
            {
                InputButton* button = entry->value;
                if (button)
                {
                    button->name.~BSFixedStringCS();
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Instance_cbuffer.Deallocate(button, false);
                }
                entry->next = 0;
            }
            ++entry;
        }
    }
    else
    {
        buttons->capacity = 0;
    }
    buttons->free = buttons->capacity;
    buttons->freeIndex = buttons->capacity;

    ScatterTable<NameEntry>* names = &ButtonNameIDMap;
    NameEntry* name = names->entries;
    if (name)
    {
        uint32_t remaining = names->capacity;
        while (remaining)
        {
            --remaining;
            if (name->next)
            {
                BSTScatterTableKernel_NoOpFunctor_BSFixedStringCS_uint(name, &name->value);
                name->next = 0;
                name->key.~BSFixedStringCS();
            }
            ++name;
        }
    }
    else
    {
        names->capacity = 0;
    }
    names->free = names->capacity;
    names->freeIndex = names->capacity;
}
}   // namespace ns_BSInputDevice_ClearButtonMap

// @f4 0x141b300c0  bsdevices/BSInputDevice.cpp:167
namespace ns_BSInputDevice_CreateButtonEvent_bool {
namespace BSCRC32 {
void GenerateCRC(unsigned& crc, unsigned value, unsigned seed);
}

enum INPUT_DEVICE : int;


extern BSInputEventQueue* BSTSingletonSDMBase_pinstanceS_BSInputEventQueue;


class BSInputDevice {
public:
    virtual ~BSInputDevice();

protected:
    void CreateButtonEvent(int buttonId, float deltaTime, bool wasPressed, bool isPressed);

private:
    struct InputButton {
        BSFixedStringCS name;
        float heldTime;
        float repeatDelay;
    };

    struct ButtonMap {
        struct Entry {
            unsigned id;
            InputButton* button;
            Entry* next;
        };

        bool GetAt(unsigned id, InputButton*& button) const
        {
            unsigned crc;
            BSCRC32::GenerateCRC(crc, id, 0);
            const Entry* match = nullptr;
            Entry* entry = entries ? entries + ((capacity - 1) & crc) : nullptr;
            if (entry && entry->next) {
                do {
                    if (entry->id == id) {
                        match = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
            const bool found = match != nullptr;
            if (found)
                button = match->button;
            return found;
        }

        unsigned reserved;
        unsigned capacity;
        unsigned freeCount;
        unsigned lastFree;
        Entry* sentinel;
        uintptr_t allocatorState;
        Entry* entries;
    };

    INPUT_DEVICE device;
    int deviceIndex;
    uintptr_t buttonMapPolicy;
    ButtonMap buttons;
};

// src: PC_PDB_2019 0x141b300c0
void BSInputDevice::CreateButtonEvent(int aiButtonID, float afDelta, bool abPrevPressed, bool abCurrPressed)
{
    float heldTime = 0.0f;
    float value;
    if (!abPrevPressed) {
        if (!abCurrPressed)
            return;
        value = 1.0f;
    } else {
        value = abCurrPressed ? 1.0f : 0.0f;
    }

    InputButton* button;
    if (buttons.GetAt(aiButtonID, button)) {
        if (abPrevPressed) {
            if (abCurrPressed) {
                heldTime = afDelta + button->heldTime;
                button->heldTime = heldTime;
            } else {
                heldTime = button->heldTime;
                button->heldTime = 0.0f;
            }
        }
    }
    BSTSingletonSDMBase_pinstanceS_BSInputEventQueue->AddButtonEvent(device, deviceIndex, aiButtonID, value, heldTime);
}
}   // namespace ns_BSInputDevice_CreateButtonEvent_bool

// @f4 0x141b30340  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSInputDevice {
struct TableEntry {
    void* key;
    uint32_t value;
    TableEntry* next;
};

struct Table {
    uint32_t field_00;
    uint32_t size;
    uint64_t field_08;
    TableEntry* end;
};

// Looks up a key in a chained table and copies the found value out.
bool BSTScatterTableKernel_GetAt_BSInputDevice(Table* table, TableEntry* apTable, uint32_t auiHashValue, void** aKey, uint32_t* aValue)
{
    TableEntry* found = 0;
    if (apTable) {
        TableEntry* node = &apTable[(table->size - 1) & auiHashValue];
        if (node && node->next) {
            do {
                if (node->key == *aKey) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node && node != table->end);
        }
    }
    bool hit = found != 0;
    if (hit) {
        *aValue = found->value;
    }
    return hit;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSInputDevice

// @f4 0x141b303b0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSInputDevice_InputButton_BSInputDevice {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSInputDevice_InputButton_BSInputDevice(TableHeader* table, TableEntry* apTable, uint32_t auiHashValue, const uint32_t* aKey, void** aValue)
{
	TableEntry* found = NULL;
	if (apTable)
	{
		TableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *aKey)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*aValue = found->value;
	return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSInputDevice_InputButton_BSInputDevice

// @f4 0x141b30420  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_InputButtonClearFunctor {
struct InternedString;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSFixedStringCS_dtor(InternedString* text);

inline void FreeTableMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

struct StringEntry
{
    uint64_t key;
    InternedString* text;
    StringEntry* next;

    void Clear()
    {
        if (next)
        {
            InternedString* storedText = text;
            if (storedText)
            {
                BSFixedStringCS_dtor(storedText);
                FreeTableMemory(storedText);
            }
            next = 0;
        }
    }
};

struct StringTable
{
    uint32_t policy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    StringEntry* sentinel;
    void* allocator;
    StringEntry* entries;
};

void BSTScatterTableBase_KillTable_InputButtonClearFunctor(StringTable* table, const void*, bool abFreeMemory)
{
    StringEntry* entry = table->entries;
    if (entry)
    {
        uint32_t remaining = table->capacity;
        if (remaining)
        {
            do
            {
                --remaining;
                entry->Clear();
                ++entry;
            } while (remaining);
        }
        if (abFreeMemory)
        {
            FreeTableMemory(table->entries);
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
}   // namespace ns_BSTScatterTableBase_KillTable_InputButtonClearFunctor

// @f4 0x141b30520  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSInputDevice_InputButton_NoOpPreviousValueFunctor {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_BSInputDevice(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_BSInputDevice_InputButton_NoOpPreviousValueFunctor(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const uintptr_t* aValue)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, aKey, aValue);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, aKey);
            if (found) {
                found->value = *aValue;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSInputDevice(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, aKey, aValue);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSInputDevice_InputButton_NoOpPreviousValueFunctor

// @f4 0x141b30690  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSInputDevice {
extern "C" {
void BSFixedStringCS_ctor_2(FixedStr* dst, const FixedStr* src);
}

struct ScatterEntry;
extern "C" void BSTScatterTableKernel_ConstructEntry_BSFixedStringCS_uint(ScatterEntry* dst, ScatterEntry* next, const FixedStr* key, const uint32_t* value);

struct ScatterEntry {
    FixedStr key;
    uint32_t value;
    ScatterEntry* next;

    ScatterEntry(ScatterEntry* nextEntry, const FixedStr& newKey, const uint32_t& newValue) {
        BSFixedStringCS_ctor_2(&key, &newKey);
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSFixedStringCS_uint(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool SetAt(ScatterEntry* entries, uint32_t hash, const FixedStr* key, const uint32_t* value);
};

// src: PC_PDB_2019 0x141b30690
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const FixedStr* aKey, const uint32_t* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(sentinel, *aKey, *aValue);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key.pData == aKey->pData) {
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSFixedStringCS_uint(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key.pData, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_BSFixedStringCS_uint(freeEntry, entry->next, aKey, aValue);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_BSFixedStringCS_uint(entry, sentinel, aKey, aValue);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSInputDevice

// @f4 0x141b30800  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_uint_BSInputDevice_InputButton_BSTScatterTableKernel {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BSInputDevice_InputButton_NoOpPreviousValueFunctor(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_BSInputDevice(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_uint_BSInputDevice_InputButton_BSTScatterTableKernel(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BSInputDevice_InputButton_NoOpPreviousValueFunctor(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_BSInputDevice(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_BSInputDevice_InputButton_BSTScatterTableKernel

// @f4 0x141b30890  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedStringCS_uint_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_BSFixedStringCS_uint(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSInputDevice(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSFixedStringCS_uint_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSInputDevice(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BSFixedStringCS_uint(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedStringCS_uint_BSTScatterTableKernel

// @f4 0x141b30930  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_BSFixedStringCS_unsigned_int_ctor {
void BSFixedStringCS_ctor_2(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_BSFixedStringCS_unsigned_int_ctor(void* apArg1, void* aKey, void* aValue)
{
    BSFixedStringCS_ctor_2(apArg1, aKey, aValue);
    int32_t value = *(int32_t*)(aValue);
    *(int32_t*)((uint8_t*)apArg1 + 8) = value;
    return apArg1;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSFixedStringCS_unsigned_int_ctor

// @f4 0x141b30980  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_BSFixedStringCS_uint {
struct Arg3;
struct Object;

struct Arg3
{
	unsigned int u0;
};

struct Object
{
	char pad00[0x8];
	unsigned int u8;
	char pad0c[0x4];
	unsigned __int64 u10;
};

void BSFixedStringCS_ctor_2(Object*, unsigned __int64);

Object* BSTScatterTableEntry_ctor_BSFixedStringCS_uint(Object* apThis, unsigned __int64 apNext, unsigned __int64 aKey, Arg3* aValue)
{
	BSFixedStringCS_ctor_2(apThis, aKey);
	apThis->u8 = aValue->u0;
	apThis->u10 = apNext;
	return apThis;
}
}   // namespace ns_BSTScatterTableEntry_ctor_BSFixedStringCS_uint

// @f4 0x141b309c0  bsdevices/BSInputDevice.h:61
namespace ns_BSInputDevice_InputButton_ctor {
// Builds an interned string field in place.
void BSFixedStringCS_ctor(void* field);

// Input binding record: an interned name, a held-down time and a key code.
struct InputButton
{
    void*    strName_pData;   // 0x00
    uint32_t fHeldDownSecs;   // 0x08
    uint32_t uiKeyCode;   // 0x0c
};

// Initialises the record and clears its two value fields.
InputButton* BSInputDevice_InputButton_ctor(InputButton* self)
{
    BSFixedStringCS_ctor(self);
    self->fHeldDownSecs = 0;
    self->uiKeyCode = 0;
    return self;
}
}   // namespace ns_BSInputDevice_InputButton_ctor

// @f4 0x141b30a10  bsdevices/BSInputDevice.h:67
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedStringCS_dtor(void*);

void BSInputDevice_InputButtonClearFunctor_operator_call(void*, void*, void* object)
{
    if (object != 0) {
        BSFixedStringCS_dtor(object);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
}

// @f4 0x141b30a60
namespace ns_BSInputDevice_InputButton_scalar_deleting_dtor {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSFixedStringCS_dtor(FixedString* string);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

FixedString* BSInputDevice_InputButton_scalar_deleting_dtor(FixedString* string, uint32_t deleteFlags)
{
    BSFixedStringCS_dtor(string);
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, string, false);
    }
    return string;
}
}   // namespace ns_BSInputDevice_InputButton_scalar_deleting_dtor

// @f4 0x141b30ac0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSInputDevice {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSInputDevice(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSInputDevice

// @f4 0x141b30b10  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSFixedStringCS_BSInputDevice {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSFixedStringCS_BSInputDevice(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSFixedStringCS_BSInputDevice

// @f4 0x141b30bb0  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_BSFixedStringCS_uint {
uint64_t BSFixedStringCS_ctor_2(uint64_t, uint64_t);

void BSTScatterTableKernel_ConstructEntry_BSFixedStringCS_uint(uint64_t apEntry, uint64_t apNext, uint64_t aKey, uint64_t aValue)
{
    if (!(apEntry == 0)) {
        BSFixedStringCS_ctor_2(apEntry, aKey);
        const uint32_t value371 = *reinterpret_cast<const uint32_t*>(aValue);
        *reinterpret_cast<uint64_t*>(apEntry + 0x10) = apNext;
        *reinterpret_cast<uint32_t*>(apEntry + 0x8) = value371;
    }
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BSFixedStringCS_uint

// @f4 0x141b30c10  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSInputDevice_InputButton_BSInputDevice_2 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSInputDevice_InputButton_BSInputDevice_2(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSInputDevice_InputButton_BSInputDevice_2(TableEntry* apTable, uint32_t aHashValue, const uint32_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = aKey;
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSInputDevice_InputButton_BSInputDevice_2

// @f4 0x141b30c70  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSInputDevice_2 {
struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSInputDevice_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSInputDevice_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BSInputDevice_2

// @f4 0x141b30cd0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSInputDevice {
// One 24-byte slot of the table's bucket array, also used as the node of a
// collision chain.
struct TableBucket
{
    uint32_t key;       // 0x00
    uint32_t unk04;     // 0x04
    uint64_t value;     // 0x08
    TableBucket* next;  // 0x10
};

struct HashTable
{
    uint32_t unk00;        // 0x00
    uint32_t mask;         // 0x04
    uint64_t m_next;        // 0x08
    TableBucket* end;      // 0x10
    uint64_t unk18;        // 0x18
    TableBucket* buckets;  // 0x20
};

// Hashes a key into the table's bucket index space.
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

// Looks a key up in the hash table and reports its stored value.
bool BSTScatterTableBase_GetAtImpl_BSInputDevice(HashTable* table, const uint32_t* aKey, uint64_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);

    TableBucket* found = nullptr;
    if (table->buckets != nullptr)
    {
        TableBucket* bucket = &table->buckets[hash & (table->mask - 1)];
        if (bucket != nullptr && bucket->next != nullptr)
        {
            do
            {
                if (bucket->key == *aKey)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket != nullptr && bucket != table->end);
        }
    }

    bool any = found != nullptr;
    if (any)
        *aValue = found->value;
    return any;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSInputDevice

// @f4 0x141b30d60  bscore/BSTScatterTable.h:1133
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTableBase_GetAtImpl_BSFixedStringCS_uint(uint8_t* self, const uint64_t* keyPtr, uint32_t* outVal) {
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *keyPtr, 0);
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    uint8_t* found = nullptr;
    if (table != nullptr) {
        uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
        uint8_t* cur = table + static_cast<uint64_t>(hash & (cap - 1)) * 0x18;
        if (cur != nullptr && *reinterpret_cast<void* const*>(cur + 0x10) != nullptr) {
            uint64_t key = *keyPtr;
            do {
                if (*reinterpret_cast<const uint64_t*>(cur) == key) {
                    found = cur;
                    break;
                }
                cur = *reinterpret_cast<uint8_t* const*>(cur + 0x10);
            } while (cur != nullptr && cur != *reinterpret_cast<uint8_t* const*>(self + 0x10));
        }
    }
    bool ok = (found != nullptr);
    if (ok) {
        *outVal = *reinterpret_cast<const uint32_t*>(found + 8);
    }
    return ok;
}

// @f4 0x141b30e00  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSInputDevice {
// BSTScatterTableEntry<uint, BSInputDevice::InputButton*>: one slot of the hash table.
struct UintBSInputDevice_InputButtonEntry {
    uint32_t key;
    void* value;
    UintBSInputDevice_InputButtonEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSInputDevice::InputButton*: the counts of a hash table.
struct UintBSInputDevice_InputButtonEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSInputDevice_InputButtonEntry* GetNewEntry(UintBSInputDevice_InputButtonEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSInputDevice_InputButtonEntry* UintBSInputDevice_InputButtonEntryKernel::GetNewEntry(UintBSInputDevice_InputButtonEntry* apTable)
{
    UintBSInputDevice_InputButtonEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSInputDevice

// @f4 0x141b30e60  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSFixedStringCS_uint {
// BSTScatterTableEntry<BSFixedStringCS, uint>: one slot of the hash table.
struct BSFixedStringCSUintEntry {
    void* key;
    uint32_t value;
    BSFixedStringCSUintEntry* next;
};

// BSTScatterTableKernel for keys BSFixedStringCS and values uint: the counts of a hash table.
struct BSFixedStringCSUintEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringCSUintEntry* GetNewEntry(BSFixedStringCSUintEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringCSUintEntry* BSFixedStringCSUintEntryKernel::GetNewEntry(BSFixedStringCSUintEntry* apTable)
{
    BSFixedStringCSUintEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSFixedStringCS_uint

// @f4 0x141b30fa0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSInputDevice {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_BSInputDevice
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    Entry_BSTScatterTableBase_Rehash_BSInputDevice* next;
};

struct Table_BSTScatterTableBase_Rehash_BSInputDevice
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_BSInputDevice* entries;
};

void BSTScatterTableKernel_SetAt_BSInputDevice_InputButton_BSTScatterTableHeapAllocator(Table_BSTScatterTableBase_Rehash_BSInputDevice* table, Entry_BSTScatterTableBase_Rehash_BSInputDevice* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_BSInputDevice* source);

void BSTScatterTableBase_Rehash_BSInputDevice(Table_BSTScatterTableBase_Rehash_BSInputDevice* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_BSInputDevice* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_BSInputDevice* entries = (Entry_BSTScatterTableBase_Rehash_BSInputDevice*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_BSInputDevice), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_BSTScatterTableBase_Rehash_BSInputDevice* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_2(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_BSInputDevice_InputButton_BSTScatterTableHeapAllocator(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSInputDevice

// @f4 0x141b310b0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSFixedStringCS_uint {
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
void BSTScatterTableKernel_SetAt_BSInputDevice_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_BSFixedStringCS_uint(ScatterTable* table)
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
			BSTScatterTableKernel_SetAt_BSInputDevice_2(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSFixedStringCS_uint

// @f4 0x141b311e0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSInputDevice_InputButton_BSTScatterTableHeapAllocator {

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSInputDevice(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSInputDevice_InputButton_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSInputDevice(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BSInputDevice_InputButton_BSTScatterTableHeapAllocator

// @f4 0x141b31330  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSInputDevice_2 {
struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSFixedStringCS_uint(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSInputDevice_2(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSFixedStringCS_uint(table, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BSInputDevice_2

// @f4 0x141b31480  bscore/BSTScatterTable.h:1077
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSInputDevice_InputButton_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_BSInputDevice(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_uint_BSInputDevice_InputButton_BSTScatterTableHeapAllocator(HashMap* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BSInputDevice_InputButton_NoOpPreviousValueFunctor(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_BSInputDevice(map);
    }
}

// @f4 0x141b31510  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedStringCS_uint_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSInputDevice(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BSFixedStringCS_uint(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSFixedStringCS_uint_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSInputDevice(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BSFixedStringCS_uint(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedStringCS_uint_BSTScatterTableHeapAllocator
