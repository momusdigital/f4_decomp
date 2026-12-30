// Functions of shared/ai/BGSAIWorldLocation in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <windows.h>
#include <atomic>
#include <emmintrin.h>
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include <new>
#include <stdlib.h>
#include "BSTArray.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <float.h>
#include "shared/BGSSaveLoadBuffer.h"
#include "shared/EntryNode.h"
#include "shared/FactoryCreator.h"
#include "shared/FactoryMapEntry.h"
#include "shared/HandleOwner.h"
#include "shared/IBSTCreator.h"
#include "shared/ManagedObject.h"
#include "shared/RbNode.h"
#include "shared/RbTree.h"
#include "shared/RefCountedBlock.h"
#include "shared/StreamRequest.h"
#include "shared/StreamRequestKey.h"
#include "shared/TreeNode.h"
#include "BSFixedString.h"
#include "TESObjectREFR.h"
#include "BSTSingletonImplicit.h"
#include "shared/RefPtr.h"
#include "MemoryManager.h"
#include "shared/HashEntry.h"
#include "shared/IAIWorldLocation.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/BGSSaveFormBuffer.h"
#include "types/BGSWorldLocation.h"

// @f4 0x140001060  shared/ai/BGSAIWorldLocation.cpp:31
namespace ns_BGSAIWorldLocation_dtor {
// The class vftable: IAIWorldLocation's virtual table.
extern void* const IAIWorldLocation_vftable[];

struct IAIWorldLocation
{
    void* vfptr;
};

// Sets the object's vftable to the IAIWorldLocation one.
void BGSAIWorldLocation_dtor(IAIWorldLocation* self)
{
    self->vfptr = (void*)IAIWorldLocation_vftable;
}
}   // namespace ns_BGSAIWorldLocation_dtor

// @f4 0x140001080  shared/ai/BGSAIWorldLocation.cpp:34
namespace ns_BGSAIWorldLocation_RecycleChildren {
// BGSAIWorldLocation is a small interface wrapper; only the target member is needed here.
class BGSAIWorldLocation
{
public:
    virtual void RecycleChildren() const;
};

// src: PC_PDB_2019 0x140001080
void BGSAIWorldLocation::RecycleChildren() const
{
}
}   // namespace ns_BGSAIWorldLocation_RecycleChildren

// @f4 0x140001090  shared/ai/BGSAIWorldLocation.cpp:40
namespace ns_BGSAIWorldLocation_IsInSameSpaceAs {
class BGSAIWorldLocation;

// World reference reached through the location getters; only the flag bit at
// offset 0x40 is inspected by this comparison.
struct WorldRef
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t  flags40;
};

void* TESObjectREFR_GetWorldSpace(const BGSAIWorldLocation* location);

class BGSAIWorldLocation
{
public:
    virtual void Unk000();
    virtual void Clone();
    virtual void RecycleChildren();
    virtual void Unk018();
    virtual void GetRefDistanceSqFrom();
    virtual void IsRefAt();
    virtual void GetOrientation();
    virtual void GetLocationCoord();
    virtual WorldRef* GetWorldRef();
    virtual void* GetWorldArea();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    WorldRef* worldRefB8;

    bool IsInSameSpaceAs(BGSAIWorldLocation* other);
};

// src: RTTI, BGSAIWorldLocation virtual function slot 3 (comparison of two
// world locations through their world references).
bool BGSAIWorldLocation::IsInSameSpaceAs(BGSAIWorldLocation* apThatRef)
{
    WorldRef* mine = GetWorldRef();
    if (mine != nullptr && (mine->flags40 & 1) == 0)
        mine = nullptr;

    WorldRef* theirs = apThatRef->worldRefB8;
    if (theirs != nullptr && (theirs->flags40 & 1) == 0)
        theirs = nullptr;

    if (theirs != nullptr || mine != nullptr)
        return theirs == mine ? true : false;

    return TESObjectREFR_GetWorldSpace(apThatRef) == GetWorldArea() ? true : false;
}
}   // namespace ns_BGSAIWorldLocation_IsInSameSpaceAs

// @f4 0x140001110  shared/ai/BGSAIWorldLocation.cpp:78
// Returns a fixed byte-sized constant.
unsigned char BGSAIWorldLocation_IsSpherical() { return 1; }

// @f4 0x140001120  shared/ai/BGSAIWorldLocation.cpp:72
// The engine-wide value the accessor copies out.
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

// Copies the current location id into the caller's slot and hands the slot back.  src: RTTI
// (class key, BGSAIWorldLocation virtual function slot 18)
uint32_t& BGSAIWorldLocation_GetAsRef(void* location, uint32_t& id)
{
    id = BSUntypedPointerHandle_21_5_hNull;
    return id;
}

// @f4 0x140001140  shared/ai/BGSAIWorldLocation.cpp:84
// Interface with two lookups that report whether the object found a location.
struct LocationProvider
{
    virtual void* unk00();
    virtual void* unk08();
    virtual void* unk10();
    virtual void* unk18();
    virtual void* unk20();
    virtual void* unk28();
    virtual void* unk30();
    virtual void* unk38();
    virtual void* GetOwner();   // +0x40
    virtual void* GetCell();    // +0x48
};

// True when either lookup finds a location.
bool BGSAIWorldLocation_IsValid(LocationProvider* self)
{
    if (self->GetCell() || self->GetOwner())
        return true;
    return false;
}

// @f4 0x140001180  shared/ai/BGSAIWorldLocation.cpp:90
namespace ns_BGSAIWorldLocation_GetOuterBoundRadius {
struct IAIWorldLocation {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
};


void BGSAIWorldLocation_GetOuterBoundRadius(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((IAIWorldLocation*)((__int64)(self)))->s11();
    return;
}
}   // namespace ns_BGSAIWorldLocation_GetOuterBoundRadius

// @f4 0x140001190  shared/ai/BGSAIWorldLocation.cpp:96
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool BGSAIWorldLocation_IsAirborne()
{
    return false;
}

// @f4 0x1400011a0  shared/ai/BGSAIWorldLocation.cpp:102
namespace ns_BGSAIWorldLocation_GetHeight {
struct IAIWorldLocation {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
};


void BGSAIWorldLocation_GetHeight(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((IAIWorldLocation*)((__int64)(self)))->s11();
    return;
}
}   // namespace ns_BGSAIWorldLocation_GetHeight

// @f4 0x1400011b0  shared/ai/BGSAIWorldLocation.cpp:110
namespace ns_BGSAIWorldLocation_SaveLocation {
// src: PC_PDB_2019 0x1400011b0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and parameter names, slots, bases, layouts, the save helpers' layering)

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, the SaveData overload used here and
// SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any other size to
// SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do (SaveData for
// bool 0x140006c00; SaveSimpleData<bool> 0x140002410)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const bool* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(bool))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(bool), aiUnusuedMetaDataArg);
    }
    void SaveString(const char* apString, unsigned int aiUnusuedMetaDataArg);

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (base)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

// src: PDB 1.10.155 (the virtual destructor, slots 1 to 22, QType and SaveGame in slots 23 and 24)
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
    virtual void unknownVirtual008();
    virtual void RecycleChildren();
    virtual void IsInSameSpaceAs();
    virtual void GetRefDistanceSqFrom();
    virtual void IsRefAt();
    virtual void GetOrientation();
    virtual void GetLocationCoord();
    virtual void GetParentCell();
    virtual void GetWorldSpace();
    virtual void GetOuterBoundRadius();
    virtual void GetRadius();
    virtual void IsMobile();
    virtual void GetPathingShouldOrientAtEnd();
    virtual void GetPreferSoftPathing();
    virtual void GetPathingOrientAtEndTolerance();
    virtual void GetWorldLocation();
    virtual void IsSpherical();
    virtual void GetAsRef();
    virtual void IsValid();
    virtual void IsAirborne();
    virtual void GetHeight();
    virtual void SetRadius();
    virtual const BSFixedString& QType() const = 0;
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const = 0;
};

// src: PDB 1.10.155 (base, the static SaveLocation)
class BGSAIWorldLocation : public IAIWorldLocation
{
public:
    static void SaveLocation(const IAIWorldLocation* apLocation, BGSSaveFormBuffer* apSaveGameBuffer);
};

// Saves whether there is a location and, when there is, its type's name and then the location itself. The metadata
// argument is unused by these writes and the game's code shows no value for it: written 0.
void BGSAIWorldLocation::SaveLocation(const IAIWorldLocation* apLocation, BGSSaveFormBuffer* apSaveGameBuffer)
{
    bool bhasLocation = apLocation != 0;
    apSaveGameBuffer->SaveData(&bhasLocation, sizeof(bhasLocation), 0);
    if (bhasLocation)
    {
        apSaveGameBuffer->SaveString(apLocation->QType().QString(), 0);
        apLocation->SaveGame(apSaveGameBuffer);
    }
}
}   // namespace ns_BGSAIWorldLocation_SaveLocation

// @f4 0x140001250  shared/ai/BGSAIWorldLocation.cpp:122
namespace ns_BGSAIWorldLocation_LoadLocation {
// BGSAIWorldLocation::LoadLocation: reads the saved location's factory name,
// creates the location through the IAIWorldLocation factory and lets it load itself.

// src: PC_PDB_2019 (BSFixedString, reduced)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    bool operator==(const BSFixedString& rhs) const { return data == rhs.data; }

    const char* data;
};

// src: PC_PDB_2019 (BSCRC32)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& result, unsigned __int64 data, unsigned int seed);
}


// BGSLoadGameBuffer::LoadString (src: PC_PDB_2019)
void BGSLoadGameBuffer_LoadStringA_BSFixedString(BGSLoadGameBuffer* apBuffer, BSFixedString& arString);


class TESWorldSpace;

// src: PC_PDB_2019 (IAIWorldLocation; slot names from the BGSAIWorldLocationRefRadius vtable)
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();                                         // 00
    virtual IAIWorldLocation* Clone() const = 0;                         // 01
    virtual void RecycleChildren() const = 0;                            // 02
    virtual void IsInSameSpaceAs() = 0;                                           // 03
    virtual void GetRefDistanceSqFrom() = 0;                                           // 04
    virtual bool IsRefAt(TESObjectREFR* apRef) const = 0;                // 05
    virtual void GetOrientation() = 0;                                           // 06
    virtual void GetLocationCoord() = 0;                                           // 07
    virtual void GetParentCell() = 0;                                           // 08
    virtual TESWorldSpace* GetWorldSpace() const = 0;                    // 09
    virtual float GetOuterBoundRadius() const = 0;                       // 0a
    virtual void GetRadius() = 0;                                           // 0b
    virtual bool IsMobile() const = 0;                                   // 0c
    virtual bool GetPathingShouldOrientAtEnd() const = 0;                // 0d
    virtual void GetPreferSoftPathing() = 0;                                           // 0e
    virtual void GetPathingOrientAtEndTolerance() = 0;                                           // 0f
    virtual bool GetWorldLocation(BGSWorldLocation& arLocation) const = 0;   // 10
    virtual void IsSpherical() = 0;                                           // 11
    virtual void GetAsRef() = 0;                                           // 12
    virtual bool IsValid() const = 0;                                    // 13
    virtual void IsAirborne() = 0;                                           // 14
    virtual float GetHeight() const = 0;                                 // 15
    virtual void SetRadius();                                               // 16
    virtual void QType() = 0;                                           // 17
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const = 0;    // 18
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer) = 0;      // 19
};

// src: PC_PDB_2019 (BSTScatterTableEntry<BSFixedString, const IBSTCreator<T>*>)
template <class T>
struct CreatorMapEntry
{
    BSFixedString key;                  // 00
    const IBSTCreator<T>* value;        // 08
    CreatorMapEntry* next;              // 10
};


// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<BSFixedString, const IBSTCreator<T>*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef CreatorMapEntry<IAIWorldLocation> Entry;

    Entry* Find(const Key& akKey) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, (unsigned __int64)akKey.data, 0);
        if (!pEntries)
            return 0;
        Entry* pEntry = &pEntries[hash & (uiCapacity - 1)];
        if (!pEntry || !pEntry->next)
            return 0;
        Entry* pResult = 0;
        do {
            if (pEntry->key == akKey) {
                pResult = pEntry;
                break;
            }
            pEntry = pEntry->next;
        } while (pEntry && pEntry != pSentinel);
        return pResult;
    }

    IAIWorldLocation* Create(const Key& akKey) const
    {
        IAIWorldLocation* pResult = 0;
        Entry* pEntry = Find(akKey);
        if (pEntry && pEntry->value)
            pResult = pEntry->value->Create();
        return pResult;
    }

    char pad00[0xc];                    // 00
    unsigned int uiCapacity;            // 0c
    char pad10[0x8];                    // 10
    Entry* pSentinel;                   // 18
    Entry staticEntries[N];             // 20
    Entry* pEntries;                    // 1a0
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IAIWorldLocation>, 16, BSTSingletonImplicit> IAIWorldLocationFactory;

// src: PC_PDB_2019 (BGSAIWorldLocation)
class BGSAIWorldLocation
{
public:
    static IAIWorldLocation* LoadLocation(BGSLoadFormBuffer* apLoadGameBuffer) throw();
};

// src: PC_PDB_2019 0x140001250
IAIWorldLocation* BGSAIWorldLocation::LoadLocation(BGSLoadFormBuffer* apLoadGameBuffer) throw()
{
    IAIWorldLocation* pLocation = 0;
    bool bhasLocation;
    apLoadGameBuffer->LoadDataEndian(&bhasLocation, 1, 1);
    if (bhasLocation) {
        BSFixedString string;
        BGSLoadGameBuffer_LoadStringA_BSFixedString(apLoadGameBuffer, string);
        pLocation = BSTSingletonImplicit<IAIWorldLocationFactory>::QInstance().Create(string);
        pLocation->LoadGame(apLoadGameBuffer);
    }
    return pLocation;
}
}   // namespace ns_BGSAIWorldLocation_LoadLocation

// @f4 0x140001350  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSAIWorldLocation_lambda_b3cfaebd_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool BGSAIWorldLocation_lambda_b3cfaebd_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData((char*)BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_BGSAIWorldLocation_lambda_b3cfaebd_operator_call

// @f4 0x1400013d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSAIWorldLocation_lambda_3d36114f_operator_call {
// Object whose first word keys the handle it owns.
struct HandleHolder
{
    uint32_t key;   // +0x00
};

// The global handle store; its entry table sits 0x200 bytes into the object.
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, void* entry, uint32_t key);

// Drops the handle the pointer to pointer holds, when it is set.
bool BGSAIWorldLocation_lambda_3d36114f_operator_call(HandleHolder* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB((char*)BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_BGSAIWorldLocation_lambda_3d36114f_operator_call

// @f4 0x1400014a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSAIWorldLocation_lambda_bf49f881_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSAIWorldLocation_lambda_bf49f881_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSAIWorldLocation_lambda_bf49f881_operator_call

// @f4 0x1400014f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSAIWorldLocation_lambda_bf49f881_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSAIWorldLocation_lambda_bf49f881_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSAIWorldLocation_lambda_bf49f881_helper_func_cdecl

// @f4 0x140001570  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSAIWorldLocation_lambda_04fd3e36_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSAIWorldLocation_lambda_04fd3e36_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSAIWorldLocation_lambda_04fd3e36_operator_call

// @f4 0x140001590  bsmain/BSQueuedResourceCollection.h:251
// The engine-wide object the registration is sent to.
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool BGSAIWorldLocation_lambda_04fd3e36_helper_func_cdecl(void* item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}

// @f4 0x1400015e0  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_BSFixedString_BGSAIWorldLocation: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_BSFixedString_BGSAIWorldLocation(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, seed);
    return hash;
}

// @f4 0x140001600  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_BSFixedString_BSIntToType {
void BSCRC32_GenerateCRC_uint64(uint32_t*, uint64_t, uint32_t);

// Scales the value the source points at and returns the result.
uint32_t BSCRC32_CRC_BSFixedString_BSIntToType(uint64_t* aData, uint32_t aInitialValue, uint32_t count)
{
    uint32_t uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC;
}
}   // namespace ns_BSCRC32_CRC_BSFixedString_BSIntToType

// @f4 0x140001620  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSAIWorldLocation {
struct HashEntry
{
    const void* key;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t minimumCapacity;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    HashEntry* chainEnd;
};

bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSAIWorldLocation(const HashTable* table, HashEntry* apTable, uint32_t auiHashValue,
                   const void* const* aKey, void** aValue)
{
    HashEntry* match = 0;
    if (apTable)
    {
        HashEntry* entry = apTable + ((table->capacity - 1) & auiHashValue);
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *aKey)
                {
                    match = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }

    bool found = match != 0;
    if (found)
        *aValue = match->value;
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSAIWorldLocation

// @f4 0x140001690  bscore/bstintrusiverbtree.h:45
namespace ns_BSTIntrusiveRBTree_Iterate_BSStaticTriShapeDB {
struct TNode {
    void* reserved0;
    void* reserved8;
    TNode* left;
    TNode* right;
    void* reserved20;
    uintptr_t parent;
};

TNode* BSTIntrusiveRBTree_Iterate_BSStaticTriShapeDB(TNode* apNode) {
    TNode* result = nullptr;
    if (apNode) {
        TNode* node = apNode->right;
        if (node) {
            TNode* child = node->left;
            if (child) {
                for (;;) {
                    TNode* last = child;
                    child = child->left;
                    if (!child) {
                        return last;
                    }
                }
            }
            return node;
        }
        uintptr_t link = apNode->parent & ~(uintptr_t)1;
        if (link) {
            node = (TNode*)link;
            do {
                if (result) {
                    break;
                }
                if (node->left == apNode) {
                    result = node;
                } else {
                    apNode = node;
                    node = (TNode*)(node->parent & ~(uintptr_t)1);
                }
            } while (node);
        }
    }
    return result;
}
}   // namespace ns_BSTIntrusiveRBTree_Iterate_BSStaticTriShapeDB

// @f4 0x140001700  bscore/bstintrusiverbtree.h:45
namespace ns_BSTIntrusiveRBTree_Iterate_BSAnimationDBData {
struct TNode {
    void* reserved0;
    void* reserved8;
    TNode* left;
    TNode* right;
    void* reserved20;
    uintptr_t parent;
};

TNode* BSTIntrusiveRBTree_Iterate_BSAnimationDBData(TNode* apNode) {
    TNode* result = nullptr;
    if (apNode) {
        TNode* node = apNode->right;
        if (node) {
            TNode* child = node->left;
            if (child) {
                for (;;) {
                    TNode* last = child;
                    child = child->left;
                    if (!child) {
                        return last;
                    }
                }
            }
            return node;
        }
        uintptr_t link = apNode->parent & ~(uintptr_t)1;
        if (link) {
            node = (TNode*)link;
            do {
                if (result) {
                    break;
                }
                if (node->left == apNode) {
                    result = node;
                } else {
                    apNode = node;
                    node = (TNode*)(node->parent & ~(uintptr_t)1);
                }
            } while (node);
        }
    }
    return result;
}
}   // namespace ns_BSTIntrusiveRBTree_Iterate_BSAnimationDBData

// @f4 0x140001770  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_IAIWorldLocation {
extern "C" void BSFixedString_dtor(void* entry);

typedef void (*EntryCallback)(void* entry, void* value);

void BSTScatterTableBase_KillTable_IAIWorldLocation(void* self, EntryCallback aFunctor, bool abFreeMemory)
{
    uint8_t* object = static_cast<uint8_t*>(self);
    uint8_t*& storage = *reinterpret_cast<uint8_t**>(object + 0x198);
    uint32_t& count = *reinterpret_cast<uint32_t*>(object + 0x04);
    uint8_t* entry = storage;

    if (entry) {
        for (uint32_t remaining = count; remaining != 0;) {
            --remaining;
            uint64_t& occupied = *reinterpret_cast<uint64_t*>(entry + 0x10);
            if (occupied != 0) {
                aFunctor(entry, entry + 0x08);
                occupied = 0;
                BSFixedString_dtor(entry);
            }
            entry += 0x18;
        }

        if (abFreeMemory) {
            count = 0;
            storage = 0;
        }
    } else {
        count = 0;
    }

    const uint32_t remaining = count;
    *reinterpret_cast<uint32_t*>(object + 0x08) = remaining;
    *reinterpret_cast<uint32_t*>(object + 0x0c) = remaining;
}
}   // namespace ns_BSTScatterTableBase_KillTable_IAIWorldLocation

// @f4 0x140001810  bscore/bstintrusiverbtree.h:547
namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BSStaticTriShapeDB_CpuBuffer_16384_LeftRight {
extern void BSTIntrusiveRBTree_Rotate_BSStaticTriShapeDB_CpuBuffer_16384_RightLeft(TreeNode** root, TreeNode* node);
extern void BSTIntrusiveRBTree_Rotate_BSStaticTriShapeDB_CpuBuffer_16384_LeftRight(TreeNode** root, TreeNode* node);

inline void RotateLeft(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->right;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->left;
    pivot->left = node;
    node->SetParent(pivot);
    node->right = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->left == node)
        above->left = pivot;
    else
        above->right = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a left child.
bool BSTIntrusiveRBTree_RebalanceAfterRemove_BSStaticTriShapeDB_CpuBuffer_16384_LeftRight(TreeNode** arpTreeRoot, TreeNode** arpChild, TreeNode** arpParent)
{
    bool done = false;
    TreeNode* sibling = (*arpParent)->right;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*arpParent)->SetRed();
        RotateLeft(arpTreeRoot, *arpParent);
        sibling = (*arpParent)->right;
    }
    TreeNode* outer = sibling->right;
    TreeNode* inner = sibling->left;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *arpChild = *arpParent;
        *arpParent = (*arpParent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            BSTIntrusiveRBTree_Rotate_BSStaticTriShapeDB_CpuBuffer_16384_RightLeft(arpTreeRoot, sibling);
            sibling = (*arpParent)->right;
        }
        sibling->SetColor((*arpParent)->IsBlack());
        (*arpParent)->SetBlack();
        if (sibling->right)
            sibling->right->SetBlack();
        BSTIntrusiveRBTree_Rotate_BSStaticTriShapeDB_CpuBuffer_16384_LeftRight(arpTreeRoot, *arpParent);
        done = true;
    }
    return done;
}
}   // namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BSStaticTriShapeDB_CpuBuffer_16384_LeftRight

// @f4 0x140001950  bscore/bstintrusiverbtree.h:547
namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BSAnimationDBData_BShkbHkxDB_1024_LeftRight {
extern void BSTIntrusiveRBTree_Rotate_BSAnimationDBData_BShkbHkxDB_1024_RightLeft(TreeNode** root, TreeNode* node);
extern void BSTIntrusiveRBTree_Rotate_BSAnimationDBData_BShkbHkxDB_1024_LeftRight(TreeNode** root, TreeNode* node);

inline void RotateLeft(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->right;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->left;
    pivot->left = node;
    node->SetParent(pivot);
    node->right = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->left == node)
        above->left = pivot;
    else
        above->right = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a left child.
bool BSTIntrusiveRBTree_RebalanceAfterRemove_BSAnimationDBData_BShkbHkxDB_1024_LeftRight(TreeNode** arpTreeRoot, TreeNode** arpChild, TreeNode** arpParent)
{
    bool done = false;
    TreeNode* sibling = (*arpParent)->right;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*arpParent)->SetRed();
        RotateLeft(arpTreeRoot, *arpParent);
        sibling = (*arpParent)->right;
    }
    TreeNode* outer = sibling->right;
    TreeNode* inner = sibling->left;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *arpChild = *arpParent;
        *arpParent = (*arpParent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            BSTIntrusiveRBTree_Rotate_BSAnimationDBData_BShkbHkxDB_1024_RightLeft(arpTreeRoot, sibling);
            sibling = (*arpParent)->right;
        }
        sibling->SetColor((*arpParent)->IsBlack());
        (*arpParent)->SetBlack();
        if (sibling->right)
            sibling->right->SetBlack();
        BSTIntrusiveRBTree_Rotate_BSAnimationDBData_BShkbHkxDB_1024_LeftRight(arpTreeRoot, *arpParent);
        done = true;
    }
    return done;
}
}   // namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BSAnimationDBData_BShkbHkxDB_1024_LeftRight

// @f4 0x140001a90  bscore/bstintrusiverbtree.h:547
namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BSStaticTriShapeDB_CpuBuffer_16384_RightLeft {
extern void BSTIntrusiveRBTree_Rotate_BSStaticTriShapeDB_CpuBuffer_16384_LeftRight(TreeNode** root, TreeNode* node);
extern void BSTIntrusiveRBTree_Rotate_BSStaticTriShapeDB_CpuBuffer_16384_RightLeft(TreeNode** root, TreeNode* node);

inline void RotateRight(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->left;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->right;
    pivot->right = node;
    node->SetParent(pivot);
    node->left = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->right == node)
        above->right = pivot;
    else
        above->left = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a right child.
bool BSTIntrusiveRBTree_RebalanceAfterRemove_BSStaticTriShapeDB_CpuBuffer_16384_RightLeft(TreeNode** arpTreeRoot, TreeNode** arpChild, TreeNode** arpParent)
{
    bool done = false;
    TreeNode* sibling = (*arpParent)->left;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*arpParent)->SetRed();
        RotateRight(arpTreeRoot, *arpParent);
        sibling = (*arpParent)->left;
    }
    TreeNode* outer = sibling->left;
    TreeNode* inner = sibling->right;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *arpChild = *arpParent;
        *arpParent = (*arpParent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            BSTIntrusiveRBTree_Rotate_BSStaticTriShapeDB_CpuBuffer_16384_LeftRight(arpTreeRoot, sibling);
            sibling = (*arpParent)->left;
        }
        sibling->SetColor((*arpParent)->IsBlack());
        (*arpParent)->SetBlack();
        if (sibling->left)
            sibling->left->SetBlack();
        BSTIntrusiveRBTree_Rotate_BSStaticTriShapeDB_CpuBuffer_16384_RightLeft(arpTreeRoot, *arpParent);
        done = true;
    }
    return done;
}
}   // namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BSStaticTriShapeDB_CpuBuffer_16384_RightLeft

// @f4 0x140001bd0  bscore/bstintrusiverbtree.h:547
namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BSAnimationDBData_BShkbHkxDB_1024_RightLeft {
extern void BSTIntrusiveRBTree_Rotate_BSAnimationDBData_BShkbHkxDB_1024_LeftRight(TreeNode** root, TreeNode* node);
extern void BSTIntrusiveRBTree_Rotate_BSAnimationDBData_BShkbHkxDB_1024_RightLeft(TreeNode** root, TreeNode* node);

inline void RotateRight(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->left;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->right;
    pivot->right = node;
    node->SetParent(pivot);
    node->left = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->right == node)
        above->right = pivot;
    else
        above->left = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a right child.
bool BSTIntrusiveRBTree_RebalanceAfterRemove_BSAnimationDBData_BShkbHkxDB_1024_RightLeft(TreeNode** arpTreeRoot, TreeNode** arpChild, TreeNode** arpParent)
{
    bool done = false;
    TreeNode* sibling = (*arpParent)->left;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*arpParent)->SetRed();
        RotateRight(arpTreeRoot, *arpParent);
        sibling = (*arpParent)->left;
    }
    TreeNode* outer = sibling->left;
    TreeNode* inner = sibling->right;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *arpChild = *arpParent;
        *arpParent = (*arpParent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            BSTIntrusiveRBTree_Rotate_BSAnimationDBData_BShkbHkxDB_1024_LeftRight(arpTreeRoot, sibling);
            sibling = (*arpParent)->left;
        }
        sibling->SetColor((*arpParent)->IsBlack());
        (*arpParent)->SetBlack();
        if (sibling->left)
            sibling->left->SetBlack();
        BSTIntrusiveRBTree_Rotate_BSAnimationDBData_BShkbHkxDB_1024_RightLeft(arpTreeRoot, *arpParent);
        done = true;
    }
    return done;
}
}   // namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BSAnimationDBData_BShkbHkxDB_1024_RightLeft

// @f4 0x140001d10  bscore/bstintrusiverbtree.h:491
bool BSTIntrusiveRBTree_ResolveInsertUpwards_BSStaticTriShapeDB_CpuBuffer_16384_LeftRight(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
    RbNode* uncle = node->m_right;
    if (uncle != 0 && (unsigned char)(uncle->m_colorByte ^ 1) & 1) {
        (*b)->m_parentColor |= 1;
        uncle->m_parentColor |= 1;
        RbNode* grand = (RbNode*)(node->m_parentColor & ~(unsigned __int64)1);
        *b = grand;
        if (grand == 0)
            return true;
        *a = node;
        node->m_parentColor &= ~(unsigned __int64)1;
        return (*b)->m_color;
    }

    RbNode* n = *b;
    if (*a == n->m_right) {
        RbNode* y = n->m_right;
        RbNode* middle = y->m_left;
        unsigned __int64 parent = n->m_parentColor;
        y->m_left = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->m_right = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            self->m_root = y;
        else if (((RbNode*)parent)->m_left == n)
            ((RbNode*)parent)->m_left = y;
        else
            ((RbNode*)parent)->m_right = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        RbNode* oldA = *a;
        RbNode* oldB = *b;
        *b = oldA;
        *a = oldB;
    }

    RbNode* top = *b;
    top->m_parentColor |= 1;
    unsigned __int64 parent2 = node->m_parentColor;
    RbNode* l = node->m_left;
    parent2 &= ~(unsigned __int64)1;
    node->m_parentColor = parent2;
    RbNode* lr = l->m_right;
    l->m_right = node;
    node->m_parentColor &= 1;
    node->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    node->m_left = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)node;
    }
    if (parent2 == 0)
        self->m_root = l;
    else if (((RbNode*)parent2)->m_right == node)
        ((RbNode*)parent2)->m_right = l;
    else
        ((RbNode*)parent2)->m_left = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(RbNode*)parent2;
    return true;
}

// @f4 0x140001e60  bscore/bstintrusiverbtree.h:491
bool BSTIntrusiveRBTree_ResolveInsertUpwards_BSAnimationDBData_BShkbHkxDB_1024_LeftRight(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
    RbNode* uncle = node->m_right;
    if (uncle != 0 && (unsigned char)(uncle->m_colorByte ^ 1) & 1) {
        (*b)->m_parentColor |= 1;
        uncle->m_parentColor |= 1;
        RbNode* grand = (RbNode*)(node->m_parentColor & ~(unsigned __int64)1);
        *b = grand;
        if (grand == 0)
            return true;
        *a = node;
        node->m_parentColor &= ~(unsigned __int64)1;
        return (*b)->m_color;
    }

    RbNode* n = *b;
    if (*a == n->m_right) {
        RbNode* y = n->m_right;
        RbNode* middle = y->m_left;
        unsigned __int64 parent = n->m_parentColor;
        y->m_left = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->m_right = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            self->m_root = y;
        else if (((RbNode*)parent)->m_left == n)
            ((RbNode*)parent)->m_left = y;
        else
            ((RbNode*)parent)->m_right = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        RbNode* oldA = *a;
        RbNode* oldB = *b;
        *b = oldA;
        *a = oldB;
    }

    RbNode* top = *b;
    top->m_parentColor |= 1;
    unsigned __int64 parent2 = node->m_parentColor;
    RbNode* l = node->m_left;
    parent2 &= ~(unsigned __int64)1;
    node->m_parentColor = parent2;
    RbNode* lr = l->m_right;
    l->m_right = node;
    node->m_parentColor &= 1;
    node->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    node->m_left = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)node;
    }
    if (parent2 == 0)
        self->m_root = l;
    else if (((RbNode*)parent2)->m_right == node)
        ((RbNode*)parent2)->m_right = l;
    else
        ((RbNode*)parent2)->m_left = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(RbNode*)parent2;
    return true;
}

// @f4 0x140001fb0  bscore/bstintrusiverbtree.h:491
bool BSTIntrusiveRBTree_ResolveInsertUpwards_BSStaticTriShapeDB_CpuBuffer_16384_RightLeft(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
    RbNode* uncle = node->m_left;
    if (uncle != 0 && (unsigned char)(uncle->m_colorByte ^ 1) & 1) {
        (*b)->m_parentColor |= 1;
        uncle->m_parentColor |= 1;
        RbNode* grand = (RbNode*)(node->m_parentColor & ~(unsigned __int64)1);
        *b = grand;
        if (grand == 0)
            return true;
        *a = node;
        node->m_parentColor &= ~(unsigned __int64)1;
        return (*b)->m_color;
    }

    RbNode* n = *b;
    if (*a == n->m_left) {
        RbNode* y = n->m_left;
        RbNode* middle = y->m_right;
        unsigned __int64 parent = n->m_parentColor;
        y->m_right = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->m_left = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            self->m_root = y;
        else if (((RbNode*)parent)->m_right == n)
            ((RbNode*)parent)->m_right = y;
        else
            ((RbNode*)parent)->m_left = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        RbNode* oldA = *a;
        RbNode* oldB = *b;
        *b = oldA;
        *a = oldB;
    }

    RbNode* top = *b;
    top->m_parentColor |= 1;
    unsigned __int64 parent2 = node->m_parentColor;
    RbNode* l = node->m_right;
    parent2 &= ~(unsigned __int64)1;
    node->m_parentColor = parent2;
    RbNode* lr = l->m_left;
    l->m_left = node;
    node->m_parentColor &= 1;
    node->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    node->m_right = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)node;
    }
    if (parent2 == 0)
        self->m_root = l;
    else if (((RbNode*)parent2)->m_left == node)
        ((RbNode*)parent2)->m_left = l;
    else
        ((RbNode*)parent2)->m_right = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(RbNode*)parent2;
    return true;
}

// @f4 0x140002100  bscore/bstintrusiverbtree.h:491
bool BSTIntrusiveRBTree_ResolveInsertUpwards_BSAnimationDBData_BShkbHkxDB_1024_RightLeft(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
    RbNode* uncle = node->m_left;
    if (uncle != 0 && (unsigned char)(uncle->m_colorByte ^ 1) & 1) {
        (*b)->m_parentColor |= 1;
        uncle->m_parentColor |= 1;
        RbNode* grand = (RbNode*)(node->m_parentColor & ~(unsigned __int64)1);
        *b = grand;
        if (grand == 0)
            return true;
        *a = node;
        node->m_parentColor &= ~(unsigned __int64)1;
        return (*b)->m_color;
    }

    RbNode* n = *b;
    if (*a == n->m_left) {
        RbNode* y = n->m_left;
        RbNode* middle = y->m_right;
        unsigned __int64 parent = n->m_parentColor;
        y->m_right = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->m_left = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            self->m_root = y;
        else if (((RbNode*)parent)->m_right == n)
            ((RbNode*)parent)->m_right = y;
        else
            ((RbNode*)parent)->m_left = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        RbNode* oldA = *a;
        RbNode* oldB = *b;
        *b = oldA;
        *a = oldB;
    }

    RbNode* top = *b;
    top->m_parentColor |= 1;
    unsigned __int64 parent2 = node->m_parentColor;
    RbNode* l = node->m_right;
    parent2 &= ~(unsigned __int64)1;
    node->m_parentColor = parent2;
    RbNode* lr = l->m_left;
    l->m_left = node;
    node->m_parentColor &= 1;
    node->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    node->m_right = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)node;
    }
    if (parent2 == 0)
        self->m_root = l;
    else if (((RbNode*)parent2)->m_left == node)
        ((RbNode*)parent2)->m_left = l;
    else
        ((RbNode*)parent2)->m_right = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(RbNode*)parent2;
    return true;
}

// @f4 0x140002250  bscore/bstintrusiverbtree.h:436
namespace ns_BSTIntrusiveRBTree_Rotate_BSStaticTriShapeDB_CpuBuffer_16384_LeftRight {
struct TreeNode
{
    uintptr_t key;
    uintptr_t value;
    TreeNode* left;
    TreeNode* right;
    uintptr_t subtreeData;
    uintptr_t parentAndColor;

    TreeNode* Parent() const
    {
        return reinterpret_cast<TreeNode*>(parentAndColor & ~uintptr_t(1));
    }

    void SetParent(TreeNode* parent)
    {
        parentAndColor &= 1;
        parentAndColor |= reinterpret_cast<uintptr_t>(parent);
    }
};

struct Tree
{
    TreeNode* root;
};

void BSTIntrusiveRBTree_Rotate_BSStaticTriShapeDB_CpuBuffer_16384_LeftRight(Tree* arpTreeRoot, TreeNode* apNode)
{
    TreeNode* replacement = apNode->right;
    TreeNode* parent = apNode->Parent();
    TreeNode* transferred = replacement->left;

    replacement->left = apNode;
    apNode->SetParent(replacement);
    apNode->right = transferred;
    if (transferred)
        transferred->SetParent(apNode);

    if (!parent)
        arpTreeRoot->root = replacement;
    else if (parent->left == apNode)
        parent->left = replacement;
    else
        parent->right = replacement;

    replacement->SetParent(parent);
}
}   // namespace ns_BSTIntrusiveRBTree_Rotate_BSStaticTriShapeDB_CpuBuffer_16384_LeftRight

// @f4 0x1400022c0  bscore/bstintrusiverbtree.h:436
struct TaggedTreeNode {
    uintptr_t unknown00;
    uintptr_t unknown08;
    TaggedTreeNode* left;
    TaggedTreeNode* right;
    uintptr_t unknown20;
    uintptr_t parentAndColor;
};

// src: reasoned name from rotating the right child up while preserving the parent color bit.
void RotateTaggedTreeLeft(TaggedTreeNode*& root, TaggedTreeNode* node)
{
    const uintptr_t colorMask = 1;
    TaggedTreeNode* pivot = node->right;
    TaggedTreeNode* parent = reinterpret_cast<TaggedTreeNode*>(node->parentAndColor & ~colorMask);
    TaggedTreeNode* middle = pivot->left;

    pivot->left = node;
    node->parentAndColor &= colorMask;
    node->parentAndColor |= reinterpret_cast<uintptr_t>(pivot);
    node->right = middle;
    if (middle) {
        middle->parentAndColor &= colorMask;
        middle->parentAndColor |= reinterpret_cast<uintptr_t>(node);
    }

    if (!parent) {
        root = pivot;
    } else if (parent->left == node) {
        parent->left = pivot;
    } else {
        parent->right = pivot;
    }

    pivot->parentAndColor &= colorMask;
    pivot->parentAndColor |= reinterpret_cast<uintptr_t>(parent);
}

// @f4 0x140002330  bscore/bstintrusiverbtree.h:436
namespace ns_BSTIntrusiveRBTree_Rotate_BSStaticTriShapeDB_CpuBuffer_16384_RightLeft {

void RotateRight(TreeNode** arpTreeRoot, TreeNode* apNode) // src: right rotation with a tagged parent pointer
{
    TreeNode* pivot = apNode->left;
    uintptr_t parent = apNode->parentAndColor;
    TreeNode* middle = pivot->right;

    pivot->right = apNode;
    apNode->parentAndColor &= 1;
    apNode->parentAndColor |= reinterpret_cast<uintptr_t>(pivot);
    parent &= ~uintptr_t(1);
    apNode->left = middle;

    if (middle) {
        middle->parentAndColor &= 1;
        middle->parentAndColor |= reinterpret_cast<uintptr_t>(apNode);
    }

    if (!parent) {
        *arpTreeRoot = pivot;
    } else {
        TreeNode* parentNode = reinterpret_cast<TreeNode*>(parent);
        if (parentNode->right == apNode) {
            parentNode->right = pivot;
        } else {
            parentNode->left = pivot;
        }
    }

    pivot->parentAndColor &= 1;
    pivot->parentAndColor |= parent;
}
}   // namespace ns_BSTIntrusiveRBTree_Rotate_BSStaticTriShapeDB_CpuBuffer_16384_RightLeft

// @f4 0x1400023a0  bscore/bstintrusiverbtree.h:436
namespace ns_BSTIntrusiveRBTree_Rotate_BSAnimationDBData_BShkbHkxDB_1024_RightLeft {

// src: supplied Fallout 4 1.10.163 executable disassembly
void BSTIntrusiveRBTree_Rotate_BSAnimationDBData_BShkbHkxDB_1024_RightLeft(TreeNode** arpTreeRoot, TreeNode* apNode)
{
    TreeNode* pivot = apNode->left;
    uintptr_t parentAndColor = apNode->parentAndColor;
    TreeNode* transferred = pivot->right;

    pivot->right = apNode;
    apNode->parentAndColor &= 1;
    apNode->parentAndColor |= reinterpret_cast<uintptr_t>(pivot);

    uintptr_t parentBits = parentAndColor & ~uintptr_t(1);
    apNode->left = transferred;
    if (transferred) {
        transferred->parentAndColor &= 1;
        transferred->parentAndColor |= reinterpret_cast<uintptr_t>(apNode);
    }

    TreeNode* parent = reinterpret_cast<TreeNode*>(parentBits);
    if (!parent) {
        *arpTreeRoot = pivot;
    } else if (parent->right == apNode) {
        parent->right = pivot;
    } else {
        parent->left = pivot;
    }

    pivot->parentAndColor &= 1;
    pivot->parentAndColor |= parentBits;
}
}   // namespace ns_BSTIntrusiveRBTree_Rotate_BSAnimationDBData_BShkbHkxDB_1024_RightLeft

// @f4 0x140002410  game/savegame/buffers/BGSSaveGameBuffer.h:147
namespace ns_BGSSaveGameBuffer_SaveSimpleData_bool {
class BGSSaveGameBuffer
{
public:
    void BGSSaveGameBuffer_SaveSimpleData_bool(uint8_t value);

    char pad00[8];
    uint8_t* Buffer;              // 0x08
    uint32_t iBufferSize;          // 0x10
    uint32_t iBufferPosition;              // 0x14
};

void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* writer, uint32_t newCapacity);

// Appends one byte, growing the buffer when it is full.
void BGSSaveGameBuffer::BGSSaveGameBuffer_SaveSimpleData_bool(uint8_t aData)
{
    uint32_t newSize = iBufferPosition + 1;
    if (newSize > iBufferSize)
        BGSSaveGameBuffer_ExpandBuffer(this, newSize);
    Buffer[iBufferPosition] = aData;
    iBufferPosition = newSize;
}
}   // namespace ns_BGSSaveGameBuffer_SaveSimpleData_bool

// @f4 0x140002900  bscore/bsautolock.h:99
namespace ns_BSAutoLock_BSNonReentrantSpinLock_BSAutoLockDefaultPolicy_ctor {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// src: supplied disassembly
long** AcquireSleepLock(long** guard, long* arLock)
{
    unsigned int attempts = 0;
    *guard = arLock;

    while (_InterlockedCompareExchange(arLock, 1, 0) != 0) {
        unsigned long delay;
        if (attempts < 10000) {
            ++attempts;
            delay = 0;
        } else {
            delay = 1;
        }
        Sleep(delay);
    }

    _mm_mfence();
    return guard;
}
}   // namespace ns_BSAutoLock_BSNonReentrantSpinLock_BSAutoLockDefaultPolicy_ctor

// @f4 0x140002b00  bsanimation/BShkbHkxDB.h:137
namespace ns_BShkbHkxDB_DBTraits_ArgsType_ctor_BGSAIWorldLocation {

// Object whose text slot sits at +0x08.
struct ArgsType
{
    void*       pLoadedToken;   // +0x00
    BSFixedString DBDataType;   // +0x08
};

void* BShkbHkxDBUtils_QhkxDBDataName();
void BSFixedString_ctor_2(BSFixedString* slot, void* source);

// Points the object's text slot at the shared body and hands the object back.
ArgsType* BShkbHkxDB_DBTraits_ArgsType_ctor_BGSAIWorldLocation(ArgsType* self)
{
    self->pLoadedToken = 0;
    BSFixedString_ctor_2(&self->DBDataType, BShkbHkxDBUtils_QhkxDBDataName());
    return self;
}
}   // namespace ns_BShkbHkxDB_DBTraits_ArgsType_ctor_BGSAIWorldLocation

// @f4 0x140002b50  bsresource/BSResourceEntryDB.h:432
namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BSStaticTriShapeDB_BGSAIWorldLocation {

// Object whose name is the shared text at +0x18.
struct NamedTextOwner
{
    void*        unk00;   // +0x00
    void*        unk08;   // +0x08
    void*        unk10;   // +0x10
    BSFixedString name;    // +0x18
};

void BSFixedString_ctor(BSFixedString* text, const char* source);

// Names the object with the given text and hands it back.
NamedTextOwner* BSResource_EntryDBTraits_CArgs_ctor_BGSAIWorldLocation(NamedTextOwner* self, const char* name)
{
    BSFixedString_ctor(&self->name, name);
    return self;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BSStaticTriShapeDB_BGSAIWorldLocation

// @f4 0x140002b70  bsresource/BSResourceEntryDB.h:432
extern "C" {
void* BShkbHkxDBUtils_QhkxDBDataName(void* self);
void BSFixedString_ctor_2(void* member, void* value);
void BSFixedString_ctor(void* member);
}

void* FUN_Unknown(void* self)
{
    uint8_t* object = static_cast<uint8_t*>(self);
    *reinterpret_cast<uint64_t*>(object) = 0;
    void* value = BShkbHkxDBUtils_QhkxDBDataName(self);
    BSFixedString_ctor_2(object + 8, value);
    BSFixedString_ctor(object + 0x10);
    return self;
}

// @f4 0x140002cb0  bscore/bsautolock.h:144
struct ScopedFlag
{
    long* flag;
};

// Releases the held flag, if any: a full fence, then the flag is cleared atomically.
void BSAutoLock_BSNonReentrantSpinLock_BSAutoLockDefaultPolicy_dtor(ScopedFlag* scope)
{
    long* flag = scope->flag;
    if (flag)
    {
        _mm_mfence();
        _InterlockedExchange(flag, 0);
    }
}

// @f4 0x140002cd0  bscore/bsautolock.h:50
namespace ns_BSAutoLockDefaultPolicy_BSNonReentrantSpinLock_dtor {
// Empty function. // src: reasoned name

void __stdcall NoOp()
{
}
}   // namespace ns_BSAutoLockDefaultPolicy_BSNonReentrantSpinLock_dtor

// @f4 0x140002ce0
namespace ns_BSTFactoryManager_dtor_IAIWorldLocation {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_dtor_IAIWorldLocation(void*);

void BSTFactoryManager_dtor_IAIWorldLocation(Object* apArg1)
{
    BSTScatterTableBase_dtor_IAIWorldLocation(&apArg1->m8);
}
}   // namespace ns_BSTFactoryManager_dtor_IAIWorldLocation

// @f4 0x140002cf0  bscore/bsthashmap.h:460
namespace ns_BSTHashMap_dtor_IAIWorldLocation {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_dtor_IAIWorldLocation(void*);

void BSTHashMap_dtor_IAIWorldLocation(Object* apArg1)
{
    BSTScatterTableBase_dtor_IAIWorldLocation(&apArg1->m8);
}
}   // namespace ns_BSTHashMap_dtor_IAIWorldLocation

// @f4 0x140002d00  bscore/bsthashmap.h:163
namespace ns_BSTHashMapBase_dtor_IAIWorldLocation {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_dtor_IAIWorldLocation(void*);

void BSTHashMapBase_dtor_IAIWorldLocation(Object* apArg1)
{
    BSTScatterTableBase_dtor_IAIWorldLocation(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_dtor_IAIWorldLocation

// @f4 0x140002d10
extern "C" void BSTScatterTableBase_dtor_IAIWorldLocation();

// src: PC_PDB_2019 0x140002d10
void BSTScatterTable_dtor_IAIWorldLocation()
{
    BSTScatterTableBase_dtor_IAIWorldLocation();
}

// @f4 0x140002d20  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_IAIWorldLocation {
class BSFixedString {
public:
    ~BSFixedString();
    const char* data;
};

struct Entry {
    BSFixedString key;
    uint64_t unk08;
    void* ptr10;
};

extern "C" void BSTScatterTableKernel_NoOpFunctor_IAIWorldLocation(Entry* entry, uint64_t* out);

struct Map {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10[49];
    Entry* items;

    void BSTScatterTableBase_dtor_IAIWorldLocation();
};

void Map::BSTScatterTableBase_dtor_IAIWorldLocation() {
    Entry* cur = items;
    if (cur != nullptr) {
        uint32_t n = count;
        if (n != 0) {
            do {
                --n;
                if (cur->ptr10 != nullptr) {
                    BSTScatterTableKernel_NoOpFunctor_IAIWorldLocation(cur, &cur->unk08);
                    cur->ptr10 = nullptr;
                    cur->key.~BSFixedString();
                }
                ++cur;
            } while (n != 0);
        }
        count = 0;
        unk08 = 0;
        items = nullptr;
        unk0c = 0;
    } else {
        count = 0;
        unk08 = 0;
        unk0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_IAIWorldLocation

// @f4 0x140002e10  bssystem/BSTSmartPointer.h:165
namespace ns_BSTSmartPointer_dtor_CellVisibilityData {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSPrecomputedVisibility_CellVisibilityData_dtor(RefCountedBlock* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// Drops the count of the held block; the last owner runs its finaliser and
// hands the block to the default allocator.
void BSTSmartPointer_dtor_CellVisibilityData(RefCountedBlock** slot)
{
    RefCountedBlock* object = *slot;
    if (object == nullptr)
        return;

    if (_InterlockedDecrement(&object->refCount) != 0)
        return;

    BSPrecomputedVisibility_CellVisibilityData_dtor(object);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
}
}   // namespace ns_BSTSmartPointer_dtor_CellVisibilityData

// @f4 0x140002ef0  bsresource/bsresourceentry.h:148
namespace ns_BSResource_Entry_dtor_BSPrecomputedVisibility {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

// Ref-counted block; its count word sits first and the rest is owned by the
// release helper of this unit.
struct RefCountedBlock;

// The count word itself.
struct RefCountRoot
{
    volatile long value;
};

// Object holding the block pointer at +0x20.
struct BlockHolder20
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    RefCountedBlock* block20;
};

void BSPrecomputedVisibility_CellVisibilityData_dtor(RefCountedBlock* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);
void BSResource_EntryBase_dtor(void* object);

// Drops the held block, then runs the second half of the release.
void BSResource_Entry_dtor_BSPrecomputedVisibility(BlockHolder20* holder)
{
    {
        RefCountedBlock* object = holder->block20;
        if (object != nullptr && _InterlockedDecrement(&((RefCountRoot*)object)->value) == 0)
        {
            BSPrecomputedVisibility_CellVisibilityData_dtor(object);

            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
        }
    }

    void* object = holder;
    BSResource_EntryBase_dtor(object);
}
}   // namespace ns_BSResource_Entry_dtor_BSPrecomputedVisibility

// @f4 0x140002f60  bsresource/BSResourceEntryDB.h:351
namespace ns_BSResource_RHandleType_dtor_BSStaticTriShapeDB {
namespace BSStaticTriShapeDB {
    struct CpuBuffer;
    struct DBTraits {};
}

namespace BSResource {
    struct EntryBase;

    template <class T, class A> class Entry {};

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T> class EntryQueue {
    public:
        void* head;
        void* tail;
        uint32_t count;
        void Push(T* apEntry);
    };

    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;
        ~RHandleType();
    };
}

typedef BSResource::Entry<BSStaticTriShapeDB::CpuBuffer*, BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits, BSResource::EntryDB<BSStaticTriShapeDB::DBTraits> >::CArgs> CpuBufferEntry;

namespace BSResource {
    template <> class EntryDB<BSStaticTriShapeDB::DBTraits> {
    public:
        uint8_t unk000[0x240700];
        EntryQueue<CpuBufferEntry> aQueues[512];
        uint32_t uiQueueIndex;
    };
}

extern "C" BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

// src: PC_PDB_2019 0x140002f60
template <>
BSResource::RHandleType<CpuBufferEntry, BSResource::EntryDB<BSStaticTriShapeDB::DBTraits> >::~RHandleType() {
    CpuBufferEntry* pEntry = this->pEntry;
    if (pEntry) {
        BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>* pDB = BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction((BSResource::EntryBase*)pEntry)) {
            // The ring slot before the current one; kept as add/and like the shipped code.
            const uint64_t& ruiPrev = pDB->uiQueueIndex + 511;
            pDB->aQueues[ruiPrev & 511].Push(pEntry);
        }
    }
}
}   // namespace ns_BSResource_RHandleType_dtor_BSStaticTriShapeDB

// @f4 0x140002fc0  bsresource/BSResourceEntryDB.h:351
namespace ns_BSResource_RHandleType_dtor_BSAnimationDBData {
// src: PC_PDB_2019 0x140002fc0

struct PendingQueue { uint8_t pad[0x18]; };
struct HandleEntry {
    uint8_t pad[0x22700];
    PendingQueue queues[0x20];
    volatile uint32_t counter;
};
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void* entry);
void BSResource_EntryQueue_Push_BSAnimationDBData(PendingQueue* queue, void* entry);
struct BlockLink { void* block; };

void BSResource_RHandleType_dtor_BSAnimationDBData(BlockLink* link) {
    void* block = link->block;
    if (!block) return;
    HandleEntry* base = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(block)) {
        uint32_t idx = base->counter + 0x1f;
        idx &= 0x1f;
        BSResource_EntryQueue_Push_BSAnimationDBData(&base->queues[idx], block);
    }
}
}   // namespace ns_BSResource_RHandleType_dtor_BSAnimationDBData

// @f4 0x140003060  bsresource/BSResourceEntryDB.h:442
namespace ns_BSResource_EntryDBTraits_CArgs_dtor_BShkbHkxDB {

// Object holding two released slots at +0x08 and +0x10.
struct RefSlotHolder
{
    void*   unk00;    // +0x00
    BSFixedString first;    // +0x08
    BSFixedString second;   // +0x10
};

void BSFixedString_dtor(BSFixedString* slot);

// Releases both held references, the second one in tail position.
void BSResource_EntryDBTraits_CArgs_dtor_BShkbHkxDB(RefSlotHolder* self)
{
    BSFixedString_dtor(&self->second);
    return BSFixedString_dtor(&self->first);
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_dtor_BShkbHkxDB

// @f4 0x1400030d0  bscore/newoverloads.inl:111
namespace ns_operator_new {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool alignmentRequired);

// src: initializes the memory manager and passes the requested byte count to its allocator.
void* AllocateDefaultAlignedBytes(size_t aSize)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, aSize, 0, false);
}
}   // namespace ns_operator_new

// @f4 0x140003110  bscore/newoverloads.inl:121
namespace ns_operator_delete_BGSAIWorldLocation {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

// src: uses the global memory manager's deallocator with the aligned flag clear.
void FreeDefaultAlignedAllocation(void* apPtr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apPtr, false);
}
}   // namespace ns_operator_delete_BGSAIWorldLocation

// @f4 0x140003180  bsanimation/BShkbHkxDB.h:147
namespace ns_BShkbHkxDB_DBTraits_ArgsType_operator_assign {

// Assigns the reference-counted pointer member at offset 8 from another object.
void BSFixedString_operator_assign(RefPtr* self, const RefPtr* rhs);

struct RefCountedHolder {
    int64_t unk00;
    RefPtr unk08;
};

// Copy assignment: copies the first member and assigns the counted pointer.
RefCountedHolder* BShkbHkxDB_DBTraits_ArgsType_operator_assign(RefCountedHolder* self, const RefCountedHolder* aRhs)
{
    self->unk00 = aRhs->unk00;
    BSFixedString_operator_assign(&self->unk08, &aRhs->unk08);
    return self;
}
}   // namespace ns_BShkbHkxDB_DBTraits_ArgsType_operator_assign

// @f4 0x1400031b0  bsresource/BSResourceEntryDB.h:444
namespace ns_BSResource_EntryDBTraits_CArgs_operator_assign_BSStaticTriShapeDB {
// A counted pointer to a shared object; it is declared and defined in the unit.
struct RefPtr;

// The shape of the counted pointer's assignment routine.
typedef void RefAssignFn(RefPtr* self, const RefPtr* rhs);
extern RefAssignFn BSFixedString_operator_assign;

// The payload of a shared record: a small POD head followed by a counted
// pointer to the shared body.
struct SharedRecord {
    int64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint8_t unk14;
    void* unk18;
};

// Copy assignment: the POD head is copied field by field and the counted
// pointer at 0x18 is assigned.
SharedRecord* BSResource_EntryDBTraits_CArgs_operator_assign_BSStaticTriShapeDB(SharedRecord* self, const SharedRecord* arRhs)
{
    self->unk00 = arRhs->unk00;
    self->unk08 = arRhs->unk08;
    self->unk0c = arRhs->unk0c;
    self->unk10 = arRhs->unk10;
    self->unk14 = arRhs->unk14;
    BSFixedString_operator_assign((RefPtr*)&self->unk18, (const RefPtr*)&arRhs->unk18);
    return self;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_operator_assign_BSStaticTriShapeDB

// @f4 0x1400031f0  bsresource/BSResourceEntryDB.h:444
namespace ns_BSResource_EntryDBTraits_CArgs_operator_assign_BShkbHkxDB {
// A counted pointer to a shared object; it is declared and defined in the unit.
struct RefPtr;

// The shape of the counted pointer's assignment routine.
typedef void RefAssignFn(RefPtr* self, const RefPtr* rhs);
extern RefAssignFn BSFixedString_operator_assign;

// A record with two counted pointers.
struct RefPair {
    int64_t unk00;
    void* unk08;
    void* unk10;
};

// Copy assignment: the leading word is copied and both counted pointers are
// assigned one after the other.
RefPair* BSResource_EntryDBTraits_CArgs_operator_assign_BShkbHkxDB(RefPair* self, const RefPair* arRhs)
{
    self->unk00 = arRhs->unk00;
    BSFixedString_operator_assign((RefPtr*)&self->unk08, (const RefPtr*)&arRhs->unk08);
    BSFixedString_operator_assign((RefPtr*)&self->unk10, (const RefPtr*)&arRhs->unk10);
    return self;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_operator_assign_BShkbHkxDB

// @f4 0x140003270  bssystem/BSFixedString.h:85
namespace ns_BSFixedString_operator_cast_char {
class BSFixedString;

const char* BSFixedString_QString(const BSFixedString* text);

// src: Reasoned from the node name passed to the MeatCuff_%s formatter.
const char* GetFixedStringData(const BSFixedString* text)
{
    return BSFixedString_QString(text);
}
}   // namespace ns_BSFixedString_operator_cast_char

// @f4 0x140003280  bssystem/BSTSmartPointer.h:255
// Returns the pointer stored in the first slot of the object.
void *BSTSmartPointer_operator_arrow_BSResource(void **ppValue)
{
    return *ppValue;
}

// @f4 0x140003290  bsresource/bsresourcestreamer.h:106
struct TEntry {
    uintptr_t first;
    uintptr_t second;
};

bool BSResource_StreamerTraits_StreamRequestKey_operator_lt_BSStaticTriShapeDB(TEntry** a, TEntry** b) {
    TEntry* y = *b;
    TEntry* x = *a;
    return ((x->second < y->second) & (x->first == y->first)) | (x->first < y->first);
}

// @f4 0x1400032c0  bsresource/bsresourcestreamer.h:106
namespace ns_BSResource_StreamerTraits_StreamRequestKey_operator_lt_BSAnimationDBData {
struct Range
{
    const void* first;
    const void* second;
};

bool BSResource_StreamerTraits_StreamRequestKey_operator_lt_BSAnimationDBData(Range** a, Range** arRhs)
{
    Range* y = *arRhs;
    Range* x = *a;
    return ((x->second < y->second) & (x->first == y->first)) | (x->first < y->first);
}
}   // namespace ns_BSResource_StreamerTraits_StreamRequestKey_operator_lt_BSAnimationDBData

// @f4 0x1400032f0  bsresource/bsresourcestreamer.h:101
namespace ns_BSResource_StreamerTraits_StreamRequestKey_operator_gt_BSStaticTriShapeDB {
struct Range
{
    const void* first;
    const void* second;
};

bool BSResource_StreamerTraits_StreamRequestKey_operator_gt_BSStaticTriShapeDB(Range** a, Range** arRhs)
{
    Range* y = *arRhs;
    Range* x = *a;
    return ((x->second > y->second) & (x->first == y->first)) | (x->first > y->first);
}
}   // namespace ns_BSResource_StreamerTraits_StreamRequestKey_operator_gt_BSStaticTriShapeDB

// @f4 0x140003320  bsresource/bsresourcestreamer.h:101
namespace ns_BSResource_StreamerTraits_StreamRequestKey_operator_gt_BSAnimationDBData {
struct Range
{
    const void* first;
    const void* second;
};

bool BSResource_StreamerTraits_StreamRequestKey_operator_gt_BSAnimationDBData(Range** a, Range** arRhs)
{
    Range* y = *arRhs;
    Range* x = *a;
    return ((x->second > y->second) & (x->first == y->first)) | (x->first > y->first);
}
}   // namespace ns_BSResource_StreamerTraits_StreamRequestKey_operator_gt_BSAnimationDBData

// @f4 0x140003350
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_IAIWorldLocation {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

// Reference slot released by the shared release routine; it sits at the start
// of the block freed below.
struct RefSlot;

typedef void RefReleaseFn(RefSlot* slot);
extern RefReleaseFn BSFixedString_dtor;

void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* block, bool aligned);

// Head of the block being released: the slot first, then the field at +0x10
// that is cleared before the release.
struct ReleasedBlockHead
{
    void*    unk00;
    void*    unk08;
    uint64_t unk10;
};

// Clears the block pointer and releases the block through the default
// allocator when the low flag bit is set.
ReleasedBlockHead* BSTScatterTableEntry_scalar_deleting_dtor_IAIWorldLocation(ReleasedBlockHead* object, int flags)
{
    object->unk10 = 0;
    BSFixedString_dtor((RefSlot*)object);

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }

    return object;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_IAIWorldLocation

// @f4 0x1400033b0
namespace ns_BSResource_Entry_scalar_deleting_dtor_BSStaticTriShapeDB {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSResource_EntryBase_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* block, bool aligned);

// Releases a block through the default allocator when the low flag bit is set.
void* BSResource_Entry_scalar_deleting_dtor_BSStaticTriShapeDB(void* object, int flags)
{
    BSResource_EntryBase_dtor(object);

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }

    return object;
}
}   // namespace ns_BSResource_Entry_scalar_deleting_dtor_BSStaticTriShapeDB

// @f4 0x140003410
namespace ns_BSResource_Entry_scalar_deleting_dtor_BGSTerrainVisibilityData {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSResource_EntryBase_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* block, bool aligned);

// Releases a block through the default allocator when the low flag bit is set.
void* BSResource_Entry_scalar_deleting_dtor_BGSTerrainVisibilityData(void* object, int flags)
{
    BSResource_EntryBase_dtor(object);

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }

    return object;
}
}   // namespace ns_BSResource_Entry_scalar_deleting_dtor_BGSTerrainVisibilityData

// @f4 0x140003470
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSResource_EntryBase_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* block, bool aligned);

// Releases a block through the default allocator when the low flag bit is set.
void* BSResource_Entry_scalar_deleting_dtor_BSAnimationDBData(void* object, int flags)
{
    BSResource_EntryBase_dtor(object);

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }

    return object;
}

// @f4 0x1400034d0
namespace ns_BSResource_Entry_scalar_deleting_dtor_BSPrecomputedVisibility {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSPrecomputedVisibility_CellVisibilityData_dtor(long* object);
void MemoryManager_UpdateInitState(void* heap, uint32_t* state);
void MemoryManager_Deallocate(void* heap, void* object, bool aligned);
void BSResource_EntryBase_dtor(void* self);
}

void* BSResource_Entry_scalar_deleting_dtor_BSPrecomputedVisibility(void* self, uint32_t flags)
{
    long* object = *reinterpret_cast<long**>(static_cast<uint8_t*>(self) + 0x20);
    if (object && _InterlockedDecrement(object) == 0) {
        BSPrecomputedVisibility_CellVisibilityData_dtor(object);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }

    BSResource_EntryBase_dtor(self);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }

    return self;
}
}   // namespace ns_BSResource_Entry_scalar_deleting_dtor_BSPrecomputedVisibility

// @f4 0x140003580
namespace ns_BSResource_EntryDBTraits_CArgs_scalar_deleting_dtor_BSStaticTriShapeDB {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
void BSResource_EntryBase_dtor(void*);
void BSPrecomputedVisibility_CellVisibilityData_dtor(void*);
void BSFixedString_dtor(void*);
void BSFixedString_operator_assign(void*, void*);

struct S { char pad[0x18]; uint64_t f18; };
void* BSResource_EntryDBTraits_CArgs_scalar_deleting_dtor_BSStaticTriShapeDB(S* self, uint32_t flags)
{
    BSFixedString_dtor(&self->f18);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_scalar_deleting_dtor_BSStaticTriShapeDB

// @f4 0x1400035e0
namespace ns_BSResource_EntryDBTraits_CArgs_scalar_deleting_dtor_BShkbHkxDB {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
void BSResource_EntryBase_dtor(void*);
void BSPrecomputedVisibility_CellVisibilityData_dtor(void*);
void BSFixedString_dtor(void*);
void BSFixedString_operator_assign(void*, void*);

struct S { char pad[8]; uint64_t f08; uint64_t f10; };
void* BSResource_EntryDBTraits_CArgs_scalar_deleting_dtor_BShkbHkxDB(S* self, uint32_t flags)
{
    BSFixedString_dtor(&self->f10);
    BSFixedString_dtor(&self->f08);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_scalar_deleting_dtor_BShkbHkxDB

// @f4 0x140003650
namespace ns_BSPrecomputedVisibility_CellVisibilityData_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSPrecomputedVisibility_CellVisibilityData_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSPrecomputedVisibility_CellVisibilityData_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BSPrecomputedVisibility_CellVisibilityData_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSPrecomputedVisibility_CellVisibilityData_scalar_deleting_dtor

// @f4 0x1400036b0
namespace ns_IAIWorldLocation_scalar_deleting_dtor {
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation() {}

    IAIWorldLocation* IAIWorldLocation_scalar_deleting_dtor(uint32_t deleteFlags);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

IAIWorldLocation* IAIWorldLocation::IAIWorldLocation_scalar_deleting_dtor(uint32_t deleteFlags)
{
    IAIWorldLocation::~IAIWorldLocation();
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_IAIWorldLocation_scalar_deleting_dtor

// @f4 0x140003700
typedef void (*ElementDestructor)(void* element);

void vector_destructor_iterator(void* elements, size_t elementSize, int32_t count, ElementDestructor destroy)
{
    char* end = static_cast<char*>(elements) + count * elementSize;
    while (--count >= 0)
    {
        end -= elementSize;
        destroy(end);
    }
}

// @f4 0x140003780  bsresource/bsresourcestreamer.h:365
namespace ns_BSResource_Streamer_AcquireEntry_BSStaticTriShapeDB {
extern "C" void BSFixedString_operator_assign(void* destination, const void* source);

void* BSResource_Streamer_AcquireEntry_BSStaticTriShapeDB(uint8_t* base, uint8_t* apReq, uint8_t* arArgs)
{
    void** slot = reinterpret_cast<void**>(apReq + 0x38);
    void* value = *slot;

    const uint32_t index = static_cast<uint32_t>(((apReq - base) - 0x40000) >> 6);
    const size_t offset = (static_cast<size_t>(index) + 0xe020) << 5;

    *reinterpret_cast<uint64_t*>(arArgs) =
        *reinterpret_cast<const uint64_t*>(base + offset);
    *reinterpret_cast<uint32_t*>(arArgs + 0x08) =
        *reinterpret_cast<const uint32_t*>(base + offset + 0x08);
    *reinterpret_cast<uint32_t*>(arArgs + 0x0c) =
        *reinterpret_cast<const uint32_t*>(base + offset + 0x0c);
    *reinterpret_cast<uint32_t*>(arArgs + 0x10) =
        *reinterpret_cast<const uint32_t*>(base + offset + 0x10);
    arArgs[0x14] = base[offset + 0x14];

    BSFixedString_operator_assign(arArgs + 0x18, base + 0x18 + offset);
    *slot = 0;
    return value;
}
}   // namespace ns_BSResource_Streamer_AcquireEntry_BSStaticTriShapeDB

// @f4 0x140003800  bsresource/bsresourcestreamer.h:365
namespace ns_BSResource_Streamer_AcquireEntry_BSAnimationDBData {
void BSFixedString_operator_assign(void* dst, const void* src);

unsigned __int64 BSResource_Streamer_AcquireEntry_BSAnimationDBData(char* base, char* apReq, char* arArgs) {
    unsigned __int64 old = *(unsigned __int64*)(apReq + 0x38);
    unsigned __int64 idx = (unsigned int)(((apReq - base - 0x4000) >> 6));
    char* rec = base + idx * 24;
    *(unsigned __int64*)arArgs = *(unsigned __int64*)(rec + 0x1c400);
    BSFixedString_operator_assign(arArgs + 8, rec + 0x1c408);
    BSFixedString_operator_assign(arArgs + 0x10, rec + 0x1c410);
    *(unsigned __int64*)(apReq + 0x38) = 0;
    return old;
}
}   // namespace ns_BSResource_Streamer_AcquireEntry_BSAnimationDBData

// @f4 0x140003890  bscore/bstlocklessqueue.h:218
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BSStaticTriShapeDB {
template <class T, uint32_t N>
class LockFreeRing
{
public:
	void BSTLocklessQueue_PtrMultiProdCons_Add_BSStaticTriShapeDB(T* a_item);

	T*            slots[N];       // 00000
	uint8_t       pad0[0x80];     // 40000
	volatile long readIndex;      // 40080
	uint8_t       pad[0x7C];
	volatile long commitIndex;    // +0x100
	uint8_t       pad2[0x7C];
	volatile long writeIndex;     // +0x180
};

struct RingItem;

template <>
void LockFreeRing<RingItem, 0x8000>::BSTLocklessQueue_PtrMultiProdCons_Add_BSStaticTriShapeDB(RingItem* apElement)
{
	long index = writeIndex;
	for (;;) {
		long next = index + 1;
		if (((readIndex ^ next) & 0x7FFF) == 0) {
			Sleep(0);
			index = writeIndex;
			continue;
		}
		if (_InterlockedCompareExchange(&writeIndex, next, index) == index)
			break;
		index = writeIndex;
	}
	slots[index & 0x7FFF] = apElement;
	long commit = commitIndex;
	while (slots[commit & 0x7FFF]) {
		if (commitIndex == writeIndex)
			break;
		if (_InterlockedCompareExchange(&commitIndex, commit + 1, commit) != commit)
			break;
		commit = commitIndex;
	}
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BSStaticTriShapeDB

// @f4 0x140003960  bscore/bstlocklessqueue.h:218
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BSAnimationDBData {
// src: PC_PDB_2019 0x140003960

typedef struct
{
    void*    m_slots[2048];
    char     pad0[0x80];
    volatile long m_tail;
    char     pad1[0x7c];
    volatile long m_outHead;
    char     pad2[0x7c];
    volatile long m_head;
    char     pad3[0x80];
} AddQueue;

extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_BSAnimationDBData(AddQueue* q, void* apElement)
{
    AddQueue& self = *q;
    long head = self.m_head;
    for (;;)
    {
        long next = head + 1;
        if (((self.m_tail ^ next) & 0x7ff) == 0)
        {
            Sleep(0);
            head = self.m_head;
            continue;
        }
        if (_InterlockedCompareExchange((long*)&self.m_head, next, head) == head)
            break;
        head = self.m_head;
    }
    self.m_slots[head & 0x7ff] = apElement;
    long outHead = self.m_outHead;
    while (self.m_slots[outHead & 0x7ff] != 0)
    {
        if (self.m_outHead == self.m_head)
            break;
        if (_InterlockedCompareExchange((long*)&self.m_outHead, outHead + 1, outHead) != outHead)
            break;
        outHead = self.m_outHead;
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BSAnimationDBData

// @f4 0x140003b00  bsresource/BSResourceEntryDB.h:615
// The record whose member at +0x20 is handed on.
struct Record03b00
{
	void* unk00;     // 00
	void* unk08;     // 08
	void* unk10;     // 10
	void* unk18;     // 18
	void* m_member;  // 20
};

// The first argument: a handle passed by value, with a destructor; this callback does not use it.
struct Context03b00
{
	void* m_value;  // 00

	~Context03b00() {}
};

void BSStaticTriShapeDB_DBTraits_Create(void* a_first, void* a_second, void* a_third, void** a_member);

// A callback: drops its first argument, hands the next three on with the address of the record's member at +0x20.
void BSResource_EntryDBBase_CallFactoryCreate_BSStaticTriShapeDB(Context03b00 a_context, void* a_first, void* a_second, void* a_third, Record03b00* a_record)
{
	BSStaticTriShapeDB_DBTraits_Create(a_first, a_second, a_third, &a_record->m_member);
}

// @f4 0x140003b30  bsresource/BSResourceEntryDB.h:620
// addr: 0x14000dcf0
// src: reasoned name

extern "C" void BShkbHkxDB_DBTraits_Create(void*, void*, void*, void*, void*);

void BSResource_EntryDBBase_CallFactoryCreate_BShkbHkxDB(void* a, void* b, void* c, void* d, char* e)
{
    BShkbHkxDB_DBTraits_Create(b, c, d, e + 0x20, e + 0x28);
    goto done;
done:;
}

// @f4 0x140003e70  bssystem/bstcreatefactory.h:79
namespace ns_BSTCreateFactoryManager_BSFixedString_IAIWorldLocation_16_Create {
class BSFixedString;
class FactoryManager;

FactoryManager* BSTSingletonImplicit_QInstance_IAIWorldLocation();
FactoryCreator* BSTFactoryManager_GetFactory_IAIWorldLocation(FactoryManager* manager, const BSFixedString& name);

// src: reasoned name (singleton creator table lookup by name, then the creator's Create slot)
void* CreateByName(const BSFixedString& arIdentifier)
{
    void* result = 0;
    FactoryCreator* creator = BSTFactoryManager_GetFactory_IAIWorldLocation(BSTSingletonImplicit_QInstance_IAIWorldLocation(), arIdentifier);
    if (creator)
        result = creator->Create();
    return result;
}
}   // namespace ns_BSTCreateFactoryManager_BSFixedString_IAIWorldLocation_16_Create

// @f4 0x140003ec0  bscore/MemoryManager.h:173
namespace ns_MemoryManager_Deallocate_BGSAIWorldLocation {
class MemoryManager;

void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

// src: Reasoned from MemoryManager::Deallocate and its callers.
void FreeUnalignedMemory(MemoryManager* manager, void* apMem)
{
    MemoryManager_Deallocate(manager, apMem, false);
}
}   // namespace ns_MemoryManager_Deallocate_BGSAIWorldLocation

// @f4 0x140003ed0  bssystem/BSTSmartPointer.h:570
// Drops the count by one and returns the value after the drop.
int BSIntrusiveRefCounted_DecRef(std::atomic<int> *pReferenceCount)
{
    return --*pReferenceCount;
}

// @f4 0x140003ee0  bsresource/bsresourcestreambase.h:69
// Block whose word at offset 0x0C holds a reference count in its upper 20 bits.
struct RefCountedHandle
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    volatile long refCountAndFlags;  // 0C
};

// Drops one reference and returns the remaining reference count.
int BSResource_StreamBase_DecRef(RefCountedHandle* handle)
{
    long current = handle->refCountAndFlags;
    long expected;
    long released;
    do {
        expected = current;
        released = expected - 0x1000;
        current = _InterlockedCompareExchange(&handle->refCountAndFlags, released, expected);
    } while (current != expected);
    return released & 0xfffff000;
}

// @f4 0x140003f10  bsresource/bsresourceentrycache.h:796
namespace ns_BSResource_REntryCache_Destroy_BSStaticTriShapeDB {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSResource_EntryBase_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// Runs the finaliser and hands the block to the default allocator.
void BSResource_REntryCache_Destroy_BSStaticTriShapeDB(void* unused, void* apEntry)
{
    if (apEntry == nullptr)
        return;

    BSResource_EntryBase_dtor(apEntry);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apEntry, false);
}
}   // namespace ns_BSResource_REntryCache_Destroy_BSStaticTriShapeDB

// @f4 0x140003f60  bsresource/bsresourceentrycache.h:796
namespace ns_BSResource_REntryCache_Destroy_BGSTerrainVisibilityData {
struct MemoryManager;
struct EntryOwner;
struct OwnedEntry;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSResource_EntryBase_dtor(OwnedEntry* entry);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

void BSResource_REntryCache_Destroy_BGSTerrainVisibilityData(EntryOwner* owner, OwnedEntry* apEntry)
{
    if (apEntry)
    {
        BSResource_EntryBase_dtor(apEntry);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apEntry, false);
    }
}
}   // namespace ns_BSResource_REntryCache_Destroy_BGSTerrainVisibilityData

// @f4 0x140003fb0  bsresource/bsresourceentrycache.h:796
namespace ns_BSResource_REntryCache_Destroy_BSAnimationDBData {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSResource_EntryBase_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// Runs the finaliser and hands the block to the default allocator.
void BSResource_REntryCache_Destroy_BSAnimationDBData(void* unused, void* apEntry)
{
    if (apEntry == nullptr)
        return;

    BSResource_EntryBase_dtor(apEntry);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apEntry, false);
}
}   // namespace ns_BSResource_REntryCache_Destroy_BSAnimationDBData

// @f4 0x140004050  bsresource/BSResourceEntryDB.h:1569
namespace ns_BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force {
// Handle whose state lives in the top three bits of its word at +0x0c.
struct PendingHandleWord
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t state0c;
};

// Result of the lookup: two pointers and a word.
struct LookupFound
{
    void*    pointer00;
    void*    pointer08;
    uint64_t unk10;
};

// Scoped text held while the handle is looked up.
struct LookupText
{
    void* data;
};

// Scratch space of one lookup: the found handle followed by its text.
struct LookupScratch
{
    LookupFound found;
    LookupText  text;
};

// Reference slot released by the shared release routine; it is declared and
// defined in this unit.
struct RefSlot;

typedef void RefReleaseFn(RefSlot* slot);
extern RefReleaseFn BSFixedString_dtor;

// Shape of the shared text constructor.
typedef void TextInitFn(LookupText* text, const char* source);
extern TextInitFn BSFixedString_ctor;

void* BSResource_Streamer_PopMatchingEntry_BSStaticTriShapeDB(uint8_t* arena, PendingHandleWord* object, LookupFound* found);
void BSResource_EntryDBBase_LoadEntryFromQueue_BSStaticTriShapeDB(uint8_t* arena, PendingHandleWord* object, LookupFound* found, bool flag);

// Moves the handle out of its pending state; non-zero when it ends up free.
uint32_t BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(uint8_t* arena, PendingHandleWord** arHandle)
{
    PendingHandleWord* object = *arHandle;
    uint32_t result = 0;

    uint32_t state = object->state0c & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        uint8_t* handleArena = arena + 0x100;

        LookupScratch scratch;
        BSFixedString_ctor((LookupText*)&scratch.text, (const char*)arHandle);

        if (BSResource_Streamer_PopMatchingEntry_BSStaticTriShapeDB(handleArena + 0x100, object, &scratch.found) != nullptr)
            BSResource_EntryDBBase_LoadEntryFromQueue_BSStaticTriShapeDB(handleArena, object, &scratch.found, false);

        BSFixedString_dtor((RefSlot*)&scratch.text);

        state = object->state0c & 0x70000000;
        if (state != 0x30000000 && state != 0x40000000)
            result = 1;
    }

    return result;
}
}   // namespace ns_BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force

// @f4 0x1400040f0  bsresource/BSResourceEntryDB.h:1569
namespace ns_BSResource_EntryDB_BShkbHkxDB_DBTraits_Force {
// Handle whose state lives in the top three bits of its word at +0x0c.
struct HandleStateWord
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t state0c;
};

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* arena, HandleStateWord* object);

// Moves the handle out of its pending state; non-zero when it ends up free.
uint32_t BSResource_EntryDB_BShkbHkxDB_DBTraits_Force(uint8_t* arena, HandleStateWord** arHandle)
{
    HandleStateWord* object = *arHandle;
    uint32_t result = 0;

    uint32_t state = object->state0c & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(arena + 0x100, object);

        state = object->state0c & 0x70000000;
        if (state != 0x30000000 && state != 0x40000000)
            result = 1;
    }

    return result;
}
}   // namespace ns_BSResource_EntryDB_BShkbHkxDB_DBTraits_Force

// @f4 0x1400041b0  bsresource/BSResourceEntryDB.h:754
namespace ns_BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB {
extern "C" {
void* BShkbHkxDBUtils_QhkxDBDataName();
void BSFixedString_ctor_2(uint64_t* state, void* context);
void BSFixedString_ctor(uint64_t* state);
void* BSResource_Streamer_PopMatchingEntry_BSAnimationDBData(void* table, const void* key, void** result);
void BSResource_EntryDBBase_LoadEntryFromQueue_BShkbHkxDB(void* self, const void* key, void** result, uint32_t flags);
void BSFixedString_dtor(uint64_t* state);
}

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* self, const void* apEntry)
{
    struct {
        void* result;
        uint64_t contextState;
        uint64_t state;
    } cargs;

    cargs.result = 0;
    BSFixedString_ctor_2(&cargs.contextState, BShkbHkxDBUtils_QhkxDBDataName());
    BSFixedString_ctor(&cargs.state);

    if (BSResource_Streamer_PopMatchingEntry_BSAnimationDBData(static_cast<uint8_t*>(self) + 0x100, apEntry, &cargs.result)) {
        BSResource_EntryDBBase_LoadEntryFromQueue_BShkbHkxDB(self, apEntry, &cargs.result, 0);
    }

    BSFixedString_dtor(&cargs.state);
    BSFixedString_dtor(&cargs.contextState);
}
}   // namespace ns_BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB

// @f4 0x140004270  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSAIWorldLocation_2 {

struct HashTable {
    uint32_t field_0;
    uint32_t bucketCount;
    uint64_t m_next;
    HashEntry* end;
};

// Walks the bucket chain selected by the hash and returns the entry whose key matches.
HashEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSAIWorldLocation_2(HashTable* table, HashEntry* apTable, uint32_t aHashValue, uint64_t* aKey)
{
    HashEntry* found = 0;
    if (apTable != 0) {
        HashEntry* entry = &apTable[(table->bucketCount - 1) & aHashValue];
        if (entry != 0 && entry->next != 0) {
            HashEntry* node = entry;
            do {
                if (node->key == *aKey) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != 0 && node != table->end);
        }
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSAIWorldLocation_2

// @f4 0x1400042d0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_IAIWorldLocation {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);

struct HashEntry140 {
    uint64_t key;
    uint64_t value;
    HashEntry140* next;
};

struct HashTable140 {
    uint32_t size;
    uint32_t capacity;
    uint64_t reserved;
    HashEntry140* sentinel;
    uint8_t storage[0x180];
    HashEntry140* buckets;
};

bool FUN_140(HashTable140* table, const uint64_t* aKey, uint64_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);

    HashEntry140* buckets = table->buckets;
    HashEntry140* match = 0;
    if (buckets) {
        HashEntry140* entry = buckets + ((table->capacity - 1) & hash);
        if (entry && entry->next) {
            const uint64_t searchKey = *aKey;
            do {
                if (entry->key == searchKey) {
                    match = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }

    const bool found = match != 0;
    if (found)
        *aValue = match->value;
    return found;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_IAIWorldLocation

// @f4 0x140004370  bssystem/bstfactory.h:124
namespace ns_BSTFactoryManager_GetFactory_IAIWorldLocation {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

struct Entry { uint64_t key; void* value; Entry* next; };

struct Table {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry* sentinel;
    uint8_t pad18[0x180];
    Entry* entries;

    __forceinline Entry* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x8];
    Table table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue(Owner* table, const uint64_t& arName)
{
    void* value = 0;
    Entry* e = table->table.find(arName);
    if (e)
        value = e->value;
    return value;
}
}   // namespace ns_BSTFactoryManager_GetFactory_IAIWorldLocation

// @f4 0x140004470  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_BSFixedString_Hash_BGSAIWorldLocation {
// Hashes one 64-bit value and stores the result through the first pointer.
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t value, uint32_t seed);

// Hashes the value the caller points at, starting from a zero seed.
uint32_t BSTScatterTableDefaultHashPolicy_BSFixedString_Hash_BGSAIWorldLocation(void* unused, const uint64_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    return hash;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_BSFixedString_Hash_BGSAIWorldLocation

// @f4 0x1400044c0  bscore/bstintrusiverbtree.h:94
namespace ns_BSTIntrusiveRBTree_Insert_BSStaticTriShapeDB {
namespace BSStaticTriShapeDB { struct CpuBuffer; struct DBTraits {}; }

namespace BSResource {
template <class T, class U> class Entry {};
template <class T> class EntryDB {};
template <class T, class U> struct EntryDBTraits { struct CArgs {}; };
template <class T, class U> class RHandleType {};

template <class HandleT, uint32_t N>
struct StreamerTraits {
    struct StreamRequest {
        uint64_t KeyHigh;
        uint64_t KeyLow;
        StreamRequest* pLeft;
        StreamRequest* pRight;
        StreamRequest** ppRoot;
        uint64_t ParentAndBlack;
        StreamRequest** ppTableSlot;
        void* pEntry;
    };

    struct StreamRequestKey {
        const StreamRequest* pReq;

        explicit StreamRequestKey(const StreamRequest* req) : pReq(req) {}

        bool operator<(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow < o.pReq->KeyLow)) | (pReq->KeyHigh < o.pReq->KeyHigh);
        }

        bool operator>(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow > o.pReq->KeyLow)) | (pReq->KeyHigh > o.pReq->KeyHigh);
        }
    };

    struct RBTNodeAccess {
        static StreamRequest* GetLeftChild(const StreamRequest* n) { return n->pLeft; }
        static StreamRequest* GetRightChild(const StreamRequest* n) { return n->pRight; }
        static void SetLeftChild(StreamRequest* n, StreamRequest* c) { n->pLeft = c; }
        static void SetRightChild(StreamRequest* n, StreamRequest* c) { n->pRight = c; }
        static StreamRequest* GetParent(const StreamRequest* n) {
            return reinterpret_cast<StreamRequest*>(n->ParentAndBlack & ~static_cast<uintptr_t>(1));
        }
        static bool IsRed(const StreamRequest* n) {
            return (~n->ParentAndBlack & 1) != 0;
        }
        static StreamRequestKey GetKey(const StreamRequest* n);
    };
};

}  // namespace BSResource

typedef BSResource::StreamerTraits<
    BSResource::RHandleType<
        BSResource::Entry<
            BSStaticTriShapeDB::CpuBuffer*,
            BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits, BSResource::EntryDB<BSStaticTriShapeDB::DBTraits> >::CArgs>,
        BSResource::EntryDB<BSStaticTriShapeDB::DBTraits> >,
    16384> Traits;

extern "C" const Traits::StreamRequest BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB;

template <>
inline Traits::StreamRequestKey Traits::RBTNodeAccess::GetKey(const Traits::StreamRequest* n) {
    return n ? StreamRequestKey(n) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB);
}

template <class Node, class Key, class Access>
class BSTIntrusiveRBTree {
    struct LeftRight {};
    struct RightLeft {};

    template <class Dir>
    static bool ResolveInsertUpwards(Node*& arpTreeRoot, Node*& apCurrent, Node*& apParent, Node* apGrandParent);

public:
    static void Insert(Node*& arpTreeRoot, Node* apInsertNode, Node*& arpCurrent);
};

// src: PC_PDB_2019 0x1400044c0
template <>
void BSTIntrusiveRBTree<
    Traits::StreamRequest,
    Traits::StreamRequestKey,
    Traits::RBTNodeAccess>::Insert(
    Traits::StreamRequest*& arpTreeRoot,
    Traits::StreamRequest* apInsertNode,
    Traits::StreamRequest*& arpCurrent) {
    if (!arpTreeRoot) {
        apInsertNode->ParentAndBlack = 1;
        apInsertNode->ppRoot = &arpTreeRoot;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        arpTreeRoot = apInsertNode;
        arpCurrent = apInsertNode;
        return;
    }

    Traits::StreamRequest* pparent;
    Traits::StreamRequest* pcurrent = arpTreeRoot;
    const Traits::StreamRequestKey& insertKey = Traits::RBTNodeAccess::GetKey(apInsertNode);
    bool found = false;
    do {
        pparent = pcurrent;
        const Traits::StreamRequestKey& curKey = Traits::RBTNodeAccess::GetKey(pcurrent);
        if (insertKey < curKey) {
            pcurrent = pcurrent->pLeft;
        } else if (insertKey > curKey) {
            pcurrent = pcurrent->pRight;
        } else {
            arpCurrent = pcurrent;
            found = true;
        }
    } while (pcurrent && !found);

    if (!found) {
        Traits::StreamRequest* cur = apInsertNode;
        Traits::StreamRequest* par = pparent;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        apInsertNode->ParentAndBlack = reinterpret_cast<uintptr_t>(par) & ~static_cast<uintptr_t>(1);
        cur->ppRoot = &arpTreeRoot;
        if (insertKey < Traits::RBTNodeAccess::GetKey(par)) {
            par->pLeft = apInsertNode;
        } else {
            par->pRight = apInsertNode;
        }
        if (Traits::RBTNodeAccess::IsRed(par)) {
            for (;;) {
                Traits::StreamRequest* grandParent = Traits::RBTNodeAccess::GetParent(par);
                bool done = (par == grandParent->pLeft)
                    ? ResolveInsertUpwards<LeftRight>(arpTreeRoot, cur, pparent, grandParent)
                    : ResolveInsertUpwards<RightLeft>(arpTreeRoot, cur, pparent, grandParent);
                if (done) {
                    break;
                }
                par = pparent;
            }
        }
        arpCurrent = apInsertNode;
    }
}
}   // namespace ns_BSTIntrusiveRBTree_Insert_BSStaticTriShapeDB

// @f4 0x1400046b0  bscore/bstintrusiverbtree.h:94
namespace ns_BSTIntrusiveRBTree_Insert_BSAnimationDBData {
class BSAnimationDBData;
namespace BShkbHkxDB { struct DBTraits {}; }

namespace BSResource {
template <class T, class U> class Entry {};
template <class T> class EntryDB {};
template <class T, class U> struct EntryDBTraits { struct CArgs {}; };
template <class T, class U> class RHandleType {};

template <class HandleT, uint32_t N>
struct StreamerTraits {
    struct StreamRequest {
        uint64_t KeyHigh;
        uint64_t KeyLow;
        StreamRequest* pLeft;
        StreamRequest* pRight;
        StreamRequest** ppRoot;
        uint64_t ParentAndBlack;
        StreamRequest** ppTableSlot;
        void* pEntry;
    };

    struct StreamRequestKey {
        const StreamRequest* pReq;

        explicit StreamRequestKey(const StreamRequest* req) : pReq(req) {}

        bool operator<(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow < o.pReq->KeyLow)) | (pReq->KeyHigh < o.pReq->KeyHigh);
        }

        bool operator>(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow > o.pReq->KeyLow)) | (pReq->KeyHigh > o.pReq->KeyHigh);
        }
    };

    struct RBTNodeAccess {
        static StreamRequest* GetLeftChild(const StreamRequest* n) { return n->pLeft; }
        static StreamRequest* GetRightChild(const StreamRequest* n) { return n->pRight; }
        static void SetLeftChild(StreamRequest* n, StreamRequest* c) { n->pLeft = c; }
        static void SetRightChild(StreamRequest* n, StreamRequest* c) { n->pRight = c; }
        static StreamRequest* GetParent(const StreamRequest* n) {
            return reinterpret_cast<StreamRequest*>(n->ParentAndBlack & ~static_cast<uintptr_t>(1));
        }
        static bool IsRed(const StreamRequest* n) {
            return (~n->ParentAndBlack & 1) != 0;
        }
        static StreamRequestKey GetKey(const StreamRequest* n);
    };
};

}  // namespace BSResource

typedef BSResource::StreamerTraits<
    BSResource::RHandleType<
        BSResource::Entry<
            BSAnimationDBData*,
            BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>,
        BSResource::EntryDB<BShkbHkxDB::DBTraits> >,
    1024> Traits;

extern "C" const Traits::StreamRequest BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData;

template <>
inline Traits::StreamRequestKey Traits::RBTNodeAccess::GetKey(const Traits::StreamRequest* n) {
    return n ? StreamRequestKey(n) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData);
}

template <class Node, class Key, class Access>
class BSTIntrusiveRBTree {
    struct LeftRight {};
    struct RightLeft {};

    template <class Dir>
    static bool ResolveInsertUpwards(Node*& arpTreeRoot, Node*& apCurrent, Node*& apParent, Node* apGrandParent);

public:
    static void Insert(Node*& arpTreeRoot, Node* apInsertNode, Node*& arpCurrent);
};

// src: PC_PDB_2019 0x1400046b0
template <>
void BSTIntrusiveRBTree<
    Traits::StreamRequest,
    Traits::StreamRequestKey,
    Traits::RBTNodeAccess>::Insert(
    Traits::StreamRequest*& arpTreeRoot,
    Traits::StreamRequest* apInsertNode,
    Traits::StreamRequest*& arpCurrent) {
    if (!arpTreeRoot) {
        apInsertNode->ParentAndBlack = 1;
        apInsertNode->ppRoot = &arpTreeRoot;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        arpTreeRoot = apInsertNode;
        arpCurrent = apInsertNode;
        return;
    }

    Traits::StreamRequest* pparent;
    Traits::StreamRequest* pcurrent = arpTreeRoot;
    const Traits::StreamRequestKey& insertKey = Traits::RBTNodeAccess::GetKey(apInsertNode);
    bool found = false;
    do {
        pparent = pcurrent;
        const Traits::StreamRequestKey& curKey = Traits::RBTNodeAccess::GetKey(pcurrent);
        if (insertKey < curKey) {
            pcurrent = pcurrent->pLeft;
        } else if (insertKey > curKey) {
            pcurrent = pcurrent->pRight;
        } else {
            arpCurrent = pcurrent;
            found = true;
        }
    } while (pcurrent && !found);

    if (!found) {
        Traits::StreamRequest* cur = apInsertNode;
        Traits::StreamRequest* par = pparent;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        apInsertNode->ParentAndBlack = reinterpret_cast<uintptr_t>(par) & ~static_cast<uintptr_t>(1);
        cur->ppRoot = &arpTreeRoot;
        if (insertKey < Traits::RBTNodeAccess::GetKey(par)) {
            par->pLeft = apInsertNode;
        } else {
            par->pRight = apInsertNode;
        }
        if (Traits::RBTNodeAccess::IsRed(par)) {
            for (;;) {
                Traits::StreamRequest* grandParent = Traits::RBTNodeAccess::GetParent(par);
                bool done = (par == grandParent->pLeft)
                    ? ResolveInsertUpwards<LeftRight>(arpTreeRoot, cur, pparent, grandParent)
                    : ResolveInsertUpwards<RightLeft>(arpTreeRoot, cur, pparent, grandParent);
                if (done) {
                    break;
                }
                par = pparent;
            }
        }
        arpCurrent = apInsertNode;
    }
}
}   // namespace ns_BSTIntrusiveRBTree_Insert_BSAnimationDBData

// @f4 0x1400048a0  bscore/MemoryManager.h:561
namespace ns_MemoryManager_Instance {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* allocator, int* lockState);

// Hands out the allocator instance, taking its lock first unless it is already set up.
void* MemoryManager_Instance()
{
    void* allocator = &MemoryManager_Instance_cbuffer;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return allocator;
}
}   // namespace ns_MemoryManager_Instance

// @f4 0x140004c30  bscore/bsautolock.h:44
namespace ns_BSAutoLockDefaultPolicy_BSNonReentrantSpinLock_Lock {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct BSNonReentrantSpinLock {
    volatile long lockWord;

    void BSAutoLockDefaultPolicy_BSNonReentrantSpinLock_Lock();
};

void BSNonReentrantSpinLock::BSAutoLockDefaultPolicy_BSNonReentrantSpinLock_Lock()
{
    uint32_t attempts = 0;
    while (_InterlockedCompareExchange(&lockWord, 1, 0) != 0) {
        unsigned long milliseconds;
        if (attempts < 10000) {
            ++attempts;
            milliseconds = 0;
        } else {
            milliseconds = 1;
        }
        Sleep(milliseconds);
    }
    _mm_mfence();
}
}   // namespace ns_BSAutoLockDefaultPolicy_BSNonReentrantSpinLock_Lock

// @f4 0x140004c90  bscore/BSNonReentrantSpinLock.h:53
namespace ns_BSNonReentrantSpinLock_Lock {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// Spins until the lock's owning-thread word is claimed, backing off through Sleep:
// yields while spinning, sleeps a millisecond once the spin budget is spent.
void BSNonReentrantSpinLock_Lock(BSSpinLock* lock)
{
    uint32_t spinCount = 0;
    while (_InterlockedCompareExchange((long*)&lock->owningThread, 1, 0) != 0) {
        if (spinCount < 10000) {
            ++spinCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();
}
}   // namespace ns_BSNonReentrantSpinLock_Lock

// @f4 0x140004d30  bscore/bstlocklessqueue.h:289
// Lock-free bounded ring queue: claim a slot at the head index with a CAS,
// detach the entry, then advance the reclaim index while released slots are empty.
// src: reasoned name
struct RingQueue {
    void* slots[32768];
    volatile long head;
    char pad1[124];
    volatile long reclaim;
    char pad2[124];
    volatile long tail;
};

void* RingQueuePop(RingQueue* q)
{
    long head = q->head;
    long tail = q->tail;
    for (;;) {
        if (head == tail)
            return nullptr;
        if (_InterlockedCompareExchange(&q->head, head + 1, head) == head)
            break;
        head = q->head;
        tail = q->tail;
    }

    void** slot = q->slots + ((unsigned long)head & 0x7fff);
    void* item = *slot;
    *slot = nullptr;

    long n = q->reclaim;
    for (;;) {
        if (q->slots[q->reclaim & 0x7fff] != nullptr)
            break;
        if (q->reclaim == q->head)
            break;
        if (_InterlockedCompareExchange(&q->reclaim, n + 1, n) != n)
            break;
        n = q->reclaim;
    }
    return item;
}

// @f4 0x140004df0  bscore/bstlocklessqueue.h:289
struct RingQueueCursor {
    __declspec(align(128)) volatile long sequence;
};

struct PointerRingQueue {
    static const uint32_t capacity = 2048;
    void* slots[capacity];
    RingQueueCursor readClaimed;
    RingQueueCursor readCompleted;
    RingQueueCursor writeCompleted;
};

// src: reasoned name from claiming a readable ring slot and advancing the completed reads.
void* PopPointerRingQueue(PointerRingQueue* queue)
{
    const uint32_t slotMask = PointerRingQueue::capacity - 1;
    long claimed = queue->readClaimed.sequence;
    while (claimed != queue->writeCompleted.sequence) {
        const long next = static_cast<long>(static_cast<uint32_t>(claimed) + 1);
        if (_InterlockedCompareExchange(&queue->readClaimed.sequence, next, claimed) == claimed) {
            const uint32_t index = static_cast<uint32_t>(claimed) & slotMask;
            void*& slot = queue->slots[index];
            void* item = slot;
            slot = nullptr;

            long completed = queue->readCompleted.sequence;
            while (!queue->slots[static_cast<uint32_t>(queue->readCompleted.sequence) & slotMask]) {
                if (queue->readCompleted.sequence == queue->readClaimed.sequence) {
                    break;
                }
                const long nextCompleted = static_cast<long>(static_cast<uint32_t>(completed) + 1);
                if (_InterlockedCompareExchange(&queue->readCompleted.sequence, nextCompleted, completed) != completed) {
                    break;
                }
                completed = queue->readCompleted.sequence;
            }
            return item;
        }
        claimed = queue->readClaimed.sequence;
    }

    return nullptr;
}

// @f4 0x140004eb0  bscore/BSTScatterTable.h:148
// Empty function. // src: reasoned name

void __stdcall NoOp()
{
}

// @f4 0x140004ec0  bsresource/bsresourcestreamer.h:653
namespace ns_BSResource_Streamer_PopMatchingEntry_BSStaticTriShapeDB {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// One entry of the store: a tree node whose slot points back into the store's
// bucket array, and whose next pointer links the release list.
struct StoreEntry
{
    uint8_t unk00[0x10]; // 00
    StoreEntry* unk10;   // 10
    StoreEntry* next;    // 18
    uint8_t unk20[0x10]; // 20
    void** slot;         // 30
    uint64_t key;        // 38
};

// The store: open-addressed buckets, the lock and the bookkeeping behind it.
struct Store
{
    uint8_t unk00000[0x240400]; // 000000
    BSSpinLock lock;            // 240400
    uint8_t unk240408[0x88];    // 240408
    StoreEntry* reserved;       // 240490
    StoreEntry* empty;          // 240498
    uint32_t liveCount;         // 2404A0
};

void BSResource_Streamer_ConsumeToSchedule_BSStaticTriShapeDB(Store* store, StoreEntry** released);
StoreEntry* BSResource_Streamer_TableFind_BSStaticTriShapeDB(Store* store, uint64_t handle);
uint64_t BSResource_Streamer_AcquireEntry_BSStaticTriShapeDB(Store* store, StoreEntry* entry, void* out);
StoreEntry* BSTIntrusiveRBTree_Iterate_BSStaticTriShapeDB(StoreEntry* entry);
void BSTIntrusiveRBTree_Remove_BSStaticTriShapeDB(StoreEntry* entry);
void BSResource_Streamer_ReleaseRequestList_BSStaticTriShapeDB(Store* store, StoreEntry** released);

// Flushes the pending entries into the buckets, then retires the one entry that
// belongs to the given handle and hands it, with everything the flush could not
// place, to the release pass.
uint64_t BSResource_Streamer_PopMatchingEntry_BSStaticTriShapeDB(Store* store, uint64_t apEntry, void* arArgsResult)
{
    uint64_t key = 0;
    StoreEntry* released = 0;
    BSResource_Streamer_ConsumeToSchedule_BSStaticTriShapeDB(store, &released);

    BSSpinLock* lock = &store->lock;
    uint32_t spins = 0;
    while (_InterlockedCompareExchange(&lock->owningThread, 1, 0) != 0)
    {
        if (spins < 10000)
        {
            ++spins;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
    _mm_mfence();

    StoreEntry* entry = BSResource_Streamer_TableFind_BSStaticTriShapeDB(store, apEntry);
    if (entry)
    {
        key = BSResource_Streamer_AcquireEntry_BSStaticTriShapeDB(store, entry, arArgsResult);
        if (entry == store->reserved)
            store->reserved = BSTIntrusiveRBTree_Iterate_BSStaticTriShapeDB(entry);
        BSTIntrusiveRBTree_Remove_BSStaticTriShapeDB(entry);
        *entry->slot = (&store->empty)[0];
        StoreEntry* previous = released;
        entry->slot = 0;
        --store->liveCount;
        released = entry;
        entry->next = previous;
    }

    if (lock)
    {
        _mm_mfence();
        _InterlockedExchange(&lock->owningThread, 0);
    }

    BSResource_Streamer_ReleaseRequestList_BSStaticTriShapeDB(store, &released);
    return key;
}
}   // namespace ns_BSResource_Streamer_PopMatchingEntry_BSStaticTriShapeDB

// @f4 0x140004fe0  bsresource/bsresourcestreamer.h:653
namespace ns_BSResource_Streamer_PopMatchingEntry_BSAnimationDBData {
// Sleep is the Win32 one, reached through the import table.
extern "C" __declspec(dllimport) void Sleep(unsigned long milliseconds);

// One entry of the pool's hash index.
struct PoolNode {
    char pad00[0x10];
    PoolNode* left;        // 0x10
    PoolNode* right;       // 0x18
    char pad20[0x10];
    PoolNode** bucket;     // 0x30
    uint64_t key;          // 0x38
};

// The 24-byte payload stored for each entry.
struct PoolValue {
    uint64_t words[3];
};

extern "C" void BSResource_Streamer_ConsumeToSchedule_BSAnimationDBData(void* owner, PoolNode** removed);
extern "C" PoolNode* BSResource_Streamer_TableFind_BSAnimationDBData(void* owner, uint64_t key);
extern "C" uint64_t BSResource_Streamer_AcquireEntry_BSAnimationDBData(void* owner, PoolNode* node, PoolValue* value);
extern "C" PoolNode* BSTIntrusiveRBTree_Iterate_BSAnimationDBData(PoolNode* node);
extern "C" void BSTIntrusiveRBTree_Remove_BSAnimationDBData(PoolNode* node);
extern "C" void BSResource_Streamer_ReleaseRequestList_BSAnimationDBData(void* owner, PoolNode** removed);

// A fixed-size, keyed pool: a spin-locked open-addressed index over a pool of entries that are also threaded
// through an ordered tree.  src: reasoned name
class PoolMap {
public:
    uint64_t Remove(uint64_t key, PoolValue* value);

private:
    char pad00000[0x22400];
    BSSpinLock lock;       // 0x22400
    char pad22408[0x88];
    PoolNode* root;        // 0x22490
    PoolNode* sentinel;    // 0x22498
    uint32_t count;        // 0x224a0
};

uint64_t PoolMap::Remove(uint64_t apEntry, PoolValue* arArgsResult)
{
    uint64_t result = 0;
    PoolNode* pdead = NULL;
    BSResource_Streamer_ConsumeToSchedule_BSAnimationDBData(this, &pdead);

    BSSpinLock* lock = &this->lock;
    uint32_t spin = 0;
    if (_InterlockedCompareExchange((long*)&lock->owningThread, 1, 0) != 0) {
        do {
            if (spin < 10000) {
                ++spin;
                Sleep(0);
            } else {
                Sleep(1);
            }
        } while (_InterlockedCompareExchange((long*)&lock->owningThread, 1, 0) != 0);
    }
    _mm_mfence();

    PoolNode* node = BSResource_Streamer_TableFind_BSAnimationDBData(this, apEntry);
    if (node) {
        result = BSResource_Streamer_AcquireEntry_BSAnimationDBData(this, node, arArgsResult);
        if (node == root)
            root = BSTIntrusiveRBTree_Iterate_BSAnimationDBData(node);
        BSTIntrusiveRBTree_Remove_BSAnimationDBData(node);

        // The index leaves a tombstone behind, the entry goes back through the pending list.
        PoolNode*& tombstone = sentinel;
        *node->bucket = tombstone;
        PoolNode* old = pdead;
        node->bucket = NULL;
        --count;
        pdead = node;
        node->right = old;
    }

    // Release the guard; a null lock is a no-op.
    if (lock) {
        _mm_mfence();
        _InterlockedExchange((long*)&lock->owningThread, 0);
    }

    BSResource_Streamer_ReleaseRequestList_BSAnimationDBData(this, &pdead);
    return result;
}
}   // namespace ns_BSResource_Streamer_PopMatchingEntry_BSAnimationDBData

// @f4 0x140005140  bsresource/bsresourceentryqueue.h:47
namespace ns_BSResource_EntryQueue_Push_BSStaticTriShapeDB {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long millis);

// A node in the guarded link list; the slot that links the next node sits at +0x18.
struct LinkNode {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    LinkNode* next;         // +0x18
};

// The guarded list this function appends to (stand-in until include/ has it: Q5).
struct LinkQueue {
    BSSpinLock lock;        // +0x00 owningThread is the acquire/release word
    LinkNode* head;         // +0x08
    LinkNode** tail;        // +0x10 slot the next node is linked into
};

void BSResource_EntryQueue_Push_BSStaticTriShapeDB(LinkQueue* queue, LinkNode* apEntry)
{
    if (!apEntry) return;

    unsigned long count = 0;
    while (_InterlockedCompareExchange((long*)&queue->lock.owningThread, 1, 0) != 0) {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }

    _mm_mfence();
    *queue->tail = apEntry;
    queue->tail = &apEntry->next;
    _mm_mfence();

    _InterlockedExchange((long*)&queue->lock.owningThread, 0);
}
}   // namespace ns_BSResource_EntryQueue_Push_BSStaticTriShapeDB

// @f4 0x1400051e0  bsresource/bsresourceentryqueue.h:47
namespace ns_BSResource_EntryQueue_Push_BGSTerrainVisibilityData {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long millis);

// A node in the guarded link list; the slot that links the next node sits at +0x18.
struct LinkNode {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    LinkNode* next;         // +0x18
};

// The guarded list this function appends to (stand-in until include/ has it: Q5).
struct LinkQueue {
    BSSpinLock lock;        // +0x00 owningThread is the acquire/release word
    LinkNode* head;         // +0x08
    LinkNode** tail;        // +0x10 slot the next node is linked into
};

void BSResource_EntryQueue_Push_BGSTerrainVisibilityData(LinkQueue* queue, LinkNode* apEntry)
{
    if (!apEntry) return;

    unsigned long count = 0;
    while (_InterlockedCompareExchange((long*)&queue->lock.owningThread, 1, 0) != 0) {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }

    _mm_mfence();
    *queue->tail = apEntry;
    queue->tail = &apEntry->next;
    _mm_mfence();

    _InterlockedExchange((long*)&queue->lock.owningThread, 0);
}
}   // namespace ns_BSResource_EntryQueue_Push_BGSTerrainVisibilityData

// @f4 0x140005280  bsresource/bsresourceentryqueue.h:47
namespace ns_BSResource_EntryQueue_Push_BSAnimationDBData {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long millis);

// A node in the guarded link list; the slot that links the next node sits at +0x18.
struct LinkNode {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    LinkNode* next;         // +0x18
};

// The guarded list this function appends to (stand-in until include/ has it: Q5).
struct LinkQueue {
    BSSpinLock lock;        // +0x00 owningThread is the acquire/release word
    LinkNode* head;         // +0x08
    LinkNode** tail;        // +0x10 slot the next node is linked into
};

void BSResource_EntryQueue_Push_BSAnimationDBData(LinkQueue* queue, LinkNode* apEntry)
{
    if (!apEntry) return;

    unsigned long count = 0;
    while (_InterlockedCompareExchange((long*)&queue->lock.owningThread, 1, 0) != 0) {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }

    _mm_mfence();
    *queue->tail = apEntry;
    queue->tail = &apEntry->next;
    _mm_mfence();

    _InterlockedExchange((long*)&queue->lock.owningThread, 0);
}
}   // namespace ns_BSResource_EntryQueue_Push_BSAnimationDBData

// @f4 0x140005320  bsresource/bsresourceentryqueue.h:47
namespace ns_BSResource_EntryQueue_Push_BSPrecomputedVisibility {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long millis);

// A node in the guarded link list; the slot that links the next node sits at +0x18.
struct LinkNode {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    LinkNode* next;         // +0x18
};

// The guarded list this function appends to (stand-in until include/ has it: Q5).
struct LinkQueue {
    BSSpinLock lock;        // +0x00 owningThread is the acquire/release word
    LinkNode* head;         // +0x08
    LinkNode** tail;        // +0x10 slot the next node is linked into
};

void BSResource_EntryQueue_Push_BSPrecomputedVisibility(LinkQueue* queue, LinkNode* apEntry)
{
    if (!apEntry) return;

    unsigned long count = 0;
    while (_InterlockedCompareExchange((long*)&queue->lock.owningThread, 1, 0) != 0) {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }

    _mm_mfence();
    *queue->tail = apEntry;
    queue->tail = &apEntry->next;
    _mm_mfence();

    _InterlockedExchange((long*)&queue->lock.owningThread, 0);
}
}   // namespace ns_BSResource_EntryQueue_Push_BSPrecomputedVisibility

// @f4 0x140005480  bscore/bstsingleton.h:412
// src: PC_PDB_2019 0x140005480
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<IAIWorldLocation>,64,BSTSingletonImplicit> >::QInstance

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);


// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char BSTScatterTableKernel_deadbeef_IAIWorldLocation;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&BSTScatterTableKernel_deadbeef_IAIWorldLocation), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[N];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};


typedef BSTFactoryManager<BSFixedString, IBSTCreator<IAIWorldLocation>, 16, BSTSingletonImplicit> WorldLocationFactory;

extern unsigned int BSTSingletonImplicit_initBarrier_IAIWorldLocation;
extern uint32_t BSTSingletonImplicit_local_static_guard_IAIWorldLocation;
extern WorldLocationFactory BSTSingletonImplicit_instance_IAIWorldLocation;
void atexit_BSTSingletonImplicit_instance_IAIWorldLocation();

template <>
WorldLocationFactory& BSTSingletonImplicit<WorldLocationFactory>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = BSTSingletonImplicit_initBarrier_IAIWorldLocation;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&BSTSingletonImplicit_initBarrier_IAIWorldLocation, 1, 0);
        if (uiBarrier == 1)
        {
            SpinCounter spin = { 0 };
            do
            {
                if (spin.uiCount < 10000)
                {
                    ++spin.uiCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uiBarrier = BSTSingletonImplicit_initBarrier_IAIWorldLocation;
            } while (uiBarrier == 1);
        }
    }

    if (!(BSTSingletonImplicit_local_static_guard_IAIWorldLocation & 1))
    {
        BSTSingletonImplicit_local_static_guard_IAIWorldLocation |= 1;
        new (&BSTSingletonImplicit_instance_IAIWorldLocation) WorldLocationFactory;
        atexit(atexit_BSTSingletonImplicit_instance_IAIWorldLocation);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_IAIWorldLocation = 2;
    }
    return BSTSingletonImplicit_instance_IAIWorldLocation;
}

// @f4 0x1400058f0  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_Release_CellVisibilityData {
extern int MemoryManager_Instance_uiinitFence_address;
extern char MemoryManager_Instance_cbuffer_address;
void BSPrecomputedVisibility_CellVisibilityData_dtor();
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);

void BSTSmartPointerIntrusiveRefCount_Release_BSPrecomputedVisibility(uint32_t* apPtr)
{
    if (!apPtr) return;
    if (_InterlockedDecrement(apPtr) != 0) return;
    BSPrecomputedVisibility_CellVisibilityData_dtor();
    if (MemoryManager_Instance_uiinitFence_address != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer_address, &MemoryManager_Instance_uiinitFence_address);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer_address, apPtr, 0);
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_Release_CellVisibilityData

// @f4 0x140005980  bsresource/BSResourceEntryDB.h:534
namespace ns_BSResource_EntryDBBase_Release_BSStaticTriShapeDB {
// BSResource::EntryDBBase<...>::Release
// src: PC_PDB_2019
//
// Pushes an entry onto the release queue: the bucket is chosen from the current queue
// count, so the queue fills as a ring. Buckets are 24 bytes and the live count follows
// the array.

struct Entry;

extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(Entry *apEntry);
extern "C" void BSResource_EntryQueue_Push_BSStaticTriShapeDB(void *apBucket, Entry *apEntry);

struct Bucket
{
    char m_pad[0x18];
};

struct EntryBucketQueue
{
    Bucket       m_Buckets[512];         // +0x0000
    unsigned int m_uiCount;             // +0x3000
};

struct EntryDBBase
{
    char             m_pad00[0x240600];
    EntryBucketQueue ReleaseQueue;      // +0x240600

    void Release(Entry *apEntry);
};

void EntryDBBase::Release(Entry *apEntry)
{
    if (!BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry))
        return;

    EntryBucketQueue &queue = ReleaseQueue;

    unsigned int a[1];
    a[0] = queue.m_uiCount + 511;

    Bucket *bucket = &queue.m_Buckets[a[0] & 511];
    BSResource_EntryQueue_Push_BSStaticTriShapeDB(bucket, apEntry);
}
}   // namespace ns_BSResource_EntryDBBase_Release_BSStaticTriShapeDB

// @f4 0x1400059d0  bsresource/BSResourceEntryDB.h:534
namespace ns_BSResource_EntryDBBase_Release_BShkbHkxDB {
extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryNode* apEntry);
extern "C" void BSResource_EntryQueue_Push_BSAnimationDBData(void* apQueue, EntryNode* apEntry);

struct QueueSlot {
    EntryNode* pHead;
    EntryNode** ppTail;
    uint64_t uiLock;

    void Push(EntryNode* apEntry) {
        BSResource_EntryQueue_Push_BSAnimationDBData(this, apEntry);
    }
};

struct BucketQueue {
    QueueSlot Buckets[32];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode* apEntry) {
        uint32_t s = uiStep + (32U - 1U);
        Buckets[s & (32U - 1U)].Push(apEntry);
    }
};

struct EntryDBBase {
    uint64_t aHeader[17600];
    BucketQueue ReleaseQueue;

    void Release(EntryNode* apEntry);
};

// src: PC_PDB_2019 0x1400059d0
void EntryDBBase::Release(EntryNode* apEntry) {
    if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry)) {
        ReleaseQueue.Push(apEntry);
    }
}
}   // namespace ns_BSResource_EntryDBBase_Release_BShkbHkxDB

// @f4 0x140005a20  bsresource/BSResourceEntryDB.h:315
namespace ns_BSResource_RHandleType_Release_BSStaticTriShapeDB {
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(const void *value);
extern uint8_t *BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

struct RingSlot {
  void BSResource_EntryQueue_Push_BSStaticTriShapeDB(const void *value);
  BSTArrayHeapAllocator allocator;
  BSTArrayBase elements;
};

struct IdxBits {
  uint32_t idx : 9;
  uint32_t rest : 23;
};

// addr: 0x140005a20
// src: reasoned update of the previous occupied slot in a pointer ring.
void BSResource_RHandleType_Release_BSStaticTriShapeDB(const void *apEntry) {
  if (!apEntry) return;
  uint8_t *data;
  data = BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
  if (!BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry)) return;
  unsigned int cur;
  cur = *(const uint32_t*)(0x243700 + data);
  uint64_t t = cur + 0x1ff;
  uint64_t idx;
  IdxBits *b = (IdxBits*)&t;
  idx = b->idx;
  RingSlot *slot = (RingSlot*)(((uint64_t*)(0x240700 + data)) + idx*3);
  slot->BSResource_EntryQueue_Push_BSStaticTriShapeDB(apEntry);
}
}   // namespace ns_BSResource_RHandleType_Release_BSStaticTriShapeDB

// @f4 0x140005a80  bsresource/BSResourceEntryDB.h:315
namespace ns_BSResource_RHandleType_Release_BSAnimationDBData {
extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryNode* apEntry);
extern "C" void BSResource_EntryQueue_Push_BSAnimationDBData(void* apQueue, EntryNode* apEntry);

struct QueueSlot {
    EntryNode* pHead;
    EntryNode** ppTail;
    uint64_t uiLock;

    void Push(EntryNode* apEntry) {
        BSResource_EntryQueue_Push_BSAnimationDBData(this, apEntry);
    }
};

struct BucketQueue {
    QueueSlot Buckets[32];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode* apEntry) {
        uint32_t s = uiStep + (32U - 1U);
        Buckets[s & (32U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr {
    uint64_t aHeader[17632];
    BucketQueue ReleaseQueue;
};

extern "C" EntryDBMgr* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

// src: PC_PDB_2019 0x140005a80
void ReleaseHandle(EntryNode* apEntry) {
    if (apEntry) {
        EntryDBMgr* db = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry)) {
            db->ReleaseQueue.Push(apEntry);
        }
    }
}
}   // namespace ns_BSResource_RHandleType_Release_BSAnimationDBData

// @f4 0x140005ae0  bsresource/BSResourceEntryDB.h:588
namespace ns_BSResource_EntryDBBase_ReleaseEntry_BGSTerrainVisibilityDataDB {
extern "C" {
extern char BSResource_REntryCache_deadbeef_BGSTerrainVisibilityData;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
bool __fastcall BGSTerrainVisibilityDataDB_DBTraits_IsReleasable(void* entry, void* data);
void __fastcall BGSTerrainVisibilityDataDB_DBTraits_Destroy(void* data);
void __fastcall BSResource_EntryBase_dtor(void* entry);
void __fastcall MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void __fastcall MemoryManager_Deallocate(void* mgr, void* ptr, bool aligned);
void __fastcall BSResource_EntryQueue_Push_BGSTerrainVisibilityData(void* queue, void* entry);
}

namespace BSResource {

struct VolInt {
    volatile long v;
    explicit VolInt(long x) : v(x) {}
};

struct Entry {
    uint32_t uiHash;
    uint32_t pad04[2];
    VolInt uiState;
    uint8_t pad10[0x10];
    uint8_t kData[8];
};

struct Queue {
    uint8_t pad00[0x18];
};

struct EntryDBBase {
    uint8_t pad00[0x80];
    VolInt kLock;
    uint32_t pad84;
    Entry** ppTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint8_t pad9c[0x2564];
    Queue aQueues[0x80];

    void ReleaseEntry(Entry* apEntry, uint32_t auiSlot);
};

// Releases a resource cache entry or defers it to a release queue if locked.
// src: PC_PDB_2019 0x140005ae0
void EntryDBBase::ReleaseEntry(Entry* apEntry, uint32_t auiStep) {
    VolInt desired((long)0x80000000);
    VolInt expected(0);
    uint32_t res = 1;
    if (_InterlockedCompareExchange(&kLock.v, desired.v, expected.v) == 0) {
        _mm_mfence();
        res = 2;
        if (BGSTerrainVisibilityDataDB_DBTraits_IsReleasable(apEntry, apEntry->kData)) {
            VolInt des2((long)0x70000000);
            VolInt exp2((long)0x40000000);
            if (_InterlockedCompareExchange(&apEntry->uiState.v, des2.v, exp2.v) == 0x40000000) {
                uint32_t cap = uiCapacity;
                uint32_t mask = cap - 1;
                uint32_t idx = apEntry->uiHash & mask;
                Entry** table = ppTable;
                res = 3;
                uint32_t rem = cap;
                do {
                    Entry* cur = table[idx];
                    if (cur == apEntry) {
                        table[idx] = reinterpret_cast<Entry*>(&BSResource_REntryCache_deadbeef_BGSTerrainVisibilityData);
                        ++uiTombstones;
                        --uiCount;
                        res = 0;
                        break;
                    }
                    if (cur == 0) {
                        rem = 1;
                    } else {
                        idx = (idx * 5 + 1) & mask;
                    }
                } while (--rem != 0);
            }
        }
        _mm_mfence();
        VolInt zero(0);
        _InterlockedExchange(&kLock.v, zero.v);
    }

    if (res == 0 || res == 3) {
        BGSTerrainVisibilityDataDB_DBTraits_Destroy(apEntry->kData);
        if (apEntry) {
            BSResource_EntryBase_dtor(apEntry);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apEntry, false);
        }
    } else {
        BSResource_EntryQueue_Push_BGSTerrainVisibilityData(&aQueues[(auiStep - 1) & 0x7f], apEntry);
    }
}

} // namespace BSResource
}   // namespace ns_BSResource_EntryDBBase_ReleaseEntry_BGSTerrainVisibilityDataDB

// @f4 0x140005c60  bsresource/BSResourceEntryDB.h:588
namespace ns_BSResource_EntryDBBase_ReleaseEntry_BSStaticTriShapeDB {
extern "C" {
    extern char BSResource_REntryCache_deadbeef_BSStaticTriShapeDB;
    extern uint8_t MemoryManager_Instance_cbuffer_address[];
    extern uint32_t MemoryManager_Instance_uiinitFence_address;
    bool __fastcall BSStaticTriShapeDB_DBTraits_IsReleasable(void* entry, void* data);
    void __fastcall BSStaticTriShapeDB_DBTraits_Destroy(void* data);
    void __fastcall BSResource_EntryBase_dtor(void* entry);
    void __fastcall MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
    void __fastcall MemoryManager_Deallocate(void* mgr, void* ptr, bool aligned);
    void __fastcall BSResource_EntryQueue_Push_BSStaticTriShapeDB(void* queue, void* entry);
}

namespace BSResource {

struct VolInt {
    volatile long v;
    explicit VolInt(long x) : v(x) {}
};

struct Entry {
    uint32_t uiHash;
    uint32_t pad04[2];
    VolInt uiState;
    uint8_t pad10[0x10];
    uint8_t kData[8];
};

struct Queue {
    uint8_t pad00[0x18];
};

struct EntryDBBase {
    uint8_t pad00[0x80];
    VolInt kLock;
    uint32_t pad84;
    Entry** ppTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint8_t pad9c[0x240564];
    Queue aQueues[0x200];

    void ReleaseEntry(Entry* apEntry, uint32_t auiSlot);
};

// Releases a resource cache entry or defers it to a release queue if locked.
// src: PC_PDB_2019 0x140005c60
void EntryDBBase::ReleaseEntry(Entry* apEntry, uint32_t auiStep) {
    VolInt desired((long)0x80000000);
    VolInt expected(0);
    uint32_t res = 1;
    if (_InterlockedCompareExchange(&kLock.v, desired.v, expected.v) == 0) {
        _mm_mfence();
        res = 2;
        if (BSStaticTriShapeDB_DBTraits_IsReleasable(apEntry, apEntry->kData)) {
            VolInt des2((long)0x70000000);
            VolInt exp2((long)0x40000000);
            if (_InterlockedCompareExchange(&apEntry->uiState.v, des2.v, exp2.v) == 0x40000000) {
                uint32_t cap = uiCapacity;
                uint32_t mask = cap - 1;
                uint32_t idx = apEntry->uiHash & mask;
                Entry** table = ppTable;
                res = 3;
                uint32_t rem = cap;
                do {
                    Entry* cur = table[idx];
                    if (cur == apEntry) {
                        table[idx] = reinterpret_cast<Entry*>(&BSResource_REntryCache_deadbeef_BSStaticTriShapeDB);
                        ++uiTombstones;
                        --uiCount;
                        res = 0;
                        break;
                    }
                    if (cur == 0) {
                        rem = 1;
                    } else {
                        idx = (idx * 5 + 1) & mask;
                    }
                } while (--rem != 0);
            }
        }
        _mm_mfence();
        VolInt zero(0);
        _InterlockedExchange(&kLock.v, zero.v);
    }

    if (res == 0 || res == 3) {
        BSStaticTriShapeDB_DBTraits_Destroy(apEntry->kData);
        if (apEntry) {
            BSResource_EntryBase_dtor(apEntry);
            if (MemoryManager_Instance_uiinitFence_address != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer_address, &MemoryManager_Instance_uiinitFence_address);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer_address, apEntry, false);
        }
    } else {
        BSResource_EntryQueue_Push_BSStaticTriShapeDB(&aQueues[(auiStep - 1) & 0x1ffu], apEntry);
    }
}

} // namespace BSResource
}   // namespace ns_BSResource_EntryDBBase_ReleaseEntry_BSStaticTriShapeDB

// @f4 0x140005de0  bsresource/BSResourceEntryDB.h:588
namespace ns_BSResource_EntryDBBase_ReleaseEntry_BSPrecomputedVisibility {
extern "C" {
extern char BSResource_REntryCache_deadbeef_BSPrecomputedVisibility;
bool __fastcall BSPrecomputedVisibility_BSVisDB_DBTraits_IsReleasable(void* entry, void* data);
void __fastcall BSPrecomputedVisibility_BSVisDB_DBTraits_Destroy(void* data);
void* __fastcall BSResource_Entry_scalar_deleting_dtor_BSPrecomputedVisibility(void* entry, uint32_t flags);
void __fastcall BSResource_EntryQueue_Push_BSPrecomputedVisibility(void* queue, void* entry);
}

namespace BSResource {

struct VolInt {
    volatile long v;
    explicit VolInt(long x) : v(x) {}
};

struct Entry {
    uint32_t uiHash;
    uint32_t pad04[2];
    VolInt uiState;
    uint8_t pad10[0x10];
    uint8_t kData[8];
};

struct Queue {
    uint8_t pad00[0x18];
};

struct EntryDBBase {
    uint8_t pad00[0x80];
    VolInt kLock;
    uint32_t pad84;
    Entry** ppTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint8_t pad9c[0x2564];
    Queue aQueues[0x20];

    void ReleaseEntry(Entry* apEntry, uint32_t auiSlot);
};

// Releases a resource cache entry or defers it to a release queue if locked.
// src: PC_PDB_2019 0x140005de0
void EntryDBBase::ReleaseEntry(Entry* apEntry, uint32_t auiStep) {
    VolInt desired((long)0x80000000);
    VolInt expected(0);
    uint32_t res = 1;
    if (_InterlockedCompareExchange(&kLock.v, desired.v, expected.v) == 0) {
        _mm_mfence();
        res = 2;
        if (BSPrecomputedVisibility_BSVisDB_DBTraits_IsReleasable(apEntry, apEntry->kData)) {
            VolInt des2((long)0x70000000);
            VolInt exp2((long)0x40000000);
            if (_InterlockedCompareExchange(&apEntry->uiState.v, des2.v, exp2.v) == 0x40000000) {
                uint32_t cap = uiCapacity;
                uint32_t mask = cap - 1;
                uint32_t idx = apEntry->uiHash & mask;
                Entry** table = ppTable;
                res = 3;
                uint32_t rem = cap;
                do {
                    Entry* cur = table[idx];
                    if (cur == apEntry) {
                        table[idx] = reinterpret_cast<Entry*>(&BSResource_REntryCache_deadbeef_BSPrecomputedVisibility);
                        ++uiTombstones;
                        --uiCount;
                        res = 0;
                        break;
                    }
                    if (cur == 0) {
                        rem = 1;
                    } else {
                        idx = (idx * 5 + 1) & mask;
                    }
                } while (--rem != 0);
            }
        }
        _mm_mfence();
        VolInt zero(0);
        _InterlockedExchange(&kLock.v, zero.v);
    }

    if (res == 0 || res == 3) {
        BSPrecomputedVisibility_BSVisDB_DBTraits_Destroy(apEntry->kData);
        if (apEntry) {
            BSResource_Entry_scalar_deleting_dtor_BSPrecomputedVisibility(apEntry, 1);
        }
    } else {
        BSResource_EntryQueue_Push_BSPrecomputedVisibility(&aQueues[(auiStep - 1) & 0x1f], apEntry);
    }
}

} // namespace BSResource
}   // namespace ns_BSResource_EntryDBBase_ReleaseEntry_BSPrecomputedVisibility

// @f4 0x140005f30  bsresource/BSResourceEntryDB.h:588
namespace ns_BSResource_EntryDBBase_ReleaseEntry_BShkbHkxDB {
extern "C" {
extern char BSResource_REntryCache_deadbeef_BSAnimationDBData;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
bool __fastcall BShkbHkxDB_DBTraits_IsReleasable(void* entry, void* data);
void __fastcall BShkbHkxDB_DBTraits_Destroy(void* data);
void __fastcall BSResource_EntryBase_dtor(void* entry);
void __fastcall MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void __fastcall MemoryManager_Deallocate(void* mgr, void* ptr, bool aligned);
void __fastcall BSResource_EntryQueue_Push_BSAnimationDBData(void* queue, void* entry);
}

namespace BSResource {

struct VolInt {
    volatile long v;
    explicit VolInt(long x) : v(x) {}
};

struct Entry {
    uint32_t uiHash;
    uint32_t pad04[2];
    VolInt uiState;
    uint8_t pad10[0x10];
    void* kData;
};

struct Queue {
    uint8_t pad00[0x18];
};

struct EntryDBBase {
    uint8_t pad00[0x80];
    VolInt kLock;
    uint32_t pad84;
    Entry** ppTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint8_t pad9c[0x22564];
    Queue aQueues[0x20];

    void ReleaseEntry(Entry* apEntry, uint32_t auiSlot);
};

// Releases a resource cache entry or pushes it onto a release queue when locked.
// src: PC_PDB_2019 0x140005f30
void EntryDBBase::ReleaseEntry(Entry* apEntry, uint32_t auiStep) {
    VolInt desired((long)0x80000000);
    VolInt expected(0);
    uint32_t res = 1;
    if (_InterlockedCompareExchange(&kLock.v, desired.v, expected.v) == 0) {
        _mm_mfence();
        res = 2;
        if (BShkbHkxDB_DBTraits_IsReleasable(apEntry, apEntry->kData)) {
            VolInt des2((long)0x70000000);
            VolInt exp2((long)0x40000000);
            if (_InterlockedCompareExchange(&apEntry->uiState.v, des2.v, exp2.v) == 0x40000000) {
                uint32_t cap = uiCapacity;
                uint32_t mask = cap - 1;
                uint32_t idx = apEntry->uiHash & mask;
                Entry** table = ppTable;
                res = 3;
                uint32_t rem = cap;
                do {
                    Entry* cur = table[idx];
                    if (cur == apEntry) {
                        table[idx] = reinterpret_cast<Entry*>(&BSResource_REntryCache_deadbeef_BSAnimationDBData);
                        ++uiTombstones;
                        --uiCount;
                        res = 0;
                        break;
                    }
                    if (cur == 0) {
                        rem = 1;
                    } else {
                        idx = (idx * 5 + 1) & mask;
                    }
                } while (--rem != 0);
            }
        }
        _mm_mfence();
        VolInt zero(0);
        _InterlockedExchange(&kLock.v, zero.v);
    }

    if (res == 0 || res == 3) {
        BShkbHkxDB_DBTraits_Destroy(&apEntry->kData);
        if (apEntry) {
            BSResource_EntryBase_dtor(apEntry);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apEntry, false);
        }
    } else {
        BSResource_EntryQueue_Push_BSAnimationDBData(&aQueues[(auiStep - 1) & 0x1f], apEntry);
    }
}

} // namespace BSResource
}   // namespace ns_BSResource_EntryDBBase_ReleaseEntry_BShkbHkxDB

// @f4 0x1400060a0  bsresource/bsresourcestreamer.h:289
namespace ns_BSResource_Streamer_ReleaseRequest_BSStaticTriShapeDB {
// addr: 0x1400060a0
// src: PC_PDB_2019 0x1400060a0
// src: public symbol name, PC_PDB_2019 0x1400060a0

// BSFixedString
struct LocalBSFixedString
{
    const char* pData;

    ~LocalBSFixedString() { BSFixedString_dtor(); }

    // release
    void BSFixedString_dtor() throw();
};

// BSResource::EntryBase
struct LocalEntryBase;

// BSResource::EntryDBBaseUtil::ReleaseEntryAction
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(LocalEntryBase* apEntry) throw();

// BSResource::EntryQueue
struct LocalEntryQueue
{
    LocalEntryBase* pHead;
    LocalEntryBase* pTail;
    uint32_t uiCount;
    uint32_t uiPad;

    // Push
    void BSResource_EntryQueue_Push_BSStaticTriShapeDB(LocalEntryBase* apEntry) throw();
};

// BSResource::EntryDB for static tri shape buffers
struct LocalEntryDB
{
    uint8_t pad00000[0x240700];
    LocalEntryQueue queues[512];
    uint32_t uiQueueIndex;
};

extern LocalEntryDB* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

// BSResource::RHandleType
struct RHandle
{
    LocalEntryBase* pEntry;

    RHandle(LocalEntryBase* apEntry) : pEntry(apEntry) {}

    ~RHandle()
    {
        LocalEntryBase* pOld = pEntry;
        if (pOld)
        {
            LocalEntryDB* pDB = BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
            if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pOld))
            {
                uint32_t uiPrev = pDB->uiQueueIndex + 511;
                uint64_t uiSlot = uiPrev ^ (uiPrev & ~511u);
                ((LocalEntryQueue*)&((void**)pDB->queues)[uiSlot + uiSlot * 2])->BSResource_EntryQueue_Push_BSStaticTriShapeDB(pOld);
            }
        }
    }
};

// BSResource::EntryDBTraits::CArgs
struct LocalCArgs
{
    uint64_t uiKeyHigh;
    uint64_t uiKeyLow;
    uint64_t uiFlags;
    LocalBSFixedString name;
};

// BSResource::StreamerTraits::StreamRequest
struct LocalStreamRequest
{
    uint64_t uiKeyHigh;
    uint64_t uiKeyLow;
    uint8_t pad10[0x28];
    LocalEntryBase* pEntry;
};

// BSTLocklessQueue::PtrMultiProdCons
struct LocalPtrMultiProdCons
{
    LocalStreamRequest* cells[0x8000];
    uint8_t areas[0x200];

    // Add
    void BSTLocklessQueue_PtrMultiProdCons_Add_BSStaticTriShapeDB(LocalStreamRequest* apObject) throw();
};

// resource streamer with 16384 request slots
struct Streamer
{
    LocalStreamRequest* pTable[0x8000];
    LocalStreamRequest objects[0x4000];
    LocalPtrMultiProdCons freeList;
    LocalPtrMultiProdCons queue;
    LocalCArgs cargs[0x4000];

    // ReleaseRequest
    void BSResource_Streamer_ReleaseRequest_BSStaticTriShapeDB(LocalStreamRequest* apReq);
};

void Streamer::BSResource_Streamer_ReleaseRequest_BSStaticTriShapeDB(LocalStreamRequest* apReq)
{
    RHandle kHandle(apReq->pEntry);
    apReq->pEntry = 0;

    cargs[static_cast<uint32_t>(apReq - objects)].~LocalCArgs();

    queue.BSTLocklessQueue_PtrMultiProdCons_Add_BSStaticTriShapeDB(apReq);
}
}   // namespace ns_BSResource_Streamer_ReleaseRequest_BSStaticTriShapeDB

// @f4 0x1400064a0  bscore/bstintrusiverbtree.h:204
namespace ns_BSTIntrusiveRBTree_Remove_BSStaticTriShapeDB {
struct Node;
extern "C" bool BSTIntrusiveRBTree_RebalanceAfterRemove_BSStaticTriShapeDB_CpuBuffer_16384_LeftRight(Node** root, Node** fixNode, Node** fixParent);
extern "C" bool BSTIntrusiveRBTree_RebalanceAfterRemove_BSStaticTriShapeDB_CpuBuffer_16384_RightLeft(Node** root, Node** fixNode, Node** fixParent);

struct Node {
    uint8_t pad_0[0x10];
    Node* left;
    Node* right;
    Node** root;
    uintptr_t parentColor;
};

// Unlinks and rebalances a red-black tree node.
// src: reasoned name
void UnlinkRBNode(Node* z) {
    bool isBlack = (z->parentColor & 1) != 0;
    Node** rootPtr = z->root;
    Node* leftNode = z->left;
    Node* y = z;
    Node* fixNode;
    Node* pparent;
    Node* fn;
    Node* fp;
    Node* nRight;

    if (!leftNode) {
        fn = z->right;
        fixNode = fn;
    } else {
        nRight = z->right;
        if (!nRight) {
            fn = leftNode;
            fixNode = fn;
        } else {
            y = nRight;
            while (y->left) {
                y = y->left;
            }
            fn = y->right;
            fixNode = fn;
        }
    }

    if (y == z) {
        fp = (Node*)(z->parentColor & ~(uintptr_t)1);
        pparent = fp;
        if (fn) {
            fn->parentColor &= 1;
            fn->parentColor |= (uintptr_t)fp;
        }
        if (fp) {
            if (z == fp->left) {
                fp->left = fn;
            } else {
                fp->right = fn;
            }
        } else {
            *rootPtr = fn;
        }
    } else {
        leftNode->parentColor &= 1;
        leftNode->parentColor |= (uintptr_t)y;
        y->left = leftNode;
        if (nRight == y) {
            fp = y;
            pparent = fp;
        } else {
            fp = (Node*)(y->parentColor & ~(uintptr_t)1);
            pparent = fp;
            if (fn) {
                fn->parentColor &= 1;
                fn->parentColor |= (uintptr_t)fp;
            }
            fp->left = fn;
            y->right = nRight;
            nRight->parentColor &= 1;
            nRight->parentColor |= (uintptr_t)y;
        }
        Node* zParent = (Node*)(z->parentColor & ~(uintptr_t)1);
        if (zParent) {
            if (z == zParent->left) {
                zParent->left = y;
            } else {
                zParent->right = y;
            }
        } else {
            *rootPtr = y;
        }
        y->parentColor &= 1;
        y->parentColor |= (uintptr_t)zParent;
        bool yBlack = (y->parentColor & 1) != 0;
        if (isBlack) y->parentColor |= 1;
        else y->parentColor &= ~(uintptr_t)1;
        isBlack = yBlack;
    }

    if (isBlack) {
        bool stop = false;
        while (!stop) {
            if (fn == *rootPtr) break;
            if (fn && (fn->parentColor & 1) == 0) break;
            if ((fn == fp->left)
                ? BSTIntrusiveRBTree_RebalanceAfterRemove_BSStaticTriShapeDB_CpuBuffer_16384_LeftRight(rootPtr, &fixNode, &pparent)
                : BSTIntrusiveRBTree_RebalanceAfterRemove_BSStaticTriShapeDB_CpuBuffer_16384_RightLeft(rootPtr, &fixNode, &pparent)) {
                fn = fixNode;
                break;
            }
            fn = fixNode;
            fp = pparent;
        }
        if (fn) {
            fn->parentColor |= 1;
        }
    }
}
}   // namespace ns_BSTIntrusiveRBTree_Remove_BSStaticTriShapeDB

// @f4 0x140006640  bscore/bstintrusiverbtree.h:204
namespace ns_BSTIntrusiveRBTree_Remove_BSAnimationDBData {
struct Node;
extern "C" bool BSTIntrusiveRBTree_RebalanceAfterRemove_BSAnimationDBData_BShkbHkxDB_1024_LeftRight(Node** root, Node** fixNode, Node** fixParent);
extern "C" bool BSTIntrusiveRBTree_RebalanceAfterRemove_BSAnimationDBData_BShkbHkxDB_1024_RightLeft(Node** root, Node** fixNode, Node** fixParent);

struct Node {
    uint8_t pad_0[0x10];
    Node* left;
    Node* right;
    Node** root;
    uintptr_t parentColor;
};

// Unlinks and rebalances a red-black tree node.
// src: reasoned name
void UnlinkRBNode(Node* z) {
    bool isBlack = (z->parentColor & 1) != 0;
    Node** rootPtr = z->root;
    Node* leftNode = z->left;
    Node* y = z;
    Node* fixNode;
    Node* pparent;
    Node* fn;
    Node* fp;
    Node* nRight;

    if (!leftNode) {
        fn = z->right;
        fixNode = fn;
    } else {
        nRight = z->right;
        if (!nRight) {
            fn = leftNode;
            fixNode = fn;
        } else {
            y = nRight;
            while (y->left) {
                y = y->left;
            }
            fn = y->right;
            fixNode = fn;
        }
    }

    if (y == z) {
        fp = (Node*)(z->parentColor & ~(uintptr_t)1);
        pparent = fp;
        if (fn) {
            fn->parentColor &= 1;
            fn->parentColor |= (uintptr_t)fp;
        }
        if (fp) {
            if (z == fp->left) {
                fp->left = fn;
            } else {
                fp->right = fn;
            }
        } else {
            *rootPtr = fn;
        }
    } else {
        leftNode->parentColor &= 1;
        leftNode->parentColor |= (uintptr_t)y;
        y->left = leftNode;
        if (nRight == y) {
            fp = y;
            pparent = fp;
        } else {
            fp = (Node*)(y->parentColor & ~(uintptr_t)1);
            pparent = fp;
            if (fn) {
                fn->parentColor &= 1;
                fn->parentColor |= (uintptr_t)fp;
            }
            fp->left = fn;
            y->right = nRight;
            nRight->parentColor &= 1;
            nRight->parentColor |= (uintptr_t)y;
        }
        Node* zParent = (Node*)(z->parentColor & ~(uintptr_t)1);
        if (zParent) {
            if (z == zParent->left) {
                zParent->left = y;
            } else {
                zParent->right = y;
            }
        } else {
            *rootPtr = y;
        }
        y->parentColor &= 1;
        y->parentColor |= (uintptr_t)zParent;
        bool yBlack = (y->parentColor & 1) != 0;
        if (isBlack) y->parentColor |= 1;
        else y->parentColor &= ~(uintptr_t)1;
        isBlack = yBlack;
    }

    if (isBlack) {
        bool stop = false;
        while (!stop) {
            if (fn == *rootPtr) break;
            if (fn && (fn->parentColor & 1) == 0) break;
            if ((fn == fp->left)
                ? BSTIntrusiveRBTree_RebalanceAfterRemove_BSAnimationDBData_BShkbHkxDB_1024_LeftRight(rootPtr, &fixNode, &pparent)
                : BSTIntrusiveRBTree_RebalanceAfterRemove_BSAnimationDBData_BShkbHkxDB_1024_RightLeft(rootPtr, &fixNode, &pparent)) {
                fn = fixNode;
                break;
            }
            fn = fixNode;
            fp = pparent;
        }
        if (fn) {
            fn->parentColor |= 1;
        }
    }
}
}   // namespace ns_BSTIntrusiveRBTree_Remove_BSAnimationDBData

// @f4 0x140006840  bsresource/bsresourcestreamer.h:540
namespace ns_BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry {
    uint32_t pad00[3];
    volatile uint32_t uiState;
};

inline bool IsPending(const Entry* e) {
    if (!e) {
        return false;
    }
    uint32_t s = e->uiState & 0x70000000;
    return s != 0x30000000 && s != 0x40000000 && s != 0x50000000;
}

struct StreamRequest {
    uint64_t uiKey;
    uint8_t pad08[0x10];
    StreamRequest* pNextDead;
    uint8_t pad20[0x18];
    Entry* pEntry;
};

struct LightLock {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock {
    LightLock* pLock;
    explicit AutoLightLock(LightLock& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

} // namespace BSResource

extern "C" {
BSResource::StreamRequest* __fastcall BSResource_Streamer_TableFind_BSStaticTriShapeDB(void* streamer, const BSResource::Entry* entry);
BSResource::StreamRequest* __fastcall BSTIntrusiveRBTree_Iterate_BSStaticTriShapeDB(BSResource::StreamRequest* node);
void __fastcall BSTIntrusiveRBTree_Remove_BSStaticTriShapeDB(BSResource::StreamRequest* node);
void __fastcall BSResource_Streamer_ScheduleRequest_BSStaticTriShapeDB(void* streamer, BSResource::StreamRequest* req);
BSResource::StreamRequest* __fastcall BSTLocklessQueue_PtrMultiProdCons_Next_BSStaticTriShapeDB(void* queue);
void __fastcall BSResource_Streamer_TableInsert_BSStaticTriShapeDB(void* streamer, BSResource::StreamRequest* req);
void __fastcall BSResource_Streamer_ReleaseRequestList_BSStaticTriShapeDB(void* streamer, BSResource::StreamRequest*& deadHead);
}

namespace BSResource {

struct Streamer {
    uint8_t pad0[0x140000];
    uint8_t kQueue[0x100400];
    LightLock kLock;
    uint8_t padLock[0x8c];
    StreamRequest* pCurrent;

    void RescheduleEntry(Entry* apEntry, uint32_t auiPriority);
};

// Reschedules a queued or active stream request to a higher priority.
// src: PC_PDB_2019 0x140006840
void Streamer::RescheduleEntry(Entry* apEntry, uint32_t aNew) {
    if (!apEntry) {
        return;
    }
    uint32_t state = apEntry->uiState & 0x70000000;
    if (state == 0x30000000 || state == 0x40000000 || state == 0x50000000) {
        return;
    }

    StreamRequest* pdead = 0;
    {
        AutoLightLock guard(kLock);
        StreamRequest* pReq = BSResource_Streamer_TableFind_BSStaticTriShapeDB(this, apEntry);
        if (pReq) {
            if (static_cast<uint32_t>(pReq->uiKey >> 32) > aNew) {
                if (pReq == pCurrent) {
                    pCurrent = BSTIntrusiveRBTree_Iterate_BSStaticTriShapeDB(pReq);
                }
                BSTIntrusiveRBTree_Remove_BSStaticTriShapeDB(pReq);
                pReq->uiKey = (static_cast<uint64_t>(aNew) << 32) | static_cast<uint32_t>(pReq->uiKey);
                BSResource_Streamer_ScheduleRequest_BSStaticTriShapeDB(this, pReq);
            }
        } else {
            for (StreamRequest* pQReq = BSTLocklessQueue_PtrMultiProdCons_Next_BSStaticTriShapeDB(kQueue); pQReq != 0; pQReq = BSTLocklessQueue_PtrMultiProdCons_Next_BSStaticTriShapeDB(kQueue)) {
                _mm_mfence();
                if (IsPending(pQReq->pEntry)) {
                    if (pQReq->pEntry == apEntry) {
                        pQReq->uiKey = (pQReq->uiKey & 0xFFFFFFFFULL) | (static_cast<uint64_t>(aNew) << 32);
                    }
                    BSResource_Streamer_ScheduleRequest_BSStaticTriShapeDB(this, pQReq);
                    BSResource_Streamer_TableInsert_BSStaticTriShapeDB(this, pQReq);
                    continue;
                }
                StreamRequest* pOld = pdead;
                pdead = pQReq;
                pQReq->pNextDead = pOld;
            }
        }
    }
    BSResource_Streamer_ReleaseRequestList_BSStaticTriShapeDB(this, pdead);
}

} // namespace BSResource
}   // namespace ns_BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB

// @f4 0x140006a20  bsresource/bsresourcestreamer.h:540
namespace ns_BSResource_Streamer_RescheduleEntry_BSAnimationDBData {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry {
    uint32_t pad00[3];
    volatile uint32_t uiState;
};

inline bool IsPending(const Entry* e) {
    if (!e) {
        return false;
    }
    uint32_t s = e->uiState & 0x70000000;
    return s != 0x30000000 && s != 0x40000000 && s != 0x50000000;
}

struct StreamRequest {
    uint64_t uiKey;
    uint8_t pad08[0x10];
    StreamRequest* pNextDead;
    uint8_t pad20[0x18];
    Entry* pEntry;
};

struct LightLock {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock {
    LightLock* pLock;
    explicit AutoLightLock(LightLock& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

} // namespace BSResource

extern "C" {
BSResource::StreamRequest* __fastcall BSResource_Streamer_TableFind_BSAnimationDBData(void* streamer, const BSResource::Entry* entry);
BSResource::StreamRequest* __fastcall BSTIntrusiveRBTree_Iterate_BSAnimationDBData(BSResource::StreamRequest* node);
void __fastcall BSTIntrusiveRBTree_Remove_BSAnimationDBData(BSResource::StreamRequest* node);
void __fastcall BSResource_Streamer_ScheduleRequest_BSAnimationDBData(void* streamer, BSResource::StreamRequest* req);
BSResource::StreamRequest* __fastcall BSTLocklessQueue_PtrMultiProdCons_Next_BSAnimationDBData(void* queue);
void __fastcall BSResource_Streamer_TableInsert_BSAnimationDBData(void* streamer, BSResource::StreamRequest* req);
void __fastcall BSResource_Streamer_ReleaseRequestList_BSAnimationDBData(void* streamer, BSResource::StreamRequest*& deadHead);
}

namespace BSResource {

struct Streamer {
    uint8_t pad0[0x14000];
    uint8_t kQueue[0xe400];
    LightLock kLock;
    uint8_t padLock[0x8c];
    StreamRequest* pCurrent;

    void RescheduleEntry(Entry* apEntry, uint32_t auiPriority);
};

// Reschedules a queued or active stream request to a higher priority.
// src: PC_PDB_2019 0x140006a20
void Streamer::RescheduleEntry(Entry* apEntry, uint32_t aNew) {
    if (!apEntry) {
        return;
    }
    uint32_t state = apEntry->uiState & 0x70000000;
    if (state == 0x30000000 || state == 0x40000000 || state == 0x50000000) {
        return;
    }

    StreamRequest* pdead = 0;
    {
        AutoLightLock guard(kLock);
        StreamRequest* pReq = BSResource_Streamer_TableFind_BSAnimationDBData(this, apEntry);
        if (pReq) {
            if (static_cast<uint32_t>(pReq->uiKey >> 32) > aNew) {
                if (pReq == pCurrent) {
                    pCurrent = BSTIntrusiveRBTree_Iterate_BSAnimationDBData(pReq);
                }
                BSTIntrusiveRBTree_Remove_BSAnimationDBData(pReq);
                pReq->uiKey = (static_cast<uint64_t>(aNew) << 32) | static_cast<uint32_t>(pReq->uiKey);
                BSResource_Streamer_ScheduleRequest_BSAnimationDBData(this, pReq);
            }
        } else {
            for (StreamRequest* pQReq = BSTLocklessQueue_PtrMultiProdCons_Next_BSAnimationDBData(kQueue); pQReq != 0; pQReq = BSTLocklessQueue_PtrMultiProdCons_Next_BSAnimationDBData(kQueue)) {
                _mm_mfence();
                if (IsPending(pQReq->pEntry)) {
                    if (pQReq->pEntry == apEntry) {
                        pQReq->uiKey = (pQReq->uiKey & 0xFFFFFFFFULL) | (static_cast<uint64_t>(aNew) << 32);
                    }
                    BSResource_Streamer_ScheduleRequest_BSAnimationDBData(this, pQReq);
                    BSResource_Streamer_TableInsert_BSAnimationDBData(this, pQReq);
                    continue;
                }
                StreamRequest* pOld = pdead;
                pdead = pQReq;
                pQReq->pNextDead = pOld;
            }
        }
    }
    BSResource_Streamer_ReleaseRequestList_BSAnimationDBData(this, pdead);
}

} // namespace BSResource
}   // namespace ns_BSResource_Streamer_RescheduleEntry_BSAnimationDBData

// @f4 0x140006c00  game/savegame/buffers/BGSSaveGameBuffer.h:82
extern "C" {
void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t capacity);
void BGSSaveGameBuffer_SaveDataEndian(void* self, const uint8_t* source, uint32_t count,
                   uint32_t itemSize, uint32_t flags);
}

// src: Fallout 4 1.10.163 disassembly
void AppendBytes(void* self, const uint8_t* source, uint32_t count, uint32_t flags)
{
    if (count == 1) {
        uint8_t value = *source;
        uint8_t* object = static_cast<uint8_t*>(self);
        BSTArrayHeapAllocator* allocator =
            reinterpret_cast<BSTArrayHeapAllocator*>(object + 0x08);
        BSTArrayBase* array = reinterpret_cast<BSTArrayBase*>(object + 0x14);

        uint32_t newSize = array->size + 1;
        if (newSize > allocator->capacity)
            BGSSaveGameBuffer_ExpandBuffer(self, newSize);

        static_cast<uint8_t*>(allocator->data)[array->size] = value;
        array->size = newSize;
    } else {
        BGSSaveGameBuffer_SaveDataEndian(self, source, count, 1, flags);
    }
}

// @f4 0x140006c70  bsresource/bsresourcestreamer.h:325
namespace ns_BSResource_Streamer_ScheduleRequest_BSStaticTriShapeDB {
// addr: 0x1400f31f0
// src: PC_PDB_2019 0x1400f31f0
// src: public symbol name, PC_PDB_2019 0x1400f31f0

// request used as the key when a null request is compared
extern StreamRequest BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB;

// BSTIntrusiveRBTree::Insert
void BSTIntrusiveRBTree_Insert_BSStaticTriShapeDB(StreamRequest*& aprRoot, StreamRequest* apNode, StreamRequest*& aprCurr);

// resource streamer with 1024 request slots
struct Streamer
{
    uint8_t pad00000[0x240488];
    StreamRequest* pRoot;
    StreamRequest* pFirst;

    static const StreamRequestKey& GetKey(StreamRequest* apReq)
    {
        const StreamRequestKey& kKey = apReq ? StreamRequestKey(apReq) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB);
        const StreamRequestKey* pKey = &kKey;
        return *pKey;
    }

    // ScheduleRequest
    void BSResource_Streamer_ScheduleRequest_BSStaticTriShapeDB(StreamRequest* apReq);
};

void Streamer::BSResource_Streamer_ScheduleRequest_BSStaticTriShapeDB(StreamRequest* apReq)
{
    StreamRequest* pcurr;
    if (GetKey(apReq) < GetKey(pFirst))
        pFirst = apReq;
    BSTIntrusiveRBTree_Insert_BSStaticTriShapeDB(pRoot, apReq, pcurr);
}
}   // namespace ns_BSResource_Streamer_ScheduleRequest_BSStaticTriShapeDB

// @f4 0x140006d00  bsresource/bsresourcestreamer.h:325
namespace ns_BSResource_Streamer_ScheduleRequest_BSAnimationDBData {
// addr: 0x1400f31f0
// src: PC_PDB_2019 0x1400f31f0
// src: public symbol name, PC_PDB_2019 0x1400f31f0

// request used as the key when a null request is compared
extern StreamRequest BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData;

// BSTIntrusiveRBTree::Insert
void BSTIntrusiveRBTree_Insert_BSAnimationDBData(StreamRequest*& aprRoot, StreamRequest* apNode, StreamRequest*& aprCurr);

// resource streamer with 1024 request slots
struct Streamer
{
    uint8_t pad00000[0x22488];
    StreamRequest* pRoot;
    StreamRequest* pFirst;

    static const StreamRequestKey& GetKey(StreamRequest* apReq)
    {
        const StreamRequestKey& kKey = apReq ? StreamRequestKey(apReq) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData);
        const StreamRequestKey* pKey = &kKey;
        return *pKey;
    }

    // ScheduleRequest
    void BSResource_Streamer_ScheduleRequest_BSAnimationDBData(StreamRequest* apReq);
};

void Streamer::BSResource_Streamer_ScheduleRequest_BSAnimationDBData(StreamRequest* apReq)
{
    StreamRequest* pcurr;
    if (GetKey(apReq) < GetKey(pFirst))
        pFirst = apReq;
    BSTIntrusiveRBTree_Insert_BSAnimationDBData(pRoot, apReq, pcurr);
}
}   // namespace ns_BSResource_Streamer_ScheduleRequest_BSAnimationDBData

// @f4 0x140006e70  shared/ai/IAIWorldLocation.h:70
namespace ns_IAIWorldLocation_SetRadius {
class IAIWorldLocation {
public:
    virtual void SetRadius();
};

void IAIWorldLocation::SetRadius()
{
}
}   // namespace ns_IAIWorldLocation_SetRadius

// @f4 0x140006e80  bsresource/bsresourcestreamer.h:133
// Private stand-in (Q5 debt): qword flag word behind a 0x28-byte header.
struct Flagged28 {
    char pad0000[0x28];
    unsigned long long flags;    // 0x28
};

// Clears or sets the low flag bit depending on the requested state.
void BSResource_StreamerTraits_RBTNodeAccess_SetRed_BSStaticTriShapeDB(Flagged28* self, bool on)
{
    if (on) {
        self->flags &= ~1ULL;
    } else {
        self->flags |= 1ULL;
    }
}

// @f4 0x140006e90  bsresource/bsresourcestreamer.h:133
struct FlagHolder
{
    char     pad[0x28];
    uint64_t flags;
};

void BSResource_StreamerTraits_RBTNodeAccess_SetRed_BSAnimationDBData(FlagHolder* self, bool set)
{
    if (set)
        self->flags &= ~uint64_t(1);
    else
        self->flags |= uint64_t(1);
}

// @f4 0x140006ea0  bsresource/bsresourcestreamer.h:149
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void BSResource_StreamerTraits_RBTNodeAccess_SetRightChild_BSStaticTriShapeDB(UnkObject* self, void* value) {
    self->unk18 = value;
}

// @f4 0x140006eb0  bsresource/bsresourcestreamer.h:149
struct REFR_Data_18
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    void *unk18;
};

// Stores the given pointer in the object's slot at offset 0x18.
void BSResource_StreamerTraits_RBTNodeAccess_SetRightChild_BSAnimationDBData(REFR_Data_18 *pObject, void *pValue)
{
    pObject->unk18 = pValue;
}

// @f4 0x140006ec0  bsresource/bsresourcestreamer.h:153
struct REFR_Data_20
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    void *unk20;
};

// Stores the given pointer in the object's slot at offset 0x20.
void BSResource_StreamerTraits_RBTNodeAccess_SetRootPtr_BSStaticTriShapeDB(REFR_Data_20 *pObject, void *pValue)
{
    pObject->unk20 = pValue;
}

// @f4 0x140006ed0  bsresource/bsresourcestreamer.h:153
struct REFR_Data_20B
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    void *unk20;
};

// Stores the given pointer in the object's slot at offset 0x20.
void BSResource_StreamerTraits_RBTNodeAccess_SetRootPtr_BSAnimationDBData(REFR_Data_20B *pObject, void *pValue)
{
    pObject->unk20 = pValue;
}

// @f4 0x140006ee0  bscore/bstintrusiverbtree.h:29
struct REFR_Data_10
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    void *unk10;
};

// Stores the given pointer in the object's slot at offset 0x10.
void BSTIntrusiveRBTree_LeftRight_SetThisSide_BSStaticTriShapeDB(REFR_Data_10 *pObject, void *pValue)
{
    pObject->unk10 = pValue;
}

// @f4 0x140006ef0  bscore/bstintrusiverbtree.h:29
struct Object_Slot10
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    void *unk10;
};

// Stores the given pointer in the object's slot at offset 0x10.
void BSTIntrusiveRBTree_LeftRight_SetThisSide_BSAnimationDBData(Object_Slot10 *pObject, void *pValue)
{
    pObject->unk10 = pValue;
}

// @f4 0x140006f00  bscore/bstintrusiverbtree.h:37
struct Object_Slot18
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    void *unk18;
};

// Stores the given pointer in the object's slot at offset 0x18.
void BSTIntrusiveRBTree_RightLeft_SetThisSide_BSStaticTriShapeDB(Object_Slot18 *pObject, void *pValue)
{
    pObject->unk18 = pValue;
}

// @f4 0x140006f10  bscore/bstintrusiverbtree.h:37
struct Object_Slot18B
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    void *unk18;
};

// Stores the given pointer in the object's slot at offset 0x18.
void BSTIntrusiveRBTree_RightLeft_SetThisSide_BSAnimationDBData(Object_Slot18B *pObject, void *pValue)
{
    pObject->unk18 = pValue;
}

// @f4 0x140006f20  bscore/BSSafeSleep.h:36
namespace ns_BSSafeSleep_Sleep {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// Sleeps the current thread briefly for the first ten thousand yields and for a
// full millisecond after that.
void BSSafeSleep_Sleep(uint32_t* spinCount)
{
    if (*spinCount < 10000)
    {
        ++*spinCount;
        Sleep(0);
    }
    else
    {
        Sleep(1);
    }
}
}   // namespace ns_BSSafeSleep_Sleep

// @f4 0x140006f50  bscore/bstlocklessqueue.h:215
// Empty stub: returns immediately without touching any state.
void BSTLocklessQueue_PtrMultiProdCons_Sync_BSStaticTriShapeDB() {
}

// @f4 0x140006f60  bscore/bstlocklessqueue.h:215
// Empty function: does nothing and returns.
void BSTLocklessQueue_PtrMultiProdCons_Sync_BSAnimationDBData()
{
}

// @f4 0x140006f70  bsresource/bsresourcestreamer.h:222
namespace ns_BSResource_Streamer_TableFind_BSStaticTriShapeDB {
void* BSResource_Streamer_TableFind_BSStaticTriShapeDB(const void* self, uintptr_t apEntry)
{
    const uint8_t* const base = static_cast<const uint8_t*>(self);
    uint32_t remaining = *reinterpret_cast<const uint32_t*>(base + 0x2404a0);
    void* result = 0;
    uint32_t probes = 0x8000;
    uint32_t index = static_cast<uint32_t>(apEntry >> 4) & 0x7fff;

    while (remaining != 0 && probes != 0) {
        void* entry = reinterpret_cast<void* const*>(base)[index];
        if (entry == 0) {
            remaining = 0;
        } else if (entry != *reinterpret_cast<void* const*>(base + 0x240498)) {
            if (*reinterpret_cast<const uintptr_t*>(static_cast<const uint8_t*>(entry) + 0x38) == apEntry) {
                result = entry;
                remaining = 0;
            } else {
                --remaining;
            }
        }

        index = (index * 5 + 1) & 0x7fff;
        --probes;
    }

    return result;
}
}   // namespace ns_BSResource_Streamer_TableFind_BSStaticTriShapeDB

// @f4 0x140006ff0  bsresource/bsresourcestreamer.h:222
namespace ns_BSResource_Streamer_TableFind_BSAnimationDBData {
void* BSResource_Streamer_TableFind_BSAnimationDBData(void* self, uintptr_t apEntry)
{
    unsigned char* table = static_cast<unsigned char*>(self);
    uint32_t remaining = *reinterpret_cast<const uint32_t*>(table + 0x224a0);
    uint32_t index = static_cast<uint32_t>(apEntry >> 4) & 0x7ff;
    void* result = 0;
    uint32_t probes = 0x800;

    while (remaining != 0) {
        if (probes == 0)
            break;

        void* entry = reinterpret_cast<void* const*>(table)[index];
        if (entry == 0) {
            remaining = 0;
        } else if (entry != *reinterpret_cast<void* const*>(table + 0x22498)) {
            if (*reinterpret_cast<const uintptr_t*>(
                    static_cast<const unsigned char*>(entry) + 0x38) == apEntry) {
                result = entry;
                remaining = 0;
            } else {
                --remaining;
            }
        }

        index *= 5;
        --probes;
        ++index;
        index &= 0x7ff;
    }

    return result;
}
}   // namespace ns_BSResource_Streamer_TableFind_BSAnimationDBData

// @f4 0x140007070  bsresource/bsresourcestreamer.h:191
namespace ns_BSResource_Streamer_TableInsert_BSStaticTriShapeDB {
struct BigItem {
    char pad00[0x30];
    void* link;
    uint64_t key;
};

struct BigTable {
    void* slots[0x8000];
    char pad40000[0x200498];
    void* sentinel;
    int count;
};

void BSResource_Streamer_TableInsert_BSStaticTriShapeDB(BigTable* table, BigItem* apReq)
{
    uint32_t index = (uint32_t)((apReq->key >> 4) & 0x7fff);
    uint32_t found = 0x8000;
    uint32_t tries = 0x8000;
    while (found == 0x8000 && tries) {
        void* entry = table->slots[index];
        if (!entry || entry == table->sentinel)
            found = index;
        index = (index * 5 + 1) & 0x7fff;
        --tries;
    }
    void** slot = &table->slots[found];
    apReq->link = slot;
    *slot = apReq;
    ++table->count;
}
}   // namespace ns_BSResource_Streamer_TableInsert_BSStaticTriShapeDB

// @f4 0x1400070e0  bsresource/bsresourcestreamer.h:191
namespace ns_BSResource_Streamer_TableInsert_BSAnimationDBData {
struct SmallItem {
    char pad00[0x30];
    void* link;
    uint64_t key;
};

struct SmallTable {
    void* slots[0x800];
    char pad4000[0x1e498];
    void* sentinel;
    int count;
};

void BSResource_Streamer_TableInsert_BSAnimationDBData(SmallTable* table, SmallItem* apReq)
{
    uint32_t index = (uint32_t)((apReq->key >> 4) & 0x7ff);
    uint32_t found = 0x800;
    uint32_t tries = 0x800;
    while (found == 0x800 && tries) {
        void* entry = table->slots[index];
        if (!entry || entry == table->sentinel)
            found = index;
        index = (index * 5 + 1) & 0x7ff;
        --tries;
    }
    void** slot = &table->slots[found];
    apReq->link = slot;
    *slot = apReq;
    ++table->count;
}
}   // namespace ns_BSResource_Streamer_TableInsert_BSAnimationDBData

// @f4 0x140007150  bsresource/bsresourcestreamer.h:211
namespace ns_BSResource_Streamer_TableRemove_BSStaticTriShapeDB {
// The engine-wide store: the pending value and the number of queued entries.
struct PendingStore
{
    uint8_t unk0000[0x240498];
    void* pending;    // 240498
    uint32_t queued;  // 2404A0
};

// Queue entry whose slot at 0x30 receives the store's pending value.
struct QueueSlot
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void** slot;   // 30
};

// Hands the store's pending value to the entry's slot, clears the slot and drops
// the store's queued count.
void BSResource_Streamer_TableRemove_BSStaticTriShapeDB(PendingStore* store, QueueSlot* apReq)
{
    *apReq->slot = store->pending;
    apReq->slot = 0;
    --store->queued;
}
}   // namespace ns_BSResource_Streamer_TableRemove_BSStaticTriShapeDB

// @f4 0x140007170  bsresource/bsresourcestreamer.h:211
// The engine-wide store: the pending value and the number of queued entries.
struct PendingStoreSmall
{
    uint8_t unk0000[0x22498];
    void* pending;    // 22498
    uint32_t queued;  // 224A0
};

// Queue entry whose slot at 0x30 receives the store's pending value.
struct QueuedSlotEntry
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void** slot;   // 30
};

// Hands the store's pending value to the entry's slot, clears the slot and drops
// the store's queued count.
void BSResource_Streamer_TableRemove_BSAnimationDBData(PendingStoreSmall* store, QueuedSlotEntry* entry)
{
    *entry->slot = store->pending;
    entry->slot = 0;
    --store->queued;
}

// @f4 0x140007190  bscore/bsautolock.h:46
// Publishes the null replacement across all threads: fence first, then the
// atomic swap that hands back the previous value.
long BSAutoLockDefaultPolicy_BSNonReentrantSpinLock_Unlock(long* target)
{
    _mm_mfence();
    return _InterlockedExchange(target, 0);
}

// @f4 0x1400071a0  bscore/BSNonReentrantSpinLock.h:72
// Releases the lock: the fence publishes earlier writes, then the owner slot is cleared
// and the previous owner is handed back.
int BSNonReentrantSpinLock_Unlock(int *pOwner)
{
    _mm_mfence();
    return (int)_InterlockedExchange((long *)pOwner, 0);
}

// @f4 0x1400071b0  bsresource/bsresourcestreamer.h:352
extern "C" {
void* BSTIntrusiveRBTree_Iterate_BSStaticTriShapeDB(void* object);
void BSTIntrusiveRBTree_Remove_BSStaticTriShapeDB(void* object);
}

void BSTIntrusiveRBTree_Remove_BSStaticTriShapeDB_remove(void* self, void* object) // src: Fallout 4 1.10.163
{
    void*& current = *reinterpret_cast<void**>(
        static_cast<unsigned char*>(self) + 0x240490);
    if (object == current)
        current = BSTIntrusiveRBTree_Iterate_BSStaticTriShapeDB(object);

    BSTIntrusiveRBTree_Remove_BSStaticTriShapeDB(object);
}

// @f4 0x1400071f0  bsresource/bsresourcestreamer.h:352
extern "C" {
void* BSTIntrusiveRBTree_Iterate_BSAnimationDBData(void* item);
void BSTIntrusiveRBTree_Remove_BSAnimationDBData(void* item);
}

void BSResource_Streamer_UnscheduleRequest_BSAnimationDBData(void* self, void* item)
{
    void** current = reinterpret_cast<void**>(
        static_cast<unsigned char*>(self) + 0x22490);

    if (item == *current)
        *current = BSTIntrusiveRBTree_Iterate_BSAnimationDBData(item);

    BSTIntrusiveRBTree_Remove_BSAnimationDBData(item);
}

// @f4 0x140007230  bscore/BSCoreMessage.h:216
void noop()
{
}

// @f4 0x14299fda0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAIWorldLocation {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAIWorldLocation();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAIWorldLocation()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAIWorldLocation);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAIWorldLocation

// @f4 0x14299fdb0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSAIWorldLocation {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSAIWorldLocation();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSAIWorldLocation()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSAIWorldLocation);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSAIWorldLocation

// @f4 0x14299fdc0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAIWorldLocation {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAIWorldLocation();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAIWorldLocation()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAIWorldLocation);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAIWorldLocation

// @f4 0x14299fdd0  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSAIWorldLocation();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSAIWorldLocation()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSAIWorldLocation);
}

// @f4 0x14299fde0  bsanimation/BSSubGraphDataTypes.h:71
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char EmptyIdentifierSC_BGSAIWorldLocation[];

void SubgraphIdentifier_ctor_uint64(unsigned char* data, int flags);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSAIWorldLocation()
{
    SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSAIWorldLocation, 0);
}

// @f4 0x142b51590
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAIWorldLocation {
// Does nothing (an empty override or callback).
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAIWorldLocation()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAIWorldLocation

// @f4 0x142b515a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSAIWorldLocation {
// Does nothing (an empty override or callback).
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSAIWorldLocation()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSAIWorldLocation

// @f4 0x142b515b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAIWorldLocation {
// Does nothing (an empty override or callback).
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAIWorldLocation()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAIWorldLocation

// @f4 0x142b515c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSAIWorldLocation {
// Does nothing (an empty override or callback).
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSAIWorldLocation()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSAIWorldLocation

// @f4 0x142b515d0
namespace ns_atexit_BSTSingletonImplicit_instance_IAIWorldLocation {
extern unsigned char instance_at_8_BGSAIWorldLocation[];
void BSTScatterTableBase_dtor_IAIWorldLocation(void*);

void atexit_BSTSingletonImplicit_instance_IAIWorldLocation()
{
    BSTScatterTableBase_dtor_IAIWorldLocation(instance_at_8_BGSAIWorldLocation);
}
}   // namespace ns_atexit_BSTSingletonImplicit_instance_IAIWorldLocation
