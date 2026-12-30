// Functions of shared/tesforms/character/TESRace in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <emmintrin.h>
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include "shared/TESObjectWEAP.h"
#include "shared/FixedString.h"
#include "SEX.h"
#include "types/BGSBipedObjectForm.h"
#include "types/BGSKeywordForm.h"
#include "types/BGSAttackDataForm.h"
#include "types/BGSBehaviorGraphModel.h"
#include "types/BGSMovementType.h"
#include "types/BGSBodyPartData.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/BGSDebris.h"
#include "types/BGSImpactDataSet.h"
#include "types/BGSColorForm.h"
#include "types/BGSHeadPart.h"
#include "types/BGSPropertySheet.h"
#include "enums/ACTOR_STANCE.h"
#include "enums/ACTOR_STANCE_MODIFIER.h"

// @f4 0x1405fe110  shared/tesforms/character/TESRace.cpp:207
namespace ns_TESRace_dtor {
class BSFixedString { public: const char* data; ~BSFixedString(); };
class BSFixedStringCS { public: const char* data; ~BSFixedStringCS(); };
class BaseFormComponent { public: virtual ~BaseFormComponent() {} };
class TESFullName : public BaseFormComponent { public: BSFixedStringCS cFullName; };
class TESDescription : public BaseFormComponent { public: char descriptionData[16]; };
class TESSpellList { public: virtual ~TESSpellList(); void* spellData; };
class BGSSkinForm : public BaseFormComponent { public: void* pSkin; };
class BGSPreloadable : public BaseFormComponent {};
class TESModel { public: virtual ~TESModel(); char modelData[40]; };
class BGSTextureModel : public TESModel {};
class BGSSoundTagComponent { public: virtual ~BGSSoundTagComponent(); };
class BGSAttachParentArray { public: virtual ~BGSAttachParentArray(); void* keywords; unsigned count; };
class TESTexture { public: virtual ~TESTexture(); const char* texture; };

extern void BSTArrayBase_dtor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);
template <class T, class Alloc = BSTArrayHeapAllocator>
class BSTArray : public Alloc, public BSTArrayBase {
public:
    ~BSTArray() {
        T* items = static_cast<T*>(this->data);
        if (items) {
            if (size) {
                size_t left = size;
                do {
                    items->~T();
                    ++items;
                } while (--left);
            }
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};
struct EquipSlotData;
template <> BSTArray<EquipSlotData>::~BSTArray();

struct MorphSliderTable;
extern void BSTScatterTableBase_dtor_Slider(MorphSliderTable*);
struct MorphSliderTable {
    char tableData[40];
    ~MorphSliderTable() { BSTScatterTableBase_dtor_Slider(this); }
};
struct MorphSlidersMap { void* allocatorState; MorphSliderTable table; };
struct RACE_DATA { char data[256]; };
namespace Movement { struct MaxSpeeds { float speeds[7][4]; }; }
class TESRace : public TESForm, public TESFullName, public TESDescription,
                public TESSpellList, public BGSSkinForm, public BGSBipedObjectForm,
                public BGSKeywordForm, public BGSAttackDataForm,
                public BGSPropertySheet, public BGSPreloadable {
public:
    struct MOVEMENT_SPEED_OVERRIDE { BGSMovementType* moveType; Movement::MaxSpeeds overrideData; };
    TESModel pSkeletonModel[2];
    TESModel pSkeletonChargenModel[2];
    RACE_DATA Data;
    float fClampFaceGeoValue, fClampFaceGeoValue2;
    BGSTextureModel pBodyTextureModels[2];
    BGSBehaviorGraphModel pBehaviorGraph[2];
    BSFixedString pRootBehaviorGraphName[2], pBehaviorGraphProjectName[2];
    class BGSVoiceType* pDefaultVoiceType[2];
    class BGSBodyPartData* pBodyPartData;
    BGSSoundTagComponent SoundTagComponent;
    BGSAttachParentArray AttachParents;
    BSFixedString cFormEditorID;
    class BGSMaterialType* pBloodImpactMaterial;
    class BGSArtObject* pDismemberBlood;
    class BGSTextureSet *pMeatCapTextureSet, *pMeatCollarTextureSet;
    class BGSSoundDescriptorForm *pCorpseOpenSound, *pCorpseCloseSound;
    BSFixedString cBipedObjectNameA[32];
    class ActorValueInfo* pBipedObjectConditionA[32];
    BSTArray<EquipSlotData> EquipSlotArray;
    unsigned uiValidEquipTypes;
    class TESObjectWEAP* pUnarmedWeapon;
    TESRace *pMorphRace, *pArmorParentRace;
    class TESQuest* pDialogueQuest;
    BSTArray<MOVEMENT_SPEED_OVERRIDE> SpeedOverrideA;
    BSTArray<BSFixedString> pPhonemeTargetsA;
    MorphSlidersMap MorphSliders;
    BGSMovementType* pBaseMoveTypesA[4];
    struct FaceRelatedData* pFaceRelatedData[2];
    struct BodyMorphData* pBodyMorphData[2];
    TESTexture HairColorLookupTexture, HairColorLookupTextureExt;
    virtual ~TESRace();
};
static_assert(sizeof(TESRace) == 0x6d8, "TESRace layout");
extern void TESRace_ClearData(TESRace* self);

// src: PC_PDB_2019 0x1405fe110
TESRace::~TESRace() {
    TESRace_ClearData(this);
}
}   // namespace ns_TESRace_dtor

// @f4 0x1406009e0  shared/tesforms/character/TESRace.cpp:1439
namespace ns_TESRace_InitItemImpl {
class TESForm {
public:
    virtual ~TESForm();
    char header[8];
    uint32_t flags, formID;
    uint16_t version;
    uint8_t type;
};
class BGSVoiceType : public TESForm {};
class BGSArtObject : public TESForm {};
class BGSTextureSet : public TESForm {};
class ActorValueInfo : public TESForm {};
class BGSExplosion : public TESForm {};
class TESQuest : public TESForm {};
struct RecordFile;
class FixedStringBuffer260 {
public:
    char inlineBuffer[260];
    char* text;
    uint16_t length;
    uint16_t capacity;
    FixedStringBuffer260() : text(0), length(0), capacity(0) {}
    const char* Get() const { return text ? text : ""; }
};
void BSFixedString_QLength(FixedString*);
void BSFixedString_ctor(FixedString*);
void BSFixedString_ctor_char(FixedString*, const char*);
class BSFixedString {
public:
    BSFixedString(const char* text);
    ~BSFixedString();
    const char* data;
};
void BSFixedString_operator_assign_2(FixedString*, const BSFixedString&);
void BSFixedString_ctor_2(FixedString*, const FixedString*);
void BSFixedString_dtor(FixedString*);
void BSFixedString_operator_shl(FixedString*, const char*);
void FilePathUtilities_SplitPath(const char*, FixedStringBuffer260*, FixedStringBuffer260*);
void FilePathUtilities_SplitExt(const char*, FixedStringBuffer260*, FixedStringBuffer260*);
void FilePathUtilities_Join(const char*, const char*, FixedStringBuffer260*);
int FormatFixedString260(FixedStringBuffer260*, const char*, ...);
RecordFile* TESForm_GetFile(TESForm*, int);
void TESForm_AddCompileIndex(uint32_t*, RecordFile*);
TESForm* TESForm_GetFormByNumericID(uint32_t);

template <class T> struct RaceArray : BSTArrayHeapAllocator, BSTArrayBase {
    T* Items() const { return static_cast<T*>(data); }
    void Add(T value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t i = AddUninitialized(allocator, capacity, sizeof(T));
        if (i != uint32_t(-1)) {
            T* item = Items() + i;
            if (item) *item = value;
        }
    }
};
struct DamageEffects {
    BGSExplosion* explosion;
    BGSDebris* debris;
    BGSImpactDataSet* impacts;
    uint64_t settings;
};
struct BGSBehaviorGraphModel;
struct ModelMethods { void* reserved[7]; const char* (*Path)(BGSBehaviorGraphModel*); };
struct BGSBehaviorGraphModel { ModelMethods* methods; char values[40]; };
class TESRace;
struct BGSAttachParentArray;
struct ComponentMethods { void* reserved[4]; void (*Link)(BGSAttachParentArray*, TESRace*); };
struct BGSAttachParentArray { ComponentMethods* methods; char fields[24]; };
void BSFixedString_ctor(FixedString*);
extern float NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z;
struct FaceRelatedData {
    void* lists[10];
    float origin[3];
    FixedString name;
    FaceRelatedData() {
        for (unsigned i = 0; i < 10; ++i) lists[i] = 0;
        origin[0] = NiPoint3_ZERO;
        origin[1] = NiPoint3_ZERO_y;
        origin[2] = NiPoint3_ZERO_z;
        BSFixedString_ctor(&name);
    }
};
struct MorphPair { FixedString first,second; };
struct MorphMap;
struct MorphEntry {
    unsigned id; MorphPair* value; MorphEntry* next;
    void Set(unsigned key, MorphPair* pair, MorphEntry* link) { id=key; value=pair; next=link; }
};
struct MorphMap {
    unsigned state, capacity, freeCount, cursor;
    unsigned Size() const { return capacity - freeCount; }
    MorphEntry* sentinel; void* allocator; MorphEntry* entries;
};
struct MovementEntry { TESForm* movement; char values[112]; };
struct NamedSound { TESForm* sound; FixedString name; };
struct MorphGroup { char fields[32]; RaceArray<unsigned> indices; };

class TESRace : public TESForm {
public:
    char formData[0x60];
    char graphData[0x120];
    unsigned raceFlags;
    char fields1[0x34];
    unsigned raceFlags2;
    char fields2[0x2c];
    DamageEffects effects[3];
    BGSExplosion* deathExplosion;
    uint64_t effectsData;
    float defaultGraphValue;
    char fields3[0x6c];
    BGSBehaviorGraphModel skeletons[2];
    char fields4[0x10];
    FixedString skeletonNames[2];
    BGSVoiceType* voices[2];
    BGSBodyPartData* bodyParts;
    char fields5[8];
    BGSAttachParentArray component;
    TESForm* material;
    BGSArtObject* bloodArt;
    BGSTextureSet* textures[2];
    BGSSoundDescriptorForm* sounds[2];
    FixedString slots[32];
    ActorValueInfo* slotValues[32];
    RaceArray<NamedSound> namedSounds;
    uint64_t soundData;
    TESObjectWEAP* weapon;
    TESRace* relatedRaces[2];
    TESQuest* quest;
    RaceArray<MovementEntry> movements;
    char fields6[0x20];
    MorphMap morphs;
    BGSMovementType* movementTypes[4];
    FaceRelatedData* faceData[2];
};
static_assert(offsetof(TESRace,voices)==0x368,"voice field");
static_assert(offsetof(TESRace,morphs)==0x650,"morph table");
void TESRace_FaceRelatedData_InitItem(FaceRelatedData*, TESRace*, unsigned);
void TESRace_FaceRelatedData_ValidateData(FaceRelatedData*, TESRace*, unsigned);
void TESRace_ReadFacialBoneRegions(TESRace*, unsigned);
void TESForm_SetInitialized(TESForm*, bool);
MorphPair* TESRace_CreateMorphSlider(TESRace*, unsigned);
MorphGroup* TESRace_GetMorphGroup(TESRace*, unsigned, FixedString*, bool);
void BSCRC32_GenerateCRC_2(unsigned*, unsigned, unsigned);
void BSTScatterTableBase_Rehash_Slider(MorphMap*);
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, int*);
void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);
extern float NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z;

inline TESForm* ResolveForm(TESRace* race, uint32_t id) {
    TESForm_AddCompileIndex(&id, TESForm_GetFile(race,-1));
    return TESForm_GetFormByNumericID(id);
}
inline TESForm* ResolveFormID(TESRace* race, uint32_t& id) {
    TESForm_AddCompileIndex(&id, TESForm_GetFile(race,-1));
    return TESForm_GetFormByNumericID(id);
}
template<class T> inline void Link(TESRace* race,T*& form, uint32_t& id) {
    id = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(form));
    if (id) {
        TESForm_AddCompileIndex(&id,TESForm_GetFile(race,-1));
        form=dynamic_cast<T*>(TESForm_GetFormByNumericID(id));
    }
}
template<class T> inline void LinkPointer(TESRace* race,T*& form) {
    if (form) form = dynamic_cast<T*>(ResolveForm(race,static_cast<uint32_t>(reinterpret_cast<uintptr_t>(form))));
}
struct GraphID { uint64_t value; };
__declspec(align(16)) typedef __m128i LookupBounds;
struct GraphLookup {
    uint64_t state;
    void* first;
    void** tail;
    uint64_t count;
    LookupBounds bounds;
    void* current;
    unsigned index;
};
void BSTArrayBase_ctor(BSTArrayBase*);
void BSTArrayBase_dtor(BSTArrayBase*);
struct ScratchList;
void BSScrapArrayAllocator_Deallocate(ScratchList*);
struct ScratchList {
    void* allocator;
    BSTArrayHeapAllocator heap;
    BSTArrayBase entries;
    ScratchList() {
        allocator = 0; heap.data = 0; heap.capacity = 0;
        BSTArrayBase_ctor(&entries);
    }
    ~ScratchList() {
        if (heap.data) { BSScrapArrayAllocator_Deallocate(this); entries.size = 0; }
        BSTArrayBase_dtor(&entries);
    }
};
void BSTArrayBase_ctor(BSTArrayBase*);
void BSTArrayBase_dtor(BSTArrayBase*);
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);
void BSScrapArrayAllocator_Deallocate(ScratchList*);

void SubgraphIdentifier_ctor_BSSubGraphDataTypes(GraphID*);
void BSTObjectArenaScrapAllocBase_ctor(GraphLookup*);
void BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_dtor(GraphLookup*);
extern void* BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton;
bool BGSAnimationSubGraphDataSingleton_GetMatchedSubGraphData(void*, unsigned, const int&, void*, const ScratchList&, bool, GraphID*, FixedString*, GraphLookup*);
const char* AnimationStanceDataSingleton_GetAnimationStanceDataRelativePath();
FixedString* AnimationStanceDataSingleton_GetStanceDataTypeName();
struct OpenOptions {
    bool* available; FixedString type;
    OpenOptions(bool* flag, const FixedString* source) : available(flag) {
        BSFixedString_ctor_2(&type, source);
        if (available) *available = false;
    }
};
struct GraphArchive;
void BShkbHkxDB_Demand(const char*, GraphArchive**, unsigned, OpenOptions*);
struct GraphProperty { unsigned id; char prefix[8]; float value; char rest[24]; };
struct GraphResource;
struct GraphMethods {
    void (*Destroy)(GraphResource*,unsigned);
    void* reserved[3];
    void (*Properties)(GraphResource*,unsigned,RaceArray<GraphProperty>*);
};
struct GraphResource { GraphMethods* methods; long references; };
bool AnimationStanceDataSingleton_GetStanceDataForSubgraph(GraphID*,GraphResource**);
unsigned GetStanceKey_ACTOR_STANCE_ACTOR_STANCE_MODIFIER(unsigned,unsigned);
void AnimationStanceNodeLocationData_NiPoint3_dtor(void*);
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(GraphArchive*);
struct ReleaseQueue { char data[24]; };
struct ResourceManager { char header[0x22700]; ReleaseQueue queues[32]; unsigned frame; };
extern ResourceManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_EntryQueue_Push_BSAnimationDBData(ReleaseQueue*,GraphArchive*);

inline unsigned HashKey(unsigned key) {
    unsigned hash;
    BSCRC32_GenerateCRC_2(&hash,key,0);
    return hash;
}

void TESRace_InitItemImpl(TESRace* race) {
    if ((bool)((race->flags >> 3) & 1)) return;
    for (unsigned i=0;i<32;++i) BSFixedString_QLength(&race->slots[i]);
    uint32_t itempint, tempint, materialID, movementID, entryID, soundID;
    LinkPointer(race,race->voices[0]);
    if (race->voices[1]) { itempint=static_cast<uint32_t>(reinterpret_cast<uintptr_t>(race->voices[1])); race->voices[1]=dynamic_cast<BGSVoiceType*>(ResolveFormID(race,itempint)); }
    if (race->bodyParts) {
        Link(race,race->bodyParts,tempint);
    }
    if (race->material) {
        materialID=static_cast<uint32_t>(reinterpret_cast<uintptr_t>(race->material));
        TESForm* form=ResolveFormID(race,materialID);
        if (form && form->type==0x66) race->material=form;
        else race->material=0;
    }
    uint32_t uiTmpID;
    Link(race,race->sounds[0],uiTmpID);
    Link(race,race->sounds[1],uiTmpID);
    Link(race,race->bloodArt,uiTmpID);
    Link(race,race->textures[0],uiTmpID);
    Link(race,race->textures[1],uiTmpID);
    if (race->faceData[0]) {
        TESRace_FaceRelatedData_InitItem(race->faceData[0],race,0);
        TESRace_FaceRelatedData_ValidateData(race->faceData[0],race,0);
    }
    if (race->faceData[1]) {
        TESRace_FaceRelatedData_InitItem(race->faceData[1],race,1);
        TESRace_FaceRelatedData_ValidateData(race->faceData[1],race,1);
    }
    for (unsigned i=0;i<4;++i) {
        Link(race,race->movementTypes[i],movementID);
    }
    for (unsigned i=0, count=race->movements.size; i<count; ++i) {
        RaceArray<MovementEntry>& a=race->movements;
        entryID=static_cast<uint32_t>(reinterpret_cast<uintptr_t>(a.Items()[i].movement)); TESForm* f=ResolveFormID(race,entryID);
        if (f && f->type==0x83) a.Items()[i].movement=f;
        else {
            unsigned tail=a.size-i-1;
            unsigned n=tail<1?tail:1;
            a.MoveItems(a.data,i,a.size-n,n,sizeof(MovementEntry));
            --a.size; --i; --count;
        }
    }
    for (unsigned i=0, count=race->namedSounds.size; i<count; ++i) {
        RaceArray<NamedSound>& a=race->namedSounds;
        soundID=static_cast<uint32_t>(reinterpret_cast<uintptr_t>(a.Items()[i].sound)); TESForm* f=ResolveFormID(race,soundID);
        if (f && f->type==0x7c) a.Items()[i].sound=f;
        else {
            unsigned tail=a.size-i-1;
            unsigned n=tail<1?tail:1;
            BSFixedString_dtor(&a.Items()[i].name);
            a.MoveItems(a.data,i,a.size-n,n,sizeof(NamedSound));
            --a.size; --i; --count;
        }
    }
    uint32_t formID;
    Link(race,race->weapon,formID);
    for (unsigned sex=0;sex<2;++sex) {
        FixedStringBuffer260 rootdir,filename,projectName,extension;
        int which = (bool)((race->raceFlags2 >> 9) & 1) ? 0 : (int)sex;
        BGSBehaviorGraphModel& skeleton=race->skeletons[which];
        FilePathUtilities_SplitPath(skeleton.methods->Path(&skeleton),&rootdir,&filename);
        FilePathUtilities_SplitExt(filename.Get(),&projectName,&extension);
        BSFixedString_operator_assign_2(&race->skeletonNames[sex],BSFixedString(projectName.Get()));
    }
    Link(race,race->relatedRaces[0],formID);
    Link(race,race->relatedRaces[1],formID);
    for (unsigned i=0;i<32;++i) Link(race,race->slotValues[i],formID);
    Link(race,race->effects[1].explosion,formID);
    Link(race,race->effects[1].debris,formID);
    Link(race,race->effects[1].impacts,formID);
    Link(race,race->effects[2].explosion,formID);
    Link(race,race->effects[2].debris,formID);
    Link(race,race->effects[2].impacts,formID);
    Link(race,race->effects[0].explosion,formID);
    Link(race,race->effects[0].debris,formID);
    Link(race,race->effects[0].impacts,formID);
    Link(race,race->deathExplosion,formID);
    MorphMap* map;
    if ((bool)((race->raceFlags >> 1) & 1) && (map = &race->morphs, map->Size() == 0)) {
        if (!race->faceData[0]) {
            if (MemoryManager_Instance_uiinitFence!=2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer,&MemoryManager_Instance_uiinitFence);
            void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer,sizeof(FaceRelatedData),0,false);
            race->faceData[0] = storage ? new (storage) FaceRelatedData() : 0;
        }
        if (!race->faceData[1]) {
            if (MemoryManager_Instance_uiinitFence!=2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer,&MemoryManager_Instance_uiinitFence);
            void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer,sizeof(FaceRelatedData),0,false);
            race->faceData[1] = storage ? new (storage) FaceRelatedData() : 0;
        }
        const char* pSliderMorphsA[18][2] = {
            {"NoseShort", "NoseLong"},
            {"NoseDown", "NoseUp"},
            {"JawUp", "JawDown"},
            {"JawNarrow", "JawWide"},
            {"JawBack", "JawForward"},
            {"CheeksDown", "CheeksUp"},
            {"CheeksIn", "CheeksOut"},
            {"EyesMoveDown", "EyesMoveUp"},
            {"EyesMoveIn", "EyesMoveOut"},
            {"BrowDown", "BrowUp"},
            {"BrowIn", "BrowOut"},
            {"BrowBack", "BrowForward"},
            {"LipMoveDown", "LipMoveUp"},
            {"LipMoveIn", "LipMoveOut"},
            {"ChinThin", "ChinWide"},
            {"ChinMoveUp", "ChinMoveDown"},
            {"Overbite", "Underbite"},
            {"EyesBack", "EyesForward"},
        };
        const char** name = &pSliderMorphsA[0][1];
        for (unsigned i=0; i<18; ++i, name += 2) {
            MorphPair* pair=TESRace_CreateMorphSlider(race,i);
            BSFixedString_operator_shl(&pair->first,name[-1]);
            BSFixedString_operator_shl(&pair->second,name[0]);
            unsigned bucket = HashKey(i);
            for (;;) {
                MorphEntry* entries = map->entries;
                if (entries) {
                    unsigned limit = map->capacity - 1;
                    uint64_t slot = bucket;
                    slot &= limit;
                    MorphEntry* head = &entries[slot];
                    if (!head->next) {
                        head->Set(i,pair,map->sentinel);
                        --map->freeCount;
                        goto inserted;
                    }
                    uint64_t again = bucket;
                    again &= limit;
                    MorphEntry* it=&entries[again];
                    unsigned mask = map->capacity - 1;
                    do {
                        if (it->id==i) { it->value=pair; goto inserted; }
                        it=it->next;
                    } while (it!=map->sentinel);
                    unsigned freeCount = map->freeCount;
                    MorphEntry* hole = 0;
                    if (freeCount) {
                        do {
                            map->cursor = (map->cursor - 1) & mask;
                            MorphEntry* candidate = &entries[map->cursor];
                            if (!candidate->next) hole = candidate;
                        } while (!hole);
                        map->freeCount = freeCount - 1;
                        unsigned prior = HashKey(head->id);
                        MorphEntry* leader = &entries[(uint64_t)prior & (map->capacity - 1)];
                        if (head==leader) {
                            hole->Set(i,pair,head->next);
                            head->next=hole;
                        } else {
                            while(leader->next!=head) leader=leader->next;
                            memcpy_s(hole,sizeof(*hole),head,sizeof(*head));
                            leader->next=hole;
                            head->Set(i,pair,map->sentinel);
                        }
                        goto inserted;
                    }
                }
                BSTScatterTableBase_Rehash_Slider(map);
            }
        inserted:;
        }
        FixedString cgroupName;
        BSFixedString_ctor(&cgroupName);
        BSFixedString_operator_shl(&cgroupName,"Eyes");
        MorphGroup* maleEyes=TESRace_GetMorphGroup(race,SEX_MALE,&cgroupName,true);
        maleEyes->indices.Add(17);
        maleEyes->indices.Add(7);
        maleEyes->indices.Add(8);
        maleEyes->indices.Add(5);
        maleEyes->indices.Add(6);
        MorphGroup* femaleEyes=TESRace_GetMorphGroup(race,SEX_FEMALE,&cgroupName,true);
        femaleEyes->indices.Add(17);
        femaleEyes->indices.Add(7);
        femaleEyes->indices.Add(8);
        femaleEyes->indices.Add(5);
        femaleEyes->indices.Add(6);
        BSFixedString_operator_shl(&cgroupName,"Nose");
        MorphGroup* maleNose=TESRace_GetMorphGroup(race,SEX_MALE,&cgroupName,true);
        maleNose->indices.Add(1);
        maleNose->indices.Add(0);
        MorphGroup* femaleNose=TESRace_GetMorphGroup(race,SEX_FEMALE,&cgroupName,true);
        femaleNose->indices.Add(1);
        femaleNose->indices.Add(0);
        BSFixedString_operator_shl(&cgroupName,"Brow");
        MorphGroup* maleBrow=TESRace_GetMorphGroup(race,SEX_MALE,&cgroupName,true);
        maleBrow->indices.Add(11);
        maleBrow->indices.Add(9);
        maleBrow->indices.Add(10);
        MorphGroup* femaleBrow=TESRace_GetMorphGroup(race,SEX_FEMALE,&cgroupName,true);
        femaleBrow->indices.Add(11);
        femaleBrow->indices.Add(9);
        femaleBrow->indices.Add(10);
        BSFixedString_operator_shl(&cgroupName,"Lip");
        MorphGroup* maleLip=TESRace_GetMorphGroup(race,SEX_MALE,&cgroupName,true);
        maleLip->indices.Add(16);
        maleLip->indices.Add(15);
        maleLip->indices.Add(14);
        maleLip->indices.Add(4);
        maleLip->indices.Add(2);
        maleLip->indices.Add(3);
        maleLip->indices.Add(13);
        maleLip->indices.Add(12);
        MorphGroup* femaleLip=TESRace_GetMorphGroup(race,SEX_FEMALE,&cgroupName,true);
        femaleLip->indices.Add(16);
        femaleLip->indices.Add(15);
        femaleLip->indices.Add(14);
        femaleLip->indices.Add(4);
        femaleLip->indices.Add(2);
        femaleLip->indices.Add(3);
        femaleLip->indices.Add(13);
        femaleLip->indices.Add(12);
        BSFixedString_dtor(&cgroupName);
    }
    GraphID baseGraphIdentifier;
    SubgraphIdentifier_ctor_BSSubGraphDataTypes(&baseGraphIdentifier);
    FixedString baseGraphName;
    BSFixedString_ctor(&baseGraphName);
    GraphLookup baseGraphAnimationArray;
    BSTObjectArenaScrapAllocBase_ctor(&baseGraphAnimationArray);
    baseGraphAnimationArray.first=0; baseGraphAnimationArray.tail=&baseGraphAnimationArray.first; baseGraphAnimationArray.count=0;
    baseGraphAnimationArray.bounds = _mm_setzero_si128(); baseGraphAnimationArray.current=0; baseGraphAnimationArray.index=0;
    char* graphData = race->graphData;
    bool found = BGSAnimationSubGraphDataSingleton_GetMatchedSubGraphData(BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton, race->formID, 0, graphData, ScratchList(), false, &baseGraphIdentifier, &baseGraphName, &baseGraphAnimationArray)
        || BGSAnimationSubGraphDataSingleton_GetMatchedSubGraphData(BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton, race->formID, 1, graphData, ScratchList(), false, &baseGraphIdentifier, &baseGraphName, &baseGraphAnimationArray);
    if (found) {
        FixedStringBuffer260 filename,filePath;
        FormatFixedString260(&filename,"%llu.txt",baseGraphIdentifier.value);
        const char* leaf=filename.Get();
        FilePathUtilities_Join(AnimationStanceDataSingleton_GetAnimationStanceDataRelativePath(),leaf,&filePath);
        GraphArchive* handle=0;
        bool available=false;
        OpenOptions options(&available, AnimationStanceDataSingleton_GetStanceDataTypeName());
        BShkbHkxDB_Demand(filePath.Get(),&handle,0,&options);
        BSFixedString_dtor(&options.type);
        GraphResource* spstanceData=0;
        if (AnimationStanceDataSingleton_GetStanceDataForSubgraph(&baseGraphIdentifier,&spstanceData)) {
            RaceArray<GraphProperty> nodeLocationArray;
            BSTArrayHeapAllocator_ctor(&nodeLocationArray);
            BSTArrayBase_ctor(&nodeLocationArray);
            spstanceData->methods->Properties(spstanceData,0,&nodeLocationArray);
            unsigned key=GetStanceKey_ACTOR_STANCE_ACTOR_STANCE_MODIFIER(STANCE_NORMAL,STANCE_MODIFIER_NONE);
            unsigned count=nodeLocationArray.size;
            GraphProperty* items=nodeLocationArray.Items();
            unsigned index=uint32_t(-1);
            for (unsigned i=0; i<count && index==uint32_t(-1); ++i)
                if (key==items[i].id) index=i;
            race->defaultGraphValue=index<uint32_t(-1) ? items[index].value : 0.0f;
            if (nodeLocationArray.data) {
                for (unsigned i=0; i<count; ++i) AnimationStanceNodeLocationData_NiPoint3_dtor(items[i].prefix);
                nodeLocationArray.Deallocate(); nodeLocationArray.size=0;
            }
            BSTArrayBase_dtor(&nodeLocationArray);
            BSTArrayHeapAllocator_dtor(&nodeLocationArray);
        }
        GraphResource* held=spstanceData;
        if (held && !_InterlockedDecrement(&held->references)) held->methods->Destroy(held,1);
        GraphArchive* kept=handle;
        if (kept) {
            ResourceManager* manager=BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
            if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(kept)) { const unsigned& previous=manager->frame+31; BSResource_EntryQueue_Push_BSAnimationDBData(&manager->queues[previous%32],kept); }
        }
    }
    if ((bool)((race->raceFlags >> 1) & 1) && (bool)((race->raceFlags2 >> 18) & 1)) {
        TESRace_ReadFacialBoneRegions(race,SEX_MALE);
        TESRace_ReadFacialBoneRegions(race,SEX_FEMALE);
    }
    Link(race,race->quest,formID);
    race->component.methods->Link(&race->component,race);
    TESForm_SetInitialized(race,true);
    BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_dtor(&baseGraphAnimationArray);
    BSFixedString_dtor(&baseGraphName);
}
}   // namespace ns_TESRace_InitItemImpl

// @f4 0x140604040  shared/tesforms/character/TESRace.cpp:4194
namespace ns_TESRace_AddTintGroup {
// The engine heap.  src: PC_PDB_2019
class MemoryManager {
public:
    // src: PC_PDB_2019 0x1400048a0
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::Instance()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// Constructors of the shared array types (not declared in BSTArray.h yet).
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// The engine's dynamic array over the shared base types.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(this);
    }
};


namespace BGSCharacterTint {
namespace Template {

// A named set of template entries.  src: PC_PDB_2019 (class name)
class Group;

// All tint groups of a race.  src: PC_PDB_2019 (class name)
class Groups {
public:
    // src: PC_PDB_2019 0x1402a5c40
    Group* AddGroup(const char* name);

    BSTArray<Group*, BSTArrayHeapAllocator> groups;
};

}  // namespace Template
}  // namespace BGSCharacterTint

// src: PC_PDB_2019 (class name)
class TESRace {
public:
    // The face data of one sex.  src: PC_PDB_2019 (class name)
    struct FaceRelatedData {
        // src: PC_PDB_2019 0x14060c450
        FaceRelatedData();

        BGSCharacterTint::Template::Groups* tintingTemplate;  // src: reasoned name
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
    };

    BGSCharacterTint::Template::Group* AddTintGroup(SEX sex, const char* name);

    uint64_t unk000;
    uint64_t SourceFiles_pArray;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t strFullName_StringData_pData;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t pSpellData;
    uint64_t unk058;
    uint64_t pFormSkin;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t pKeywordsA;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t spAttackDataMap_m_pObject;
    uint64_t unk0a8;
    uint64_t pProperties;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t Data_fHeight;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t Data_pOnCrippleExplosion;
    uint64_t Data_pOnCrippleGenericDebris;
    uint64_t Data_pOnCrippleImpactDataSet;
    uint64_t unk220;
    uint64_t Data_pDismemberExplosion;
    uint64_t Data_pDismemberGenericDebris;
    uint64_t Data_pDismemberImpactDataSet;
    uint64_t unk240;
    uint64_t Data_pExplosion;
    uint64_t Data_pExplosionGenericDebris;
    uint64_t Data_pExplosionImpactDataSet;
    uint64_t unk260;
    uint64_t Data_pSubsegmentExplosion;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t pBodyPartData;
    uint64_t SoundTagComponent;
    uint64_t unk388;
    uint64_t AttachParents_pArray;
    uint64_t unk398;
    uint64_t cFormEditorID_pData;
    uint64_t pBloodImpactMaterial;
    uint64_t pDismemberBlood;
    uint64_t pMeatCapTextureSet;
    uint64_t pMeatCollarTextureSet;
    uint64_t pCorpseOpenSound;
    uint64_t pCorpseCloseSound;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4a0;
    uint64_t unk4a8;
    uint64_t unk4b0;
    uint64_t unk4b8;
    uint64_t unk4c0;
    uint64_t unk4c8;
    uint64_t unk4d0;
    uint64_t unk4d8;
    uint64_t unk4e0;
    uint64_t unk4e8;
    uint64_t unk4f0;
    uint64_t unk4f8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5a0;
    uint64_t unk5a8;
    uint64_t unk5b0;
    uint64_t unk5b8;
    uint64_t unk5c0;
    uint64_t unk5c8;
    uint64_t unk5d0;
    uint64_t EquipSlotArray_pBuffer;
    uint64_t unk5e0;
    uint64_t unk5e8;
    uint64_t unk5f0;
    uint64_t pUnarmedWeapon;
    uint64_t pMorphRace;
    uint64_t pArmorParentRace;
    uint64_t pDialogueQuest;
    uint64_t SpeedOverrideA_pBuffer;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t pPhonemeTargetsA_pBuffer;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t unk650;
    uint64_t unk658;
    uint64_t MorphSliders_pTerminator;
    uint64_t unk668;
    uint64_t MorphSliders_pTable;
    uint64_t unk678;
    uint64_t unk680;
    uint64_t unk688;
    uint64_t unk690;
    FaceRelatedData* faceRelatedData[2];  // src: reasoned name
};

// src: PC_PDB_2019 0x140604040
BGSCharacterTint::Template::Group* TESRace::AddTintGroup(SEX aeSex, const char* apName)
{
    if (!faceRelatedData[aeSex]) {
        faceRelatedData[aeSex] = new (MemoryManager::Instance().Allocate(sizeof(FaceRelatedData), 0, false)) FaceRelatedData();
    }
    if (!faceRelatedData[aeSex]->tintingTemplate) {
        faceRelatedData[aeSex]->tintingTemplate = new (MemoryManager::Instance().Allocate(sizeof(BGSCharacterTint::Template::Groups), 0, false)) BGSCharacterTint::Template::Groups();
    }
    return faceRelatedData[aeSex]->tintingTemplate->AddGroup(apName);
}
}   // namespace ns_TESRace_AddTintGroup

// @f4 0x140607030  shared/tesforms/character/TESRace.cpp:2877
namespace ns_TESRace_FaceRelatedData_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);

struct HeapObject {
    static void operator delete(void* block) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(block, false);
    }
};

extern void BSTArrayBase_dtor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    static void operator delete(void* block) { HeapObject::operator delete(block); }
    ~BSTArray() {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

namespace BGSCharacterTint { namespace Template {
struct Groups : HeapObject {
    void BGSCharacterTint_Template_Groups_dtor();
    ~Groups() { BGSCharacterTint_Template_Groups_dtor(); }
};
}}
class BGSTextureSet;
class TESNPC;
namespace BGSCharacterMorph { class Group; class FacialBoneRegion; }
class BSFixedString {
    const char* data;
public:
    ~BSFixedString();
};
class TESRace {
public:
    struct FaceRelatedData {
        BGSCharacterTint::Template::Groups* pTintingTemplate;
        BSTArray<BGSTextureSet*>* pFaceDetailsTextureSetsA;
        BGSTextureSet* pDefaultFaceDetailsTextureSet;
        BSTArray<TESNPC*>* pPresetNPCsA;
        BSTArray<BGSColorForm*>* pAvailableHairColorsA;
        BGSColorForm* pDefaultHairColor;
        BSTArray<BGSHeadPart*>* pHeadPartsA;
        BSTArray<BGSCharacterMorph::Group*>* pMorphGroupsA;
        BSTArray<BGSCharacterMorph::FacialBoneRegion*>* pFacialBoneRegionsA;
        BGSCharacterMorph::FacialBoneRegion* pNeckFatFacialBoneRegion;
        NiPoint3 kNeckFatAdjustmentScales;
        BSFixedString WrinkleMapPath;
        ~FaceRelatedData();
    };
};

// src: PC_PDB_2019 0x140607030
TESRace::FaceRelatedData::~FaceRelatedData() {
    delete pTintingTemplate;
    delete pFaceDetailsTextureSetsA;
    delete pPresetNPCsA;
    delete pAvailableHairColorsA;
    delete pHeadPartsA;
    delete pMorphGroupsA;
    delete pFacialBoneRegionsA;
}
}   // namespace ns_TESRace_FaceRelatedData_dtor
