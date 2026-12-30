// Functions of shared/misc/MiscStats in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include "MemoryManager.h"
#include "shared/ManagedObject.h"
#include "shared/Member8_Object.h"
#include "enums/BSCRC32.h"

// @f4 0x1401e10c0  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* MiscStats_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x1401e10e0  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool MiscStats_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::MiscStats_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x1401e1120  shared/misc/MiscStats.cpp:65
namespace ns_MiscStatManager_InitSDM {
extern unsigned char bMiscStatsInitialized;

void MiscStatManager_InitSDM()
{
    bMiscStatsInitialized = 1;
}
}   // namespace ns_MiscStatManager_InitSDM

// @f4 0x1401e11e0  shared/misc/MiscStats.cpp:98
namespace ns_MiscStatManager_SetVal {
extern unsigned char bMiscStatsInitialized;
extern unsigned __int64 MiscStatsA;
extern unsigned MiscStatsA_iSize;

// Sets the value of an existing misc statistic, returning the stored value.  // src: PDB 1.10.155
int MiscStatManager__SetVal(const BSFixedString* astrID, int aiVal)
{
    int foundValue = -1;

    if (bMiscStatsInitialized)
    {
        unsigned int count = MiscStatsA_iSize;
        unsigned int index = 0;

        if (count != 0)
        {
            char* pBuffer = reinterpret_cast<char*>(MiscStatsA);

            do
            {
                unsigned __int64 offset = 32ULL * index;
                if (*reinterpret_cast<void**>(&pBuffer[offset]) == astrID->pData)
                {
                    *reinterpret_cast<int*>(&pBuffer[offset + 0x10]) = aiVal;
                    pBuffer = reinterpret_cast<char*>(MiscStatsA);
                    count = MiscStatsA_iSize;
                    foundValue = *reinterpret_cast<int*>(&pBuffer[offset + 0x10]);
                    index = count;
                }
                ++index;
            } while (index < count);
        }
    }

    return foundValue;
}
}   // namespace ns_MiscStatManager_SetVal

// @f4 0x1401e1260  shared/misc/MiscStats.cpp:78
namespace ns_MiscStatManager_ModVal {
struct BSFixedString { uint64_t id; };

struct Slot
{
    uint64_t key;
    uint64_t pad08;
    uint32_t count;
    uint32_t pad14;
    uint64_t pad18;
};

extern bool bMiscStatsInitialized;
extern Slot* MiscStatsA;
extern uint32_t MiscStatsA_iSize;

void TESObjectREFR_Events_SendTrackedStatsEvent(BSFixedString* key, uint32_t count);

int MiscStatManager_ModVal(BSFixedString* astrID, int aiVal, bool abShouldSendStatUpdateEvent)
{
    int result = -1;
    if (bMiscStatsInitialized)
    {
        for (uint32_t i = 0; i < MiscStatsA_iSize; i++)
        {
            if (MiscStatsA[i].key == astrID->id)
            {
                MiscStatsA[i].count += aiVal;
                result = MiscStatsA[i].count;
                i = MiscStatsA_iSize;
                if (abShouldSendStatUpdateEvent && aiVal)
                    TESObjectREFR_Events_SendTrackedStatsEvent(astrID, result);
            }
        }
    }
    return result;
}
}   // namespace ns_MiscStatManager_ModVal

// @f4 0x1401e1320  shared/misc/MiscStats.cpp:128
namespace ns_MiscStatManager_Increment {
struct Object {
    uint64_t key;
    void* unk08;
    uint32_t counter;
    uint32_t unk14;
    uint64_t unk18;
};

extern uint8_t bMiscStatsInitialized;
extern Object* MiscStatsA;
extern uint32_t MiscStatsA_iSize;

void TESObjectREFR_Events_SendTrackedStatsEvent(uint64_t* key, int counter);

int MiscStatManager_Increment(uint64_t* astrID, bool abShouldSendStatUpdateEvent)
{
    int result = -1;
    if (bMiscStatsInitialized != 0) {
        for (uint32_t index = 0; index < MiscStatsA_iSize; ++index) {
            if (MiscStatsA[index].key == *astrID) {
                ++MiscStatsA[index].counter;
                result = MiscStatsA[index].counter;
                index = MiscStatsA_iSize;
                if (abShouldSendStatUpdateEvent)
                    TESObjectREFR_Events_SendTrackedStatsEvent(astrID, result);
            }
        }
    }
    return result;
}
}   // namespace ns_MiscStatManager_Increment

// @f4 0x1401e13e0  shared/misc/MiscStats.cpp:135
namespace ns_MiscStatManager_SendStatUpdateEvent {
class MiscStatManager
{
public:
    static void SendStatUpdateEvent(BSFixedString const& astrID);
};

struct MiscStatEntry
{
    BSFixedString id;
    uint8_t pad08[0x8];
    int istatValue;
    uint8_t pad14[0xC];
};

extern bool bMiscStatsInitialized;
extern uint32_t MiscStatsA_iSize;
extern MiscStatEntry* MiscStatsA;

extern "C" void TESObjectREFR_Events_SendTrackedStatsEvent(BSFixedString const& astrID, int istatValue);

// src: PC_PDB_2019 0x1401e13e0
void MiscStatManager::SendStatUpdateEvent(BSFixedString const& astrID)
{
    bool found = false;
    if (!bMiscStatsInitialized)
        return;

    uint32_t count = MiscStatsA_iSize;
    uint32_t index = 0;
    if (!count)
        return;

    MiscStatEntry* entry = MiscStatsA;
    int istatValue;
    do {
        if (found)
            break;
        void* id = astrID.pData;
        istatValue = entry->istatValue;
        found = entry->id.pData == id;
        ++index;
        entry = (MiscStatEntry*)((uint8_t*)entry + 0x20);
    } while (index < count);

    if (!found)
        return;

    TESObjectREFR_Events_SendTrackedStatsEvent(astrID, istatValue);
}
}   // namespace ns_MiscStatManager_SendStatUpdateEvent

// @f4 0x1401e1440  shared/misc/MiscStats.cpp:142
namespace ns_MiscStatManager_QueryStat {
// One misc stat.  src: reasoned name
struct MiscStat
{
    BSFixedString m_id;   // 0x00
    char pad008[8];
    int m_value;          // 0x10
    char pad014[0xc];
};

// Whether the stats were initialized.  src: PC_PDB_2019 (bMiscStatsInitialized)
extern "C" bool bMiscStatsInitialized;

// The stat array's block.  src: PC_PDB_2019 (MiscStatsA)
extern "C" MiscStat* MiscStatsA;

// The stat count.  src: reasoned name
extern "C" unsigned int MiscStatsA_iSize;

// The misc stat manager.  src: PC_PDB_2019
class MiscStatManager
{
public:
    static bool QueryStat(BSFixedString const& astrID, int& val);
};

// Looks the stat up and copies its value out.
// src: PC_PDB_2019 0x1401e1440
bool MiscStatManager::QueryStat(BSFixedString const& astrID, int& val)
{
    bool found = false;
    if (bMiscStatsInitialized)
    {
        for (unsigned int i = 0; i < MiscStatsA_iSize; ++i)
        {
            if (found)
                break;
            int v = MiscStatsA[i].m_value;
            found = (MiscStatsA[i].m_id.pData == astrID.pData);
            val = v;
        }
    }
    return found;
}
}   // namespace ns_MiscStatManager_QueryStat

// @f4 0x1401e14a0  shared/misc/MiscStats.cpp:114
namespace ns_MiscStatManager_AddStat {
void AddStatPriv(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned char, unsigned char);

void MiscStatManager_AddStat(unsigned __int64 aeType, unsigned __int64 astrID, unsigned __int64 apDisplayName, unsigned __int64 aiInitial, bool abShowIfZero)
{
	AddStatPriv(aeType, astrID, apDisplayName, aiInitial, (unsigned char)((unsigned char)abShowIfZero), 0);
}
}   // namespace ns_MiscStatManager_AddStat

// @f4 0x1401e14d0  shared/misc/MiscStats.cpp:119
namespace ns_MiscStatManager_SetStat {
void AddStatPriv(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned char, unsigned char);

void MiscStatManager_SetStat(unsigned __int64 aeType, unsigned __int64 astrID, unsigned __int64 apDisplayName, unsigned __int64 aiValue, bool abShowIfZero)
{
	AddStatPriv(aeType, astrID, apDisplayName, aiValue, (unsigned char)((unsigned char)abShowIfZero), 1);
}
}   // namespace ns_MiscStatManager_SetStat

// @f4 0x1401e1500  shared/misc/MiscStats.cpp:172
namespace ns_MiscStatManager_VisitStats {
// src: PC_PDB_2019 0x1401e1500
// MiscStatManager::VisitStats -- walk the global misc-stat array and forward
// each entry to the visitor until it stops.

namespace MiscStatManager
{
    struct BSFixedString { void* data; };
    struct IMiscStatVisitor {
        virtual int Visit(BSFixedString const&, BSFixedString const&, unsigned int, int, bool) = 0;
    };
    void VisitStats(IMiscStatVisitor& arVisitor);
}

struct MiscStatEntry
{
    MiscStatManager::BSFixedString name;        // +0
    MiscStatManager::BSFixedString displayName; // +8
    int value;                                  // +0x10
    unsigned int type;                          // +0x14
    bool flag;                                  // +0x18
    unsigned char pad[7];
};

extern "C" {
    extern MiscStatEntry* MiscStatsA;
    extern unsigned int MiscStatsA_iSize;
}

void MiscStatManager::VisitStats(IMiscStatVisitor& arVisitor)
{
    unsigned int count = MiscStatsA_iSize;
    MiscStatEntry* base = MiscStatsA;
    MiscStatEntry* p = (count == 0) ? 0 : base;
    MiscStatEntry* end = count ? base + count : 0;
    if (p == end) return;
    char* cur = (char*)&p->value;
    do
    {
        MiscStatEntry& e = *(MiscStatEntry*)(cur - 0x10);
        if (arVisitor.Visit(e.name, e.displayName, e.type, e.value, e.flag) != 1) break;
        cur += 0x20;
    } while ((char*)(cur - 0x10) != (char*)end);
}
}   // namespace ns_MiscStatManager_VisitStats

// @f4 0x1401e1590  shared/misc/MiscStats.cpp:178
struct Local8;
struct FindStatByCRC;

struct Local8
{
	unsigned int u0;
	char pad04[0x4];
};

struct FindStatByCRC
{
	char pad00[0x8];
	Member8_Object k8;
	unsigned int uiTargetCRC;
};

unsigned __int64 BSFixedString_QString(unsigned __int64);
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, unsigned __int64, unsigned int, unsigned int);
void BSFixedString_operator_assign(void*, unsigned __int64);

unsigned int MiscStatManager_FindStatByCRC_Visit(FindStatByCRC* apThis, unsigned __int64 auiArg1)
{
	Local8 kLocal8;
	kLocal8.u0 = 0;
	unsigned __int64 string = BSFixedString_QString(auiArg1);
	BSCRC32_GenerateCRC_char_ForceCaseMode(&kLocal8, string, BSCRC32::FORCE_CASE_NONE, 0);
	if (kLocal8.u0 == apThis->uiTargetCRC)
	{
	BSFixedString_operator_assign(&apThis->k8, auiArg1);
	return 0;
	}
	return 1;
}

// @f4 0x1401e1600  shared/misc/MiscStats.cpp:191
namespace ns_MiscStatManager_GetValue {
// One entry of the global table.  src: reasoned name
struct Entry
{
    void* m_p0;          // 0x00
    char pad008[8];
    int m_i10;           // 0x10
    char pad014[0x0c];
};

// The entry array's block.  src: reasoned name
extern "C" Entry* MiscStatsA;

// The number of live entries.  src: reasoned name
extern "C" unsigned int MiscStatsA_iSize;

// The object being looked up.  src: reasoned name
struct BSFixedString
{
    void* m_p0;   // 0x00
};

// Finds the entry whose pointer matches and copies its value out.
// src: reasoned name
bool MiscStatManager_GetValue(BSFixedString* astrID, int* arVal)
{
    bool found = false;
    for (unsigned int i = 0; i < MiscStatsA_iSize; ++i)
    {
        if (found)
            break;

        found = (MiscStatsA[i].m_p0 == astrID->m_p0);
        if (found)
            *arVal = MiscStatsA[i].m_i10;
    }
    return found;
}
}   // namespace ns_MiscStatManager_GetValue

// @f4 0x1401e1650  shared/misc/MiscStats.cpp:203
namespace ns_MiscStatManager_GetNumberOfStats {
extern "C" int MiscStatsA_iSize;

// src: reasoned - reads a global dword
int MiscStatManager_GetNumberOfStats()
{
    return MiscStatsA_iSize;
}
}   // namespace ns_MiscStatManager_GetNumberOfStats

// @f4 0x1401e1840  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MiscStats_lambda_0bbe06c3_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool MiscStats_lambda_0bbe06c3_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_MiscStats_lambda_0bbe06c3_operator_call

// @f4 0x1401e18c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MiscStats_lambda_912f32ba_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool MiscStats_lambda_912f32ba_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_MiscStats_lambda_912f32ba_operator_call

// @f4 0x1401e1950  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MiscStats_lambda_548ada1b_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MiscStats_lambda_548ada1b_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_MiscStats_lambda_548ada1b_operator_call

// @f4 0x1401e19a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MiscStats_lambda_548ada1b_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MiscStats_lambda_548ada1b_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_MiscStats_lambda_548ada1b_helper_func_cdecl

// @f4 0x1401e1a20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MiscStats_lambda_6e3368fc_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool MiscStats_lambda_6e3368fc_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_MiscStats_lambda_6e3368fc_operator_call

// @f4 0x1401e1a40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MiscStats_lambda_6e3368fc_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool MiscStats_lambda_6e3368fc_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_MiscStats_lambda_6e3368fc_helper_func_cdecl

// @f4 0x1401e1a70  bscore/BSTArray.inl:1352
namespace ns_BSTArray_MiscStat_BSTArrayHeapAllocator_ConstructItems_MiscStat {
class BSFixedString;
extern void BSFixedString_ctor_2(BSFixedString* destination, const BSFixedString& source) throw();

class BSFixedString {
public:
    BSFixedString(const BSFixedString& other) { BSFixedString_ctor_2(this, other); }
private:
    const char* data;
};

namespace {
struct MiscStat {
    BSFixedString name;
    BSFixedString displayName;
    int value;
    unsigned index;
    unsigned char flags;
};
}

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<class T, class Allocator>
template<class P>
// src: PC_PDB_2019 0x1401e1a70
void BSTArray<T, Allocator>::ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0) {
    T* next = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) T(aP0);
}

template void BSTArray<MiscStat, BSTArrayHeapAllocator>::ConstructItems<const MiscStat&>(
    unsigned, unsigned, const MiscStat&);
}   // namespace ns_BSTArray_MiscStat_BSTArrayHeapAllocator_ConstructItems_MiscStat

// @f4 0x1401e1ae0  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_MiscStat {
struct IMiscStatVisitor {
    virtual int Visit(void* a, void* b, uint32_t c, uint32_t d, uint8_t e);
};

struct Entry {
    uint64_t first;
    uint64_t second;
    uint32_t d;
    uint32_t c;
    uint8_t e;
};

struct EntryArray {
    Entry* entries;
    uint32_t pad8;
    uint32_t padc;
    uint32_t count;
};

int BSTArray_ForEach_MiscStat(EntryArray* arr, IMiscStatVisitor** functor)
{
    Entry* end = nullptr;
    Entry* it = nullptr;
    if (arr->count != 0) {
        it = arr->entries;
        end = it + arr->count;
    }
    int result = 1;
    while (it != end) {
        result = (*functor)->Visit(&it->first, &it->second, it->c, it->d, it->e);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_MiscStat

// @f4 0x1401e1b70  bscore/BSTArray.inl:43
namespace ns_BSTArray_MiscStat_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_MiscStat_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_MiscStat_BSTArrayHeapAllocator_ctor

// @f4 0x1401e1bc0
namespace ns_MiscStat_ctor_MiscStats {
struct BSFixedString;

void BSFixedString_ctor_2(BSFixedString* string, const BSFixedString* other) throw();

// Interned engine string.
struct BSFixedString
{
    const char* data;

    BSFixedString(const BSFixedString& other) { BSFixedString_ctor_2(this, &other); }
};

// Two names with two values and a flag.
struct NamedEntry
{
    BSFixedString first;   // 0x00
    BSFixedString second;  // 0x08
    uint32_t valueA;       // 0x10
    uint32_t valueB;       // 0x14
    bool flag;             // 0x18

    NamedEntry* MiscStat_ctor_MiscStats(const NamedEntry& other);
};

// Copy constructor.
NamedEntry* NamedEntry::MiscStat_ctor_MiscStats(const NamedEntry& other)
{
    this->NamedEntry::NamedEntry(other);
    return this;
}
}   // namespace ns_MiscStat_ctor_MiscStats

// @f4 0x1401e1c10
namespace ns_MiscStat_ctor_MiscStats_2 {
// MiscStat_ctor_MiscStats_2: runs BSFixedString_ctor on itself and BSFixedString_ctor on its part at +0x08; returns itself.
// src: reasoned (name unknown)
struct BSFixedString {
    uint64_t pData;  // 00

    void BSFixedString_ctor();
};

struct MiscStat {
    uint64_t strID;  // 00
    BSFixedString part;  // 08

    void BSFixedString_ctor();
    MiscStat* MiscStat_ctor_MiscStats_2();
};

MiscStat* MiscStat::MiscStat_ctor_MiscStats_2()
{
    BSFixedString_ctor();
    part.BSFixedString_ctor();
    return this;
}
}   // namespace ns_MiscStat_ctor_MiscStats_2

// @f4 0x1401e1c30  bscore/BSTArray.inl:155
namespace ns_BSTArray_MiscStat_BSTArrayHeapAllocator_dtor {
void BSFixedString_dtor(uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);
void BSTArrayBase_dtor(uint64_t);
void BSTArrayHeapAllocator_dtor(uint64_t);

void BSTArray_MiscStat_BSTArrayHeapAllocator_dtor(int64_t *self)

{
  int64_t value1;
  uint64_t value2;

  value1 = *self;
  if (value1 != 0) {
    if (*(uint32_t *)(self + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(self + 2);
      do {
        BSFixedString_dtor((uint64_t)(value1 + 8));
        BSFixedString_dtor((uint64_t)(value1));
        value1 = value1 + 0x20;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    BSTArrayHeapAllocator_Deallocate((uint64_t)(self));
    *(uint32_t *)(self + 2) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(self + 2));
  BSTArrayHeapAllocator_dtor((uint64_t)(self));
  return;
}
}   // namespace ns_BSTArray_MiscStat_BSTArrayHeapAllocator_dtor

// @f4 0x1401e1cc0
namespace ns_MiscStat_dtor {
struct MiscStat {
    uint8_t pad0[0x8];
    uintptr_t vtable;
};

void BSFixedString_dtor(MiscStat* obj);

void MiscStat_dtor(MiscStat* obj)
{
    BSFixedString_dtor(reinterpret_cast<MiscStat*>(reinterpret_cast<uintptr_t>(obj) + 8));
    BSFixedString_dtor(obj);
}
}   // namespace ns_MiscStat_dtor

// @f4 0x1401e1d20  shared/misc/MiscStats.cpp:159
namespace ns_MiscStatManager_IMiscStatVisitorWrapper_operator_call {
struct Arg1;
struct Object;
class IMiscStatVisitor;

struct Member8_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x8];
	Member8_Arg1 k8;
	unsigned int u10;
	unsigned int u14;
	unsigned char u18;
};

struct Object
{
	IMiscStatVisitor* p0;
};

class IMiscStatVisitor
{

public:
	virtual void Visit(Arg1*, void*, unsigned int, unsigned int, unsigned char);
};

void MiscStatManager_IMiscStatVisitorWrapper_operator_call(Object* apThis, Arg1* arMiscStat)
{
	unsigned int u102 = arMiscStat->u10;
	apThis->p0->Visit(arMiscStat, &arMiscStat->k8, arMiscStat->u14, u102, (unsigned char)arMiscStat->u18);
}
}   // namespace ns_MiscStatManager_IMiscStatVisitorWrapper_operator_call

// @f4 0x1401e1d50
namespace ns_MiscStat_scalar_deleting_dtor {
class BSFixedString
{
public:
	~BSFixedString();

	void* data;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

// A pair of interned strings.
struct MiscStat
{
	BSFixedString strID;   // 00
	BSFixedString strDisplayName;  // 08

	MiscStat* MiscStat_scalar_deleting_dtor(unsigned int a_flags);
};

// The pair's deleting destructor: both strings are released (the second first), and with bit 0 of the flags the
// object goes back to the game's memory manager, set up first if needed.
MiscStat* MiscStat::MiscStat_scalar_deleting_dtor(unsigned int a_flags)
{
	strDisplayName.~BSFixedString();
	strID.~BSFixedString();
	if (a_flags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(this, false);
	}
	return this;
}
}   // namespace ns_MiscStat_scalar_deleting_dtor

// @f4 0x1401e1dc0  bscore/BSTArray.inl:584
namespace ns_BSTArray_MiscStat_BSTArrayHeapAllocator_Add {
extern const unsigned char BSTArrayBase_IAllocatorFunctor_vftable[];  // BSTArrayBase::IAllocatorFunctor vftable  // src: PDB 1.10.155
extern const unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];  // BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> vftable  // src: PDB 1.10.155

// BSFixedString copy constructor  // src: PDB 1.10.155
void BSFixedString_ctor_2(BSFixedString* destination, const BSFixedString* source);

// An entry of the misc stats table.  // src: PDB 1.10.155
struct MiscStat {  // src: PDB 1.10.155
    BSFixedString strID;
    BSFixedString strDisplayName;
    int iValue;
    int eType;
    bool bShowIfZero;
};

// BSTArray<MiscStat, BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct MiscStatArray {
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

// Allocation functor for the heap-backed array.  // src: PDB 1.10.155
struct HeapAllocatorFunctor {
    const unsigned char* vftable;
    MiscStatArray* allocator;

    HeapAllocatorFunctor(MiscStatArray* a)
        : vftable(BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable), allocator(a) {}
};

// BSTArray<`anonymous namespace'::MiscStat,BSTArrayHeapAllocator>::Add  // src: PDB 1.10.155
uint32_t BSTArray_MiscStat_BSTArrayHeapAllocator_Add(MiscStatArray* aArray, const MiscStat* aValue)
{
    HeapAllocatorFunctor functor(aArray);
    uint32_t capacity = aArray->allocator.capacity;
    uint32_t index = aArray->base.AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor),
        capacity, 0x20);
    functor.vftable = BSTArrayBase_IAllocatorFunctor_vftable;

    if (index != 0xFFFFFFFF) {
        MiscStat* slot = static_cast<MiscStat*>(aArray->allocator.data) + index;
        if (slot != nullptr) {
            BSFixedString_ctor_2(&slot->strID, &aValue->strID);
            BSFixedString_ctor_2(&slot->strDisplayName, &aValue->strDisplayName);
            slot->iValue = aValue->iValue;
            slot->eType = aValue->eType;
            slot->bShowIfZero = aValue->bShowIfZero;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_MiscStat_BSTArrayHeapAllocator_Add

// @f4 0x1401e1e80  bscore/BSTArray.inl:731
namespace ns_BSTArray_MiscStat_BSTArrayHeapAllocator_AddUninitialized {
struct Anonymous_namespace_MiscStat;  // `anonymous_namespace'::MiscStat

// BSTArray<`anonymous_namespace'::MiscStat, BSTArrayHeapAllocator>
struct Anonymous_namespace_MiscStatArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Anonymous_namespace_MiscStatArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(`anonymous_namespace'::MiscStat) */);
}
}   // namespace ns_BSTArray_MiscStat_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1401e1ec0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_MiscStat_BSTArrayHeapAllocator_Clear {
void BSFixedString_dtor(uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);

void BSTArray_MiscStat_BSTArrayHeapAllocator_Clear(int64_t *self,char abFreeMemory)

{
  int64_t value1;
  uint64_t value2;

  value1 = *self;
  if (value1 != 0) {
    if (*(uint32_t *)(self + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(self + 2);
      do {
        BSFixedString_dtor((uint64_t)(value1 + 8));
        BSFixedString_dtor((uint64_t)(value1));
        value1 = value1 + 0x20;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    if (abFreeMemory != '\0') {
      BSTArrayHeapAllocator_Deallocate((uint64_t)(self));
    }
    *(uint32_t *)(self + 2) = 0;
  }
  return;
}
}   // namespace ns_BSTArray_MiscStat_BSTArrayHeapAllocator_Clear

// @f4 0x1401e1f40  bscore/BSTArray.inl:1452
namespace ns_BSTArray_MiscStat_BSTArrayHeapAllocator_DestructItems {
class BSFixedString
{
public:
    ~BSFixedString() throw();
    const char* data;
};

struct Entry
{
    BSFixedString first;        // 0x00
    BSFixedString second;       // 0x08
    uint64_t pad10[2];
};

struct EntryArray
{
    Entry* data;
};

// Destroys count entries starting at index start.
void BSTArray_MiscStat_BSTArrayHeapAllocator_DestructItems(EntryArray* array, uint32_t aiStartIndex, uint32_t aiCount)
{
    Entry* entries = &array->data[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i)
        entries[i].~Entry();
}
}   // namespace ns_BSTArray_MiscStat_BSTArrayHeapAllocator_DestructItems

// @f4 0x1429b2e00  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MiscStats {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MiscStats;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MiscStats(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MiscStats);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MiscStats

// @f4 0x1429b2e10  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MiscStats {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MiscStats;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MiscStats(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MiscStats);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MiscStats

// @f4 0x1429b2e20  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_MiscStats[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_MiscStats()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_MiscStats, 0);
}

// @f4 0x1429b2e30  shared/misc/MiscStats.cpp:27
namespace ns_init_MiscStatsA {
extern unsigned char MiscStatsA[];
extern unsigned char MiscStatsA_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_MiscStatsA();

void init_MiscStatsA()
{
    BSTArrayHeapAllocator_ctor(MiscStatsA);
    BSTArrayBase_ctor(MiscStatsA_iSize);
    atexit_atonexit(atexit_MiscStatsA);
}
}   // namespace ns_init_MiscStatsA

// @f4 0x1429b2e60  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_MiscStats {
extern float fHk2BSScaleSC_MiscStats;
extern float fBS2HkScaleSC_MiscStats;

float init_bhkConvert_fBS2HkScaleSC_MiscStats()
{
    fBS2HkScaleSC_MiscStats = 1.0f / fHk2BSScaleSC_MiscStats;
    return 1.0f / fHk2BSScaleSC_MiscStats;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_MiscStats

// @f4 0x1429b2e80  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_MiscStats {
extern "C" float fBS2HkScaleSC_MiscStats;
extern "C" float vBS2HkScaleSC_MiscStats;
extern "C" float vBS2HkScaleSC_m128_f32_1_MiscStats;
extern "C" float vBS2HkScaleSC_m128_f32_2_MiscStats;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_MiscStats()
{
    float v = fBS2HkScaleSC_MiscStats;
    vBS2HkScaleSC_MiscStats = v;
    vBS2HkScaleSC_m128_f32_1_MiscStats = v;
    vBS2HkScaleSC_m128_f32_2_MiscStats = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_MiscStats

// @f4 0x1429b2eb0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_MiscStats {
extern "C" float fHk2BSScaleSC_MiscStats;
extern "C" float vHk2BSScaleSC_MiscStats;
extern "C" float vHk2BSScaleSC_m128_f32_1_MiscStats;
extern "C" float vHk2BSScaleSC_m128_f32_2_MiscStats;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_MiscStats()
{
    float v = fHk2BSScaleSC_MiscStats;
    vHk2BSScaleSC_MiscStats = v;
    vHk2BSScaleSC_m128_f32_1_MiscStats = v;
    vHk2BSScaleSC_m128_f32_2_MiscStats = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_MiscStats

// @f4 0x142b5af70
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MiscStats {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MiscStats()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MiscStats

// @f4 0x142b5af80
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MiscStats {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MiscStats()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MiscStats

// @f4 0x142b5af90
namespace ns_atexit_MiscStatsA {
extern int MiscStatsA_iSize;
extern void* MiscStatsA;
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);
void BSFixedString_dtor(void*);

void atexit_MiscStatsA()
{
    void* value6 = MiscStatsA;
    if (MiscStatsA != 0)
    {
        void* value5 = MiscStatsA;
        if (MiscStatsA_iSize != 0)
        {
            void* value = MiscStatsA;
            int value2 = MiscStatsA_iSize;
            void* cur = value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                BSFixedString_dtor((uint8_t*)cur + 8);
                BSFixedString_dtor(cur);
                cur = (uint8_t*)cur + 0x20;
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value5 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(&MiscStatsA);
        MiscStatsA_iSize = 0;
        value6 = value5;
    }
    BSTArrayBase_dtor(&MiscStatsA_iSize);
    BSTArrayHeapAllocator_dtor(&MiscStatsA);
}
}   // namespace ns_atexit_MiscStatsA
