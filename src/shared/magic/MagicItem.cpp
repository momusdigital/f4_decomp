// Functions of shared/magic/MagicItem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BaseFormComponent.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <atomic>
#include <type_traits>
#include "MemoryManager.h"
#include "TESForm.h"
#include <new>
#include "shared/EffectItemData.h"
#include "shared/Group.h"
#include "shared/ManagedObject.h"
#include "shared/QueuedFile.h"
#include "shared/MagicItemTraversalFunctor.h"
#include "shared/EffectSetting.h"
#include "shared/ScrapBuffer.h"
#include "shared/TESModel.h"
#include "Actor.h"
#include "BSTArray_inst.h"
#include "fields/MagicItem.h"
#include "fields/EffectItem.h"
#include "fields/FindNonExcludedDeliveryFunctor.h"
#include "types/EffectItem.h"
#include "types/TESFullName.h"
#include "types/BGSKeywordForm.h"
#include "types/BGSKeyword.h"
#include "types/TBO_InstanceData.h"
#include "BSFixedString.h"
#include "types/BGSImpactDataSet.h"
#include "shared/IOTask.h"
#include "enums/IO_TASK_PRIORITY.h"
#include "enums/MagicSystem.h"

// @f4 0x1400775e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MagicItem_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool MagicItem_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_MagicItem_lambda_3917b636_operator_call

// @f4 0x140077630  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MagicItem_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MagicItem_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_MagicItem_lambda_4b841932_operator_call

// @f4 0x140077680  shared/magic/MagicItem.cpp:95
namespace ns_MagicItem_ctor {
uint64_t TESBoundObject_ctor();
uint64_t BGSLocalizedString_ctor(uint64_t);
uint64_t BGSKeywordForm_ctor(uint64_t);
uint64_t BSTArrayHeapAllocator_ctor(uint64_t);
uint64_t BSTArrayBase_ctor(uint64_t);

extern unsigned char TESFullName_vftable[];
extern unsigned char MagicItem_vftable_TESBoundObject[];
extern unsigned char MagicItem_vftable_TESFullName[];
extern unsigned char MagicItem_vftable_BaseFormComponent[];
extern unsigned char MagicItem_vftable_IKeywordFormBase[];

uint64_t MagicItem_ctor(uint64_t self)
{
    TESBoundObject_ctor();
    *reinterpret_cast<uint64_t*>(self + 0x68) = reinterpret_cast<uintptr_t>(TESFullName_vftable);
    BGSLocalizedString_ctor(self + 0x70);
    BGSKeywordForm_ctor(self + 0x78);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(MagicItem_vftable_TESBoundObject);
    *reinterpret_cast<uint64_t*>(self + 0x68) = reinterpret_cast<uintptr_t>(MagicItem_vftable_TESFullName);
    *reinterpret_cast<uint64_t*>(self + 0x78) = reinterpret_cast<uintptr_t>(MagicItem_vftable_BaseFormComponent);
    *reinterpret_cast<uint64_t*>(self + 0x80) = reinterpret_cast<uintptr_t>(MagicItem_vftable_IKeywordFormBase);
    BSTArrayHeapAllocator_ctor(self + 0x98);
    BSTArrayBase_ctor(self + 0xa8);
    *reinterpret_cast<uint32_t*>(self + 0xb0) = 0;
    *reinterpret_cast<uint64_t*>(self + 0xb8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(self + 0xc0) = 0;
    *reinterpret_cast<uint64_t*>(self + 0xc8) = static_cast<uint64_t>(0);
    return self;
}
}   // namespace ns_MagicItem_ctor

// @f4 0x140077730  shared/magic/MagicItem.cpp:100
extern "C" void TESForm_InitializeData(void* self);
// src: PC_PDB_2019 0x140077730
void MagicItem_InitializeData(void* self) { TESForm_InitializeData(self); }

// @f4 0x140077820  shared/magic/MagicItem.cpp:903
// Does nothing (an empty override or callback).
void MagicItem_SetCastingType()
{
}

// @f4 0x140077830  shared/magic/MagicItem.cpp:918
// Does nothing (an empty override or callback).
void MagicItem_SetDelivery()
{
}

// @f4 0x140077840  shared/magic/MagicItem.cpp:1004
// Always true (a trivial override).
bool MagicItem_IsValidDelivery()
{
    return true;
}

// @f4 0x140077850  shared/magic/MagicItem.cpp:1008
// Returns zero.
float MagicItem_GetFixedCastDuration()
{
    return 0.0f;
}

// @f4 0x140077860  shared/magic/MagicItem.cpp:1012
// Returns zero.
float MagicItem_GetRange()
{
    return 0.0f;
}

// @f4 0x140077870  shared/magic/MagicItem.cpp:127
namespace ns_MagicItem_CanBeTrap {

namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }
namespace MagicSystem { enum Delivery { kSelf = 0, kTouch = 1, kAimed = 2, kTargetActor = 3, kTargetLocation = 4 }; }

class __declspec(novtable) MagicItemTraversalFunctor {
public:
    virtual ~MagicItemTraversalFunctor() {}
    virtual BSContainer::ForEachResult operator()(EffectItem* item);
};
extern const char FindNonExcludedDeliveryFunctor_vftable[];
struct SETTING_VALUE { union { unsigned int uiIndex; unsigned __int64 q; }; };
class __declspec(novtable) MagicItemFindFunctor : public MagicItemTraversalFunctor {
public:
    MagicItemFindFunctor() : r(SETTING_VALUE()) { r.uiIndex = 0xFFFFFFFF; uiIndexCount = 0; }
    SETTING_VALUE r;
    unsigned int uiIndexCount;
};
class __declspec(novtable) FindNonExcludedDeliveryFunctor : public MagicItemFindFunctor {
public:
    FindNonExcludedDeliveryFunctor(MagicSystem::Delivery d) { *reinterpret_cast<const void**>(this) = FindNonExcludedDeliveryFunctor_vftable; eExcludedDelivery = d; }
    BSContainer::ForEachResult operator()(EffectItem* item);
    MagicSystem::Delivery eExcludedDelivery;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    struct iterator { T* p; iterator(T* q) : p(q) {} bool operator!=(const iterator& o) const { return p != o.p; } void operator++() { ++p; } T& operator*() const { return *p; } };
    iterator begin() const { return iterator(!size ? 0 : (T*)data); }
    iterator end() const { return iterator(!size ? 0 : (T*)data + size); }
    template <class F> BSContainer::ForEachResult ForEach(F& f) const {
        BSContainer::ForEachResult r = BSContainer::kContinue;
        for (iterator it = begin(), e = end(); it != e; ++it) {
            r = f(*it);
            if (r != BSContainer::kContinue) break;
        }
        return r;
    }
};

class MagicItem {
public:
    virtual ~MagicItem();
    char pad08[0x90];
    BSTArray<EffectItem*, BSTArrayHeapAllocator> listOfEffects;
    int iHostileCount;
    EffectSetting* pAVEffectSetting;
    unsigned int uiPreloadCount;
    QueuedFile* spPreloadedItem;

    int GetSpellType() const { typedef int (*Fn)(const MagicItem*); return (*reinterpret_cast<Fn* const*>(this))[0x338 / 8](this); }
    void Traverse(MagicItemTraversalFunctor& f) const { listOfEffects.ForEach(f); }
    bool CanBeTrap();
};

bool MagicItem::CanBeTrap() {  // src: PC_PDB_2019 0x140077870
    bool result = false;
    if (GetSpellType() == 0) {
        FindNonExcludedDeliveryFunctor findNonTouchRange(MagicSystem::kTouch);
        Traverse(findNonTouchRange);
        result = findNonTouchRange.r.uiIndex >= 0xFFFFFFFFu;
    }
    return result;
}
}   // namespace ns_MagicItem_CanBeTrap

// @f4 0x140077930  shared/magic/MagicItem.cpp:147
bool MagicItem_IsSelfTargetedOnly(void* self)
{
    void** vt = *(void***)self;
    int r = ((int(*)(void*))vt[0x358 / 8])(self);
    return r == 0;
}

// @f4 0x140077950  shared/magic/MagicItem.cpp:151
bool MagicItem_IsTouchTargetedOnly(void* self)
{
    void** vt = *(void***)self;
    int r = ((int(*)(void*))vt[0x358 / 8])(self);
    return r == 1;
}

// @f4 0x140077970  shared/magic/MagicItem.cpp:1017
// MagicItem_CanCastUnderwater: 40 bytes.
// Asks the object through vtable slot 107 and reports whether the
// answer falls outside the 2..4 range. The class is not in the shared
// headers yet, so only its vtable pointer is modelled.

struct VTablePredicateObject;

struct VTablePredicateObjectVTable
{
    int (*entries[108])(VTablePredicateObject*);
};

struct VTablePredicateObject
{
    VTablePredicateObjectVTable* vtable;
};

bool MagicItem_CanCastUnderwater(VTablePredicateObject* object)
{
    bool outside = true;
    int result = object->vtable->entries[107](object);
    if (result >= 2 && result <= 4)
    {
        outside = false;
    }
    return outside;
}

// @f4 0x1400779a0  shared/magic/MagicItem.cpp:1043
class MagicItem_IsPermanent_Object
{
public:
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060() = 0;
    virtual void unknown068() = 0;
    virtual void unknown070() = 0;
    virtual void unknown078() = 0;
    virtual void unknown080() = 0;
    virtual void unknown088() = 0;
    virtual void unknown090() = 0;
    virtual void unknown098() = 0;
    virtual void unknown0a0() = 0;
    virtual void unknown0a8() = 0;
    virtual void unknown0b0() = 0;
    virtual void unknown0b8() = 0;
    virtual void unknown0c0() = 0;
    virtual void unknown0c8() = 0;
    virtual void unknown0d0() = 0;
    virtual void unknown0d8() = 0;
    virtual void unknown0e0() = 0;
    virtual void unknown0e8() = 0;
    virtual void unknown0f0() = 0;
    virtual void unknown0f8() = 0;
    virtual void unknown100() = 0;
    virtual void unknown108() = 0;
    virtual void unknown110() = 0;
    virtual void unknown118() = 0;
    virtual void unknown120() = 0;
    virtual void unknown128() = 0;
    virtual void unknown130() = 0;
    virtual void unknown138() = 0;
    virtual void unknown140() = 0;
    virtual void unknown148() = 0;
    virtual void unknown150() = 0;
    virtual void unknown158() = 0;
    virtual void unknown160() = 0;
    virtual void unknown168() = 0;
    virtual void unknown170() = 0;
    virtual void unknown178() = 0;
    virtual void unknown180() = 0;
    virtual void unknown188() = 0;
    virtual void unknown190() = 0;
    virtual void unknown198() = 0;
    virtual void unknown1a0() = 0;
    virtual void unknown1a8() = 0;
    virtual void unknown1b0() = 0;
    virtual void unknown1b8() = 0;
    virtual void unknown1c0() = 0;
    virtual void unknown1c8() = 0;
    virtual void unknown1d0() = 0;
    virtual void unknown1d8() = 0;
    virtual void unknown1e0() = 0;
    virtual void unknown1e8() = 0;
    virtual void unknown1f0() = 0;
    virtual void unknown1f8() = 0;
    virtual void unknown200() = 0;
    virtual void unknown208() = 0;
    virtual void unknown210() = 0;
    virtual void unknown218() = 0;
    virtual void unknown220() = 0;
    virtual void unknown228() = 0;
    virtual void unknown230() = 0;
    virtual void unknown238() = 0;
    virtual void unknown240() = 0;
    virtual void unknown248() = 0;
    virtual void unknown250() = 0;
    virtual void unknown258() = 0;
    virtual void unknown260() = 0;
    virtual void unknown268() = 0;
    virtual void unknown270() = 0;
    virtual void unknown278() = 0;
    virtual void unknown280() = 0;
    virtual void unknown288() = 0;
    virtual void unknown290() = 0;
    virtual void unknown298() = 0;
    virtual void unknown2a0() = 0;
    virtual void unknown2a8() = 0;
    virtual void unknown2b0() = 0;
    virtual void unknown2b8() = 0;
    virtual void unknown2c0() = 0;
    virtual void unknown2c8() = 0;
    virtual void unknown2d0() = 0;
    virtual void unknown2d8() = 0;
    virtual void unknown2e0() = 0;
    virtual void unknown2e8() = 0;
    virtual void unknown2f0() = 0;
    virtual void unknown2f8() = 0;
    virtual void unknown300() = 0;
    virtual void unknown308() = 0;
    virtual void unknown310() = 0;
    virtual void unknown318() = 0;
    virtual void unknown320() = 0;
    virtual void unknown328() = 0;
    virtual void unknown330() = 0;
    virtual uint32_t unknown338() = 0;
};

bool MagicItem_IsPermanent(MagicItem_IsPermanent_Object* object)
{
    uint32_t value = object->unknown338();
    if (value == 1 || value == 4 || value == 10)
        return true;
    return false;
}

// @f4 0x1400779d0  shared/magic/MagicItem.cpp:1035
// Always false (a trivial override).
bool MagicItem_IgnoreResistance()
{
    return false;
}

// @f4 0x1400779e0  shared/magic/MagicItem.cpp:1036
// Always false (a trivial override).
bool MagicItem_IgnoreLOS()
{
    return false;
}

// @f4 0x1400779f0  shared/magic/MagicItem.cpp:1037
// Always false (a trivial override).
bool MagicItem_IsFood()
{
    return false;
}

// @f4 0x140077a00  shared/magic/MagicItem.cpp:1038
// Always false (a trivial override).
bool MagicItem_GetNoAbsorb()
{
    return false;
}

// @f4 0x140077a10  shared/magic/MagicItem.cpp:1039
// Always false (a trivial override).
bool MagicItem_GetNoDualCastModifications()
{
    return false;
}

// @f4 0x140077a20  shared/magic/MagicItem.cpp:467
namespace ns_MagicItem_Load {
enum ChunkID
{
    CHUNK_OBND = 0x444E424F,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414D56,
    CHUNK_DATA = 0x41544144,
    CHUNK_OBTE = 0x4554424F,
    CHUNK_OBLT = 0x544C424F,
    CHUNK_OBML = 0x4C4D424F,
    CHUNK_MODL = 0x4C444F4D,
    CHUNK_MODT = 0x54444F4D,
    CHUNK_STCP = 0x50435453,
    CHUNK_PTRN = 0x4E525450,
    CHUNK_DNAM = 0x4D414E44,
    CHUNK_FULL = 0x4C4C5546,
    CHUNK_EFID = 0x44494645,
    CHUNK_CTDA = 0x41445443,
    CHUNK_KSIZ = 0x5A49534B,
};

class TESFile
{
public:
    uint8_t TESFile_GetTESForm();                                      // form type of the current record
    ChunkID GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
    bool GetChunkData(void* buffer, uint32_t size);             // reads the current chunk

    uint8_t pad000[0x2b0];
    uint16_t m_formVersion; // 2b0
    uint8_t pad2b2[0x2b8 - 0x2b2];
    uint32_t m_chunkSize;   // 2b8
};

class BGSObjectTemplate
{
public:
    void BGSMod_Template_Items_Load(TESFile* file);                            // loads an object template chunk
};


extern __declspec(thread) uint32_t etMemContextS;  // memory context of this thread

struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(etMemContextS) { etMemContextS = type; }
    void Restore() { etMemContextS = m_saved; }
    uint32_t m_saved;
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf005();
    virtual void vf006();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadBoundData(TESFile* file);
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform(TESFile* file);
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void vf032();
    virtual void vf033();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual bool SetFormEditorID(const char* editorID);
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual BGSObjectTemplate* GetObjectTemplate();

    void LoadForm(TESFile* file);                            // loads the record header
    void TESForm_SetInitialized(bool initialized);                         // sets the initialized flag (0x8)
    void LoadVMData(TESFile* file);                            // loads VMAD
    void LoadSoundTagComponent(TESFile* file);                            // loads STCP
    void TESForm_LoadData(TESFile* file, void* data, uint32_t size); // copies the chunk into data

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;      // 14
    uint8_t pad18[0x20 - 0x18];
};


class TESTexture
{
public:
    virtual ~TESTexture();
    void TESTexture_LoadTextureChunk(TESFile* file);                            // loads a texture path

    uint8_t pad08[0x10 - 0x08];
};

class TESFullName
{
public:
    virtual ~TESFullName();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void fn05();
    virtual void fn06();
    virtual void GetFullNameLength();
    virtual const char* GetFullName();                           // slot 8
    void LoadFullNameChunk(TESFile* file);                            // loads FULL

    uint8_t pad08[0x10 - 0x08];
};

class BGSKeywordForm
{
public:
    virtual ~BGSKeywordForm();
    void Load(TESFile* file);                            // loads KSIZ/KWDA

    uint8_t pad08[0x20 - 0x08];
};

class TESBoundObject : public TESForm
{
public:
    uint8_t pad20[0x68 - 0x20];
};

class MagicItem : public TESBoundObject, public TESFullName, public BGSKeywordForm
{
public:
    virtual void vf069();
    virtual void vf070();
    virtual void vf071();
    virtual void vf072();
    virtual void vf073();
    virtual void vf074();
    virtual void vf075();
    virtual void vf076();
    virtual void vf077();
    virtual void vf078();
    virtual void vf079();
    virtual void vf080();
    virtual void vf081();
    virtual void vf082();
    virtual void vf083();
    virtual void vf084();
    virtual void vf085();
    virtual void vf086();
    virtual void vf087();
    virtual void vf088();
    virtual void vf089();
    virtual void vf090();
    virtual void vf091();
    virtual void vf092();
    virtual void vf093();
    virtual void vf094();
    virtual void vf095();
    virtual void vf096();
    virtual void vf097();
    virtual void vf098();
    virtual void vf099();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual uint32_t GetDataChunkID();                           // 124
    virtual void vf125();
    virtual void LoadChunk(TESFile* file, uint32_t chunk);       // 126
    virtual void PostLoadData(TESFile* file);                    // 127
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void LoadData(TESFile* file);                        // 131

    void LoadEffectItemList(TESFile* file, const char* name);          // loads EFID/CTDA
};

class AlchemyItem : public MagicItem
{
public:
    bool Load(TESFile* file);
};

// src: RTTI (AlchemyItem vtable slot 9 = TESForm::Load in the modding community's TESForm layout)
bool AlchemyItem::Load(TESFile* apFile)
{
    LoadForm(apFile);
    ChunkID chunk = apFile->GetTESChunk();
    while (chunk) {
        switch (chunk) {
        case CHUNK_OBND:
            LoadBoundData(apFile);
            break;
        case CHUNK_EDID: {
            FormTypeScope scope(0x62);
            ScrapBuffer buffer;
            buffer.MemoryManager_AutoScrapBuffer_ctor_uint64(apFile->m_chunkSize, 8);
            char* editorID = buffer.m_data;
            apFile->GetChunkData(editorID, apFile->m_chunkSize);
            SetFormEditorID(editorID);
            buffer.MemoryManager_AutoScrapBuffer_dtor();
            scope.Restore();
            break;
        }
        case CHUNK_VMAD:
            LoadVMData(apFile);
            break;
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSObjectTemplate* objectTemplate = GetObjectTemplate();
            if (objectTemplate)
                objectTemplate->BGSMod_Template_Items_Load(apFile);
            break;
        }
        case CHUNK_FULL:
            static_cast<TESFullName*>(this)->LoadFullNameChunk(apFile);
            break;
        case CHUNK_EFID:
        case CHUNK_CTDA:
            LoadEffectItemList(apFile, GetFullName());
            break;
        case CHUNK_KSIZ:
            BGSKeywordForm::Load(apFile);
            break;
        case CHUNK_STCP:
            LoadSoundTagComponent(apFile);
            break;
        case CHUNK_PTRN:
            LoadPreviewTransform(apFile);
            break;
        }
        LoadChunk(apFile, chunk);
        if (chunk == GetDataChunkID()) {
            LoadData(apFile);
            PostLoadData(apFile);
        }
        if (!apFile->NextChunk())
            break;
        chunk = apFile->GetTESChunk();
    }
    return true;
}
}   // namespace ns_MagicItem_Load

// @f4 0x140077cb0  shared/magic/MagicItem.cpp:519
namespace ns_MagicItem_Copy {
struct Source {
    uint8_t unk00[0x98];
    void** elements;
    uint64_t unkA0;
    uint32_t count;
};

struct MagicItem {
    virtual void unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void unk28();
    virtual void unk30();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void unk190();
    virtual void unk198();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void IsBoundAnimObject();
    virtual void GetWaterType();
    virtual void IsAutoCalc();
    virtual void SetAutoCalc();
    virtual void unk270();
    virtual void UnClone3D();
    virtual void IsMarker();
    virtual void IsOcclusionMarker();
    virtual void unk290();
    virtual void IncRef();
    virtual void DecRef();
    virtual void LoadGraphics();
    virtual void CreateInstanceData();
    virtual void GetBaseInstanceData();
    virtual void GetAttachedMarkersVisible();
    virtual void SetAttachedMarkersVisible();
    virtual void QSupportsCountPerInstance();
    virtual void SetObjectVoiceType();
    virtual void GetObjectVoiceType();
    virtual void GetSoundForTag();
    virtual void unk2F0();
    virtual void unk2F8();
    virtual void GetActivateText();
    virtual void CalculateDoFavor();
    virtual void HandleRemoveItemFromContainer();
    virtual void OnRemove3D();
    virtual void OnCheckModels();
    virtual void OnCopyReference();
    virtual void OnFinishScale();
    virtual void GetSpellType();
    virtual void SetCastingType();
    virtual void GetCastingType();
    virtual void SetDelivery();
    virtual void GetDelivery();
    virtual void IsValidDelivery();
    virtual void GetFixedCastDuration();
    virtual void GetRange();
    virtual void IgnoreResistance();
    virtual void IgnoreLOS();
    virtual void IsFood();
    virtual void GetNoAbsorb();
    virtual void GetNoDualCastModifications();
    virtual void GetSkillUsageData();
    virtual void IsPoison();
    virtual void IsMedicine();
    virtual void AdjustCost();
    virtual void GetChargeTime();
    virtual void GetMaxEffectCount();
    virtual void GetAssociatedSkill();
    virtual void IsTwoHanded();
    virtual void GetChunkID();
    virtual void CopyMagicItemData(void* source);
};

extern "C" {
    extern int MemoryManager_Instance_uiinitFence;
    extern uint8_t MemoryManager_Instance_cbuffer[];
    void MemoryManager_UpdateInitState(void* heap, int* state);
    void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);
    void TESForm_CopyAllComponents(MagicItem* owner, Source* source);
    void MagicItem_RemoveAllEffects(MagicItem* owner);
    void* EffectItem_ctor(void* memory, void* element);
    void MagicItem_AddEffect(MagicItem* owner, void* item);
}

// src: PC_PDB_2019 0x140077cb0
void MagicItem_Copy(MagicItem* owner, Source* apCopy)
{
    if (apCopy == 0)
        return;

    TESForm_CopyAllComponents(owner, apCopy);
    owner->CopyMagicItemData(apCopy);
    MagicItem_RemoveAllEffects(owner);

    uint32_t i = 0;
    if (apCopy->count > 0) {
        do {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* item = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x28, 0, false);
            if (item) {
                void* element = apCopy->elements[i];
                item = EffectItem_ctor(item, element);
            }
            MagicItem_AddEffect(owner, item);
            ++i;
        } while (i < apCopy->count);
    }
}
}   // namespace ns_MagicItem_Copy

// @f4 0x140077d70  shared/magic/MagicItem.cpp:544
namespace ns_MagicItem_InitItemImpl {
// src: PC_PDB_2019 0x140077d70

class TESForm;

class EffectItem
{
public:
    void InitItem(TESForm* apForm);
    bool IsHostile();
};

class TESForm
{
public:
    virtual void Unk00() {}

    bool IsInitialized() const { return (m_uiFormFlags >> 3) & 1; }
    void SetInitialized(bool abSet);

    uint64_t m_unk08;       // +0x08
    uint32_t m_uiFormFlags; // +0x10
    uint32_t m_unk14;       // +0x14
};

template <class T>
class BSTArray
{
public:
    T& operator[](uint32_t aiIndex) { return static_cast<T*>(m_kAllocator.data)[aiIndex]; }
    T* Data() { return static_cast<T*>(m_kAllocator.data); }

    BSTArrayHeapAllocator m_kAllocator; // +0x00
    BSTArrayBase m_kBase;               // +0x10
};

class MagicItem : public TESForm
{
public:
    virtual void InitItemImpl();

    uint64_t m_unk18; // +0x18
    uint64_t m_unk20; // +0x20
    uint64_t m_unk28; // +0x28
    uint64_t m_unk30; // +0x30
    uint64_t m_unk38; // +0x38
    uint64_t m_unk40; // +0x40
    uint64_t m_unk48; // +0x48
    uint64_t m_unk50; // +0x50
    uint64_t m_unk58; // +0x58
    uint64_t m_unk60; // +0x60
    uint64_t m_unk68; // +0x68
    uint64_t m_unk70; // +0x70
    uint64_t m_unk78; // +0x78
    uint64_t m_unk80; // +0x80
    uint64_t m_unk88; // +0x88
    uint64_t m_unk90; // +0x90

    BSTArray<EffectItem*> m_kEffects; // +0x98
    int32_t m_iHostileCount;          // +0xb0
};

void MagicItem::InitItemImpl()
{
    if (IsInitialized())
        return;

    m_iHostileCount = 0;
    for (uint32_t i = 0; i < m_kEffects.m_kBase.size; ++i)
    {
        if (m_kEffects[i])
        {
            m_kEffects[i]->InitItem(this);
            if (m_kEffects.Data()[i]->IsHostile())
                ++m_iHostileCount;
        }
    }

    if (m_kEffects.m_kBase.size != 0)
    {
        typedef void (__fastcall * MagicItemVirtual)(MagicItem*);
        MagicItemVirtual* const vtable = *reinterpret_cast<MagicItemVirtual**>(this);
        vtable[0x358 / 8](this);
    }

    SetInitialized(true);
}
}   // namespace ns_MagicItem_InitItemImpl

// @f4 0x140077fe0  shared/magic/MagicItem.cpp:166
struct I {
    virtual bool f0();
    virtual bool f1();
    virtual bool f2();
    virtual bool f3();
    virtual bool f4();
    virtual bool f5();
    virtual bool f6();
    virtual bool f7();
    virtual bool f8();
    virtual bool f9();
    virtual bool f10();
    virtual bool f11();
    virtual bool f12();
    virtual bool f13();
    virtual bool f14();
    virtual bool f15();
    virtual bool f16();
    virtual bool f17();
    virtual bool f18();
    virtual bool f19();
    virtual bool f20();
    virtual bool f21();
    virtual bool f22();
    virtual bool f23();
    virtual bool f24();
    virtual bool f25();
    virtual bool f26();
    virtual bool f27();
    virtual bool f28();
    virtual bool f29();
    virtual bool f30();
    virtual bool f31();
    virtual bool f32();
    virtual bool f33();
    virtual bool f34();
    virtual bool f35();
    virtual bool f36();
    virtual bool f37();
    virtual bool f38();
    virtual bool f39();
    virtual bool f40();
    virtual bool f41();
    virtual bool f42();
    virtual bool f43();
    virtual bool f44();
    virtual bool f45();
    virtual bool f46();
    virtual bool f47();
    virtual bool f48();
};

extern void* TESForm_GetFormByNumericID();
extern char MagicItem_RTTI_Type_Descriptor;
extern char TESForm_RTTI_Type_Descriptor;

void* MagicItem_GetMagicItemByNumericID()
{
    void* obj = TESForm_GetFormByNumericID();
    if (!obj)
        goto done;
    I* p = (I*)obj;
    if (!p->f48())
        goto done;
    return __RTDynamicCast(obj, 0, &TESForm_RTTI_Type_Descriptor, &MagicItem_RTTI_Type_Descriptor, 0);
done:
    return nullptr;
}

// @f4 0x140078040  shared/magic/MagicItem.cpp:181
namespace ns_MagicItem_GetAVEffect {
struct EffectSetting { char pad0[0x73]; uint8_t flags; char pad1[0x6c]; void* extra; };
struct Entry { char pad[0x10]; EffectSetting* part; };
float EffectItem_GetCost(const void* entry, void* context);   // GetAdjustedNonnegativeAmount

class MagicItem {
public:
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual void d6();
    virtual void d7();
    virtual void d8();
    virtual void d9();
    virtual void d10();
    virtual void d11();
    virtual void d12();
    virtual void d13();
    virtual void d14();
    virtual void d15();
    virtual void d16();
    virtual void d17();
    virtual void d18();
    virtual void d19();
    virtual void d20();
    virtual void d21();
    virtual void d22();
    virtual void d23();
    virtual void d24();
    virtual void d25();
    virtual void d26();
    virtual void d27();
    virtual void d28();
    virtual void d29();
    virtual void d30();
    virtual void d31();
    virtual void d32();
    virtual void d33();
    virtual void d34();
    virtual void d35();
    virtual void d36();
    virtual void d37();
    virtual void d38();
    virtual void d39();
    virtual void d40();
    virtual void d41();
    virtual void d42();
    virtual void d43();
    virtual void d44();
    virtual void d45();
    virtual void d46();
    virtual void d47();
    virtual void d48();
    virtual void d49();
    virtual void d50();
    virtual void d51();
    virtual void d52();
    virtual void d53();
    virtual void d54();
    virtual void d55();
    virtual void d56();
    virtual void d57();
    virtual void d58();
    virtual void d59();
    virtual void d60();
    virtual void d61();
    virtual void d62();
    virtual void d63();
    virtual void d64();
    virtual void d65();
    virtual void d66();
    virtual void d67();
    virtual void d68();
    virtual void d69();
    virtual void d70();
    virtual void d71();
    virtual void d72();
    virtual void d73();
    virtual void d74();
    virtual void d75();
    virtual void d76();
    virtual void d77();
    virtual void d78();
    virtual void d79();
    virtual void d80();
    virtual void d81();
    virtual void d82();
    virtual void d83();
    virtual void d84();
    virtual void d85();
    virtual void d86();
    virtual void d87();
    virtual void d88();
    virtual void d89();
    virtual void d90();
    virtual void d91();
    virtual void d92();
    virtual void d93();
    virtual void d94();
    virtual void d95();
    virtual void d96();
    virtual void d97();
    virtual void d98();
    virtual void d99();
    virtual void d100();
    virtual void d101();
    virtual void d102();
    virtual void d103();
    virtual void d104();
    virtual void d105();
    virtual void d106();
    virtual int Mode();
    char pad[0x98 - 8];
    Entry** entries;
    char pad2[0x8];
    uint32_t listOfEffects_iSize;
    char pad3[0xb8 - 0xac];
    EffectSetting* pAVEffectSetting;          // 0xb8
    EffectSetting* MagicItem_GetAVEffect();
};

// Returns the cached part, first picking the entry with the largest adjusted amount (skipping flagged parts and,
// in mode 2, parts without extra data).
EffectSetting* MagicItem::MagicItem_GetAVEffect()
{
    if (!pAVEffectSetting)
    {
        Entry* best = 0;
        int bestAmount = 0x80000000;
        bool mode2 = Mode() == 2;
        for (uint32_t i = 0; i < listOfEffects_iSize; ++i)
        {
            int amount = (int)EffectItem_GetCost(entries[i], 0);
            EffectSetting* p = entries[i]->part;
            if (!(p->flags & 1) && amount > bestAmount && (!mode2 || p->extra != 0))
            {
                best = entries[i];
                bestAmount = amount;
            }
        }
        pAVEffectSetting = best ? best->part : 0;
    }
    return pAVEffectSetting;
}
}   // namespace ns_MagicItem_GetAVEffect

// @f4 0x140078140  shared/magic/MagicItem.cpp:327
namespace ns_MagicItem_Preload {
extern const unsigned char PreloadCountVisitor_vftable[];
extern const unsigned char PreloadModelsVisitor_vftable[];
extern const unsigned char BSAutoQueuedResourceCollection_vftable_AnimationSystemUtils[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern "C" __declspec(thread) int etMemContextS;

// Saves the thread-local allocation tag for the duration of the preload.
struct AllocationTagScope {
    int saved;
    AllocationTagScope(int aTag) : saved(etMemContextS) { etMemContextS = aTag; }
};

extern "C" {
// MagicItem::GetAVEffect  // src: PC_PDB_2019 0x140078040
void* MagicItem_GetAVEffect(void* aItem);
// MagicItem::ForAllPreloadables  // src: PC_PDB_2019 0x1400783c0
void MagicItem_ForAllPreloadables(void* aItem, void* aVisitor);
// `anonymous namespace'::QueuedMagicItem::QueuedMagicItem  // src: PC_PDB_2019 0x14007a000
void* QueuedMagicItem_ctor(void* aMemory, void* aItem, void* aEffect);
// MemoryManager::Allocate  // src: PC_PDB_2019 0x141b0efd0
void* MemoryManager_Allocate(void* aPool, unsigned aSize, unsigned aAlign, bool aClear);
// MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
void MemoryManager_UpdateInitState(void* aBuffer, void* aFence);
// QueuedFile::QueueMe  // src: PC_PDB_2019 0x141ca7d50
void QueuedFile_QueueMe(void* aFile);
}

struct QueuedFile {
    virtual void Release(int) = 0;   // vtable slot 0
    unsigned char pad08[7];
    unsigned char priority;          // 0x0f
    unsigned char pad10[0x20];
    volatile long iRefCount;         // 0x30
};

struct PreloadCountVisitor {
    const unsigned char* vftable;    // 0x00
    unsigned int uiCount;            // 0x08
};

struct PreloadModelsVisitor {
    const unsigned char* vftable;    // 0x00
    void* pQueued;                   // 0x08
};

struct QueuedResourceCollection {
    const unsigned char* vftable;    // 0x00
    QueuedFile* pCollection;         // 0x08
    void* pParent;                   // 0x10
    int ePriority;                   // 0x18
};

struct MagicItem {
    unsigned char pad[0xc0];
    volatile long uiPreloadCount;    // 0xc0
    unsigned char pad2[4];           // 0xc4
    QueuedFile* pPreloadedItem;      // 0xc8

    void Preload();  // src: PC_PDB_2019 0x140078140
};


void MagicItem::Preload()
{
    PreloadCountVisitor counter;
    PreloadModelsVisitor visitor;
    QueuedResourceCollection queued;

    counter.vftable = PreloadCountVisitor_vftable;
    counter.uiCount = 0;
    MagicItem_ForAllPreloadables(this, &counter);

    if (counter.uiCount != 0)
    {
        _InterlockedIncrement(&this->uiPreloadCount);
        if (this->pPreloadedItem == nullptr)
        {
            AllocationTagScope scope(0x57);

            void* aveEffect = MagicItem_GetAVEffect(this);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

            void* memory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0xf0, 0, false);
            QueuedFile* queuedFile;
            if (memory != nullptr)
                queuedFile = (QueuedFile*)QueuedMagicItem_ctor(memory, this, aveEffect);
            else
                queuedFile = nullptr;

            queued.pCollection = queuedFile;
            queued.vftable = BSAutoQueuedResourceCollection_vftable_AnimationSystemUtils;
            if (queuedFile != nullptr)
                _InterlockedIncrement(&queuedFile->iRefCount);

            QueuedFile* previous = this->pPreloadedItem;
            queued.pParent = nullptr;
            queued.ePriority = queuedFile->priority;
            if (queuedFile != previous)
            {
                _InterlockedIncrement(&queuedFile->iRefCount);
                this->pPreloadedItem = queuedFile;
                if (previous != nullptr)
                {
                    long remaining = _InterlockedDecrement(&previous->iRefCount);
                    if (remaining == 0)
                        previous->Release(1);
                }
            }

            visitor.vftable = PreloadModelsVisitor_vftable;
            visitor.pQueued = &queued;
            MagicItem_ForAllPreloadables(this, &visitor);

            queued.vftable = BSAutoQueuedResourceCollection_vftable_AnimationSystemUtils;
            if (queued.pCollection != nullptr)
            {
                QueuedFile_QueueMe(queued.pCollection);
                QueuedFile* released = queued.pCollection;
                if (released != nullptr)
                {
                    long remaining = _InterlockedDecrement(&released->iRefCount);
                    if (remaining == 0)
                        released->Release(1);
                }
            }

            etMemContextS = scope.saved;
        }
    }
}
}   // namespace ns_MagicItem_Preload

// @f4 0x140078300  shared/magic/MagicItem.cpp:358
uint8_t MagicItem_IsLoaded(void* self) {
    void* p = *(void* *)&((fields::MagicItem *)self)->spPreloadedItem_pPtr;
    if (p) return *(int*)((char*)p + 0x34) == 5;
    return 0;
}

// @f4 0x140078320  shared/magic/MagicItem.cpp:365
bool MagicItem_IsLoading(void* self) {
    void* p = *(void* *)&((fields::MagicItem *)self)->spPreloadedItem_pPtr;
    return p == nullptr ? false : *(int*)((char*)p + 0x34) != 5;
}

// @f4 0x140078340  shared/magic/MagicItem.cpp:373
struct InterlockedWord4Atc0 {
    uint8_t precedingFields[192];
    volatile long value;
};
struct InterlockedWord4At30 {
    uint8_t precedingFields[48];
    volatile long value;
};
class DispatchInterface_65 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
uint64_t IOManager_CancelTask(uint64_t, uint64_t, uint32_t);

extern uint64_t pIOManager_2;

struct ObservedLayout1 {
    uint8_t unknown0[192];
    uint32_t fieldc0;
    uint8_t unknownc4[4];
    uint64_t fieldc8;
};

void MagicItem_Unload(ObservedLayout1* typed1)
{
    const uint32_t value61 = typed1->fieldc0;
    if (!(value61 <= 0)) {
        const uint32_t atomicValue181 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4Atc0*>(reinterpret_cast<uintptr_t>(typed1))->value));
        if (!(atomicValue181 != 0)) {
            const uint64_t value321 = typed1->fieldc8;
            if (!(value321 == 0)) {
                const uint64_t value441 = pIOManager_2;
                if (!(value441 == 0)) {
                    IOManager_CancelTask(value441, value321, 0);
                }
                const uint64_t value641 = typed1->fieldc8;
                if (!(value641 == 0)) {
                    typed1->fieldc8 = 0;
                    const uint32_t atomicValue871 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At30*>(value641)->value));
                    if (!(atomicValue871 != 0)) {
                        const uint64_t value931 = *reinterpret_cast<const uint64_t*>(value641);
                        reinterpret_cast<DispatchInterface_65*>(value641)->Invoke(1);
                    }
                }
            }
        }
    }
}

// @f4 0x1400783c0  shared/magic/MagicItem.cpp:220
namespace ns_MagicItem_ForAllPreloadables {
struct TESModel {
  void *methods;
  BSFixedString path;
};
struct ArtBase {
  char formAndKeywords[0x88];
};
struct BGSArtObject : ArtBase, TESModel {};
struct BoundBase {
  char boundAndName[0x78];
};
struct BoundModel : BoundBase, TESModel {};
struct AssociatedForm {
  char header[0x1a];
  unsigned char type;
  char boundState[0x65];
  BSFixedString path;
};
struct ReferenceEffect {
  char form[0x20];
  BGSArtObject *art;
};
class TESEffectShader;
struct BGSDualCastData {
  char form[0x68];
  BoundModel *Data_pProjectile;
  BoundModel *explosion;
  TESEffectShader* Data_pEffectShader;
  BGSArtObject *hitArt;
};
class ActorValueInfo;
struct EffectSetting {
  char formAndComponents[0x70];
  unsigned flags;
  float baseCost;
  AssociatedForm *associatedForm;
  char effectParameters[0x50];
  int archetype;
  ActorValueInfo* primaryAV;
  BoundModel *projectile;
  BoundModel *explosion;
  int casting, delivery;
  ActorValueInfo* secondaryAV;
  BGSArtObject *castingArt;
  BGSArtObject *hitArt;
  BGSImpactDataSet* impact;
  float skillMultiplier;
  BGSDualCastData *dualCast;
  float dualScale;
  BGSArtObject *enchantArt;
  ReferenceEffect *hitVisuals;
  bool usesAssociatedModel() const { return ((flags >> 18) & 1) != 0; }
  BGSArtObject *visual() const { return hitVisuals ? hitVisuals->art : hitArt; }
};
struct EffectItem {
  float magnitude;
  int area, duration;
  EffectSetting *setting;
};
struct MagicItem;
struct MagicMethods {
  void (*formMethods[0x67])();
  unsigned (*getSpellType)(MagicItem *);
  void (*castingMethods[3])();
  unsigned (*getDelivery)(MagicItem *);
};
struct MagicItem {
  MagicMethods *methods;
  char formData[0x90];
  EffectItem **effects;
  size_t capacity;
  unsigned count;
};
struct PreloadableVisitor {
  virtual void visit(TESModel *) = 0;
  virtual void visitForm(AssociatedForm *) = 0;
};
extern EffectSetting *MagicItem_GetAVEffect(MagicItem *);
extern bool MagicItem_HasAreaEffect(MagicItem *);
extern unsigned BSFixedString_QLength(const BSFixedString *);
extern int EffectArchetypes_GetAssociatedFormType(int);
void MagicItem_ForAllPreloadables(MagicItem *magic, PreloadableVisitor *arVisitor) {
  EffectSetting *main = MagicItem_GetAVEffect(magic);
  unsigned type = magic->methods->getSpellType(magic);
  bool restricted = type == 1 || type == 4 || type == 10;
  bool explosion = MagicItem_HasAreaEffect(magic);
  bool aimed = magic->methods->getDelivery(magic) == 2;
  if (main) {
    if (main->visual() && BSFixedString_QLength(&main->visual()->path))
      arVisitor->visit(main->visual());
    if (!restricted) {
      if (main->castingArt && BSFixedString_QLength(&main->castingArt->path))
        arVisitor->visit(main->castingArt);
      if (aimed && main->projectile)
        arVisitor->visit(main->projectile);
      if (explosion && main->explosion)
        arVisitor->visit(main->explosion);
      if (main->dualCast) {
        if (aimed && main->dualCast->Data_pProjectile)
          arVisitor->visit(main->dualCast->Data_pProjectile);
        if (explosion && main->dualCast->explosion)
          arVisitor->visit(main->dualCast->explosion);
        if (main->dualCast->hitArt &&
            BSFixedString_QLength(&main->dualCast->hitArt->path))
          arVisitor->visit(main->dualCast->hitArt);
      }
    }
  }
  if (!restricted)
    for (unsigned i = 0; i < magic->count; ++i) {
      EffectSetting *e = magic->effects[i]->setting;
      if (EffectArchetypes_GetAssociatedFormType(e->archetype)) {
        AssociatedForm *form = e->associatedForm;
        if (form && e->usesAssociatedModel() && form->type == 0x2b &&
            BSFixedString_QLength(&form->path))
          arVisitor->visitForm(form);
      }
    }
}
}   // namespace ns_MagicItem_ForAllPreloadables

// @f4 0x140078670  shared/magic/MagicItem.cpp:1056
// Always false (a trivial override).
bool MagicItem_GetSkillUsageData()
{
    return false;
}

// @f4 0x140078680  shared/magic/MagicItem.cpp:580
namespace ns_MagicItem_AddEffect {
class BSTArrayHeapAllocator {  // src: RTTI
public:
    void** data;
    uint32_t capacity;
};



uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* functor, uint32_t capacity, uint32_t elemSize);
bool EffectItem_IsUsageMonitorEffect(void* item);
void* MagicItem_GetUsageMonitorEffect(void* owner);
bool EffectItem_IsHostile(void* item);

struct ItemArray {  // src: reasoned
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

struct Block64 {  // src: reasoned
    uint64_t u0, u1, u2, u3, u4, u5, u6, u7;
};

struct MagicItem {  // src: reasoned
    Block64 blk00;
    Block64 blk40;
    uint64_t unk80;
    uint64_t pKeywordsA;
    uint64_t unk90;
    ItemArray items;
    uint32_t iHostileCount;
    uint32_t unkB4;
    uint64_t pAVEffectSetting;

    void MagicItem_AddEffect(EffectItem* item);  // src: reasoned
};

void MagicItem::MagicItem_AddEffect(EffectItem* apEffect) {
    if (!apEffect) {
        return;
    }
    if (EffectItem_IsUsageMonitorEffect(apEffect) && MagicItem_GetUsageMonitorEffect(this) != nullptr) {
        return;
    }
    if (items.base.size >= 0xff) {
        return;
    }
    ItemArray* arr = &items;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&arr->alloc);
    uint32_t idx = BSTArrayBase_AddUninitialized(&arr->base, &functor, arr->alloc.capacity, sizeof(void*));
    if (idx != static_cast<uint32_t>(-1)) {
        void** slot = &arr->alloc.data[idx];
        if (slot) {
            *slot = apEffect;
        }
    }
    if (EffectItem_IsHostile(apEffect)) {
        ++iHostileCount;
    }
    pAVEffectSetting = 0;
}
}   // namespace ns_MagicItem_AddEffect

// @f4 0x140078870  shared/magic/MagicItem.cpp:734
bool MagicItem_IsDisabled(void* self) {
    uint32_t n = ((fields::MagicItem *)self)->listOfEffects_iSize;
    for (uint32_t i = 0; i < n; i++) {
        void* e = (*(void** *)&((fields::MagicItem *)self)->listOfEffects_pBuffer)[i];
        if (e) {
            void* obj = *(void**)((char*)e + 0x10);
            if (*(uint8_t*)((char*)obj + 0x73) & 1) return true;
        }
    }
    return false;
}

// @f4 0x1400788b0  shared/magic/MagicItem.cpp:636
namespace ns_MagicItem_HasEffect_EffectItem {
// src: RTTI
class EffectSetting;

// One effect of a magic item: magnitude, area, duration and the base effect.  src: RTTI (class name)
struct EffectItem
{
    float magnitude;               // 00
    uint32_t area;                 // 04
    uint32_t duration;             // 08
    EffectSetting* effectSetting;  // 10
};

// Return value of the traversal functors: stop or go on with the next effect.
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};

// src: RTTI (vtable)
class MagicItemTraversalFunctor
{
public:
    MagicItemTraversalFunctor() : result() {}

    // Slot 0 is the scalar deleting destructor. It is modelled as a plain virtual: a virtual destructor would give the
    // stack functor below an unwind frame that the game's code does not have.
    virtual MagicItemTraversalFunctor* DeleteThis(uint32_t flags);
    virtual ForEachResult operator()(EffectItem* effect) throw() = 0;

    struct Result
    {
        int32_t index;  // 00
        uint32_t unk04; // 04
    };
    Result result;  // 08
};

// Visits effects until IsMatch says yes and remembers the index of that effect.  src: RTTI (vtable)
class MagicItemFindFunctor : public MagicItemTraversalFunctor
{
public:
    MagicItemFindFunctor() : currentIndex(0) { result.index = -1; }
    virtual ForEachResult operator()(EffectItem* effect) throw();
    virtual bool IsMatch(EffectItem* effect) = 0;

    bool Found() const { return (uint32_t)result.index < 0xFFFFFFFF; }

    uint32_t currentIndex;  // 10
};

// Finds one given effect item.  src: RTTI (vtable)
class FindEqualsFunctor : public MagicItemFindFunctor
{
public:
    FindEqualsFunctor(EffectItem* effect) : effect(effect) {}
    virtual bool IsMatch(EffectItem* item);

    EffectItem* effect;  // 18
};

// Base effect (src: RTTI). The flag tested here is bit 24 of the flags word at +0x70 (byte +0x73, bit 0).
class EffectSetting
{
public:
    bool IsFlagSet() const { return (*((const uint8_t*)this + 0x73) & 1) != 0; }
};

// src: RTTI
class MagicItem
{
public:
    bool HasEffectItem(EffectItem* effect);
};

// src: reasoned name. Returns whether the effect item is in this item's effect list (BSTArray<EffectItem*> at +0x98) searched with FindEqualsFunctor
bool MagicItem::HasEffectItem(EffectItem* apEffect)
{
    if (apEffect->effectSetting->IsFlagSet())
        return false;

    FindEqualsFunctor findEffect(apEffect);
    MagicItemTraversalFunctor& visitor = findEffect;
    BSTArrayHeapAllocator& effects = *(BSTArrayHeapAllocator*)(this + 0x98);
    BSTArrayBase& effectCount = *(BSTArrayBase*)(this + 0xA8);

    EffectItem** it = !effectCount.size ? 0 : (EffectItem**)effects.data;
    EffectItem** end = !effectCount.size ? 0 : (EffectItem**)effects.data + effectCount.size;
    for (; it != end; ++it) {
        if (visitor(*it) != kContinue)
            break;
    }
    return findEffect.Found();
}
}   // namespace ns_MagicItem_HasEffect_EffectItem

// @f4 0x140078970  shared/magic/MagicItem.cpp:651
namespace ns_MagicItem_HasEffect_EffectSetting {
struct EffectSetting {
    char unk00[0x73];
    uint8_t flags;
};

struct Entry {
    char unk00[0x10];
    EffectSetting* obj;
};

class MagicItem {
public:
    char unk00[0x98];
    Entry** listOfEffects_pBuffer;
    char unkA0[8];
    uint32_t listOfEffects_iSize;

    // src: named from layout; searches the array for the given object
    bool MagicItem_HasEffect_EffectSetting(const EffectSetting* a2);
};

bool MagicItem::MagicItem_HasEffect_EffectSetting(const EffectSetting* apSetting) {
    bool found = false;
    uint32_t n = listOfEffects_iSize;
    for (uint32_t i = 0; i < n && !found; ++i) {
        Entry* e = listOfEffects_pBuffer[i];
        if (e) {
            EffectSetting* o = e->obj;
            if (o == apSetting && !(o->flags & 1))
                found = true;
        }
    }
    return found;
}
}   // namespace ns_MagicItem_HasEffect_EffectSetting

// @f4 0x1400789e0  shared/magic/MagicItem.cpp:664
bool MagicItem_HasEffect_EffectFlag(void* self, uint32_t mask) {
    uint32_t n = ((fields::MagicItem *)self)->listOfEffects_iSize;
    for (uint32_t i = 0; i < n; i++) {
        void* e = (*(void** *)&((fields::MagicItem *)self)->listOfEffects_pBuffer)[i];
        if (e) {
            void* obj = *(void**)((char*)e + 0x10);
            uint32_t flags = *(uint32_t*)((char*)obj + 0x70);
            uint8_t hi = (uint8_t)(flags >> 24);
            if ((flags & mask) != 0 && !(hi & 1)) return true;
        }
    }
    return false;
}

// @f4 0x140078a30  shared/magic/MagicItem.cpp:676
bool MagicItem_HasEffect_EffectArchetypes(void* self, int id) {
    uint32_t n = ((fields::MagicItem *)self)->listOfEffects_iSize;
    for (uint32_t i = 0; i < n; i++) {
        void* e = (*(void** *)&((fields::MagicItem *)self)->listOfEffects_pBuffer)[i];
        if (e) {
            void* obj = *(void**)((char*)e + 0x10);
            if (*(int*)((char*)obj + 0xd0) == id) return true;
        }
    }
    return false;
}

// @f4 0x140078a80  shared/magic/MagicItem.cpp:688
namespace ns_MagicItem_HasScript {
// src: PC_PDB_2019 0x140078a80 (declaration types; members are read and written at byte offsets)

class Script;

class EffectSetting {
public:
    uint8_t unk00[0x70];
    uint32_t flags;  // 70

    bool GetFlag24() const { return (flags & 0x1000000) != 0; }
};

class EffectItem {
public:
    uint8_t unk00[0x10];
    EffectSetting* effectSetting;  // 10

    Script* GetScript();
};

// BSTArray<EffectItem*>
struct EffectArray : BSTArrayHeapAllocator, BSTArrayBase
{
    EffectItem** GetItems() { return static_cast<EffectItem**>(data); }
    EffectItem*& operator[](uint32_t index) { return GetItems()[index]; }
};

class MagicItem {
public:
    bool HasScript(Script* script);

    uint8_t unk00[0x98];
    EffectArray listOfEffects;  // 98
};

bool MagicItem::HasScript(Script* apScript)
{
    for (uint32_t i = 0; i < listOfEffects.size; ++i) {
        if (listOfEffects[i] && listOfEffects[i]->GetScript() == apScript && !listOfEffects[i]->effectSetting->GetFlag24()) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_MagicItem_HasScript

// @f4 0x140078b20  shared/magic/MagicItem.cpp:699
namespace ns_MagicItem_HasAreaEffect {
// src: PC_PDB_2019 0x140078b20 (declaration types; members are read and written at byte offsets)

class EffectSetting {
public:
    uint8_t unk00[0x70];
    uint32_t flags;  // 70

    bool GetFlag24() const { return (flags & 0x1000000) != 0; }
};

class EffectItem {
public:
    uint8_t unk00[0x10];
    EffectSetting* effectSetting;  // 10

    int32_t GetArea() const;
};

// BSTArray<EffectItem*>
struct EffectArray : BSTArrayHeapAllocator, BSTArrayBase
{
    EffectItem** GetItems() { return static_cast<EffectItem**>(data); }
    EffectItem*& operator[](uint32_t index) { return GetItems()[index]; }
};

class MagicItem {
public:
    bool HasAreaEffect();

    uint8_t unk00[0x98];
    EffectArray listOfEffects;  // 98
};

bool MagicItem::HasAreaEffect()
{
    for (uint32_t i = 0; i < listOfEffects.size; ++i) {
        if (listOfEffects[i] && listOfEffects[i]->GetArea() > 0 && !listOfEffects[i]->effectSetting->GetFlag24()) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_MagicItem_HasAreaEffect

// @f4 0x140078bb0  shared/magic/MagicItem.cpp:711
namespace ns_MagicItem_HasActorValueEffect {
extern "C" bool EffectArchetypes_IsFlagSet(uint32_t a, int b);

struct MagicItem {
    uint8_t unk00[0x98];
    void** listOfEffects_pBuffer;
    uint8_t unk_a0[8];
    uint32_t listOfEffects_iSize;
};

struct Sub {
    uint8_t unk00[0x10];
    uint8_t* unk10;
};

struct Inner {
    uint8_t unk00[0x73];
    uint8_t unk73;
    uint8_t unk74[0x64];
    void* unk_d8;
    uint8_t unk_e0[0x18];
    void* unk_f8;
};

extern "C" bool MagicItem_HasActorValueEffect(MagicItem* self, void* arWhichActorValue)
{
    uint32_t i = 0;
    if (self->listOfEffects_iSize > 0) {
        do {
            void** arr = self->listOfEffects_pBuffer;
            Sub* sub = static_cast<Sub*>(arr[i]);
            if (sub != nullptr) {
                Inner* inner = reinterpret_cast<Inner*>(sub->unk10);
                if (EffectArchetypes_IsFlagSet(*reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(inner) + 0xd0), 2)) {
                    void** arr2 = self->listOfEffects_pBuffer;
                    Sub* sub2 = static_cast<Sub*>(arr2[i]);
                    Inner* inner2 = reinterpret_cast<Inner*>(sub2->unk10);
                    if ((inner2->unk73 & 1) == 0) {
                        if (arWhichActorValue == inner2->unk_d8 || arWhichActorValue == inner2->unk_f8) {
                            return true;
                        }
                    }
                }
            }
            ++i;
        } while (i < self->listOfEffects_iSize);
    }
    return false;
}
}   // namespace ns_MagicItem_HasActorValueEffect

// @f4 0x140078c70  shared/magic/MagicItem.cpp:812
namespace ns_MagicItem_HasSummonedActorEffect {
extern "C" uint32_t EffectArchetypes_GetAssociatedFormType(uint32_t value);

// src: reasoned name from the classification of each non-null entry's associated object.
bool HasEntryOfType2D(const void* owner)
{
    const uint8_t* bytes = static_cast<const uint8_t*>(owner);
    const BSTArrayHeapAllocator* allocator =
        reinterpret_cast<const BSTArrayHeapAllocator*>(bytes + 0x98);
    const BSTArrayBase* array =
        reinterpret_cast<const BSTArrayBase*>(bytes + 0xA8);

    for (uint32_t index = 0; index < array->size; ++index) {
        const uint8_t* entry = static_cast<const uint8_t* const*>(allocator->data)[index];
        if (entry) {
            const uint8_t* object = *reinterpret_cast<const uint8_t* const*>(entry + 0x10);
            if (object && EffectArchetypes_GetAssociatedFormType(*reinterpret_cast<const uint32_t*>(object + 0xD0)) == 0x2D)
                return true;
        }
    }

    return false;
}
}   // namespace ns_MagicItem_HasSummonedActorEffect

// @f4 0x140078cf0  shared/magic/MagicItem.cpp:744
namespace ns_MagicItem_RemoveAllEffects {
extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;


extern void EffectItem_dtor(EffectItem* effect);
extern void MemoryManager_UpdateInitState(char* buffer, uint32_t* initFence);
extern void MemoryManager_Deallocate(char* buffer, void* memory, bool aligned);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index)
    {
        return static_cast<T*>(this->data)[index];
    }

    void Clear()
    {
        if (this->data)
        {
            this->Deallocate();
            this->size = 0;
        }
    }
};

struct TESBoundObject
{
    uint64_t unk00;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t ObjectTemplate_ItemA_pBuffer;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t PreviewTransform_pTransform;
    uint64_t SoundTagComponent;
};



class MagicItem : public TESBoundObject, public TESFullName, public BGSKeywordForm
{
public:
    BSTArray<EffectItem*, BSTArrayHeapAllocator> listOfEffects;

    void RemoveAllEffects();
};

// src: PC_PDB_2019 0x140078cf0
void MagicItem::RemoveAllEffects()
{
    for (uint32_t i = 0; i < listOfEffects.size; ++i)
    {
        EffectItem* effect = listOfEffects[i];
        if (effect)
        {
            EffectItem_dtor(effect);
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, effect, false);
        }
    }
    listOfEffects.Clear();
}
}   // namespace ns_MagicItem_RemoveAllEffects

// @f4 0x140078da0  shared/magic/MagicItem.cpp:755
namespace ns_MagicItem_GetCost {
// src: PC_PDB_2019 0x140078da0

class TESForm;

// The per-effect mist flags that live in the setting's flag dword.
struct EffectSettingData
{
    unsigned int b0 : 1;
    unsigned int b1 : 1;
    unsigned int b2 : 1;
    unsigned int b3 : 1;
    unsigned int b4 : 1;
    unsigned int b5 : 1;
    unsigned int b6 : 1;
    unsigned int b7 : 1;
    unsigned int b8 : 1;
    unsigned int noDuration : 1;
    unsigned int noMagnitude : 1;
    unsigned int noArea : 1;
    unsigned int b12 : 1;
    unsigned int b13 : 1;
    unsigned int b14 : 1;
    unsigned int b15 : 1;
    unsigned int b16 : 1;
    unsigned int b17 : 1;
    unsigned int b18 : 1;
    unsigned int b19 : 1;
    unsigned int b20 : 1;
    unsigned int b21 : 1;
    unsigned int b22 : 1;
    unsigned int b23 : 1;
    unsigned int noCost : 1;
    unsigned int b25 : 1;
    unsigned int b26 : 1;
    unsigned int b27 : 1;
    unsigned int b28 : 1;
    unsigned int b29 : 1;
    unsigned int b30 : 1;
    unsigned int b31 : 1;
};

class EffectSetting
{
public:
    uint64_t unk00;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t strFullName_StringData_pData;
    uint64_t unk30;
    uint64_t pMenuDispObject;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t pKeywordsA;
    uint64_t unk58;
    uint64_t pFilterValidationFunction;
    uint64_t pFilterValidationItem;
    EffectSettingData flags;  // 0x70
};


class EffectItem
{
public:
    EffectItemData data;
    uint32_t unk0C;
    EffectSetting* pEffectSetting;  // 0x10
};

// What MagicItem::GetData exposes.
class MagicItemData
{
public:
    int iCost;
    unsigned int uiFlags;
};

class TESForm
{
public:
    virtual void Unk00() {}

    uint64_t SourceFiles_pArray;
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
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t aiIndex) const { return Data()[aiIndex]; }
    T* Data() const { return static_cast<T*>(Allocator::data); }
};

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    volatile long refCount;  // 0x08
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apForm, TBO_InstanceData* apData);

    TESForm* pForm;                   // 0x00
    TBO_InstanceData* spInstance;     // 0x08
};

class BGSEntryPoint
{
public:
    enum ENTRY_POINT
    {
        kEntryPoint_Cost = 0x26
    };

    static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor* apActor, ...);
};

float GetAdjustedNonnegativeAmount(const void* apEffect, void* apActor);

class MagicItem : public TESForm
{
public:
    typedef int (__fastcall* GetTypeFn)(const MagicItem*);
    typedef MagicItemData* (__fastcall* GetDataFn)(const MagicItem*);
    typedef void (__fastcall* AdjustCostFn)(const MagicItem*, float*, Actor*);

    float GetCost(Actor* apActor) const;

    int GetType() const
    {
        return (*reinterpret_cast<GetTypeFn const* const*>(this))[0x338 / 8](this);
    }

    MagicItemData* GetData() const
    {
        return (*reinterpret_cast<GetDataFn const* const*>(this))[0x400 / 8](this);
    }

    void AdjustCost(float* apResult, Actor* apActor) const
    {
        (*reinterpret_cast<AdjustCostFn const* const*>(this))[0x3B8 / 8](this, apResult, apActor);
    }

    BSTArray<EffectItem*, BSTArrayHeapAllocator> listOfEffects;  // 0x98
};

float MagicItem::GetCost(Actor* apActor) const
{
    float resultcost = 0.0f;

    Actor* instance = apActor;
    int32_t type = GetType();
    if (type == 2 || type == 3)
        instance = 0;

    if (GetData()->uiFlags & 1)
    {
        resultcost = (float)GetData()->iCost;
        AdjustCost(&resultcost, instance);
    }
    else
    {
        for (uint32_t i = 0; i < listOfEffects.size; ++i)
        {
            if (!listOfEffects[i]->pEffectSetting->flags.noCost)
                resultcost += GetAdjustedNonnegativeAmount(listOfEffects[i], instance);
        }
    }

    if (apActor)
    {
        BGSObjectInstance instanceData(const_cast<TESForm*>(static_cast<const TESForm*>(this)), 0);
        BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::kEntryPoint_Cost, apActor, &instanceData, &resultcost);

        TBO_InstanceData* pInstance = instanceData.spInstance;
        if (pInstance && _InterlockedDecrement(&pInstance->refCount) == 0)
            delete pInstance;
    }

    return resultcost > 0.0f ? resultcost : 0.0f;
}
}   // namespace ns_MagicItem_GetCost

// @f4 0x140078ee0  shared/magic/MagicItem.cpp:796
// Does nothing (an empty override or callback).
void MagicItem_AdjustCost()
{
}

// @f4 0x140079000  shared/magic/MagicItem.cpp:722
extern "C" void* EffectSettingCollection_GetUsageMonitorEffectSetting();

// src: reasoned name from the lookup by entry identity.
void* FindEntryForCurrentIdentity(void* owner)
{
    unsigned char* bytes = static_cast<unsigned char*>(owner);
    BSTArrayHeapAllocator& allocator =
        *reinterpret_cast<BSTArrayHeapAllocator*>(bytes + 0x98);
    BSTArrayBase& entries = *reinterpret_cast<BSTArrayBase*>(bytes + 0xa8);

    for (uint32_t index = 0; index < entries.size; ++index) {
        unsigned char* entry = static_cast<unsigned char*>(
            static_cast<void**>(allocator.data)[index]);
        if (entry) {
            void* identity = *reinterpret_cast<void**>(entry + 0x10);
            if (identity == EffectSettingCollection_GetUsageMonitorEffectSetting())
                return static_cast<void**>(allocator.data)[index];
        }
    }

    return 0;
}

// @f4 0x140079130  shared/magic/MagicItem.cpp:931
namespace ns_MagicItem_HasKeyword {

// src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}


// src: RTTI (vtable)
class MagicItemTraversalFunctor
{
public:
    MagicItemTraversalFunctor() : kResult() {}

    // Slot 0 is the scalar deleting destructor; a virtual destructor would give the stack functor an unwind frame
    // the game's code does not have.
    virtual MagicItemTraversalFunctor* DeleteThis(unsigned int auiFlags);
    virtual BSContainer::ForEachResult operator()(EffectItem* apEffect) throw() = 0;

    struct Result
    {
        int iIndex;            // 00
        unsigned int uiCount;  // 04
    };
    Result kResult;  // 08
};

// src: RTTI (vtable): visits effects until IsMatch says yes and remembers that effect's index
class MagicItemFindFunctor : public MagicItemTraversalFunctor
{
public:
    MagicItemFindFunctor() : uiCurrentIndex(0) { kResult.iIndex = -1; }
    virtual BSContainer::ForEachResult operator()(EffectItem* apEffect) throw();
    virtual bool IsMatch(EffectItem* apEffect) = 0;

    bool Found() const { return (unsigned int)kResult.iIndex < 0xFFFFFFFF; }

    unsigned int uiCurrentIndex;  // 10
};

// src: RTTI (vtable): finds an effect whose base effect carries the keyword
class MagicItemFindKeywordFunctor : public MagicItemFindFunctor
{
public:
    MagicItemFindKeywordFunctor(const BGSKeyword* apKeyword) : pKeyword(apKeyword) {}
    virtual bool IsMatch(EffectItem* apEffect);

    const BGSKeyword* pKeyword;  // 18
};

// src: PC_PDB_2019 (TESBoundObject, reduced)
class TESBoundObject
{
public:
    virtual ~TESBoundObject();

    char unk08[0x68 - 0x08];
};



// src: PC_PDB_2019 (IKeywordFormBase)
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const = 0;
};

// src: PC_PDB_2019 (BGSKeywordForm, reduced)
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;

    BGSKeyword** pKeywords;      // 10
    unsigned int uiNumKeywords;  // 18
};

// src: PC_PDB_2019 (MagicItem, reduced)
class MagicItem : public TESBoundObject, public TESFullName, public BGSKeywordForm
{
public:
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;

    BSTArray<EffectItem*, BSTArrayHeapAllocator> listOfEffects;  // 98
};

// src: PC_PDB_2019 0x140079130 (Shared/Magic/MagicItem.cpp)
bool MagicItem::HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const
{
    bool bResult = BGSKeywordForm::HasKeyword(apKeyword, apData);
    if (!bResult) {
        MagicItemFindKeywordFunctor findKeyword(apKeyword);
        MagicItemTraversalFunctor& rVisitor = findKeyword;
        EffectItem* const* pIter = !listOfEffects.size ? 0 : (EffectItem* const*)listOfEffects.data;
        EffectItem* const* pEnd = !listOfEffects.size ? 0 : (EffectItem* const*)listOfEffects.data + listOfEffects.size;
        for (; pIter != pEnd; ++pIter) {
            if (rVisitor(*pIter) != BSContainer::kContinue)
                break;
        }
        bResult = findKeyword.Found();
    }
    return bResult;
}
}   // namespace ns_MagicItem_HasKeyword

// @f4 0x1400793a0  shared/magic/MagicItem.cpp:1050
// Always false (a trivial override).
bool MagicItem_IsTwoHanded()
{
    return false;
}

// @f4 0x1400793b0  shared/magic/MagicItem.cpp:1066
namespace ns_MagicItem_Traverse {
struct MagicItem;

struct MagicItem
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
    void Traverse();
};

void BSTArray_ForEach_EffectItem(void*);

void MagicItem::Traverse()
{
    BSTArray_ForEach_EffectItem(&m98);
}
}   // namespace ns_MagicItem_Traverse

// @f4 0x1400793d0  shared/magic/MagicItem.cpp:828
namespace ns_MagicItem_CheckItemCost {
// The shared state the candidate points at.  src: reasoned name
struct CombatThing
{
    uint8_t m_auGap00[0x73];
    uint8_t m_ucFlags;   // +0x73
    uint8_t m_auGap74[0x80];
    int32_t m_iFieldF4;  // +0xf4
};

// A pathing candidate.  src: reasoned name
struct CombatCandidate
{
    uint8_t m_auGap00[0x10];
    CombatThing* m_pThing;  // +0x10
};

extern "C" float EffectItem_GetCost(CombatCandidate* self, int32_t aMode);
extern "C" int32_t EffectItem_GetArea(CombatCandidate* self);

// Offers the candidate when it beats the current best and matches the mode.
// src: reasoned name
void SelectCandidate(CombatCandidate* apItem, int32_t aeDelivery, bool abAreaOnly, CombatCandidate** arpCostliestItem, int32_t* ariMaxCost)
{
    int32_t value = (int32_t)EffectItem_GetCost(apItem, 0);
    if ((apItem->m_pThing->m_ucFlags & 1) == 0)
    {
        if (value > *ariMaxCost)
        {
            if (abAreaOnly)
            {
                if (EffectItem_GetArea(apItem) <= 0)
                    return;
            }
            if (aeDelivery != MagicSystem::DELIVERY_COUNT)
            {
                int32_t mode = apItem->m_pThing ? apItem->m_pThing->m_iFieldF4 : 5;
                if (mode != aeDelivery)
                    return;
            }
            *arpCostliestItem = apItem;
            *ariMaxCost = value;
        }
    }
}
}   // namespace ns_MagicItem_CheckItemCost

// @f4 0x140079470  shared/magic/MagicItem.cpp:1070
namespace ns_MagicItem_ShouldAdjustEffects {
struct MagicItem;

enum SpellType : uint32_t
{
    Ability = 4,
    Enchantment = 6,
    Ingredient = 8,
    Addiction = 10
};

struct MagicItemDispatch
{
    void* formMethods[103];
    SpellType (*getSpellType)(const MagicItem* item);
    void* castingTypeMethod;
    uint32_t (*getDelivery)(const MagicItem* item);
    void* effectMethods[5];
    bool (*hasRestrictedCasting)(const MagicItem* item);
};

struct MagicItem
{
    const MagicItemDispatch* dispatch;

    bool ShouldAdjustEffects() const;
};

bool MagicItem::ShouldAdjustEffects() const
{
    if (dispatch->hasRestrictedCasting(this))
        return false;

    switch (dispatch->getSpellType(this))
    {
    case Ability:
    case Ingredient:
    case Addiction:
        return false;
    case Enchantment:
        return dispatch->getDelivery(this) != 0;
    default:
        return true;
    }
}
}   // namespace ns_MagicItem_ShouldAdjustEffects

// @f4 0x1400794e0  shared/magic/MagicItem.cpp:1062
// Does nothing (an empty override or callback).
void MagicItem_LoadChunkDataPostProcess()
{
}

// @f4 0x1400794f0  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* MagicItem_lambda_28e68d2a_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x140079500  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MagicItem_lambda_28e68d2a_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool MagicItem_lambda_28e68d2a_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_MagicItem_lambda_28e68d2a_operator_call

// @f4 0x140079580  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MagicItem_lambda_71238204_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool MagicItem_lambda_71238204_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_MagicItem_lambda_71238204_operator_call

// @f4 0x140079600  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MagicItem_lambda_2a855fac_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool MagicItem_lambda_2a855fac_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_MagicItem_lambda_2a855fac_operator_call

// @f4 0x140079690  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MagicItem_lambda_e7398107_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool MagicItem_lambda_e7398107_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_MagicItem_lambda_e7398107_operator_call

// @f4 0x1400796b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MagicItem_lambda_e7398107_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool MagicItem_lambda_e7398107_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_MagicItem_lambda_e7398107_helper_func_cdecl

// @f4 0x1400796e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MagicItem_lambda_0e5282bb_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MagicItem_lambda_0e5282bb_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_MagicItem_lambda_0e5282bb_operator_call

// @f4 0x140079730  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MagicItem_lambda_0e5282bb_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MagicItem_lambda_0e5282bb_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_MagicItem_lambda_0e5282bb_helper_func_cdecl

// @f4 0x1400797b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MagicItem_lambda_04c609c3_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MagicItem_lambda_04c609c3_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_MagicItem_lambda_04c609c3_operator_call

// @f4 0x140079800  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MagicItem_lambda_04c609c3_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MagicItem_lambda_04c609c3_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_MagicItem_lambda_04c609c3_helper_func_cdecl

// @f4 0x1400798e0  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_EffectItem {
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }


class MagicItemTraversalFunctor
{
public:
    virtual ~MagicItemTraversalFunctor();
    virtual BSContainer::ForEachResult operator()(EffectItem* apItem);   // 0x08

    uint64_t result;        // 0x08
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T* begin() const { return size == 0 ? 0 : (const T*)data; }
    const T* end() const { return size == 0 ? 0 : (const T*)data + size; }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor) const;
};

// src: PC_PDB_2019 0x1400798e0
template <>
template <>
BSContainer::ForEachResult BSTArray<EffectItem*, BSTArrayHeapAllocator>::ForEach<MagicItemTraversalFunctor>(MagicItemTraversalFunctor& functor) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    EffectItem* const* it = begin();
    EffectItem* const* last = end();
    for (; it != last; ++it)
    {
        result = functor(*it);
        if (result != BSContainer::kContinue)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_EffectItem

// @f4 0x1400799f0  bsmain/BSQueuedResourceCollection.h:192
namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_3917b636 {
// addr: 0x141c9e280
// src: reasoned name

extern "C" {
void BSResource_Streamer_RescheduleEntry_NiNode(void*, void*, uint32_t);
}
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

struct Element {
    void* item;
    uint64_t unk;
    uint32_t next;
};

struct Item {
    char pad[0xc];
    uint32_t state;
};

uint32_t BSQueuedResourceCollection_ProcessBusyHandles_lambda_3917b636(Group* self, uint32_t* aFunctor)
{
    uint32_t* link = &self->index;
    uint32_t idx = *link;
    while (idx != 0xffffffffu) {
        std::atomic_thread_fence(std::memory_order_acquire);
        Element* d1 = (self->flags & 0x80000000u) ? (Element*)&self->array : (Element*)self->array;
        void* item = d1[idx].item;
        bool keep = false;
        if (item) {
            uint32_t state = ((Item*)item)->state & 0x70000000u;
            if (state == 0x10000000u || state == 0x20000000u) {
                std::atomic_thread_fence(std::memory_order_acquire);
                Element* d2 = (self->flags & 0x80000000u) ? (Element*)&self->array : (Element*)self->array;
                void* item2 = d2[idx].item;
                if (item2) {
                    BSResource_Streamer_RescheduleEntry_NiNode((char*)BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, item2, *aFunctor);
                }
                std::atomic_thread_fence(std::memory_order_acquire);
                Element* d3 = (self->flags & 0x80000000u) ? (Element*)&self->array : (Element*)self->array;
                link = &d3[idx].next;
                keep = true;
            }
        }
        if (!keep) {
            std::atomic_thread_fence(std::memory_order_acquire);
            Element* d4 = (self->flags & 0x80000000u) ? (Element*)&self->array : (Element*)self->array;
            *link = d4[idx].next;
            --self->count;
        }
        idx = *link;
    }
    return self->count;
}
}   // namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_3917b636

// @f4 0x140079b10  bsmain/BSQueuedResourceCollection.h:192
namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_4b841932 {
// src: reasoned from the reference count and queued load state.
struct ModelResource {
    const void* vtable;
    uint32_t referenceCount;
    volatile uint32_t state;

    bool IsQueued() const
    {
        return IsQueued(state);
    }

    static bool IsQueued(uint32_t state)
    {
        const uint32_t loadState = state & 0x70000000;
        return loadState == 0x10000000 || loadState == 0x20000000;
    }
};

// src: PC_PDB_2019 0x1402e5f40
struct BSQueuedResourceCollectionBase {
    std::aligned_storage<0x78, 8>::type queuedTaskState;
    volatile uint32_t busyCount;
    uint32_t bucketCount;
    void* buckets;
};

// src: PC_PDB_2019 0x1402e5f40
struct BSQueuedResourceCollection : BSQueuedResourceCollectionBase {
    struct HandleEntry {
        ModelResource* resource;
        uint64_t key;
        uint32_t next;
        uint32_t generation;
    };

    struct HandleArray {
        uint32_t capacity;
        union {
            HandleEntry* allocatedEntries;
            HandleEntry inlineEntry;
        };
        BSTArrayBase count;
        char pad_handle_array[0x18];

        HandleEntry* Entries()
        {
            return capacity & 0x80000000 ? &inlineEntry : allocatedEntries;
        }
    };
    HandleArray HandlesA;
    uint32_t BusyList;

    uint32_t ProcessBusyHandles();
};

// src: PC_PDB_2019 0x1402e5f40
struct CArgs {
    CArgs(void* output, bool read, bool wait, bool cache, bool write, bool track)
        : result(output)
    {
        if (read) {
            this->read = true;
        } else {
            this->read = false;
        }
        if (wait) {
            this->wait = true;
        } else {
            this->wait = false;
        }
        if (cache) {
            cachePolicy = 3;
        } else {
            cachePolicy = 0;
        }
        if (write) {
            this->write = true;
        } else {
            this->write = false;
        }
        if (track) {
            this->track = true;
        } else {
            this->track = false;
        }
    }

    void* result;
    bool read : 1;
    bool wait : 1;
    uint8_t cachePolicy : 2;
    bool write : 1;
    bool track : 1;
};

// src: PC_PDB_2019 0x141b41ca0
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

private:
    const char* data;
};

// The options precede the string in the queue arguments.
struct LoadArguments : CArgs {
    LoadArguments() : CArgs(NULL, true, false, true, false, true) {}

    BSFixedString name;
};

struct ModelLoadQueue;

extern "C" ModelResource* BSResource_Streamer_PopMatchingEntry_NiNode(void* streamer, const ModelResource* resource, LoadArguments& args);
extern "C" bool BSResource_EntryDBBase_LoadEntryFromQueue_BSModelDB(ModelLoadQueue* database, ModelResource* resource, const LoadArguments& args,
                            bool background);

// src: reasoned from the database and streamer calls.
struct ModelLoadQueue {
    __forceinline uint32_t LoadIfQueued(ModelResource* resource)
    {
        const uint32_t state = resource->state;
        if (ModelResource::IsQueued(state)) {
            {
                LoadArguments args;
                if (BSResource_Streamer_PopMatchingEntry_NiNode(&streamer, resource, args)) {
                    BSResource_EntryDBBase_LoadEntryFromQueue_BSModelDB(this, resource, args, false);
                }
            }
            return resource->state;
        }
        return state;
    }

    std::aligned_storage<0x100, 8>::type queueState;
    std::aligned_storage<0x100, 8>::type streamer;
};

// src: reasoned from the database and streamer calls.
struct ModelDatabase {
    std::aligned_storage<0x100, 8>::type registry;
    ModelLoadQueue entryDatabase;
};

extern "C" ModelDatabase* BSTSingletonSDMBase_pinstanceS_BSModelDB;

// src: PC_PDB_2019 0x1402e5f40
uint32_t BSQueuedResourceCollection::ProcessBusyHandles()
{
    uint32_t index = BusyList;
    if (index != UINT32_MAX) {
        do {
            ModelResource* resource = HandlesA.Entries()[index].resource;
            if (resource && resource->IsQueued()) {
                resource = HandlesA.Entries()[index].resource;
                ModelDatabase* database = BSTSingletonSDMBase_pinstanceS_BSModelDB;
                database->entryDatabase.LoadIfQueued(resource);
            }
            index = BusyList = HandlesA.Entries()[index].next;
            --busyCount;
        } while (index != UINT32_MAX);
    }
    return busyCount;
}
}   // namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_4b841932

// @f4 0x140079ca0  bsmain/BSQueuedResourceCollection.h:134
namespace ns_BSQueuedResourceCollection_BSResource_EntryDB_BSModelDB_DBTraits_2_ctor {
// BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>: queued resource collection (primary vtable
// at +0, BSResource::IEntryDB::PostFlushNotify vtable at +0x60).  src: RTTI
struct BSQueuedResourceCollection_BSModelDB {
    const void* const* vtable;
    uint8_t unk08[0x58];
    const void* const* postFlushNotifyVtable;
    uint8_t unk68[0x20];
    uint32_t unk88;
    uint8_t unk8c[0x34];
    uint32_t queueSize;
    uint32_t unkc4;
    int32_t unkc8;
};

// vtables of the collection and of its PostFlushNotify subobject (src: RTTI)
extern const void* const BSQueuedResourceCollection_vftable_BSModelDB_QueuedFile[];
extern const void* const BSQueuedResourceCollection_vftable_BSModelDB_IEntryDB[];
// base-class constructor
void BSQueuedResourceCollectionBase_ctor_IO_TASK_PRIORITY(BSQueuedResourceCollection_BSModelDB* collection);
// BSTArrayBase constructor
void BSTArrayBase_ctor(uint32_t* arrayBase);

// src: RTTI: constructor of BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>
BSQueuedResourceCollection_BSModelDB* ConstructBSQueuedResourceCollection_BSModelDB(BSQueuedResourceCollection_BSModelDB* collection)
{
    BSQueuedResourceCollectionBase_ctor_IO_TASK_PRIORITY(collection);
    collection->vtable = BSQueuedResourceCollection_vftable_BSModelDB_QueuedFile;
    collection->postFlushNotifyVtable = BSQueuedResourceCollection_vftable_BSModelDB_IEntryDB;
    collection->unk88 = 0x80000000;
    BSTArrayBase_ctor(&collection->queueSize);
    collection->unkc8 = -1;
    return collection;
}
}   // namespace ns_BSQueuedResourceCollection_BSResource_EntryDB_BSModelDB_DBTraits_2_ctor

// @f4 0x140079cf0  bscore/BSTArray.inl:43
namespace ns_BSTArray_EffectItem_BSTArrayHeapAllocator_ctor_MagicItem {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_EffectItem_BSTArrayHeapAllocator_ctor_MagicItem(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_EffectItem_BSTArrayHeapAllocator_ctor_MagicItem

// @f4 0x140079d10  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSModelDB_48 {
void BSTArrayBase_ctor(uint8_t* object);

struct Object
{
    uint32_t unknown000;
    uint8_t unknown004[0x34];
    uint8_t unknown038;
};

Object* BSTArray_ctor_BSModelDB_48(Object* object)
{
    object->unknown000 = 0x80000000;
    BSTArrayBase_ctor(&object->unknown038);
    return object;
}
}   // namespace ns_BSTArray_ctor_BSModelDB_48

// @f4 0x140079d50  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_ctor_BSModelDB_2 {
extern "C" void BSTArrayBase_ctor(void* p);

struct S { uint32_t f0; char pad[0x34]; };

S* BSTSmallArray_ctor_BSModelDB_2(S* self)
{
    self->f0 = 0x80000000;
    BSTArrayBase_ctor((char*)self + 0x38);
    return self;
}
}   // namespace ns_BSTSmallArray_ctor_BSModelDB_2

// @f4 0x140079f90  bsmain/BSModelDB.h:251
namespace ns_BSModelDB_QueuedHandles_ctor {
// vftables (src: RTTI): BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2> and
// BSModelDB::QueuedHandles, each with its second vftable at +0x60.
extern const void* const BSQueuedResourceCollection_vftable_BSModelDB_QueuedFile[];
extern const void* const BSQueuedResourceCollection_vftable_BSModelDB_IEntryDB[];
extern const void* const BSModelDB_QueuedHandles_vftable_QueuedFile[];
extern const void* const BSModelDB_QueuedHandles_vftable_BSResource[];

// Stand-in for BSModelDB::QueuedHandles.
struct QueuedHandles {
    const void* const* vftable;        // 00
    char pad08[0x58];
    const void* const* secondVftable;  // 60
    char pad68[0x20];
    uint32_t queueCapacity;            // 88
    char pad8c[0x34];
    BSTArrayBase handles;              // C0
    char padC4[4];
    int32_t BusyList;                   // C8

    QueuedHandles* BSModelDB_QueuedHandles_ctor();
};
// Base class constructor.
void BSQueuedResourceCollectionBase_ctor_IO_TASK_PRIORITY(QueuedHandles* object);
// BSTArrayBase constructor.
void BSTArrayBase_ctor(BSTArrayBase* array);

// src: RTTI - BSModelDB::QueuedHandles constructor.
QueuedHandles* QueuedHandles::BSModelDB_QueuedHandles_ctor()
{
    BSQueuedResourceCollectionBase_ctor_IO_TASK_PRIORITY(this);
    vftable = BSQueuedResourceCollection_vftable_BSModelDB_QueuedFile;
    secondVftable = BSQueuedResourceCollection_vftable_BSModelDB_IEntryDB;
    queueCapacity = 0x80000000;
    BSTArrayBase_ctor(&handles);
    BusyList = -1;
    vftable = BSModelDB_QueuedHandles_vftable_QueuedFile;
    secondVftable = BSModelDB_QueuedHandles_vftable_BSResource;
    return this;
}
}   // namespace ns_BSModelDB_QueuedHandles_ctor

// @f4 0x14007a000  shared/magic/MagicItem.cpp:61
namespace ns_QueuedMagicItem_ctor {
class MagicItem;
struct QueuedMagicItem;
struct EffectSetting;
struct BGSProjectile;

struct QueuedMagicItem
{
    void* m0; // +0x0
    uint8_t pad8[0x58];
    void* m60; // +0x60
    uint8_t pad68[0x20];
    unsigned int m88; // +0x88
    uint8_t pad8c[0x34];
    unsigned char mc0; // +0xc0
    uint8_t padc1[0x7];
    unsigned int BusyList; // +0xc8
    uint8_t padcc[0x4];
    void* pArg; // +0xd0
    void* pCallback; // +0xd8
    void* pMagicItem; // +0xe0
    void* pProjectileModel; // +0xe8
};

struct EffectSetting
{
    uint8_t pad0[0xe0];
    BGSProjectile* data_pProjectileBase; // +0xe0
};

struct BGSProjectile
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

struct StackObj20
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
};

extern unsigned char BSQueuedResourceCollection_vftable_BSModelDB_QueuedFile[];
extern unsigned char BSQueuedResourceCollection_vftable_BSModelDB_IEntryDB[];
extern unsigned char QueuedMagicItem_vftable_QueuedFile[];
extern unsigned char QueuedMagicItem_vftable_BSResource[];
void* TESModelDB_TESQueuedHandles_AddRequest(void*, void*, void*);
void* BSTArrayBase_ctor(void*);
void* BSQueuedResourceCollectionBase_ctor_IO_TASK_PRIORITY(void*, int, int, unsigned char);

void* QueuedMagicItem_ctor(QueuedMagicItem* apThis, MagicItem* apMagicItem, EffectSetting* apAVEffect)
{
    StackObj20 tmp;
    BSQueuedResourceCollectionBase_ctor_IO_TASK_PRIORITY(apThis, IO_TASK_PRIORITY_CRITICAL, 0, 1);
    apThis->m0 = BSQueuedResourceCollection_vftable_BSModelDB_QueuedFile;
    apThis->m60 = BSQueuedResourceCollection_vftable_BSModelDB_IEntryDB;
    (&apThis->m88)[0] = 0x80000000;
    BSTArrayBase_ctor(&apThis->mc0);
    apThis->BusyList = 0xffffffff;
    apThis->m0 = QueuedMagicItem_vftable_QueuedFile;
    apThis->pMagicItem = apMagicItem;
    apThis->pArg = 0;
    apThis->pCallback = 0;
    apThis->m60 = QueuedMagicItem_vftable_BSResource;
    void* value3;
    if (apAVEffect != 0 && apAVEffect->data_pProjectileBase != 0)
    {
        value3 = &apAVEffect->data_pProjectileBase->m78;
    }
    else
    {
        value3 = 0;
    }
    apThis->pProjectileModel = value3;
    if (value3 != 0)
    {
        tmp.m0 = 0;
        tmp.m8 = (tmp.m8 & 0xed) | 0x2d;
        TESModelDB_TESQueuedHandles_AddRequest(apThis, value3, &tmp);
    }
    return apThis;
}
}   // namespace ns_QueuedMagicItem_ctor

// @f4 0x14007a160  shared/fileio/TESModelDB.h:73
namespace ns_TESModelDB_TESQueuedHandles_ctor {
class QueuedFile;
// TESModelDB::TESQueuedHandles: a BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2> (primary vtable at +0,
// BSResource::IEntryDB::PostFlushNotify vtable at +0x60).  src: RTTI
struct TESQueuedHandles {
    const void* const* vtable;
    uint8_t unk08[0x58];
    const void* const* postFlushNotifyVtable;
    uint8_t unk68[0x20];
    volatile uint32_t queueState;  // shared with the loader threads
    uint8_t unk8c[0x34];
    uint32_t HandlesA_iSize;
    uint32_t unkc4;
    int32_t BusyList;
};

// vtables of the collection base and of TESModelDB::TESQueuedHandles (primary, PostFlushNotify) (src: RTTI)
extern const void* const BSQueuedResourceCollection_vftable_BSModelDB_QueuedFile[];
extern const void* const BSQueuedResourceCollection_vftable_BSModelDB_IEntryDB[];
extern const void* const TESModelDB_TESQueuedHandles_vftable_QueuedFile[];
extern const void* const TESModelDB_TESQueuedHandles_vftable_BSResource[];
// base-class constructor
void BSQueuedResourceCollectionBase_ctor_IO_TASK_PRIORITY(TESQueuedHandles* collection, void* arg1, void* arg2, bool arg3);
// BSTArrayBase constructor
void BSTArrayBase_ctor(uint32_t* arrayBase);

// src: RTTI: constructor of TESModelDB::TESQueuedHandles (BSQueuedResourceCollection constructor inlined)
TESQueuedHandles* ConstructTESModelDB_TESQueuedHandles(TESQueuedHandles* handles, void* aePriority, QueuedFile* apParent)
{
    BSQueuedResourceCollectionBase_ctor_IO_TASK_PRIORITY(handles, aePriority, apParent, true);
    handles->vtable = BSQueuedResourceCollection_vftable_BSModelDB_QueuedFile;
    handles->postFlushNotifyVtable = BSQueuedResourceCollection_vftable_BSModelDB_IEntryDB;
    handles->queueState = 0x80000000;
    BSTArrayBase_ctor(&handles->HandlesA_iSize);
    handles->BusyList = -1;
    handles->vtable = TESModelDB_TESQueuedHandles_vftable_QueuedFile;
    handles->postFlushNotifyVtable = TESModelDB_TESQueuedHandles_vftable_BSResource;
    return handles;
}
}   // namespace ns_TESModelDB_TESQueuedHandles_ctor

// @f4 0x14007a1d0  bsmain/BSQueuedResourceCollection.h:310
namespace ns_BSAutoQueuedResourceCollection_dtor_AnimationSystemUtils {
// src: RTTI vtable ??_7?$BSAutoQueuedResourceCollection@VTESModelAndAnimationHandles@AnimationSystemUtils@@@@6B@
namespace AnimationSystemUtils { class TESModelAndAnimationHandles {}; }
template<class T> class BSAutoQueuedResourceCollection { public: virtual void f() {} };
typedef BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles> Type;
extern void QueuedFile_QueueMe(void*);
void BSAutoQueuedResourceCollection_dtor_AnimationSystemUtils(Type* self)
{
    self->Type::BSAutoQueuedResourceCollection();
    void* p = *(void**)((char*)self + 8);
    if (p) QueuedFile_QueueMe(p);
    p = *(void**)((char*)self + 8);
    if (p && _InterlockedDecrement((long*)((char*)p + 0x30)) == 0) {
        delete reinterpret_cast<IOTask*>(p);
    }
}
}   // namespace ns_BSAutoQueuedResourceCollection_dtor_AnimationSystemUtils

// @f4 0x14007a220
namespace ns_BSQueuedResourceCollection_BSResource_EntryDB_BSModelDB_DBTraits_2_dtor {
void QueuedFile_dtor(QueuedFile* a_file);

// The member at +0x60 (0x28 bytes), torn down by BSResource_IEntryDB_PostFlushNotify_dtor.
struct QueuedFileMember60
{
	void* m_unk00;
	void* m_unk08;
	void* m_unk10;
	void* m_unk18;
	void* m_unk20;
};

// The member at +0x88 (0x38 bytes), cleared by BSTArray_Clear_BSModelDB_48.
struct QueuedFileMember88
{
	void* m_unk00;
	void* m_unk08;
	void* m_unk10;
	void* m_unk18;
	void* m_unk20;
	void* m_unk28;
	void* m_unk30;
};

// The member at +0xc0, whose teardown BSTArrayBase_dtor does nothing.
struct QueuedFileMemberC0
{
	void* m_unk00;
};

void BSTArray_Clear_BSModelDB_48(QueuedFileMember88* a_member, bool a_release);
void BSTArrayBase_dtor(QueuedFileMemberC0* a_member);
void BSResource_IEntryDB_PostFlushNotify_dtor(QueuedFileMember60* a_member);

// The block at +0x60: three members, cleared and torn down together.
struct QueuedFileParts
{
	QueuedFileMember60 m_member60;   // 00
	QueuedFileMember88 m_member88;   // 28
	QueuedFileMemberC0 m_memberC0;   // 60

	void Teardown()
	{
		BSTArray_Clear_BSModelDB_48(&m_member88, true);
		BSTArrayBase_dtor(&m_memberC0);
		BSResource_IEntryDB_PostFlushNotify_dtor(&m_member60);
	}
};

class LocalQueuedFile : public QueuedFile
{
public:
	QueuedFileParts m_parts;   // 60

	void BSQueuedResourceCollection_BSResource_EntryDB_BSModelDB_DBTraits_2_dtor();
};

// Teardown: clears the member at +0x88, tears down the members at +0xc0 and +0x60, then the QueuedFile base.
void LocalQueuedFile::BSQueuedResourceCollection_BSResource_EntryDB_BSModelDB_DBTraits_2_dtor()
{
	m_parts.Teardown();
	QueuedFile_dtor(this);
}
}   // namespace ns_BSQueuedResourceCollection_BSResource_EntryDB_BSModelDB_DBTraits_2_dtor

// @f4 0x14007a270  bscore/BSTArray.inl:155
namespace ns_BSTArray_EffectItem_BSTArrayHeapAllocator_dtor_MagicItem {
struct EffectItem;  // EffectItem
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<EffectItem*, BSTArrayHeapAllocator>
struct EffectItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_EffectItem_BSTArrayHeapAllocator_dtor_MagicItem();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void EffectItemPtrArray::BSTArray_EffectItem_BSTArrayHeapAllocator_dtor_MagicItem()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_EffectItem_BSTArrayHeapAllocator_dtor_MagicItem

// @f4 0x14007a2b0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSModelDB_48 {
extern "C" void BSTArray_Clear_BSModelDB_48(void* p, bool flag);
extern "C" void BSTArrayBase_dtor(void* p);
void BSTArray_dtor_BSModelDB_48(void* self)
{
    BSTArray_Clear_BSModelDB_48(self, true);
    BSTArrayBase_dtor((char*)self + 0x38);
}
}   // namespace ns_BSTArray_dtor_BSModelDB_48

// @f4 0x14007a2e0
namespace ns_BSTSmallArray_dtor_BSModelDB_2 {
extern "C" void BSTArray_Clear_BSModelDB_48(void* p, bool flag);
extern "C" void BSTArrayBase_dtor(void* p);
void BSTSmallArray_dtor_BSModelDB_2(void* self)
{
    BSTArray_Clear_BSModelDB_48(self, true);
    BSTArrayBase_dtor((char*)self + 0x38);
}
}   // namespace ns_BSTSmallArray_dtor_BSModelDB_2

// @f4 0x14007a340
namespace ns_BSQueuedResourceCollectionBase_dtor {
extern "C" void BSResource_IEntryDB_PostFlushNotify_dtor(void* p);
extern "C" void QueuedFile_dtor(void* p);
void BSQueuedResourceCollectionBase_dtor(void* self)
{
    BSResource_IEntryDB_PostFlushNotify_dtor((char*)self + 0x60);
    QueuedFile_dtor(self);
}
}   // namespace ns_BSQueuedResourceCollectionBase_dtor

// @f4 0x14007a390  bsmain/BSQueuedResourceCollection.h:117
namespace ns_BSQueuedResourceCollection_HandleEntry_dtor_BSModelDB_2 {
class BSFixedString {
public:
    ~BSFixedString();
    const char* data;
};

struct ResourceEntryBucket {
    uint32_t lock;
    void* head;
    void** tail;
};

struct ResourceEntryDB;

extern "C" ResourceEntryDB* BSTSingletonSDMBase_pinstanceS_BSModelDB;
extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void* entry);
extern "C" void BSResource_EntryQueue_Push_NiNode(ResourceEntryBucket* bucket, void* entry);

struct ResourceEntryDB {
    uint8_t headerData[0x88700];
    ResourceEntryBucket buckets[512];
    uint32_t currentBucket;

    void QueueRelease(void* entry, bool immediate) {
        uint32_t bucketIndex = currentBucket;
        if (!immediate) {
            bucketIndex += 511;
        }
        BSResource_EntryQueue_Push_NiNode(&buckets[bucketIndex & 511], entry);
    }
};

struct ResourceEntryHandle {
    void* entry;
    BSFixedString name;

    void Destroy();
};

// Destroys the fixed string key and releases the resource entry into the delayed-release ring buffer.  // src: reasoned
void ResourceEntryHandle::Destroy() {
    name.~BSFixedString();
    void* resource = entry;
    if (resource) {
        ResourceEntryDB* db = BSTSingletonSDMBase_pinstanceS_BSModelDB;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(resource)) {
            db->QueueRelease(resource, false);
        }
    }
}
}   // namespace ns_BSQueuedResourceCollection_HandleEntry_dtor_BSModelDB_2

// @f4 0x14007a4b0  bssystem/BSTSmartPointer.h:175
// Counted object whose reference count is at 0x30; deleted through its virtual destructor on the last release.
class CountedObject
{
public:
    virtual ~CountedObject();

    uint8_t pad08[0x28];
    long refCount;  // 0x30
};

// Counted pointer: assignment takes the new reference before dropping the old one.
struct CountedPointer
{
    CountedObject* pointer;

    CountedPointer* BSTSmartPointer_operator_assign_QueuedFile(CountedObject* object);
};

// Points at object, adjusting both reference counts; returns this.
CountedPointer* CountedPointer::BSTSmartPointer_operator_assign_QueuedFile(CountedObject* object)
{
    CountedObject* old = pointer;
    if (object != old)
    {
        if (object)
            _InterlockedIncrement(&object->refCount);
        pointer = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}

// @f4 0x14007a4f0  bssystem/BSTSmartPointer.h:175
struct RefObject
{
    virtual void unknown000(uint32_t decrement) = 0;
    uint8_t unknown008[0x28];
    long refCount;
};

struct RefPointerSlot
{
    RefObject* pointer;
};

RefPointerSlot* BSTSmartPointer_operator_assign_AnimationSystemUtils(RefPointerSlot* self, RefObject* next)
{
    RefObject* previous = self->pointer;
    if (next != previous)
    {
        if (next != NULL)
            _InterlockedIncrement(&next->refCount);
        self->pointer = next;
        if (previous != NULL)
        {
            if (_InterlockedDecrement(&previous->refCount) == 0)
                previous->unknown000(1);
        }
    }
    return self;
}

// @f4 0x14007a5e0  bsmain/BSQueuedResourceCollection.h:291
namespace ns_BSAutoQueuedResourceCollection_operator_arrow_AnimationSystemUtils {
template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object with its count at +0x30 that deletes itself through its first virtual (the deleting
// destructor, flag 1 = free the memory) when the count reaches zero; DecRefCount returns the new count.
class IOTask
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	void*         iKey;       // 08
	void*         pLeft;       // 10
	void*         pRight;       // 18
	void*         ppRoot;       // 20
	void*         uiParentAndBlack;       // 28
	volatile long m_refCount;  // 30
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

// The constructor of the object created here (0xe0 bytes): takes the owner's word at +0x18 and pointer at +0x10.
IOTask* AnimationSystemUtils_TESModelAndAnimationHandles_ctor(void* a_memory, unsigned int a_value, void* a_pointer);

// An owner of a lazily created reference-counted object: the object pointer at +8, then the two values its
// constructor is given.
struct LazyObjectOwnereb500
{
	void*                         unk00;     // 00
	NiPointer<IOTask> m_object;  // 08
	void*                         m_pointer; // 10
	unsigned int                  m_value;   // 18

	NiPointer<IOTask>& BSAutoQueuedResourceCollection_operator_arrow_AnimationSystemUtils();
};

// Returns the object, creating it on first use from the game's memory manager (set up first if needed).
NiPointer<IOTask>& LazyObjectOwnereb500::BSAutoQueuedResourceCollection_operator_arrow_AnimationSystemUtils()
{
	if (!m_object.m_object) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		void* memory = MemoryManager_Instance_cbuffer.Allocate(0xe0, 0, false);
		IOTask* object = memory ? AnimationSystemUtils_TESModelAndAnimationHandles_ctor(memory, m_value, m_pointer) : 0;
		IOTask* old = m_object.m_object;
		if (object != old) {
			if (object) {
				_InterlockedIncrement(&object->m_refCount);
			}
			m_object.m_object = object;
			if (old) {
				old->DecRefCount();
			}
		}
	}
	return m_object;
}
}   // namespace ns_BSAutoQueuedResourceCollection_operator_arrow_AnimationSystemUtils

// @f4 0x14007a6e0  shared/magic/MagicItem.cpp:854
extern void MagicItem_CheckItemCost(void*, uint32_t, uint8_t, void*, void*);
int GetCostliestEffectFunctor_operator_call(uint8_t* self, void* dest)
{
    MagicItem_CheckItemCost(dest, *(uint32_t*)(self + 0x1c), *(uint8_t*)(self + 0x20), self + 0x10, self + 0x18);
    return true;
}

// @f4 0x14007a710  shared/magic/MagicItem.cpp:984
namespace ns_LargestAreaFunctor_operator_call {
class Effect;
extern int32_t EffectItem_GetArea(const Effect* effect);

class LargestAreaFunctor {
public:
    virtual ~LargestAreaFunctor();
    virtual uint32_t operator()(const Effect* effect);
    int32_t area;
};

// src: RTTI for LargestAreaFunctor; retains the largest effect area and continues traversal.
uint32_t LargestAreaFunctor::operator()(const Effect* effect)
{
    int32_t largest = area;
    int32_t current = EffectItem_GetArea(effect);
    if (current > largest)
        largest = current;
    area = largest;
    return 1;
}
}   // namespace ns_LargestAreaFunctor_operator_call

// @f4 0x14007a740  shared/magic/MagicItem.cpp:956
namespace ns_LongestDurationFunctor_operator_call {
class Effect;
extern int32_t EffectItem_GetDuration(const Effect* effect);

class LongestDurationFunctor {
public:
    virtual ~LongestDurationFunctor();
    virtual uint32_t operator()(const Effect* effect);
    int32_t duration;
};

// src: RTTI for LongestDurationFunctor; retains the largest effect duration and continues traversal.
uint32_t LongestDurationFunctor::operator()(const Effect* effect)
{
    int32_t largest = duration;
    int32_t current = EffectItem_GetDuration(effect);
    if (current > largest)
        largest = current;
    duration = largest;
    return 1;
}
}   // namespace ns_LongestDurationFunctor_operator_call

// @f4 0x14007a770  shared/magic/MagicItemFindFunctor.h:53
struct S { char pad[8]; uint32_t f8; uint32_t pad2; uint32_t f10; };
int MagicItemFindFunctor_operator_call(S* self)
{
    bool (**vt)(S*) = (bool (**)(S*))*(void***)self;
    if (vt[2](self)) {
        self->f8 = self->f10;
        return false;
    }
    ++self->f10;
    return true;
}

// @f4 0x14007a800
namespace ns_BSAutoQueuedResourceCollection_scalar_deleting_dtor_AnimationSystemUtils {
// src: RTTI vtable ??_7?$BSAutoQueuedResourceCollection@VTESModelAndAnimationHandles@AnimationSystemUtils@@@@6B@
namespace AnimationSystemUtils { class TESModelAndAnimationHandles {}; }
template<class T> class BSAutoQueuedResourceCollection { public: virtual void f() {} };
typedef BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles> Type;
extern void QueuedFile_QueueMe(void*);
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
void* BSAutoQueuedResourceCollection_scalar_deleting_dtor_AnimationSystemUtils(Type* self, uint32_t flags)
{
    self->Type::BSAutoQueuedResourceCollection();
    void* p = *(void**)((char*)self + 8);
    if (p) QueuedFile_QueueMe(p);
    p = *(void**)((char*)self + 8);
    if (p && _InterlockedDecrement((long*)((char*)p + 0x30)) == 0) {
        delete reinterpret_cast<IOTask*>(p);
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSAutoQueuedResourceCollection_scalar_deleting_dtor_AnimationSystemUtils

// @f4 0x14007a890
namespace ns_BSQueuedResourceCollection_scalar_deleting_dtor_BSModelDB_2 {
// src: PC_PDB_2019 0x14007a890
// BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>,2>::`scalar deleting destructor'

extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* allocator, int* lockState) throw();
void MemoryManager_Deallocate(void* allocator, void* block, bool aligned) throw();
void BSTArray_Clear_BSModelDB_48(void* state, bool flag) throw();
void BSTArrayBase_dtor(void* array) throw();
void BSResource_IEntryDB_PostFlushNotify_dtor(void* subObject) throw();
void QueuedFile_dtor(void* object) throw();

// src: RTTI QueuedFile
struct QueuedFile {
    ~QueuedFile() throw() { QueuedFile_dtor(this); }
    void* vtable;
    uint64_t iKey;
    uint64_t pLeft;
    uint64_t pRight;
    uint64_t ppRoot;
    uint64_t uiParentAndBlack;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t spParent_m_pObject;
    uint64_t pChildren;
    uint64_t unk58;
};

// src: RTTI BSResource::IEntryDB::PostFlushNotify
struct PostFlushNotify {
    ~PostFlushNotify() throw() { BSResource_IEntryDB_PostFlushNotify_dtor(this); }
    void* vtable;
    uint64_t unk08;
    uint64_t pNext;
    uint64_t unk18;
    uint64_t unk20;
};

// src: PC_PDB_2019 HandlesA
struct HandleArray {
    ~HandleArray() throw() {
        BSTArray_Clear_BSModelDB_48(this, true);
        BSTArrayBase_dtor(&count);
    }
    uint64_t slot00;
    uint64_t HandleA_pBuffer;
    uint64_t slot10;
    uint64_t slot18;
    uint64_t slot20;
    uint64_t slot28;
    uint64_t slot30;
    uint32_t count;
};

// // src: PC_PDB_2019 0x14007a890
struct QueuedCollection : QueuedFile, PostFlushNotify {
    __forceinline ~QueuedCollection() throw() {}
    HandleArray handles;
    uint32_t busyList;
};

static inline void HeapFree(void* block) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}

// Destroys the queued collection and, when asked, returns its memory to the heap.
QueuedCollection* BSQueuedResourceCollection_scalar_deleting_dtor_BSModelDB_2(QueuedCollection* self, unsigned int flags) {
    self->~QueuedCollection();
    if (flags & 1)
        HeapFree(self);
    return self;
}
}   // namespace ns_BSQueuedResourceCollection_scalar_deleting_dtor_BSModelDB_2

// @f4 0x14007a920
namespace ns_EffectItem_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void EffectItem_dtor(void* object);

void* EffectItem_scalar_deleting_dtor(void* object, unsigned int flags)
{
    EffectItem_dtor(object);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_EffectItem_scalar_deleting_dtor

// @f4 0x14007a980
#pragma push_macro("MagicItemTraversalFunctor_DESTRUCTOR_DECLARED")
namespace ns_FindEqualsFunctor_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef MagicItemTraversalFunctor_DESTRUCTOR_DECLARED
#define MagicItemTraversalFunctor_DESTRUCTOR_DECLARED
#endif

MagicItemTraversalFunctor* FindEqualsFunctor_scalar_deleting_dtor(MagicItemTraversalFunctor* object, unsigned int flags)
{
    object->MagicItemTraversalFunctor::~MagicItemTraversalFunctor();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_FindEqualsFunctor_scalar_deleting_dtor
#pragma pop_macro("MagicItemTraversalFunctor_DESTRUCTOR_DECLARED")

// @f4 0x14007a9d0
#pragma push_macro("MagicItemTraversalFunctor_DESTRUCTOR_DECLARED")
namespace ns_FindNonExcludedDeliveryFunctor_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef MagicItemTraversalFunctor_DESTRUCTOR_DECLARED
#define MagicItemTraversalFunctor_DESTRUCTOR_DECLARED
#endif

MagicItemTraversalFunctor* FindNonExcludedDeliveryFunctor_scalar_deleting_dtor(MagicItemTraversalFunctor* object, unsigned int flags)
{
    object->MagicItemTraversalFunctor::~MagicItemTraversalFunctor();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_FindNonExcludedDeliveryFunctor_scalar_deleting_dtor
#pragma pop_macro("MagicItemTraversalFunctor_DESTRUCTOR_DECLARED")

// @f4 0x14007aa20
#pragma push_macro("MagicItemTraversalFunctor_DESTRUCTOR_DECLARED")
namespace ns_GetCostliestEffectFunctor_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef MagicItemTraversalFunctor_DESTRUCTOR_DECLARED
#define MagicItemTraversalFunctor_DESTRUCTOR_DECLARED
#endif

MagicItemTraversalFunctor* GetCostliestEffectFunctor_scalar_deleting_dtor(MagicItemTraversalFunctor* object, unsigned int flags)
{
    object->MagicItemTraversalFunctor::~MagicItemTraversalFunctor();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_GetCostliestEffectFunctor_scalar_deleting_dtor
#pragma pop_macro("MagicItemTraversalFunctor_DESTRUCTOR_DECLARED")

// @f4 0x14007aa70
namespace ns_BSQueuedResourceCollection_HandleEntry_scalar_deleting_dtor_BSModelDB_2 {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSQueuedResourceCollection_HandleEntry_dtor_BSModelDB_2(void* object);

void* BSQueuedResourceCollection_HandleEntry_scalar_deleting_dtor_BSModelDB_2(void* object, unsigned int flags)
{
    BSQueuedResourceCollection_HandleEntry_dtor_BSModelDB_2(object);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSQueuedResourceCollection_HandleEntry_scalar_deleting_dtor_BSModelDB_2

// @f4 0x14007aad0
#pragma push_macro("MagicItemTraversalFunctor_DESTRUCTOR_DECLARED")
namespace ns_LargestAreaFunctor_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef MagicItemTraversalFunctor_DESTRUCTOR_DECLARED
#define MagicItemTraversalFunctor_DESTRUCTOR_DECLARED
#endif

MagicItemTraversalFunctor* LargestAreaFunctor_scalar_deleting_dtor(MagicItemTraversalFunctor* object, unsigned int flags)
{
    object->MagicItemTraversalFunctor::~MagicItemTraversalFunctor();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_LargestAreaFunctor_scalar_deleting_dtor
#pragma pop_macro("MagicItemTraversalFunctor_DESTRUCTOR_DECLARED")

// @f4 0x14007ab20
#pragma push_macro("MagicItemTraversalFunctor_DESTRUCTOR_DECLARED")
namespace ns_LongestDurationFunctor_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef MagicItemTraversalFunctor_DESTRUCTOR_DECLARED
#define MagicItemTraversalFunctor_DESTRUCTOR_DECLARED
#endif

MagicItemTraversalFunctor* LongestDurationFunctor_scalar_deleting_dtor(MagicItemTraversalFunctor* object, unsigned int flags)
{
    object->MagicItemTraversalFunctor::~MagicItemTraversalFunctor();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_LongestDurationFunctor_scalar_deleting_dtor
#pragma pop_macro("MagicItemTraversalFunctor_DESTRUCTOR_DECLARED")

// @f4 0x14007ab70
namespace ns_MagicItem_scalar_deleting_dtor {
class MagicItem {
public:
    void* MagicItem_scalar_deleting_dtor(unsigned int flags);
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void MagicItem_dtor(void* object);

void* MagicItem::MagicItem_scalar_deleting_dtor(unsigned int flags)
{
    MagicItem_dtor(this);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_MagicItem_scalar_deleting_dtor

// @f4 0x14007abd0
#pragma push_macro("MagicItemTraversalFunctor_DESTRUCTOR_DECLARED")
namespace ns_MagicItemFindFunctor_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef MagicItemTraversalFunctor_DESTRUCTOR_DECLARED
#define MagicItemTraversalFunctor_DESTRUCTOR_DECLARED
#endif

MagicItemTraversalFunctor* MagicItemFindFunctor_scalar_deleting_dtor(MagicItemTraversalFunctor* object, unsigned int flags)
{
    object->MagicItemTraversalFunctor::~MagicItemTraversalFunctor();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_MagicItemFindFunctor_scalar_deleting_dtor
#pragma pop_macro("MagicItemTraversalFunctor_DESTRUCTOR_DECLARED")

// @f4 0x14007ac20
#pragma push_macro("MagicItemTraversalFunctor_DESTRUCTOR_DECLARED")
namespace ns_MagicItemFindKeywordFunctor_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef MagicItemTraversalFunctor_DESTRUCTOR_DECLARED
#define MagicItemTraversalFunctor_DESTRUCTOR_DECLARED
#endif

MagicItemTraversalFunctor* MagicItemFindKeywordFunctor_scalar_deleting_dtor(MagicItemTraversalFunctor* object, unsigned int flags)
{
    object->MagicItemTraversalFunctor::~MagicItemTraversalFunctor();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_MagicItemFindKeywordFunctor_scalar_deleting_dtor
#pragma pop_macro("MagicItemTraversalFunctor_DESTRUCTOR_DECLARED")

// @f4 0x14007ac70
namespace ns_MagicItemTraversalFunctor_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);


MagicItemTraversalFunctor* MagicItemTraversalFunctor_scalar_deleting_dtor(MagicItemTraversalFunctor* functor, uint32_t flags)
{
    functor->MagicItemTraversalFunctor::~MagicItemTraversalFunctor();
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, functor, false);
    }
    return functor;
}
}   // namespace ns_MagicItemTraversalFunctor_scalar_deleting_dtor

// @f4 0x14007acc0
namespace ns_BSModelDB_QueuedHandles_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSModelDB_QueuedHandles_dtor(void* object);

void* BSModelDB_QueuedHandles_scalar_deleting_dtor(void* object, unsigned int flags)
{
    BSModelDB_QueuedHandles_dtor(object);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSModelDB_QueuedHandles_scalar_deleting_dtor

// @f4 0x14007ad20
namespace ns_QueuedMagicItem_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t TESModelDB_TESQueuedHandles_vftable_QueuedFile[];
extern uint8_t TESModelDB_TESQueuedHandles_vftable_BSResource[];
void BSModelDB_QueuedHandles_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* QueuedMagicItem_scalar_deleting_dtor(void** self, uint32_t flags) {
    self[0] = TESModelDB_TESQueuedHandles_vftable_QueuedFile;
    self[0x60 / 8] = TESModelDB_TESQueuedHandles_vftable_BSResource;
    BSModelDB_QueuedHandles_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_QueuedMagicItem_scalar_deleting_dtor

// @f4 0x14007ad90
namespace ns_AnimationSystemUtils_TESModelAndAnimationHandles_scalar_deleting_dtor {
extern "C" void BSModelDB_QueuedHandles_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* TESModelDB_TESQueuedHandles_vftable_QueuedFile;
extern "C" void* TESModelDB_TESQueuedHandles_vftable_BSResource;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

struct TESModelAndAnimationHandles {
    void* vtable;
    uint64_t unk08[11];
    void* vtable60;
};

extern "C" TESModelAndAnimationHandles* AnimationSystemUtils_TESModelAndAnimationHandles_scalar_deleting_dtor(TESModelAndAnimationHandles* self, uint32_t flags)
{
    self->vtable = &TESModelDB_TESQueuedHandles_vftable_QueuedFile;
    self->vtable60 = &TESModelDB_TESQueuedHandles_vftable_BSResource;
    BSModelDB_QueuedHandles_dtor(self);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_AnimationSystemUtils_TESModelAndAnimationHandles_scalar_deleting_dtor

// @f4 0x14007ae00
namespace ns_TESModelDB_TESQueuedHandles_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// TESModelDB_TESQueuedHandles (src: RTTI)
struct TESModelDB_TESQueuedHandles {
    const void* const* vtable;
    char unknown08[0x58];
    const void* const* vtablePostFlushNotify;
};

// src: RTTI vtable ??_7TESQueuedHandles@TESModelDB@@6B@
extern const void* const TESModelDB_TESQueuedHandles_vftable_QueuedFile[];
// src: RTTI vtable ??_7TESQueuedHandles@TESModelDB@@6BPostFlushNotify@IEntryDB@BSResource@@@
extern const void* const TESModelDB_TESQueuedHandles_vftable_BSResource[];
void BSModelDB_QueuedHandles_dtor(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the TESModelDB_TESQueuedHandles vtable)
TESModelDB_TESQueuedHandles* TESModelDB_TESQueuedHandles_ScalarDeletingDestructor(TESModelDB_TESQueuedHandles* object, uint32_t flags)
{
    object->vtable = TESModelDB_TESQueuedHandles_vftable_QueuedFile;
    object->vtablePostFlushNotify = TESModelDB_TESQueuedHandles_vftable_BSResource;
    BSModelDB_QueuedHandles_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_TESModelDB_TESQueuedHandles_scalar_deleting_dtor

// @f4 0x14007aea0  bscore/BSTArray.inl:584
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_EffectItem_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}

// @f4 0x14007af00  bscore/BSTArray.inl:731
namespace ns_BSTArray_EffectItem_BSTArrayHeapAllocator_AddUninitialized {
struct EffectItem;  // EffectItem

// BSTArray<EffectItem*, BSTArrayHeapAllocator>
struct EffectItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t EffectItemPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(EffectItem*));
}
}   // namespace ns_BSTArray_EffectItem_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x14007af70  bscore/BSTArray.inl:1188
namespace ns_BSTArray_EffectItem_BSTArrayHeapAllocator_Clear_MagicItem {
struct EffectItem;  // EffectItem

// BSTArray<EffectItem*, BSTArrayHeapAllocator>
struct EffectItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void EffectItemPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_EffectItem_BSTArrayHeapAllocator_Clear_MagicItem

// @f4 0x14007b170  bsmain/BSQueuedResourceCollection.h:237
namespace ns_BSQueuedResourceCollection_DoClearHandles_BSModelDB_2 {
void BSTArray_Clear_BSModelDB_48(void*, bool);

void BSQueuedResourceCollection_DoClearHandles_BSModelDB_2(void* apArg1)
{
    BSTArray_Clear_BSModelDB_48((uint8_t*)apArg1 + 0x88, true);
}
}   // namespace ns_BSQueuedResourceCollection_DoClearHandles_BSModelDB_2

// @f4 0x14007b180  bsmain/BSQueuedResourceCollection.h:260
namespace ns_BSQueuedResourceCollection_DoForceLoad_BSModelDB_2 {
struct Object
{
    uint8_t unknown000[0x78];
    uint32_t unknown078;
};

void BSQueuedResourceCollection_ProcessBusyHandles_lambda_4b841932(Object* object, void* result);

void BSQueuedResourceCollection_DoForceLoad_BSModelDB_2(Object* object)
{
    uint64_t result;
    BSQueuedResourceCollection_ProcessBusyHandles_lambda_4b841932(object, &result);
    object->unknown078 = 0;
}
}   // namespace ns_BSQueuedResourceCollection_DoForceLoad_BSModelDB_2

// @f4 0x14007b1a0  bsmain/BSQueuedResourceCollection.h:234
struct UnkTarget
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    volatile unsigned int flags;  // 0x0C, state in bits 28-30
};

struct UnkSlot
{
    UnkTarget* target;  // 0x00
    void* data;         // 0x08
    unsigned int next;  // 0x10, 0xFFFFFFFF ends the chain
};

// Small array: bit 31 of capacity set means the slots are stored in place.
struct UnkSlotArray
{
    unsigned int capacity;  // 0x00
    UnkSlot* heapSlots;     // 0x08

    UnkSlot* Slots()
    {
        return (capacity & 0x80000000) ? reinterpret_cast<UnkSlot*>(&heapSlots) : heapSlots;
    }
};

struct UnkSlotList
{
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    unsigned long long unk40;
    unsigned long long unk48;
    unsigned long long unk50;
    unsigned long long unk58;
    unsigned long long unk60;
    unsigned long long unk68;
    unsigned long long unk70;
    int count;                // 0x78
    unsigned int unk7C;
    unsigned long long unk80;
    UnkSlotArray slots;       // 0x88
    unsigned long long unk98;
    unsigned long long unkA0;
    unsigned long long unkA8;
    unsigned long long unkB0;
    unsigned long long unkB8;
    unsigned long long unkC0;
    unsigned int head;        // 0xC8
};

// Unlinks every slot whose target is missing or not in state 1 or 2; returns the remaining count.
int BSQueuedResourceCollection_DoGetBusyHandleCount_BSModelDB_2(UnkSlotList* list)
{
    unsigned int* link = &list->head;
    for (unsigned int index = list->head; index != 0xFFFFFFFF; index = *link)
    {
        UnkTarget* target = list->slots.Slots()[index].target;
        if (target)
        {
            unsigned int state = target->flags & 0x70000000;
            if (state == 0x10000000 || state == 0x20000000)
            {
                link = &list->slots.Slots()[index].next;
                continue;
            }
        }
        *link = list->slots.Slots()[index].next;
        --list->count;
    }
    return list->count;
}

// @f4 0x14007b240  bsmain/BSQueuedResourceCollection.h:213
namespace ns_BSQueuedResourceCollection_DoOnRequeue_BSModelDB_2 {
// BSQueuedResourceCollection_DoOnRequeue_BSModelDB_2: 24 bytes.
// Read it with `python3 f4check.py --disasm 0x14007b240` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`

void BSQueuedResourceCollection_ProcessBusyHandles_lambda_3917b636(void* object, uint32_t* valuePtr);

void BSQueuedResourceCollection_DoOnRequeue_BSModelDB_2(void* object, void* aeOldPriority, uint32_t number)
{
    uint32_t local = number;
    BSQueuedResourceCollection_ProcessBusyHandles_lambda_3917b636(object, &local);
}
}   // namespace ns_BSQueuedResourceCollection_DoOnRequeue_BSModelDB_2

// @f4 0x14007b260  bsmain/BSQueuedResourceCollection.h:230
namespace ns_BSQueuedResourceCollection_DoRegisterPostFlush_BSModelDB_2 {
extern "C" void BSResource_IEntryDB_RegisterPostFlushNotify(void*, void*, unsigned int);
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSQueuedResourceCollection_DoRegisterPostFlush_BSModelDB_2(void* self) {
    void* p = self ? (char*)self + 0x60 : nullptr;
    BSResource_IEntryDB_RegisterPostFlushNotify(BSTSingletonSDMBase_pinstanceS_BSModelDB, p, *(uint8_t*)((char*)self + 0xf));
}
}   // namespace ns_BSQueuedResourceCollection_DoRegisterPostFlush_BSModelDB_2

// @f4 0x14007b280  bsmain/BSQueuedResourceCollection.h:249
namespace ns_BSQueuedResourceCollection_ForceLoad_BSModelDB_2 {
extern "C" void BSQueuedResourceCollection_ProcessBusyHandles_lambda_4b841932(void* a, void* b);
void BSQueuedResourceCollection_ForceLoad_BSModelDB_2(char* self)
{
    uint64_t out;
    BSQueuedResourceCollection_ProcessBusyHandles_lambda_4b841932(self, &out);
    *(uint32_t*)(self + 0x78) = 0;
}
}   // namespace ns_BSQueuedResourceCollection_ForceLoad_BSModelDB_2

// @f4 0x14007b2a0  bsmain/BSQueuedResourceCollection.h:182
extern volatile long IOTask_iStaticCounter;
extern volatile long IOTask_iStaticOffset;

class ResourceEntry {
public:
    void* vtbl;
    union {
        uint64_t m_handle;
        struct {
            uint8_t m_b08;
            uint8_t m_b09;
            uint8_t m_b0a;
            uint8_t m_b0b;
            uint8_t m_b0c;
            uint8_t m_b0d;
            uint8_t m_b0e;
            uint8_t m_type;
        } m_bytes;
    };

    void BSQueuedResourceCollection_GenerateKey();
};

void ResourceEntry::BSQueuedResourceCollection_GenerateKey()
{
    long step = 1;
    long c1 = _InterlockedExchangeAdd(&IOTask_iStaticCounter, step) + 1;
    uint8_t type = m_bytes.m_type;
    m_handle = ((long long)type << 56)
             + ((long long)(unsigned long)(_InterlockedExchangeAdd(&IOTask_iStaticOffset, step) + 1) << 16)
             + 0x2000000000000LL
             + (long long)(unsigned short)c1;
}

// @f4 0x14007b2f0  shared/magic/MagicItem.h:346
// Returns zero.
int MagicItem_GetAssociatedSkill() { return 0; }

// @f4 0x14007b300  shared/magic/MagicItem.h:189
struct VirtualObject;

// Virtual table of the object: slot 128 (+0x400) returns a pointer to a dword value.
struct VirtualObjectVtbl {
    void* slots[128];
    uint32_t* (*GetValuePtr)(VirtualObject* self);   // 400
};

struct VirtualObject {
    VirtualObjectVtbl* vtbl;
};

// Reads the dword the object's slot-128 virtual returns a pointer to.
uint32_t MagicItem_GetCostOverride(VirtualObject* object)
{
    return *object->vtbl->GetValuePtr(object);
}

// @f4 0x14007b3e0  shared/magic/EffectSetting.h:246
namespace ns_EffectSetting_IsSummonCreatureEffect {
extern "C" uint32_t EffectArchetypes_GetAssociatedFormType(uint32_t id);
    struct EffectSetting { char pad[0xd0]; uint32_t f0d0;
    bool IsSummonCreatureEffect();
};
bool EffectSetting::IsSummonCreatureEffect() { return EffectArchetypes_GetAssociatedFormType(f0d0) == 0x2d; }
}   // namespace ns_EffectSetting_IsSummonCreatureEffect

// @f4 0x14007b400  shared/magic/MagicItem.cpp:610
namespace ns_FindEqualsFunctor_MatchCondition {
// src: RTTI (??_7FindEqualsFunctor@@6B@): FindEqualsFunctor, virtual function slot 2
class FindEqualsFunctor
{
public:
    virtual ~FindEqualsFunctor();
    virtual bool MatchCondition(__int64 value);

private:
    __int64 result;
    __int64 unk10;
    __int64 pLookFor;
};

bool FindEqualsFunctor::MatchCondition(__int64 apItem)
{
    return apItem == pLookFor;
}
}   // namespace ns_FindEqualsFunctor_MatchCondition

// @f4 0x14007b410  shared/magic/MagicItem.cpp:119
bool FindNonExcludedDeliveryFunctor_MatchCondition(void* self, void* other) {
    if (!other) goto false_ret;
    void* p = *(void* *)&((fields::EffectItem *)other)->pEffectSetting;
    int v;
    if (p) v = *(int*)((char*)p + 0xf4);
    else v = 5;
    if (v == ((fields::FindNonExcludedDeliveryFunctor *)self)->eExcludedDelivery) goto false_ret;
    return true;
false_ret:
    return false;
}

// @f4 0x14007b440  shared/magic/MagicItemFindKeywordFunctor.h:38
namespace ns_MagicItemFindKeywordFunctor_MatchCondition {
class EffectSetting;
struct Effect {
    EffectItemData data;
    EffectSetting* baseEffect;
};
class BGSKeywordForm {
public:
    virtual ~BGSKeywordForm();
    virtual bool HasKeyword(const BGSKeyword* keyword, const void* instanceData) const = 0;
};
class MagicItemFindKeywordFunctor {
public:
    virtual ~MagicItemFindKeywordFunctor();
    virtual void ReservedSlot1();
    virtual bool Matches(const Effect* effect) const;
};

// src: RTTI for MagicItemFindKeywordFunctor; checks the base effect for the requested keyword.
bool MagicItemFindKeywordFunctor::Matches(const Effect* apItem) const
{
    if (apItem) {
        const BGSKeyword* keyword = *reinterpret_cast<BGSKeyword* const*>(reinterpret_cast<const uint8_t*>(this) + 0x18);
        const BGSKeywordForm* keywords = reinterpret_cast<const BGSKeywordForm*>(reinterpret_cast<const uint8_t*>(apItem->baseEffect) + 0x48);
        if (keywords->HasKeyword(keyword, 0))
            return true;
    }
    return false;
}
}   // namespace ns_MagicItemFindKeywordFunctor_MatchCondition

// @f4 0x14007b480  bscore/BSTArray.inl:1478
namespace ns_BSTArray_EffectItem_BSTArrayHeapAllocator_MoveItems_MagicItem {
struct EffectItem;  // EffectItem

// BSTArray<EffectItem*, BSTArrayHeapAllocator>
struct EffectItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void EffectItemPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(EffectItem*));
}
}   // namespace ns_BSTArray_EffectItem_BSTArrayHeapAllocator_MoveItems_MagicItem

// @f4 0x14007b4b0  bsmain/BSQueuedResourceCollection.h:244
class QueuedModelResourceCollection
{
public:
    void BSQueuedResourceCollection_OnErrorImpl_BSModelDB_NiPointer_NiNode();
};

void QueuedModelResourceCollection::BSQueuedResourceCollection_OnErrorImpl_BSModelDB_NiPointer_NiNode()
{
}

// @f4 0x14007b4c0  shared/magic/MagicItem.cpp:990
// An object holding an integer value at offset 8.
struct ValueHolder
{
    int unk00;                       // 0x00
    int unk04;                       // 0x04
    int value;                       // 0x08
};

// Returns the value stored at offset 8 of the object.
int LargestAreaFunctor_QArea(const ValueHolder* object)
{
    return object->value;
}

// @f4 0x14007b4d0  bscore/BSTSmallArray.inl:68
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    uint32_t f00;           // +0x00 flag word (0x80000000 = embedded form)
    uint32_t unk04;         // +0x04 (Q4 debt)
    void* f08;              // +0x08 embedded base or pointer

    void* BSTSmallArrayHeapAllocator_48_QBuffer();
};

void* Cls::BSTSmallArrayHeapAllocator_48_QBuffer()
{
    if (f00 & 0x80000000u) {
        return &f08;
    }
    return f08;
}

// @f4 0x14007b4f0  shared/magic/EffectSetting.h:395
namespace ns_EffectSetting_QCastingArt {
class BGSArtObject;
struct EffectSetting {
    char m_pad_0x0[0x100];
    BGSArtObject* data_pCastingArt;
    BGSArtObject* QCastingArt();
};

BGSArtObject* EffectSetting::QCastingArt() { return data_pCastingArt; }
}   // namespace ns_EffectSetting_QCastingArt

// @f4 0x14007b500  shared/magic/MagicItem.h:144
namespace ns_MagicItem_Data_QCostOverride {
// Stand-in for the owner class until include/ defines it.
struct Data {
    int iCostOverride;
    int QCostOverride();
};

// Returns the object's leading value field.
int Data::QCostOverride()
{
    return iCostOverride;
}
}   // namespace ns_MagicItem_Data_QCostOverride

// @f4 0x14007b510  shared/magic/MagicItem.cpp:859
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* GetCostliestEffectFunctor_QCostliestItem(UnkObject* self) {
    return self->unk10;
}

// @f4 0x14007b520  shared/magic/MagicItem.cpp:288
// Returns the 32-bit value stored after the first pointer in the object.
int PreloadCountVisitor_QCount(int* object)
{
    return object[2];
}

// @f4 0x14007b530  shared/magic/MagicItem.cpp:962
namespace ns_LongestDurationFunctor_QDuration {
// Stand-in for the pointed-to type until include/ defines it.
struct LongestDurationFunctor {
    uint8_t unknown0[8];
    int result_i;
    int QDuration();
};

// Reads the value through argument 1.
int LongestDurationFunctor::QDuration() { return result_i; }
}   // namespace ns_LongestDurationFunctor_QDuration

// @f4 0x14007b540  shared/magic/MagicItem.h:371
namespace ns_MagicItem_QEffect {
class EffectItem;
// MagicItem_QEffect: returns entry a_index of the pointer array whose data is at +0x98.
// src: reasoned (name unknown)
struct MagicItem {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t ObjectTemplate_ItemA_pBuffer;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t PreviewTransform_pTransform;  // 58
    uint64_t SoundTagComponent;  // 60
    uint64_t unk68;  // 68
    uint64_t strFullName;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t pKeywordsA;  // 88
    uint64_t unk90;  // 90
    void**   listOfEffects_pBuffer;  // 98

    void* MagicItem_QEffect(uint32_t a_index);
};

void* MagicItem::MagicItem_QEffect(uint32_t ai)
{
    return listOfEffects_pBuffer[ai];
}
}   // namespace ns_MagicItem_QEffect

// @f4 0x14007b550  shared/magic/MagicItemFindFunctor.h:48
// src: REASONED compares an unsigned field with the requested or fixed value.
bool DwordAt8BelowWithFFFFFFFF(const uint32_t* fields) {
    return fields[2] < 0xffffffff;
}

// @f4 0x14007b560  shared/magic/MagicItemFindFunctor.h:45
namespace ns_MagicItemFindFunctor_QFoundIndex {
// Stand-in for the pointed-to type until include/ defines it.
struct MagicItemFindFunctor {
    uint8_t unknown0[8];
    int result_i;
    int QFoundIndex();
};

// Reads the value through argument 1.
int MagicItemFindFunctor::QFoundIndex() { return result_i; }
}   // namespace ns_MagicItemFindFunctor_QFoundIndex

// @f4 0x14007b570  shared/magic/MagicItemTraversalFunctor.h:40
namespace ns_MagicItemTraversalFunctor_QIntResult {
// Stand-in for the pointed-to type until include/ defines it.
struct MagicItemTraversalFunctor {
    uint8_t unknown0[8];
    int result_i;
    int QIntResult();
};

// Reads the value through argument 1.
int MagicItemTraversalFunctor::QIntResult() { return result_i; }
}   // namespace ns_MagicItemTraversalFunctor_QIntResult

// @f4 0x14007b580  shared/magic/MagicItemTraversalFunctor.h:41
namespace ns_MagicItemTraversalFunctor_QUIntResult {
// Stand-in for the pointed-to type until include/ defines it.
struct MagicItemTraversalFunctor {
    uint8_t unknown0[8];
    int result_i;
    int QUIntResult();
};

// Reads the value through argument 1.
int MagicItemTraversalFunctor::QUIntResult() { return result_i; }
}   // namespace ns_MagicItemTraversalFunctor_QUIntResult

// @f4 0x14007b590  bssystem/BSTSmartPointer.h:468
namespace ns_BSTSmartPointerGamebryoRefCount_QueuedFile_Release {
// A reference-counted object with a virtual destructor; the count is at +0x30.
struct QueuedFile
{
	virtual ~QueuedFile();

	void* iKey;
	IOTask* pLeft;
	IOTask* pRight;
	void* ppRoot;
	void* uiParentAndBlack;
	volatile long m_refCount;
};

// Drops one reference to the object and destroys it when that was the last one.
void BSTSmartPointerGamebryoRefCount_QueuedFile_Release(QueuedFile* apPtr)
{
	if (apPtr && _InterlockedDecrement(&apPtr->m_refCount) == 0)
		delete apPtr;
}
}   // namespace ns_BSTSmartPointerGamebryoRefCount_QueuedFile_Release

// @f4 0x14007b5b0  bssystem/BSTSmartPointer.h:468
struct B5Obj {
    int unk08, unk0C, unk10, unk14, unk18, unk1C, unk20, unk24, unk28, unk2C;
    int refcount;
    virtual void release(int arg);
};

void BSTSmartPointerGamebryoRefCount_Release(B5Obj* self)
{
    if (self && _InterlockedDecrement((long*)&self->refcount) == 0)
        self->release(1);
}

// @f4 0x14007b5d0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_EffectItem_BSTArrayHeapAllocator_RemoveFast {
struct EffectItem;  // EffectItem

// BSTArray<EffectItem*, BSTArrayHeapAllocator>
struct EffectItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_EffectItem_BSTArrayHeapAllocator_RemoveFast(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void EffectItemPtrArray::BSTArray_EffectItem_BSTArrayHeapAllocator_RemoveFast(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t remaining = size - aiIndex - aiHowMany;
    uint32_t moveCount = remaining < aiHowMany ? remaining : aiHowMany;
    MoveItems(data, aiIndex, size - moveCount, moveCount, sizeof(EffectItem*));
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_EffectItem_BSTArrayHeapAllocator_RemoveFast

// @f4 0x14007b680  shared/magic/MagicItem.cpp:290
namespace ns_PreloadCountVisitor_VisitModel {
// Stand-in for the owner class until include/ defines it.
struct PreloadCountVisitor {
    uint8_t unknown0[8];
    int uiCount;
    void VisitModel();
};

// Advances the object's counter.
void PreloadCountVisitor::VisitModel()
{
    uiCount++;
}
}   // namespace ns_PreloadCountVisitor_VisitModel

// @f4 0x14007b690  shared/magic/MagicItem.cpp:310
namespace ns_PreloadModelsVisitor_VisitModel {
struct ManagerSource;
struct Manager;
struct HandledObject;

// The options passed with a request: two 32-bit values and a byte of switches.
struct RequestOptions
{
	int m_value0;
	int m_value1;
	unsigned char m_switch0 : 1;
	unsigned char m_switch1 : 1;
	unsigned char m_switch2 : 1;
	unsigned char m_switch3 : 1;
	unsigned char m_switch4 : 1;
	unsigned char m_switch5 : 1;
	unsigned char m_switch6 : 1;
	unsigned char m_switch7 : 1;
};

Manager** BSAutoQueuedResourceCollection_operator_arrow_AnimationSystemUtils(ManagerSource* a_source);
void TESModelDB_TESQueuedHandles_AddRequest(Manager* a_manager, HandledObject* a_object, RequestOptions* a_options);

// Hands an object to the manager reached through the owner's source, with fixed options.
struct PreloadModelsVisitor
{
	void* unk00;
	ManagerSource* pQueued;

	void PreloadModelsVisitor_VisitModel(HandledObject* a_object);
};

void PreloadModelsVisitor::PreloadModelsVisitor_VisitModel(HandledObject* apModel)
{
	if (apModel)
	{
		RequestOptions options;
		options.m_value0 = 0;
		options.m_value1 = 0;
		options.m_switch0 = 1;
		options.m_switch1 = 0;
		options.m_switch2 = 1;
		options.m_switch3 = 1;
		options.m_switch4 = 0;
		options.m_switch5 = 1;
		TESModelDB_TESQueuedHandles_AddRequest(*BSAutoQueuedResourceCollection_operator_arrow_AnimationSystemUtils(pQueued), apModel, &options);
	}
}
}   // namespace ns_PreloadModelsVisitor_VisitModel

// @f4 0x14007b6e0  shared/magic/MagicItem.cpp:295
namespace ns_PreloadCountVisitor_VisitWeapon {
// Counts the objects it is asked about: bumps the running total.
struct PreloadCountVisitor
{
    virtual void VisitModel();
    virtual void VisitWeapon();

    int count;                       // 0x08
};

void PreloadCountVisitor::VisitWeapon()
{
    count++;
}
}   // namespace ns_PreloadCountVisitor_VisitWeapon

// @f4 0x14007b6f0  shared/magic/MagicItem.cpp:316
namespace ns_PreloadModelsVisitor_VisitWeapon {
struct PreloadModelOptions {
  explicit PreloadModelOptions(uint32_t id)
      : formId(id), priority(0), requestModel(true), background(false),
        requestTextures(true), retainModel(true), immediate(false),
        allowQueue(true) {}
  uint32_t formId;
  uint32_t priority;
  bool requestModel : 1;
  bool background : 1;
  bool requestTextures : 1;
  bool retainModel : 1;
  bool immediate : 1;
  bool allowQueue : 1;
};
struct ModelPreloadVisitor {
  void **vtable;
  void *loader;
};
extern uint32_t TES_GetLODMult(void *form);
extern void **BSAutoQueuedResourceCollection_operator_arrow_AnimationSystemUtils(void *loader);
extern uint32_t TESModelDB_TESQueuedHandles_AddRequest(void *loader, void *model,
                              const PreloadModelOptions *options);

// src: RTTI PreloadModelsVisitor; reasoned model preload request construction.
uint32_t PreloadVisitedModel(ModelPreloadVisitor *visitor, void *apWeapon) {
  void *model = apWeapon ? static_cast<uint8_t *>(apWeapon) + 0x78 : 0;
  PreloadModelOptions options(TES_GetLODMult(apWeapon));
  void **loader = BSAutoQueuedResourceCollection_operator_arrow_AnimationSystemUtils(visitor->loader);
  return TESModelDB_TESQueuedHandles_AddRequest(*loader, model, &options);
}
}   // namespace ns_PreloadModelsVisitor_VisitWeapon

// @f4 0x1429a43f0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_MagicItem[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_MagicItem()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_MagicItem, 0);
}
