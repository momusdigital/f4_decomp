// Functions of shared/tesforms/objects/BGSConstructibleObject in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "shared/BGSTypedKeywordValue.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HashTable.h"
#include "shared/IFormFactory.h"
#include "shared/ManagedObject.h"
#include "shared/ReadWriteLock.h"
#include "shared/ScatterGrowSlot.h"
#include "shared/ScatterTable.h"
#include "shared/ScatterTableCounts.h"
#include "shared/ScatterTableEntry.h"
#include "shared/TESCondition.h"
#include "shared/TableEntry.h"
#include "shared/ScrapBuffer.h"
#include "shared/TESModel.h"
#include "shared/BGSLocalizedStringDL.h"
#include "shared/BSTArrayIterator.h"
#include "ENUM_FORM_ID.h"
#include "NiAVObject.h"
#include "types/TESLeveledList.h"
#include "types/ContainerItemExtra.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/BGSKeyword.h"
#include "types/TESConditionItem.h"
#include "TESObjectREFR.h"
#include "types/BGSPerk.h"
#include "types/BGSPickupPutdownSounds.h"
#include "types/TESDescription.h"
#include "enums/BSContainer.h"
#include "enums/LeveledListAllBelowForce.h"

// @f4 0x1402e74c0  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSConstructibleObject_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x1402e74e0  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool BGSConstructibleObject_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::BGSConstructibleObject_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x1402e7520  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSConstructibleObject_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x1402e7530  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSConstructibleObject_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSConstructibleObject_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSConstructibleObject_lambda_3917b636_operator_call

// @f4 0x1402e7580  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSConstructibleObject_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSConstructibleObject_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSConstructibleObject_lambda_4b841932_operator_call

// @f4 0x1402e75f0  bsmain/Setting.h:704
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int BGSConstructibleObject_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}

// @f4 0x1402e7650  bsmain/Setting.h:728
namespace ns_BGSConstructibleObject_lambda_8070c6ed_operator_call {
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Add();
    virtual void Remove();
    virtual void WriteSetting();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int BGSConstructibleObject_lambda_8070c6ed_operator_call(CheckAll* state, Unused* unused, Item* apSetting)
{
    if (apSetting)
        *state->result &= state->checker->Check(apSetting);
    return BSContainer::Continue;
}
}   // namespace ns_BGSConstructibleObject_lambda_8070c6ed_operator_call

// @f4 0x1402e7690  shared/tesforms/objects/BGSConstructibleObject.cpp:89
namespace ns_BGSConstructibleObject_ctor {
void TESForm_ctor(void* form) throw();
void BGSPickupPutdownSounds_ctor(void* sounds) throw();
void TESDescription_ctor(void* description) throw();
void TESCondition_ctor(void* list) throw();

class __declspec(novtable) TESForm {
public:
    TESForm() throw()
    {
        TESForm_ctor(this);
    }

    virtual void Slot0();

    char unknown8[0x12];
    uint8_t formType;
    char unknown1B[5];
};

class __declspec(novtable) BGSPickupPutdownSounds {
public:
    BGSPickupPutdownSounds() throw()
    {
        BGSPickupPutdownSounds_ctor(this);
    }

    virtual void SlotA();

    char unknown8[0x10];
};

class __declspec(novtable) TESDescription {
public:
    TESDescription() throw()
    {
        TESDescription_ctor(this);
    }

    virtual void SlotB();

    char unknown8[0x10];
};

struct BGSConstructibleObjectList {
    BGSConstructibleObjectList() throw()
    {
        TESCondition_ctor(this);
    }

    char unknown0[8];
};

struct BGSConstructibleObjectFields {
    BGSConstructibleObjectFields()
    {
        uint32_t* pFlag = &unknown70;
        *pFlag = 1;
        unknown78 = 0;
        unknown80 = 0;
        unknown60 = 0;
        unknown68 = 0;
        unknown50 = 0;
    }

    void* unknown50;
    BGSConstructibleObjectList list;
    void* unknown60;
    void* unknown68;
    uint32_t unknown70;
    uint32_t unknown74;
    void* unknown78;
    uint32_t unknown80;
};

class BGSConstructibleObject : public TESForm, public BGSPickupPutdownSounds, public TESDescription {
public:
    BGSConstructibleObject() throw();

    virtual void SlotC();

    BGSConstructibleObjectFields fields;
};

// src: RTTI
BGSConstructibleObject::BGSConstructibleObject() throw()
{
    formType = 0x8f;
}
}   // namespace ns_BGSConstructibleObject_ctor

// @f4 0x1402e7720  shared/tesforms/objects/BGSConstructibleObject.cpp:101
namespace ns_BGSConstructibleObject_dtor {
struct MemoryManager
{
	void MemoryManager_UpdateInitState(int32_t* a_state) throw();  // one-time singleton setup
	void Deallocate(void* a_block, bool a_aligned) throw();

	static MemoryManager& GetSingleton();
};

extern MemoryManager MemoryManager_Instance_cbuffer;  // the MemoryManager singleton
extern int32_t MemoryManager_Instance_uiinitFence;        // its init state (2 = ready)

inline MemoryManager& MemoryManager::GetSingleton()
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
	return MemoryManager_Instance_cbuffer;
}


class __declspec(novtable) BGSPickupPutdownSounds
{
public:
	~BGSPickupPutdownSounds() { BGSPickupPutdownSounds_dtor(); }
	void BGSPickupPutdownSounds_dtor() throw();

	virtual void Unk00();

	uint8_t unk08[0x10];
};

class BaseFormComponent  // src: RTTI
{
public:
	virtual ~BaseFormComponent() {}
};

class __declspec(novtable) TESDescription : public BaseFormComponent  // src: RTTI
{
public:
	uint8_t unk08[0x18];
};

struct ComponentList
{
	~ComponentList() { TESCondition_dtor(); }
	void TESCondition_dtor() throw();

	uint8_t storage[0x20];
};

// Heap array whose block is always freed.
struct RequirementArray
{
	~RequirementArray()
	{
		void* block = data;
		MemoryManager::GetSingleton().Deallocate(block, false);
		data = 0;
		capacity = 0;
	}

	void*    data;      // 00
	uint32_t capacity;  // 08
	uint32_t pad0C;     // 0C
	uint32_t size;      // 10
};

// src: RTTI (BGSConstructibleObject) - destructor
class BGSConstructibleObject : public TESForm, public BGSPickupPutdownSounds, public TESDescription
{
public:
	virtual ~BGSConstructibleObject();
	virtual void Unk00();

	void BGSConstructibleObject_ClearData() throw();  // release the recipe data

	ComponentList    components;    // 58
	RequirementArray requirements;  // 78
};

BGSConstructibleObject::~BGSConstructibleObject()
{
	BGSConstructibleObject_ClearData();
}
}   // namespace ns_BGSConstructibleObject_dtor

// @f4 0x1402e77d0  shared/tesforms/objects/BGSConstructibleObject.cpp:107
namespace ns_BGSConstructibleObject_InitializeData {
// Sets a constructible object form's data to its defaults: no created item, no bench keyword, no required items.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESForms.h.
class TESForm;
class BGSKeyword;

// src: RTTI (BGSConstructibleObject)
class BGSConstructibleObject
{
public:
    void InitializeData();

    unsigned char unknown000[0x50];
    void* requiredItems;
    unsigned char unknown058[0x8];
    TESForm* createdItem;
    BGSKeyword* benchKeyword;
};

void BGSConstructibleObject::InitializeData()
{
    createdItem = 0;
    benchKeyword = 0;
    requiredItems = 0;
}
}   // namespace ns_BGSConstructibleObject_InitializeData

// @f4 0x1402e77f0  shared/tesforms/objects/BGSConstructibleObject.cpp:115
namespace ns_BGSConstructibleObject_ClearData {
struct RegistryEntry {
    void* key;
    void* value;
    RegistryEntry* next;
};

struct BGSConstructibleObject {
    uint8_t unk00[0x50];
    uint8_t member50[8];
    uint8_t member58[0x20];
    void* buffer;
    uint32_t bufferCapacity;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t RecipeMenuArtMap_uiSize;
extern uint32_t RecipeMenuArtMap_uiFree;
extern RegistryEntry* RecipeMenuArtMap_pTerminator;
extern RegistryEntry* RecipeMenuArtMap_pTable;

void MemoryManager_UpdateInitState(void* manager, void* state);
void TESCondition_ClearAllConditionItems(void* member);
void BGSTypedFormValuePair_Clear(void* member);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, int seed);

void BGSConstructibleObject_ClearData(BGSConstructibleObject* object)
{
    TESCondition_ClearAllConditionItems(object->member58);
    BGSTypedFormValuePair_Clear(object->member50);
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, object, 0);
    RegistryEntry* entries = RecipeMenuArtMap_pTable;
    if (entries) {
        RegistryEntry* entry = &entries[hash & (RecipeMenuArtMap_uiSize - 1)];
        if (entry->next) {
            RegistryEntry* sentinel = RecipeMenuArtMap_pTerminator;
            RegistryEntry* previous = 0;
            do {
                if (entry->key == object) {
                    RegistryEntry* next = entry->next;
                    if (next == sentinel) {
                        if (previous) {
                            previous->next = sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(RegistryEntry), next, sizeof(RegistryEntry));
                        next->next = 0;
                    }
                    ++RecipeMenuArtMap_uiFree;
                    break;
                }
                previous = entry;
                entry = entry->next;
            } while (entry != sentinel);
        }
    }
    void* buffer = object->buffer;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Instance_cbuffer.Deallocate(buffer, false);
    object->buffer = 0;
    object->bufferCapacity = 0;
}
}   // namespace ns_BGSConstructibleObject_ClearData

// @f4 0x1402e7900  shared/tesforms/objects/BGSConstructibleObject.cpp:184
namespace ns_BGSConstructibleObject_Load {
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
    CHUNK_YNAM = 0x4D414E59,
    CHUNK_ZNAM = 0x4D414E5A,
    CHUNK_DESC = 0x43534544,
    CHUNK_FVPA = 0x41505646,
    CHUNK_CTDA = 0x41445443,
    CHUNK_CNAM = 0x4D414E43,
    CHUNK_BNAM = 0x4D414E42,
    CHUNK_ANAM = 0x4D414E41,
    CHUNK_FNAM = 0x4D414E46,
    CHUNK_INTV = 0x56544E49,
    CHUNK_NAM1 = 0x314D414E,
    CHUNK_NAM2 = 0x324D414E,
    CHUNK_NAM3 = 0x334D414E,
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
    virtual void ClearData();                                     // slot 8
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
    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;      // 14
    uint8_t pad18[0x1a - 0x18];
    uint8_t m_formType;     // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);                           // looks a form up by its form ID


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
    void TESFullName_LoadFullNameChunk(TESFile* file);                            // loads FULL

    uint8_t pad08[0x10 - 0x08];
};

class BGSArtObject;
class BGSConstructibleObject;

class BGSPickupPutdownSounds
{
public:
    virtual ~BGSPickupPutdownSounds();

    BGSSoundDescriptorForm* m_pickupSound;      // 08
    BGSSoundDescriptorForm* m_putdownSound;     // 10
};

class TESDescription
{
public:
    virtual ~TESDescription();
    void LoadDescriptionData(TESFile* file);                           // loads DESC

    uint8_t pad08[0x18 - 0x08];
};

// The required components (FVPA).  src: modding community (BGSConstructibleObject::requiredItems)
struct ConstructibleComponents
{
    void BGSTypedFormValuePair_Load(TESFile* file);                           // loads FVPA

    void* m_items;
};

// stand-in: TESCondition
struct TESCondition
{
    void Load(TESFile* file);                           // loads CTDA

    TESConditionItem* m_head;
};

// The category keywords (FNAM).  src: reasoned name
struct ConstructibleFilterKeywords
{
    void BGSTypedKeywordValueArray_9_LoadData(TESFile* file, BGSConstructibleObject* owner);   // loads FNAM

    BGSKeyword** m_keywords;
};

class BGSConstructibleObject : public TESForm, public BGSPickupPutdownSounds, public TESDescription
{
public:
    bool Load(TESFile* file);
    void BGSConstructibleObject_SetMenuArt(BGSArtObject* menuArtObject);             // sets the menu art object

    ConstructibleComponents m_components;       // 50
    TESCondition m_conditions;                  // 58
    TESForm* m_createdItem;                     // 60
    BGSKeyword* m_benchKeyword;                 // 68
    uint32_t m_data;                            // 70
    ConstructibleFilterKeywords m_filterKeywords;   // 78
};

// src: RTTI (BGSConstructibleObject vtable slot 9 = TESForm::Load in the modding community's TESForm layout)
bool BGSConstructibleObject::Load(TESFile* apFile)
{
    LoadForm(apFile);
    TESForm_SetInitialized(false);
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
        case CHUNK_YNAM: {
            uint32_t formID = 0;
            apFile->GetChunkData(&formID, 4);
            m_pickupSound = (BGSSoundDescriptorForm*)(uintptr_t)formID;
            break;
        }
        case CHUNK_ZNAM: {
            uint32_t formID = 0;
            apFile->GetChunkData(&formID, 4);
            m_putdownSound = (BGSSoundDescriptorForm*)(uintptr_t)formID;
            break;
        }
        case CHUNK_DESC:
            static_cast<TESDescription*>(this)->LoadDescriptionData(apFile);
            break;
        case CHUNK_FVPA:
            m_components.BGSTypedFormValuePair_Load(apFile);
            break;
        case CHUNK_CTDA:
            m_conditions.Load(apFile);
            break;
        case CHUNK_CNAM: {
            uint32_t formID = 0;
            apFile->GetChunkData(&formID, 4);
            m_createdItem = (TESForm*)(uintptr_t)formID;
            break;
        }
        case CHUNK_BNAM: {
            uint32_t formID = 0;
            apFile->GetChunkData(&formID, 4);
            m_benchKeyword = (BGSKeyword*)(uintptr_t)formID;
            break;
        }
        case CHUNK_ANAM: {
            BGSArtObject* menuArtObject = 0;
            uint32_t formID = 0;
            if (apFile->GetChunkData(&formID, 4))
                menuArtObject = (BGSArtObject*)(uintptr_t)formID;
            BGSConstructibleObject_SetMenuArt(menuArtObject);
            break;
        }
        case CHUNK_FNAM:
            m_filterKeywords.BGSTypedKeywordValueArray_9_LoadData(apFile, this);
            break;
        case CHUNK_INTV:
            apFile->GetChunkData(&m_data, 4);
            break;
        case CHUNK_NAM1:
        case CHUNK_NAM2:
        case CHUNK_NAM3: {
            uint32_t unused = 0;
            apFile->GetChunkData(&unused, 4);
            break;
        }
        case CHUNK_STCP:
            LoadSoundTagComponent(apFile);
            break;
        case CHUNK_PTRN:
            LoadPreviewTransform(apFile);
            break;
        }
        if (!apFile->NextChunk())
            break;
        chunk = apFile->GetTESChunk();
    }
    return true;
}
}   // namespace ns_BGSConstructibleObject_Load

// @f4 0x1402e7c80  shared/tesforms/objects/BGSConstructibleObject.cpp:127
namespace ns_BGSConstructibleObject_InitItemImpl {
class TESFile;
class TESFileArray;
class TESForm {
public:
  virtual ~TESForm();
  TESFileArray* sourceFiles;
  unsigned formFlags, formID;
  unsigned short changeFlags;
  unsigned char formType;
  bool IsInitialized() const { return ((formFlags >> 3) & 1) != 0; }
  bool IsDeleted() const { return ((formFlags >> 5) & 1) != 0; }
};
class BGSArtObject : public TESForm {};
class BGSListForm : public TESForm {
public:
  TESForm **pFormsData;
  unsigned __int64 uiCapacity;
  unsigned uiSize;
  TESForm **begin() { return empty() ? 0 : pFormsData; }
  bool empty() const { return uiSize == 0; }
  TESForm **end() { return empty() ? 0 : pFormsData + uiSize; }
};
class BGSConstructibleObject;
extern void BGSTypedFormValuePair_InitItem(void *arpPairs, TESForm *apOwner);
extern void TESCondition_InitItem(TESCondition *self, TESForm *apOwner);
extern TESFile *TESForm_GetFile(const TESForm *self, int aiIndex);
extern void TESForm_AddCompileIndex(unsigned int &aiID, TESFile *apFile);
extern TESForm *TESForm_GetFormByNumericID(unsigned int aiSearchID);
extern TESForm *BGSConstructibleObject_GetMenuArt(const BGSConstructibleObject *self);
extern void BGSConstructibleObject_SetMenuArt(BGSConstructibleObject *self, BGSArtObject *apObj);
extern void TESForm_SetInGameFormFlags(TESForm *self, unsigned short ausFlags, bool abBool);
extern void TESForm_SetInitialized(TESForm *self, bool abInit);

template <class T> inline T *LookupForm(unsigned id) { return dynamic_cast<T *>(TESForm_GetFormByNumericID(id)); }
template <> inline TESForm *LookupForm(unsigned id) { return TESForm_GetFormByNumericID(id); }
template <class T> inline void LinkForm(T *&field, TESForm *owner) {
  unsigned id = static_cast<unsigned>(reinterpret_cast<uintptr_t>(field));
  if (id) {
    TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
    field = LookupForm<T>(id);
  }
}

class BGSConstructibleObject : public TESForm {
public:
  char components[0x50 - sizeof(TESForm)];
  void *pRequiredItemA;
  TESCondition *Conditions;
  TESForm *pCreatedItem;
  BGSKeyword *pBenchKeyword;
  virtual void InitItemImpl();
};

// src: PC_PDB_2019 0x1402e7c80
void BGSConstructibleObject::InitItemImpl() {
  if (!IsInitialized()) {
    BGSTypedFormValuePair_InitItem(&pRequiredItemA, this);
    TESCondition_InitItem(reinterpret_cast<TESCondition *>(&Conditions), this);
    LinkForm(pCreatedItem, this);
    LinkForm(pBenchKeyword, this);
    if (TESForm *pArt = BGSConstructibleObject_GetMenuArt(this)) {
      BGSArtObject *pMenuArt = static_cast<BGSArtObject *>(pArt);
      LinkForm(pMenuArt, this);
      BGSConstructibleObject_SetMenuArt(this, pMenuArt);
    }
    if (pCreatedItem && !IsDeleted()) {
      if (pCreatedItem->formType == 0x5e) {
        BGSListForm *pList = static_cast<BGSListForm *>(pCreatedItem);
        for (TESForm **it = pList->begin(), **last = pList->end(); it != last; ++it)
          if (*it)
            TESForm_SetInGameFormFlags(*it, 1, true);
      } else {
        TESForm_SetInGameFormFlags(pCreatedItem, 1, true);
      }
    }
    TESForm_SetInitialized(this, true);
  }
}
}   // namespace ns_BGSConstructibleObject_InitItemImpl

// @f4 0x1402e7e30  shared/tesforms/objects/BGSConstructibleObject.cpp:271
// src: RTTI (class key)
// src: RTTI (class key)
class BGSConstructibleObject;

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void BSCRC32_GenerateCRC_uint64(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the recipe to menu art hash table.  src: reasoned (key, value, next: 24 bytes)
struct MenuArtEntry {
    const BGSConstructibleObject* key;
    TESForm* value;
    MenuArtEntry* next;
};

// A hash table from recipe to menu art.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct MenuArtMap {
    MenuArtEntry* Find(const BGSConstructibleObject* const& key) const
    {
        uint32_t hash;
        BSCRC32::BSCRC32_GenerateCRC_uint64(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        MenuArtEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        while (entry && entry->key != key) {
            entry = entry->next;
            if (entry && entry == sentinel) {
                return 0;
            }
        }
        return entry;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    MenuArtEntry* sentinel;
    uint64_t pad20;
    MenuArtEntry* entries;
};

// The recipe to menu art table.  src: reasoned (read by GetMenuArt)
extern MenuArtMap RecipeMenuArtMap;

// A crafting recipe.  src: RTTI
class BGSConstructibleObject {
public:
    TESForm* GetMenuArt() const;
};

// The art shown for this recipe in the crafting menu, or none.  src: modding community (Buffout 4 PDB)
TESForm* BGSConstructibleObject::GetMenuArt() const
{
    TESForm* art = 0;
    MenuArtEntry* entry = RecipeMenuArtMap.Find(this);
    if (entry) {
        art = entry->value;
    }
    return art;
}

// @f4 0x1402e7eb0  shared/tesforms/objects/BGSConstructibleObject.cpp:278
namespace ns_BGSConstructibleObject_SetMenuArt {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

class BGSArtObject;

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

class BGSConstructibleObject;

typedef BSTScatterTableTraits<const BGSConstructibleObject*, BGSArtObject*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const BGSConstructibleObject*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const BGSConstructibleObject*, BGSArtObject*,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    OverrideTraits;

extern BSTScatterTable<OverrideTraits> RecipeMenuArtMap_at_8;        // BGSConstructibleObject -> menu art

// src: PC_PDB_2019
class BGSConstructibleObject
{
public:
    void SetMenuArt(BGSArtObject* apObj);
};

// src: PC_PDB_2019 0x1402e7eb0
void BGSConstructibleObject::SetMenuArt(BGSArtObject* apObj)
{
    if (apObj)
        RecipeMenuArtMap_at_8.SetAt(this, apObj);
    else
        RecipeMenuArtMap_at_8.Remove(this);
}
}   // namespace ns_BGSConstructibleObject_SetMenuArt

// @f4 0x1402e8020  shared/tesforms/objects/BGSConstructibleObject.cpp:299
namespace ns_BGSConstructibleObject_CanBeCreatedOnWorkbench {
struct BGSKeywordForm {
    virtual void Slot0();
    virtual bool Query(void* key, void* extra);
};

class TESFileArray;
class BGSSoundDescriptorForm;
class TESConditionItem;
class TESForm;
class BGSKeyword;
struct BGSConstructibleObject {
        void* unk00;
    TESFileArray* SourceFiles;
    void* unk10;
    void* unk18;
    void* unk20;
    BGSSoundDescriptorForm* pPickupSound;
    BGSSoundDescriptorForm* pPutdownSound;
    void* unk38;
    void* unk40;
    void* unk48;
    void* pRequiredItemA;
    void* Conditions;
        TESForm* pCreatedItem;
    BGSKeyword* pBenchKeyword;
};

class BGSTransform;
class BGSMaterialSwap;
class DestructibleObjectData;
struct TESFurniture {
        void* unk00;
    TESFileArray* SourceFiles;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* ObjectTemplate_ItemA_pBuffer;
    void* unk40;
    void* unk48;
    void* unk50;
    BGSTransform* PreviewTransform_pTransform;
    void* SoundTagComponent;
    void* unk68;
    void* strFullName;
    void* unk78;
    void* cModel;
    void* pTexturesA;
    void* pMaterialsA;
    void* pAddonsA;
    void* unka0;
    BGSMaterialSwap* pSwapForm;
    void* unkb0;
    void* unkb8;
    DestructibleObjectData* pData;
    void* unkc8;
    void* unkd0;
    BGSKeywordForm source;
};

extern void* pPlayer_2;

bool TESCondition_IsTrue_TESObjectREFR(void** slot, void* a, void* b);

bool BGSConstructibleObject_CanBeCreatedOnWorkbench(BGSConstructibleObject* self, TESFurniture* apBench, bool abCheckConditions) {
    bool found;
    if (apBench) {
        found = apBench->source.Query(self->pBenchKeyword, 0);
        if (found && self->Conditions && abCheckConditions) {
            return TESCondition_IsTrue_TESObjectREFR(&self->Conditions, pPlayer_2, pPlayer_2);
        }
    } else {
        found = false;
    }
    return found;
}
}   // namespace ns_BGSConstructibleObject_CanBeCreatedOnWorkbench

// @f4 0x1402e8090  shared/tesforms/objects/BGSConstructibleObject.cpp:315
namespace ns_BGSConstructibleObject_PlayerPassesConditions {
extern "C" void* pPlayer_2;
extern "C" bool  TESCondition_IsTrue_TESObjectREFR(void* field, void* a, void* b);

// src: reasoned name
class TESConditionItem;
struct BGSConstructibleObject
{
    uint8_t m_auGap00[0x58];
    TESConditionItem*   Conditions;  // 0x58
    bool PlayerPassesConditions();
};

// src: reasoned name
bool BGSConstructibleObject::PlayerPassesConditions()
{
    if (Conditions)
    {
        void* global = pPlayer_2;
        if (!TESCondition_IsTrue_TESObjectREFR(&Conditions, global, global))
            return false;
    }

    return true;
}
}   // namespace ns_BGSConstructibleObject_PlayerPassesConditions

// @f4 0x1402e80e0  shared/tesforms/objects/BGSConstructibleObject.cpp:380
namespace ns_BGSConstructibleObject_CalcRequiredItemListForTier {
struct Form;
struct CollectedForms;

struct LeveledEntry
{
    Form* form;
    uint32_t entryInfo;
};

struct LeveledEntries
{
    LeveledEntry* entries;
    size_t capacity;
    uint32_t count;

    LeveledEntry* Iterator(uint32_t index) const
    {
        LeveledEntry* iterator = 0;
        if (count)
            iterator = entries + index;
        return iterator;
    }
};

struct CollectionContext
{
    CollectedForms* result;
    uint32_t request;
};

struct BGSConstructibleObject
{
    uint8_t formState[0x50];
    LeveledEntries* pRequiredItemA;

    void BGSConstructibleObject_CalcRequiredItemListForTier(CollectedForms* result, uint32_t request);
};

void BGSTypedFormValuePair_Clear(CollectedForms* result);
uint32_t BGSConstructibleObject_lambda_8bb27b98_operator_call(CollectionContext* context, Form* form, uint32_t entryInfo);

void BGSConstructibleObject::BGSConstructibleObject_CalcRequiredItemListForTier(CollectedForms* arpRequiredItemA, uint32_t auiTier)
{
    BGSTypedFormValuePair_Clear(arpRequiredItemA);
    LeveledEntries* list = pRequiredItemA;
    CollectionContext context = { arpRequiredItemA, auiTier };
    if (list)
    {
        LeveledEntry* current = list->Iterator(0);
        LeveledEntry* end = list->Iterator(list->count);
        for (; current != end; ++current)
        {
            if (!BGSConstructibleObject_lambda_8bb27b98_operator_call(&context, current->form, current->entryInfo))
                break;
        }
    }
}
}   // namespace ns_BGSConstructibleObject_CalcRequiredItemListForTier

// @f4 0x1402e8170  shared/tesforms/objects/BGSConstructibleObject.cpp:585
namespace ns_BGSConstructibleObject_RefHasRequiredItems_BSTArray {
extern "C" bool TESObjectREFR_MakeInventoryChanges(void* self);
extern "C" bool BGSConstructibleObject_ListHasRequiredItems(void* self, void* a, void* b, uint8_t c);

class BGSInventoryList;

extern "C" bool BGSConstructibleObject_RefHasRequiredItems_BSTArray(void* apRequiredItemA, TESObjectREFR& arRef, void* apOutItemA, bool aRepairing)
{
    if (TESObjectREFR_MakeInventoryChanges(&arRef)) {
        if (BGSConstructibleObject_ListHasRequiredItems(apRequiredItemA, arRef.pInventoryList, apOutItemA, aRepairing)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BGSConstructibleObject_RefHasRequiredItems_BSTArray

// @f4 0x1402e81e0  shared/tesforms/objects/BGSConstructibleObject.cpp:603
namespace ns_BGSConstructibleObject_ListHasRequiredItems {
struct Node {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
};

struct CallArgs {
    bool* flagArg;
    bool* result;
    void* value;
    Node** node;
    void** context;
};

void BSScrapArrayAllocator_Deallocate(Node* node);
void BGSTypedFormValuePair_ForEachPair_lambda_b5ffa131(CallArgs* args, void* context);

bool BGSConstructibleObject_ListHasRequiredItems(void* apRequiredItemA, void* arList, Node* apOutItemA, bool aRepairing)
{
    bool bhasall = true;
    Node* activeNode = apOutItemA;
    if (apOutItemA != 0 && apOutItemA->unk08 != 0) {
        BSScrapArrayAllocator_Deallocate(activeNode);
        activeNode->unk18 = 0;
    }
    if (apRequiredItemA != 0) {
        CallArgs args;
        args.flagArg = &aRepairing;
        args.result = &bhasall;
        args.value = arList;
        args.node = &apOutItemA;
        args.context = &apRequiredItemA;
        BGSTypedFormValuePair_ForEachPair_lambda_b5ffa131(&args, apRequiredItemA);
    }
    return bhasall;
}
}   // namespace ns_BGSConstructibleObject_ListHasRequiredItems

// @f4 0x1402e8280  shared/tesforms/objects/BGSConstructibleObject.cpp:641
namespace ns_BGSConstructibleObject_RequiredItemArrayHasItem {
template<class T0, class T1> struct BSTTuple {
    T0 first;
    T1 second;
};

template<class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

class TESBoundObject;

namespace BGSTypedFormValuePair {
    union SharedVal {
        unsigned int i;
        float f;
    };
}

typedef BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal> RequiredItem;
typedef BSTTuple<TESBoundObject*, unsigned int> OwnedItem;

// BGSTypedFormValuePair::GetPairAtIndex
extern const RequiredItem* BGSTypedFormValuePair_GetPairAtIndex(BSTArray<RequiredItem, BSTArrayHeapAllocator>* apPairs, unsigned int auiIndex);

struct HasComponentClosure {
    unsigned int& uihas;
    TESForm*& prequireditem;
    unsigned int& uiscaledcount;
    bool& bhasit;
    unsigned int*& apiOutNeedsMore;
    HasComponentClosure(unsigned int& arHas, TESForm*& arItem, unsigned int& arCount, bool& arHasIt, unsigned int*& arNeedsMore)
        : uihas(arHas), prequireditem(arItem), uiscaledcount(arCount), bhasit(arHasIt), apiOutNeedsMore(arNeedsMore) {}
};

// BSTArray<BSTTuple<TESBoundObject*, unsigned int>, BSScrapArrayAllocator>::ForEach<lambda>
extern void BSTArray_ForEach_lambda_aa5ef523(const BSScrapArray<OwnedItem>* apArray, const HasComponentClosure& arFunctor);

class BGSConstructibleObject {
public:
    static bool RequiredItemArrayHasItem(BSTArray<RequiredItem, BSTArrayHeapAllocator>* apRequiredItemA, unsigned int auiItemIndex,
                                         const BSScrapArray<OwnedItem>* apOutItemA, unsigned int* apiOutNeedsMore);
};

// src: PC_PDB_2019 0x1402e8280
bool BGSConstructibleObject::RequiredItemArrayHasItem(BSTArray<RequiredItem, BSTArrayHeapAllocator>* apRequiredItemA,
                                                      unsigned int auiItemIndex, const BSScrapArray<OwnedItem>* apOutItemA,
                                                      unsigned int* apiOutNeedsMore) {
    TESForm* prequireditem;
    bool bhasit = true;
    const RequiredItem* ppair = BGSTypedFormValuePair_GetPairAtIndex(apRequiredItemA, auiItemIndex);
    if (ppair) {
        prequireditem = ppair->first;
        unsigned int uirequiredcount = ppair->second.i;
        if (prequireditem && uirequiredcount) {
            if (apiOutNeedsMore)
                *apiOutNeedsMore = uirequiredcount;
            bhasit = false;
            if (apOutItemA) {
                if (prequireditem->cFormType == 8) {   // component
                    unsigned int uiscaledcount = uirequiredcount;
                    unsigned int uihas = 0;
                    BSTArray_ForEach_lambda_aa5ef523(apOutItemA, HasComponentClosure(uihas, prequireditem, uiscaledcount, bhasit, apiOutNeedsMore));
                    if (!bhasit && apiOutNeedsMore)
                        *apiOutNeedsMore = uiscaledcount - uihas;
                } else if (prequireditem->IsBoundObject()) {
                    unsigned int uiindex = 0xffffffff;
                    for (unsigned int i = 0; i < apOutItemA->size && uiindex == 0xffffffff; ++i) {
                        if (reinterpret_cast<TESBoundObject*>(prequireditem) == static_cast<const OwnedItem*>(apOutItemA->data)[i].first)
                            uiindex = i;
                    }
                    if (uiindex != 0xffffffff) {
                        unsigned int uihas = static_cast<const OwnedItem*>(apOutItemA->data)[uiindex].second;
                        if (uihas >= uirequiredcount) {
                            bhasit = true;
                            if (apiOutNeedsMore)
                                *apiOutNeedsMore = 0;
                        } else if (apiOutNeedsMore) {
                            *apiOutNeedsMore = uirequiredcount - uihas;
                        }
                    }
                }
            }
        }
    }
    return bhasit;
}
}   // namespace ns_BGSConstructibleObject_RequiredItemArrayHasItem

// @f4 0x1402e8400  shared/tesforms/objects/BGSConstructibleObject.cpp:572
namespace ns_BGSConstructibleObject_RefHasRequiredItems {
extern "C" bool TESObjectREFR_MakeInventoryChanges(void* self);
extern "C" bool BGSConstructibleObject_ListHasRequiredItems(void* self, void* a, void* b, uint8_t c);

struct BGSConstructibleObject {
    uint8_t unk00[0x50];
    void* pRequiredItemA;
};

class BGSInventoryList;

extern "C" bool BGSConstructibleObject_RefHasRequiredItems(const BGSConstructibleObject* self, TESObjectREFR& arRef, void* apOutItemA, bool aRepairing)
{
    void* rbp = self->pRequiredItemA;
    if (TESObjectREFR_MakeInventoryChanges(&arRef)) {
        if (BGSConstructibleObject_ListHasRequiredItems(rbp, arRef.pInventoryList, apOutItemA, aRepairing)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BGSConstructibleObject_RefHasRequiredItems

// @f4 0x1402e8480  shared/tesforms/objects/BGSConstructibleObject.cpp:368
namespace ns_BGSConstructibleObject_FindRecipe {
class BGSArtObject;

namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}




template <int Type>
class BGSTypedKeywordValueArray {
public:
    BGSTypedKeywordValue<Type>* pArray;
    unsigned int uiSize;
};


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() const { return iterator((this->size == 0) ? 0 : static_cast<T*>(this->data)); }
    iterator end() const { return iterator((this->size == 0) ? 0 : static_cast<T*>(this->data) + this->size); }

    template <class Func>
    void ForEach(Func& aFunc) const {
        for (iterator it = begin(), itEnd = end(); it != itEnd; ++it) {
            if (aFunc(*it) == BSContainer::kStop) {
                break;
            }
        }
    }
};

class BGSListForm : public TESForm {
public:
    int GetItemIndex(const TESForm* apForm) const;

    BSTArray<TESForm*> ArrayOfForms;
    BSTArray<unsigned int>* pScriptAddedTempFormA;
    unsigned int iScriptAddedFormCount;
};

class TESDataHandler {
public:
    void* pSingletonData[12];
    void* pObjectList;
    BSTArray<TESForm*> pFormArrayA[159];
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

class BGSConstructibleObject :
    public TESForm,
    public BGSPickupPutdownSounds,
    public TESDescription {
public:
    struct ConstructibleObjectData {
        uint16_t usNumConstructed;
        uint16_t usWorkbenchKeywordIndex;
    };

    static BGSConstructibleObject* FindRecipe(const TESForm* apForm);

    void* pRequiredItemA;
    TESCondition Conditions;
    TESForm* pCreatedItem;
    BGSKeyword* pBenchKeyword;
    ConstructibleObjectData Data;
    BGSTypedKeywordValueArray<9> FilterKeywordA;
};

struct FindRecipeFunctor {
    const TESForm* pForm;
    BGSConstructibleObject* pResult;

    BSContainer::ForEachResult operator()(TESForm* apEntry) {
        if (!apEntry) {
            return BSContainer::kContinue;
        }
        if (apEntry->cFormType == 0x8f) {
            BGSConstructibleObject* pRecipe = static_cast<BGSConstructibleObject*>(apEntry);
            if (pRecipe->pCreatedItem == pForm) {
                pResult = pRecipe;
            } else if (pRecipe->pCreatedItem && pRecipe->pCreatedItem->cFormType == 0x5e) {
                if (static_cast<BGSListForm*>(pRecipe->pCreatedItem)->GetItemIndex(pForm) >= 0) {
                    pResult = pRecipe;
                }
            }
        }
        return pResult ? BSContainer::kStop : BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x1402e8480
BGSConstructibleObject* BGSConstructibleObject::FindRecipe(const TESForm* apForm) {
    FindRecipeFunctor func = { apForm, 0 };
    BSTSingletonSDMBase_pinstanceS_TESDataHandler->pFormArrayA[143].ForEach(func);
    return func.pResult;
}
}   // namespace ns_BGSConstructibleObject_FindRecipe

// @f4 0x1402e85b0  shared/tesforms/objects/BGSConstructibleObject.cpp:160
namespace ns_BGSConstructibleObject_lambda_a1d85e8c_operator_call {

// The lambda.  src: reasoned (a lambda's operator(), written as a functor)
struct SetFormFlagOne {
    uint32_t operator()(TESForm* form) const;
};

// Sets in-game flag 1 on the form.  src: reasoned
uint32_t SetFormFlagOne::operator()(TESForm* form) const
{
    if (form) {
        form->SetInGameFormFlags(1, true);
    }
    return 1;
}
}   // namespace ns_BGSConstructibleObject_lambda_a1d85e8c_operator_call

// @f4 0x1402e85e0  shared/tesforms/objects/BGSConstructibleObject.cpp:165
namespace ns_BGSConstructibleObject_lambda_a1d85e8c_helper_func_cdecl {

// The lambda's static thunk.  src: reasoned (a lambda's cdecl helper, written as a static function)
struct SetFormFlagOne {
    static uint32_t __cdecl Invoke(TESForm* form);
};

// Sets in-game flag 1 on the form.  src: reasoned
uint32_t __cdecl SetFormFlagOne::Invoke(TESForm* apCreatedListItem)
{
    if (apCreatedListItem) {
        apCreatedListItem->SetInGameFormFlags(1, true);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSConstructibleObject_lambda_a1d85e8c_helper_func_cdecl

// @f4 0x1402e8640  shared/tesforms/objects/BGSConstructibleObject.cpp:386
namespace ns_BGSConstructibleObject_lambda_8bb27b98_operator_call {
class ValueArray;

namespace BSContainer
{
    enum ForEachResult : int
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

struct ScrapArrayStorage
{
    BSScrapArrayAllocator allocator;
    uint32_t size;
};


struct INSTANCE_FILTER
{
    uint32_t uiLevelOverride;
    uint8_t cTierStartLevel;
    uint8_t cAltLevelsPerTier;
    bool bEpic;
    ScrapArrayStorage KeywordChanceA;
};

struct CALCED_OBJECT
{
    TESForm* pObject;
    const char* pOverrideName;
    int32_t iCount;
    ContainerItemExtra ItemExtra;
    INSTANCE_FILTER InstanceFilter;
};

void BSTArrayBase_ctor(void*);
void BSTArrayBase_dtor(void*);
void BSScrapArrayAllocator_Deallocate(NiAVObject*);
void* ContainerItemExtra_ctor(void*);
void ContainerItemExtra_dtor(void*);
const CALCED_OBJECT& CALCED_OBJECT_operator_assign(CALCED_OBJECT*, const CALCED_OBJECT*);
void TESLeveledList_CalculateCurrentFormList(TESLeveledList*, unsigned short, unsigned short, void*, int, bool, INSTANCE_FILTER*, const char*);
uint32_t BGSTypedFormValuePair_GetFormValue(ValueArray*, const TESForm*);
void BGSTypedFormValuePair_SetFormValue(ValueArray*&, const TESForm*, uint32_t);

struct Lambda
{
    ValueArray** pArray;
    uint16_t level;

    BSContainer::ForEachResult BGSConstructibleObject_lambda_8bb27b98_operator_call(TESForm* apForm, unsigned int auiValue) const;
};

BSContainer::ForEachResult Lambda::BGSConstructibleObject_lambda_8bb27b98_operator_call(TESForm* apForm, unsigned int auiValue) const
{
    if (apForm->cFormType == 0x38)
    {
        ScrapArrayStorage calcedobjA;
        calcedobjA.allocator.heap = 0;
        calcedobjA.allocator.data = 0;
        calcedobjA.allocator.capacity = 0;
        BSTArrayBase_ctor(&calcedobjA.size);

        TESLeveledList_CalculateCurrentFormList(
            (TESLeveledList*)((uint8_t*)apForm + 0x68),
            level,
            (unsigned short)auiValue,
            &calcedobjA,
            DEFAULT,
            false,
            0,
            0);

        CALCED_OBJECT* first = (CALCED_OBJECT*)calcedobjA.allocator.data;
        uint32_t count = calcedobjA.size;
        CALCED_OBJECT* current = count == 0 ? 0 : first;
        CALCED_OBJECT* end = count == 0
            ? 0
            : (CALCED_OBJECT*)((uint8_t*)first + (uintptr_t)count * 0x58);

        for (; current != end; current = (CALCED_OBJECT*)((uint8_t*)current + 0x58))
        {
            CALCED_OBJECT item;
            ContainerItemExtra_ctor(&item.ItemExtra);
            item.InstanceFilter.uiLevelOverride = 0;
            item.InstanceFilter.cTierStartLevel = 0;
            item.InstanceFilter.cAltLevelsPerTier = 0;
            item.InstanceFilter.bEpic = false;
            item.InstanceFilter.KeywordChanceA.allocator.heap = 0;
            item.InstanceFilter.KeywordChanceA.allocator.data = 0;
            item.InstanceFilter.KeywordChanceA.allocator.capacity = 0;
            BSTArrayBase_ctor(&item.InstanceFilter.KeywordChanceA.size);

            CALCED_OBJECT_operator_assign(&item, current);
            BGSTypedFormValuePair_SetFormValue(
                *pArray,
                item.pObject,
                BGSTypedFormValuePair_GetFormValue(*pArray, item.pObject) + (uint32_t)item.iCount);

            if (item.InstanceFilter.KeywordChanceA.allocator.data != 0)
            {
                BSScrapArrayAllocator_Deallocate((NiAVObject*)&item.InstanceFilter.KeywordChanceA.allocator);
                item.InstanceFilter.KeywordChanceA.size = 0;
            }
            BSTArrayBase_dtor(&item.InstanceFilter.KeywordChanceA.size);
            ContainerItemExtra_dtor(&item.ItemExtra);
        }

        uint32_t cleanupCount = calcedobjA.size;
        CALCED_OBJECT* cleanupData = (CALCED_OBJECT*)calcedobjA.allocator.data;
        if (cleanupData != 0)
        {
            if (cleanupCount != 0)
            {
                uint8_t* cursor = (uint8_t*)cleanupData + 0x50;
                uintptr_t remaining = cleanupCount;
                do
                {
                    if (*(uint64_t*)(cursor - 0x10) != 0)
                    {
                        BSScrapArrayAllocator_Deallocate((NiAVObject*)(cursor - 0x18));
                        *(uint32_t*)cursor = 0;
                    }
                    BSTArrayBase_dtor(cursor);
                    ContainerItemExtra_dtor(cursor - 0x38);
                    cursor += 0x58;
                    --remaining;
                } while (remaining != 0);
            }
            BSScrapArrayAllocator_Deallocate((NiAVObject*)&calcedobjA.allocator);
            calcedobjA.size = 0;
        }
        BSTArrayBase_dtor(&calcedobjA.size);
    }
    else
    {
        BGSTypedFormValuePair_SetFormValue(*pArray, apForm, (BGSTypedFormValuePair_GetFormValue(*pArray, apForm)) + auiValue);
    }

    return BSContainer::Continue;
}
}   // namespace ns_BGSConstructibleObject_lambda_8bb27b98_operator_call

// @f4 0x1402e8a50  shared/tesforms/objects/BGSConstructibleObject.cpp:611
namespace ns_BGSConstructibleObject_lambda_b5ffa131_operator_call {
unsigned GetWorkshopComponentCount(bool flag, unsigned id);
bool ListHasItem(void* owner, void* item, unsigned count, void* extra, uint64_t zero, void* other);

struct ComponentCheckClosure {
    bool* flag;
    bool* result;
    void* owner;
    void** extra;
    void** other;

    uint32_t BGSConstructibleObject_lambda_b5ffa131_operator_call(void* item, unsigned id);
};

uint32_t ComponentCheckClosure::BGSConstructibleObject_lambda_b5ffa131_operator_call(void* apForm, unsigned auiCount) {
    unsigned count = GetWorkshopComponentCount(*flag, auiCount);
    *result = ListHasItem(owner, apForm, count, *extra, 0, *other) && *result;
    return BSContainer::Continue;
}
}   // namespace ns_BGSConstructibleObject_lambda_b5ffa131_operator_call

// @f4 0x1402e8b00  shared/tesforms/objects/BGSConstructibleObject.cpp:664
namespace ns_BGSConstructibleObject_lambda_aa5ef523_operator_call {
uint32_t BGSTypedFormValuePair_GetFormValue(uint8_t *, uint8_t *);

int BGSConstructibleObject_lambda_aa5ef523_operator_call(uint64_t *self,int64_t *arPair)
{
    int64_t v1;
    int *v2;

    v1 = *arPair;
    if ((v1 != 0) && (*(char *)(v1 + 0x1a) == '#')) {
        v2 = (int *)*self;
        *v2 = *v2 + (BGSTypedFormValuePair_GetFormValue(*(uint8_t **)(v1 + 0x158),*(uint8_t **)self[1])) * (int)arPair[1];
        if (*(uint32_t *)*self >= *(uint32_t *)self[2]) {
            *(uint8_t *)self[3] = 1;
            if (*(uint32_t **)self[4] != (uint32_t *)0x0) {
                **(uint32_t **)self[4] = 0;
            }
        }
    }
    return *(char *)self[3] == '\0';
}
}   // namespace ns_BGSConstructibleObject_lambda_aa5ef523_operator_call

// @f4 0x1402e8bb0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSConstructibleObject_lambda_1db4ba0e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSConstructibleObject_lambda_1db4ba0e_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSConstructibleObject_lambda_1db4ba0e_operator_call

// @f4 0x1402e8c30  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSConstructibleObject_lambda_de81b13b_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSConstructibleObject_lambda_de81b13b_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSConstructibleObject_lambda_de81b13b_operator_call

// @f4 0x1402e8cb0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSConstructibleObject_lambda_5f6ad810_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSConstructibleObject_lambda_5f6ad810_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSConstructibleObject_lambda_5f6ad810_operator_call

// @f4 0x1402e8d20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSConstructibleObject_lambda_47fe83b6_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSConstructibleObject_lambda_47fe83b6_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSConstructibleObject_lambda_47fe83b6_operator_call

// @f4 0x1402e8d70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSConstructibleObject_lambda_47fe83b6_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSConstructibleObject_lambda_47fe83b6_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSConstructibleObject_lambda_47fe83b6_helper_func_cdecl

// @f4 0x1402e8df0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSConstructibleObject_lambda_db1d7b13_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSConstructibleObject_lambda_db1d7b13_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSConstructibleObject_lambda_db1d7b13_operator_call

// @f4 0x1402e8e10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSConstructibleObject_lambda_db1d7b13_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSConstructibleObject_lambda_db1d7b13_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSConstructibleObject_lambda_db1d7b13_helper_func_cdecl

// @f4 0x1402e8e80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSConstructibleObject_lambda_c1c634d1_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSConstructibleObject_lambda_c1c634d1_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSConstructibleObject_lambda_c1c634d1_operator_call

// @f4 0x1402e8ed0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSConstructibleObject_lambda_c1c634d1_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSConstructibleObject_lambda_c1c634d1_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSConstructibleObject_lambda_c1c634d1_helper_func_cdecl

// @f4 0x1402e8f30  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_BGSConstructibleObject: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_BGSConstructibleObject(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, seed);
    return hash;
}

// @f4 0x1402e8f50  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_BGSConstructibleObject_BSIntToType {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_BGSConstructibleObject_BSIntToType(Key** aData, int aInitialValue, Context* context)
{
    Handle uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC.value;
}
}   // namespace ns_BSCRC32_CRC_BGSConstructibleObject_BSIntToType

// @f4 0x1402e8f70  bscore/BSTScatterTable.h:606
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}

// @f4 0x1402e9160  bscore/BSTArray.h:688
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_ComponentFinder {
struct ItemVisitor;
struct Item;
struct ItemEntry
{
    Item* item;
    void* metadata;
};

enum VisitResult
{
    StopVisit,
    ContinueVisit
};

VisitResult ComponentFinder_operator_call(ItemVisitor* visitor, const ItemEntry& entry);

struct ItemArray
{
    ItemEntry* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    ItemEntry* GetIterator(uint32_t index) const
    {
        ItemEntry* iterator = 0;
        if (count)
            iterator = entries + index;
        return iterator;
    }
};

VisitResult BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_ComponentFinder(const ItemArray* array, ItemVisitor* functor)
{
    ItemEntry* iterator = array->GetIterator(0);
    ItemEntry* end = array->GetIterator(array->count);
    VisitResult result = ContinueVisit;
    for (; iterator != end; ++iterator)
    {
        result = ComponentFinder_operator_call(functor, *iterator);
        if (result != ContinueVisit)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_ComponentFinder

// @f4 0x1402e91d0  shared/misc/BGSInventoryList.h:147
namespace ns_BGSInventoryList_ForEach_ComponentFinder {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_ComponentFinder(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_ComponentFinder(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_ComponentFinder on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_ComponentFinder(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_ComponentFinder(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_ComponentFinder

// @f4 0x1402e9220  shared/fileio/TESDataHandler.h:384
namespace ns_TESDataHandler_ForEachFormOfType_RecipeFinder {
namespace BSContainer {enum ForEachResult {Stop,Continue};}
class TESForm {public:unsigned char FormType()const{return *(reinterpret_cast<const char*>(this)+26);}};
class BGSListForm:public TESForm {public:int GetItemIndex(const TESForm*)const;};
class BGSConstructibleObject:public TESForm {public:TESForm* CreatedItem()const{return *reinterpret_cast<TESForm*const*>(reinterpret_cast<const char*>(this)+96);}};
namespace {struct RecipeFinder {const TESForm*pSearch;BGSConstructibleObject*pFound;};}template<class T>class BSTArrayConstIterator {const T* item;public:BSTArrayConstIterator():item(0){}explicit BSTArrayConstIterator(const T*p):item(p){}const T& operator*()const{return *item;}bool operator!=(const T*end)const{return item!=end;}BSTArrayConstIterator& operator++(){++item;return *this;}};
template<class T,class A=BSTArrayHeapAllocator>class BSTArray:public A,public BSTArrayBase {public:BSTArrayConstIterator<T> begin()const{if(size==0)return BSTArrayConstIterator<T>();return BSTArrayConstIterator<T>(static_cast<const T*>(this->data));}const T*end()const{if(size==0)return 0;return static_cast<const T*>(this->data)+size;}};
class TESDataHandler {public:
 const BSTArray<TESForm*>& Forms(ENUM_FORM_ID type)const{return reinterpret_cast<const BSTArray<TESForm*>*>(this+104)[type];}
 template<class F>void ForEachFormOfType(ENUM_FORM_ID,F&);
};
// src: PC_PDB_2019 0x1402e9220
template<>void TESDataHandler::ForEachFormOfType<RecipeFinder>(ENUM_FORM_ID type,RecipeFinder&functor){
 auto callback=[&functor](TESForm*form)->BSContainer::ForEachResult {
  BSContainer::ForEachResult result=BSContainer::Continue;
  if(form){
   if(form->FormType()==0x8f){
    BGSConstructibleObject*recipe=static_cast<BGSConstructibleObject*>(form);
    TESForm*created=recipe->CreatedItem();
    if(created==functor.pSearch||(created&&created->FormType()==0x5e&&static_cast<BGSListForm*>(created)->GetItemIndex(functor.pSearch)>=0))functor.pFound=recipe;
   }
   result=static_cast<BSContainer::ForEachResult>(functor.pFound==0);
  }
  return result;
 };
 const BSTArray<TESForm*>& forms=Forms(type);BSTArrayConstIterator<TESForm*> current=forms.begin();TESForm*const*finish=forms.end();
 for(;current!=finish;++current){if(callback(*current)==BSContainer::Stop)break;}
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_RecipeFinder

// @f4 0x1402e92d0  shared/tesforms/gameplay/BGSListForm.h:75
namespace ns_BGSListForm_ForEachInList_lambda_a1d85e8c {
class TESForm;

void TESForm_SetInGameFormFlags(TESForm* form, uint16_t flags, bool set);

struct FormArray {
    TESForm** data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;

    TESForm** begin() const { return size == 0 ? nullptr : data; }
    TESForm** end() const { return size == 0 ? nullptr : data + size; }
};

class BGSListForm {
public:
    void ForEachInList();

    uint8_t list[0x20];
    FormArray forms;
};

void BGSListForm::ForEachInList()
{
    for (TESForm* form : forms) {
        if (form) {
            TESForm_SetInGameFormFlags(form, 1, true);
        }
    }
}
}   // namespace ns_BGSListForm_ForEachInList_lambda_a1d85e8c

// @f4 0x1402e9330  shared/formcomponents/TESForm.h:1571
namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_8bb27b98 {
extern "C" int BGSConstructibleObject_lambda_8bb27b98_operator_call(void* self, void* a, uint32_t b);
struct Pair {
    void* first;
    uint32_t second;
};
struct Arr {
    Pair* data;
    uint32_t cap;
    uint32_t unk;
    uint32_t size;
};
void BGSTypedFormValuePair_ForEachPair_lambda_8bb27b98(void* arFunc, Arr* apPairs) {
    if (!apPairs) return;
    Pair* end = 0;
    Pair* begin = 0;
    uint32_t n = apPairs->size;
    if (n) {
        begin = apPairs->data;
        end = begin + n;
    }
    for (Pair* it = begin; it != end; ++it) {
        if (!BGSConstructibleObject_lambda_8bb27b98_operator_call(arFunc, it->first, it->second)) break;
    }
}
}   // namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_8bb27b98

// @f4 0x1402e93a0  shared/formcomponents/TESForm.h:1571
namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_b5ffa131 {
class BGSInventoryList;
struct ItemTupleArray;
unsigned int GetWorkshopComponentCount(bool,unsigned int);
bool ListHasItem(BGSInventoryList&,TESForm*,unsigned int,ItemTupleArray*,unsigned int*,void*);
template<class A,class B>struct BSTTuple {A first;B second;};
template<class T>class BSTArrayConstIterator {
 const T* item;
public:BSTArrayConstIterator():item(0){}explicit BSTArrayConstIterator(const T* p):item(p){}
 const T& operator*()const{return *item;}bool operator!=(const T* end)const{return item!=end;}
 BSTArrayConstIterator& operator++(){++item;return *this;}
};
template<class T,class A=BSTArrayHeapAllocator>class BSTArray:public A,public BSTArrayBase {
public:BSTArrayConstIterator<T> begin()const{if(size==0)return BSTArrayConstIterator<T>();return BSTArrayConstIterator<T>(static_cast<const T*>(this->data));}
 const T* end()const{if(size==0)return 0;return static_cast<const T*>(this->data)+size;}
};
namespace BGSTypedFormValuePair {
union SharedVal {unsigned int i;float f;};
template<class F>void ForEachPair(const F&,const BSTArray<BSTTuple<TESForm*,SharedVal> >*);
}
struct WorkshopInventoryVisitor {
 const bool& useWorkshopCounts;bool& result;BGSInventoryList& inventory;ItemTupleArray*& tuples;void*& context;
 void operator()(TESForm* form,BGSTypedFormValuePair::SharedVal value)const {
  unsigned int count=GetWorkshopComponentCount(useWorkshopCounts,value.i);
  result=ListHasItem(inventory,form,count,tuples,0,context)&&result;
 }
};
// src: PC_PDB_2019 0x1402e93a0
// src: reasoned name for inventory-validation callback captures
namespace BGSTypedFormValuePair {
template<>
void ForEachPair<WorkshopInventoryVisitor>(const WorkshopInventoryVisitor& arFunc,const BSTArray<BSTTuple<TESForm*,SharedVal> >* apPairs) {
 if(apPairs){
  BSTArrayConstIterator<BSTTuple<TESForm*,SharedVal> > current=apPairs->begin();const BSTTuple<TESForm*,SharedVal>* end=apPairs->end();
  for(;current!=end;++current)arFunc((*current).first,(*current).second);
 }
}
}
}   // namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_b5ffa131

// @f4 0x1402e9470  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BGSConstructibleObject {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt_BGSConstructibleObject(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_BGSConstructibleObject(Node* apTable, uint32_t auiHashValue, const uint64_t* aKey, uint64_t* aValue) {
    Node* found = 0;
    if (apTable) {
        Node* nd = &apTable[(capacity - 1) & auiHashValue];
        if (nd && nd->next) {
            do {
                if (nd->key == *aKey) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *aValue = found->val;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSConstructibleObject

// @f4 0x1402e94f0  shared/fileio/TESFile.h:600
extern "C" bool TESFile_GetChunkData_uint(void* self, uint32_t* out, uint32_t size);

extern "C" bool TESFile_GetChunkFormID_BGSArtObject(void* self, uint64_t* out)
{
    uint32_t value = 0;
    bool result = TESFile_GetChunkData_uint(self, &value, 4);
    if (result) {
        *out = value;
    }
    return result;
}

// @f4 0x1402e9550  bscore/BSTScatterTable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_KillTable_BGSArtObject {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

void BSTScatterTableBase_KillTable_BGSArtObject(unsigned char* table, void (*aFunctor)(void* key, void* value), bool abFreeMemory)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                aFunctor(entry, entry + 8);
                next = nullptr;
            }
        }
        if (abFreeMemory) {
            unsigned char* storage = entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSArtObject
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1402e9610  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BGSConstructibleObject_BGSArtObject_NoOpPreviousValueFunctor {
struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_BGSArtObject(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_BGSConstructibleObject_BGSArtObject_NoOpPreviousValueFunctor(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_BGSConstructibleObject_BGSArtObject_NoOpPreviousValueFunctor(
    ScatterTableEntry* entries,
    uint32_t           auiHashValue,
    const uint64_t*    aKey,
    const uint64_t*    aValue) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSArtObject(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSConstructibleObject_BGSArtObject_NoOpPreviousValueFunctor

// @f4 0x1402e9780  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BGSConstructibleObject_BGSArtObject_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_BGSArtObject(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BGSConstructibleObject_BGSArtObject_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BGSConstructibleObject_BGSArtObject_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSConstructibleObject_BGSArtObject_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BGSArtObject(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSConstructibleObject_BGSArtObject_BSTScatterTableKernel

// @f4 0x1402e9830  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_CALCED_OBJECT_ctor_BGSConstructibleObject {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_CALCED_OBJECT_ctor_BGSConstructibleObject();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_CALCED_OBJECT_ctor_BGSConstructibleObject()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_CALCED_OBJECT_ctor_BGSConstructibleObject

// @f4 0x1402e9860  bscore/BSTArray.inl:43
namespace ns_BSTArray_CALCED_OBJECT_BSScrapArrayAllocator_ctor_BGSConstructibleObject {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_CALCED_OBJECT_BSScrapArrayAllocator_ctor_BGSConstructibleObject();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_CALCED_OBJECT_BSScrapArrayAllocator_ctor_BGSConstructibleObject()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_CALCED_OBJECT_BSScrapArrayAllocator_ctor_BGSConstructibleObject

// @f4 0x1402e99d0  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_BGSConstructibleObject_143_ctor {
class BGSConstructibleObject;

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSConstructibleObject, 143>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(143, this);
}
}   // namespace ns_ConcreteFormFactory_BGSConstructibleObject_143_ctor

// @f4 0x1402e9a80  shared/tesforms/character/BGSKeyword.h:377
namespace ns_BGSTypedKeywordValueArray_9_dtor {
struct Object
{
    void* link;
    uint32_t unknown008;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(unsigned char* manager, int* counter);
void MemoryManager_Deallocate(unsigned char* manager, void* link, void* context);

void BGSTypedKeywordValueArray_9_dtor(Object* object)
{
    void* link = object->link;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, link, NULL);
    object->link = NULL;
    object->unknown008 = 0;
}
}   // namespace ns_BGSTypedKeywordValueArray_9_dtor

// @f4 0x1402e9b40  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BGSArtObject {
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

void BSTScatterTableKernel_NoOpFunctor_BGSArtObject(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_BGSArtObject(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_BGSArtObject(entry, &entry->owner);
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
}   // namespace ns_BSTScatterTableBase_dtor_BGSArtObject

// @f4 0x1402e9c40  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_BGSConstructibleObject_143_dtor {
class BGSConstructibleObject;

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSConstructibleObject, 143>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(143);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSConstructibleObject_143_dtor

// @f4 0x1402e9d10  shared/tesforms/objects/BGSConstructibleObject.cpp:415
namespace ns_ComponentFinder_operator_call {
class TESBoundObject : public TESForm {
public:
  char boundObjectData[0x48];
};
class TESObjectMISC : public TESBoundObject {
public:
  char miscComponents[0xf0];
  void *pComponentDataA;
  void *GetComponentData() const { return pComponentDataA; }
};
class BGSComponent : public TESBoundObject {
public:
  char componentData[0x30];
  TESObjectMISC *pScrapItem;
};
class ExtraDataList;
class BGSInventoryItem {
public:
  TESBoundObject *pObject;
  void *spStackData;
  TESBoundObject *GetObject() const { return pObject; }
};

struct OwnedItem {
  TESBoundObject *first;
  unsigned int second;
  OwnedItem(TESBoundObject *apFirst, unsigned int auiSecond) : first(apFirst), second(auiSecond) {}
  OwnedItem(const OwnedItem &arOther) : first(arOther.first), second(arOther.second) {}
  OwnedItem &operator=(const OwnedItem &arOther) {
    if (&arOther != this) {
      first = arOther.first;
      second = arOther.second;
    }
    return *this;
  }
};

struct OwnedItemArray : BSScrapArrayAllocator, BSTArrayBase {
  OwnedItem &operator[](unsigned int index) {
    return static_cast<OwnedItem *>(data)[index];
  }
};

namespace BSContainer { enum ForEachResult : int { kStop, kContinue }; }

class ComponentFinder {
  BGSComponent *pComponent;
  OwnedItemArray *pOut;
  void *pPairs;
  unsigned int requested;
  unsigned int remaining;
  bool bMatch;

public:
  BSContainer::ForEachResult operator()(const BGSInventoryItem &arItem);
};

// Each method call passes the object first. The pair lookup and array insertion pass only pointers to their containers.
extern const ExtraDataList *BGSInventoryItem_GetExtraDataAt(const BGSInventoryItem *self, unsigned int auiIndex);
extern bool ExtraDataList_HasQuestObjectAlias(const ExtraDataList *self);
extern unsigned int BGSTypedFormValuePair_GetFormValue(void *apPairs, const TESForm *apForm);
extern unsigned int BGSInventoryItem_SumStackCounts(const BGSInventoryItem *self);
extern unsigned int BSTArray_Add_BSTTuple_TESBoundObject_uint_BSScrapArrayAllocator(void *self, TESBoundObject *aP0, unsigned int aP1);

// src: PC_PDB_2019 0x1402e9d10
BSContainer::ForEachResult ComponentFinder::operator()(const BGSInventoryItem &arItem) {
  if (arItem.GetObject() && arItem.GetObject()->cFormType == 0x23 &&
      !ExtraDataList_HasQuestObjectAlias(BGSInventoryItem_GetExtraDataAt(&arItem, 0)) &&
      bMatch == (pComponent->pScrapItem == arItem.GetObject())) {
    unsigned int uiScale = BGSTypedFormValuePair_GetFormValue(
        static_cast<TESObjectMISC *>(arItem.GetObject())->GetComponentData(), pComponent);
    if (uiScale) {
      unsigned int alreadyCounted;
      unsigned int &itemCredit = alreadyCounted;
      unsigned int uiCount = BGSInventoryItem_SumStackCounts(&arItem);
      itemCredit = 0;
      if (pPairs)
        itemCredit = BGSTypedFormValuePair_GetFormValue(pPairs, arItem.GetObject());
      uiCount -= alreadyCounted;
      unsigned int uiNeeded = uiCount * uiScale;
      if (remaining > uiNeeded) {
        remaining -= uiNeeded;
      } else {
        uiCount = remaining / uiScale;
        if (remaining % uiScale)
          ++uiCount;
        remaining = 0;
      }
      OwnedItemArray *items = pOut;
      if (items) {
        TESBoundObject *pFind = arItem.GetObject();
        unsigned int uiIndex = 0xffffffff;
        for (unsigned int i = 0; i < items->size && uiIndex == 0xffffffff; ++i) {
          if (pFind == (*items)[i].first)
            uiIndex = i;
        }
        if (uiIndex != 0xffffffff) {
          OwnedItem data((*items)[uiIndex].first, uiCount + alreadyCounted);
          if ((*items)[uiIndex].second < data.second)
            (*items)[uiIndex] = data;
        } else {
          BSTArray_Add_BSTTuple_TESBoundObject_uint_BSScrapArrayAllocator(items, arItem.GetObject(), uiCount);
        }
      }
    }
  }
  return static_cast<BSContainer::ForEachResult>(remaining > 0);
}
}   // namespace ns_ComponentFinder_operator_call

// @f4 0x1402e9e80  shared/tesforms/objects/BGSConstructibleObject.cpp:339
namespace ns_RecipeFinder_operator_call {
extern "C" int BGSListForm_GetItemIndex(void* a, void* b);

struct Cls {
    void* unk00;
    void* unk08;
};

extern "C" bool RecipeFinder_operator_call(Cls* self, void* apForm)
{
    if (apForm != nullptr) {
        if (*(static_cast<uint8_t*>(apForm) + 0x1a) == 0x8f) {
            void* p = *reinterpret_cast<void**>(static_cast<uint8_t*>(apForm) + 0x60);
            void* q = self->unk00;
            if (p == q) {
                self->unk08 = apForm;
            } else if (p != nullptr) {
                if (*(static_cast<uint8_t*>(p) + 0x1a) == 0x5e) {
                    if (BGSListForm_GetItemIndex(p, q) >= 0) {
                        self->unk08 = apForm;
                    }
                }
            }
        }
    }
    return self->unk08 == nullptr;
}
}   // namespace ns_RecipeFinder_operator_call

// @f4 0x1402e9ed4
namespace ns_BGSConstructibleObject_vector_deleting_dtor {

// src: RTTI, BGSConstructibleObject and its first two bases
class BGSConstructibleObject : public TESForm, public BGSPickupPutdownSounds
{
public:
    BGSConstructibleObject();
    virtual ~BGSConstructibleObject();
};

// src: RTTI, the secondary vtable supplies the deleting destructor thunk.
BGSConstructibleObject::BGSConstructibleObject()
{
}
}   // namespace ns_BGSConstructibleObject_vector_deleting_dtor

// @f4 0x1402e9ee0
namespace ns_BGSConstructibleObject_vector_deleting_dtor_2 {
struct BGSConstructibleObjectPrimaryBase {
    virtual ~BGSConstructibleObjectPrimaryBase();
    char pad[0x30];
};

struct BGSConstructibleObjectSecondaryBase {
    virtual ~BGSConstructibleObjectSecondaryBase();
};

class BGSConstructibleObject : public BGSConstructibleObjectPrimaryBase, public BGSConstructibleObjectSecondaryBase {
public:
    // src: RTTI 0x1402e9ee0
    virtual ~BGSConstructibleObject();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<BGSConstructibleObject>();
}   // namespace ns_BGSConstructibleObject_vector_deleting_dtor_2

// @f4 0x1402e9ef0
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSArtObject(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x1402e9f40
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_BGSConstructibleObject_143_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSConstructibleObject;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<BGSConstructibleObject, 143>* ConcreteFormFactory_BGSConstructibleObject_143_scalar_deleting_dtor(ConcreteFormFactory<BGSConstructibleObject, 143>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSConstructibleObject, 143>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_BGSConstructibleObject_143_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402e9fb0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_scalar_deleting_dtor_BGSConstructibleObject {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSConstructibleObject;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<BGSConstructibleObject, 143>* ConcreteObjectFormFactory_scalar_deleting_dtor_BGSConstructibleObject(ConcreteFormFactory<BGSConstructibleObject, 143>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSConstructibleObject, 143>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_scalar_deleting_dtor_BGSConstructibleObject
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402ea020
namespace ns_BGSConstructibleObject_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSConstructibleObject_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSConstructibleObject_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSConstructibleObject_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSConstructibleObject_scalar_deleting_dtor

// @f4 0x1402ea080  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSArtObject {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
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

// BSTScatterTableEntry<BGSConstructibleObject*, BGSArtObject*>: one slot of the hash table.
struct BGSConstructibleObjectBGSArtObjectEntry {
    void* key;
    void* value;
    BGSConstructibleObjectBGSArtObjectEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSConstructibleObject*, BGSArtObject*>>
struct BGSConstructibleObjectBGSArtObjectEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_BGSArtObject(uint32_t count);
};

// Allocates the entry block for count entries.
void* BGSConstructibleObjectBGSArtObjectEntryAllocator::BSTScatterTableHeapAllocator_Allocate_BGSArtObject(uint32_t auiCount)
{
    return GetMemoryManager().MemoryManager_Allocate(auiCount * sizeof(BGSConstructibleObjectBGSArtObjectEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSArtObject

// @f4 0x1402ea0e0  shared/tesforms/character/BGSKeyword.h:383
namespace ns_BGSTypedKeywordValueArray_9_Clear {
struct Object
{
    void* link;
    uint32_t unknown008;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(unsigned char* manager, int* counter);
void MemoryManager_Deallocate(unsigned char* manager, void* link, void* context);

void BGSTypedKeywordValueArray_9_Clear(Object* object)
{
    void* link = object->link;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, link, NULL);
    object->link = NULL;
    object->unknown008 = 0;
}
}   // namespace ns_BGSTypedKeywordValueArray_9_Clear

// @f4 0x1402ea160  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_BGSConstructibleObject_143_Create {
class MemoryManager;
class BGSConstructibleObject;
enum class ENUM_FORM_ID : int;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSConstructibleObject* BGSConstructibleObject_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSConstructibleObject, static_cast<ENUM_FORM_ID>(143)> {
public:
    virtual BGSConstructibleObject* Create();
};

// src: RTTI identifies the form factory specialization.
BGSConstructibleObject* ConcreteFormFactory<BGSConstructibleObject, static_cast<ENUM_FORM_ID>(143)>::Create()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t formSize = 0x88;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, formSize, 0, false);
    if (storage) {
        return BGSConstructibleObject_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_BGSConstructibleObject_143_Create

// @f4 0x1402ea1b0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSArtObject {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSArtObject(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSArtObject

// @f4 0x1402ea220  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BGSConstructibleObject_2 {
struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BGSConstructibleObject_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BGSConstructibleObject_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSConstructibleObject_2

// @f4 0x1402ea280  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BGSArtObject {
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry* sentinel;
    uint64_t unk18;
    HashEntry* entries;
};

bool BSTScatterTableBase_GetAtImpl_BGSConstructibleObject(HashMap* map, const uint64_t* aKey, uint64_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    HashEntry* found = nullptr;
    if (map->entries) {
        HashEntry* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *aValue = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BGSArtObject

// @f4 0x1402ea320  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_BGSConstructibleObject_143_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSConstructibleObject factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSConstructibleObjectFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x8f);
}
}   // namespace ns_ConcreteFormFactory_BGSConstructibleObject_143_GetFormID

// @f4 0x1402ea330  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_BGSConstructibleObject_143_GetFormName {
struct Object
{
    uint8_t unk00[0x8];
    uint64_t value; // 0x08
};

// Returns the 64-bit field at offset 0x8.
uint64_t ConcreteFormFactory_BGSConstructibleObject_143_GetFormName(const Object* object)
{
    return object->value;
}
}   // namespace ns_ConcreteFormFactory_BGSConstructibleObject_143_GetFormName

// @f4 0x1402ea340  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSArtObject {
// BSTScatterTableEntry<BGSConstructibleObject*, BGSArtObject*>: one slot of the hash table.
struct BGSConstructibleObjectBGSArtObjectEntry {
    void* key;
    void* value;
    BGSConstructibleObjectBGSArtObjectEntry* next;
};

// BSTScatterTableKernel for keys BGSConstructibleObject* and values BGSArtObject*: the counts of a hash table.
struct BGSConstructibleObjectBGSArtObjectEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BGSConstructibleObjectBGSArtObjectEntry* BSTScatterTableKernel_GetNewEntry_BGSArtObject(BGSConstructibleObjectBGSArtObjectEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BGSConstructibleObjectBGSArtObjectEntry* BGSConstructibleObjectBGSArtObjectEntryKernel::BSTScatterTableKernel_GetNewEntry_BGSArtObject(BGSConstructibleObjectBGSArtObjectEntry* apTable)
{
    BGSConstructibleObjectBGSArtObjectEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSArtObject

// @f4 0x1402ea3a0  shared/formcomponents/TESForm.h:235
namespace ns_ConcreteObjectFormFactory_GetObjectCategory_BGSConstructibleObject {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSConstructibleObject factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSConstructibleObjectFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x1);
}
}   // namespace ns_ConcreteObjectFormFactory_GetObjectCategory_BGSConstructibleObject

// @f4 0x1402ea3b0  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_BGSConstructibleObject_143_63_1_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_BGSConstructibleObject_143_63_1_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSConstructibleObject_143_63_1_GetObjectName

// @f4 0x1402ea3c0  shared/formcomponents/TESForm.h:234
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSConstructibleObject factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSConstructibleObjectFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x3f);
}

// @f4 0x1402ea3d0  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_BGSConstructibleObject_Hash {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_BGSConstructibleObject_Hash(Context* context, Key** aKey)
{
    Handle handle;
    BSCRC32_GenerateCRC_uint64(&handle, *aKey, 0);
    return handle.value;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_BGSConstructibleObject_Hash

// @f4 0x1402ea470  shared/tesforms/character/BGSKeyword.h:261
namespace ns_BGSTypedKeywordValue_9_Load {
// BGSTypedKeywordValue_9_Load: resolves a keyword form ID read from a file (adjusted for the file) and stores
// the keyword's type-9 index in this record. The raw ID doubles as the keyword pointer until it is
// resolved (the original keeps both in one form-or-ID slot).


class TESFile;

void* TESForm_GetFile(TESFile* a_file, int a_index);
void TESForm_AddCompileIndex(uint32_t* a_formID, void* a_fileInfo);
TESForm* TESForm_GetFormByNumericID(uint32_t a_formID);
uint16_t BGSKeyword_GetIndexForTypedKeyword(BGSKeyword* a_keyword, uint32_t a_type);

struct KeywordIndexRecord
{
    void BGSTypedKeywordValue_9_Load(uint32_t a_formID, TESFile* a_file);

    uint16_t index;
};

void KeywordIndexRecord::BGSTypedKeywordValue_9_Load(uint32_t a_formID, TESFile* apOwner)
{
    BGSKeyword* keyword = reinterpret_cast<BGSKeyword*>(static_cast<uint64_t>(a_formID));
    uint32_t formID = static_cast<uint32_t>(reinterpret_cast<uint64_t>(keyword));
    if (formID && apOwner) {
        TESForm_AddCompileIndex(&formID, TESForm_GetFile(apOwner, -1));
        keyword = dynamic_cast<BGSKeyword*>(TESForm_GetFormByNumericID(formID));
    }
    if (keyword) {
        index = BGSKeyword_GetIndexForTypedKeyword(keyword, BGSKeyword::RecipeFilter);
    }
}
}   // namespace ns_BGSTypedKeywordValue_9_Load

// @f4 0x1402ea690  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSArtObject {
void BSTScatterTableKernel_NoOpFunctor_BGSArtObject()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSArtObject

// @f4 0x1402ea6a0  shared/tesforms/objects/BGSConstructibleObject.cpp:356
namespace ns_RecipeFinder_QFound {
class BGSConstructibleObject;
struct RecipeFinder {
    uint64_t pSearch;
    void* pFound;
    void* QFound();
};

void* RecipeFinder::QFound() {
    return pFound;
}
}   // namespace ns_RecipeFinder_QFound

// @f4 0x1402ea6b0  shared/tesforms/objects/BGSConstructibleObject.cpp:479
struct Obj {
    char m_pad_0x0[0x1c];
    int m_value;
};

bool ComponentFinder_QHasRequired(Obj* self) { return self->m_value == 0; }

// @f4 0x1402ea6c0  bscore/BSTScatterTable.h:1615
// Returns the pointer it is given, unchanged.
void* BSTScatterTableDefaultKVStorage_BGSConstructibleObject_BGSArtObject_QKey(void* object)
{
    return object;
}

// @f4 0x1402ea6d0  bscore/BSTScatterTable.h:77
// Returns the pointer it is given, unchanged.
void* BSTScatterTableEntry_QKey_BGSConstructibleObject(void* object)
{
    return object;
}

// @f4 0x1402ea6e0  shared/tesforms/objects/BGSConstructibleObject.cpp:478
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint8_t unknown0[28];
    int value;
};

// Reads the value through argument 1.
int ComponentFinder_QStillNeeded(Owner* p) { return p->value; }

// @f4 0x1402ea6f0  bscore/BSTScatterTable.h:163
// src: reasoned name

extern unsigned char BSTScatterTableKernel_deadbeef_BGSArtObject[];

void* BSTScatterTableKernel_QTerminatorAddr_BGSConstructibleObject()
{
    return BSTScatterTableKernel_deadbeef_BGSArtObject;
}

// @f4 0x1402ea700  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSConstructibleObject {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_BGSConstructibleObject(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSConstructibleObject

// @f4 0x1402ea710  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BGSConstructibleObject {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BGSConstructibleObject(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BGSConstructibleObject

// @f4 0x1402ea720  bscore/BSTScatterTable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_BGSArtObject {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_BGSConstructibleObject_BGSArtObject_BSTScatterTableHeapAllocator(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
#endif

void BSTScatterTableBase_Rehash_BGSArtObject(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_BGSConstructibleObject_BGSArtObject_BSTScatterTableHeapAllocator(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSArtObject
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1402ea830  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_BGSConstructibleObject {
struct StringTableEntry;

struct StringTable
{
    uint32_t storageFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    StringTableEntry* chainEnd;
    void* allocator;
    StringTableEntry* entries;
};

struct StringRegistry
{
    void* owner;
    StringTable table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const char* key, uint32_t seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BGSArtObject(StringTable* table, StringTableEntry* entries, uint32_t hash,
                  const char* const* key, bool* removed);

bool BSTHashMapBase_Remove_BGSConstructibleObject(StringRegistry* registry, const char* const* aKey)
{
    StringTable* table = &registry->table;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    bool removed;
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSArtObject(table, table->entries, hash, aKey, &removed);
}
}   // namespace ns_BSTHashMapBase_Remove_BGSConstructibleObject

// @f4 0x1402ea880  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_BGSArtObject {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_BGSArtObject(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_BGSArtObject(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSArtObject(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BGSArtObject

// @f4 0x1402ea8a0  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_BGSArtObject {
// Helpers from the engine, bound by their addresses.
void BSCRC32_GenerateCRC_uint64(uint64_t* out, uint64_t value, uint32_t seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BGSArtObject(void* self, void* buckets, uint32_t hash, const uint64_t* key, void* out);

// Layout of the map-like object: the bucket array lives at offset 0x20.
struct MapLike {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* buckets;
};

// Removes the entry for a key and reports whether it was present.
bool BSTScatterTableBase_RemoveImpl_BGSArtObject(MapLike* self, const uint64_t* aKey) {
    uint32_t removed;
    uint64_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSArtObject(self, self->buckets, (uint32_t)hash, aKey, &removed);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BGSArtObject

// @f4 0x1402ea920  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BGSConstructibleObject_BGSArtObject_BSTScatterTableHeapAllocator {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_BGSArtObject(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BGSConstructibleObject_BGSArtObject_BSTScatterTableHeapAllocator(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSArtObject(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSConstructibleObject_BGSArtObject_BSTScatterTableHeapAllocator

// @f4 0x1402eaa70  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BGSConstructibleObject_BGSArtObject_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSConstructibleObject_BGSArtObject_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSArtObject(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BGSConstructibleObject_BGSArtObject_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSConstructibleObject_BGSArtObject_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BGSArtObject(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSConstructibleObject_BGSArtObject_BSTScatterTableHeapAllocator

// @f4 0x1429c1260  shared/tesforms/objects/BGSConstructibleObject.cpp:56
namespace ns_init_CraftedItemDLC03_DO {
extern unsigned char CraftedItemDLC03_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_CraftedItemDLC03_DO();

void init_CraftedItemDLC03_DO()
{
    BGSDefaultObject_ctor(CraftedItemDLC03_DO, "CraftedItemDLC03_DO", 4, "Keyword to designate an item that can be crafted in Far Harbor.");
    atexit_atonexit(atexit_CraftedItemDLC03_DO);
}
}   // namespace ns_init_CraftedItemDLC03_DO

// @f4 0x1429c12a0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSConstructibleObject {
extern float DEG_1_BGSConstructibleObject;
extern float real_41700000;
extern float DEG_15_BGSConstructibleObject;

void init_DEG_15_BGSConstructibleObject()
{
	DEG_15_BGSConstructibleObject = real_41700000 * DEG_1_BGSConstructibleObject;
}
}   // namespace ns_init_DEG_15_BGSConstructibleObject

// @f4 0x1429c12c0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSConstructibleObject {
extern float DEG_TO_RAD_BGSConstructibleObject;
extern float DEG_1_BGSConstructibleObject;

void init_DEG_1_BGSConstructibleObject()
{
    DEG_1_BGSConstructibleObject = DEG_TO_RAD_BGSConstructibleObject;
}
}   // namespace ns_init_DEG_1_BGSConstructibleObject

// @f4 0x1429c12e0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSConstructibleObject[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSConstructibleObject()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSConstructibleObject, 0);
}

// @f4 0x1429c12f0  shared/tesforms/objects/BGSConstructibleObject.cpp:57
namespace ns_init_NukaColaRecipe_DO {
extern unsigned char NukaColaRecipe_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_NukaColaRecipe_DO();

void init_NukaColaRecipe_DO()
{
    BGSDefaultObject_ctor(NukaColaRecipe_DO, "NukaColaRecipe_DO", 4, "Keyword designating a recipe for a Nuka Cola flavor");
    atexit_atonexit(atexit_NukaColaRecipe_DO);
}
}   // namespace ns_init_NukaColaRecipe_DO

// @f4 0x1429c1330  shared/tesforms/objects/BGSConstructibleObject.cpp:50
namespace ns_init_RecipeMenuArtMap {
extern uint8_t atexit_RecipeMenuArtMap;
void* atexit_atonexit(void*);

void* init_RecipeMenuArtMap(void) {
    return atexit_atonexit(&atexit_RecipeMenuArtMap);
}
}   // namespace ns_init_RecipeMenuArtMap

// @f4 0x1429c1340  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSConstructibleObject {
extern float fHk2BSScaleSC_BGSConstructibleObject;
extern float fBS2HkScaleSC_BGSConstructibleObject;

float init_bhkConvert_fBS2HkScaleSC_BGSConstructibleObject()
{
    fBS2HkScaleSC_BGSConstructibleObject = 1.0f / fHk2BSScaleSC_BGSConstructibleObject;
    return 1.0f / fHk2BSScaleSC_BGSConstructibleObject;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSConstructibleObject

// @f4 0x1429c1360  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSConstructibleObject {
extern float DEG_15_BGSConstructibleObject;
extern float fMaxAngleToConsiderForwardC_BGSConstructibleObject;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSConstructibleObject()
{
    fMaxAngleToConsiderForwardC_BGSConstructibleObject = DEG_15_BGSConstructibleObject;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSConstructibleObject

// @f4 0x1429c1380  bspathfinding/MovementDefines.h:205
extern float DEG_1_BGSConstructibleObject;
extern float fSmallAngleS_BGSConstructibleObject;

void init_Movement_Constants_fSmallAngleS_BGSConstructibleObject()
{
    fSmallAngleS_BGSConstructibleObject = DEG_1_BGSConstructibleObject;
}

// @f4 0x1429c13a0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSConstructibleObject {
extern float DEG_1_BGSConstructibleObject;
extern float fSmallAngleSpeedS_BGSConstructibleObject;

void init_Movement_Constants_fSmallAngleSpeedS_BGSConstructibleObject()
{
    fSmallAngleSpeedS_BGSConstructibleObject = DEG_1_BGSConstructibleObject;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSConstructibleObject

// @f4 0x1429c13c0  shared/tesforms/objects/BGSConstructibleObject.cpp:46
namespace ns_init_iCraftingAptitudeComponentPrimary {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char iCraftingAptitudeComponentPrimary[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_iCraftingAptitudeComponentPrimary();
int atexit_atonexit(void (*callback)());

// src: string iCraftingAptitudeComponentPrimary; registers the game setting and its exit handler.
int RegisterICraftingAptitudeComponentPrimary() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(iCraftingAptitudeComponentPrimary);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_iCraftingAptitudeComponentPrimary);
}
}   // namespace ns_init_iCraftingAptitudeComponentPrimary

// @f4 0x1429c1420  shared/tesforms/objects/BGSConstructibleObject.cpp:47
namespace ns_init_iCraftingAptitudeComponentSecondary {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char iCraftingAptitudeComponentSecondary[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_iCraftingAptitudeComponentSecondary();
int atexit_atonexit(void (*callback)());

// src: string iCraftingAptitudeComponentSecondary; registers the game setting and its exit handler.
int RegisterICraftingAptitudeComponentSecondary() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(iCraftingAptitudeComponentSecondary);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_iCraftingAptitudeComponentSecondary);
}
}   // namespace ns_init_iCraftingAptitudeComponentSecondary

// @f4 0x1429c1480  shared/tesforms/objects/BGSConstructibleObject.cpp:48
namespace ns_init_iCraftingAptitudeComponentTertiary {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char iCraftingAptitudeComponentTertiary[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_iCraftingAptitudeComponentTertiary();
int atexit_atonexit(void (*callback)());

// src: string iCraftingAptitudeComponentTertiary; registers the game setting and its exit handler.
int RegisterICraftingAptitudeComponentTertiary() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(iCraftingAptitudeComponentTertiary);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_iCraftingAptitudeComponentTertiary);
}
}   // namespace ns_init_iCraftingAptitudeComponentTertiary

// @f4 0x1429c14e0  shared/tesforms/objects/BGSConstructibleObject.cpp:44
namespace ns_init_sConstructibleFactory {
extern void* sConstructibleFactory;
extern void* ConcreteObjectFormFactory_BGSConstructibleObject_143_63_1_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sConstructibleFactory();
int atexit_atonexit(void (*apFunc)());

void init_sConstructibleFactory()
{
	IFormFactory_RegisterFormFactory(0x8f, &sConstructibleFactory);
	sConstructibleFactory = ConcreteObjectFormFactory_BGSConstructibleObject_143_63_1_vftable;
	atexit_atonexit(atexit_sConstructibleFactory);
}
}   // namespace ns_init_sConstructibleFactory

// @f4 0x1429c1510  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSConstructibleObject {
extern "C" float fBS2HkScaleSC_BGSConstructibleObject;
extern "C" float vBS2HkScaleSC_BGSConstructibleObject;
extern "C" float vBS2HkScaleSC_m128_f32_1_BGSConstructibleObject;
extern "C" float vBS2HkScaleSC_m128_f32_2_BGSConstructibleObject;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_BGSConstructibleObject()
{
    float v = fBS2HkScaleSC_BGSConstructibleObject;
    vBS2HkScaleSC_BGSConstructibleObject = v;
    vBS2HkScaleSC_m128_f32_1_BGSConstructibleObject = v;
    vBS2HkScaleSC_m128_f32_2_BGSConstructibleObject = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSConstructibleObject

// @f4 0x1429c1540  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSConstructibleObject {
extern "C" float fHk2BSScaleSC_BGSConstructibleObject;
extern "C" float vHk2BSScaleSC_BGSConstructibleObject;
extern "C" float vHk2BSScaleSC_m128_f32_1_BGSConstructibleObject;
extern "C" float vHk2BSScaleSC_m128_f32_2_BGSConstructibleObject;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_BGSConstructibleObject()
{
    float v = fHk2BSScaleSC_BGSConstructibleObject;
    vHk2BSScaleSC_BGSConstructibleObject = v;
    vHk2BSScaleSC_m128_f32_1_BGSConstructibleObject = v;
    vHk2BSScaleSC_m128_f32_2_BGSConstructibleObject = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSConstructibleObject

// @f4 0x142b629a0
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSConstructibleObject()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}

// @f4 0x142b62a40
namespace ns_atexit_CraftedItemDLC03_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CraftedItemDLC03_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_CraftedItemDLC03_DO() { BGSDefaultObject_dtor(&CraftedItemDLC03_DO); }
}   // namespace ns_atexit_CraftedItemDLC03_DO

// @f4 0x142b62a50
namespace ns_atexit_NukaColaRecipe_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char NukaColaRecipe_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_NukaColaRecipe_DO() { BGSDefaultObject_dtor(&NukaColaRecipe_DO); }
}   // namespace ns_atexit_NukaColaRecipe_DO

// @f4 0x142b62a60
namespace ns_atexit_RecipeMenuArtMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RecipeMenuArtMap_at_8;
void BSTScatterTableBase_dtor_BGSArtObject(void *object);

void atexit_RecipeMenuArtMap() { BSTScatterTableBase_dtor_BGSArtObject(&RecipeMenuArtMap_at_8); }
}   // namespace ns_atexit_RecipeMenuArtMap

// @f4 0x142b62a70
namespace ns_atexit_iCraftingAptitudeComponentPrimary {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char SettingT_GameSettingCollection_vftable[];  // the setting type's vtable
extern Setting iCraftingAptitudeComponentPrimary;
extern SettingCollection* SettingT_GameSettingCollection_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void atexit_iCraftingAptitudeComponentPrimary()
{
    iCraftingAptitudeComponentPrimary.vtable = SettingT_GameSettingCollection_vftable;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&iCraftingAptitudeComponentPrimary);
    Setting_dtor(&iCraftingAptitudeComponentPrimary);
}
}   // namespace ns_atexit_iCraftingAptitudeComponentPrimary

// @f4 0x142b62ab0
namespace ns_atexit_iCraftingAptitudeComponentSecondary {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "iCraftingAptitudeComponentSecondary" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *iCraftingAptitudeComponentSecondary;

void SettingDestructor_iCraftingAptitudeComponentSecondary()
{
    iCraftingAptitudeComponentSecondary = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&iCraftingAptitudeComponentSecondary);

    Setting_dtor(&iCraftingAptitudeComponentSecondary);
}
}   // namespace ns_atexit_iCraftingAptitudeComponentSecondary

// @f4 0x142b62af0
namespace ns_atexit_iCraftingAptitudeComponentTertiary {
struct Setting;
struct GameSettingCollection;

extern "C" {
void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* pSetting);
extern const unsigned char SettingT_GameSettingCollection_vftable[];
extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;
extern Setting iCraftingAptitudeComponentTertiary;
}

// Global setting object; only its vftable pointer is touched here. // src: PDB 1.10.155
struct Setting {
    const void* __vftable;
};

// Game setting collection; Remove is the third virtual slot (offset 0x10). // src: PDB 1.10.155
struct GameSettingCollection {
    virtual void slot0();
    virtual void Add();
    virtual void Remove(Setting* pSetting);
};

// dynamic atexit destructor for iCraftingAptitudeComponentTertiary // src: PDB 1.10.155
void atexit_iCraftingAptitudeComponentTertiary()
{
    iCraftingAptitudeComponentTertiary.__vftable = SettingT_GameSettingCollection_vftable;
    SettingT_GameSettingCollection_InitCollection();
    GameSettingCollection* pCollection = SettingT_GameSettingCollection_pCollection;
    pCollection->Remove(&iCraftingAptitudeComponentTertiary);
    Setting_dtor(&iCraftingAptitudeComponentTertiary);
}
}   // namespace ns_atexit_iCraftingAptitudeComponentTertiary
