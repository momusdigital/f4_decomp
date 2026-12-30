// Functions of shared/tesforms/gameplay/BGSAutoWeaponSoundDef in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include "BSTArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "TESForm.h"
#include "shared/FactoryMapEntry.h"
#include "shared/IBSTCreator.h"
#include "shared/PolymorphicObject.h"
#include "TESFileContainer.h"
#include "shared/HashEntry.h"
#include "shared/BSTDerivedCreator.h"
#include "BSScrapArray.h"
#include "fields/BGSAutoWeaponSoundDef.h"
#include "types/BGSSoundCategory.h"
#include "shared/BSISoundDescriptor.h"
#include "shared/ScatterEntry.h"
#include "enums/BSCRC32.h"

// @f4 0x1402cb2f0  shared/tesforms/gameplay/BGSAutoWeaponSoundDef.cpp:47
namespace ns_BGSAutoWeaponSoundDef_ctor {
// The class's vtable.  src: RTTI (BGSAutoWeaponSoundDef)
extern "C" const unsigned char BGSAutoWeaponSoundDef_vftable[];

// Initialises the heap block of a BSTArray.  src: reasoned (call order and body)
extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

// Initialises the element count of a BSTArray.  src: reasoned (call order and body)
extern "C" void BSTArrayBase_ctor(BSTArrayBase* base);

// A sound descriptor: the base class of every BGSSoundDescriptorForm user.
// src: PDB 1.10.155
class BGSSoundCategory;
struct BGSSoundDescriptor
{
    void* pVTable;          // 0x00
    BGSSoundCategory* pCategory;        // 0x08
    uint32_t uiAlternateID; // 0x10
    uint32_t pad014;        // 0x14
};

// The array of per-rate-of-fire data.  src: PDB 1.10.155
struct RateOfFireDataArray
{
    BSTArrayHeapAllocator allocator; // 0x00
    BSTArrayBase base;               // 0x10
};

// src: PDB 1.10.155
class BGSSoundDescriptorForm;
struct BGSAutoWeaponSoundDef : BGSSoundDescriptor
{
    BGSSoundDescriptorForm* pBaseDescriptor;        // 0x18
    RateOfFireDataArray rateData; // 0x20

    BGSAutoWeaponSoundDef();
};

BGSAutoWeaponSoundDef::BGSAutoWeaponSoundDef()
{
    RateOfFireDataArray* pRateData = &rateData;
    BGSSoundDescriptor& head = *this;
    head.pCategory = nullptr;
    head.uiAlternateID = 0;
    head.pVTable = (void*)BGSAutoWeaponSoundDef_vftable;
    pBaseDescriptor = nullptr;
    BSTArrayHeapAllocator_ctor(&pRateData->allocator);
    BSTArrayBase_ctor(&pRateData->base);
}
}   // namespace ns_BGSAutoWeaponSoundDef_ctor

// @f4 0x1402cb340  shared/tesforms/gameplay/BGSAutoWeaponSoundDef.cpp:50
namespace ns_BGSAutoWeaponSoundDef_dtor {
void BSTArrayBase_dtor(BSTArrayBase*) throw();
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*) throw();

struct StoredArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;
    ~StoredArray() throw()
    {
        if (allocator.data) {
            allocator.Deallocate();
            entries.size = 0;
        }
        BSTArrayBase_dtor(&entries);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

// src: RTTI (vtable ??_7BSISoundDescriptor@@6B@)
class BSISoundDescriptor
{
public:
    virtual ~BSISoundDescriptor() throw();

    char pad08[0x18];
};

// src: RTTI (vtable ??_7BGSAutoWeaponSoundDef@@6B@)
class BGSAutoWeaponSoundDef : public BSISoundDescriptor
{
public:
    virtual ~BGSAutoWeaponSoundDef() throw();

    StoredArray sounds;     // 0x20
};

BGSAutoWeaponSoundDef::~BGSAutoWeaponSoundDef() throw()
{
}
}   // namespace ns_BGSAutoWeaponSoundDef_dtor

// @f4 0x1402cb3a0  shared/tesforms/gameplay/BGSAutoWeaponSoundDef.cpp:32
namespace ns_BGSAutoWeaponSoundDef_GetTypeS {
extern int uiAutoWeaponSoundDefKey;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int BGSAutoWeaponSoundDef_GetTypeS()
{
    if (uiAutoWeaponSoundDefKey == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&uiAutoWeaponSoundDefKey, "BGSAutoWeaponSoundDef", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return uiAutoWeaponSoundDefKey;
}
}   // namespace ns_BGSAutoWeaponSoundDef_GetTypeS

// @f4 0x1402cb3e0  shared/tesforms/gameplay/BGSAutoWeaponSoundDef.cpp:310
namespace ns_BGSAutoWeaponSoundDef_GetAutoWeaponSoundHandle {
struct SoundHandle;
struct SoundManager;
struct Weapon;
struct WeaponInstance;

struct WeaponInstanceView
{
    const Weapon* weapon;
    const WeaponInstance* instance;
};

struct SoundDescriptorDispatch;


struct BGSSoundDescriptorForm
{
    uint8_t formData[0x20];
    BSISoundDescriptor descriptor;
};

struct ExtraResolutionData
{
    uint32_t nameId;
    const uint32_t* value;
};

extern uint32_t uiAutoWeaponSoundDefKey;

float TESObjectWEAP_GetShotsPerSecond(const Weapon* weapon, const WeaponInstance* instance);
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* id, const char* name, uint32_t encoding, uint32_t seed);
SoundManager* BSAudioManager_QInstance();
bool BSAudioManager_GetSoundHandle(SoundManager* manager, SoundHandle* handle, BSISoundDescriptor* descriptor,
    float volume, uint32_t flags, const ExtraResolutionData* parameter);

bool BGSAutoWeaponSoundDef_GetAutoWeaponSoundHandle(SoundHandle* arhOutput, BGSSoundDescriptorForm* arDescriptor, float afDist,
    uint32_t auiFlags, const WeaponInstanceView& weapon)
{
    const WeaponInstance* instance = weapon.instance;
    const Weapon* baseWeapon = weapon.weapon;
    const uint32_t rate = static_cast<uint32_t>(TESObjectWEAP_GetShotsPerSecond(baseWeapon, instance) * 60.0f);
    if (!uiAutoWeaponSoundDefKey)
        BSCRC32_GenerateCRC_char_ForceCaseMode(&uiAutoWeaponSoundDefKey, "BGSAutoWeaponSoundDef", BSCRC32::FORCE_CASE_NONE, 0);

    const ExtraResolutionData resData = { uiAutoWeaponSoundDefKey, &rate };
    BSISoundDescriptor* descriptor = arDescriptor ? &arDescriptor->descriptor : 0;
    return BSAudioManager_GetSoundHandle(BSAudioManager_QInstance(), arhOutput, descriptor, afDist, auiFlags, &resData);
}
}   // namespace ns_BGSAutoWeaponSoundDef_GetAutoWeaponSoundHandle

// @f4 0x1402cb4b0  shared/tesforms/gameplay/BGSAutoWeaponSoundDef.cpp:55
extern uint8_t TESForm_RTTI_Type_Descriptor[];
extern uint8_t BGSSoundDescriptorForm_RTTI_Type_Descriptor[];
extern uint64_t TESForm_GetFormByNumericID(uint32_t);
extern uint64_t TESForm_GetFile(uint64_t, uint32_t);
extern void TESForm_AddCompileIndex(uint64_t, uint64_t);
extern void BGSSoundDescriptor_InitItem(void);

void BGSAutoWeaponSoundDef_InitItem(int64_t self,int64_t apOwner)
{
  uint64_t value1;
  int buffer8 [2];

  BGSSoundDescriptor_InitItem();
  if (((*(int64_t *)&((fields::BGSAutoWeaponSoundDef *)self)->pBaseDescriptor != 0) &&
      (buffer8[0] = *(int *)(self + 0x18), buffer8[0] != 0)) && (apOwner != 0)) {
    value1 = TESForm_GetFile((uint64_t)(apOwner), (uint32_t)(0xffffffff));
    TESForm_AddCompileIndex((uint64_t)(buffer8), (uint64_t)(value1));
    value1 = TESForm_GetFormByNumericID((uint32_t)(buffer8[0]));
    value1 = (uint64_t)__RTDynamicCast((void *)(value1), (int32_t)(0), (void *)(TESForm_RTTI_Type_Descriptor), (void *)(BGSSoundDescriptorForm_RTTI_Type_Descriptor), (int)(0));
    *(uint64_t *)&((fields::BGSAutoWeaponSoundDef *)self)->pBaseDescriptor = value1;
  }
  return;
}

// @f4 0x1402cb810  shared/tesforms/gameplay/BGSAutoWeaponSoundDef.cpp:190
namespace ns_BGSAutoWeaponSoundDef_DoGetType {
extern int uiAutoWeaponSoundDefKey;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int BGSAutoWeaponSoundDef_DoGetType()
{
    if (uiAutoWeaponSoundDefKey == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&uiAutoWeaponSoundDefKey, "BGSAutoWeaponSoundDef", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return uiAutoWeaponSoundDefKey;
}
}   // namespace ns_BGSAutoWeaponSoundDef_DoGetType

// @f4 0x1402cb850  shared/tesforms/gameplay/BGSAutoWeaponSoundDef.cpp:197
namespace ns_BGSAutoWeaponSoundDef_DoGetMaxAudibleDistance {
extern "C" float BGSSoundDescriptorForm_GetMaxAudibleDistance(void* rcx);

extern "C" float real_7f7fffff;

class BGSSoundDescriptorForm;
struct BGSAutoWeaponSoundDef {
    uint8_t unk00[0x18];
    BGSSoundDescriptorForm* pBaseDescriptor;
};

extern "C" float BGSAutoWeaponSoundDef_DoGetMaxAudibleDistance(const BGSAutoWeaponSoundDef* self)
{
    void* ptr = self->pBaseDescriptor;
    if (ptr != nullptr)
    {
        return BGSSoundDescriptorForm_GetMaxAudibleDistance(ptr);
    }
    return real_7f7fffff;
}
}   // namespace ns_BGSAutoWeaponSoundDef_DoGetMaxAudibleDistance

// @f4 0x1402cb870  shared/tesforms/gameplay/BGSAutoWeaponSoundDef.cpp:206
namespace ns_BGSAutoWeaponSoundDef_DoGetIsLoop {
struct BGSAutoWeaponSoundDef;

struct BGSAutoWeaponSoundDef
{
	char pad00[0x18];
	unsigned __int64 pBaseDescriptor;
};

unsigned char BGSSoundDescriptorForm_GetIsLoop(unsigned __int64);

unsigned char BGSAutoWeaponSoundDef_DoGetIsLoop(const BGSAutoWeaponSoundDef* apThis)
{
	unsigned __int64 u182 = apThis->pBaseDescriptor;
	if (u182)
	{
	unsigned char isLoop = BGSSoundDescriptorForm_GetIsLoop(u182);
	unsigned __int64 v1 = isLoop;
	if ((unsigned char)v1)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_BGSAutoWeaponSoundDef_DoGetIsLoop

// @f4 0x1402cb8a0  shared/tesforms/gameplay/BGSAutoWeaponSoundDef.cpp:213
namespace ns_BGSAutoWeaponSoundDef_DoHasChildForm {
struct Child
{
    bool BGSSoundDescriptorForm_HasChildForm(void* arg, uint32_t depth);
};

class Owner
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual void Unknown38();
    virtual void Unknown40();
    virtual void Unknown48();
    virtual bool Check(void* arg, uint32_t depth);   // slot 10

    uint8_t pad[0x10];
    Child* child;     // 0x18
};

bool Owner::Check(void* apFormToLookFor, uint32_t auiRecursionLimit)
{
    if (child && auiRecursionLimit && child->BGSSoundDescriptorForm_HasChildForm(apFormToLookFor, auiRecursionLimit - 1))
        return true;
    return false;
}
}   // namespace ns_BGSAutoWeaponSoundDef_DoHasChildForm

// @f4 0x1402cb8e0  shared/tesforms/gameplay/BGSAutoWeaponSoundDef.cpp:219
namespace ns_BGSAutoWeaponSoundDef_DoResolve {
namespace BSCRC32 {
    enum ForceCaseMode { PreserveCase }; // inferred label
    unsigned GenerateCRC(unsigned&, const char* __restrict, ForceCaseMode, unsigned);
}

extern unsigned uiAutoWeaponSoundDefKey; // uiAutoWeaponSoundDefKey
extern const char str_BGSAutoWeaponSoundDef[]; // "BGSAutoWeaponSoundDef"

namespace BSResource {
    struct FileID {
        unsigned uiFile;
        unsigned uiExt;
    };
    struct ID : FileID {
        unsigned uiDir;

        ID& operator=(const ID& other)
        {
            uiDir = other.uiDir;
            uint64_t file = (uint64_t(other.uiExt) << 32) | other.uiFile;
            uiFile = unsigned(file);
            uiExt = unsigned(file >> 32);
            return *this;
        }
    };
}

class BSISoundDescriptor {
public:
    struct Resolution {
        BSResource::ID File;
        unsigned uiSourceID;
    };
    struct ExtraResolutionData {
        unsigned uiTypeID;
        void* pPayload;
    };
    virtual ~BSISoundDescriptor();
    virtual bool DoResolve(Resolution&, float, ExtraResolutionData*) const;
};

class TESFileArray;
class BGSSoundDescriptorForm : public TESForm, public BSISoundDescriptor {};

class BGSSoundDescriptor : public BSISoundDescriptor {
    BGSSoundCategory* category; // inferred from InitItem
    unsigned uiUnknown10; // meaning unknown
};

template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned i) const { return static_cast<const T*>(this->data)[i]; }
    const T& GetLast() const { return (*this)[size - 1]; }
};

class BGSAutoWeaponSoundDef : public BGSSoundDescriptor {
protected:
    virtual bool DoResolve(Resolution&, float, ExtraResolutionData*) const;
private:
    struct RateOfFireData {
        unsigned rate; // inferred
        BSResource::ID file; // inferred
    };
    BGSSoundDescriptorForm* pBaseDescriptor;
    BSTArray<RateOfFireData> RateDataA;
};

// src: PC_PDB_2019 0x1402cb8e0
bool BGSAutoWeaponSoundDef::DoResolve(Resolution& arResolution, float afDistance, ExtraResolutionData* apData) const
{
    if (!pBaseDescriptor || !pBaseDescriptor->DoResolve(arResolution, afDistance, apData))
        return false;
    if (apData) {
        if (!uiAutoWeaponSoundDefKey)
            BSCRC32::GenerateCRC(uiAutoWeaponSoundDefKey, str_BGSAutoWeaponSoundDef, BSCRC32::PreserveCase, 0);
        if (apData->uiTypeID == uiAutoWeaponSoundDefKey && 0 < RateDataA.size) {
            unsigned rate = *static_cast<const unsigned*>(apData->pPayload);
            unsigned index = 0;
            if (rate <= RateDataA[0].rate) {
                arResolution.File = RateDataA[0].file;
            } else {
                const RateOfFireData& last = RateDataA.GetLast();
                if (rate >= last.rate) {
                    arResolution.File = last.file;
                    index = RateDataA.size - 1;
                } else {
                    bool found = false;
                    for (unsigned i = 1; !found && i < RateDataA.size; ++i) {
                        if (RateDataA[i].rate >= rate) {
                            found = true;
                            int above = int(RateDataA[i].rate - rate);
                            int below = int(rate - RateDataA[i - 1].rate);
                            index = above > below ? i - 1 : i;
                            arResolution.File = RateDataA[index].file;
                        }
                    }
                }
            }
            arResolution.uiSourceID |= index << 24;
        }
    }
    return true;
}
}   // namespace ns_BGSAutoWeaponSoundDef_DoResolve

// @f4 0x1402cbab0  shared/tesforms/gameplay/BGSAutoWeaponSoundDef.cpp:284
namespace ns_BGSAutoWeaponSoundDef_DoMultiResolve {
// The argument reset.  src: traced callee
extern "C" void BSTArray_BSISoundDescriptor_Resolution_BSScrapArrayAllocator_SetSize(void* a1, int a2);

// The sound argument.  src: reasoned name
struct SoundArg {
    uint8_t m_pad000[8];
    void* m_pField8;   // +0x08
};

// The sound definition's virtual table; slot 1 starts the sound.  src: reasoned name
struct SoundDefVTable {
    void* m_pad000;
    bool (*m_pMethod1)(void* self, void* a2, float a3, void* a4);   // +0x08
};

// The sound definition.  src: RTTI (BGSStandardSoundDef)
struct BGSAutoWeaponSoundDef {
    SoundDefVTable* m_pVTable;   // +0x00
};

// Resets the argument and starts the sound.  src: reasoned name
bool BGSStandardSoundDef_DoMultiResolve(BGSAutoWeaponSoundDef* self, SoundArg* arResolutionA, void* apData)
{
    BSTArray_BSISoundDescriptor_Resolution_BSScrapArrayAllocator_SetSize(arResolutionA, 1);

    void* field8 = arResolutionA->m_pField8;
    return self->m_pVTable->m_pMethod1(self, field8, 0.0f, apData);
}
}   // namespace ns_BGSAutoWeaponSoundDef_DoMultiResolve

// @f4 0x1402cbb00  shared/tesforms/gameplay/BGSAutoWeaponSoundDef.cpp:293
namespace ns_BGSAutoWeaponSoundDef_DoAudibilityTest {
struct BSISoundDescriptor
{
    virtual void unknown000();
    virtual void DoResolve();
    virtual void DoMultiResolve();
    virtual bool DoAudibilityTest();
};

struct BGSSoundDescriptorForm
{
    uint8_t unknown000[0x20];
    BSISoundDescriptor unknown020;
};

struct BGSAutoWeaponSoundDef
{
    uint8_t unknown000[0x18];
    BGSSoundDescriptorForm* pBaseDescriptor;
};

bool BGSAutoWeaponSoundDef_DoAudibilityTest(BGSAutoWeaponSoundDef* object)
{
    BGSSoundDescriptorForm* container = object->pBaseDescriptor;
    if (container != NULL && container->unknown020.DoAudibilityTest())
        return true;
    return false;
}
}   // namespace ns_BGSAutoWeaponSoundDef_DoAudibilityTest

// @f4 0x1402cbb30  shared/tesforms/gameplay/BGSAutoWeaponSoundDef.cpp:299
namespace ns_BGSAutoWeaponSoundDef_DoGetMultiResolves {
class BGSAutoWeaponSoundDef;

// src: RTTI and CommonLibF4, BSISoundDescriptor::DoGetMultiResolves, slot 4.
extern "C" bool BGSAutoWeaponSoundDef_DoGetMultiResolves(const BGSAutoWeaponSoundDef*)
{
    return false;
}
}   // namespace ns_BGSAutoWeaponSoundDef_DoGetMultiResolves

// @f4 0x1402cbb40  bscore/BSTArray.inl:1352
void BSTArray_ConstructItems_BGSAutoWeaponSoundDef(int64_t *self,uint64_t aiStartIndex,uint32_t aiCount,uint32_t *aP0)

{

  uint32_t *destination1;

  uint32_t *destination2;

  uint64_t value3;

  destination1 = (uint32_t *)((aiStartIndex & 0xffffffff) * 0x10 + *self);

  if (aiCount != 0) {

    destination2 = destination1 + 3;

    value3 = (uint64_t)aiCount;

    do {

      if (destination1 != (uint32_t *)0x0) {

        *destination1 = *aP0;

        destination2[-2] = aP0[1];

        destination2[-1] = aP0[2];

        *destination2 = aP0[3];

      }

      destination1 = destination1 + 4;

      destination2 = destination2 + 4;

      value3 = value3 - 1;

    } while (value3 != 0);

  }

  return;

}

// @f4 0x1402cbb90  bscore/BSTScatterTable.h:962
typedef void (*VisitFn)(void* key, void* val);

void BSTScatterTableBase_KillTable_BGSSoundDescriptor(void* self, VisitFn fn, bool resetCount)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* entries = *reinterpret_cast<uint8_t**>(base + 0xd8);
    if (entries != nullptr) {
        uint32_t cap = *reinterpret_cast<uint32_t*>(base + 0x4);
        while (cap != 0) {
            --cap;
            if (*reinterpret_cast<void**>(entries + 0x10) != nullptr) {
                fn(entries, entries + 0x8);
                *reinterpret_cast<void**>(entries + 0x10) = nullptr;
            }
            entries += 0x18;
        }
        if (resetCount) {
            *reinterpret_cast<uint32_t*>(base + 0x4) = 0;
            *reinterpret_cast<void**>(base + 0xd8) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(base + 0x4) = 0;
    }
    uint32_t cap = *reinterpret_cast<uint32_t*>(base + 0x4);
    *reinterpret_cast<uint32_t*>(base + 0x8) = cap;
    *reinterpret_cast<uint32_t*>(base + 0xc) = cap;
}

// @f4 0x1402cbc20  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BGSAutoWeaponSoundDef {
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_BGSSoundDescriptor(HashTable* table, HashEntry* entries);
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
bool BSTScatterTableKernel_SetAt_BGSAutoWeaponSoundDef(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const uintptr_t* aValue)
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
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSSoundDescriptor(table, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSAutoWeaponSoundDef

// @f4 0x1402cbd90  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BGSAutoWeaponSoundDef {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

// Hash of a 32-bit key.
inline uint32_t Hash(uint32_t key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

struct MapValue;

// Hash map keyed by 32-bit values with its buckets at 0xd8.
struct HashMap
{
    uint8_t header[0xd8];
    HashEntry* entries;  // 0xd8

    bool BSTScatterTableKernel_SetAt_BGSAutoWeaponSoundDef(HashEntry* buckets, uint32_t hash, const uint32_t* key, MapValue* value, void* extra);
    void BSTScatterTableBase_Rehash_BGSSoundDescriptor();
    void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BGSAutoWeaponSoundDef(const uint32_t* key, MapValue* value, void* extra);
};

// Inserts the key, growing the table until the insert succeeds.
void HashMap::BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BGSAutoWeaponSoundDef(const uint32_t* aKey, MapValue* aValue, void* arPreviousValue)
{
    uint32_t hash = Hash(*aKey);
    while (!BSTScatterTableKernel_SetAt_BGSAutoWeaponSoundDef(entries, hash, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_BGSSoundDescriptor();
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BGSAutoWeaponSoundDef

// @f4 0x1402cbe30  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_BGSAutoWeaponSoundDef {
class BGSSoundDescriptor;
class BGSAutoWeaponSoundDef;


// Registry that maps keys to the factories creating products of one base type.
template <class Key, class Product, int Buckets>
class BSTCreateFactoryManager
{
public:
    // Hash map from key to factory.
    class FactoryMap
    {
    public:
        void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BGSAutoWeaponSoundDef_2(const Key& key, void* const& factory);
    };

    static BSTCreateFactoryManager* BSTSingletonImplicit_QInstance_BGSSoundDescriptor();

    void* vtable;
    FactoryMap factories;
};

// Factory that registers itself with the manager under its key when constructed.
template <class Creator, class Manager>
class AutoRegisterFactory
{
public:
    virtual ~AutoRegisterFactory() {}

    AutoRegisterFactory(const uint32_t& key)
    {
        Manager::BSTSingletonImplicit_QInstance_BGSSoundDescriptor()->factories.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BGSAutoWeaponSoundDef_2(key, this);
    }
};

template <class Product, class Manager>
class AutoRegisterCreator
    : public AutoRegisterFactory<BSTDerivedCreator<Product, BGSSoundDescriptor>, Manager>
{
public:
    virtual ~AutoRegisterCreator() {}

    AutoRegisterCreator(const uint32_t& key)
        : AutoRegisterFactory<BSTDerivedCreator<Product, BGSSoundDescriptor>, Manager>(key)
    {
    }

    AutoRegisterCreator* AutoRegisterCreator_ctor_BGSAutoWeaponSoundDef(const uint32_t& key);
};

typedef AutoRegisterCreator<BGSAutoWeaponSoundDef, BSTCreateFactoryManager<uint32_t, BGSSoundDescriptor, 8> >
    AutoWeaponSoundCreator;

// Constructs the creator for automatic-weapon sound descriptors and registers it under key.
template <>
AutoWeaponSoundCreator* AutoWeaponSoundCreator::AutoRegisterCreator_ctor_BGSAutoWeaponSoundDef(const uint32_t& arIdentifier)
{
    this->AutoRegisterCreator::AutoRegisterCreator(arIdentifier);
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSAutoWeaponSoundDef

// @f4 0x1402cbe80  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BGSAutoWeaponSoundDef {
class BGSSoundDescriptor;
class BGSAutoWeaponSoundDef;


// Registry that maps keys to the factories creating products of one base type.
template <class Key, class Product, int Buckets>
class BSTCreateFactoryManager
{
public:
    // Hash map from key to factory.
    class FactoryMap
    {
    public:
        void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BGSAutoWeaponSoundDef_2(const Key& key, void* const& factory);
    };

    static BSTCreateFactoryManager* BSTSingletonImplicit_QInstance_BGSSoundDescriptor();

    void* vtable;
    FactoryMap factories;
};

// Factory that registers itself with the manager under its key when constructed.
template <class Creator, class Manager>
class AutoRegisterFactory
{
public:
    virtual ~AutoRegisterFactory() {}
    AutoRegisterFactory* AutoRegisterFactory_ctor_BGSAutoWeaponSoundDef(const uint32_t& key);

    AutoRegisterFactory(const uint32_t& key)
    {
        Manager::BSTSingletonImplicit_QInstance_BGSSoundDescriptor()->factories.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BGSAutoWeaponSoundDef_2(key, this);
    }
};

typedef AutoRegisterFactory<
    BSTDerivedCreator<BGSAutoWeaponSoundDef, BGSSoundDescriptor>,
    BSTCreateFactoryManager<uint32_t, BGSSoundDescriptor, 8>
> AutoWeaponSoundFactory;

template <>
AutoWeaponSoundFactory* AutoWeaponSoundFactory::AutoRegisterFactory_ctor_BGSAutoWeaponSoundDef(const uint32_t& aIdentifier)
{
    this->AutoWeaponSoundFactory::AutoRegisterFactory(aIdentifier);
    return this;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSAutoWeaponSoundDef

// @f4 0x1402cbed0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BGSAutoWeaponSoundDef_RateOfFireData_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSAutoWeaponSoundDef_RateOfFireData_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSAutoWeaponSoundDef_RateOfFireData_BSTArrayHeapAllocator_ctor

// @f4 0x1402cbef0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSAudioMonitor_Request_BSTSmallArrayHeapAllocator_24_ctor {
void BSTArrayBase_ctor(BSTArrayBase* base);

// A BSTArray with a 24-byte inline buffer (BSTSmallArray layout: the capacity's high bit marks inline storage).
// src: reasoned name
struct BSTSmallArray24 {
    BSTSmallArray24();

    uint32_t capacity;
    uint64_t inlineBuffer[3];
    BSTArrayBase base;
};

BSTSmallArray24::BSTSmallArray24()
{
    capacity = 0x80000000;
    BSTArrayBase_ctor(&base);
}
}   // namespace ns_BSTArray_BSAudioMonitor_Request_BSTSmallArrayHeapAllocator_24_ctor

// @f4 0x1402cc030  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_BSAudioMonitor_Request_3_ctor {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_BSAudioMonitor_Request_3_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x20);
    return apArg1;
}
}   // namespace ns_BSTSmallArray_BSAudioMonitor_Request_3_ctor

// @f4 0x1402cc100  shared/audio/BGSAudio.h:78
void* BSResource_PrepareName(void* apBuffer, int aiSize, const char* apName, const char* apPrefix);

void* BGSAudio_FXContext_ctor(char* apThis, const char* apName)
{
	*reinterpret_cast<void**>(apThis + 0x108) = BSResource_PrepareName(apThis, 0x104, apName, "sound\\");
	return apThis;
}

// @f4 0x1402cc160  bsaudio/BSISoundDescriptor.h:63
namespace ns_BSISoundDescriptor_Resolution_ctor {
extern "C" uint32_t BSFixedString_QEmptyString_local_static_guard;
extern "C" uint8_t BSFixedString_QEmptyString_empty;
extern "C" const char str_empty[];
extern "C" uint8_t atexit_BSFixedString_QEmptyString_empty_address;

extern "C" void BSFixedString_ctor_char(void* object, const char* text);
extern "C" void atexit_atonexit(void* target);
extern "C" void* BSFixedString_QString(void* text);

struct Pair
{
    uint32_t low;
    uint32_t high;
};

struct Resolution
{
    uint64_t unk00;
    uint32_t unk08;
    Pair unk0c;
    uint32_t unk14;
    Pair unk18;
    Pair unk20;
    Pair unk28;
    uint32_t unk30;
    uint32_t unk34;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    BSTArrayBase array;
};

extern "C" void BSResource_ID_ctor_char_BSResourceID(Resolution* object, void* value);
extern "C" void BSTArrayBase_ctor(BSTArrayBase* array);

Resolution* BSISoundDescriptor_Resolution_ctor(Resolution* object)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, str_empty);
        atexit_atonexit(&atexit_BSFixedString_QEmptyString_empty_address);
    }
    void* value = BSFixedString_QString(&BSFixedString_QEmptyString_empty);
    BSResource_ID_ctor_char_BSResourceID(object, value);
    uint64_t zero = 0;
    *(uint64_t*)&object->unk0c = zero;
    object->unk14 = (uint32_t)zero;
    *(uint64_t*)&object->unk18 = zero;
    *(uint64_t*)&object->unk20 = zero;
    *(uint64_t*)&object->unk28 = zero;
    object->unk30 = 0x80000000;
    BSTArrayBase_ctor(&object->array);
    return object;
}
}   // namespace ns_BSISoundDescriptor_Resolution_ctor

// @f4 0x1402cc200  bscore/BSTArray.inl:155
namespace ns_BSTArray_BGSAutoWeaponSoundDef_RateOfFireData_BSTArrayHeapAllocator_dtor {
struct BGSAutoWeaponSoundDef_RateOfFireData;  // BGSAutoWeaponSoundDef::RateOfFireData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSAutoWeaponSoundDef::RateOfFireData, BSTArrayHeapAllocator>
struct BGSAutoWeaponSoundDef_RateOfFireDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSAutoWeaponSoundDef_RateOfFireData_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSAutoWeaponSoundDef_RateOfFireDataArray::BSTArray_BGSAutoWeaponSoundDef_RateOfFireData_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BGSAutoWeaponSoundDef_RateOfFireData_BSTArrayHeapAllocator_dtor

// @f4 0x1402cc240  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSAudioMonitor_Request_BSTSmallArrayHeapAllocator_24_dtor {
struct Object
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* pointer;
    uint8_t unknown010[0x10];
    uint32_t value;
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(Object* object);
void BSTArrayBase_dtor(uint32_t* value);

void BSTArray_BSAudioMonitor_Request_BSTSmallArrayHeapAllocator_24_dtor(Object* object)
{
    void* target = (object->flags & 0x80000000) != 0 ? (void*)&object->pointer : object->pointer;
    if (target != NULL)
    {
        BSTSmallArrayHeapAllocatorCore_Deallocate(object);
        object->value = 0;
    }
    BSTArrayBase_dtor(&object->value);
}
}   // namespace ns_BSTArray_BSAudioMonitor_Request_BSTSmallArrayHeapAllocator_24_dtor

// @f4 0x1402cc2d0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BGSSoundDescriptor {
// One 0x18-byte record of the owner's table.
struct Record {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

// Owner layout as used here.
struct Owner {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint8_t unk_10[0xc8];
    Record* records;
};

extern void BSTScatterTableKernel_NoOpFunctor_BGSSoundDescriptor(Record* record, uint64_t* payload);

// Releases each record that holds a pointer, then empties the table.
void BSTScatterTableBase_dtor_BGSSoundDescriptor(Owner* owner) {
    Record* records = owner->records;
    if (records != 0) {
        uint32_t remaining = owner->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (records->field_10 != 0) {
                    BSTScatterTableKernel_NoOpFunctor_BGSSoundDescriptor(records, &records->field_08);
                    records->field_10 = 0;
                }
                ++records;
            } while (remaining != 0);
        }
        owner->count = 0;
        owner->field_08 = 0;
        owner->records = 0;
    } else {
        owner->count = 0;
        owner->field_08 = 0;
    }
    owner->field_0c = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BGSSoundDescriptor

// @f4 0x1402cc390
namespace ns_BSTSmallArray_BSAudioMonitor_Request_3_dtor {
// BSTSmallArray_BSAudioMonitor_Request_3_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTSmallArray_BSAudioMonitor_Request_3_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 20
};

void SmallArray::BSTSmallArray_BSAudioMonitor_Request_3_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTSmallArray_BSAudioMonitor_Request_3_dtor

// @f4 0x1402cc420
namespace ns_BSISoundDescriptor_Resolution_dtor {
// Destroys the small-buffer array member at +0x30: frees its storage when it has any, clears the count, then runs
// the BSTArrayBase destructor. The top bit of the array's first field selects its inline storage.
// src: reasoned name unknown; kept as the placeholder.

struct SmallArray {
    uint32_t flags;
    uint32_t unk04;
    union {
        void* heap;
        uint8_t local[0x18];
    } storage;
    BSTArrayBase base;
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallArray* array);   // frees the storage
void BSTArrayBase_dtor(BSTArrayBase* base);           // BSTArrayBase's destructor

struct Resolution {
    uint8_t unk00[0x30];
    SmallArray array;
};

void BSISoundDescriptor_Resolution_dtor(Resolution* owner)
{
    SmallArray* array = &owner->array;
    void* data = (array->flags & 0x80000000) ? array->storage.local : array->storage.heap;
    if (data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(array);
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
}
}   // namespace ns_BSISoundDescriptor_Resolution_dtor

// @f4 0x1402cc490
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSAutoWeaponSoundDef {
class BGSSoundDescriptor;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSAutoWeaponSoundDef, BSTCreateFactoryManager<unsigned int, BGSSoundDescriptor, 8>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BGSSoundDescriptor>* AutoRegisterCreator_BGSAutoWeaponSoundDef_ScalarDeletingDestructor(IBSTCreator<BGSSoundDescriptor>* creator, uint32_t flags)
{
    creator->IBSTCreator<BGSSoundDescriptor>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSAutoWeaponSoundDef

// @f4 0x1402cc4e0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSAutoWeaponSoundDef {
class BGSSoundDescriptor;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<BGSAutoWeaponSoundDef, BGSSoundDescriptor>, BSTCreateFactoryManager<unsigned int, BGSSoundDescriptor, 8>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BGSSoundDescriptor>* AutoRegisterFactory_BSTDerivedCreator_BGSAutoWeaponSoundDef_BGSSoundDescriptor_ScalarDeletingDestructor(IBSTCreator<BGSSoundDescriptor>* object, uint32_t flags)
{
    object->IBSTCreator<BGSSoundDescriptor>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSAutoWeaponSoundDef

// @f4 0x1402cc530
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSAutoWeaponSoundDef {
class BGSSoundDescriptor;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI (BSTDerivedCreator<BGSAutoWeaponSoundDef, BGSSoundDescriptor> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<BGSSoundDescriptor>* BSTDerivedCreator_BGSAutoWeaponSoundDef_ScalarDeletingDestructor(IBSTCreator<BGSSoundDescriptor>* creator, uint32_t flags)
{
    creator->IBSTCreator<BGSSoundDescriptor>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSAutoWeaponSoundDef

// @f4 0x1402cc580
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSSoundDescriptor {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<uint, IBSTCreator<BGSSoundDescriptor>*>: one slot of the hash table.
struct UintIBSTCreatorBGSSoundDescriptorEntry {
    uint32_t key;
    void* value;
    UintIBSTCreatorBGSSoundDescriptorEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintIBSTCreatorBGSSoundDescriptorEntry* BSTScatterTableEntry_scalar_deleting_dtor_BGSSoundDescriptor(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintIBSTCreatorBGSSoundDescriptorEntry* UintIBSTCreatorBGSSoundDescriptorEntry::BSTScatterTableEntry_scalar_deleting_dtor_BGSSoundDescriptor(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSSoundDescriptor

// @f4 0x1402cc5d0
namespace ns_IBSTCreator_BGSSoundDescriptor_scalar_deleting_dtor {
class BGSSoundDescriptor;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI (IBSTCreator<BGSSoundDescriptor> vtable slot 0, the scalar deleting destructor)
IBSTCreator<BGSSoundDescriptor>* IBSTCreator_BGSSoundDescriptor_ScalarDeletingDestructor(IBSTCreator<BGSSoundDescriptor>* creator, uint32_t flags)
{
    creator->IBSTCreator<BGSSoundDescriptor>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_IBSTCreator_BGSSoundDescriptor_scalar_deleting_dtor

// @f4 0x1402cc620
namespace ns_BGSAutoWeaponSoundDef_scalar_deleting_dtor {
extern "C" const void* const BGSAutoWeaponSoundDef_vftable[];
extern "C" uint64_t MemoryManager_Instance_cbuffer;
extern "C" int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(uint64_t* manager, int* state);
void BSTArrayBase_dtor(void* base);
void BSTArrayHeapAllocator_dtor(void* allocator);
void BGSSoundDescriptor_dtor(void* object);

struct AutoWeaponSoundArray : BSTArrayHeapAllocator {
    BSTArrayBase items;

    void Destroy()
    {
        if (data) {
            Deallocate();
            items.size = 0;
        }
        BSTArrayBase_dtor(&items);
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct BGSAutoWeaponSoundDef {
    const void* const* vtable;
    uint64_t pCategory;
    uint64_t unk10;
    uint64_t pBaseDescriptor;
    AutoWeaponSoundArray RateDataA;
};

BGSAutoWeaponSoundDef* BGSAutoWeaponSoundDef_scalar_deleting_dtor(BGSAutoWeaponSoundDef* object, uint32_t flags)
{
    object->vtable = BGSAutoWeaponSoundDef_vftable;
    object->RateDataA.Destroy();
    BGSSoundDescriptor_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BGSAutoWeaponSoundDef_scalar_deleting_dtor

// @f4 0x1402cc6c0
namespace ns_BGSSoundDescriptor_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSSoundDescriptor_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSSoundDescriptor_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSSoundDescriptor_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSSoundDescriptor_scalar_deleting_dtor

// @f4 0x1402cc720
namespace ns_BSISoundDescriptor_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSISoundDescriptor_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSISoundDescriptor_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSISoundDescriptor_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BSISoundDescriptor_scalar_deleting_dtor

// @f4 0x1402cc770
namespace ns_BSISoundDescriptor_Resolution_scalar_deleting_dtor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);
void BSTArrayBase_dtor(uint32_t* count) throw();

struct InlineArrayStorage
{
    uint32_t capacityAndFlags;
    union
    {
        void* heapEntries;
        void* inlineEntries[3];
    };

    void BSTSmallArrayHeapAllocatorCore_Deallocate() throw();

    void* Data()
    {
        return capacityAndFlags & 0x80000000u ? inlineEntries : heapEntries;
    }
};

struct EntryValues
{
    InlineArrayStorage storage;
    uint32_t count;

    __forceinline ~EntryValues() throw()
    {
        if (storage.Data())
        {
            storage.BSTSmallArrayHeapAllocatorCore_Deallocate();
            count = 0;
        }
        BSTArrayBase_dtor(&count);
    }
};

struct Resolution
{
    uint64_t payload[6];
    EntryValues values;

    Resolution* BSISoundDescriptor_Resolution_scalar_deleting_dtor(uint32_t flags);
};

Resolution* Resolution::BSISoundDescriptor_Resolution_scalar_deleting_dtor(uint32_t flags)
{
    values.EntryValues::~EntryValues();
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSISoundDescriptor_Resolution_scalar_deleting_dtor

// @f4 0x1402cc800  bscore/BSTArray.inl:584
namespace ns_BSTArray_BGSAutoWeaponSoundDef_RateOfFireData_BSTArrayHeapAllocator_Add {
// BGSAutoWeaponSoundDef::RateOfFireData
struct RateOfFireData {
    uint32_t uiFireRate;
    uint32_t FileID_uiFile;
    uint32_t FileID_uiExt;
    uint32_t FileID_uiDir;
};

// BSTArray<BGSAutoWeaponSoundDef::RateOfFireData, BSTArrayHeapAllocator>
struct BGSAutoWeaponSoundDef_RateOfFireDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const RateOfFireData& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BGSAutoWeaponSoundDef_RateOfFireDataArray::Add(const RateOfFireData& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(RateOfFireData));
    if (index != (uint32_t)-1) {
        new (&static_cast<RateOfFireData*>(data)[index]) RateOfFireData(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BGSAutoWeaponSoundDef_RateOfFireData_BSTArrayHeapAllocator_Add

// @f4 0x1402cc880  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BGSAutoWeaponSoundDef {
struct BGSAutoWeaponSoundDef_RateOfFireData;  // BGSAutoWeaponSoundDef::RateOfFireData

// BSTArray<BGSAutoWeaponSoundDef::RateOfFireData, BSTArrayHeapAllocator>
struct BGSAutoWeaponSoundDef_RateOfFireDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSAutoWeaponSoundDef_RateOfFireDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BGSAutoWeaponSoundDef::RateOfFireData) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BGSAutoWeaponSoundDef

// @f4 0x1402cc8e0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BGSAutoWeaponSoundDef {
struct BGSAutoWeaponSoundDef_RateOfFireData;  // BGSAutoWeaponSoundDef::RateOfFireData

// BSTArray<BGSAutoWeaponSoundDef::RateOfFireData, BSTArrayHeapAllocator>
struct BGSAutoWeaponSoundDef_RateOfFireDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSAutoWeaponSoundDef_RateOfFireDataArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BGSAutoWeaponSoundDef

// @f4 0x1402cc910  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSISoundDescriptor_Resolution_BSScrapArrayAllocator_Clear {
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    void Deallocate() throw();
    ScrapHeap* heap;             // 0x00
};

void BSTArrayBase_dtor(BSTArrayBase* base) throw();
struct StackArray;
void BSTSmallArrayHeapAllocatorCore_Deallocate(StackArray* array) throw();

// Havok-style array head: capacity with a DONT_DEALLOCATE flag, and its data pointer.
struct StackArray {
    uint32_t capacityAndFlags;      // 0x00
    uint32_t pad04;
    void* data;                     // 0x08
};

struct Element {
    char pad00[0x30];
    StackArray array;     // 0x30
    char pad40[0x10];
    BSTArrayBase base;              // 0x50
    char pad54[4];

    void Destroy() throw()
    {
        void* block = (array.capacityAndFlags & 0x80000000) ? (void*)&array.data : array.data;
        BSTArrayBase* b = &base;
        if (block) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(&array);
            b->size = 0;
        }
        BSTArrayBase_dtor(b);
    }
};

struct ElementArray : BSScrapArrayAllocator {
    Element* entries;     // 0x08
    uint32_t pad10;
    uint32_t pad14;
    BSTArrayBase base;              // 0x18

    void BSTArray_BSISoundDescriptor_Resolution_BSScrapArrayAllocator_Clear(bool deallocate);
};

void ElementArray::BSTArray_BSISoundDescriptor_Resolution_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    Element* e = entries;
    if (e) {
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count; ++i)
            e[i].Destroy();
        if (abFreeMemory)
            Deallocate();
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_BSISoundDescriptor_Resolution_BSScrapArrayAllocator_Clear

// @f4 0x1402cc9b0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSAudioMonitor_Request_BSTSmallArrayHeapAllocator_24_Clear {
// BSTArray_BSAudioMonitor_Request_BSTSmallArrayHeapAllocator_24_Clear: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
};

struct SmallArray {
    void BSTArray_BSAudioMonitor_Request_BSTSmallArrayHeapAllocator_24_Clear(bool a_freeMemory);

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 20
};

void SmallArray::BSTArray_BSAudioMonitor_Request_BSTSmallArrayHeapAllocator_24_Clear(bool abFreeMemory)
{
    if (allocator.Data()) {
        if (abFreeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_BSAudioMonitor_Request_BSTSmallArrayHeapAllocator_24_Clear

// @f4 0x1402cc9f0  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_BSISoundDescriptor {
namespace BSResource
{
    struct ID
    {
        uint32_t m_file;
        uint32_t m_ext;
        uint32_t m_dir;
    };
}

void BSTArrayBase_ctor(BSTArrayBase* a_array);
namespace BSResource { struct ID; }
void BSResource_ID_ctor_char_BSResourceID(BSResource::ID* a_id, const char* a_name);

void BSFixedString_ctor_char(BSFixedString* a_string, const char* a_text);
extern BSFixedString BSFixedString_QEmptyString_empty;
extern int BSFixedString_QEmptyString_local_static_guard;
void atexit_BSFixedString_QEmptyString_empty();
int atexit_atonexit(void (*a_function)());

struct Resolution
{
    BSResource::ID m_id;
    uint32_t m_unk0c;
    uint32_t m_unk10;
    uint32_t m_unk14;
    uint64_t m_unk18;
    uint64_t m_unk20;
    uint64_t m_unk28;
    uint32_t m_unk30;
    uint64_t m_unk38;
    uint64_t m_unk40;
    uint64_t m_unk48;
    BSTArrayBase m_array;

    void Init()
    {
        const char* name = EmptyName();
        BSResource_ID_ctor_char_BSResourceID(&m_id, name);
        m_unk0c = 0;
        m_unk10 = 0;
        m_unk14 = 0;
        m_unk18 = 0;
        m_unk20 = 0;
        m_unk28 = 0;
        uint32_t& sentinel = m_unk30;
        sentinel = 0x80000000;
        BSTArrayBase_ctor(&m_array);
    }

    static const char* EmptyName()
    {
        if (!(BSFixedString_QEmptyString_local_static_guard & 1))
        {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
            atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
        }
        return BSFixedString_QEmptyString_empty.QString();
    }
};

struct ResolutionArray
{
    void* m_allocator;
    Resolution* m_data;

    void BSTArray_ConstructDefaultItems_BSISoundDescriptor(uint32_t a_start, uint32_t a_count);
};

void ResolutionArray::BSTArray_ConstructDefaultItems_BSISoundDescriptor(uint32_t aiStartIndex, uint32_t aiCount)
{
    Resolution* entry = &m_data[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i, ++entry)
    {
        if (entry != 0)
            entry->Init();
    }
}
}   // namespace ns_BSTArray_ConstructDefaultItems_BSISoundDescriptor

// @f4 0x1402ccad0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_BGSAutoWeaponSoundDef_BGSSoundDescriptor_Create {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*) throw();
void BSTArrayBase_ctor(BSTArrayBase*) throw();

template<class T, class Allocator>
class BSTArray {
    Allocator storage;
    BSTArrayBase count;
public:
    BSTArray() {
        BSTArrayHeapAllocator_ctor(&storage);
        BSTArrayBase_ctor(&count);
    }
};

class BGSSoundCategory;
class BGSSoundDescriptor {
    BGSSoundCategory* sound;
    unsigned flags;
public:
    BGSSoundDescriptor() : sound(0), flags(0) {}
    virtual ~BGSSoundDescriptor();
};

class BGSSoundDescriptorForm;
class BGSAutoWeaponSoundDef : public BGSSoundDescriptor {
    BGSSoundDescriptorForm* descriptor;
    BSTArray<BGSSoundDescriptor*, BSTArrayHeapAllocator> sounds;
public:
    BGSAutoWeaponSoundDef() : descriptor(0) {}
    virtual ~BGSAutoWeaponSoundDef();
};


template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<>
// src: PC_PDB_2019 0x1402ccad0
BGSSoundDescriptor* BSTDerivedCreator<BGSAutoWeaponSoundDef, BGSSoundDescriptor>::Create() const {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(BGSAutoWeaponSoundDef), 0, false);
    return new (storage) BGSAutoWeaponSoundDef;
}
}   // namespace ns_BSTDerivedCreator_BGSAutoWeaponSoundDef_BGSSoundDescriptor_Create

// @f4 0x1402ccb70  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_BGSAutoWeaponSoundDef_BGSSoundDescriptor_Destroy {
class BGSAutoWeaponSoundDef;

class BGSSoundDescriptor {
public:
    virtual ~BGSSoundDescriptor();
};

template <class Derived, class Base>
struct BSTDerivedCreator;

template <>
struct BSTDerivedCreator<BGSAutoWeaponSoundDef, BGSSoundDescriptor> {
    virtual ~BSTDerivedCreator();
    virtual BGSAutoWeaponSoundDef* Create();
    virtual void Destroy(BGSSoundDescriptor* object);
};

// src: RTTI identifies the creator specialization. Destroy is named for the virtual deletion.
void BSTDerivedCreator<BGSAutoWeaponSoundDef, BGSSoundDescriptor>::Destroy(BGSSoundDescriptor* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_BGSAutoWeaponSoundDef_BGSSoundDescriptor_Destroy

// @f4 0x1402ccb90  bscore/BSTScatterTable.h:211
void BSTScatterTableKernel_DestructEntry_BGSSoundDescriptor(void* rcx)
{
    *(void**)((char*)rcx + 0x10) = nullptr;
}

// @f4 0x1402ccba0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_BGSAutoWeaponSoundDef()
{
}

// @f4 0x1402ccbb0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_BSISoundDescriptor {
class ScrapHeap;

template<unsigned N>
class BSTSmallArrayHeapAllocator {
public:
    unsigned capacityAndFlags;
    union {
        void* heap;
        unsigned char local[N];
    };
    void* GetData() { return capacityAndFlags & 0x80000000u ? local : heap; }
};

extern void BSTSmallArrayHeapAllocatorCore_Deallocate(BSTSmallArrayHeapAllocator<24>*) throw();
extern void BSTArrayBase_dtor(BSTArrayBase*) throw();

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
public:
    ~BSTArray() {
        if (this->GetData()) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

class BSISoundDescriptor {
public:
    struct Resolution {
        unsigned char resolutionData[0x30];
        BSTArray<unsigned char, BSTSmallArrayHeapAllocator<24> > extraData;
    };
};

template<>
// src: PC_PDB_2019 0x1402ccbb0
void BSTArray<BSISoundDescriptor::Resolution, BSScrapArrayAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    typedef BSISoundDescriptor::Resolution Resolution;
    Resolution* next = static_cast<Resolution*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~Resolution();
}
}   // namespace ns_BSTArray_DestructItems_BSISoundDescriptor

// @f4 0x1402ccc60  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSSoundDescriptor {
// BSTScatterTableEntry<uint, IBSTCreator<BGSSoundDescriptor>*>: one slot of the hash table.
struct UintIBSTCreatorBGSSoundDescriptorEntry {
    uint32_t key;
    void* value;
    UintIBSTCreatorBGSSoundDescriptorEntry* next;
};

// BSTScatterTableKernel for keys uint and values IBSTCreator<BGSSoundDescriptor>*: the counts of a hash table.
struct UintIBSTCreatorBGSSoundDescriptorEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintIBSTCreatorBGSSoundDescriptorEntry* BSTScatterTableKernel_GetNewEntry_BGSSoundDescriptor(UintIBSTCreatorBGSSoundDescriptorEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintIBSTCreatorBGSSoundDescriptorEntry* UintIBSTCreatorBGSSoundDescriptorEntryKernel::BSTScatterTableKernel_GetNewEntry_BGSSoundDescriptor(UintIBSTCreatorBGSSoundDescriptorEntry* apTable)
{
    UintIBSTCreatorBGSSoundDescriptorEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSSoundDescriptor

// @f4 0x1402ccd10  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSSoundDescriptor {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BGSSoundDescriptor()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSSoundDescriptor

// @f4 0x1402ccd20  bscore/BSTArray.inl:367
namespace ns_BSTArray_QAllocSize_BGSAutoWeaponSoundDef {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint8_t unknown0[8];
    int value;
};

// Reads the value through argument 1.
int BSTArray_QAllocSize_BGSAutoWeaponSoundDef(Owner* p) { return p->value; }
}   // namespace ns_BSTArray_QAllocSize_BGSAutoWeaponSoundDef

// @f4 0x1402ccd30  bscore/bstsingleton.h:412
// src: PC_PDB_2019 0x1402ccd30
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<BGSSoundDescriptor>,64,BSTSingletonImplicit> >::QInstance

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class BGSSoundDescriptor;

// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char BSTScatterTableKernel_deadbeef_BGSSoundDescriptor;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&BSTScatterTableKernel_deadbeef_BGSSoundDescriptor), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[(N<=8?8:N<=16?16:N<=32?32:N<=64?64:N<=128?128:N<=256?256:N<=512?512:1024)];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<unsigned int, IBSTCreator<BGSSoundDescriptor>, 8, BSTSingletonImplicit> FactoryInstance;

extern unsigned int BSTSingletonImplicit_initBarrier_BGSSoundDescriptor;
extern uint32_t BSTSingletonImplicit_local_static_guard_BGSSoundDescriptor;
extern FactoryInstance BSTSingletonImplicit_instance_BGSSoundDescriptor;
void atexit_BSTSingletonImplicit_instance_BGSSoundDescriptor();

template <>
FactoryInstance& BSTSingletonImplicit<FactoryInstance>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = BSTSingletonImplicit_initBarrier_BGSSoundDescriptor;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&BSTSingletonImplicit_initBarrier_BGSSoundDescriptor, 1, 0);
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
                uiBarrier = BSTSingletonImplicit_initBarrier_BGSSoundDescriptor;
            } while (uiBarrier == 1);
        }
    }

    if (!(BSTSingletonImplicit_local_static_guard_BGSSoundDescriptor & 1))
    {
        BSTSingletonImplicit_local_static_guard_BGSSoundDescriptor |= 1;
        new (&BSTSingletonImplicit_instance_BGSSoundDescriptor) FactoryInstance;
        atexit(atexit_BSTSingletonImplicit_instance_BGSSoundDescriptor);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_BGSSoundDescriptor = 2;
    }
    return BSTSingletonImplicit_instance_BGSSoundDescriptor;
}

// @f4 0x1402cce80  bssystem/bstfactory.h:100
namespace ns_BSTFactoryManager_RegisterFactory_BGSSoundDescriptor {
struct Arg;

// An object with a member at +0x08.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[8];
    Member member;

    bool BSTFactoryManager_RegisterFactory_BGSSoundDescriptor(Arg* first, Arg* second);
};

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BGSAutoWeaponSoundDef_2(Member* member, Arg* first, Arg** second);

// Hands both arguments to the member; always succeeds.
bool Holder::BSTFactoryManager_RegisterFactory_BGSSoundDescriptor(Arg* arName, Arg* apFactory)
{
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BGSAutoWeaponSoundDef_2(&member, arName, &apFactory);
    return true;
}
}   // namespace ns_BSTFactoryManager_RegisterFactory_BGSSoundDescriptor

// @f4 0x1402ccea0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BGSSoundDescriptor {
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
extern void BSTScatterTableKernel_SetAt_BGSAutoWeaponSoundDef_2(void* table, void* entries, uint32_t hash, void* entry);

void BSTScatterTableBase_Rehash_BGSSoundDescriptor(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t oldCap = *reinterpret_cast<uint32_t*>(base + 0x4);
    uint8_t* oldEntries = *reinterpret_cast<uint8_t**>(base + 0xd8);
    uint32_t newCap = (oldCap != 0) ? (oldCap * 2) : 0x8;
    uint8_t* newEntries = base + 0x18;
    *reinterpret_cast<uint32_t*>(base + 0x4) = newCap;
    *reinterpret_cast<uint32_t*>(base + 0x8) = newCap;
    *reinterpret_cast<uint8_t**>(base + 0xd8) = newEntries;
    *reinterpret_cast<uint32_t*>(base + 0xc) = newCap;
    if (newEntries != nullptr && newCap != 0) {
        uint8_t* p = newEntries + 0x10;
        uint32_t n = newCap;
        do {
            *reinterpret_cast<void**>(p) = nullptr;
            p += 0x18;
            --n;
        } while (n != 0);
    }
    if (oldEntries != nullptr && oldCap != 0) {
        uint32_t n = oldCap;
        do {
            --n;
            if (*reinterpret_cast<void**>(oldEntries + 0x10) != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, *reinterpret_cast<uint32_t*>(oldEntries), 0);
                BSTScatterTableKernel_SetAt_BGSAutoWeaponSoundDef_2(self, *reinterpret_cast<void**>(base + 0xd8), hash, oldEntries);
            }
            oldEntries += 0x18;
        } while (n != 0);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSSoundDescriptor

// @f4 0x1402ccf60  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_BGSAutoWeaponSoundDef {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_BGSAutoWeaponSoundDef(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_BGSAutoWeaponSoundDef(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 16);
}
}   // namespace ns_BSTArray_SetAllocSize_BGSAutoWeaponSoundDef

// @f4 0x1402ccfb0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BGSAutoWeaponSoundDef_2 {

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BGSSoundDescriptor(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BGSAutoWeaponSoundDef_2(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSSoundDescriptor(table, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSAutoWeaponSoundDef_2

// @f4 0x1402cd100  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BGSAutoWeaponSoundDef_2 {
// Retry helper: builds a key from a value, then asks the owner object to
// accept the key, advancing it once per attempt until it is accepted.

struct Unk {
    uint8_t pad[0xd8];
    void* field_d8;
};

extern void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t value, uint32_t arg);
extern bool BSTScatterTableKernel_SetAt_BGSAutoWeaponSoundDef(Unk* self, void* field, uint32_t key, uint32_t* value, void* extra,
                          void* result);
extern void BSTScatterTableBase_Rehash_BGSSoundDescriptor(Unk* self);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BGSAutoWeaponSoundDef_2(Unk* self, uint32_t* aKey, void* aValue)
{
    uint32_t key;
    uint8_t result;

    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t id = key;
    if (!BSTScatterTableKernel_SetAt_BGSAutoWeaponSoundDef(self, self->field_d8, id, aKey, aValue, &result)) {
        do {
            BSTScatterTableBase_Rehash_BGSSoundDescriptor(self);
        } while (!BSTScatterTableKernel_SetAt_BGSAutoWeaponSoundDef(self, self->field_d8, id, aKey, aValue, &result));
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BGSAutoWeaponSoundDef_2

// @f4 0x1402cd190  bscore/BSTArray.inl:380
namespace ns_BSTArray_BSISoundDescriptor_Resolution_BSScrapArrayAllocator_SetSize {
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void* alloc);
extern "C" void BSTArrayBase_dtor(BSTArrayBase* base);

namespace bst_ss {

struct ScrapAlloc {
    void* heap;
    void* data;
    uint32_t capacity;
};
struct InnerSmallAlloc {
    uint32_t capacityAndFlags;
    uint32_t pad04;
    union {
        void* heapData;
        uint64_t inlineData[3];
    };
    __forceinline void* Data() {
        return (capacityAndFlags & 0x80000000u) ? inlineData : heapData;
    }
};
struct InnerSmallArr {
    InnerSmallAlloc alloc;
    BSTArrayBase base;
    __forceinline ~InnerSmallArr() {
        if (alloc.Data()) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(&alloc);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
};
struct Elem {
    uint64_t f00[6];
    InnerSmallArr arr30;
};
struct Arr {
    ScrapAlloc alloc;
    BSTArrayBase base;
};

} // namespace bst_ss

extern "C" bool BSScrapArrayAllocator_Allocate(bst_ss::ScrapAlloc* alloc, uint32_t count, uint32_t itemSize);
extern "C" bool BSScrapArrayAllocator_Reallocate(bst_ss::ScrapAlloc* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
extern "C" void BSTArray_ConstructDefaultItems_BSISoundDescriptor(bst_ss::Arr* self, uint32_t startIdx, uint32_t count);
extern "C" void BSTArray_DestructItems_BSISoundDescriptor(bst_ss::Arr* self, uint32_t startIdx, uint32_t count);

extern "C" bool BSTArray_BSISoundDescriptor_Resolution_BSScrapArrayAllocator_SetSize(bst_ss::Arr* self, uint32_t aiNewSize) {
    using namespace bst_ss;
    bool ok = true;
    if (aiNewSize == 0) {
        Elem* p = static_cast<Elem*>(self->alloc.data);
        if (p) {
            uint32_t cnt = self->base.size;
            for (uint32_t i = 0; i < cnt; ++i) {
                p[i].~Elem();
            }
            self->base.size = 0;
        }
    } else if (aiNewSize == self->base.size) {
        ok = true;
    } else {
        uint32_t oldSize = self->base.size;
        if (aiNewSize > self->alloc.capacity) {
            if (self->alloc.capacity == 0) {
                ok = BSScrapArrayAllocator_Allocate(&self->alloc, aiNewSize, 0x58);
            } else {
                ok = BSScrapArrayAllocator_Reallocate(&self->alloc, aiNewSize, oldSize, 0, 0, 0x58);
            }
            if (ok) {
                BSTArray_ConstructDefaultItems_BSISoundDescriptor(self, self->base.size, aiNewSize - self->base.size);
            }
        } else if (aiNewSize < oldSize) {
            BSTArray_DestructItems_BSISoundDescriptor(self, aiNewSize, oldSize - aiNewSize);
        } else {
            BSTArray_ConstructDefaultItems_BSISoundDescriptor(self, oldSize, aiNewSize - oldSize);
        }
    }
    if (ok) {
        self->base.size = aiNewSize;
    }
    return ok;
}
}   // namespace ns_BSTArray_BSISoundDescriptor_Resolution_BSScrapArrayAllocator_SetSize

// @f4 0x1429c0800  shared/tesforms/gameplay/BGSAutoWeaponSoundDef.cpp:24
namespace ns_init_registerBGSSoundDescriptorCompound_BGSAutoWeaponSoundDef {
extern uint32_t uiAutoWeaponSoundDefKey;
extern void* registerBGSSoundDescriptorCompound;
extern char AutoRegisterFactory_vftable_BGSAutoWeaponSoundDef;
extern char AutoRegisterCreator_vftable_BGSAutoWeaponSoundDef;
extern char atexit_registerBGSSoundDescriptorCompound_BGSAutoWeaponSoundDef;

struct Registry {
    uint8_t pad_00[0xd8];
    void* table;
};

void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* id, const char* name, int flag_a, int flag_b);
void* BSTSingletonImplicit_QInstance_BGSSoundDescriptor();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flag);
bool BSTScatterTableKernel_SetAt_BGSAutoWeaponSoundDef(Registry* registry, void* table, uint32_t key, uint32_t* id, void** factory, void* result);
void BSTScatterTableBase_Rehash_BGSSoundDescriptor(Registry* registry);
int atexit_atonexit(void* function);

// Registers a creator with the factory manager during static initialisation.
int init_registerBGSSoundDescriptorCompound_BGSAutoWeaponSoundDef() {
    if (uiAutoWeaponSoundDefKey == 0) {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&uiAutoWeaponSoundDefKey, "BGSAutoWeaponSoundDef", BSCRC32::FORCE_CASE_NONE, 0);
    }
    {
        uint8_t result;
        uint32_t id = uiAutoWeaponSoundDefKey;
        registerBGSSoundDescriptorCompound = &AutoRegisterFactory_vftable_BGSAutoWeaponSoundDef;
        void* factory = &registerBGSSoundDescriptorCompound;
        Registry* registry = reinterpret_cast<Registry*>(static_cast<char*>(BSTSingletonImplicit_QInstance_BGSSoundDescriptor()) + 8);
        uint32_t key;
        BSCRC32_GenerateCRC_2(&key, id, 0);
        uint32_t hash = key;
        while (!BSTScatterTableKernel_SetAt_BGSAutoWeaponSoundDef(registry, registry->table, hash, &id, &factory, &result)) {
            BSTScatterTableBase_Rehash_BGSSoundDescriptor(registry);
        }
    }
    registerBGSSoundDescriptorCompound = &AutoRegisterCreator_vftable_BGSAutoWeaponSoundDef;
    return atexit_atonexit(&atexit_registerBGSSoundDescriptorCompound_BGSAutoWeaponSoundDef);
}
}   // namespace ns_init_registerBGSSoundDescriptorCompound_BGSAutoWeaponSoundDef

// @f4 0x142b62430
namespace ns_atexit_BSTSingletonImplicit_instance_BGSSoundDescriptor {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char instance_at_8_BGSAutoWeaponSoundDef;
void BSTScatterTableBase_dtor_BGSSoundDescriptor(void *object);

void atexit_BSTSingletonImplicit_instance_BGSSoundDescriptor() { BSTScatterTableBase_dtor_BGSSoundDescriptor(&instance_at_8_BGSAutoWeaponSoundDef); }
}   // namespace ns_atexit_BSTSingletonImplicit_instance_BGSSoundDescriptor

// @f4 0x142b62440
namespace ns_atexit_registerBGSSoundDescriptorCompound_BGSAutoWeaponSoundDef {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_BGSSoundDescriptor_vftable;
extern void* registerBGSSoundDescriptorCompound;

void atexit_registerBGSSoundDescriptorCompound_BGSAutoWeaponSoundDef()
{
    registerBGSSoundDescriptorCompound = &IBSTCreator_BGSSoundDescriptor_vftable;
}
}   // namespace ns_atexit_registerBGSSoundDescriptorCompound_BGSAutoWeaponSoundDef
