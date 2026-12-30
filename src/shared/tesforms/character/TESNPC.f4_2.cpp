// Functions of shared/tesforms/character/TESNPC in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdlib.h>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <string.h>
#include <intrin.h>
#include "SEX.h"
#include "types/ScrapHeap.h"

// @f4 0x1405aef10  shared/tesforms/character/TESNPC.cpp:662
namespace ns_TESNPC_ClearData {
// TESNPC_ClearData: TESNPC, virtual function slot 8 (src: pack). Frees the NPC's owned arrays and blocks and
// removes its entries from two global hash tables (one keyed by form ID, one keyed by the form pointer).

extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* manager, int* state);

extern void BSTArrayBase_dtor(BSTArrayBase* base);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* alloc);

struct HeapObject {
    static void operator delete(void* p)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)MemoryManager_Instance_cbuffer)->Deallocate(p, false);
    }
};

struct PlainArray : HeapObject, BSTArrayHeapAllocator, BSTArrayBase {
    ~PlainArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

void BGSCharacterTint_Entries_Clear(void* list);

struct Entries : PlainArray {
    ~Entries() { BGSCharacterTint_Entries_Clear(this); }
};

struct Part1 {
    uint64_t unk00;
};
void BSTScatterTableBase_dtor_uint_float(void* part);
void BSTScatterTableBase_dtor_Transform(void* part);

struct Block1 : HeapObject {
    uint64_t unk00;
    char part[8];
    ~Block1() { BSTScatterTableBase_dtor_uint_float(part); }
};

struct Block2 : HeapObject {
    uint64_t unk00;
    char part[8];
    ~Block2() { BSTScatterTableBase_dtor_Transform(part); }
};

void BSFixedStringCS_dtor(void* value);

struct FormIDEntry {
    uint32_t key;
    uint64_t value;
    FormIDEntry* next;
};

struct PointerEntry {
    void* key;
    void* value;
    PointerEntry* next;
};

template <class Entry>
struct ScatterTable {
    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    Entry* sentinel;
    uint64_t pad20;
    Entry* entries;
};

extern ScatterTable<FormIDEntry> AltActivateTextMap_2;
extern ScatterTable<PointerEntry> FacialBoneMorphIntensityMap_2;

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const void* key, uint32_t seed);

void TESNPC_ClearHeadParts(void* npc);
void TESNPC_ResetMorphSliderValues(void* npc);

struct TESNPC {
    char pad00[0x14];
    uint32_t iFormID;            // +0x14
    char pad18[0x70 - 0x18];
    uint32_t actorData_iActorBaseFlags;             // +0x70
    char pad74[0x248 - 0x74];
    void* pHeadRelatedData;             // +0x248
    char pad250[0x290 - 0x250];
    PlainArray* pSoundCreature;       // +0x290
    char pad298[0x2d8 - 0x298];
    PlainArray* pMorphRegionSliderValuesA;       // +0x2d8
    Block2* pFacialBoneRegionSliderValues;           // +0x2e0
    bool uiNumHeadParts;               // +0x2e8
    char pad2e9[0x2f0 - 0x2e9];
    PlainArray* pRelationshipA;       // +0x2f0
    Block1* pMorphSliderValues;           // +0x2f8
    Entries* pTintingData;     // +0x300
};

void TESNPC_ClearData(TESNPC* npc)
{
    void* block = npc->pHeadRelatedData;
    if (block) {
        HeapObject::operator delete(block);
        npc->pHeadRelatedData = 0;
    }
    TESNPC_ClearHeadParts(npc);
    npc->uiNumHeadParts = false;
    if ((bool)((npc->actorData_iActorBaseFlags >> 8) & 1)) {
        delete npc->pSoundCreature;
        npc->pSoundCreature = 0;
    }

    {
        uint32_t key = npc->iFormID;
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);
        ScatterTable<FormIDEntry>& table = AltActivateTextMap_2;
        if (table.entries) {
            FormIDEntry* entry = &table.entries[hash & (table.capacity - 1)];
            if (entry->next) {
                FormIDEntry* prev = 0;
                do {
                    if (entry->key == key)
                        goto found1;
                    prev = entry;
                    entry = entry->next;
                } while (entry != table.sentinel);
                goto done1;
            found1:
                FormIDEntry* tail = entry->next;
                if (tail == table.sentinel) {
                    if (prev)
                        prev->next = table.sentinel;
                    entry->next = 0;
                    BSFixedStringCS_dtor(&entry->value);
                } else {
                    entry->next = 0;
                    BSFixedStringCS_dtor(&entry->value);
                    memcpy_s(entry, sizeof(FormIDEntry), tail, sizeof(FormIDEntry));
                    tail->next = 0;
                }
                ++table.free;
            }
        }
    done1:;
    }

    PlainArray* a = npc->pRelationshipA;
    if (a) {
        delete a;
        npc->pRelationshipA = 0;
    }
    delete npc->pTintingData;
    npc->pTintingData = 0;
    delete npc->pMorphSliderValues;
    npc->pMorphSliderValues = 0;
    delete npc->pMorphRegionSliderValuesA;
    npc->pMorphRegionSliderValuesA = 0;
    delete npc->pFacialBoneRegionSliderValues;
    npc->pFacialBoneRegionSliderValues = 0;
    TESNPC_ResetMorphSliderValues(npc);

    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, npc, 0);
        ScatterTable<PointerEntry>& table = FacialBoneMorphIntensityMap_2;
        if (table.entries) {
            PointerEntry* entry = &table.entries[hash & (table.capacity - 1)];
            if (entry->next) {
                PointerEntry* prev = 0;
                do {
                    if (entry->key == npc)
                        goto found2;
                    prev = entry;
                    entry = entry->next;
                } while (entry != table.sentinel);
                return;
            found2:
                PointerEntry* tail = entry->next;
                if (tail == table.sentinel) {
                    if (prev)
                        prev->next = table.sentinel;
                    entry->next = 0;
                } else {
                    entry->next = 0;
                    memcpy_s(entry, sizeof(PointerEntry), tail, sizeof(PointerEntry));
                    tail->next = 0;
                }
                ++table.free;
            }
        }
    }
}
}   // namespace ns_TESNPC_ClearData

// @f4 0x1405b12f0  shared/tesforms/character/TESNPC.cpp:2059
namespace ns_TESNPC_CopyHeadData {
// TESNPC_CopyHeadData: TESNPC copy of another NPC's owned data (src: pack; sits next to TESNPC virtual slot 8).
// Copies or frees each owned block to follow the source NPC, then optionally records the source.

extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* manager, int* state);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* alloc);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern void BSTArrayBase_dtor(BSTArrayBase* base);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* alloc);

struct HeapObject {
    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ((MemoryManager*)MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
    }
    static void* operator new[](size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ((MemoryManager*)MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
    }
    static void operator delete(void* p)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)MemoryManager_Instance_cbuffer)->Deallocate(p, false);
    }
};

struct BGSCharacterTint {
    struct Entry;
};

void BGSCharacterTint_Entries_Clear(void* list);

template <class T>
class BSTArray : public HeapObject, public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(this);
        if (data)
            size = 0;
        size = 0;
    }
    ~BSTArray()
    {
        BGSCharacterTint_Entries_Clear(this);
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

void CopyCharacterTints(BSTArray<BGSCharacterTint::Entry*>* dst, BSTArray<BGSCharacterTint::Entry*>* src);

struct HeadRelatedData : HeapObject {
    uint64_t a;
    uint64_t b;
    uint64_t c;
    HeadRelatedData() : a(0), b(0), c(0) {}
};

struct ListEntry {
    char data[0x28];
    ListEntry* next;
};

void BSTScatterTableKernel_NoOpFunctor_Transform(void* entry, void* value);

struct TableBlock : HeapObject {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;          // +0x0c
    uint32_t free;              // +0x10
    uint32_t good;              // +0x14
    void* sentinel;             // +0x18
    uint64_t unk20;
    ListEntry* entries;         // +0x28
};

extern char BSTScatterTableKernel_deadbeef_uint_float[];
extern char BSTScatterTableKernel_deadbeef_Transform[];

void BSTScatterTableBase_dtor_uint_float(void* part);
void BSTScatterTableBase_dtor_Transform(void* part);

struct Block1 : TableBlock {
    Block1()
    {
        capacity = 0;
        free = 0;
        good = 0;
        sentinel = BSTScatterTableKernel_deadbeef_uint_float;
        entries = 0;
    }
    ~Block1() { BSTScatterTableBase_dtor_uint_float(&unk08); }
};

struct Block2 : TableBlock {
    Block2()
    {
        capacity = 0;
        free = 0;
        good = 0;
        sentinel = BSTScatterTableKernel_deadbeef_Transform;
        entries = 0;
    }
    ~Block2() { BSTScatterTableBase_dtor_Transform(&unk08); }
    void Clear()
    {
        ListEntry* entry = entries;
        if (entry) {
            uint32_t count = capacity;
            while (count) {
                --count;
                if (entry->next) {
                    BSTScatterTableKernel_NoOpFunctor_Transform(entry, entry->data + 4);
                    entry->next = 0;
                }
                ++entry;
            }
        } else {
            capacity = 0;
        }
        free = capacity;
        good = capacity;
    }
};

struct Pointer8 : HeapObject {
    void* p;
};

void TESNPC_ClearHeadParts(void* npc);
void BSTHashMapBase_CopyTo_float(Block1* src, Block1* dst);
void BSTHashMapBase_CopyTo_BGSCharacterMorph(Block2* src, Block2* dst);

extern char* pPlayer_2;

struct TESNPC {
    char pad00[0x248];
    HeadRelatedData* pHeadRelatedData;          // +0x248
    char pad250[0x270 - 0x250];
    TESNPC* pFaceNPC;  // +0x270
    char pad278[0x2d0 - 0x278];
    Pointer8* pHeadPartsA;          // +0x2d0
    void* pMorphRegionSliderValuesA;             // +0x2d8
    Block2* pFacialBoneRegionSliderValues;           // +0x2e0
    uint8_t uiNumHeadParts;           // +0x2e8
    uint8_t ucSoundLevel;
    uint8_t uiBodyTintColorR;            // +0x2ea
    uint8_t uiBodyTintColorG;            // +0x2eb
    uint8_t uiBodyTintColorB;            // +0x2ec
    uint8_t uiBodyTintColorA;            // +0x2ed
    char pad2ee[0x2f8 - 0x2ee];
    Block1* pMorphSliderValues;           // +0x2f8
    BSTArray<BGSCharacterTint::Entry*>* pTintingData;  // +0x300
    void CopyHeadData(TESNPC* other, bool setSource);
};

void TESNPC::CopyHeadData(TESNPC* apNPC, bool abSetFaceNPC)
{
    TESNPC_ClearHeadParts(this);

    HeadRelatedData* src = apNPC->pHeadRelatedData;
    if (src && (src->a || src->b || src->c)) {
        if (!pHeadRelatedData)
            pHeadRelatedData = new HeadRelatedData;
        *pHeadRelatedData = *apNPC->pHeadRelatedData;
    } else {
        HeadRelatedData* block = pHeadRelatedData;
        if (block) {
            delete block;
            pHeadRelatedData = 0;
        }
    }

    uiBodyTintColorR = apNPC->uiBodyTintColorR;
    uiBodyTintColorG = apNPC->uiBodyTintColorG;
    uiBodyTintColorB = apNPC->uiBodyTintColorB;
    uiBodyTintColorA = apNPC->uiBodyTintColorA;
    uiNumHeadParts = apNPC->uiNumHeadParts;
    if (uiNumHeadParts) {
        pHeadPartsA = new Pointer8[uiNumHeadParts];
        for (uint32_t i = 0; i < uiNumHeadParts; ++i)
            pHeadPartsA[i] = apNPC->pHeadPartsA[i];
    }

    if (apNPC->pMorphSliderValues) {
        if (!pMorphSliderValues)
            pMorphSliderValues = new Block1;
        BSTHashMapBase_CopyTo_float(apNPC->pMorphSliderValues, pMorphSliderValues);
    } else {
        Block1* block = pMorphSliderValues;
        if (block) {
            delete block;
            pMorphSliderValues = 0;
        }
    }

    if (apNPC->pTintingData) {
        if (!pTintingData)
            pTintingData = new BSTArray<BGSCharacterTint::Entry*>;
        CopyCharacterTints(pTintingData, apNPC->pTintingData);
    } else {
        delete pTintingData;
        pTintingData = 0;
    }

    if (apNPC->pFacialBoneRegionSliderValues) {
        Block2* block = pFacialBoneRegionSliderValues;
        if (!block)
            pFacialBoneRegionSliderValues = new Block2;
        else {
            ListEntry* entry = block->entries;
            if (entry) {
                uint32_t count = block->capacity;
                while (count) {
                    --count;
                    if (entry->next) {
                        BSTScatterTableKernel_NoOpFunctor_Transform(entry, entry->data + 4);
                        entry->next = 0;
                    }
                    ++entry;
                }
            } else {
                block->capacity = 0;
            }
            block->free = block->capacity;
            block->good = block->capacity;
        }
        BSTHashMapBase_CopyTo_BGSCharacterMorph(apNPC->pFacialBoneRegionSliderValues, pFacialBoneRegionSliderValues);
    } else {
        delete pFacialBoneRegionSliderValues;
        pFacialBoneRegionSliderValues = 0;
    }

    if (abSetFaceNPC) {
        char* player = pPlayer_2;
        if (!player || this != *(TESNPC**)(player + 0xe0))
            pFaceNPC = apNPC;
    }
}
}   // namespace ns_TESNPC_CopyHeadData

// @f4 0x1405b52e0  shared/tesforms/character/TESNPC.cpp:6154
namespace ns_TESNPC_AddHeadPart {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];


// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    void Deallocate();

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, const Unknown_Functor& functor, uint32_t count, uint32_t itemSize);

class BGSHeadPart;

// A BSTArray of head parts on the scrap heap.  src: PC_PDB_2019 (BSScrapArray layout)
class Unknown_Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    explicit Unknown_Array(uint32_t count)
    {
        pScrapHeap = nullptr;
        pBuffer = nullptr;
        uiAllocSize = 0;
        BSTArrayBase_ctor(this);
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        BSTArrayBase_InitialReserve(this, functor, count, sizeof(BGSHeadPart*));
    }
    ~Unknown_Array()
    {
        if (pBuffer) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    BGSHeadPart** Data() const { return static_cast<BGSHeadPart**>(pBuffer); }

    void Add(BGSHeadPart* const& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(BGSHeadPart*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            BGSHeadPart** slot = Data() + index;
            if (slot) {
                *slot = item;
            }
        }
    }
};

// A BSTArray of head parts on the heap allocator.  src: PC_PDB_2019 (BSTArray layout)
class Unknown_HeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BGSHeadPart** begin() const
    {
        BGSHeadPart** first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<BGSHeadPart**>(data);
        }
        return first;
    }
    BGSHeadPart** end() const
    {
        BGSHeadPart** last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<BGSHeadPart**>(data) + size;
        }
        return last;
    }
};


// Whether a head part type allows only one part per character.  src: PC_PDB_2019
bool IsSelectedValue(int aiValue);

// A head part.  src: PC_PDB_2019 BGSHeadPart
class BGSHeadPart {
public:
    uint64_t unk000;
    uint64_t SourceFiles_pArray;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t strFullName_StringData_pData;
    uint64_t unk030;
    uint64_t cModel_pData;
    uint64_t pTexturesA;
    uint64_t pMaterialsA;
    uint64_t pAddonsA;
    uint64_t unk058;
    uint64_t pSwapForm;
    uint64_t unk068;
    char cFlags;
    int eType;
    Unknown_HeapArray ExtraParts;
};

// A race.  src: PC_PDB_2019 TESRace
class TESRace {
public:
    bool GetHasDefaultHeadPart(SEX aeSex, BGSHeadPart* apPart);
};

// A non-player character.  src: PC_PDB_2019 TESNPC
class TESNPC {
public:
    bool AddHeadPart(BGSHeadPart* apPart, bool abEnsureUnique, bool abIgnoreIfRaceDefault, bool abAddExtraParts);
    SEX GetSex();
    void ClearHeadParts();
    void CopyHeadPartsFrom(BGSHeadPart* const* apHeadParts, unsigned int auiCount, BGSHeadPart**& arpHeadParts, unsigned int& aruiCount);

    uint64_t unk000;
    uint64_t SourceFiles_pArray;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t ObjectTemplate_ItemA_pBuffer;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t PreviewTransform_pTransform;
    uint64_t SoundTagComponent;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t pDeathItem;
    uint64_t pVoiceType;
    uint64_t pBaseTemplateForm;
    uint64_t ppTemplateFormA;
    uint64_t pLegendChance;
    uint64_t pLegendTemplate;
    uint64_t FactionsA_pBuffer;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t pContainerObjectsA;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t pSpellData;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t AIPackList_listPackages_m_item;
    uint64_t AIPackList_listPackages_m_pkNext;
    uint64_t unk120;
    uint64_t strFullName_StringData_pData;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t pData;
    uint64_t unk148;
    uint64_t pFormSkin;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t pKeywordsA;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t spAttackDataMap_m_pObject;
    uint64_t unk188;
    uint64_t pPerksA;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t pProperties;
    uint64_t unk1b0;
    TESRace* pFormRace;
    uint64_t unk1c0;
    uint64_t pSpectatorOverRidePackList;
    uint64_t pObserveCorpseOverRidePackList;
    uint64_t pGuardWarnOverRidePackList;
    uint64_t pEnterCombatOverRidePackList;
    uint64_t pFollowerCommandPackList;
    uint64_t pElevatorOverRidePackList;
    uint64_t unk1f8;
    uint64_t pForcedType;
    uint64_t unk208;
    uint64_t pTerminal;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t AttachParents_pArray;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t pCl;
    uint64_t pHeadRelatedData;
    uint64_t pGiftFilter;
    uint64_t pCombatStyle;
    uint64_t unk260;
    uint64_t pOriginalRace;
    uint64_t pFaceNPC;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t pCreatureSounds;
    uint64_t ShortName_StringData_pData;
    uint64_t pFarSkin;
    uint64_t pPowerArmorFurn;
    uint64_t pDefOutfit;
    uint64_t pSleepOutfit;
    uint64_t pDefaultPackList;
    uint64_t pCrimeFaction;
    BGSHeadPart** pHeadPartsA;
    void* pMorphRegionSliderValuesA;
    void* pFacialBoneRegionSliderValues;
    unsigned char uiNumHeadParts;
};

// Adds a head part (and, when asked, its extra parts) to the character's head parts.  src: PC_PDB_2019 0x1405b52e0
bool TESNPC::AddHeadPart(BGSHeadPart* apPart, bool abEnsureUnique, bool abIgnoreIfRaceDefault, bool abAddExtraParts)
{
    if (apPart) {
        if (abIgnoreIfRaceDefault) {
            TESRace* pRace = pFormRace;
            if (pRace->GetHasDefaultHeadPart(GetSex(), apPart)) {
                return false;
            }
        }
        if (abAddExtraParts) {
            for (BGSHeadPart** it = apPart->ExtraParts.begin(), **last = apPart->ExtraParts.end(); it != last; ++it) {
                AddHeadPart(*it, true, false, true);
            }
        }
        Unknown_Array temparray(uiNumHeadParts + 1);
        temparray.Add(apPart);
        for (uint32_t i = 0; i < uiNumHeadParts; ++i) {
            if (!abEnsureUnique || !IsSelectedValue(apPart->eType) || pHeadPartsA[i]->eType != apPart->eType) {
                BGSHeadPart* const& item = pHeadPartsA[i];
                Unknown_Functor functor;
                functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
                functor.allocator = &temparray;
                uint32_t index = temparray.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), temparray.uiAllocSize, sizeof(BGSHeadPart*));
                functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
                if (index != (uint32_t)-1) {
                    BGSHeadPart** slot = temparray.Data() + index;
                    if (slot) {
                        *slot = item;
                    }
                }
            }
        }
        ClearHeadParts();
        if (temparray.size) {
            unsigned int count = uiNumHeadParts;
            CopyHeadPartsFrom(temparray.Data(), temparray.size, pHeadPartsA, count);
            uiNumHeadParts = static_cast<unsigned char>(count);
        }
        return true;
    }
    return false;
}
}   // namespace ns_TESNPC_AddHeadPart

// @f4 0x1405b5560  shared/tesforms/character/TESNPC.cpp:6011
namespace ns_TESNPC_RemoveHeadPart {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];


// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    void Deallocate();

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, const Unknown_Functor& functor, uint32_t count, uint32_t itemSize);

class BGSHeadPart;

// A BSTArray of head parts on the scrap heap.  src: PC_PDB_2019 (BSScrapArray layout)
class Unknown_Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    explicit Unknown_Array(uint32_t count)
    {
        pScrapHeap = nullptr;
        pBuffer = nullptr;
        uiAllocSize = 0;
        BSTArrayBase_ctor(this);
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        BSTArrayBase_InitialReserve(this, functor, count, sizeof(BGSHeadPart*));
    }
    ~Unknown_Array()
    {
        if (pBuffer) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    BGSHeadPart** Data() const { return static_cast<BGSHeadPart**>(pBuffer); }

    void Add(BGSHeadPart* const& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(BGSHeadPart*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            BGSHeadPart** slot = Data() + index;
            if (slot) {
                *slot = item;
            }
        }
    }
};

// A BSTArray of head parts on the heap allocator.  src: PC_PDB_2019 (BSTArray layout)
class Unknown_HeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BGSHeadPart** begin() const
    {
        BGSHeadPart** first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<BGSHeadPart**>(data);
        }
        return first;
    }
    BGSHeadPart** end() const
    {
        BGSHeadPart** last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<BGSHeadPart**>(data) + size;
        }
        return last;
    }
};

// A head part.  src: PC_PDB_2019 BGSHeadPart
class BGSHeadPart {
public:
    uint64_t unk000;
    uint64_t SourceFiles_pArray;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t strFullName_StringData_pData;
    uint64_t unk030;
    uint64_t cModel_pData;
    uint64_t pTexturesA;
    uint64_t pMaterialsA;
    uint64_t pAddonsA;
    uint64_t unk058;
    uint64_t pSwapForm;
    uint64_t unk068;
    uint64_t unk070;
    Unknown_HeapArray ExtraParts;
};

// A non-player character.  src: PC_PDB_2019 TESNPC
class TESNPC {
public:
    void RemoveHeadPart(BGSHeadPart* apHeadPart, bool abRemoveExtraParts);
    void ClearHeadParts();
    void CopyHeadPartsFrom(BGSHeadPart* const* apHeadParts, unsigned int auiCount, BGSHeadPart**& arpHeadParts, unsigned int& aruiCount);

    uint64_t unk000;
    uint64_t SourceFiles_pArray;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t ObjectTemplate_ItemA_pBuffer;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t PreviewTransform_pTransform;
    uint64_t SoundTagComponent;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t pDeathItem;
    uint64_t pVoiceType;
    uint64_t pBaseTemplateForm;
    uint64_t ppTemplateFormA;
    uint64_t pLegendChance;
    uint64_t pLegendTemplate;
    uint64_t FactionsA_pBuffer;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t pContainerObjectsA;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t pSpellData;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t AIPackList_listPackages_m_item;
    uint64_t AIPackList_listPackages_m_pkNext;
    uint64_t unk120;
    uint64_t strFullName_StringData_pData;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t pData;
    uint64_t unk148;
    uint64_t pFormSkin;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t pKeywordsA;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t spAttackDataMap_m_pObject;
    uint64_t unk188;
    uint64_t pPerksA;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t pProperties;
    uint64_t unk1b0;
    uint64_t pFormRace;
    uint64_t unk1c0;
    uint64_t pSpectatorOverRidePackList;
    uint64_t pObserveCorpseOverRidePackList;
    uint64_t pGuardWarnOverRidePackList;
    uint64_t pEnterCombatOverRidePackList;
    uint64_t pFollowerCommandPackList;
    uint64_t pElevatorOverRidePackList;
    uint64_t unk1f8;
    uint64_t pForcedType;
    uint64_t unk208;
    uint64_t pTerminal;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t AttachParents_pArray;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t pCl;
    uint64_t pHeadRelatedData;
    uint64_t pGiftFilter;
    uint64_t pCombatStyle;
    uint64_t unk260;
    uint64_t pOriginalRace;
    uint64_t pFaceNPC;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t pCreatureSounds;
    uint64_t ShortName_StringData_pData;
    uint64_t pFarSkin;
    uint64_t pPowerArmorFurn;
    uint64_t pDefOutfit;
    uint64_t pSleepOutfit;
    uint64_t pDefaultPackList;
    uint64_t pCrimeFaction;
    BGSHeadPart** pHeadPartsA;
    void* pMorphRegionSliderValuesA;
    void* pFacialBoneRegionSliderValues;
    unsigned char uiNumHeadParts;
};

// Removes a head part (and, when asked, its extra parts) from the character's head parts.  src: PC_PDB_2019 0x1405b5560
void TESNPC::RemoveHeadPart(BGSHeadPart* apHeadPart, bool abRemoveExtraParts)
{
    if (apHeadPart) {
        if (abRemoveExtraParts) {
            for (BGSHeadPart** it = apHeadPart->ExtraParts.begin(), **last = apHeadPart->ExtraParts.end(); it != last; ++it) {
                RemoveHeadPart(*it, true);
            }
        }
        Unknown_Array temparray(uiNumHeadParts);
        for (uint32_t i = 0; i < uiNumHeadParts; ++i) {
            if (apHeadPart != pHeadPartsA[i]) {
                temparray.Add(pHeadPartsA[i]);
            }
        }
        if (temparray.size != uiNumHeadParts) {
            ClearHeadParts();
            if (temparray.size) {
                unsigned int count = uiNumHeadParts;
                CopyHeadPartsFrom(temparray.Data(), temparray.size, pHeadPartsA, count);
                uiNumHeadParts = static_cast<unsigned char>(count);
            }
        }
    }
}
}   // namespace ns_TESNPC_RemoveHeadPart

// @f4 0x1405b9b30  shared/tesforms/character/TESNPC.cpp:6041
namespace ns_TESNPC_AddUniqueHeadType {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];


// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    void Deallocate();

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase::BSTArrayBase, BSTArrayBase::~BSTArrayBase and BSTArrayBase::InitialReserve.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, const Unknown_Functor& functor, uint32_t count, uint32_t itemSize);

// The engine's memory manager.  src: f4decomp_symbols.json
class MemoryManager {
public:
    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apManager, uint32_t* apState);

public:
    static void GlobalFree(void* apMemory);
};

// The memory manager and its init state.  src: f4decomp_symbols.json
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline void MemoryManager::GlobalFree(void* apMemory)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Instance_cbuffer.Deallocate(apMemory, false);
}

class BGSHeadPart;

namespace BSContainer {
    // What a ForEach functor tells the loop.  src: PC_PDB_2019 BSContainer::ForEachResult
    enum ForEachResult {
        Stop = 0,
        Continue = 1
    };
}

// A BSTArray of head parts on the scrap heap.  src: PC_PDB_2019 (BSScrapArray layout)
class Unknown_Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    Unknown_Array()
    {
        pScrapHeap = nullptr;
        pBuffer = nullptr;
        uiAllocSize = 0;
        BSTArrayBase_ctor(this);
    }
    explicit Unknown_Array(uint32_t count)
    {
        pScrapHeap = nullptr;
        pBuffer = nullptr;
        uiAllocSize = 0;
        BSTArrayBase_ctor(this);
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        BSTArrayBase_InitialReserve(this, functor, count, sizeof(BGSHeadPart*));
    }
    ~Unknown_Array()
    {
        if (pBuffer) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    BGSHeadPart** Data() const { return static_cast<BGSHeadPart**>(pBuffer); }

    void Add(BGSHeadPart* const& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(BGSHeadPart*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            BGSHeadPart** slot = Data() + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    BGSHeadPart** begin() const
    {
        BGSHeadPart** first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = Data();
        }
        return first;
    }
    BGSHeadPart** end() const
    {
        BGSHeadPart** last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = Data() + size;
        }
        return last;
    }

    template <class F>
    void ForEach(const F& functor) const
    {
        for (BGSHeadPart** it = begin(), **last = end(); it != last; ++it) {
            if (functor(*it) != BSContainer::Continue) {
                break;
            }
        }
    }
};

// A BSTArray of head parts on the heap allocator.  src: PC_PDB_2019 (BSTArray layout)
class Unknown_HeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BGSHeadPart** Data() const { return static_cast<BGSHeadPart**>(data); }

    uint32_t GetItemIndex(BGSHeadPart* const& item) const
    {
        uint32_t index = 0xffffffff;
        for (int32_t i = 0; static_cast<uint32_t>(i) < size && index == 0xffffffff; ++i) {
            if (Data()[i] == item) {
                index = i;
            }
        }
        return index;
    }
};

// A head part.  src: PC_PDB_2019 BGSHeadPart
class BGSHeadPart {
public:
    uint64_t unk000;
    uint64_t SourceFiles_pArray;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t strFullName_StringData_pData;
    uint64_t unk030;
    uint64_t cModel_pData;
    uint64_t pTexturesA;
    uint64_t pMaterialsA;
    uint64_t pAddonsA;
    uint64_t unk058;
    uint64_t pSwapForm;
    uint64_t unk068;
    uint8_t cFlags;
    uint32_t eType;
    Unknown_HeapArray ExtraParts;
};

namespace TESNPCHelper {
    // Flattens head parts into one array.  src: PC_PDB_2019 TESNPCHelper::MergeHeadPartsFunctor
    struct MergeHeadPartsFunctor {
        MergeHeadPartsFunctor(Unknown_Array& arHeadPartA, uint32_t& aruiUsedFlags) : pHeadPartA(&arHeadPartA), puiUsedFlags(&aruiUsedFlags) {}

        BSContainer::ForEachResult operator()(BGSHeadPart* apHeadPart) const;

        Unknown_Array* pHeadPartA;
        uint32_t* puiUsedFlags;
    };
}

// A non-player character.  src: PC_PDB_2019 TESNPC
class TESNPC {
public:
    void AddUniqueHeadType(BGSHeadPart* apHeadPart);
    void CopyHeadPartsFrom(BGSHeadPart* const* apHeadParts, unsigned int auiCount, BGSHeadPart**& arpHeadParts, unsigned int& aruiCount);

    // Frees an array of head parts; returns the count left.
    static unsigned int FreeHeadParts(BGSHeadPart**& arpHeadParts, unsigned int auiCount)
    {
        if (arpHeadParts) {
            MemoryManager::GlobalFree(arpHeadParts);
            arpHeadParts = nullptr;
            auiCount = 0;
        }
        return auiCount;
    }

    // Frees the head parts.  src: f4decomp_symbols.json (TESNPC::ClearHeadParts)
    void ClearHeadParts()
    {
        uiNumHeadParts = static_cast<unsigned char>(FreeHeadParts(pHeadPartsA, uiNumHeadParts));
    }

    uint64_t unk000;
    uint64_t SourceFiles_pArray;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t ObjectTemplate_ItemA_pBuffer;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t PreviewTransform_pTransform;
    uint64_t SoundTagComponent;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t pDeathItem;
    uint64_t pVoiceType;
    uint64_t pBaseTemplateForm;
    uint64_t ppTemplateFormA;
    uint64_t pLegendChance;
    uint64_t pLegendTemplate;
    uint64_t FactionsA_pBuffer;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t pContainerObjectsA;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t pSpellData;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t AIPackList_listPackages_m_item;
    uint64_t AIPackList_listPackages_m_pkNext;
    uint64_t unk120;
    uint64_t strFullName_StringData_pData;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t pData;
    uint64_t unk148;
    uint64_t pFormSkin;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t pKeywordsA;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t spAttackDataMap_m_pObject;
    uint64_t unk188;
    uint64_t pPerksA;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t pProperties;
    uint64_t unk1b0;
    uint64_t pFormRace;
    uint64_t unk1c0;
    uint64_t pSpectatorOverRidePackList;
    uint64_t pObserveCorpseOverRidePackList;
    uint64_t pGuardWarnOverRidePackList;
    uint64_t pEnterCombatOverRidePackList;
    uint64_t pFollowerCommandPackList;
    uint64_t pElevatorOverRidePackList;
    uint64_t unk1f8;
    uint64_t pForcedType;
    uint64_t unk208;
    uint64_t pTerminal;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t AttachParents_pArray;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t pCl;
    uint64_t pHeadRelatedData;
    uint64_t pGiftFilter;
    uint64_t pCombatStyle;
    uint64_t unk260;
    uint64_t pOriginalRace;
    uint64_t pFaceNPC;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t pCreatureSounds;
    uint64_t ShortName_StringData_pData;
    uint64_t pFarSkin;
    uint64_t pPowerArmorFurn;
    uint64_t pDefOutfit;
    uint64_t pSleepOutfit;
    uint64_t pDefaultPackList;
    uint64_t pCrimeFaction;
    BGSHeadPart** pHeadPartsA;
    void* pMorphRegionSliderValuesA;
    void* pFacialBoneRegionSliderValues;
    unsigned char uiNumHeadParts;
};

// Adds a head part, replacing the one of the same type and its extra parts, then rebuilds the merged head part list.
// src: PC_PDB_2019 0x1405b9b30
void TESNPC::AddUniqueHeadType(BGSHeadPart* apHeadPart)
{
    BGSHeadPart* existing = nullptr;
    for (uint32_t i = 0; existing == nullptr && i < uiNumHeadParts; ++i) {
        BGSHeadPart* headPart = pHeadPartsA[i];
        if (headPart && apHeadPart->eType == headPart->eType) {
            existing = headPart;
        }
    }

    Unknown_Array temparray(uiNumHeadParts);
    for (uint32_t i = 0; i < uiNumHeadParts; ++i) {
        if (existing) {
            if (existing == pHeadPartsA[i] || existing->ExtraParts.GetItemIndex(pHeadPartsA[i]) != 0xffffffff) {
                continue;
            }
        }
        temparray.Add(pHeadPartsA[i]);
    }
    temparray.Add(apHeadPart);

    uint32_t uiusedFlags = 0;
    Unknown_Array flattenedHeadPartsA;
    temparray.ForEach(TESNPCHelper::MergeHeadPartsFunctor(flattenedHeadPartsA, uiusedFlags));

    ClearHeadParts();
    if (flattenedHeadPartsA.size) {
        unsigned int count = uiNumHeadParts;
        CopyHeadPartsFrom(flattenedHeadPartsA.Data(), flattenedHeadPartsA.size, pHeadPartsA, count);
        uiNumHeadParts = static_cast<unsigned char>(count);
    }
}
}   // namespace ns_TESNPC_AddUniqueHeadType

// @f4 0x1405c0390  shared/tesforms/character/TESNPC.cpp:6258
namespace ns_TESNPC_SetAlternateHeadPartList {
class BGSHeadPart;
class TESNPC {
public:
  static void SetAlternateHeadPartList(const TESNPC *apNPC,
                                       BGSHeadPart **apList, unsigned auiCount);
};
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *);
extern void BSTArrayBase_ctor(BSTArrayBase *);
struct Allocation : BSTArrayHeapAllocator {
  Allocation() { BSTArrayHeapAllocator_ctor(this); }
};
struct Count : BSTArrayBase {
  Count() { BSTArrayBase_ctor(this); }
};
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);

struct HeadParts : Allocation, Count {
  static void *operator new(size_t n) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(reinterpret_cast<char *>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, n, 0, false);
  }
};
struct Entry {
  const TESNPC *key;
  HeadParts *value;
  Entry *next;
};
extern void BSCRC32_GenerateCRC_uint64(unsigned &, unsigned __int64, unsigned);
__declspec(noalias) extern bool BSTScatterTableKernel_SetAt_TESNPC_BSTArray_BGSHeadPart_NoOpPreviousValueFunctor(void *, Entry *, unsigned, const TESNPC *const &,
                          HeadParts *const &, void *);
extern void BSTScatterTableBase_Rehash_TESNPC_BGSHeadPart(void *);
extern void *BSTArray_BGSHeadPart_BSTArrayHeapAllocator_scalar_deleting_dtor(HeadParts *, unsigned);
struct HeadPartTable {
  unsigned allocator, capacity;
  struct Availability {
    unsigned freeCount, freeIndex;
  } availability;
  Entry *sentinel;
  void *context;
  Entry *entries;
  static unsigned Hash(const TESNPC *key) {
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(hash, reinterpret_cast<unsigned __int64>(key), 0);
    return hash;
  }
  bool Get(const TESNPC *key, HeadParts *&value) const {
    unsigned hash = Hash(key);
    Entry *found = 0;
    if (entries) {
      Entry *e = entries + (hash & (capacity - 1));
      if (e && e->next) {
        while (e && e->key != key) {
          e = e->next;
          if (!e)
            break;
          if (e == sentinel) {
            e = 0;
            break;
          }
        }
        found = e;
      }
    }
    bool exists = found != 0;
    if (exists)
      value = found->value;
    return exists;
  }
};
extern HeadPartTable TESNPC_AlternateHeadPartListMap_at_8;
// src: PC_PDB_2019 0x1405c0390
void TESNPC::SetAlternateHeadPartList(const TESNPC *apNPC, BGSHeadPart **apList,
                                      unsigned auiCount) {
  if (!apNPC)
    return;
  const TESNPC *const npc = apNPC;
  HeadPartTable &table = TESNPC_AlternateHeadPartListMap_at_8;
  HeadParts *parray = 0;
  table.Get(npc, parray);
  if (auiCount) {
    if (!parray) {
      parray = new HeadParts;
      HeadParts *value = parray;
      const TESNPC *const &key = apNPC;
      unsigned crc;
      struct NoOpPreviousValueFunctor {
      } previous;
      BSCRC32_GenerateCRC_uint64(crc, reinterpret_cast<size_t>(npc), 0);
      unsigned hash = crc;
      while (!BSTScatterTableKernel_SetAt_TESNPC_BSTArray_BGSHeadPart_NoOpPreviousValueFunctor(&table, table.entries, hash, key, value, &previous))
        BSTScatterTableBase_Rehash_TESNPC_BGSHeadPart(&table);
    } else if (parray->data) {
      parray->Deallocate();
      parray->size = 0;
    }
    for (unsigned i = 0; i < auiCount; ++i, ++apList) {
      struct Functor {
        const void *vtable;
        BSTArrayHeapAllocator *allocator;
      };
      extern char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[], BSTArrayBase_IAllocatorFunctor_vftable[];
      Functor f = {BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, parray};
      unsigned slot = parray->AddUninitialized(
          reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(f),
          parray->capacity, sizeof(*apList));
      f.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
      if (slot != ~0u)
        new (static_cast<BGSHeadPart **>(parray->data) + slot)
            BGSHeadPart *(*apList);
    }
  } else if (parray) {
    unsigned hash = HeadPartTable::Hash(npc);
    if (table.entries) {
      Entry *cursor = table.entries + (hash & (table.capacity - 1));
      if (cursor->next) {
        Entry *previous = 0;
        do {
          if (cursor->key == npc) {
            parray = cursor->value;
            Entry *next = cursor->next;
            if (next == table.sentinel) {
              if (previous)
                previous->next = table.sentinel;
              cursor->next = 0;
            } else {
              cursor->next = 0;
              memcpy_s(cursor, sizeof(*cursor), next, sizeof(*next));
              next->next = 0;
            }
            ++table.availability.freeCount;
            break;
          }
          previous = cursor;
          cursor = cursor->next;
        } while (cursor != table.sentinel);
      }
    }
    if (parray)
      BSTArray_BGSHeadPart_BSTArrayHeapAllocator_scalar_deleting_dtor(parray, 1);
  }
}
}   // namespace ns_TESNPC_SetAlternateHeadPartList

// @f4 0x1405c0fc0  shared/tesforms/character/TESNPC.cpp:5185
namespace ns_TESNPC_GetOrCreateCreatureSounds {
// src: PC_PDB_2019 0x1405c0fc0
// Returns the NPC's creature sounds, creating an empty set (and marking the NPC as having its own) when needed.

class MemoryManager
{
public:
    void* Allocate(size_t aSize, unsigned int auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apManager, unsigned int* apState);

    friend class CreatureSounds;
};

extern MemoryManager MemoryManager_Instance_cbuffer;   // the engine memory manager
extern unsigned int MemoryManager_Instance_uiinitFence;    // its initialisation state

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apAllocator);   // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* apBase);                 // BSTArrayBase's constructor

class CreatureSounds
{
public:
    static void* operator new(size_t aSize)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager::UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(aSize, 0, false);
    }

    CreatureSounds()
    {
        BSTArrayHeapAllocator_ctor(&kSoundsAlloc);
        BSTArrayBase_ctor(&kSoundsBase);
        bInheritedSounds = false;
    }

    BSTArrayHeapAllocator kSoundsAlloc;
    BSTArrayBase kSoundsBase;
    uint32_t pad14;
    bool bInheritedSounds;
};

class TESActorBaseData
{
public:
    void SetFlag(unsigned int auiFlag, bool abSet, bool abChanged);
    bool GetUsesOwnSounds() const { return (iActorBaseFlags >> 8) & 1; }

    void* vtable;
    uint32_t iActorBaseFlags;
};

class TESNPC
{
public:
    CreatureSounds* GetOrCreateCreatureSounds();
    bool HasOwnCreatureSounds() const { return actorData.GetUsesOwnSounds() && pCreatureSounds != 0; }

    uint8_t unk000[0x68];
    TESActorBaseData actorData;
    uint8_t unk078[0x290 - 0x78];
    CreatureSounds* pCreatureSounds;
};

CreatureSounds* TESNPC::GetOrCreateCreatureSounds()
{
    if (!actorData.GetUsesOwnSounds() || !pCreatureSounds)
    {
        actorData.SetFlag(0x100, true, true);
        pCreatureSounds = new CreatureSounds;
    }
    return pCreatureSounds;
}
}   // namespace ns_TESNPC_GetOrCreateCreatureSounds
