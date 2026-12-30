// Functions of bsaudio/xaudio2/BSXAudio2AudioEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <new>
#include <atomic>
#include <stdint.h>
#include <math.h>
#include <xapobase.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <windows.h>
#include <intrin.h>
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/ConstructedObject.h"
#include "shared/OwnedObject.h"
#include "shared/PoolEntry.h"
#include "shared/PoolOwner.h"
#include "shared/ScatterEntry.h"

// @f4 0x141b037f0  bsaudio/xaudio2/BSXAudio2AudioEffect.cpp:469
namespace ns_BSXAudio2AudioEffects_GetEffect {
// src: PC_PDB_2019 0x141b037f0
// BSAudio/XAudio2/BSXAudio2AudioEffect.cpp

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, rValue); }

protected:
    entry_type* FindImpl(const key_type& kKey) const
    {
        unsigned int uiHash = typename Traits::hash_policy()(kKey);
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    template <class V>
    bool GetValueImpl(const key_type& kKey, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

class BSCXAPOWrapper;

namespace BSXAudio2AudioEffects
{
    typedef BSCXAPOWrapper* (*CreateEffectFunc)();

    BSCXAPOWrapper* GetEffect(unsigned int auiID);
}

// the registered effect factories, by effect ID
extern BSTHashMap<unsigned int, BSXAudio2AudioEffects::CreateEffectFunc, BSTDefaultScatterTable> BSCXAPOFactory;

BSCXAPOWrapper* BSXAudio2AudioEffects::GetEffect(unsigned int auiID)
{
    BSCXAPOWrapper* pEffect = 0;
    CreateEffectFunc pfnCreate;
    if (BSCXAPOFactory.GetValue(auiID, pfnCreate))
        pEffect = pfnCreate();
    return pEffect;
}
}   // namespace ns_BSXAudio2AudioEffects_GetEffect

// @f4 0x141b03880  bsaudio/xaudio2/BSXAudio2AudioEffect.cpp:460
namespace ns_GetBSOverdrive_XAPOInstance {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSOverdrive_XAPOCache;
void BSCXAPOCache_BSOverdrive_XAPO_16_QFreeObject(void *object);

void GetBSOverdrive_XAPOInstance() { BSCXAPOCache_BSOverdrive_XAPO_16_QFreeObject(&BSOverdrive_XAPOCache); }
}   // namespace ns_GetBSOverdrive_XAPOInstance

// @f4 0x141b038a0  bsaudio/xaudio2/BSXAudio2AudioEffect.cpp:461
namespace ns_GetBSStateVariableFilter_XAPOInstance {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSStateVariableFilter_XAPOCache;
void BSCXAPOCache_BSStateVariableFilter_XAPO_16_QFreeObject(void *object);

void GetBSStateVariableFilter_XAPOInstance() { BSCXAPOCache_BSStateVariableFilter_XAPO_16_QFreeObject(&BSStateVariableFilter_XAPOCache); }
}   // namespace ns_GetBSStateVariableFilter_XAPOInstance

// @f4 0x141b038c0  bsaudio/xaudio2/BSXAudio2AudioEffect.cpp:462
namespace ns_GetBSDelayEffect_XAPOInstance {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSDelayEffect_XAPOCache;
void BSCXAPOCache_BSDelayEffect_XAPO_8_QFreeObject(void *object);

void GetBSDelayEffect_XAPOInstance() { BSCXAPOCache_BSDelayEffect_XAPO_8_QFreeObject(&BSDelayEffect_XAPOCache); }
}   // namespace ns_GetBSDelayEffect_XAPOInstance

// @f4 0x141b038d0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSXAudio2AudioEffect {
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
bool BSTScatterTableKernel_GetAt_BSXAudio2AudioEffect(TableHeader* table, TableEntry* apTable, uint32_t auiHashValue, const uint32_t* aKey, void** aValue)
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BSXAudio2AudioEffect

// @f4 0x141b03940  bscore/BSTScatterTable.h:962
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_BSCXAPOWrapper(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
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

// @f4 0x141b03a00  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSXAudio2AudioEffect {
struct ScatterEntry {
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;

    void Set(const uint32_t& newKey, const uint64_t& newValue, ScatterEntry* nextEntry) {
        key = newKey;
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSCXAPOWrapper(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const uint64_t* value, uint64_t* outOld);
};

bool ScatterTable::InsertEntry(ScatterEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const uint64_t* aValue, uint64_t* arPreviousValueHandler) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    *arPreviousValueHandler = cur->value;
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSCXAPOWrapper(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BSXAudio2AudioEffect

// @f4 0x141b03b80  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSCXAPOWrapper {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BSXAudio2AudioEffect(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_BSCXAPOWrapper(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_BSCXAPOWrapper(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BSXAudio2AudioEffect(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_BSCXAPOWrapper(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSCXAPOWrapper

// @f4 0x141b03c10  bsaudio/xaudio2/BSXAudio2AudioEffect.cpp:386
namespace ns_BSCXAPOCache_BSDelayEffect_XAPO_8_ctor {
struct XAPO_REGISTRATION_PROPERTIES;
struct XAPOVirtualTable; // src: reasoned name for the effect's virtual interface

extern const XAPO_REGISTRATION_PROPERTIES BSDelayEffect_XAPO_RegPropC;
extern const XAPOVirtualTable BSDelayEffect_XAPO_vftable;

// src: PC_PDB_2019 0x141b016c4
struct CXAPOBase
{
    const XAPOVirtualTable* virtualFunctions;

    // src: reasoned names for the XAPO base state
    long referenceCount;
    int locked;
    const XAPO_REGISTRATION_PROPERTIES* registration;
    unsigned int inputFrameSize;
    unsigned int outputFrameSize;
    const void* mixFunction;
    const void* mixMatrix;
};

extern "C" CXAPOBase* CXAPOBase_ctor(
    CXAPOBase* effect, const XAPO_REGISTRATION_PROPERTIES* registrationProperties);

namespace
{
    // src: RTTI
    struct BSDelayEffect_XAPO
    {
        BSDelayEffect_XAPO()
        {
            CXAPOBase_ctor(&base, &BSDelayEffect_XAPO_RegPropC);
            base.virtualFunctions = &BSDelayEffect_XAPO_vftable;
            delayEnd = delaySamples;
            delayCursor = delaySamples;
            delayDuration = 0.0;
            playbackTime = 0.0;
            memset(delaySamples, 0, sizeof(delaySamples));
        }

        CXAPOBase base;

        // src: reasoned names for the delay line and its state
        float delaySamples[9600];
        float* delayEnd;
        float* delayCursor;
        double delayDuration;
        double playbackTime;
    };

    template <class Effect, int Capacity>
    struct BSCXAPOCache
    {
        BSCXAPOCache();

        // src: reasoned name for the preallocated effects
        Effect effects[Capacity];
    };

    // src: PC_PDB_2019 0x141b03c10
    template <>
    BSCXAPOCache<BSDelayEffect_XAPO, 8>::BSCXAPOCache()
    {
    }
}
}   // namespace ns_BSCXAPOCache_BSDelayEffect_XAPO_8_ctor

// @f4 0x141b03cb0  bsaudio/xaudio2/BSXAudio2AudioEffect.cpp:386
namespace ns_BSCXAPOCache_BSOverdrive_XAPO_16_ctor {
extern "C" void CXAPOBase_ctor(void* element, void* arg);
extern "C" uint8_t BSOverdrive_XAPO_RegPropC[];
extern "C" uint8_t BSOverdrive_XAPO_vftable[];

// One overdrive XAPO element.  src: reasoned name
struct BSOverdrive_XAPO
{
    void* m_pVtable;       // 0x00
    uint8_t m_auGap08[0x28];
    uint32_t m_uField30;   // 0x30
    float m_fField34;      // 0x34
    float fOutputGain;      // 0x38
    float m_fField3c;      // 0x3c
    float fHighThreshold;      // 0x40
    float fInverseThresholdDelta;      // 0x44
    float fThresholdRatio;      // 0x48
    uint8_t m_auGap4c[4];
};

// src: reasoned name
struct Self
{
    BSOverdrive_XAPO m_kElements[16];
};

// src: reasoned name — constructs the sixteen XAPO elements.
Self* BSCXAPOCache_BSOverdrive_XAPO_16_ctor(Self* self)
{
    BSOverdrive_XAPO* element = self->m_kElements;
    for (int i = 15; i >= 0; --i)
    {
        CXAPOBase_ctor(element, BSOverdrive_XAPO_RegPropC);
        element->m_pVtable = BSOverdrive_XAPO_vftable;
        element->m_uField30 = 0;
        element->m_fField34 = 1.0f;
        element->fOutputGain = 1.0f;
        element->m_fField3c = 0.25f;
        element->fHighThreshold = 0.75f;
        element->fInverseThresholdDelta = 2.0f;
        element->fThresholdRatio = 3.0f;
        ++element;
    }

    return self;
}
}   // namespace ns_BSCXAPOCache_BSOverdrive_XAPO_16_ctor

// @f4 0x141b03f40  bsaudio/xaudio2/BSXAudio2AudioEffect.cpp:442
namespace ns_AutoRegisterBSCXAPOCreator_ctor {
extern unsigned char BSCXAPOFactory_at_8[];
extern void* BSCXAPOFactory_pTable;
unsigned char BSTScatterTableKernel_SetAt_BSXAudio2AudioEffect(void*, void*, int, void*, void*, void*);
void BSTScatterTableBase_Rehash_BSCXAPOWrapper(void*);
void BSCRC32_GenerateCRC_2(void*, int, int);

void* AutoRegisterBSCXAPOCreator_ctor(void* apArg1, int auiID, void* apCreatorFcn)
{
    int tmp;
    unsigned char oldVal[16];
    BSCRC32_GenerateCRC_2(&tmp, auiID, 0);
    int value = tmp;
    if ((BSTScatterTableKernel_SetAt_BSXAudio2AudioEffect(BSCXAPOFactory_at_8, BSCXAPOFactory_pTable, tmp, &auiID, &apCreatorFcn, oldVal)) == 0)
    {
        do
        {
            BSTScatterTableBase_Rehash_BSCXAPOWrapper(BSCXAPOFactory_at_8);
        } while ((BSTScatterTableKernel_SetAt_BSXAudio2AudioEffect(BSCXAPOFactory_at_8, BSCXAPOFactory_pTable, value, &auiID, &apCreatorFcn, oldVal)) == 0);
    }
    return apArg1;
}
}   // namespace ns_AutoRegisterBSCXAPOCreator_ctor

// @f4 0x141b03ff0  bsaudio/xaudio2/BSXAudio2AudioEffect.h:26
namespace ns_BSCXAPOWrapper_ctor {
// Base constructor of the object.
void CXAPOBase_ctor(ConstructedObject* object);

extern const char BSCXAPOWrapper_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* BSCXAPOWrapper_ctor(ConstructedObject* object)
{
    CXAPOBase_ctor(object);
    object->vtable = &BSCXAPOWrapper_vftable;
    return object;
}
}   // namespace ns_BSCXAPOWrapper_ctor

// @f4 0x141b04020  bsaudio/xaudio2/BSXAudio2AudioEffect.cpp:279
namespace ns_BSDelayEffect_XAPO_ctor {
extern "C" void CXAPOBase_ctor(void* self, void* param);
extern "C" void* memset_2(void* dest, int value, size_t size);
extern "C" void* BSDelayEffect_XAPO_RegPropC;
extern "C" char BSDelayEffect_XAPO_vftable;

struct BSDelayEffect_XAPO {
    void* vtable;
    uint8_t unk08[0x28];
    void* ptr30;
    uint8_t unk38[0x95f8];
    void* ptr9630;
    void* ptr9638;
    void* ptr9640;
    void* ptr9648;
};

extern "C" BSDelayEffect_XAPO* BSDelayEffect_XAPO_ctor(BSDelayEffect_XAPO* self)
{
    CXAPOBase_ctor(self, &BSDelayEffect_XAPO_RegPropC);
    self->vtable = &BSDelayEffect_XAPO_vftable;
    void* p = &self->ptr30;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->ptr9630 = p;
    self->ptr9638 = p;
    self->ptr9640 = nullptr;
    self->ptr9648 = nullptr;
    memset_2(&self->ptr30, 0, 0x9600);
    return self;
}
}   // namespace ns_BSDelayEffect_XAPO_ctor

// @f4 0x141b04080  bsaudio/xaudio2/BSXAudio2AudioEffect.cpp:55
namespace ns_BSOverdrive_XAPO_ctor {
// BSOverdrive_XAPO (anonymous namespace): the effect parameters are stored
// directly behind the base object.  src: RTTI (??_7BSOverdrive_XAPO@?A0xd3ae6fc7@@6B@)
struct BSOverdrive_XAPO {
    void* m_pVtable;          // 0x00
    uint8_t pad008[0x28];     // 0x08
    int32_t m_iField30;       // 0x30
    float m_fGain;            // 0x34
    float m_fField38;         // 0x38
    float m_fField3C;         // 0x3c
    float m_fField40;         // 0x40
    float m_fField44;         // 0x44
    float m_fField48;         // 0x48
};

// Vtable of the class and the base-class descriptor.  src: RTTI / reasoned name
extern "C" char BSOverdrive_XAPO_vftable[];
extern "C" char BSOverdrive_XAPO_RegPropC[];

// Base constructor.  src: reasoned name
extern "C" void CXAPOBase_ctor(void* self, void* descriptor);

// Constructs an overdrive effect with its default parameter set.
// src: RTTI (BSOverdrive_XAPO)
void* BSOverdrive_XAPO_ctor(BSOverdrive_XAPO* self)
{
    CXAPOBase_ctor(self, BSOverdrive_XAPO_RegPropC);
    self->m_pVtable = BSOverdrive_XAPO_vftable;
    self->m_iField30 = 0;
    self->m_fGain = 1.0f;
    self->m_fField38 = 1.0f;
    self->m_fField3C = 0.25f;
    self->m_fField40 = 0.75f;
    self->m_fField44 = 2.0f;
    self->m_fField48 = 3.0f;
    return self;
}
}   // namespace ns_BSOverdrive_XAPO_ctor

// @f4 0x141b040e0  bsaudio/xaudio2/BSXAudio2AudioEffect.cpp:159
namespace ns_BSStateVariableFilter_XAPO_ctor {
struct BSStateVariableFilter_XAPO;

struct BSStateVariableFilter_XAPO
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    void* m30; // +0x30
    void* m38; // +0x38
    void* m40; // +0x40
    void* m48; // +0x48
    void* m50; // +0x50
    void* m58; // +0x58
    void* m60; // +0x60
    void* m68; // +0x68
    int m70; // +0x70
    float m74; // +0x74
    __int64 m78; // +0x78
    int m80; // +0x80
};

extern unsigned char BSStateVariableFilter_XAPO_vftable[];
extern unsigned char BSStateVariableFilter_XAPO_RegPropC[];
void CXAPOBase_ctor(void*, void*);
float sinf_2(float);

void* BSStateVariableFilter_XAPO_ctor(BSStateVariableFilter_XAPO* apArg1)
{
    CXAPOBase_ctor(apArg1, BSStateVariableFilter_XAPO_RegPropC);
    apArg1->m78 = 0x3f800000;
    apArg1->m0 = BSStateVariableFilter_XAPO_vftable;
    apArg1->m70 = 0;
    apArg1->m80 = 0;
    apArg1->m30 = 0;
    apArg1->m38 = 0;
    apArg1->m40 = 0;
    apArg1->m48 = 0;
    apArg1->m50 = 0;
    apArg1->m58 = 0;
    apArg1->m60 = 0;
    (&apArg1->m68)[0] = 0;
    apArg1->m74 = (sinf_2(((*(float*)&apArg1->m70) * 3.1415927f) * 2.0833333e-05f)) * 2.0f;
    return apArg1;
}
}   // namespace ns_BSStateVariableFilter_XAPO_ctor

// @f4 0x141b04170
namespace ns_BSCXAPOCache_BSDelayEffect_XAPO_8_dtor {
extern "C" void CXAPOBase_dtor(void* self);
extern "C" void* BSCXAPOWrapper_vftable;

extern "C" void BSCXAPOCache_BSDelayEffect_XAPO_8_dtor(void* self)
{
    uint8_t* p = static_cast<uint8_t*>(self) + 0x4b280;
    for (int i = 7; i >= 0; --i) {
        p -= 0x9650;
        *reinterpret_cast<void**>(p) = &BSCXAPOWrapper_vftable;
        CXAPOBase_dtor(p);
    }
}
}   // namespace ns_BSCXAPOCache_BSDelayEffect_XAPO_8_dtor

// @f4 0x141b041c0
namespace ns_BSCXAPOCache_BSOverdrive_XAPO_16_dtor {
extern "C" void* BSCXAPOWrapper_vftable;
extern "C" void CXAPOBase_dtor(void* self);

struct BSCXAPOWrapper {
    void* vtable;
};

extern "C" void BSCXAPOCache_BSOverdrive_XAPO_16_dtor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    BSCXAPOWrapper* elem = reinterpret_cast<BSCXAPOWrapper*>(p + 0x500);
    int count = 0xF;
    do {
        elem = reinterpret_cast<BSCXAPOWrapper*>(reinterpret_cast<uint8_t*>(elem) - 0x50);
        elem->vtable = &BSCXAPOWrapper_vftable;
        CXAPOBase_dtor(elem);
        --count;
    } while (count >= 0);
}
}   // namespace ns_BSCXAPOCache_BSOverdrive_XAPO_16_dtor

// @f4 0x141b04220
extern "C" void CXAPOBase_dtor(void* self);
extern "C" void* BSCXAPOWrapper_vftable;

extern "C" void BSCXAPOCache_BSStateVariableFilter_XAPO_16_dtor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    uint8_t* rbx = p + 0x880;
    int edi = 0xF;
    void* vtable = &BSCXAPOWrapper_vftable;
    do {
        rbx -= 0x88;
        *reinterpret_cast<void**>(rbx) = vtable;
        CXAPOBase_dtor(rbx);
        --edi;
    } while (edi >= 0);
}

// @f4 0x141b042b0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSCXAPOWrapper {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_BSCXAPOWrapper(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_BSCXAPOWrapper(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_BSCXAPOWrapper(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BSCXAPOWrapper

// @f4 0x141b043e0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSCXAPOWrapper {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_dtor_BSCXAPOWrapper(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSCXAPOWrapper

// @f4 0x141b04430
namespace ns_BSCXAPOWrapper_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void CXAPOBase_dtor(void* object);

// src: RTTI (BSCXAPOWrapper, vtable slot 0 is its scalar deleting destructor)
class BSCXAPOWrapper
{
public:
	virtual ~BSCXAPOWrapper() { CXAPOBase_dtor(this); }

	void* BSCXAPOWrapper_scalar_deleting_dtor(unsigned int flags);
};

void* BSCXAPOWrapper::BSCXAPOWrapper_scalar_deleting_dtor(unsigned int flags)
{
	this->BSCXAPOWrapper::~BSCXAPOWrapper();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSCXAPOWrapper_scalar_deleting_dtor

// @f4 0x141b04490
namespace ns_BSDelayEffect_XAPO_scalar_deleting_dtor {
struct MemoryManager;
extern int32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct BSDelayEffect_XAPO
{
    const void* dispatch;
};

extern const void* BSCXAPOWrapper_vftable;
void CXAPOBase_dtor(BSDelayEffect_XAPO* wrapper);

inline void FreeWrapper(BSDelayEffect_XAPO* wrapper)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, wrapper, false);
}

BSDelayEffect_XAPO* BSDelayEffect_XAPO_scalar_deleting_dtor(BSDelayEffect_XAPO* wrapper, uint32_t flags)
{
    wrapper->dispatch = &BSCXAPOWrapper_vftable;
    CXAPOBase_dtor(wrapper);

    if (flags & 1)
        FreeWrapper(wrapper);
    return wrapper;
}
}   // namespace ns_BSDelayEffect_XAPO_scalar_deleting_dtor

// @f4 0x141b044f0
namespace ns_BSOverdrive_XAPO_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void CXAPOBase_dtor(void* object);

// src: RTTI (BSCXAPOWrapper, vtable slot 0 is its scalar deleting destructor)
class BSCXAPOWrapper
{
public:
	virtual ~BSCXAPOWrapper() { CXAPOBase_dtor(this); }

	void* BSOverdrive_XAPO_scalar_deleting_dtor(unsigned int flags);
};

void* BSCXAPOWrapper::BSOverdrive_XAPO_scalar_deleting_dtor(unsigned int flags)
{
	this->BSCXAPOWrapper::~BSCXAPOWrapper();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSOverdrive_XAPO_scalar_deleting_dtor

// @f4 0x141b04550
namespace ns_BSStateVariableFilter_XAPO_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void CXAPOBase_dtor(void* object);

// src: RTTI (BSCXAPOWrapper, vtable slot 0 is its scalar deleting destructor)
class BSCXAPOWrapper
{
public:
	virtual ~BSCXAPOWrapper() { CXAPOBase_dtor(this); }

	void* BSStateVariableFilter_XAPO_scalar_deleting_dtor(unsigned int flags);
};

void* BSCXAPOWrapper::BSStateVariableFilter_XAPO_scalar_deleting_dtor(unsigned int flags)
{
	this->BSCXAPOWrapper::~BSCXAPOWrapper();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSStateVariableFilter_XAPO_scalar_deleting_dtor

// @f4 0x141b045b0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSCXAPOWrapper {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSCXAPOWrapper(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSCXAPOWrapper

// @f4 0x141b04620  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSCXAPOWrapper {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSCXAPOWrapper(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSCXAPOWrapper

// @f4 0x141b04670  bsaudio/xaudio2/BSXAudio2AudioEffect.cpp:363
struct BSDelayEffect_XAPO_DoApplyParams_Parameters {
    uint8_t base[8];
    uint32_t delay;
    uint32_t feedback;
    uint32_t mix;
};

struct BSDelayEffect_XAPO_DoApplyParams_Effect {
    uint8_t base[0x9640];
    uint32_t delay;
    uint32_t feedback;
    uint32_t mix;
};

// Copies the delay, feedback and mix settings from the parameter block into the effect.
void BSDelayEffect_XAPO_DoApplyParams(BSDelayEffect_XAPO_DoApplyParams_Effect* effect, const BSDelayEffect_XAPO_DoApplyParams_Parameters* parameters)
{
    effect->delay = parameters->delay;
    effect->feedback = parameters->feedback;
    effect->mix = parameters->mix;
}

// @f4 0x141b04690  bsaudio/xaudio2/BSXAudio2AudioEffect.cpp:126
struct RangeSource
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t start;
    uint32_t unk0c;
    uint32_t low;
    uint32_t high;
};

struct RangeTarget
{
    char pad00[0x34];
    uint32_t start;
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t high;
    float inverseSpan;
    float ratio;
};

void BSOverdrive_XAPO_DoApplyParams(RangeTarget* target, const RangeSource* source)
{
    target->start = source->start;
    target->unk38 = source->unk0c;
    target->unk3c = source->low;
    target->high = source->high;

    float span = *(const float*)&source->high - *(const float*)&source->low;
    target->inverseSpan = 1.0f / span;
    target->ratio = *(const float*)&source->high / *(const float*)&source->low;
}

// @f4 0x141b046e0  bsaudio/xaudio2/BSXAudio2AudioEffect.cpp:233
namespace ns_BSStateVariableFilter_XAPO_DoApplyParams {
struct Arg1;
struct BSStateVariableFilter_XAPO;

struct Arg1
{
	char pad00[0x8];
	unsigned int u8;
	float fc;
	unsigned int u10;
};

struct BSStateVariableFilter_XAPO
{
	char pad00[0x70];
	unsigned int u70;
	char pad74[0x4];
	float f78;
	char pad7c[0x4];
	unsigned int u80;
    void DoApplyParams(Arg1* apArg1);
};

void BSStateVariableFilter_XAPO::DoApplyParams(Arg1* arParams)
{
	u70 = arParams->u8;
	float v0 = 1.0f / arParams->fc;
	f78 = v0;
	unsigned int u102 = arParams->u10;
	u80 = u102;
}
}   // namespace ns_BSStateVariableFilter_XAPO_DoApplyParams

// @f4 0x141b04710  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_BSCXAPOWrapper {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_BSCXAPOWrapper(void*);

void BSTHashMapBase_GetAt_BSCXAPOWrapper(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_BSCXAPOWrapper(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_GetAt_BSCXAPOWrapper

// @f4 0x141b04720  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSXAudio2AudioEffect_2 {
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

    TableEntry* BSTScatterTableKernel_GetAt_BSXAudio2AudioEffect_2(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSXAudio2AudioEffect_2(TableEntry* apTable, uint32_t aHashValue, const uint32_t& aKey) const {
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BSXAudio2AudioEffect_2

// @f4 0x141b04780  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSCXAPOWrapper {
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
bool BSTScatterTableBase_GetAtImpl_BSCXAPOWrapper(HashTable* table, const uint32_t* aKey, uint64_t* aValue)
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
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSCXAPOWrapper

// @f4 0x141b04810  bsaudio/xaudio2/BSXAudio2AudioEffect.cpp:288
void BSAudioEffects_BSDelayEffectParams_GetKeyS();

void BSDelayEffect_XAPO_GetKey(void)
{
    BSAudioEffects_BSDelayEffectParams_GetKeyS();
    return;
}

// @f4 0x141b04820  bsaudio/xaudio2/BSXAudio2AudioEffect.cpp:59
namespace ns_BSOverdrive_XAPO_GetKey {
void BSAudioEffects_BSOverdriveParams_GetKeyS();

void BSOverdrive_XAPO_GetKey(void)
{
    BSAudioEffects_BSOverdriveParams_GetKeyS();
    return;
}
}   // namespace ns_BSOverdrive_XAPO_GetKey

// @f4 0x141b04830  bsaudio/xaudio2/BSXAudio2AudioEffect.cpp:167
namespace ns_BSStateVariableFilter_XAPO_GetKey {
void BSAudioEffects_BSStateVariableFilterParams_GetKeyS();

void BSStateVariableFilter_XAPO_GetKey(void)
{
    BSAudioEffects_BSStateVariableFilterParams_GetKeyS();
    return;
}
}   // namespace ns_BSStateVariableFilter_XAPO_GetKey

// @f4 0x141b04840  bsaudio/xaudio2/BSXAudio2AudioEffect.cpp:292
namespace ns_BSDelayEffect_XAPO_GetName {
void BSAudioEffects_BSDelayEffectParams_GetNameS();

void BSDelayEffect_XAPO_GetName(void)
{
    BSAudioEffects_BSDelayEffectParams_GetNameS();
    return;
}
}   // namespace ns_BSDelayEffect_XAPO_GetName

// @f4 0x141b04850  bsaudio/xaudio2/BSXAudio2AudioEffect.cpp:60
void BSAudioEffects_BSOverdriveParams_GetNameS();

void BSOverdrive_XAPO_GetName(void)
{
    BSAudioEffects_BSOverdriveParams_GetNameS();
    return;
}

// @f4 0x141b04860  bsaudio/xaudio2/BSXAudio2AudioEffect.cpp:168
namespace ns_BSStateVariableFilter_XAPO_GetName {
void BSAudioEffects_BSStateVariableFilterParams_GetNameS();

void BSStateVariableFilter_XAPO_GetName(void)
{
    BSAudioEffects_BSStateVariableFilterParams_GetNameS();
    return;
}
}   // namespace ns_BSStateVariableFilter_XAPO_GetName

// @f4 0x141b04870  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSCXAPOWrapper {
struct BSCXAPOWrapper;   // src: PDB 1.10.155

// BSCXAPOWrapper* (__cdecl*)(void): creates one of the engine's XAPO wrappers. // src: PDB 1.10.155
typedef BSCXAPOWrapper* (*BSCXAPOFactory)();

// BSTScatterTableEntry<unsigned int, BSCXAPOFactory, BSTScatterTableDefaultKVStorage>: one bucket of the
// unsigned int -> XAPO factory hash map in BSXAudio2AudioEffect. // src: PDB 1.10.155
struct BSCXFactoryMapEntry
{
    unsigned int      key;      // 0x00
    unsigned int      pad04;    // 0x04
    BSCXAPOFactory    value;    // 0x08
    BSCXFactoryMapEntry* pNext; // 0x10  src: PDB 1.10.155
};

// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSCXAPOWrapper* (__cdecl*)(void),
// BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>,
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSCXAPOWrapper* (__cdecl*)(void),
// BSTScatterTableDefaultKVStorage>>>, 8>: the shared scatter table bookkeeping for that map.
// src: PDB 1.10.155
struct BSCXFactoryMapKernel
{
    unsigned int pad00;       // 0x00
    unsigned int uiSize;      // 0x04  src: PDB 1.10.155
    unsigned int uiFree;      // 0x08  src: PDB 1.10.155
    unsigned int uiLastFree;  // 0x0C  src: PDB 1.10.155

    // BSTScatterTableKernel<...>::GetNewEntry // src: PDB 1.10.155
    BSCXFactoryMapEntry* BSTScatterTableKernel_GetNewEntry_BSCXAPOWrapper(BSCXFactoryMapEntry* apTable);
};

// Takes a free bucket from the table, walking backwards from uiLastFree and wrapping through the whole
// table; caller stores the entry's key and value and links it.
BSCXFactoryMapEntry* BSCXFactoryMapKernel::BSTScatterTableKernel_GetNewEntry_BSCXAPOWrapper(BSCXFactoryMapEntry* apTable)
{
    unsigned int freeCount = uiFree;
    BSCXFactoryMapEntry* result = nullptr;
    if (freeCount != 0)
    {
        unsigned int mask = uiSize - 1;  // uiSize is a power of two
        do
        {
            uiLastFree = mask & (uiLastFree - 1);
            if (apTable[uiLastFree].pNext == nullptr)
                result = &apTable[uiLastFree];
        } while (result == nullptr);
        uiFree = freeCount - 1;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSCXAPOWrapper

// @f4 0x141b04940  bsaudio/xaudio2/BSXAudio2AudioEffect.cpp:343
namespace ns_BSDelayEffect_XAPO_LockForProcess {
struct BSDelayEffect_XAPO
{
    uint32_t buffer[0x258c];
    uint32_t* pBufEnd;
    uint64_t pBufCur;
    uint64_t unk9640;
    uint32_t DelayMS;
    uint32_t ChannelCount;
};

struct AudioInfo
{
    uint8_t unk00;
    uint8_t unk01;
    uint16_t channels;
    uint32_t sampleRate;
};

void CXAPOBase_LockForProcess(BSDelayEffect_XAPO* holder, uint32_t arg2, AudioInfo** info, uint32_t arg4, uint32_t arg5);

void BSDelayEffect_XAPO_LockForProcess(BSDelayEffect_XAPO* holder, uint32_t auiInputParamCount, AudioInfo** apInputParams, uint32_t auiOutputParamCount, uint32_t apOutputParams)
{
    AudioInfo* audio;
    if (auiInputParamCount != 0 && apInputParams != 0 && (audio = *apInputParams) != 0 &&
        audio->channels <= 2 && audio->sampleRate <= 48000 && holder->DelayMS != 0)
    {
        size_t pos = audio->channels * holder->DelayMS * audio->sampleRate / 1000;
        holder->pBufEnd = &holder->buffer[pos + 12];
        holder->ChannelCount = audio->channels;
    }
    else
    {
        holder->ChannelCount = 0;
        holder->pBufEnd = &holder->buffer[12];
    }
    CXAPOBase_LockForProcess(holder, auiInputParamCount, apInputParams, auiOutputParamCount, apOutputParams);
}
}   // namespace ns_BSDelayEffect_XAPO_LockForProcess

// @f4 0x141b049f0  bsaudio/xaudio2/BSXAudio2AudioEffect.cpp:112
namespace ns_BSOverdrive_XAPO_LockForProcess {
uint64_t CXAPOBase_LockForProcess(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t BSOverdrive_XAPO_LockForProcess(uint64_t self, uint64_t auiInputParamCount, uint64_t apInputParams, uint64_t auiOutputParamCount)
{
    if (!(static_cast<uint32_t>(auiInputParamCount) == 0)) {
        if (!(apInputParams == 0)) {
            const uint64_t value1 = *reinterpret_cast<const uint64_t*>(apInputParams);
            const uint16_t value2 = *reinterpret_cast<const uint16_t*>(value1 + 0x2);
            *reinterpret_cast<uint32_t*>(self + 0x30) = static_cast<uint32_t>(value2);
            return CXAPOBase_LockForProcess(self, auiInputParamCount, apInputParams, auiOutputParamCount);
        }
        *reinterpret_cast<uint32_t*>(self + 0x30) = 0;
        return CXAPOBase_LockForProcess(self, auiInputParamCount, apInputParams, auiOutputParamCount);
    }
    *reinterpret_cast<uint32_t*>(self + 0x30) = 0;
    return CXAPOBase_LockForProcess(self, auiInputParamCount, apInputParams, auiOutputParamCount);
}
}   // namespace ns_BSOverdrive_XAPO_LockForProcess

// @f4 0x141b04a20  bsaudio/xaudio2/BSXAudio2AudioEffect.cpp:216
namespace ns_BSStateVariableFilter_XAPO_LockForProcess {
// The audio format block of the Windows SDK (the leading fields used here).
struct tWAVEFORMATEX
{
    unsigned short wFormatTag;        // 0x00
    unsigned short nChannels;         // 0x02
    unsigned long nSamplesPerSec;     // 0x04
    unsigned long nAvgBytesPerSec;    // 0x08
    unsigned short nBlockAlign;       // 0x0c
    unsigned short wBitsPerSample;    // 0x0e
    unsigned short cbSize;            // 0x10
};

// src: PC_PDB_2019 (XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS: the buffer parameters an audio processing object is locked with)
struct XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS
{
    const tWAVEFORMATEX* pFormat;      // 0x00
    unsigned int MaxFrameCount;       // 0x08
};

// The audio processing object base of the XAudio2 SDK.
class CXAPOBase
{
public:
    virtual ~CXAPOBase();
    virtual long LockForProcess(unsigned int auiInputParamCount, const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* apInputParams,
        unsigned int auiOutputParamCount, const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* apOutputParams);

    char cData08[0x68];
};

namespace
{
    // src: PC_PDB_2019 (BSStateVariableFilter_XAPO: a state variable filter effect; field names assumed)
    class BSStateVariableFilter_XAPO : public CXAPOBase
    {
    public:
        virtual long LockForProcess(unsigned int auiInputParamCount, const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* apInputParams,
            unsigned int auiOutputParamCount, const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* apOutputParams);

        float fFrequency;         // 0x70
        float fFrequencyCoef;     // 0x74
        char cData78[4];
        unsigned int uiChannels;  // 0x7c
    };

    // Takes the channel count (at most 8) and the sample rate of the input format, and sets the filter's frequency
    // coefficient 2 sin(pi f / rate); without an input it assumes 48000 Hz.
    // src: PC_PDB_2019 0x141b04a20
    long BSStateVariableFilter_XAPO::LockForProcess(unsigned int auiInputParamCount, const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* apInputParams,
        unsigned int auiOutputParamCount, const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* apOutputParams)
    {
        if (auiInputParamCount && apInputParams)
        {
            const unsigned short usChannels = apInputParams->pFormat->nChannels;
            uiChannels = usChannels < 8 ? usChannels : 8;
            fFrequencyCoef = sinf(fFrequency * 3.1415927f / static_cast<float>(apInputParams->pFormat->nSamplesPerSec)) * 2.0f;
        }
        else
        {
            uiChannels = 0;
            fFrequencyCoef = sinf(fFrequency * 3.1415927f * (1.0f / 48000.0f)) * 2.0f;
        }
        return CXAPOBase::LockForProcess(auiInputParamCount, apInputParams, auiOutputParamCount, apOutputParams);
    }
}
}   // namespace ns_BSStateVariableFilter_XAPO_LockForProcess

// @f4 0x141b04ae0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSCXAPOWrapper {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSCXAPOWrapper()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSCXAPOWrapper

// @f4 0x141b04af0  bsaudio/xaudio2/BSXAudio2AudioEffect.cpp:306
struct AudioProcessBuffer {
    float* samples;
    unsigned flags;
    unsigned validFrames;
};

struct EchoEffect {
    char processorState[0x30];
    float delay[9600];
    float* delayEnd;
    float* cursor;
    float wetGain;
    float feedback;
    unsigned delayFrames;
    unsigned channels;
};

void BSDelayEffect_XAPO_Process(EchoEffect* effect, unsigned inputCount, const AudioProcessBuffer* inputs,
                   unsigned, AudioProcessBuffer*, int enabled)
{
    if (!enabled || !inputCount || !inputs || inputs->flags != 1 || !effect->channels)
        return;

    float* sample = inputs->samples;
    float* end = sample + inputs->validFrames * effect->channels;
    for (; sample < end; ++sample) {
        if (effect->cursor == effect->delayEnd)
            effect->cursor = effect->delay;
        float delayed = *effect->cursor;
        float input = *sample;
        float output = delayed * effect->wetGain;
        float next = delayed * effect->feedback + input;
        *effect->cursor = next >= 1.0f ? 1.0f : next;
        output += input;
        *sample = output >= 1.0f ? 1.0f : output;
        ++effect->cursor;
    }
}

// @f4 0x141b05090  bsaudio/xaudio2/BSXAudio2AudioEffect.cpp:179
namespace ns_BSStateVariableFilter_XAPO_Process {
namespace
{
// src: RTTI
class BSStateVariableFilter_XAPO : public CXAPOBase
{
public:
    virtual void Process(unsigned int auiInputParamCount,
                         const XAPO_PROCESS_BUFFER_PARAMETERS* apInputParams,
                         unsigned int auiOutputParamCount,
                         XAPO_PROCESS_BUFFER_PARAMETERS* apOutputParams,
                         int abIsEnabled);

private:
    // src: reasoned from the per-channel state-variable filter and its coefficients.
    float lowPass[8];
    float bandPass[8];
    float sampleRate;
    float frequencyCoefficient;
    float damping;
    unsigned int channelCount;
    int outputMode;
};

// src: PC_PDB_2019 0x141b05090
void BSStateVariableFilter_XAPO::Process(unsigned int auiInputParamCount,
                                         const XAPO_PROCESS_BUFFER_PARAMETERS* apInputParams,
                                         unsigned int,
                                         XAPO_PROCESS_BUFFER_PARAMETERS*,
                                         int abIsEnabled)
{
    if (abIsEnabled == 0 || auiInputParamCount == 0 || apInputParams == nullptr
        || apInputParams->BufferFlags != XAPO_BUFFER_VALID)
        return;

    float* pBuffer = static_cast<float*>(apInputParams->pBuffer);
    float fpassOutputA[4];

    for (unsigned int frame = 0; frame < apInputParams->ValidFrameCount; frame++)
    {
        for (unsigned int i = 0; i < channelCount; i++)
        {
            const float fInput = *pBuffer++;
            const float residual = fInput - lowPass[i];
            const float dampedBand = bandPass[i] * damping;
            const float highPassOutput = residual - dampedBand;
            fpassOutputA[0] = highPassOutput;
            // Q14: Retain the order of state updates and response calculations.
            const float fBandpassOutput = frequencyCoefficient * highPassOutput + bandPass[i];
            const float lowPassOutput = frequencyCoefficient * fBandpassOutput + lowPass[i];
            fpassOutputA[2] = fBandpassOutput;
            fpassOutputA[3] = lowPassOutput + highPassOutput;
            bandPass[i] = fBandpassOutput;
            lowPass[i] = lowPassOutput;
            fpassOutputA[1] = lowPassOutput;
            *(pBuffer - 1) = fpassOutputA[outputMode];
        }
    }
}
}
}   // namespace ns_BSStateVariableFilter_XAPO_Process

// @f4 0x141b052a0  bsaudio/xaudio2/BSXAudio2AudioEffect.cpp:390
namespace ns_BSCXAPOCache_BSOverdrive_XAPO_16_QFreeObject {
// src: PC_PDB_2019 0x141b052a0
namespace
{
// Cache entry of BSCXAPOCache<BSOverdrive_XAPO,16>: an XAPO effect object with a
// COM-style reference count at 0x2c and the overdrive gain/threshold settings at
// 0x30..0x48 (total size 0x50).
struct BSOverdrive_XAPO
{
    virtual void vf00();
    virtual int AddRef();
    virtual void Release();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void ResetState();

    char gap08[0x24];
    int m_lReferenceCount;
    unsigned int uiChannelCount;
    float fInputGain;
    float fOutputGain;
    float fLowThreshold;
    float fHighThreshold;
    float fInverseThresholdDelta;
    float fThresholdRatio;
    char gap4c[4];
};

// Fixed-size pool of XAPO effects; QFreeObject hands out a slot whose reference
// count is one, raising it for the caller, or allocates a fresh effect.
template <class T, unsigned int N>
struct BSCXAPOCache
{
    T ObjectCacheA[N];

    T* QFreeObject();
};
}

extern unsigned int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char BSOverdrive_XAPO_RegPropC[];
extern unsigned char BSOverdrive_XAPO_vftable[];

void MemoryManager_UpdateInitState(void* cbuffer, unsigned int* initFence);
void* MemoryManager_Allocate(void* cbuffer, unsigned int size, unsigned int alignment, bool zero);
void CXAPOBase_ctor(void* object, const void* registrationProperties);

BSOverdrive_XAPO* BSCXAPOCache<BSOverdrive_XAPO, 16>::QFreeObject()
{
    BSOverdrive_XAPO* found = 0;
    unsigned int index = 0;
    while (index < 16)
    {
        BSOverdrive_XAPO* object = &ObjectCacheA[index];
        if (object->m_lReferenceCount == 1)
        {
            if (object->AddRef() == 2)
            {
                found = object;
                object->ResetState();
            }
            else
            {
                object->Release();
            }
        }
        ++index;
        if (!found)
            continue;
        return found;
    }
    if (!found)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        found = (BSOverdrive_XAPO*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x50, 0, false);
        if (!found)
            return found;

        CXAPOBase_ctor(found, BSOverdrive_XAPO_RegPropC);
        found->uiChannelCount = 0;
        *(void**)found = BSOverdrive_XAPO_vftable;
        found->fInputGain = 1.0f;
        found->fOutputGain = 1.0f;
        found->fLowThreshold = 0.25f;
        found->fHighThreshold = 0.75f;
        found->fInverseThresholdDelta = 2.0f;
        found->fThresholdRatio = 3.0f;
        return found;
    }
    return found;
}
}   // namespace ns_BSCXAPOCache_BSOverdrive_XAPO_16_QFreeObject

// @f4 0x141b053b0  bsaudio/xaudio2/BSXAudio2AudioEffect.cpp:390
namespace ns_BSCXAPOCache_BSStateVariableFilter_XAPO_16_QFreeObject {
struct BSStateVariableFilter_XAPO
{
    virtual void s0();
    virtual int s1();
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
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
};

struct BSCXAPOWrapper : BSStateVariableFilter_XAPO
{
    uint8_t pad0[0x24];
    int m_state;
    uint8_t pad30[0x58];
};

struct BSCXAPOCache
{
    BSCXAPOWrapper m_objects[16];
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);
void* BSStateVariableFilter_XAPO_ctor(void* p);

BSCXAPOWrapper* BSCXAPOCache_BSStateVariableFilter_XAPO_16_QFreeObject(BSCXAPOCache* self)
{
    BSCXAPOWrapper* p = 0;
    unsigned int i = 0;
    do
    {
        if (i >= 16)
            break;
        BSCXAPOWrapper* e = &self->m_objects[i];
        if (e->m_state == 1)
        {
            int r = e->s1();
            if (r == 2)
            {
                p = e;
                e->s17();
            }
            else
            {
                e->s2();
            }
        }
        ++i;
    } while (p == 0);

    if (p == 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* mem = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x88, 0, 0);
        p = mem != 0 ? (BSCXAPOWrapper*)BSStateVariableFilter_XAPO_ctor(mem) : (BSCXAPOWrapper*)0;
    }
    return p;
}
}   // namespace ns_BSCXAPOCache_BSStateVariableFilter_XAPO_16_QFreeObject

// @f4 0x141b054e0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSCXAPOWrapper {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_BSCXAPOWrapper
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    Entry_BSTScatterTableBase_Rehash_BSCXAPOWrapper* next;
};

struct Table_BSTScatterTableBase_Rehash_BSCXAPOWrapper
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_BSCXAPOWrapper* entries;
};

void BSTScatterTableKernel_SetAt_BSXAudio2AudioEffect_2(Table_BSTScatterTableBase_Rehash_BSCXAPOWrapper* table, Entry_BSTScatterTableBase_Rehash_BSCXAPOWrapper* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_BSCXAPOWrapper* source);

void BSTScatterTableBase_Rehash_BSCXAPOWrapper(Table_BSTScatterTableBase_Rehash_BSCXAPOWrapper* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_BSCXAPOWrapper* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_BSCXAPOWrapper* entries = (Entry_BSTScatterTableBase_Rehash_BSCXAPOWrapper*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_BSCXAPOWrapper), 0, false);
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
        Entry_BSTScatterTableBase_Rehash_BSCXAPOWrapper* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_2(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_BSXAudio2AudioEffect_2(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSCXAPOWrapper

// @f4 0x141b055f0  bsaudio/xaudio2/BSXAudio2AudioEffect.cpp:296
namespace ns_BSDelayEffect_XAPO_ResetState {
extern "C" void* __cdecl memset(void* destination, int value, unsigned long long size);

struct BSDelayEffect_XAPO {
    char unk0000[0x30];
    char storage[0x9600];  // 30
    char unk9630[8];
    char* pBufCur;            // 9638
    char unk9640[0xc];
    unsigned int ChannelCount;     // 964c
    void ResetState();
};

// src: reasoned; clears the pool storage and resets the allocation cursor. Name unknown.
void BSDelayEffect_XAPO::ResetState()
{
    memset(storage, 0, 0x9600);
    pBufCur = storage;
    ChannelCount = 0;
}
}   // namespace ns_BSDelayEffect_XAPO_ResetState

// @f4 0x141b05630  bsaudio/xaudio2/BSXAudio2AudioEffect.cpp:62
// Does nothing (an empty override or callback).
void BSOverdrive_XAPO_ResetState()
{
}

// @f4 0x141b05640  bsaudio/xaudio2/BSXAudio2AudioEffect.cpp:171
// src: REASONED initializes the selected object fields to their observed default values.
void InitializeFields30And38And40And48And50And58And60And68(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 48) = 0;
    *reinterpret_cast<uint64_t*>(fields + 56) = 0;
    *reinterpret_cast<uint64_t*>(fields + 64) = 0;
    *reinterpret_cast<uint64_t*>(fields + 72) = 0;
    *reinterpret_cast<uint64_t*>(fields + 80) = 0;
    *reinterpret_cast<uint64_t*>(fields + 88) = 0;
    *reinterpret_cast<uint64_t*>(fields + 96) = 0;
    *reinterpret_cast<uint64_t*>(fields + 104) = 0;
}

// @f4 0x141b05670  bscore/bsthashmap.h:190
namespace ns_BSTHashMapBase_SetAt_BSCXAPOWrapper {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_SetAtImpl_BSCXAPOWrapper(void*);

void BSTHashMapBase_SetAt_BSCXAPOWrapper(Object* apArg1)
{
    BSTScatterTableBase_SetAtImpl_BSCXAPOWrapper(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_SetAt_BSCXAPOWrapper

// @f4 0x141b05680  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSXAudio2AudioEffect_2 {

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSCXAPOWrapper(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSXAudio2AudioEffect_2(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSCXAPOWrapper(table, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BSXAudio2AudioEffect_2

// @f4 0x141b057d0  bsaudio/xaudio2/BSXAudio2AudioEffect.cpp:243
namespace ns_BSStateVariableFilter_XAPO_SetFrequencyControl {
// The sine function.  src: reasoned name
extern "C" float sinf(float aValue);

// The object being updated.  src: reasoned name
struct BSStateVariableFilter_XAPO
{
    char pad000[0x74];
    float fFrequencyControl;  // 0x74
    void SetFrequencyControl(float afCenterFreq, float afSampleRate);
};

// Stores the scaled sine of the ratio.
// src: reasoned name
void BSStateVariableFilter_XAPO::SetFrequencyControl(float afCenterFreq, float afSampleRate)
{
    fFrequencyControl = sinf(afCenterFreq * 3.14159274f / afSampleRate) * 2.0f;
}
}   // namespace ns_BSStateVariableFilter_XAPO_SetFrequencyControl

// @f4 0x142aec220  bsaudio/xaudio2/BSXAudio2AudioEffect.cpp:437
namespace ns_init_BSCXAPOFactory {
void atexit_BSCXAPOFactory();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSCXAPOFactory()
{
    atexit_atonexit(atexit_BSCXAPOFactory);
}
}   // namespace ns_init_BSCXAPOFactory

// @f4 0x142aec230  bsaudio/xaudio2/BSXAudio2AudioEffect.cpp:462
namespace ns_init_BSDelayEffect_XAPOCache {
struct GlobalObject;
extern GlobalObject BSDelayEffect_XAPOCache;
void BSCXAPOCache_BSDelayEffect_XAPO_8_ctor(GlobalObject* object);
void atexit_BSDelayEffect_XAPOCache();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BSDelayEffect_XAPOCache()
{
    BSCXAPOCache_BSDelayEffect_XAPO_8_ctor(&BSDelayEffect_XAPOCache);
    return atexit_atonexit(atexit_BSDelayEffect_XAPOCache);
}
}   // namespace ns_init_BSDelayEffect_XAPOCache

// @f4 0x142aec250  bsaudio/xaudio2/BSXAudio2AudioEffect.cpp:462
namespace ns_init_BSDelayEffect_XAPOCreator {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the checker
// binds only placeholders.
// init_BSDelayEffect_XAPOCreator: after BSAudioEffects_BSDelayEffectParams_GetNameS, registers GetBSDelayEffect_XAPOInstance under the key BSAudioEffects_BSDelayEffectParams_GetKeyS gives in the global scatter
// table BSCXAPOFactory_at_8, growing the table until the insertion succeeds. The table (a BSTScatterTable, field names after
// CommonLibF4) and its entries are private stand-ins in own words.

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);  // the engine's hash of a 32-bit key

inline uint32_t HashKey(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

struct Registered;

class ScatterTable
{
public:
    struct Entry
    {
        uint32_t key;
        Registered* value;
        Entry* next;
    };

    // Inserts into a table with room; false when it has none. The last argument starts null.
    bool BSTScatterTableKernel_SetAt_BSXAudio2AudioEffect(Entry* table, uint32_t hash, const uint32_t& key, Registered* const& value, Entry*& entry);
    void BSTScatterTableBase_Rehash_BSCXAPOWrapper();  // grows the table

    void Insert(const uint32_t& key, Registered* const& value)
    {
        Entry* entry = 0;
        uint32_t hash = HashKey(key);
        while (!BSTScatterTableKernel_SetAt_BSXAudio2AudioEffect(entries, hash, key, value, entry))
            BSTScatterTableBase_Rehash_BSCXAPOWrapper();
    }

    unsigned char unknown000[0x20];
    Entry* entries;
};

extern ScatterTable BSCXAPOFactory_at_8;
extern Registered GetBSDelayEffect_XAPOInstance;

void BSAudioEffects_BSDelayEffectParams_GetNameS();
uint32_t BSAudioEffects_BSDelayEffectParams_GetKeyS();

void init_BSDelayEffect_XAPOCreator()
{
    BSAudioEffects_BSDelayEffectParams_GetNameS();
    BSCXAPOFactory_at_8.Insert(BSAudioEffects_BSDelayEffectParams_GetKeyS(), &GetBSDelayEffect_XAPOInstance);
}
}   // namespace ns_init_BSDelayEffect_XAPOCreator

// @f4 0x142aec310  bsaudio/xaudio2/BSXAudio2AudioEffect.cpp:252
// src: PC_PDB_2019 0x142aec310 (declaration types; members are read and written at byte offsets)

extern __m128 str_Copyright_c_2013_ZeniMax_Media;
extern __m128 init_BSOverdrive_XAPO_RegPropC_data;
extern __m128 init_BSOverdrive_XAPO_RegPropC_data_2;
extern __m128 init_BSOverdrive_XAPO_RegPropC_data_3;
extern __m128 init_BSOverdrive_XAPO_RegPropC_data_4;
extern __m128 BSDelayEffect_XAPO_RegPropC_CopyrightInfo_0;
extern __m128 BSDelayEffect_XAPO_RegPropC_CopyrightInfo_8;
extern __m128 BSDelayEffect_XAPO_RegPropC_CopyrightInfo_16;
extern __m128 BSDelayEffect_XAPO_RegPropC_CopyrightInfo_24;
extern __m128 BSDelayEffect_XAPO_RegPropC_CopyrightInfo_32;
extern double init_BSOverdrive_XAPO_RegPropC_data_5;
extern double BSDelayEffect_XAPO_RegPropC_CopyrightInfo_40;
extern uint16_t init_BSOverdrive_XAPO_RegPropC_data_7;
extern uint16_t BSDelayEffect_XAPO_RegPropC_CopyrightInfo_46;
extern uint32_t init_BSOverdrive_XAPO_RegPropC_data_6;
extern uint32_t BSDelayEffect_XAPO_RegPropC_CopyrightInfo_44;
extern uint32_t BSDelayEffect_XAPO_RegPropC_Flags;
extern uint32_t BSDelayEffect_XAPO_RegPropC_MinInputBufferCount;
extern uint32_t BSDelayEffect_XAPO_RegPropC_MaxInputBufferCount;
extern uint32_t BSDelayEffect_XAPO_RegPropC_MinOutputBufferCount;
extern uint32_t BSDelayEffect_XAPO_RegPropC_MaxOutputBufferCount;
extern uint64_t BSDelayEffect_XAPO_RegPropC_MajorVersion;
extern uint8_t BSDelayEffect_XAPO_RegPropC_FriendlyName_14[];
extern uint8_t BSDelayEffect_XAPO_RegPropC_CopyrightInfo_47[];
void memset_2(uint8_t*, uint32_t, uint32_t);

void init_BSDelayEffect_XAPO_RegPropC()
{
    __m128 t0;
    __m128 t1;
    uint16_t t2;
    __m128 t3;
    __m128 t4;
    __m128 t5;
    memset_2(BSDelayEffect_XAPO_RegPropC_FriendlyName_14, 0, 0x1e4);
    t0 = str_Copyright_c_2013_ZeniMax_Media;
    t1 = init_BSOverdrive_XAPO_RegPropC_data;
    BSDelayEffect_XAPO_RegPropC_CopyrightInfo_44 = init_BSOverdrive_XAPO_RegPropC_data_6;
    t2 = init_BSOverdrive_XAPO_RegPropC_data_7;
    BSDelayEffect_XAPO_RegPropC_CopyrightInfo_0 = t0;
    t3 = init_BSOverdrive_XAPO_RegPropC_data_2;
    BSDelayEffect_XAPO_RegPropC_CopyrightInfo_8 = t1;
    BSDelayEffect_XAPO_RegPropC_CopyrightInfo_46 = (uint16_t)t2;
    t4 = init_BSOverdrive_XAPO_RegPropC_data_3;
    BSDelayEffect_XAPO_RegPropC_CopyrightInfo_16 = t3;
    t5 = init_BSOverdrive_XAPO_RegPropC_data_4;
    BSDelayEffect_XAPO_RegPropC_CopyrightInfo_24 = t4;
    BSDelayEffect_XAPO_RegPropC_CopyrightInfo_32 = t5;
    BSDelayEffect_XAPO_RegPropC_CopyrightInfo_40 = init_BSOverdrive_XAPO_RegPropC_data_5;
    memset_2(BSDelayEffect_XAPO_RegPropC_CopyrightInfo_47, 0, 0x1a2);
    BSDelayEffect_XAPO_RegPropC_MajorVersion = (uint64_t)1;
    BSDelayEffect_XAPO_RegPropC_Flags = 0x3f;
    BSDelayEffect_XAPO_RegPropC_MinInputBufferCount = 1;
    BSDelayEffect_XAPO_RegPropC_MaxInputBufferCount = 1;
    BSDelayEffect_XAPO_RegPropC_MinOutputBufferCount = 1;
    BSDelayEffect_XAPO_RegPropC_MaxOutputBufferCount = 1;
}

// @f4 0x142aec3f0  bsaudio/xaudio2/BSXAudio2AudioEffect.cpp:460
namespace ns_init_BSOverdrive_XAPOCache {
// Dynamic initializer: constructs a global object in place, then schedules its destructor at exit.
// src: reasoned name unknown; kept as the placeholder.

extern uint8_t BSOverdrive_XAPOCache[];

void BSCXAPOCache_BSOverdrive_XAPO_16_ctor(void* object);   // the object's constructor
void atexit_BSOverdrive_XAPOCache();               // its exit-time destructor
int atexit_atonexit(void (*function)());   // atexit

int init_BSOverdrive_XAPOCache()
{
    BSCXAPOCache_BSOverdrive_XAPO_16_ctor(BSOverdrive_XAPOCache);
    return atexit_atonexit(atexit_BSOverdrive_XAPOCache);
}
}   // namespace ns_init_BSOverdrive_XAPOCache

// @f4 0x142aec410  bsaudio/xaudio2/BSXAudio2AudioEffect.cpp:460
namespace ns_init_BSOverdrive_XAPOCreator {
// `anonymous namespace'::`dynamic initializer for 'BSOverdrive_XAPOCreator''  // src: PDB 1.10.155

extern unsigned char BSCXAPOFactory_at_8[];       // BSCXAPOFactory scatter table
extern unsigned __int64 BSCXAPOFactory_pTable;      // BSCXAPOFactory table entries

void BSAudioEffects_BSOverdriveParams_GetNameS();                                       // GetNameS
unsigned int BSAudioEffects_BSOverdriveParams_GetKeyS();                               // GetKeyS
void* GetBSOverdrive_XAPOInstance();                                      // GetBSOverdrive_XAPOInstance
void BSCRC32_GenerateCRC_2(unsigned* crc, unsigned key, unsigned seed); // GenerateCRC
void BSTScatterTableBase_Rehash_BSCXAPOWrapper(void* table);                            // Rehash

typedef void* (*XapoFactory)();
bool BSTScatterTableKernel_SetAt_BSXAudio2AudioEffect(void* table, unsigned __int64 entries, unsigned crc,
                   unsigned* key, XapoFactory* value, XapoFactory* previous); // SetAt

bool init_BSOverdrive_XAPOCreator()
{
    unsigned int aKey;
    unsigned int aiCRC;
    XapoFactory previousValueHandler;
    XapoFactory value;

    BSAudioEffects_BSOverdriveParams_GetNameS();
    value = GetBSOverdrive_XAPOInstance;
    unsigned int keyS = BSAudioEffects_BSOverdriveParams_GetKeyS();
    previousValueHandler = nullptr;
    aKey = keyS;
    BSCRC32_GenerateCRC_2(&aiCRC, keyS, 0);
    unsigned int crc = aiCRC;

    bool result = BSTScatterTableKernel_SetAt_BSXAudio2AudioEffect(BSCXAPOFactory_at_8, BSCXAPOFactory_pTable, crc, &aKey, &value, &previousValueHandler);
    while (!result)
    {
        BSTScatterTableBase_Rehash_BSCXAPOWrapper(BSCXAPOFactory_at_8);
        result = BSTScatterTableKernel_SetAt_BSXAudio2AudioEffect(BSCXAPOFactory_at_8, BSCXAPOFactory_pTable, crc, &aKey, &value, &previousValueHandler);
    }
    return result;
}
}   // namespace ns_init_BSOverdrive_XAPOCreator

// @f4 0x142aec4d0  bsaudio/xaudio2/BSXAudio2AudioEffect.cpp:39
namespace ns_init_BSOverdrive_XAPO_RegPropC {
extern char BSOverdrive_XAPO_RegPropC_FriendlyName_12[0x1e8];
extern __declspec(align(16)) char BSOverdrive_XAPO_RegPropC_CopyrightInfo_0[0x5e];
extern const __declspec(align(16)) char str_Copyright_c_2013_ZeniMax_Media[0x5e];
extern char BSOverdrive_XAPO_RegPropC_CopyrightInfo_47[0x1a2];
extern uint64_t BSOverdrive_XAPO_RegPropC_MajorVersion;
extern uint32_t BSOverdrive_XAPO_RegPropC_Flags;
extern uint32_t BSOverdrive_XAPO_RegPropC_MinInputBufferCount;
extern uint32_t BSOverdrive_XAPO_RegPropC_MaxInputBufferCount;
extern uint32_t BSOverdrive_XAPO_RegPropC_MinOutputBufferCount;
extern uint32_t BSOverdrive_XAPO_RegPropC_MaxOutputBufferCount;

void init_BSOverdrive_XAPO_RegPropC()
{
    memset(BSOverdrive_XAPO_RegPropC_FriendlyName_12, 0, sizeof(BSOverdrive_XAPO_RegPropC_FriendlyName_12));
    memcpy(BSOverdrive_XAPO_RegPropC_CopyrightInfo_0, str_Copyright_c_2013_ZeniMax_Media, sizeof(BSOverdrive_XAPO_RegPropC_CopyrightInfo_0));
    memset(BSOverdrive_XAPO_RegPropC_CopyrightInfo_47, 0, sizeof(BSOverdrive_XAPO_RegPropC_CopyrightInfo_47));
    BSOverdrive_XAPO_RegPropC_MajorVersion = 1;
    BSOverdrive_XAPO_RegPropC_Flags = 0x3f;
    BSOverdrive_XAPO_RegPropC_MinInputBufferCount = 1;
    BSOverdrive_XAPO_RegPropC_MaxInputBufferCount = 1;
    BSOverdrive_XAPO_RegPropC_MinOutputBufferCount = 1;
    BSOverdrive_XAPO_RegPropC_MaxOutputBufferCount = 1;
}
}   // namespace ns_init_BSOverdrive_XAPO_RegPropC

// @f4 0x142aec5b0  bsaudio/xaudio2/BSXAudio2AudioEffect.cpp:461
namespace ns_init_BSStateVariableFilter_XAPOCache {
struct GlobalObject;
extern GlobalObject BSStateVariableFilter_XAPOCache;
void BSCXAPOCache_BSStateVariableFilter_XAPO_16_ctor(GlobalObject* object);
void atexit_BSStateVariableFilter_XAPOCache();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BSStateVariableFilter_XAPOCache()
{
    BSCXAPOCache_BSStateVariableFilter_XAPO_16_ctor(&BSStateVariableFilter_XAPOCache);
    return atexit_atonexit(atexit_BSStateVariableFilter_XAPOCache);
}
}   // namespace ns_init_BSStateVariableFilter_XAPOCache

// @f4 0x142aec5d0  bsaudio/xaudio2/BSXAudio2AudioEffect.cpp:461
namespace ns_init_BSStateVariableFilter_XAPOCreator {
struct Map { char data[0x20]; void* entries; };
extern Map BSCXAPOFactory_at_8;
void GetBSStateVariableFilter_XAPOInstance();
void BSAudioEffects_BSStateVariableFilterParams_GetNameS();
unsigned int BSAudioEffects_BSStateVariableFilterParams_GetKeyS();
void BSCRC32_GenerateCRC_2(unsigned int* out, unsigned int key, int seed);
bool BSTScatterTableKernel_SetAt_BSXAudio2AudioEffect(Map*, void*, unsigned int, unsigned int*, void (**)(), void**);
void BSTScatterTableBase_Rehash_BSCXAPOWrapper(Map*);
void init_BSStateVariableFilter_XAPOCreator() {
    BSAudioEffects_BSStateVariableFilterParams_GetNameS();
    void (*fn)() = GetBSStateVariableFilter_XAPOInstance;
    unsigned int key = BSAudioEffects_BSStateVariableFilterParams_GetKeyS();
    void* extra = 0;
    unsigned int hashOut;
    BSCRC32_GenerateCRC_2(&hashOut, key, 0);
    unsigned int hash = hashOut;
    while (!BSTScatterTableKernel_SetAt_BSXAudio2AudioEffect(&BSCXAPOFactory_at_8, BSCXAPOFactory_at_8.entries, hash, &key, &fn, &extra)) {
        BSTScatterTableBase_Rehash_BSCXAPOWrapper(&BSCXAPOFactory_at_8);
    }
}
}   // namespace ns_init_BSStateVariableFilter_XAPOCreator

// @f4 0x142aec690  bsaudio/xaudio2/BSXAudio2AudioEffect.cpp:143
namespace ns_init_BSStateVariableFilter_XAPO_RegPropC {
// XAPO registration properties of the state variable filter effect: class id,
// friendly name, copyright text, then the version and buffer-count limits.
struct CopyrightText  // src: PDB 1.10.155
{
    wchar_t text[47];
};

struct __declspec(align(16)) XAPO_REGISTRATION_PROPERTIES  // src: PDB 1.10.155
{
    unsigned char clsid[16];
    wchar_t FriendlyName[256];
    wchar_t CopyrightInfo[256];
    unsigned int MajorVersion;
    unsigned int MinorVersion;
    unsigned int Flags;
    unsigned int MinInputBufferCount;
    unsigned int MaxInputBufferCount;
    unsigned int MinOutputBufferCount;
    unsigned int MaxOutputBufferCount;
};

extern XAPO_REGISTRATION_PROPERTIES BSStateVariableFilter_XAPO_RegPropC;
extern const __declspec(align(16)) CopyrightText str_Copyright_c_2013_ZeniMax_Media;

// Dynamic initializer of the state variable filter's registration properties:
// blanks the tail of the friendly name above the first 22 characters, writes
// the copyright notice and its blank tail, then the version and limits.
void init_BSStateVariableFilter_XAPO_RegPropC()  // src: PDB 1.10.155
{
    memset(&BSStateVariableFilter_XAPO_RegPropC.FriendlyName[22], 0, 0x1D4);
    *(CopyrightText*)BSStateVariableFilter_XAPO_RegPropC.CopyrightInfo = str_Copyright_c_2013_ZeniMax_Media;
    memset(&BSStateVariableFilter_XAPO_RegPropC.CopyrightInfo[47], 0, 0x1A2);
    BSStateVariableFilter_XAPO_RegPropC.MajorVersion = 1;
    BSStateVariableFilter_XAPO_RegPropC.MinorVersion = 0;
    BSStateVariableFilter_XAPO_RegPropC.Flags = 63;
    BSStateVariableFilter_XAPO_RegPropC.MinInputBufferCount = 1;
    BSStateVariableFilter_XAPO_RegPropC.MaxInputBufferCount = 1;
    BSStateVariableFilter_XAPO_RegPropC.MinOutputBufferCount = 1;
    BSStateVariableFilter_XAPO_RegPropC.MaxOutputBufferCount = 1;
}
}   // namespace ns_init_BSStateVariableFilter_XAPO_RegPropC

// @f4 0x142bfd020
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSCXAPOFactory_at_8;
void BSTScatterTableBase_dtor_BSCXAPOWrapper(void *object);

void atexit_BSCXAPOFactory() { BSTScatterTableBase_dtor_BSCXAPOWrapper(&BSCXAPOFactory_at_8); }

// @f4 0x142bfd030
namespace ns_atexit_BSDelayEffect_XAPOCache {
extern "C" void* BSCXAPOWrapper_vftable;
extern "C" void CXAPOBase_dtor(void* self);
extern "C" uint8_t BSCompanionAutodiscover_IS_BUSY_KEY;

extern "C" void atexit_BSDelayEffect_XAPOCache()
{
    uint8_t* p = &BSCompanionAutodiscover_IS_BUSY_KEY;
    int count = 7;
    do {
        p -= 0x9650;
        *reinterpret_cast<void**>(p) = &BSCXAPOWrapper_vftable;
        CXAPOBase_dtor(p);
        --count;
    } while (count >= 0);
}
}   // namespace ns_atexit_BSDelayEffect_XAPOCache

// @f4 0x142bfd080
namespace ns_atexit_BSOverdrive_XAPOCache {
struct Object
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
};

extern "C" {
    extern Object BSOverdrive_XAPOCreator;
    extern void* BSCXAPOWrapper_vftable;
}
void CXAPOBase_dtor(void*);

void atexit_BSOverdrive_XAPOCache()
{
    Object* object = &BSOverdrive_XAPOCreator;
    int count = 0xf;
    void* vtable = &BSCXAPOWrapper_vftable;
    do {
        --object;
        object->vtable = vtable;
        CXAPOBase_dtor(object);
        --count;
    } while (count >= 0);
}
}   // namespace ns_atexit_BSOverdrive_XAPOCache

// @f4 0x142bfd0e0
namespace ns_atexit_BSStateVariableFilter_XAPOCache {
extern "C" {
extern uint8_t BSDelayEffect_XAPOCache;
extern void* BSCXAPOWrapper_vftable;
}

void CXAPOBase_dtor(void* object);

struct WrapperObject
{
    void* vtable;
};

void atexit_BSStateVariableFilter_XAPOCache()
{
    char* cursor = (char*)&BSDelayEffect_XAPOCache;
    int i = 15;
    void* vtable = &BSCXAPOWrapper_vftable;
    do {
        cursor -= 0x88;
        ((WrapperObject*)cursor)->vtable = vtable;
        CXAPOBase_dtor(cursor);
        --i;
    } while (i >= 0);
}
}   // namespace ns_atexit_BSStateVariableFilter_XAPOCache
