// Functions of shared/tesforms/objects/TESObjectCONT in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include "TESObjectREFR.h"
#include "Setting.h"
#include <string.h>
#include "BaseFormComponent.h"
#include "TESForm.h"
#include "IKeywordFormBase.h"
#include "NiPoint3.h"
#include "shared/BGSOpenCloseForm.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/Form.h"
#include "shared/FormEntry.h"
#include "shared/FormTypeCollector.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/IFormFactory.h"
#include "shared/ManagedObject.h"
#include "Actor.h"
#include "shared/BGSLocalizedString.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "types/TESContainer.h"
#include "types/TESFullName.h"
#include "types/BGSModelMaterialSwap.h"
#include "types/TESWeightForm.h"
#include "types/BGSDestructibleObjectForm.h"
#include "types/BGSKeywordForm.h"
#include "types/BGSForcedLocRefType.h"
#include "types/BGSPropertySheet.h"
#include "types/BGSNativeTerminalForm.h"
#include "types/ContainerItemExtra.h"
#include "enums/BSContainer.h"
#include "enums/OBJECT_TYPE.h"

// @f4 0x140338c10  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESObjectCONT_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESObjectCONT_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESObjectCONT_lambda_3917b636_operator_call

// @f4 0x140338c60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectCONT_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESObjectCONT_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_TESObjectCONT_lambda_4b841932_operator_call

// @f4 0x140338cb0  shared/tesforms/objects/TESObjectCONT.cpp:97
namespace ns_TESObjectCONT_ctor {
uint64_t TESBoundAnimObject_ctor();
uint64_t TESContainer_ctor(uint64_t);
uint64_t BGSLocalizedString_ctor(uint64_t);
uint64_t BGSModelMaterialSwap_ctor(uint64_t);
uint64_t TESWeightForm_ctor(uint64_t);
uint64_t BGSDestructibleObjectForm_ctor(uint64_t);
uint64_t BGSKeywordForm_ctor(uint64_t);
uint64_t BGSForcedLocRefType_ctor(uint64_t);
uint64_t BGSNativeTerminalForm_ctor(uint64_t);

extern unsigned char TESFullName_vftable[];
extern unsigned char BGSOpenCloseForm_vftable[];
extern unsigned char BGSPropertySheet_vftable[];
extern unsigned char TESObjectCONT_vftable_TESBoundAnimObject[];
extern unsigned char TESObjectCONT_vftable_TESContainer[];
extern unsigned char TESObjectCONT_vftable_TESFullName[];
extern unsigned char TESObjectCONT_vftable_BGSModelMaterialSwap[];
extern unsigned char TESObjectCONT_vftable_TESWeightForm[];
extern unsigned char TESObjectCONT_vftable_BGSDestructibleObjectForm[];
extern unsigned char TESObjectCONT_vftable_BGSOpenCloseForm[];
extern unsigned char TESObjectCONT_vftable_BaseFormComponent[];
extern unsigned char TESObjectCONT_vftable_IKeywordFormBase[];
extern unsigned char TESObjectCONT_vftable_BGSForcedLocRefType[];
extern unsigned char TESObjectCONT_vftable_BGSPropertySheet[];
extern unsigned char TESObjectCONT_vftable_BGSNativeTerminalForm[];

uint64_t TESObjectCONT_ctor(uint64_t self)
{
    TESBoundAnimObject_ctor();
    TESContainer_ctor(self + 0x68);
    *reinterpret_cast<uint64_t*>(self + 0x80) = reinterpret_cast<uintptr_t>(TESFullName_vftable);
    BGSLocalizedString_ctor(self + 0x88);
    BGSModelMaterialSwap_ctor(self + 0x90);
    TESWeightForm_ctor(self + 0xd0);
    BGSDestructibleObjectForm_ctor(self + 0xe0);
    *reinterpret_cast<uint64_t*>(self + 0xf0) = reinterpret_cast<uintptr_t>(BGSOpenCloseForm_vftable);
    BGSKeywordForm_ctor(self + 0xf8);
    BGSForcedLocRefType_ctor(self + 0x118);
    *reinterpret_cast<uint64_t*>(self + 0x128) = reinterpret_cast<uintptr_t>(BGSPropertySheet_vftable);
    *reinterpret_cast<uint64_t*>(self + 0x130) = 0;
    BGSNativeTerminalForm_ctor(self + 0x138);
    *reinterpret_cast<uint8_t*>(self + 0x1a) = 0x1f;
    *reinterpret_cast<uint8_t*>(self + 0x149) = 0;
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(TESObjectCONT_vftable_TESBoundAnimObject);
    *reinterpret_cast<uint64_t*>(self + 0x68) = reinterpret_cast<uintptr_t>(TESObjectCONT_vftable_TESContainer);
    *reinterpret_cast<uint64_t*>(self + 0x80) = reinterpret_cast<uintptr_t>(TESObjectCONT_vftable_TESFullName);
    *reinterpret_cast<uint64_t*>(self + 0x90) = reinterpret_cast<uintptr_t>(TESObjectCONT_vftable_BGSModelMaterialSwap);
    *reinterpret_cast<uint64_t*>(self + 0xd0) = reinterpret_cast<uintptr_t>(TESObjectCONT_vftable_TESWeightForm);
    *reinterpret_cast<uint64_t*>(self + 0xe0) = reinterpret_cast<uintptr_t>(TESObjectCONT_vftable_BGSDestructibleObjectForm);
    *reinterpret_cast<uint64_t*>(self + 0xf0) = reinterpret_cast<uintptr_t>(TESObjectCONT_vftable_BGSOpenCloseForm);
    *reinterpret_cast<uint64_t*>(self + 0xf8) = reinterpret_cast<uintptr_t>(TESObjectCONT_vftable_BaseFormComponent);
    *reinterpret_cast<uint64_t*>(self + 0x100) = reinterpret_cast<uintptr_t>(TESObjectCONT_vftable_IKeywordFormBase);
    *reinterpret_cast<uint64_t*>(self + 0x118) = reinterpret_cast<uintptr_t>(TESObjectCONT_vftable_BGSForcedLocRefType);
    *reinterpret_cast<uint64_t*>(self + 0x128) = reinterpret_cast<uintptr_t>(TESObjectCONT_vftable_BGSPropertySheet);
    *reinterpret_cast<uint64_t*>(self + 0x138) = reinterpret_cast<uintptr_t>(TESObjectCONT_vftable_BGSNativeTerminalForm);
    *reinterpret_cast<uint64_t*>(self + 0x150) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(self + 0x158) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(self + 0x160) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(self + 0x168) = static_cast<uint64_t>(0);
    return self;
}
}   // namespace ns_TESObjectCONT_ctor

// @f4 0x140338e60  shared/tesforms/objects/TESObjectCONT.cpp:106
namespace ns_TESObjectCONT_dtor {
struct BaseFormComponent;
void ConstructBaseFormComponent(BaseFormComponent *);
void TESObjectCONT_dtor(uint8_t *self);

extern uint8_t BaseFormComponent_vftable;
extern uint8_t BGSOpenCloseForm_vftable;
extern uint8_t TESObjectCONT_vftable_TESBoundAnimObject;
extern uint8_t TESObjectCONT_vftable_TESContainer;
extern uint8_t TESObjectCONT_vftable_TESFullName;
extern uint8_t TESObjectCONT_vftable_BGSModelMaterialSwap;
extern uint8_t TESObjectCONT_vftable_TESWeightForm;
extern uint8_t TESObjectCONT_vftable_BGSDestructibleObjectForm;
extern uint8_t TESObjectCONT_vftable_BGSOpenCloseForm;
extern uint8_t TESObjectCONT_vftable_BaseFormComponent;
extern uint8_t TESObjectCONT_vftable_IKeywordFormBase;
extern uint8_t TESObjectCONT_vftable_BGSForcedLocRefType;
extern uint8_t TESObjectCONT_vftable_BGSPropertySheet;
void BGSModelMaterialSwap_dtor(uint8_t *);
void BGSPropertySheet_dtor(uint8_t *);
void BGSDestructibleObjectForm_dtor(uint8_t *);
void BGSKeywordForm_dtor(uint8_t *);
void TESContainer_dtor(uint8_t *);

void TESBoundAnimObject_dtor(uint8_t *);
void BSFixedStringCS_dtor(uint8_t *);

void TESObjectCONT_dtor(uint8_t *self)
{
    *(uint8_t ***)self = (uint8_t **)(&TESObjectCONT_vftable_TESBoundAnimObject);
    *(uint8_t ***)(self + 0x68) = (uint8_t **)(&TESObjectCONT_vftable_TESContainer);
    *(uint8_t ***)(self + 0x80) = (uint8_t **)(&TESObjectCONT_vftable_TESFullName);
    *(uint8_t ***)(self + 0x90) = (uint8_t **)(&TESObjectCONT_vftable_BGSModelMaterialSwap);
    *(uint8_t ***)(self + 0xd0) = (uint8_t **)(&TESObjectCONT_vftable_TESWeightForm);
    *(uint8_t ***)(self + 0xe0) = (uint8_t **)(&TESObjectCONT_vftable_BGSDestructibleObjectForm);
    *(uint8_t ***)(self + 0xf0) = (uint8_t **)(&TESObjectCONT_vftable_BGSOpenCloseForm);
    *(uint8_t ***)(self + 0xf8) = (uint8_t **)(&TESObjectCONT_vftable_BaseFormComponent);
    *(uint8_t ***)(self + 0x100) = (uint8_t **)(&TESObjectCONT_vftable_IKeywordFormBase);
    *(uint8_t ***)(self + 0x118) = (uint8_t **)(&TESObjectCONT_vftable_BGSForcedLocRefType);
    *(uint8_t ***)(self + 0x128) = (uint8_t **)(&TESObjectCONT_vftable_BGSPropertySheet);
    *(uint8_t ***)(self + 0x138) = (uint8_t **)(&BaseFormComponent_vftable);
    BGSPropertySheet_dtor((uint8_t *)(self + 0x128));
    *(uint8_t ***)(self + 0x118) = (uint8_t **)(&BaseFormComponent_vftable);
    BGSKeywordForm_dtor((uint8_t *)(self + 0xf8));
    *(uint8_t ***)(self + 0xf0) = (uint8_t **)(&BGSOpenCloseForm_vftable);
    BGSDestructibleObjectForm_dtor((uint8_t *)(self + 0xe0));
    ConstructBaseFormComponent((BaseFormComponent *)((uint8_t *)(self + 0xd0)));
    BGSModelMaterialSwap_dtor((uint8_t *)(self + 0x90));
    BSFixedStringCS_dtor((uint8_t *)(self + 0x88));
    *(uint8_t ***)(self + 0x80) = (uint8_t **)(&BaseFormComponent_vftable);
    TESContainer_dtor((uint8_t *)(self + 0x68));
    TESBoundAnimObject_dtor(self);
    return;
}
}   // namespace ns_TESObjectCONT_dtor

// @f4 0x140338fb0  shared/tesforms/objects/TESObjectCONT.cpp:112
namespace ns_TESObjectCONT_InitializeData {
// Sets a container form's data to its defaults: no container flags, no sounds, no contains-only list.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESBoundObjects.h and TESBoundAnimObjects.h.
class BGSSoundDescriptorForm;
class BGSListForm;

struct CONT_DATA
{
    int8_t contFlags;
};

// src: RTTI (TESObjectCONT)
class TESObjectCONT
{
public:
    void InitializeData();

    unsigned char unknown000[0x149];
    CONT_DATA data;
    unsigned char unknown14A[0x6];
    BGSSoundDescriptorForm* openSound;
    BGSSoundDescriptorForm* closeSound;
    BGSSoundDescriptorForm* takeAllSound;
    BGSListForm* containsOnlyList;
};

void TESObjectCONT::InitializeData()
{
    data.contFlags = 0;
    openSound = 0;
    closeSound = 0;
    takeAllSound = 0;
    containsOnlyList = 0;
}
}   // namespace ns_TESObjectCONT_InitializeData

// @f4 0x140338fe0  shared/tesforms/objects/TESObjectCONT.cpp:152
namespace ns_TESObjectCONT_Load {
// src: RTTI (TESObjectCONT, vtable slot 9). Loads a container record from
// the plugin file: reads every chunk, including the item list chunks.

struct TESFile
{
    uint64_t unk000[86];
    uint16_t version;            // +0x2b0
    uint16_t m_currentform_sVCVersion;
    uint32_t m_currentchunkID;
    uint32_t chunkSize;          // +0x2b8
};

extern __declspec(thread) uint32_t etMemContextS;

struct ContextSave
{
    explicit ContextSave(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct AutoScrapBuffer
{
    char* pPtr;
};

struct CONTAINER_OBJECT_FILE
{
    uint64_t value;
};

struct ContainerObject
{
    uint64_t unk00;
    uint64_t pObj;
    void*    pItemExtra;          // +0x10
};

class TESBoundObject
{
public:
    virtual void V00(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent();
    virtual void V05(); virtual void V06(); virtual void InitializeData(); virtual void ClearData(); virtual void Load();
    virtual void LoadPartial(); virtual void LoadEdit(); virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange();
    virtual void FindInFileFast(); virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile(); virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim(); virtual void GetPlayable();
    virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker(); virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle();
    virtual void QIsLODLandObject(); virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadBounds(TESFile* file); virtual void SavePreviewTransform();
    virtual void LoadPattern(TESFile* file); virtual void IsBoundObject(); virtual void IsObject(); virtual void IsMagicItem(); virtual void IsWater();
    virtual void V50(); virtual void V51(); virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy();
    virtual void BelongsInGroup(); virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual const char* GetFormEditorID(); virtual bool SetFormEditorID(const char* id);
    virtual void IsParentForm(); virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate(); virtual void Activate();
    virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame(); virtual void* GetObjectTemplate();

    void TESForm_LoadData(TESFile* file, uint8_t* data, int count);
    void TESForm_LoadVMData(TESFile* file);
    void TESForm_LoadSoundTagComponent(TESFile* file);
    void TESForm_LoadForm(TESFile* file);
    void TESForm_SetInitialized(uint32_t value);
    void* TESForm_GetFormComponent_2(uint32_t type);

    uint64_t unk08[15];
};

class TESFullName
{
public:
    virtual void Unk00();
    uint64_t strFullName;
};

class ContModel
{
public:
    virtual void Unk00();
    uint64_t unk08[5];
    uint64_t sound;              // +0x30
    float    scale;              // +0x38
    uint32_t unk3c;
    uint64_t unk40[2];
};

class BGSDestructibleObjectForm
{
public:
    virtual void Unk00();
    uint64_t unk08[2];
};

class ContKeywords
{
public:
    virtual void Unk00();
    void BGSKeywordForm_Load(TESFile* file);
    uint64_t unk08[4];
    uint64_t pickupSound;        // +0x28
};

class BGSPropertySheet
{
public:
    virtual void Unk00();
    uint64_t unk08[2];
};

class TESObjectCONT : public TESBoundObject, public TESFullName, public ContModel, public BGSDestructibleObjectForm,
                     public ContKeywords, public BGSPropertySheet
{
public:
    bool Load(TESFile* file);

    uint64_t closeSound;         // +0x140
    uint8_t  unk148;
    uint8_t  data;               // +0x149
    uint8_t  unk14a[6];
    uint64_t openSound;          // +0x150
    uint64_t lockSound;          // +0x158
    uint64_t takeAllSound;       // +0x160
    uint64_t pContainsOnlyList;             // +0x168
};

uint8_t TESFile_GetTESForm(TESFile* file);
int32_t TESFile_GetTESChunk(TESFile* file);
bool    TESFile_NextChunk(TESFile* file);
bool    TESFile_GetChunkData_uint(TESFile* file, void* buffer, uint32_t size);
void    MemoryManager_AutoScrapBuffer_ctor_uint64(AutoScrapBuffer* buffer, uint32_t size, uint32_t align);
void    MemoryManager_AutoScrapBuffer_dtor(AutoScrapBuffer* buffer);
void    BGSDestructibleObjectForm_LoadChunk(BGSDestructibleObjectForm* destructible, TESFile* file);
void    TESFullName_LoadFullNameChunk(TESFullName* fullName, TESFile* file);
void    TESModel_LoadModelChunk(ContModel* model, TESFile* file);
void    BGSPropertySheet_Load(BGSPropertySheet* sheet, TESFile* file);
void    BGSMod_Template_Items_Load(void* objectTemplate, TESFile* file);
void    TESFile_GetChunkFormID_BGSListForm(TESFile* file, uint64_t* field);
void    TESContainer_AllocateNewContainerArray(void* items, uint32_t count);
ContainerObject* TESContainer_AddObject_CONTAINER_OBJECT_FILE(void* items, CONTAINER_OBJECT_FILE* entry);
void*   ContainerItemExtra_ctor(void* mem);
void    ContainerItemExtra_Load(void* extra, TESFile* file);
void*   AllocateDefaultAlignedBytes(uint64_t size);
extern ContainerObject* plastloaded_TESObjectCONT;

bool TESObjectCONT::Load(TESFile* apFile)
{
    if (TESFile_GetTESForm(apFile) != 0x1f)
        return false;
    TESForm_LoadForm(apFile);
    TESForm_SetInitialized(0);
    int32_t chunk = TESFile_GetTESChunk(apFile);
    while (chunk) {
        switch (chunk) {
        case 'CMAD':
        case 'DTSD':
        case 'TSED':
            BGSDestructibleObjectForm_LoadChunk(this, apFile);
            break;
        case 'CDOM':
            {
                float fval = 0.0f;
                TESFile_GetChunkData_uint(apFile, &fval, 4);
                static_cast<ContModel*>(this)->scale = fval;
            }
            break;
        case 'ATAD':
            TESForm_LoadData(apFile, &data, 1);
            break;
        case 'DAMV':
            TESForm_LoadVMData(apFile);
            break;
        case 'DDOM':
        case 'LDOM':
        case 'DSOM':
        case 'TDOM':
            TESModel_LoadModelChunk(this, apFile);
            break;
        case 'DEOC':
        case 'OTNC':
        case 'TCOC':
            {
                ContextSave context(0x62);
                switch (TESFile_GetTESChunk(apFile)) {
                case 'TCOC':
                    {
                        uint32_t count = 0;
                        TESFile_GetChunkData_uint(apFile, &count, 4);
                        if (count)
                            TESContainer_AllocateNewContainerArray(TESForm_GetFormComponent_2('TNCC'), count);
                    }
                    break;
                case 'OTNC':
                    {
                        CONTAINER_OBJECT_FILE entry = CONTAINER_OBJECT_FILE();
                        TESFile_GetChunkData_uint(apFile, &entry, 8);
                        plastloaded_TESObjectCONT = TESContainer_AddObject_CONTAINER_OBJECT_FILE(TESForm_GetFormComponent_2('TNCC'), &entry);
                    }
                    break;
                case 'DEOC':
                    if (plastloaded_TESObjectCONT) {
                        void* mem = AllocateDefaultAlignedBytes(0x18);
                        void* extra = mem ? ContainerItemExtra_ctor(mem) : 0;
                        plastloaded_TESObjectCONT->pItemExtra = extra;
                        ContainerItemExtra_Load(extra, apFile);
                        plastloaded_TESObjectCONT = 0;
                    }
                    break;
                }
                context.Restore();
            }
            break;
        case 'DIDE':
            {
                ContextSave context(0x62);
                AutoScrapBuffer buffer;
                MemoryManager_AutoScrapBuffer_ctor_uint64(&buffer, apFile->chunkSize, 8);
                char* text = buffer.pPtr;
                TESFile_GetChunkData_uint(apFile, text, apFile->chunkSize);
                SetFormEditorID(text);
                MemoryManager_AutoScrapBuffer_dtor(&buffer);
                context.Restore();
            }
            break;
        case 'DNBO':
            LoadBounds(apFile);
            break;
        case 'ETBO':
        case 'LMBO':
        case 'TLBO':
            {
                void* objectTemplate = GetObjectTemplate();
                if (objectTemplate)
                    BGSMod_Template_Items_Load(objectTemplate, apFile);
            }
            break;
        case 'LLUF':
            TESFullName_LoadFullNameChunk(this, apFile);
            break;
        case 'MANO':
            TESFile_GetChunkFormID_BGSListForm(apFile, &pContainsOnlyList);
            break;
        case 'MANQ':
            {
                uint32_t fval = 0;
                TESFile_GetChunkData_uint(apFile, &fval, 4);
                lockSound = fval;
            }
            break;
        case 'MANS':
            {
                uint32_t fval = 0;
                TESFile_GetChunkData_uint(apFile, &fval, 4);
                openSound = fval;
            }
            break;
        case 'MANT':
            {
                uint32_t fval = 0;
                TESFile_GetChunkData_uint(apFile, &fval, 4);
                takeAllSound = fval;
            }
            break;
        case 'MRTN':
            {
                uint32_t fval = 0;
                TESFile_GetChunkData_uint(apFile, &fval, 4);
                closeSound = fval;
            }
            break;
        case 'NRTP':
            LoadPattern(apFile);
            break;
        case 'PYTF':
            {
                uint32_t fval = 0;
                TESFile_GetChunkData_uint(apFile, &fval, 4);
                pickupSound = fval;
            }
            break;
        case 'PCTS':
            TESForm_LoadSoundTagComponent(apFile);
            break;
        case 'SDOM':
            {
                uint32_t fval = 0;
                TESFile_GetChunkData_uint(apFile, &fval, 4);
                static_cast<ContModel*>(this)->sound = fval;
            }
            break;
        case 'SPRP':
            BGSPropertySheet_Load(this, apFile);
            break;
        case 'ZISK':
            BGSKeywordForm_Load(apFile);
            break;
        }
        if (!TESFile_NextChunk(apFile))
            break;
        chunk = TESFile_GetTESChunk(apFile);
    }
    return true;
}
}   // namespace ns_TESObjectCONT_Load

// @f4 0x1403395d0  shared/tesforms/objects/TESObjectCONT.cpp:122
namespace ns_TESObjectCONT_InitItemImpl {
struct TESFile;
struct TESForm;
struct BGSListForm;
struct BGSSoundDescriptorForm;

struct TESObjectCONT
{
    void* vftable;                    // 0x0
    unsigned char basePad[8];         // 0x8
    union
    {
        unsigned int iFormFlags;               // 0x10
        struct
        {
            unsigned int flagPad0 : 3;
            unsigned int bInitialized : 1;
            unsigned int flagPad1 : 28;
        };
    };
    unsigned char formPad[0x13C];     // 0x14
    BGSSoundDescriptorForm* pOpenSound;     // 0x150
    BGSSoundDescriptorForm* pCloseSound;    // 0x158
    BGSSoundDescriptorForm* pTakeAllSound;  // 0x160
    BGSListForm* pContainsOnlyList;         // 0x168
};

extern TESFile* TESForm_GetFile(TESObjectCONT* form, int fileIndex);
extern void TESForm_AddCompileIndex(unsigned int* formID, TESFile* file);
extern BGSSoundDescriptorForm* BGSAudio_GetSoundDescriptor_uint(unsigned int formID);
extern TESForm* TESForm_GetFormByNumericID(unsigned int formID);
extern void TESForm_SetInitialized(TESObjectCONT* form, bool initialized);
extern unsigned char TESForm_RTTI_Type_Descriptor[];
extern unsigned char BGSListForm_RTTI_Type_Descriptor[];
extern __int64 RTDynamicCast(__int64 object, int vfOffset, __int64 fromType, __int64 toType, int isReference);

// src: PDB 1.10.155 - TESObjectCONT::InitItemImpl
void TESObjectCONT_InitItemImpl(TESObjectCONT* self)
{
    unsigned char initByte = (unsigned char)(self->iFormFlags >> 3);
    if ((initByte & 1) == 0)
    {
        unsigned int tempint;

        tempint = (unsigned int)self->pOpenSound;
        if (tempint != 0)
        {
            TESFile* file = TESForm_GetFile(self, -1);
            TESForm_AddCompileIndex(&tempint, file);
            self->pOpenSound = BGSAudio_GetSoundDescriptor_uint(tempint);
        }

        tempint = (unsigned int)self->pCloseSound;
        if (tempint != 0)
        {
            TESFile* file = TESForm_GetFile(self, -1);
            TESForm_AddCompileIndex(&tempint, file);
            self->pCloseSound = BGSAudio_GetSoundDescriptor_uint(tempint);
        }

        tempint = (unsigned int)self->pTakeAllSound;
        if (tempint != 0)
        {
            TESFile* file = TESForm_GetFile(self, -1);
            TESForm_AddCompileIndex(&tempint, file);
            self->pTakeAllSound = BGSAudio_GetSoundDescriptor_uint(tempint);
        }

        tempint = (unsigned int)self->pContainsOnlyList;
        if (tempint != 0)
        {
            TESFile* file = TESForm_GetFile(self, -1);
            TESForm_AddCompileIndex(&tempint, file);
            TESForm* form = TESForm_GetFormByNumericID(tempint);
            self->pContainsOnlyList = (BGSListForm*)RTDynamicCast(
                (__int64)form, 0, (__int64)TESForm_RTTI_Type_Descriptor, (__int64)BGSListForm_RTTI_Type_Descriptor, 0);
        }

        TESForm_SetInitialized(self, true);
    }
}
}   // namespace ns_TESObjectCONT_InitItemImpl

// @f4 0x140339720  shared/tesforms/objects/TESObjectCONT.cpp:233
namespace ns_TESObjectCONT_CanActivate {
class TESObjectCONT;
class TESObjectREFR;
class TESFileArray;
struct TESForm {
    void* vtable;
    TESFileArray* sourceFiles;
    uint32_t flags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;

    TESForm* AsActor() { return formType == 0x41 ? this : 0; }
};

struct TargetData {
    uint8_t unk00[8];
    void* faction;
    uint8_t flags;
};

extern TESForm* TESObjectREFR_pPlayerRefr;
extern void* pLockpick;

TargetData* TESObjectREFR_GetLock(void* target);
bool TESObjectREFR_IsAnOwner(void* target, TESForm* actor, bool first, bool second);
bool Actor_HasObjects(TESForm* actor, void* faction, void* unknown, int count, int mode, uint32_t* result);

bool TESObjectCONT_CanActivate(TESObjectCONT* owner, TESObjectREFR* apItemActivated, TESForm* form, bool abAllowLockpicking)
{
    if (!form || !form->AsActor()) {
        return false;
    }
    TargetData* data = TESObjectREFR_GetLock(apItemActivated);
    if (!data || !(data->flags & 1)) {
        return true;
    }
    TESForm* actor = form->AsActor();
    if (form != TESObjectREFR_pPlayerRefr && TESObjectREFR_IsAnOwner(apItemActivated, actor, true, true)) {
        return true;
    }
    uint32_t result = 0;
    if (data->faction && Actor_HasObjects(actor, data->faction, 0, 1, 0, &result)) {
        return true;
    }
    if (abAllowLockpicking && Actor_HasObjects(actor, pLockpick, 0, 1, 0, &result)) {
        return true;
    }
    return false;
}
}   // namespace ns_TESObjectCONT_CanActivate

// @f4 0x140339c60  shared/tesforms/objects/TESObjectCONT.cpp:400
namespace ns_TESObjectCONT_GetActivateText {
class ExtraLock;
class PlayerCharacter;
class TESForm;
struct REFR_LOCK;
extern class ExtraLock *TESObjectREFR_GetExtraLock_TESObjectREFR_ExtraData(TESObjectREFR *self);
extern struct REFR_LOCK *TESObjectREFR_GetLock(TESObjectREFR const *self);
extern int REFR_LOCK_GetLockLevel(REFR_LOCK const *self, class TESObjectREFR *apOwner);
extern int TESObjectREFR_GetInventoryCount(TESObjectREFR const *self, bool abPlayableCount,
                         bool abEquippedCount);
extern bool TESObjectREFR_IsCrimeToActivate(TESObjectREFR *self);
extern class Actor *PlayerCharacter_GetActorDoingPlayerCommand(PlayerCharacter *self);
extern bool PlayerCharacter_ObjectCloseEnoughToPickUp(PlayerCharacter const *self,
                          class TESObjectREFR const *apRef);
extern class TESForm *TESObjectREFR_GetOwnerRawForm(TESObjectREFR const *self);
extern char const *TESObjectREFR_GetDisplayFullName(TESObjectREFR *self);
extern char const *TESFullName_GetFullName_TESForm(class TESForm const *apObj);

extern bool TESObjectREFR_HasObjectId(TESObjectREFR const *self, unsigned int aId,
                          bool abSkipRefHandleCheck);
extern char const *BGSLocalizedString_QString(BGSLocalizedString const *self);
class TESForm {
public:
  char record[20];
  unsigned formID;
};
class TESKey : public TESForm {
public:
  char properties[88];
  BGSLocalizedString fullName;
};
struct REFR_LOCK {
  unsigned char cBaseLevel;
  TESKey *pKey;
  unsigned char cFlags;
  bool IsLocked() const { return (cFlags & 1) != 0; }
};
class ExtraLock {
public:
  char extraData[24];
  REFR_LOCK *lock;
};
class PlayerCharacter : public TESObjectREFR {};
extern PlayerCharacter *pPlayer_2;
extern const char *sContainerActivate_uValue_str, *sTakeAll_uValue_str, *sStealFrom_uValue_str,
    *sUnlock_uValue_str, *sSearch_uValue_str, *sEmpty_uValue_str;
extern Setting *pLockLevelNames[];
template <class T, int Max, class Policy> class BSStringT {
public:
  T *text;
  int SPrintF(const char *, ...);
  const char *c_str() const { return text ? text : ""; }
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;
class TESObjectCONT {
public:
  virtual bool GetActivateText(TESObjectREFR *, BSString &);
  char formState[0x141];
  struct {
    signed char cFlags;
  } Data;
};
// src: PC_PDB_2019 0x140339c60
bool TESObjectCONT::GetActivateText(TESObjectREFR *apItemActivated,
                                    BSString &arstrResultString) {
  REFR_LOCK *lock = TESObjectREFR_GetExtraLock_TESObjectREFR_ExtraData(apItemActivated)
                        ? TESObjectREFR_GetExtraLock_TESObjectREFR_ExtraData(apItemActivated)->lock
                        : TESObjectREFR_GetLock(apItemActivated);
  bool locked = lock && lock->IsLocked();
  int level = lock ? REFR_LOCK_GetLockLevel(lock, apItemActivated) : 9;
  bool empty = TESObjectREFR_GetInventoryCount(apItemActivated, false, false) == 0;
  bool crime = TESObjectREFR_IsCrimeToActivate(apItemActivated);
  bool command = PlayerCharacter_GetActorDoingPlayerCommand(pPlayer_2) &&
                 !PlayerCharacter_ObjectCloseEnoughToPickUp(pPlayer_2, apItemActivated) && !locked &&
                 !crime;
  TESForm *owner = TESObjectREFR_GetOwnerRawForm(apItemActivated);
  const char *ptargetString = TESObjectREFR_GetDisplayFullName(apItemActivated);
  char buffer[260] = {0};
  if (owner &&
      (static_cast<unsigned char>(static_cast<unsigned>(Data.cFlags) >> 2) &
       1)) {
    const char *ownerMarker = strstr(sContainerActivate_uValue_str, "[$OWNER]");
    const char *containerMarker = strstr(sContainerActivate_uValue_str, "[$CONTAINER]");
    size_t length = strlen(sContainerActivate_uValue_str);
    unsigned i = 0;
    for (const char *cursor = sContainerActivate_uValue_str;
         size_t(cursor - sContainerActivate_uValue_str) < length;) {
      if (cursor == ownerMarker) {
        const char *name = TESFullName_GetFullName_TESForm(owner);
        strcpy_s(buffer + i, 260 - i, name);
        i += static_cast<unsigned>(strlen(name));
        cursor += 8;
      } else if (cursor == containerMarker) {
        const char *name = TESObjectREFR_GetDisplayFullName(apItemActivated);
        strcpy_s(buffer + i, 260 - i, name);
        i += static_cast<unsigned>(strlen(name));
        cursor += 12;
      } else
        buffer[i++] = *cursor++;
    }
    buffer[i] = '\0';
    ptargetString = buffer;
  }
  if (command)
    arstrResultString.SPrintF("%s\n%s", ptargetString, sTakeAll_uValue_str);
  else if (crime)
    arstrResultString.SPrintF("%s\n%s", ptargetString, sStealFrom_uValue_str);
  else if (locked)
    arstrResultString.SPrintF("%s\n%s", ptargetString, sUnlock_uValue_str);
  else
    arstrResultString.SPrintF("%s\n%s", ptargetString, sSearch_uValue_str);
  if (empty)
    arstrResultString.SPrintF("%s\n%s", arstrResultString.c_str(),
                              sEmpty_uValue_str);
  else if (locked) {
    const char *description =
        lock->pKey && TESObjectREFR_HasObjectId(pPlayer_2, lock->pKey->formID, true)
            ? BGSLocalizedString_QString(&lock->pKey->fullName)
            : pLockLevelNames[level]->uValue.str;
    arstrResultString.SPrintF("%s\n[%s]", arstrResultString.c_str(),
                              description);
  }
  return true;
}
}   // namespace ns_TESObjectCONT_GetActivateText

// @f4 0x140339ff0  shared/tesforms/objects/TESObjectCONT.cpp:497
namespace ns_TESObjectCONT_HandleOpenStart {
uint64_t TESObjectREFR_PlayOneShotSoundAtRef(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t TESObjectCONT_HandleOpenStart(uint64_t self, uint64_t apItemActivated, uint64_t arg3, uint64_t abSnap)
{
    if (!(static_cast<uint8_t>(abSnap) != 0)) {
        const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x60);
        if (!(value1 == 0)) {
            if (!(apItemActivated == 0)) {
                return TESObjectREFR_PlayOneShotSoundAtRef(apItemActivated, value1, arg3, abSnap);
            }
            return apItemActivated;
        }
        return apItemActivated;
    }
    return apItemActivated;
}
}   // namespace ns_TESObjectCONT_HandleOpenStart

// @f4 0x14033a020  shared/tesforms/objects/TESObjectCONT.cpp:506
namespace ns_TESObjectCONT_HandleCloseStart {
uint64_t TESObjectREFR_PlayOneShotSoundAtRef(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t TESObjectCONT_HandleCloseStart(uint64_t self, uint64_t apItemActivated, uint64_t arg3, uint64_t abSnap)
{
    if (!(static_cast<uint8_t>(abSnap) != 0)) {
        const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x68);
        if (!(value1 == 0)) {
            if (!(apItemActivated == 0)) {
                return TESObjectREFR_PlayOneShotSoundAtRef(apItemActivated, value1, arg3, abSnap);
            }
            return apItemActivated;
        }
        return apItemActivated;
    }
    return apItemActivated;
}
}   // namespace ns_TESObjectCONT_HandleCloseStart

// @f4 0x14033a050  shared/tesforms/objects/TESObjectCONT.cpp:515
namespace ns_TESObjectCONT_HandleOpenFinish {
class TESObjectCONT;
class TESObjectREFR;
extern void* TESObjectREFR_pPlayerRefr;
void BGSOpenCloseForm_AutoCloseRef(void* object);

void TESObjectCONT_HandleOpenFinish(TESObjectCONT* unused, TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef)
{
    if (apItemActivated != NULL && apActionRef != NULL && apActionRef != TESObjectREFR_pPlayerRefr && apActionRef == apItemActivated)
    {
        BGSOpenCloseForm_AutoCloseRef(apItemActivated);
    }
}
}   // namespace ns_TESObjectCONT_HandleOpenFinish

// @f4 0x14033a1c0  game/ai/AIProcess.h:1380
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int TESObjectCONT_lambda_0326e7bb_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}

// @f4 0x14033a1f0  game/ai/AIProcess.h:1395
namespace ns_TESObjectCONT_lambda_86400717_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int TESObjectCONT_lambda_86400717_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectCONT_lambda_86400717_operator_call

// @f4 0x14033a210  shared/tesforms/objects/TESObjectCONT.cpp:74
namespace ns_GetComponentsCONT {
class TESBoundObject : public TESForm
{
public:
    uint64_t unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t SoundTagComponent;
};










// The first part of the class: up to the components this function returns.
class TESObjectCONT :
    public TESBoundObject,
    public TESContainer,
    public TESFullName,
    public BGSModelMaterialSwap,
    public TESWeightForm,
    public BGSDestructibleObjectForm,
    public BGSOpenCloseForm,
    public BGSKeywordForm,
    public BGSForcedLocRefType,
    public BGSPropertySheet,
    public BGSNativeTerminalForm
{
};

enum COMPONENT_ID
{
    COMPONENT_ID_CCNT = 0x544e4343,   // the container contents
    COMPONENT_ID_CFLR = 0x524c4643,   // the forced location reference type
    COMPONENT_ID_CNTR = 0x52544e43,   // the native terminal
    COMPONENT_ID_CPRS = 0x53525043,   // the property sheet
};

// src: reasoned name (the callback table holds one such function per form type; its sibling for furniture is GetComponentsFURN).
// Returns the component with the given id of a container, or null.
BaseFormComponent* GetComponentsCONT(TESForm* apForm, unsigned int auiType)
{
    TESObjectCONT* const item = static_cast<TESObjectCONT*>(apForm);
    BaseFormComponent* component = 0;
    if (auiType == COMPONENT_ID_CCNT)
        component = static_cast<TESContainer*>(item);
    else if (auiType == COMPONENT_ID_CFLR)
        component = static_cast<BGSForcedLocRefType*>(item);
    else if (auiType == COMPONENT_ID_CNTR)
        component = static_cast<BGSNativeTerminalForm*>(item);
    else if (auiType == COMPONENT_ID_CPRS)
        component = static_cast<BGSPropertySheet*>(item);
    return component;
}
}   // namespace ns_GetComponentsCONT

// @f4 0x14033a280  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESObjectCONT_lambda_df0cad45_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESObjectCONT_lambda_df0cad45_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESObjectCONT_lambda_df0cad45_operator_call

// @f4 0x14033a300  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESObjectCONT_lambda_de8984bc_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESObjectCONT_lambda_de8984bc_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESObjectCONT_lambda_de8984bc_operator_call

// @f4 0x14033a380  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESObjectCONT_lambda_c6e5f4f4_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESObjectCONT_lambda_c6e5f4f4_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESObjectCONT_lambda_c6e5f4f4_operator_call

// @f4 0x14033a400  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESObjectCONT_lambda_b8b2a12d_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

void BSResource_Streamer_RescheduleEntry_NiTexture(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESObjectCONT_lambda_b8b2a12d_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiTexture(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSTextureDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESObjectCONT_lambda_b8b2a12d_operator_call

// @f4 0x14033a480  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESObjectCONT_lambda_4873373a_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;

void BSResource_Streamer_RescheduleEntry_BSShaderData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESObjectCONT_lambda_4873373a_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSShaderData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSMaterialDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESObjectCONT_lambda_4873373a_operator_call

// @f4 0x14033a530  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectCONT_lambda_acfab972_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool TESObjectCONT_lambda_acfab972_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESObjectCONT_lambda_acfab972_operator_call

// @f4 0x14033a580  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectCONT_lambda_acfab972_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESObjectCONT_lambda_acfab972_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_TESObjectCONT_lambda_acfab972_helper_func_cdecl

// @f4 0x14033a600  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESObjectCONT_lambda_2370a67e_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}

// @f4 0x14033a620  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectCONT_lambda_2370a67e_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool TESObjectCONT_lambda_2370a67e_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESObjectCONT_lambda_2370a67e_helper_func_cdecl

// @f4 0x14033a650  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectCONT_lambda_a77aeb9d_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool TESObjectCONT_lambda_a77aeb9d_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESObjectCONT_lambda_a77aeb9d_operator_call

// @f4 0x14033a6a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectCONT_lambda_a77aeb9d_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESObjectCONT_lambda_a77aeb9d_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_TESObjectCONT_lambda_a77aeb9d_helper_func_cdecl

// @f4 0x14033a700  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectCONT_lambda_5514300b_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool TESObjectCONT_lambda_5514300b_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_TESObjectCONT_lambda_5514300b_operator_call

// @f4 0x14033a720  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectCONT_lambda_5514300b_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool TESObjectCONT_lambda_5514300b_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_TESObjectCONT_lambda_5514300b_helper_func_cdecl

// @f4 0x14033a750  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectCONT_lambda_f0ae78e4_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool TESObjectCONT_lambda_f0ae78e4_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_TESObjectCONT_lambda_f0ae78e4_operator_call

// @f4 0x14033a770  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectCONT_lambda_f0ae78e4_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool TESObjectCONT_lambda_f0ae78e4_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_TESObjectCONT_lambda_f0ae78e4_helper_func_cdecl

// @f4 0x14033a7c0  game/ai/AIProcess.h:1441
namespace ns_TESObjectCONT_lambda_a5be97c7_operator_call {
uint32_t BSTArray_EquippedItem_BSScrapArrayAllocator_Add(FormEntryArray* output, const FormEntry* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType(FormTypeCollector* collector, const FormEntry& arEquippedItem)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(arEquippedItem.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*collector->output, &arEquippedItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectCONT_lambda_a5be97c7_operator_call

// @f4 0x14033a800  game/ai/AIProcess.h:1453
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int TESObjectCONT_lambda_9ffe05d8_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}

// @f4 0x14033a840  game/ai/AIProcess.h:1441
namespace ns_TESObjectCONT_lambda_ab97484f_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int TESObjectCONT_lambda_ab97484f_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectCONT_lambda_ab97484f_operator_call

// @f4 0x14033a870  shared/fileio/TESFile.h:600
namespace ns_TESFile_GetChunkFormID_BGSListForm {
bool TESFile_GetChunkData_uint(void* source, uint32_t* out, uint32_t size);

bool TESFile_GetChunkFormID_BGSListForm(void* source, uint64_t* arpFormPtr)
{
    uint32_t uiformID = 0;
    bool ok = TESFile_GetChunkData_uint(source, &uiformID, 4);
    if (ok)
        *arpFormPtr = uiformID;
    return ok;
}
}   // namespace ns_TESFile_GetChunkFormID_BGSListForm

// @f4 0x14033a8b0  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_TESObjectCONT_31_ctor {
class TESObjectCONT;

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
ConcreteFormFactory<TESObjectCONT, 31>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(31, this);
}
}   // namespace ns_ConcreteFormFactory_TESObjectCONT_31_ctor

// @f4 0x14033a920  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_TESObjectCONT_31_dtor {
class TESObjectCONT;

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
ConcreteFormFactory<TESObjectCONT, 31>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(31);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_TESObjectCONT_31_dtor

// @f4 0x14033aa00
namespace ns_ConcreteFormFactory_TESObjectCONT_31_scalar_deleting_dtor {
class TESObjectCONT;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(void* factory);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

template <class Form, uint8_t FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};

typedef ConcreteFormFactory<TESObjectCONT, 0x1f> ContainerFormFactory;

ContainerFormFactory* ConcreteFormFactory_TESObjectCONT_31_scalar_deleting_dtor(ContainerFormFactory* factory, unsigned int flags)
{
    factory->ContainerFormFactory::~ContainerFormFactory();
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, factory, false);
    }
    return factory;
}
}   // namespace ns_ConcreteFormFactory_TESObjectCONT_31_scalar_deleting_dtor

// @f4 0x14033aa70
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_TESObjectCONT_31_3_3_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESObjectCONT;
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

ConcreteFormFactory<TESObjectCONT, 31>* ConcreteObjectFormFactory_TESObjectCONT_31_3_3_scalar_deleting_dtor(ConcreteFormFactory<TESObjectCONT, 31>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESObjectCONT, 31>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_TESObjectCONT_31_3_3_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14033aae0
namespace ns_TESObjectCONT_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void TESObjectCONT_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESObjectCONT_scalar_deleting_dtor(void* object, uint32_t flags)
{
    TESObjectCONT_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_TESObjectCONT_scalar_deleting_dtor

// @f4 0x14033ab40  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_TESObjectCONT_31_Create {
class MemoryManager;
class TESObjectCONT;
enum class ENUM_FORM_ID : int;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESObjectCONT* TESObjectCONT_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESObjectCONT, static_cast<ENUM_FORM_ID>(31)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESObjectCONT* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESObjectCONT* ConcreteFormFactory<TESObjectCONT, static_cast<ENUM_FORM_ID>(31)>::DoCreate()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t formSize = 0x170;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, formSize, 0, false);
    if (storage) {
        return TESObjectCONT_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_TESObjectCONT_31_Create

// @f4 0x14033aba0  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_TESObjectCONT_31_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESObjectCONT factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESObjectCONTFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x1f);
}
}   // namespace ns_ConcreteFormFactory_TESObjectCONT_31_GetFormID

// @f4 0x14033abb0  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_TESObjectCONT_31_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_TESObjectCONT_31_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_TESObjectCONT_31_GetFormName

// @f4 0x14033abc0  shared/formcomponents/TESForm.h:235
namespace ns_ConcreteObjectFormFactory_TESObjectCONT_31_3_3_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESObjectCONT factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESObjectCONTFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x3);
}
}   // namespace ns_ConcreteObjectFormFactory_TESObjectCONT_31_3_3_GetObjectCategory

// @f4 0x14033abd0  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_TESObjectCONT_31_3_3_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_TESObjectCONT_31_3_3_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_TESObjectCONT_31_3_3_GetObjectName

// @f4 0x14033abe0  shared/formcomponents/TESForm.h:234
namespace ns_ConcreteObjectFormFactory_TESObjectCONT_31_3_3_GetObjectType {
class ContainerFormFactory
{
public:
    unsigned int ConcreteObjectFormFactory_TESObjectCONT_31_3_3_GetObjectType() const;
};

// The factory's registered object type for TESObjectCONT.
unsigned int ContainerFormFactory::ConcreteObjectFormFactory_TESObjectCONT_31_3_3_GetObjectType() const
{
    return OBJECT_CONTAINER;
}
}   // namespace ns_ConcreteObjectFormFactory_TESObjectCONT_31_3_3_GetObjectType

// @f4 0x14033abf0  shared/tesforms/objects/TESObjectCONT.h:132
namespace ns_TESObjectCONT_GetOpenSound {
class BGSSoundDescriptorForm;
struct TESObjectCONT {
    char m_pad_0x0[0x150];
    BGSSoundDescriptorForm* pOpenSound;
    BGSSoundDescriptorForm* GetOpenSound();
};

BGSSoundDescriptorForm* TESObjectCONT::GetOpenSound() { return pOpenSound; }
}   // namespace ns_TESObjectCONT_GetOpenSound

// @f4 0x14033ac00  shared/tesforms/objects/TESObjectCONT.h:125
// Reasoned: bit 2 of the signed flag byte at 0x149.
struct TESObjectCONT_QShowOwner_Object
{
    uint32_t TESObjectCONT_QShowOwner() const;

    uint8_t unk000[0x149];
    char    flags; // 0x149
};

uint32_t TESObjectCONT_QShowOwner_Object::TESObjectCONT_QShowOwner() const
{
    return ((uint32_t)flags & 4) >> 2;
}

// @f4 0x14033ac10  shared/tesforms/objects/TESObjectCONT.h:141
namespace ns_TESObjectCONT_SetCloseSound {
class BGSSoundDescriptorForm;
struct TESObjectCONT {
    char m_pad_0x0[0x158];
    void* pCloseSound;
    void SetCloseSound(BGSSoundDescriptorForm* v);
};

void TESObjectCONT::SetCloseSound(BGSSoundDescriptorForm* apSound) { pCloseSound = apSound; }
}   // namespace ns_TESObjectCONT_SetCloseSound

// @f4 0x14033ac20  shared/tesforms/objects/TESObjectCONT.h:135
class BGSVoiceType;

class BGSTalkingActivator
{
public:
    void TESObjectCONT_SetOpenSound(BGSVoiceType* voiceType);
};

void BGSTalkingActivator::TESObjectCONT_SetOpenSound(BGSVoiceType* voiceType)
{
    // The voice type follows the inherited activator data.
    BGSVoiceType*& objectVoiceType =
        *reinterpret_cast<BGSVoiceType**>(reinterpret_cast<char*>(this) + 0x150);
    objectVoiceType = voiceType;
}

// @f4 0x14033ac30  shared/tesforms/objects/TESObjectCONT.h:147
namespace ns_TESObjectCONT_SetTakeAllSound {
class BGSSoundDescriptorForm;
struct TESObjectCONT {
    char m_pad_0x0[0x160];
    void* pTakeAllSound;
    void SetTakeAllSound(BGSSoundDescriptorForm* v);
};

void TESObjectCONT::SetTakeAllSound(BGSSoundDescriptorForm* apSound) { pTakeAllSound = apSound; }
}   // namespace ns_TESObjectCONT_SetTakeAllSound

// @f4 0x1429c5a30  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectCONT {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectCONT();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectCONT() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectCONT);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectCONT

// @f4 0x1429c5a60  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESObjectCONT(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x1429c5a70  bsresource/BSResourceEntryDB.h:534
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}

// @f4 0x1429c5ac0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectCONT {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectCONT;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectCONT(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectCONT);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectCONT

// @f4 0x1429c5ad0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectCONT {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectCONT;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectCONT(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectCONT);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectCONT

// @f4 0x1429c5ae0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_TESObjectCONT {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_TESObjectCONT;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_TESObjectCONT(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_TESObjectCONT);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_TESObjectCONT

// @f4 0x1429c5af0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObjectCONT {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObjectCONT;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObjectCONT(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObjectCONT);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObjectCONT

// @f4 0x1429c5b00  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_TESObjectCONT {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_TESObjectCONT;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_TESObjectCONT(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_TESObjectCONT);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_TESObjectCONT

// @f4 0x1429c5b10  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_TESObjectCONT {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_TESObjectCONT;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_TESObjectCONT(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_TESObjectCONT);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_TESObjectCONT

// @f4 0x1429c5b20  shared/tesforms/objects/TESObjectCONT.cpp:90
namespace ns_init_CONTregister {
extern unsigned char CONTregister[];
void RegisterComponentAccessFunction_ctor(void*, unsigned char, void (*)());
void GetComponentsCONT();

void init_CONTregister()
{
    RegisterComponentAccessFunction_ctor(CONTregister, 0x1f, GetComponentsCONT);
}
}   // namespace ns_init_CONTregister

// @f4 0x1429c5b40  bscore/bscoremath.h:47
extern float DEG_1_TESObjectCONT;
extern float real_41700000;
extern float DEG_15_TESObjectCONT;

void init_DEG_15_TESObjectCONT()
{
	DEG_15_TESObjectCONT = real_41700000 * DEG_1_TESObjectCONT;
}

// @f4 0x1429c5b60  bscore/bscoremath.h:44
namespace ns_init_DEG_1_TESObjectCONT {
extern float DEG_TO_RAD_TESObjectCONT;
extern float DEG_1_TESObjectCONT;

void init_DEG_1_TESObjectCONT()
{
    DEG_1_TESObjectCONT = DEG_TO_RAD_TESObjectCONT;
}
}   // namespace ns_init_DEG_1_TESObjectCONT

// @f4 0x1429c5b80  shared/tesforms/objects/TESObjectCONT.cpp:92
namespace ns_init_DefaultTakeAllSound {
extern unsigned char DefaultTakeAllSound[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_DefaultTakeAllSound();

void init_DefaultTakeAllSound()
{
    BGSDefaultObject_ctor(DefaultTakeAllSound, "DefaultTakeAllSound", 0x84, "Sound to play for TakeAll on a container if one is not hand tagged.");
    atexit_atonexit(atexit_DefaultTakeAllSound);
}
}   // namespace ns_init_DefaultTakeAllSound

// @f4 0x1429c5bc0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_TESObjectCONT[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESObjectCONT()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESObjectCONT, 0);
}

// @f4 0x1429c5bd0  shared/tesforms/objects/TESObjectCONT.cpp:63
namespace ns_init_LootableChestKeyword_DO {
extern unsigned char LootableChestKeyword_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_LootableChestKeyword_DO();

void init_LootableChestKeyword_DO()
{
    BGSDefaultObject_ctor(LootableChestKeyword_DO, "LootableChestKeyword_DO", 4, "Keyword indicating that a container is a lootable chest and should be tracked as such.");
    atexit_atonexit(atexit_LootableChestKeyword_DO);
}
}   // namespace ns_init_LootableChestKeyword_DO

// @f4 0x1429c5c10  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_TESObjectCONT {
extern float fHk2BSScaleSC_TESObjectCONT;
extern float fBS2HkScaleSC_TESObjectCONT;

float init_bhkConvert_fBS2HkScaleSC_TESObjectCONT()
{
    fBS2HkScaleSC_TESObjectCONT = 1.0f / fHk2BSScaleSC_TESObjectCONT;
    return 1.0f / fHk2BSScaleSC_TESObjectCONT;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TESObjectCONT

// @f4 0x1429c5c30  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESObjectCONT {
extern float DEG_15_TESObjectCONT;
extern float fMaxAngleToConsiderForwardC_TESObjectCONT;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TESObjectCONT()
{
    fMaxAngleToConsiderForwardC_TESObjectCONT = DEG_15_TESObjectCONT;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESObjectCONT

// @f4 0x1429c5c50  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESObjectCONT {
extern float DEG_15_TESObjectCONT;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESObjectCONT;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESObjectCONT()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESObjectCONT = DEG_15_TESObjectCONT;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESObjectCONT

// @f4 0x1429c5c70  bspathfinding/MovementDefines.h:205
extern float DEG_1_TESObjectCONT;
extern float fSmallAngleS_TESObjectCONT;

void init_Movement_Constants_fSmallAngleS_TESObjectCONT()
{
    fSmallAngleS_TESObjectCONT = DEG_1_TESObjectCONT;
}

// @f4 0x1429c5c90  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESObjectCONT {
extern float DEG_1_TESObjectCONT;
extern float fSmallAngleSpeedS_TESObjectCONT;

void init_Movement_Constants_fSmallAngleSpeedS_TESObjectCONT()
{
    fSmallAngleSpeedS_TESObjectCONT = DEG_1_TESObjectCONT;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESObjectCONT

// @f4 0x1429c5cb0  shared/tesforms/objects/TESObjectCONT.cpp:67
namespace ns_init_sContainerFactory {
extern void* sContainerFactory;
extern void* ConcreteObjectFormFactory_TESObjectCONT_31_3_3_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sContainerFactory();
int atexit_atonexit(void (*apFunc)());

void init_sContainerFactory()
{
	IFormFactory_RegisterFormFactory(0x1f, &sContainerFactory);
	sContainerFactory = ConcreteObjectFormFactory_TESObjectCONT_31_3_3_vftable;
	atexit_atonexit(atexit_sContainerFactory);
}
}   // namespace ns_init_sContainerFactory

// @f4 0x1429c5ce0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_TESObjectCONT {
extern float fBS2HkScaleSC_TESObjectCONT;
extern NiPoint3 vBS2HkScaleSC_TESObjectCONT;

// Sets all three components of a static point to the same value.
void init_bhkConvert_vBS2HkScaleSC_TESObjectCONT() {
    vBS2HkScaleSC_TESObjectCONT.x = fBS2HkScaleSC_TESObjectCONT;
    vBS2HkScaleSC_TESObjectCONT.y = fBS2HkScaleSC_TESObjectCONT;
    vBS2HkScaleSC_TESObjectCONT.z = fBS2HkScaleSC_TESObjectCONT;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_TESObjectCONT

// @f4 0x1429c5d10  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_TESObjectCONT {
extern "C" float fHk2BSScaleSC_TESObjectCONT;
extern "C" float vHk2BSScaleSC_TESObjectCONT;
extern "C" float vHk2BSScaleSC_m128_f32_1_TESObjectCONT;
extern "C" float vHk2BSScaleSC_m128_f32_2_TESObjectCONT;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_TESObjectCONT()
{
    float v = fHk2BSScaleSC_TESObjectCONT;
    vHk2BSScaleSC_TESObjectCONT = v;
    vHk2BSScaleSC_m128_f32_1_TESObjectCONT = v;
    vHk2BSScaleSC_m128_f32_2_TESObjectCONT = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_TESObjectCONT

// @f4 0x142b65040
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectCONT {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectCONT()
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectCONT

// @f4 0x142b650a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectCONT {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectCONT()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectCONT

// @f4 0x142b650b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectCONT {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectCONT()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectCONT

// @f4 0x142b650c0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_TESObjectCONT()
{
}

// @f4 0x142b650d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObjectCONT {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObjectCONT()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObjectCONT

// @f4 0x142b650e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_TESObjectCONT {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_TESObjectCONT()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_TESObjectCONT

// @f4 0x142b650f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_TESObjectCONT {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_TESObjectCONT()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_TESObjectCONT

// @f4 0x142b65100
namespace ns_atexit_DefaultTakeAllSound {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DefaultTakeAllSound;
void BGSDefaultObject_dtor(void *object);

void atexit_DefaultTakeAllSound() { BGSDefaultObject_dtor(&DefaultTakeAllSound); }
}   // namespace ns_atexit_DefaultTakeAllSound

// @f4 0x142b65110
namespace ns_atexit_LootableChestKeyword_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char LootableChestKeyword_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_LootableChestKeyword_DO() { BGSDefaultObject_dtor(&LootableChestKeyword_DO); }
}   // namespace ns_atexit_LootableChestKeyword_DO
