// Functions of shared/formcomponents/BGSPerkRankArray in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>
#include <intrin.h>
#include "BaseFormComponent.h"
#include "types/BGSPerk.h"
#include "types/BGSPerkRankArray.h"

// @f4 0x1401463e0  shared/formcomponents/BGSPerkRankArray.cpp:32
namespace ns_BGSPerkRankArray_ctor {
struct BGSPerkRankArray
{
	void** pVtable;
	unsigned __int64 pPerksA;
	unsigned int uiPerkCount;
};
extern void* BGSPerkRankArray_vftable[];

BGSPerkRankArray* BGSPerkRankArray_ctor(BGSPerkRankArray* apThis)
{
	apThis->pVtable = BGSPerkRankArray_vftable;
	apThis->pPerksA = 0;
	apThis->uiPerkCount = 0;
	return apThis;
}
}   // namespace ns_BGSPerkRankArray_ctor

// @f4 0x140146400  shared/formcomponents/BGSPerkRankArray.cpp:37
namespace ns_BGSPerkRankArray_dtor {
struct BGSPerkRankArray;

struct BGSPerkRankArray
{
	void** pVtable;
};

extern void* BGSPerkRankArray_vftable[];
extern void* BaseFormComponent_vftable[];
void BGSPerkRankArray_ClearPerks(BGSPerkRankArray*, unsigned int);

void BGSPerkRankArray_dtor(BGSPerkRankArray* apThis)
{
	apThis->pVtable = BGSPerkRankArray_vftable;
	BGSPerkRankArray_ClearPerks(apThis, 0);
	apThis->pVtable = BaseFormComponent_vftable;
}
}   // namespace ns_BGSPerkRankArray_dtor

// @f4 0x140146430  shared/formcomponents/BGSPerkRankArray.cpp:43
// Does nothing (an empty override or callback).
void BGSPerkRankArray_InitializeDataComponent()
{
}

// @f4 0x140146440  shared/formcomponents/BGSPerkRankArray.cpp:48
namespace ns_BGSPerkRankArray_ClearDataComponent {
// Forwards to BGSPerkRankArray_ClearPerks with a null second argument.

struct BGSPerkRankArray
{
	void BGSPerkRankArray_ClearDataComponent();
	void BGSPerkRankArray_ClearPerks(void* a_arg);
};

void BGSPerkRankArray::BGSPerkRankArray_ClearDataComponent()
{
	BGSPerkRankArray_ClearPerks(0);
}
}   // namespace ns_BGSPerkRankArray_ClearDataComponent

// @f4 0x140146450  shared/formcomponents/BGSPerkRankArray.cpp:173
// src: PC_PDB_2019 0x140146450
// Shared/FormComponents/BGSPerkRankArray.cpp



struct PerkRankData
{
    BGSPerk* pPerk;   // 0x00
    uint8_t rank;     // 0x08
};


void BGSPerkRankArray::CopyComponent(BaseFormComponent* apCopyFC)
{
    ClearPerks(true);

    BGSPerkRankArray* pCopy = dynamic_cast<BGSPerkRankArray*>(apCopyFC);
    if (!pCopy)
        return;

    if (!pCopy->pPerksA)
        return;

    unsigned int uiCount = pCopy->uiPerkCount;
    if (uiCount != 0)
    {
        AllocatePerkRankArray(uiCount);

        for (unsigned int i = 0; i < uiCount; ++i)
        {
            pPerksA[i].pPerk = pCopy->pPerksA[i].pPerk;
            pPerksA[i].rank = pCopy->pPerksA[i].rank;
        }
    }
}

// @f4 0x140146500  shared/formcomponents/BGSPerkRankArray.cpp:207
namespace ns_BGSPerkRankArray_Load {
extern __declspec(thread) uint32_t etMemContextS;  // memory context (form type) of this thread

// Saves the thread's form type and sets a new one.  src: reasoned name
struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(etMemContextS) { etMemContextS = type; }
    void Restore() { etMemContextS = m_saved; }
    uint32_t m_saved;
};

// src: PC_PDB_2019
class TESFile
{
public:
    bool GetChunkData(void* apData, uint32_t auiSize);
    bool NextChunk();

    uint8_t pad000[0x2b0];
    uint16_t m_formVersion; // 2b0
    uint8_t pad2b2[0x2b8 - 0x2b2];
    uint32_t m_chunkSize;   // 2b8
};

namespace BSStreamer
{
    // src: symbol map (BSStreamer::ScrapAllocator::Allocate / Free)
    struct ScrapAllocator
    {
        void Allocate();                                     // Allocate
        void Free();                                     // Free

        char* m_data;       // 00
        uint32_t m_size;    // 08
    };

    // src: symbol map (BSStreamer::ScrapStreamer): a chunk loaded into scrap memory
    class ScrapStreamer : public ScrapAllocator
    {
    public:
        void Start(uint16_t version)
        {
            m_cur = m_data;
            m_version = version;
        }

        char* m_cur;            // 10
        uint16_t m_version;     // 18
    };
}

// src: PC_PDB_2019
class BGSPerk;
struct PerkRankData
{
    void LoadFrom(const BSStreamer::ScrapStreamer& arStreamer);

    BGSPerk* pPerk;            // 00
    uint8_t cRank;          // 08
};


// src: PC_PDB_2019
class BGSPerkRankArray : public BaseFormComponent
{
public:
    void Load(TESFile* apFile);

private:
    void AllocatePerkRankArray(uint32_t auiCount);

public:
    PerkRankData* pPerksA;  // 08
    uint32_t uiPerkCount;   // 10
};

// src: PC_PDB_2019 0x140146500
void BGSPerkRankArray::Load(TESFile* apFile)
{
    FormTypeScope scope(0x62);
    if (apFile) {
        uint32_t uicount = 0;
        apFile->GetChunkData(&uicount, sizeof(uicount));
        if (uicount) {
            AllocatePerkRankArray(uicount);
            for (uint32_t i = 0; i < uicount; ++i) {
                apFile->NextChunk();
                PerkRankData& rank = pPerksA[i];
                BSStreamer::ScrapStreamer stream;
                stream.m_size = apFile->m_chunkSize;
                stream.Allocate();
                stream.Start(apFile->m_formVersion);
                if (apFile->GetChunkData(stream.m_data, stream.m_size))
                    rank.LoadFrom(stream);
                stream.Free();
            }
        }
    }
    scope.Restore();
}
}   // namespace ns_BGSPerkRankArray_Load

// @f4 0x1401468f0  shared/formcomponents/BGSPerkRankArray.cpp:447
struct VisitEntry
{
    const void* key;
    void* value;
};

struct EntryVisitor
{
    virtual int Visit(VisitEntry& entry);
};

struct EntryCollection
{
    uintptr_t collectionState;
    VisitEntry* entries;
    uint32_t count;

    void BGSPerkRankArray_ForEachPerk(EntryVisitor& visitor);
};

void EntryCollection::BGSPerkRankArray_ForEachPerk(EntryVisitor& visitor)
{
    if (entries)
    {
        int status = 1;
        uint32_t index = 0;
        while (index < count && status == 1)
        {
            status = visitor.Visit(entries[index]);
            ++index;
        }
    }
}

// @f4 0x140146ae0  bsmain/BSQueuedResourceCollection.h:216
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSPerkRankArray_lambda_a4023ab0_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}

// @f4 0x140146b70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSPerkRankArray_lambda_6666acb5_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool BGSPerkRankArray_lambda_6666acb5_operator_call(void* context, void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSPerkRankArray_lambda_6666acb5_operator_call

// @f4 0x140146b90  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSPerkRankArray_lambda_6666acb5_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}

// @f4 0x140146bc0  bscore/BSTArray.inl:629
struct Object;
struct Elem1_8;

struct Object
{
	BSScrapArrayAllocator k0;
	BSTArrayBase k18;
};

struct Elem1_8
{
	unsigned int u0;
};

unsigned int BSTArray_unsigned_int_BSScrapArrayAllocator_Add_int(Object* apThis, unsigned int auiArg1)
{
	unsigned int capacity2 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k18.AddUninitialized(kLocalm18, capacity2, 4);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem1_8* v1 = (Elem1_8*)&((Elem1_8*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = (unsigned int)auiArg1;
	}
	}
	return r0;
}

// @f4 0x140146d10  shared/formcomponents/BGSPerkRankArray.cpp:62
uint64_t TESForm_GetFile(uint64_t, uint32_t);
uint64_t TESForm_AddCompileIndex(uint64_t, uint64_t);
uint64_t TESForm_GetFormByNumericID(uint32_t);
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char BGSPerk_RTTI_Type_Descriptor[];
extern unsigned char TESForm_RTTI_Type_Descriptor[];

uint32_t InitItemPerkRankDataVisitor_operator_call(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    if (arg2 == 0) {
        return 1;
    }
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    outputValue1 = value1;
    if (value1 == 0) {
        return 1;
    }
    if (value2 == 0) {
        return 1;
    }
    const uint64_t callResult1 = TESForm_GetFile(value2, (static_cast<uint32_t>(arg2) | 0xffffffffu));
    TESForm_AddCompileIndex(reinterpret_cast<uintptr_t>(&outputValue1), callResult1);
    const uint32_t value6 = outputValue1;
    const uint64_t callResult3 = TESForm_GetFormByNumericID(value6);
    const uint64_t callResult4 = RTDynamicCast(callResult3, 0, reinterpret_cast<uintptr_t>(TESForm_RTTI_Type_Descriptor), reinterpret_cast<uintptr_t>(BGSPerk_RTTI_Type_Descriptor), 0);
    *reinterpret_cast<uint64_t*>(arg2) = callResult4;
    return 1;
}

// @f4 0x140146d80
namespace ns_BGSPerkRankArray_scalar_deleting_dtor {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);

// src: RTTI
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent() throw() {}
};

// src: RTTI
class BGSPerkRankArray : public BaseFormComponent
{
public:
    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(memory, false);
    }

    virtual ~BGSPerkRankArray() throw()
    {
        BGSPerkRankArray_ClearPerks(0);
    }

    void BGSPerkRankArray_ClearPerks(uint32_t unused) throw();
    void* BGSPerkRankArray_scalar_deleting_dtor(uint32_t flags);
};

void* BGSPerkRankArray::BGSPerkRankArray_scalar_deleting_dtor(uint32_t flags)
{
    this->BGSPerkRankArray::~BGSPerkRankArray();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BGSPerkRankArray_scalar_deleting_dtor

// @f4 0x1429ab250  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSPerkRankArray;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSPerkRankArray(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSPerkRankArray);
}

// @f4 0x142b57580
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSPerkRankArray {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSPerkRankArray()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSPerkRankArray
