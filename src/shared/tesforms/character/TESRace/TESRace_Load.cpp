#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <new>
#include <string.h>
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "TESForm.h"
#include "shared/TESObjectWEAP.h"
#include "SEX.h"

// src: PC_PDB_2019 0x1405febe0, Shared/TESForms/Character/TESRace.cpp (names, layouts, local names).

class ActorValueInfo;
class BGSArtObject;
class BGSBodyPartData;
class BGSColorForm;
class BGSEquipSlot;
class BGSHeadPart;
class BGSMaterialType;
class BGSSoundDescriptorForm;
class BGSTextureSet;
class TESNPC;
class TESQuest;
class TESRace;
struct RACE_DATA
{
    unsigned char storage[0x20];
    unsigned uiFlags;                     // 0x20
    unsigned char storage24[0xdc];
    bool UsesSeparateChargenSkeleton() const { return ((uiFlags >> 1) & 1) != 0; }
};

class BGSKeyword : public TESForm {};

class BSFixedString
{
public:
    BSFixedString() throw();
    BSFixedString(const char* text);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* text);
    BSFixedString& operator=(const BSFixedString& other);
    const void* pData;
};
class BSFixedStringCS
{
public:
    ~BSFixedStringCS();
    const void* pData;
};

class TESFile
{
public:
    ENUM_FORM_ID GetTESForm();
    CHUNK_ID GetTESChunk();
    bool NextChunk();
    bool GetChunkData(void* data, uint32_t size);
    bool GetChunkData(char* data);
    bool GetChunkString(BSFixedString& string);
    template <class T> bool GetChunkDataStructStream(T& data);
    unsigned char storage[0x2b0];
    uint16_t formVersion;                 // 0x2b0
    uint16_t versionControl;
    uint32_t chunkType;
    uint32_t chunkSize;                   // 0x2b8
};
class BGSLocalizedString : public BSFixedStringCS
{
public:
    BGSLocalizedString() throw();
    BGSLocalizedString(const BGSLocalizedString& other);
    void LoadChunk(TESFile& file);
};

namespace BSCRC32 { void GenerateCRC(unsigned& crc, uint64_t value, unsigned start); }
class ActorValue { public: static const ActorValueInfo* RemapActorValueIndex(int index); };

// ---- arrays
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool Empty() const { return size <= 0; }
    T& Back() { return static_cast<T*>(this->data)[size - 1]; }
    unsigned QSize() const { return size; }
    T& operator[](unsigned index) { T* const items = static_cast<T*>(this->data); return items[index]; }
    unsigned Add(const T& item)
    {
        const unsigned index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        if (index != 0xffffffff)
            new (static_cast<T*>(this->data) + index) T(item);
        return index;
    }
    template <class U> unsigned Add(U item);
    bool SetAllocSize(unsigned count);
};
template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    explicit BSScrapArray(unsigned reserve) { InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), reserve, sizeof(T)); }
    ~BSScrapArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
    unsigned QSize() const { return size; }
    const T& operator[](unsigned index) const { return static_cast<const T*>(data)[index]; }
    void Add(const T& item)
    {
        const unsigned index = AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), capacity, sizeof(T));
        new (static_cast<T*>(data) + index) T(item);
    }
};

// ---- animation sub-graphs
struct BSTObjectArenaScrapAlloc
{
    void* Allocate(unsigned size) const;
    ScrapHeap* pHeap;
};
template <class T, class Allocator, int Count> class BSTObjectArena : public Allocator
{
public:
    ~BSTObjectArena();
    struct Page
    {
        T* Begin() { return reinterpret_cast<T*>(items); }
        T* End() { return reinterpret_cast<T*>(&pNext); }
        unsigned char items[Count * sizeof(T)];
        Page* pNext;
    };
    __forceinline Page* NewPage()
    {
        Page* page = pFreePages;
        if (page)
            pFreePages = page->pNext;
        else
            page = static_cast<Page*>(this->Allocate(sizeof(Page)));
        if (page) {
            page->pNext = nullptr;
            *ppTail = page;
            ppTail = &page->pNext;
        }
        return page;
    }
    template <class U> __forceinline void Push(U value)
    {
        if (!pLastPage || pEnd == pLastPage->End()) {
            Page* const page = NewPage();
            pLastPage = page;
            pEnd = page->Begin();
            if (!pBegin)
                pBegin = pEnd;
        }
        ++uiSize;
        new (pEnd++) T(value);
    }
    Page* pFirstPage;
    Page** ppTail;
    Page* pLastPage;
    Page* pFreePages;
    T* pEnd;
    T* pBegin;
    unsigned uiSize;
};
typedef BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> PathArena;

class BGSAnimationSubGraphDataSingleton
{
public:
    enum Role {};
    bool AddSubGraphData(unsigned race, unsigned owner, const Role& role, const BSScrapArray<const BGSKeyword*>& actorKeywords, const BSScrapArray<const BGSKeyword*>& targetKeywords, bool flag, const BSFixedString& name, const PathArena& paths);
    bool AddMatchedRace(unsigned race, unsigned matched);
    void ClearSubGraphData(unsigned race);
};
extern "C" BGSAnimationSubGraphDataSingleton* BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton;

namespace {
    struct LoadedSubGraphData
    {
        LoadedSubGraphData() throw();
        void Clear();
        BSScrapArray<const BGSKeyword*> actorKeywordA;
        BSScrapArray<const BGSKeyword*> targetKeywordA;
        BSFixedString cname;
        PathArena paths;
    };
}
// Replaces the form IDs of the keywords with the forms.
struct KeywordInitFunc
{
    explicit KeywordInitFunc(TESRace* race) : pRace(race) {}
    void TESRace_lambda_25fa3dc7_operator_call(const BSScrapArray<const BGSKeyword*>& ids, BSScrapArray<const BGSKeyword*>& keywords) const;
    TESRace* pRace;
};

// ---- maps from a name to a pointer
struct NoOpPreviousValue {};
inline unsigned HashKey(const BSFixedString& key)
{
    unsigned hash;
    BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key.pData), 0);
    return hash;
}
template <class T> class ScatterTable
{
public:
    struct Entry
    {
        Entry(const BSFixedString& entryKey, const T& entryValue, Entry* next) : key(entryKey), value(entryValue), pNext(next) {}
        BSFixedString key;
        T value;
        Entry* pNext;
    };
    explicit ScatterTable(const void* end) : uiCapacity(0), uiFree(0), uiLastFree(0), pEnd(static_cast<Entry*>(const_cast<void*>(end))), pEntries(nullptr) {}
    // Uses a free home slot, the key's own entry or a chained entry; false when the table is full.
    __forceinline bool Insert(Entry* entries, unsigned hash, const BSFixedString& key, const T& value)
    {
        if (!entries)
            return false;
        Entry* const home = entries + (hash & (uiCapacity - 1));
        if (!home->pNext) {
            new (home) Entry(key, value, pEnd);
            --uiFree;
            return true;
        }
        for (Entry* entry = home; entry != pEnd; entry = entry->pNext) {
            if (entry->key.pData == key.pData) {
                entry->value = value;
                return true;
            }
        }
        Entry* const spare = GetNewEntry(*this, entries);
        if (!spare)
            return false;
        Entry* previous = entries + (HashKey(home->key) & (uiCapacity - 1));
        if (previous == home) {
            new (spare) Entry(key, value, home->pNext);
            home->pNext = spare;
        } else {
            while (previous->pNext != home)
                previous = previous->pNext;
            memcpy_s(spare, sizeof(Entry), home, sizeof(Entry));
            previous->pNext = spare;
            new (home) Entry(key, value, pEnd);
        }
        return true;
    }
    __forceinline void SetAt(const BSFixedString& key, const T& value)
    {
        NoOpPreviousValue previousValue;
        const unsigned hash = HashKey(key);
        while (!InsertEntry(*this, pEntries, hash, key, value, previousValue))
            Rehash(*this);
    }
    unsigned pad0;
    unsigned uiCapacity;
    unsigned uiFree;
    unsigned uiLastFree;
    Entry* pEnd;
    void* pad18;
    Entry* pEntries;
};
namespace BGSCharacterMorph {
    struct BoneBaseScales { float fScales[9]; };
    struct BONE_MODIFIER_MIN_MAX
    {
        BONE_MODIFIER_MIN_MAX() : uiMin(0), uiMax(0) {}
        uint64_t uiMin, uiMax;
    };
    struct Preset
    {
        explicit Preset(unsigned index) { pTexture = nullptr; uiIndex = index; bPlayable = true; }
        BGSLocalizedString name;
        BSFixedString cmorph;
        BGSTextureSet* pTexture;
        bool bPlayable;
        unsigned uiIndex;
    };
    struct Group
    {
        BSFixedString cname;
        BSTArray<Preset, BSTArrayHeapAllocator> PresetsA;
        BSTArray<unsigned, BSTArrayHeapAllocator> SliderIDsA;
        uint16_t usSlot;
    };
    struct Slider { BSFixedString cmorphs[2]; };
    class FacialBoneRegion
    {
    public:
        unsigned char storage[0x28];
        BGSLocalizedString name;
    };
}
typedef ScatterTable<BGSCharacterMorph::BoneBaseScales*> ScalesTable;
typedef ScatterTable<BGSCharacterMorph::BONE_MODIFIER_MIN_MAX*> MinMaxTable;
extern "C" const unsigned BSTScatterTableKernel_deadbeef_BoneBaseScales;       // the end marker of the scales map
extern "C" const unsigned BSTScatterTableKernel_deadbeef_BONE_MODIFIER_MIN_MAX;       // the end marker of the min/max map
extern "C" ScalesTable::Entry* BSTScatterTableKernel_GetNewEntry_BoneBaseScales(ScalesTable*, ScalesTable::Entry*);
extern "C" MinMaxTable::Entry* BSTScatterTableKernel_GetNewEntry_BONE_MODIFIER_MIN_MAX(MinMaxTable*, MinMaxTable::Entry*);
inline ScalesTable::Entry* GetNewEntry(ScalesTable& table, ScalesTable::Entry* entries) { return BSTScatterTableKernel_GetNewEntry_BoneBaseScales(&table, entries); }
inline MinMaxTable::Entry* GetNewEntry(MinMaxTable& table, MinMaxTable::Entry* entries) { return BSTScatterTableKernel_GetNewEntry_BONE_MODIFIER_MIN_MAX(&table, entries); }
extern "C" bool BSTScatterTableKernel_SetAt_BSFixedString_BGSCharacterMorph_BoneBaseScales_NoOpPreviousValueFunctor(ScalesTable* table, ScalesTable::Entry* entries, unsigned hash, const BSFixedString& key, BGSCharacterMorph::BoneBaseScales* const& value, NoOpPreviousValue&) { return table->Insert(entries, hash, key, value); }
extern "C" bool BSTScatterTableKernel_SetAt_TESRace(MinMaxTable* table, MinMaxTable::Entry* entries, unsigned hash, const BSFixedString& key, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX* const& value, NoOpPreviousValue&) { return table->Insert(entries, hash, key, value); }
extern "C" void BSTScatterTableBase_Rehash_BoneBaseScales(ScalesTable*);
extern "C" void BSTScatterTableBase_Rehash_BONE_MODIFIER_MIN_MAX(MinMaxTable*);
inline bool InsertEntry(ScalesTable& table, ScalesTable::Entry* entries, unsigned hash, const BSFixedString& key, BGSCharacterMorph::BoneBaseScales* const& value, NoOpPreviousValue& previous) { return BSTScatterTableKernel_SetAt_BSFixedString_BGSCharacterMorph_BoneBaseScales_NoOpPreviousValueFunctor(&table, entries, hash, key, value, previous); }
inline bool InsertEntry(MinMaxTable& table, MinMaxTable::Entry* entries, unsigned hash, const BSFixedString& key, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX* const& value, NoOpPreviousValue& previous) { return BSTScatterTableKernel_SetAt_TESRace(&table, entries, hash, key, value, previous); }
inline void Rehash(ScalesTable& table) { BSTScatterTableBase_Rehash_BoneBaseScales(&table); }
inline void Rehash(MinMaxTable& table) { BSTScatterTableBase_Rehash_BONE_MODIFIER_MIN_MAX(&table); }
struct MapHeader { uint64_t unused; };
class ScalesMap : public MapHeader, public ScalesTable { public: ScalesMap() : ScalesTable(&BSTScatterTableKernel_deadbeef_BoneBaseScales) {} };
class MinMaxMap : public MapHeader, public MinMaxTable { public: MinMaxMap() : MinMaxTable(&BSTScatterTableKernel_deadbeef_BONE_MODIFIER_MIN_MAX) {} };

// ---- form components
class TESFullName { public: static void LoadFullNameChunk(TESFullName* name, TESFile* file); void* storage[2]; };
class TESDescription { public: static void LoadDescriptionData(TESDescription* description, TESFile* file); void* storage[3]; };
class BGSKeywordForm { public: void Load(TESFile* file); void* storage[4]; };
class BGSAttackDataForm { public: void Load(TESForm* form, TESFile* file); void* storage[2]; };
class BGSPropertySheet { public: static void Load(BGSPropertySheet* sheet, TESFile* file); void* storage[2]; };
class BGSAttachParentArray { public: void Load(TESFile* file, TESForm* form); void* storage[3]; };
class TESTexture { public: static void LoadTextureChunk(TESTexture* texture, TESFile* file); void* storage[2]; };
class TESSpellList
{
public:
    bool AddSpell(TESForm* spell);
    void Allocate(unsigned count) { AllocateNewSpellList(count); }
protected:
    void AllocateNewSpellList(unsigned count);
    void* storage[2];
};
class TESModel : public BaseFormComponent
{
public:
    static void LoadModelChunk(TESModel* model, TESFile* file);
    virtual const char* GetModel() const;
    virtual void SetModel(const char* path);
    unsigned char storage[0x28];
};
class BGSVoiceType { public: static BGSVoiceType* QDefaultVoiceType(SEX sex); };
namespace BGSMod { namespace Template { class Items { public: void Load(TESFile* file); }; } }
namespace BGSCharacterTint { namespace Template { class Group { public: void Load(TESFile* file, TESForm* form); }; } }
class TESNPC { public: static void GetChargenModelName(char* buffer, unsigned size, const char* model, bool female); };
namespace Movement {
    struct Speed { Speed() : fValue(0.0f) {} float fValue; };
    struct MaxSpeeds
    {
        MaxSpeeds() { memset(this, 0, sizeof(*this)); }
        Speed speeds[28];
    };
}
class BGSMovementType { public: static void LoadMaxSpeeds(TESFile* file, Movement::MaxSpeeds& speeds); };
struct EquipSlotData { BGSEquipSlot* pSlot; BSFixedString cnode; };

class TESRace : public TESForm
{
public:
    virtual bool Load(TESFile* apFile);

    void SetDefaultVoiceType(SEX sex, BGSVoiceType* voice);
    bool AddDefaultHeadPartSimple(SEX sex, BGSHeadPart* part);
    void AddAvailableHairColor(SEX sex, BGSColorForm* color);
    void AddPresetNPC(SEX sex, TESNPC* npc);
    void SetDefaultHairColor(SEX sex, BGSColorForm* color);
    void SetDefaultFaceDetailsTextureSet(SEX sex, BGSTextureSet* textures);
    void AddFaceDetailsTextureSet(SEX sex, BGSTextureSet* textures);
    BGSCharacterTint::Template::Group* AddTintGroup(SEX sex, const char* name);
    BGSCharacterMorph::Slider& CreateMorphSlider(unsigned id);
    BGSCharacterMorph::Group* GetMorphGroup(SEX sex, const BSFixedString& name, bool create);
    BGSCharacterMorph::FacialBoneRegion* CreateFacialBoneRegion(SEX sex, unsigned id);
    BGSCharacterMorph::FacialBoneRegion* GetFacialBoneRegion(unsigned id) const;
    void SetWrinkleMapPath(SEX sex, const char* path);
    void SetChatterMaxValue(float value);
    void SetChatterMinValue(float value);
    void SetNeckFatAdjustmentScales(SEX sex, const NiPoint3& scales);

    __forceinline void AddEquipSlot(BGSEquipSlot* slot)
    {
        BSTArray<EquipSlotData, BSTArrayHeapAllocator>& slots = EquipSlotArray;
        unsigned found = 0xffffffff;
        for (unsigned i = 0; i < slots.QSize() && found == 0xffffffff; ++i) {
            if (slots[i].pSlot == slot)
                found = i;
        }
        if (found == 0xffffffff)
            slots.Add<BGSEquipSlot*>(slot);
    }

    struct MOVEMENT_SPEED_OVERRIDE
    {
        BGSMovementType* pMovementType;
        Movement::MaxSpeeds speeds;
    };
    struct FaceRelatedData
    {
        FaceRelatedData() throw();
        unsigned char storage[0x68];
    };
    struct BodyMorphData
    {
        ScalesMap Scales;
        MinMaxMap MinMax;
    };

    TESFullName FullName;                 // 0x020
    TESDescription Description;           // 0x030
    TESSpellList Spells;                  // 0x048
    void* pSkinVtable;                    // 0x058
    TESForm* pFormSkin;                   // 0x060
    void* pBipedVtable;                   // 0x068
    uint32_t uiBipedObjectSlots;          // 0x070
    uint32_t uiBipedObjectData;
    BGSKeywordForm Keywords;              // 0x078
    BGSAttackDataForm AttackData;         // 0x098
    BGSPropertySheet Properties;          // 0x0a8
    void* pPreloadableVtable;             // 0x0b8
    TESModel pSkeletonModel[2];           // 0x0c0
    TESModel pSkeletonChargenModel[2];    // 0x120
    RACE_DATA Data;                       // 0x180
    float fClampFaceGeoValue;             // 0x280
    float fClampFaceGeoValue2;            // 0x284
    TESModel pBodyTextureModels[2];       // 0x288
    TESModel pBehaviorGraph[2];           // 0x2e8
    void* pRootBehaviorGraphName[2];      // 0x348
    void* pBehaviorGraphProjectName[2];   // 0x358
    BGSVoiceType* pDefaultVoiceType[2];   // 0x368
    BGSBodyPartData* pBodyPartData;       // 0x378
    void* pSoundTagComponent;             // 0x380
    BGSAttachParentArray AttachParents;   // 0x388
    void* cFormEditorID;                  // 0x3a0
    BGSMaterialType* pBloodImpactMaterial;      // 0x3a8
    BGSArtObject* pDismemberBlood;        // 0x3b0
    BGSTextureSet* pMeatCapTextureSet;    // 0x3b8
    BGSTextureSet* pMeatCollarTextureSet; // 0x3c0
    BGSSoundDescriptorForm* pCorpseOpenSound;   // 0x3c8
    BGSSoundDescriptorForm* pCorpseCloseSound;  // 0x3d0
    BSFixedString cBipedObjectNameA[32];  // 0x3d8
    const ActorValueInfo* pBipedObjectConditionA[32];   // 0x4d8
    BSTArray<EquipSlotData, BSTArrayHeapAllocator> EquipSlotArray;    // 0x5d8
    uint32_t uiValidEquipTypes;           // 0x5f0
    TESObjectWEAP* pUnarmedWeapon;        // 0x5f8
    TESRace* pMorphRace;                  // 0x600
    TESRace* pArmorParentRace;            // 0x608
    TESQuest* pDialogueQuest;             // 0x610
    BSTArray<MOVEMENT_SPEED_OVERRIDE, BSTArrayHeapAllocator> SpeedOverrideA;    // 0x618
    BSTArray<BSFixedString, BSTArrayHeapAllocator> pPhonemeTargetsA;  // 0x630
    void* MorphSliders[6];                // 0x648
    BGSMovementType* pBaseMoveTypesA[4];  // 0x678
    FaceRelatedData* pFaceRelatedData[2]; // 0x698
    BodyMorphData* pBodyMorphData[2];     // 0x6a8
    TESTexture HairColorLookupTexture;    // 0x6b8
    TESTexture HairColorLookupTextureExt; // 0x6c8
};

// Tags the allocations of one scope with a memory context.
extern "C" __declspec(thread) unsigned etMemContextS;
class MemoryContextScope
{
public:
    explicit MemoryContextScope(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }
private:
    unsigned previous;
};

// Until the forms are linked, a form pointer holds the form ID.
template <class T> inline T* AsPointer(unsigned formID) { return reinterpret_cast<T*>(static_cast<uintptr_t>(formID)); }
struct FormIndex { FormIndex() : uiID(0) {} unsigned uiID; };
struct SexPair { unsigned uiMale, uiFemale; };
struct FACE_DETAILS_FILE
{
    FACE_DETAILS_FILE() : uiUnused(0), uiTextureSet(0), uiSex(0) {}
    unsigned uiUnused, uiTextureSet, uiSex;
};
extern "C" void BSTArray_BGSCharacterMorph_Preset_BSTArrayHeapAllocator_SetAllocSize(BSTArray<BGSCharacterMorph::Preset, BSTArrayHeapAllocator>*, unsigned);   // SetAllocSize
extern "C" void TESForm_LoadVMData(const TESForm*, TESFile*);     // TESForm::LoadVMData
extern "C" void TESForm_LoadSoundTagComponent(TESForm*, TESFile*);           // TESForm::LoadSoundTagComponent
extern "C" void TESForm_LoadForm(TESForm*, TESFile*);           // TESForm::LoadForm
extern "C" void TESForm_AddCompileIndex(unsigned&, TESFile*);          // TESForm::AddCompileIndex

extern "C" TESForm* TESForm_GetFormByNumericID(unsigned);                 // TESForm::GetFormByNumericID
extern "C" TESFile* TESForm_GetFile(const TESForm*, int);      // TESForm::GetFile

void KeywordInitFunc::TESRace_lambda_25fa3dc7_operator_call(const BSScrapArray<const BGSKeyword*>& ids, BSScrapArray<const BGSKeyword*>& keywords) const
{
    for (unsigned i = 0; i < ids.QSize(); ++i) {
        const BGSKeyword* pkeyword = ids[i];
        unsigned uitmpID = static_cast<unsigned>(reinterpret_cast<uintptr_t>(pkeyword));
        if (uitmpID && pRace) {
            TESForm_AddCompileIndex(uitmpID, TESForm_GetFile(pRace, -1));
            pkeyword = dynamic_cast<BGSKeyword*>(TESForm_GetFormByNumericID(uitmpID));
            if (!pkeyword)
                continue;
        }
        keywords.Add(pkeyword);
    }
}

bool TESRace::Load(TESFile* apFile)
{
    LoadedSubGraphData CurrentAnimationSubGraphData;
    BGSCharacterMorph::Group* pgroup = nullptr;
    BGSCharacterMorph::Slider* pslider = nullptr;
    unsigned ipreset = 0xffffffff;
    BGSCharacterMorph::FacialBoneRegion* pregion = nullptr;
    CurrentAnimationSubGraphData.Clear();
    SEX esex = SEX_MALE;
    unsigned ipart = 0;
    bool bheadData = false;
    bool bbodyData = false;
    int ibipedName = 0;
    unsigned currentBoneScaleSex = 0;
    BSFixedString currentBoneScaleBone;
    bool bscales = false;
    bool bminMax = false;
    char stringBuf[0x104];

    if (apFile->GetTESForm() != 0x11)
        return false;

    TESForm_LoadForm(this, apFile);
    unsigned uigraphRace = iFormID;
    for (unsigned chunk = apFile->GetTESChunk(); chunk; chunk = apFile->GetTESChunk()) {
        switch (static_cast<int>(chunk)) {
        case '2DOB':
            apFile->GetChunkData(&uiBipedObjectSlots, sizeof(uiBipedObjectSlots));
            break;
        case '1MSM':
            if (pslider) {
                char cmsm[0x104];
                memset(cmsm, 0, sizeof(cmsm));
                apFile->GetChunkData(cmsm, sizeof(cmsm));
                pslider->cmorphs[1] = cmsm;
            }
            break;
        case '1MAN':
            bheadData = false;
            bbodyData = true;
            break;
        case '0MSM':
            if (pslider) {
                char cmsm[0x104];
                memset(cmsm, 0, sizeof(cmsm));
                apFile->GetChunkData(cmsm, sizeof(cmsm));
                pslider->cmorphs[0] = cmsm;
            }
            break;
        case '0MAN':
            bheadData = true;
            bbodyData = false;
            break;
        case '2MAN':
            if (apFile->chunkSize) {
                unsigned uiid = 0;
                apFile->GetChunkData(&uiid, sizeof(uiid));
                pMeatCollarTextureSet = AsPointer<BGSTextureSet>(uiid);
            }
            break;
        case '8MAN': {
            unsigned iid;
            apFile->GetChunkData(&iid, sizeof(iid));
            pMorphRace = AsPointer<TESRace>(iid);
            break;
        }
        case '7MAN': {
            unsigned iid;
            apFile->GetChunkData(&iid, sizeof(iid));
            pDismemberBlood = AsPointer<BGSArtObject>(iid);
            break;
        }
        case '4MAN': {
            unsigned iid;
            apFile->GetChunkData(&iid, sizeof(iid));
            pBloodImpactMaterial = AsPointer<BGSMaterialType>(iid);
            break;
        }
        case '3MAN':
            bheadData = false;
            bbodyData = false;
            break;
        case '6MAN':
            bheadData = false;
            bbodyData = false;
            break;
        case 'ATAD':
            apFile->GetChunkDataStructStream(Data);
            break;
        case 'CSED':
            TESDescription::LoadDescriptionData(&Description, apFile);
            break;
        case 'CPPM':
            if (pgroup) {
                unsigned uicount = 0;
                apFile->GetChunkData(&uicount, sizeof(uicount));
                BSTArray_BGSCharacterMorph_Preset_BSTArrayHeapAllocator_SetAllocSize(&pgroup->PresetsA, uicount);
            }
            break;
        case 'CPBR':
            if (apFile->formVersion < 0x4e) {
                FormIndex iconditionIndexes[32];
                apFile->GetChunkData(iconditionIndexes, sizeof(iconditionIndexes));
                for (unsigned i = 0; i < 32; ++i) {
                    const ActorValueInfo* const info = ActorValue::RemapActorValueIndex(iconditionIndexes[i].uiID);
                    pBipedObjectConditionA[i] = info ? AsPointer<ActorValueInfo>(reinterpret_cast<const TESForm*>(info)->iFormID) : nullptr;
                }
            } else {
                FormIndex uiConditionIDs[32];
                apFile->GetChunkData(uiConditionIDs, sizeof(uiConditionIDs));
                for (unsigned i = 0; i < 32; ++i)
                    pBipedObjectConditionA[i] = AsPointer<ActorValueInfo>(uiConditionIDs[i].uiID);
            }
            break;
        case 'CARS': {
            unsigned iid;
            apFile->GetChunkData(&iid, sizeof(iid));
            TESForm_AddCompileIndex(iid, apFile);
            BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton->ClearSubGraphData(iFormID);
            uigraphRace = iFormID;
            BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton->AddMatchedRace(uigraphRace, iid);
            break;
        }
        case 'BMSB':
            apFile->GetChunkData(stringBuf, sizeof(stringBuf));
            currentBoneScaleBone = stringBuf;
            break;
        case 'DAEH':
            if (bheadData) {
                unsigned uiid = 0;
                apFile->GetChunkData(&uiid, sizeof(uiid));
                AddDefaultHeadPartSimple(esex, AsPointer<BGSHeadPart>(uiid));
            }
            break;
        case 'DIDE': {
            MemoryContextScope scope(0x62);
            MemoryManager::AutoScrapBuffer buffer(apFile->chunkSize, 8);
            char* const pname = static_cast<char*>(buffer.pPtr);
            apFile->GetChunkData(pname, apFile->chunkSize);
            SetFormEditorID(pname);
            break;
        }
        case 'DDAS': {
            unsigned iid;
            apFile->GetChunkData(&iid, sizeof(iid));
            TESForm_AddCompileIndex(iid, apFile);
            BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton->ClearSubGraphData(iFormID);
            uigraphRace = iid;
            BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton->AddMatchedRace(iFormID, uigraphRace);
            break;
        }
        case 'DAMV':
            TESForm_LoadVMData(this, apFile);
            break;
        case 'DISM': {
            unsigned uiid = 0;
            apFile->GetChunkData(&uiid, sizeof(uiid));
            pslider = &CreateMorphSlider(uiid);
            break;
        }
        case 'EMAN': {
            char cname[0x104];
            apFile->GetChunkData(cname, 0x103);
            if (cname[0])
                cBipedObjectNameA[ibipedName] = cname;
            ++ibipedName;
            break;
        }
        case 'DNBO':
            LoadObjectBound(apFile);
            break;
        case 'DKTS': {
            unsigned uiid = 0;
            apFile->GetChunkData(&uiid, sizeof(uiid));
            CurrentAnimationSubGraphData.targetKeywordA.Add(AsPointer<BGSKeyword>(uiid));
            break;
        }
        case 'DKAS': {
            unsigned uiid = 0;
            apFile->GetChunkData(&uiid, sizeof(uiid));
            CurrentAnimationSubGraphData.actorKeywordA.Add(AsPointer<BGSKeyword>(uiid));
            break;
        }
        case 'FPPM':
            if (pgroup && ipreset < 0xffffffff)
                apFile->GetChunkData(&pgroup->PresetsA[ipreset].bPlayable, sizeof(bool));
            break;
        case 'FLCH': {
            SexPair ptempint;
            apFile->GetChunkData(&ptempint, sizeof(ptempint));
            SetDefaultHairColor(SEX_MALE, AsPointer<BGSColorForm>(ptempint.uiMale));
            SetDefaultHairColor(SEX_FEMALE, AsPointer<BGSColorForm>(ptempint.uiFemale));
            break;
        }
        case 'FCHA': {
            unsigned uiid = 0;
            apFile->GetChunkData(&uiid, sizeof(uiid));
            AddAvailableHairColor(SEX_FEMALE, AsPointer<BGSColorForm>(uiid));
            break;
        }
        case 'FARS': {
            unsigned uiroleAndFlags;
            apFile->GetChunkData(&uiroleAndFlags, sizeof(uiroleAndFlags));
            const BGSAnimationSubGraphDataSingleton::Role erole = static_cast<BGSAnimationSubGraphDataSingleton::Role>(static_cast<uint16_t>(uiroleAndFlags));
            const bool bfirstPerson = (uiroleAndFlags & 0x10000) > 0;
            BSScrapArray<const BGSKeyword*> actorKeywordA(CurrentAnimationSubGraphData.actorKeywordA.QSize());
            BSScrapArray<const BGSKeyword*> targetKeywordA(CurrentAnimationSubGraphData.targetKeywordA.QSize());
            const KeywordInitFunc keywordInitFunc(this);
            keywordInitFunc.TESRace_lambda_25fa3dc7_operator_call(CurrentAnimationSubGraphData.actorKeywordA, actorKeywordA);
            keywordInitFunc.TESRace_lambda_25fa3dc7_operator_call(CurrentAnimationSubGraphData.targetKeywordA, targetKeywordA);
            BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton->AddSubGraphData(uigraphRace, iFormID, erole, actorKeywordA, targetKeywordA, bfirstPerson, CurrentAnimationSubGraphData.cname, CurrentAnimationSubGraphData.paths);
            CurrentAnimationSubGraphData.Clear();
            break;
        }
        case 'FRPR': {
            unsigned uiid = 0;
            apFile->GetChunkData(&uiid, sizeof(uiid));
            AddPresetNPC(SEX_FEMALE, AsPointer<TESNPC>(uiid));
            break;
        }
        case 'ISLM':
            break;
        case 'IRMF': {
            unsigned uiid = 0;
            apFile->GetChunkData(&uiid, sizeof(uiid));
            pregion = GetFacialBoneRegion(uiid);
            if (!pregion)
                pregion = CreateFacialBoneRegion(esex, uiid);
            break;
        }
        case 'IPPM':
            if (pgroup) {
                unsigned iid;
                apFile->GetChunkData(&iid, sizeof(iid));
                const BGSCharacterMorph::Preset preset(iid);
                ipreset = pgroup->PresetsA.Add(preset);
            }
            break;
        case 'FTFD': {
            unsigned uiid = 0;
            apFile->GetChunkData(&uiid, sizeof(uiid));
            SetDefaultFaceDetailsTextureSet(SEX_FEMALE, AsPointer<BGSTextureSet>(uiid));
            break;
        }
        case 'FSTF': {
            unsigned uiid = 0;
            apFile->GetChunkData(&uiid, sizeof(uiid));
            AddFaceDetailsTextureSet(SEX_FEMALE, AsPointer<BGSTextureSet>(uiid));
            break;
        }
        case 'ITSQ': {
            unsigned uiid = 0;
            apFile->GetChunkData(&uiid, sizeof(uiid));
            pDialogueQuest = AsPointer<TESQuest>(uiid);
            break;
        }
        case 'ETBO': case 'LMBO': case 'TLBO':
            if (BGSMod::Template::Items* const items = GetObjectTemplate())
                items->Load(apFile);
            break;
        case 'LLUF':
            TESFullName::LoadFullNameChunk(&FullName, apFile);
            break;
        case 'KPPM':
            if (pgroup)
                apFile->GetChunkData(&pgroup->usSlot, sizeof(pgroup->usSlot));
            break;
        case 'KCTV':
            if (apFile->chunkSize == 4) {
                SetDefaultVoiceType(SEX_MALE, BGSVoiceType::QDefaultVoiceType(SEX_MALE));
                SetDefaultVoiceType(SEX_FEMALE, BGSVoiceType::QDefaultVoiceType(SEX_FEMALE));
            } else if (apFile->chunkSize == 8) {
                SexPair ptempint;
                apFile->GetChunkData(&ptempint, apFile->chunkSize);
                SetDefaultVoiceType(SEX_MALE, AsPointer<BGSVoiceType>(ptempint.uiMale));
                SetDefaultVoiceType(SEX_FEMALE, AsPointer<BGSVoiceType>(ptempint.uiFemale));
            }
            break;
        case 'MANA': {
            MemoryManager::AutoScrapBuffer buffer(apFile->chunkSize, 8);
            char* const ppath = static_cast<char*>(buffer.pPtr);
            apFile->GetChunkData(ppath);
            pSkeletonModel[esex].SetModel(ppath);
            if (Data.UsesSeparateChargenSkeleton() && strlen(ppath) > 4) {
                char cchargenBuf[0x104];
                TESNPC::GetChargenModelName(cchargenBuf, sizeof(cchargenBuf), ppath, esex == SEX_FEMALE);
                pSkeletonChargenModel[esex].SetModel(cchargenBuf);
            }
            break;
        }
        case 'MANW': {
            unsigned uiid = 0;
            apFile->GetChunkData(&uiid, sizeof(uiid));
            pFormSkin = AsPointer<TESForm>(uiid);
            break;
        }
        case 'MANG': {
            unsigned iid;
            apFile->GetChunkData(&iid, sizeof(iid));
            pBodyPartData = AsPointer<BGSBodyPartData>(iid);
            break;
        }
        case 'MANP':
            apFile->GetChunkData(&fClampFaceGeoValue, sizeof(fClampFaceGeoValue));
            break;
        case 'MANU':
            apFile->GetChunkData(&fClampFaceGeoValue2, sizeof(fClampFaceGeoValue2));
            break;
        case 'MANI': {
            SexPair ptempint;
            apFile->GetChunkData(&ptempint, sizeof(ptempint));
            AddDefaultHeadPartSimple(SEX_MALE, AsPointer<BGSHeadPart>(ptempint.uiMale));
            AddDefaultHeadPartSimple(SEX_FEMALE, AsPointer<BGSHeadPart>(ptempint.uiFemale));
            break;
        }
        case 'MANJ': {
            SexPair ptempint;
            apFile->GetChunkData(&ptempint, sizeof(ptempint));
            AddDefaultHeadPartSimple(SEX_MALE, AsPointer<BGSHeadPart>(ptempint.uiMale));
            AddDefaultHeadPartSimple(SEX_FEMALE, AsPointer<BGSHeadPart>(ptempint.uiFemale));
            break;
        }
        case 'MANF':
            esex = SEX_FEMALE;
            break;
        case 'MANM':
            esex = SEX_MALE;
            break;
        case 'MANO': {
            unsigned uiid = 0;
            apFile->GetChunkData(&uiid, sizeof(uiid));
            pCorpseOpenSound = AsPointer<BGSSoundDescriptorForm>(uiid);
            break;
        }
        case 'MANL': {
            unsigned uiid = 0;
            apFile->GetChunkData(&uiid, sizeof(uiid));
            pCorpseCloseSound = AsPointer<BGSSoundDescriptorForm>(uiid);
            break;
        }
        case 'MANV':
            apFile->GetChunkData(&uiValidEquipTypes, sizeof(uiValidEquipTypes));
            break;
        case 'MANQ': {
            unsigned uiid = 0;
            apFile->GetChunkData(&uiid, sizeof(uiid));
            AddEquipSlot(AsPointer<BGSEquipSlot>(uiid));
            break;
        }
        case 'MANZ': {
            BSFixedString equipSlotNode;
            apFile->GetChunkString(equipSlotNode);
            if (!EquipSlotArray.Empty())
                EquipSlotArray.Back().cnode = equipSlotNode;
            break;
        }
        case 'MANX': {
            FACE_DETAILS_FILE loadStruct;
            apFile->GetChunkData(&loadStruct, sizeof(loadStruct));
            AddFaceDetailsTextureSet(static_cast<SEX>(loadStruct.uiSex), AsPointer<BGSTextureSet>(loadStruct.uiTextureSet));
            break;
        }
        case 'MANR': {
            unsigned iid;
            apFile->GetChunkData(&iid, sizeof(iid));
            pArmorParentRace = AsPointer<TESRace>(iid);
            break;
        }
        case 'MANC':
            if (apFile->chunkSize) {
                unsigned uiid = 0;
                apFile->GetChunkData(&uiid, sizeof(uiid));
                pMeatCapTextureSet = AsPointer<BGSTextureSet>(uiid);
            }
            break;
        case 'MANH':
            TESTexture::LoadTextureChunk(&HairColorLookupTexture, apFile);
            break;
        case 'MANN': {
            if (!pFaceRelatedData[esex])
                pFaceRelatedData[esex] = new FaceRelatedData();
            __declspec(align(16)) NiPoint3A kscales;
            apFile->GetChunkData(&kscales, sizeof(NiPoint3));
            SetNeckFatAdjustmentScales(esex, kscales);
            break;
        }
        case 'MCHA': {
            unsigned uiid = 0;
            apFile->GetChunkData(&uiid, sizeof(uiid));
            AddAvailableHairColor(SEX_MALE, AsPointer<BGSColorForm>(uiid));
            break;
        }
        case 'MTFD': {
            unsigned uiid = 0;
            apFile->GetChunkData(&uiid, sizeof(uiid));
            SetDefaultFaceDetailsTextureSet(SEX_MALE, AsPointer<BGSTextureSet>(uiid));
            break;
        }
        case 'MSTF': {
            unsigned uiid = 0;
            apFile->GetChunkData(&uiid, sizeof(uiid));
            AddFaceDetailsTextureSet(SEX_MALE, AsPointer<BGSTextureSet>(uiid));
            break;
        }
        case 'MRPR': {
            unsigned uiid = 0;
            apFile->GetChunkData(&uiid, sizeof(uiid));
            AddPresetNPC(SEX_MALE, AsPointer<TESNPC>(uiid));
            break;
        }
        case 'MPPM':
            if (pgroup && ipreset < 0xffffffff) {
                char cpreset[0x104];
                memset(cpreset, 0, sizeof(cpreset));
                apFile->GetChunkData(cpreset, sizeof(cpreset));
                const BSFixedString kpreset(cpreset);
                pgroup->PresetsA[ipreset].cmorph = cpreset;
            }
            break;
        case 'MNGS': {
            char cgraphName[0x104];
            apFile->GetChunkData(cgraphName, 0x103);
            CurrentAnimationSubGraphData.cname = cgraphName;
            break;
        }
        case 'NGPM': {
            char cgroup[0x104];
            memset(cgroup, 0, sizeof(cgroup));
            apFile->GetChunkData(cgroup, sizeof(cgroup));
            const BSFixedString name(cgroup);
            pgroup = GetMorphGroup(esex, name, true);
            break;
        }
        case 'NTHP': {
            char ctarget[0x104];
            ctarget[0] = 0;
            apFile->GetChunkData(ctarget, sizeof(ctarget));
            pPhonemeTargetsA.Add<const char*>(ctarget);
            break;
        }
        case 'NRTP':
            LoadPreviewTransform(apFile);
            break;
        case 'NRMF':
            pregion->name.LoadChunk(*apFile);
            break;
        case 'NPPM':
            if (pgroup && ipreset < 0xffffffff)
                pgroup->PresetsA[ipreset].name.LoadChunk(*apFile);
            break;
        case 'OLPS': {
            unsigned uiid = 0;
            apFile->GetChunkData(&uiid, sizeof(uiid));
            Spells.AddSpell(AsPointer<TESForm>(uiid));
            break;
        }
        case 'PMSB':
            apFile->GetChunkData(&currentBoneScaleSex, sizeof(currentBoneScaleSex));
            bminMax = false;
            bscales = true;
            break;
        case 'PMMB':
            apFile->GetChunkData(&currentBoneScaleSex, sizeof(currentBoneScaleSex));
            bminMax = true;
            bscales = false;
            break;
        case 'PGTT':
            AddTintGroup(esex, nullptr)->Load(apFile, this);
            break;
        case 'PCTS':
            TESForm_LoadSoundTagComponent(this, apFile);
            break;
        case 'PAMW': {
            char cpath[0x104];
            memset(cpath, 0, sizeof(cpath));
            apFile->GetChunkData(cpath, sizeof(cpath));
            SetWrinkleMapPath(esex, cpath);
            break;
        }
        case 'POTN': {
            float fmax = 0.0f;
            apFile->GetChunkData(&fmax, sizeof(fmax));
            SetChatterMaxValue(fmax);
            break;
        }
        case 'DKTA': case 'RKTA': case 'TKTA': case 'SKTA': case 'WKTA':
            AttackData.Load(this, apFile);
            break;
        case 'PYTM': {
            unsigned uiid = 0;
            apFile->GetChunkData(&uiid, sizeof(uiid));
            MOVEMENT_SPEED_OVERRIDE movedata;
            movedata.pMovementType = AsPointer<BGSMovementType>(uiid);
            if (apFile->NextChunk() && apFile->GetTESChunk() == 'DEPS') {
                BGSMovementType::LoadMaxSpeeds(apFile, movedata.speeds);
                SpeedOverrideA.Add(movedata);
            }
            break;
        }
        case 'PWNU': {
            unsigned uiid = 0;
            apFile->GetChunkData(&uiid, sizeof(uiid));
            pUnarmedWeapon = AsPointer<TESObjectWEAP>(uiid);
            break;
        }
        case 'POTP': {
            float fmin = 0.0f;
            apFile->GetChunkData(&fmin, sizeof(fmin));
            SetChatterMinValue(fmin);
            break;
        }
        case 'DGPA': case 'RPPA':
            AttachParents.Load(apFile, this);
            break;
        case 'VKHP': case 'VMNR': case 'VMPS':
            break;
        case 'TWHP':
            break;
        case 'TCPS': {
            unsigned uicount = 0;
            apFile->GetChunkData(&uicount, sizeof(uicount));
            if (uicount)
                Spells.Allocate(uicount);
            break;
        }
        case 'SPRP':
            BGSPropertySheet::Load(&Properties, apFile);
            break;
        case 'SMSB':
            if (bscales) {
                BGSCharacterMorph::BoneBaseScales* pscales = new BGSCharacterMorph::BoneBaseScales;
                apFile->GetChunkData(pscales, sizeof(*pscales));
                if (!pBodyMorphData[currentBoneScaleSex])
                    pBodyMorphData[currentBoneScaleSex] = new BodyMorphData();
                pBodyMorphData[currentBoneScaleSex]->Scales.SetAt(currentBoneScaleBone, pscales);
            } else if (bminMax) {
                BGSCharacterMorph::BONE_MODIFIER_MIN_MAX* pminMax = new BGSCharacterMorph::BONE_MODIFIER_MIN_MAX();
                apFile->GetChunkData(pminMax, sizeof(*pminMax));
                if (!pBodyMorphData[currentBoneScaleSex])
                    pBodyMorphData[currentBoneScaleSex] = new BodyMorphData();
                pBodyMorphData[currentBoneScaleSex]->MinMax.SetAt(currentBoneScaleBone, pminMax);
            }
            break;
        case 'SGPM':
            if (pgroup) {
                const unsigned uisize = apFile->chunkSize;
                const unsigned arraySize = uisize / sizeof(unsigned);
                MemoryManager::AutoScrapBuffer kbuf(uisize, 8);
                unsigned* const ptemp = static_cast<unsigned*>(kbuf.pPtr);
                apFile->GetChunkData(ptemp, arraySize * sizeof(unsigned));
                pgroup->SliderIDsA.SetAllocSize(arraySize);
                for (unsigned i = 0; i < arraySize; ++i)
                    pgroup->SliderIDsA.Add(ptemp[i]);
            }
            break;
        case 'TPPM':
            if (pgroup && ipreset < 0xffffffff) {
                unsigned uiid = 0;
                apFile->GetChunkData(&uiid, sizeof(uiid));
                pgroup->PresetsA[ipreset].pTexture = AsPointer<BGSTextureSet>(uiid);
            }
            break;
        case 'TPAS': {
            char cgraphPath[0x104];
            apFile->GetChunkData(cgraphPath, 0x103);
            CurrentAnimationSubGraphData.paths.Push<const char*>(cgraphPath);
            break;
        }
        case 'VMWS': {
            unsigned uiid = 0;
            apFile->GetChunkData(&uiid, sizeof(uiid));
            pBaseMoveTypesA[1] = AsPointer<BGSMovementType>(uiid);
            break;
        }
        case 'VMKW': {
            unsigned uiid = 0;
            apFile->GetChunkData(&uiid, sizeof(uiid));
            pBaseMoveTypesA[0] = AsPointer<BGSMovementType>(uiid);
            break;
        }
        case 'VMLF': {
            unsigned uiid = 0;
            apFile->GetChunkData(&uiid, sizeof(uiid));
            pBaseMoveTypesA[2] = AsPointer<BGSMovementType>(uiid);
            break;
        }
        case 'VMNS': {
            unsigned uiid = 0;
            apFile->GetChunkData(&uiid, sizeof(uiid));
            pBaseMoveTypesA[3] = AsPointer<BGSMovementType>(uiid);
            break;
        }
        case 'ZISK':
            Keywords.Load(apFile);
            break;
        case 'XTLH':
            TESTexture::LoadTextureChunk(&HairColorLookupTextureExt, apFile);
            break;
        case 'XDNI':
            apFile->GetChunkData(&ipart, sizeof(ipart));
            break;
        default:
            if (bbodyData)
                TESModel::LoadModelChunk(&pBodyTextureModels[esex], apFile);
            else
                TESModel::LoadModelChunk(&pBehaviorGraph[esex], apFile);
            break;
        }
        if (!apFile->NextChunk())
            break;
    }
    CurrentAnimationSubGraphData.Clear();
    return true;
}
