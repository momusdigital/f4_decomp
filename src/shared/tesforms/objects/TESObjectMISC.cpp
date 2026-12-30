// Functions of shared/tesforms/objects/TESObjectMISC in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BaseFormComponent.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "NiRefObject.h"
#include <xmmintrin.h>
#include <stdint.h>
#include "TESForm.h"
#include "BSFixedString.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/HashMap.h"
#include "shared/IFormFactory.h"
#include "shared/ManagedObject.h"
#include "shared/ScatterTableCounts.h"
#include "TESFileContainer.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "BSTArray_inst.h"
#include "BSTEventSource.h"
#include "IAnimationGraphManagerHolder.h"
#include "NiPoint3A.h"
#include "shared/ScatterTableEntry.h"
#include "shared/ScatterEntry.h"
#include "fields/TESObjectMISC.h"
#include "types/TESObject.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/TESObjectCELL.h"
#include "types/BGSSaveFormBuffer.h"
#include "types/TESFullName.h"
#include "types/BGSModelMaterialSwap.h"
#include "types/TESIcon.h"
#include "types/BGSPreviewTransform.h"
#include "types/BGSSoundTagSet.h"
#include "enums/OBJECT_TYPE.h"

// @f4 0x140344340  shared/tesforms/objects/TESObjectMISC.cpp:57
namespace ns_TESObjectMISC_ctor {
extern void* TESFullName_vftable[];
extern void* TESObjectMISC_vftable_TESBoundObject[];
extern void* TESObjectMISC_vftable_TESFullName[];
extern void* TESObjectMISC_vftable_BGSModelMaterialSwap[];
extern void* TESObjectMISC_vftable_TESIcon[];
extern void* TESObjectMISC_vftable_TESValueForm[];
extern void* TESObjectMISC_vftable_TESWeightForm[];
extern void* TESObjectMISC_vftable_BGSDestructibleObjectForm[];
extern void* TESObjectMISC_vftable_BGSMessageIcon[];
extern void* TESObjectMISC_vftable_BGSPickupPutdownSounds[];
extern void* TESObjectMISC_vftable_BaseFormComponent[];
extern void* TESObjectMISC_vftable_IKeywordFormBase[];
extern void* TESObjectMISC_vftable_BGSFeaturedItemMessage[];
struct Part70{void* field00;void BGSLocalizedString_ctor();};
struct Part78{void* field00;void* field08;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void BGSModelMaterialSwap_ctor();};
struct Partb8{void* field00;void* field08;void TESIcon_ctor();};
struct Partc8{void* field00;void* field08;void TESValueForm_ctor();};
struct Partd8{void* field00;void* field08;void TESWeightForm_ctor();};
struct Parte8{void* field00;void* field08;void BGSDestructibleObjectForm_ctor();};
struct Partf8{void* field00;void* field08;void* field10;void BGSMessageIcon_ctor();};
struct Part110{void* field00;void* field08;void* field10;void BGSPickupPutdownSounds_ctor();};
struct Part128{void* field00;void* field08;void* field10;void* field18;void BGSKeywordForm_ctor();};
struct Part148{void* field00;void* field08;void BGSFeaturedItemMessage_ctor();};
struct TESObjectMISC{void* vtable;unsigned long long unk08,unk10;unsigned short unk18;unsigned char type,unk1b;unsigned unk1c;void* unk20;void* unk28;void* unk30;void* unk38;void* unk40;void* unk48;void* unk50;void* unk58;void* unk60;void* vt68;Part70 part70;Part78 part78;Partb8 partb8;Partc8 partc8;Partd8 partd8;Parte8 parte8;Partf8 partf8;Part110 part110;Part128 part128;Part148 part148;void* value158;void* value160;void TESBoundObject_ctor();void TESForm_SetInitialized(bool);TESObjectMISC* TESObjectMISC_ctor();};
TESObjectMISC* TESObjectMISC::TESObjectMISC_ctor(){TESBoundObject_ctor();vt68=TESFullName_vftable;part70.BGSLocalizedString_ctor();part78.BGSModelMaterialSwap_ctor();partb8.TESIcon_ctor();partc8.TESValueForm_ctor();partd8.TESWeightForm_ctor();parte8.BGSDestructibleObjectForm_ctor();partf8.BGSMessageIcon_ctor();part110.BGSPickupPutdownSounds_ctor();part128.BGSKeywordForm_ctor();part148.BGSFeaturedItemMessage_ctor();vtable=TESObjectMISC_vftable_TESBoundObject;vt68=TESObjectMISC_vftable_TESFullName;part78.field00=TESObjectMISC_vftable_BGSModelMaterialSwap;partb8.field00=TESObjectMISC_vftable_TESIcon;partc8.field00=TESObjectMISC_vftable_TESValueForm;partd8.field00=TESObjectMISC_vftable_TESWeightForm;parte8.field00=TESObjectMISC_vftable_BGSDestructibleObjectForm;partf8.field00=TESObjectMISC_vftable_BGSMessageIcon;part110.field00=TESObjectMISC_vftable_BGSPickupPutdownSounds;part128.field00=TESObjectMISC_vftable_BaseFormComponent;part128.field08=TESObjectMISC_vftable_IKeywordFormBase;part148.field00=TESObjectMISC_vftable_BGSFeaturedItemMessage;type=0x23;value158=0;value160=0;TESForm_SetInitialized(true);return this;}
}   // namespace ns_TESObjectMISC_ctor

// @f4 0x140344640  shared/tesforms/objects/TESObjectMISC.cpp:70
namespace ns_TESObjectMISC_ClearData {
// The global spin lock and the state word consulted when releasing a key's payload.
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

extern void TESForm_ClearData(void* self);
extern void BGSTypedFormValuePair_Clear(void* field);
extern void MemoryManager_UpdateInitState(BSSpinLock* lock, int* state);
extern void MemoryManager_Deallocate(BSSpinLock* lock, void* payload, int flags);

// TESKey, virtual function slot 8.  src: RTTI vtable slot (TESKey).
// Layout: the payload pointer lives at 0x160 and the sub-object at 0x158.
class TESFileArray;
class BGSTransform;
class BGSMaterialSwap;
class DestructibleObjectData;
class BGSSoundDescriptorForm;
class BGSMessage;
struct TESKey {
    void* unk00;
    TESFileArray* SourceFiles_pArray;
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
    void* strFullName_StringData_pData;
    void* unk78;
    void* cModel_pData;
    void* pTexturesA;
    void* pMaterialsA;
    void* pAddonsA;
    void* unka0;
    BGSMaterialSwap* pSwapForm;
    void* unkb0;
    void* unkb8;
    void* TextureName_pData;
    void* unkc8;
    void* unkd0;
    void* unkd8;
    void* unke0;
    void* unke8;
    DestructibleObjectData* pData;
    void* unkf8;
    void* unk100;
    void* Icon_TextureName_pData;
    void* unk110;
    BGSSoundDescriptorForm* pPickupSound;
    BGSSoundDescriptorForm* pPutdownSound;
    void* unk128;
    void* unk130;
    void* pKeywordsA;
    void* unk140;
    void* unk148;
    BGSMessage* pFeaturedItemMessage;
    uint64_t sub158;
    void* payload160;
};

void TESObjectMISC_ClearData(TESKey* self)
{
    TESForm_ClearData(self);
    BGSTypedFormValuePair_Clear(&self->sub158);
    void* payload = self->payload160;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, payload, 0);
    self->payload160 = 0;
}
}   // namespace ns_TESObjectMISC_ClearData

// @f4 0x1403446b0  shared/tesforms/objects/TESObjectMISC.cpp:102
namespace ns_TESObjectMISC_Load {
// src: RTTI (TESKey). Loads a key record from the plugin file chunk by chunk.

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

struct ScrapBuffer
{
    char* data;
};

class TESObjectMISC
{
public:
    virtual void V000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void V005();
    virtual void V006();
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
    virtual void LoadBounds(TESFile* file);
    virtual void SavePreviewTransform();
    virtual void LoadPattern(TESFile* file);
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void V050();
    virtual void V051();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual bool SetFormEditorID(const char* id);
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void* GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void IsBoundAnimObject();
    virtual void GetWaterType();
    virtual void IsAutoCalc();
    virtual void SetAutoCalc();
    virtual void V078();
    virtual void UnClone3D();
    virtual void IsMarker();
    virtual void IsOcclusionMarker();
    virtual void V082();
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
    virtual void V094();
    virtual void V095();
    virtual void GetActivateText();
    virtual void CalculateDoFavor();
    virtual void HandleRemoveItemFromContainer();
    virtual void OnRemove3D();
    virtual void OnCheckModels();
    virtual void OnCopyReference();
    virtual void OnFinishScale();
    virtual void SaveImpl();
    virtual void LoadUnknownChunk(TESFile* file, int32_t chunk);

    uint64_t unk08[12];
};

class TESFullName
{
public:
    virtual void Unk00();
    uint64_t strFullName;
};

class KeyModel
{
public:
    virtual void Unk00();
    uint64_t unk08[5];
    uint64_t textureSwap;        // +0x30
    float    colorRemap;         // +0x38
    uint32_t unk3c;
};

class TESTexture
{
public:
    virtual void Unk00();
    uint64_t TextureName;
};

class KeyValueForm
{
public:
    virtual void Unk00();
    uint64_t unk08[3];
};

class BGSDestructibleObjectForm
{
public:
    virtual void Unk00();
    uint64_t pData;
};

class BGSMessageIcon
{
public:
    virtual void Unk00();
    uint64_t unk08[3];
};

class TESKey : public TESObjectMISC, public TESFullName, public KeyModel, public TESTexture,
               public KeyValueForm, public BGSDestructibleObjectForm, public BGSMessageIcon
{
public:
    bool TESObjectMISC_Load(TESFile* file);

    uint64_t pickupSound;        // +0x118
    uint64_t putdownSound;       // +0x120
    uint64_t keywords[5];        // +0x128
    uint64_t featuredItem;       // +0x150
    void*    properties;         // +0x158
    void*    extraData;          // +0x160
};

void    TESForm_LoadForm(TESKey* form, TESFile* file);
void    TESForm_SetInitialized(TESKey* form, uint32_t value);
int32_t TESFile_GetTESChunk(TESFile* file);
bool    TESFile_NextChunk(TESFile* file);
bool    TESFile_GetChunkData_uint(TESFile* file, void* buffer, uint32_t size);
void    TESForm_LoadVMData(TESKey* form, TESFile* file);
void    MemoryManager_AutoScrapBuffer_ctor_uint64(ScrapBuffer* buffer, uint32_t size, uint32_t align);
void    MemoryManager_AutoScrapBuffer_dtor(ScrapBuffer* buffer);
void    BGSMod_Template_Items_Load(void* objectTemplate, TESFile* file);
void    TESForm_LoadSoundTagComponent(TESKey* form, TESFile* file);
void    TESForm_LoadData(TESKey* form, TESFile* file, void* a, void* b);
void    BGSTypedFormValuePair_Load(void** properties, TESFile* file);
uint32_t BGSTypedFormValuePair_CountPairs(void* properties);
void    TESModel_LoadModelChunk(KeyModel* model, TESFile* file);
void    TESFullName_LoadFullNameChunk(TESFullName* fullName, TESFile* file);
void    TESTexture_LoadTextureChunk(TESTexture* icon, TESFile* file);
void    BGSMessageIcon_LoadMessageIcon(BGSMessageIcon* icon, TESFile* file);
void    BGSDestructibleObjectForm_LoadChunk(BGSDestructibleObjectForm* destructible, TESFile* file);
void    BGSKeywordForm_Load(uint64_t* keywords, TESFile* file);
void    MemoryManager_UpdateInitState(void* heap, uint32_t* state);
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

bool TESKey::TESObjectMISC_Load(TESFile* apFile)
{
    TESForm_LoadForm(this, apFile);
    TESForm_SetInitialized(this, 0);
    int32_t chunk = TESFile_GetTESChunk(apFile);
    while (chunk) {
        switch (chunk) {
        case 0x43444f4d:
            {
                float fval = 0;
                TESFile_GetChunkData_uint(apFile, &fval, 4);
                static_cast<KeyModel*>(this)->colorRemap = fval;
            }
            break;
        case 0x41544144:
            TESForm_LoadData(this, apFile, 0, 0);
            break;
        case 0x41505643:
            BGSTypedFormValuePair_Load(&properties, apFile);
            break;
        case 0x44444f4d: case 0x44534f4d: case 0x4c444f4d: case 0x54444f4d:
            TESModel_LoadModelChunk(this, apFile);
            break;
        case 0x44414d56:
            TESForm_LoadVMData(this, apFile);
            break;
        case 0x44494445:
            {
                ContextSave context(0x62);
                ScrapBuffer buffer;
                MemoryManager_AutoScrapBuffer_ctor_uint64(&buffer, apFile->chunkSize, 8);
                char* text = buffer.data;
                TESFile_GetChunkData_uint(apFile, text, apFile->chunkSize);
                SetFormEditorID(text);
                MemoryManager_AutoScrapBuffer_dtor(&buffer);
                context.Restore();
            }
            break;
        case 0x444d4946:
            {
                uint32_t id = 0;
                if (TESFile_GetChunkData_uint(apFile, &id, 4))
                    featuredItem = id;
            }
            break;
        case 0x444e424f:
            LoadBounds(apFile);
            break;
        case 0x4554424f:
        case 0x4c4d424f:
        case 0x544c424f:
            {
                void* objectTemplate = GetObjectTemplate();
                if (objectTemplate)
                    BGSMod_Template_Items_Load(objectTemplate, apFile);
            }
            break;
        case 0x4c4c5546:
            TESFullName_LoadFullNameChunk(this, apFile);
            break;
        case 0x4d414e59:
            {
                uint32_t id = 0;
                TESFile_GetChunkData_uint(apFile, &id, 4);
                pickupSound = id;
            }
            break;
        case 0x4d414e5a:
            {
                uint32_t id = 0;
                TESFile_GetChunkData_uint(apFile, &id, 4);
                putdownSound = id;
            }
            break;
        case 0x4e4f4349:
            TESTexture_LoadTextureChunk(this, apFile);
            break;
        case 0x4e525450:
            LoadPattern(apFile);
            break;
        case 0x4f43494d:
            BGSMessageIcon_LoadMessageIcon(this, apFile);
            break;
        case 0x50435453:
            TESForm_LoadSoundTagComponent(this, apFile);
            break;
        case 0x53444f4d:
            {
                uint32_t id = 0;
                TESFile_GetChunkData_uint(apFile, &id, 4);
                static_cast<KeyModel*>(this)->textureSwap = id;
            }
            break;
        case 0x434d4144: case 0x44545344: case 0x54534544:
            BGSDestructibleObjectForm_LoadChunk(this, apFile);
            break;
        case 0x58494443:
            {
                uint32_t size = BGSTypedFormValuePair_CountPairs(properties);
                if (size) {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    extraData = MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
                    TESFile_GetChunkData_uint(apFile, extraData, size);
                }
            }
            break;
        case 0x5a49534b:
            BGSKeywordForm_Load(keywords, apFile);
            break;
        default:
            LoadUnknownChunk(apFile, chunk);
            break;
        }
        if (!TESFile_NextChunk(apFile))
            break;
        chunk = TESFile_GetTESChunk(apFile);
    }
    return true;
}
}   // namespace ns_TESObjectMISC_Load

// @f4 0x140344c00  shared/tesforms/objects/TESObjectMISC.cpp:81
namespace ns_TESObjectMISC_InitItemImpl {
class TESFileArray;
class TESKey {
public:
    virtual ~TESKey();
    void TESObjectMISC_InitItemImpl();

    bool IsInitialized() const { return (formFlags & (1u << 3)) != 0; }
    bool UsesComponentValue() const { return (formFlags & (1u << 11)) != 0; }

private:
    TESFileArray* sourceFiles;
    uint32_t formFlags;
};

class TESValueForm;
class ComponentArray;

extern void BGSTypedFormValuePair_InitItem(ComponentArray** components, TESKey* owner);
extern int32_t TESObjectMISC_GetComponentsValue(TESKey* key);
extern void TESValueForm_SetFormValue(TESValueForm* form, int32_t value);
extern void TESForm_SetInitialized(TESKey* key, bool initialized);

void TESKey::TESObjectMISC_InitItemImpl()
{
    if (IsInitialized()) {
        return;
    }

    char* object = reinterpret_cast<char*>(this);
    ComponentArray** componentData = reinterpret_cast<ComponentArray**>(object + 0x158);
    BGSTypedFormValuePair_InitItem(componentData, this);
    if (UsesComponentValue()) {
        TESValueForm* valueForm = reinterpret_cast<TESValueForm*>(object + 0xC8);
        TESValueForm_SetFormValue(valueForm, TESObjectMISC_GetComponentsValue(this));
    }
    TESForm_SetInitialized(this, true);
}
}   // namespace ns_TESObjectMISC_InitItemImpl

// @f4 0x140344c60  shared/tesforms/objects/TESObjectMISC.cpp:175
namespace ns_TESObjectMISC_IsLockpick {
class TESFileArray;
class TESBoundObject : public TESObject {};
class TESObjectMISC : public TESBoundObject {
public:
    static bool IsLockpick(TESForm* form);
};

struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }
struct OBJ_REFR {
    NiPoint3A angle;
    NiPoint3A location;
    TESBoundObject* objectReference;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder,
    public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
    TESObjectCELL* pParentCell;
public:
    OBJ_REFR data;
};

extern TESObjectMISC* pLockpick;  // Lockpick base object.

// src: PC_PDB_2019 0x140344c60
bool TESObjectMISC::IsLockpick(TESForm* apForm)
{
    bool isLockpick = false;
    if (apForm) {
        if (apForm == pLockpick) {
            isLockpick = true;
        } else if (TESObjectREFR* reference = dynamic_cast<TESObjectREFR*>(apForm)) {
            if (reference->data.objectReference == pLockpick)
                isLockpick = true;
        }
    }
    return isLockpick;
}
}   // namespace ns_TESObjectMISC_IsLockpick

// @f4 0x140344ce0  shared/tesforms/objects/TESObjectMISC.cpp:238
namespace ns_TESObjectMISC_GetDisplayIndex {
class BGSComponent;         // src: PDB 1.10.155
struct ComponentDataArray;  // src: PDB 1.10.155: the form's component list

// TESObjectMISC: a misc item form.  src: PDB 1.10.155
class TESObjectMISC
{
public:
    unsigned __int8 GetDisplayIndex(BGSComponent* apComponent);

    char pad_0[0x158];
    ComponentDataArray* pComponentDataA;   // +0x158: component list of the form
    unsigned __int8* pDisplayIndexA;       // +0x160: one display index per component
};

// BGSTypedFormValuePair::FindIndexForForm  src: PDB 1.10.155
unsigned int BGSTypedFormValuePair_FindIndexForForm(BGSComponent* apComponent, ComponentDataArray* apComponentData);

// Returns the display index stored for the component, or 0 when the form has none.
unsigned __int8 TESObjectMISC::GetDisplayIndex(BGSComponent* apComponent)
{
    if (apComponent != nullptr)
    {
        unsigned int index = BGSTypedFormValuePair_FindIndexForForm(apComponent, this->pComponentDataA);
        if (index != 0xFFFFFFFF)
        {
            unsigned __int8* pDisplayIndexA = this->pDisplayIndexA;
            if (pDisplayIndexA != nullptr)
            {
                return pDisplayIndexA[index];
            }
        }
    }
    return 0;
}
}   // namespace ns_TESObjectMISC_GetDisplayIndex

// @f4 0x140344d30  shared/tesforms/objects/TESObjectMISC.cpp:254
// TESObjectMISC_GetDefaultKeyword: the pointer at +0x778 of the object BSTSingletonImplicit_BGSDefaultObjectManager_QInstance returns.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t unk400;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint64_t unk428;  // 428
    uint64_t unk430;  // 430
    uint64_t unk438;  // 438
    uint64_t unk440;  // 440
    uint64_t unk448;  // 448
    uint64_t unk450;  // 450
    uint64_t unk458;  // 458
    uint64_t unk460;  // 460
    uint64_t unk468;  // 468
    uint64_t unk470;  // 470
    uint64_t unk478;  // 478
    uint64_t unk480;  // 480
    uint64_t unk488;  // 488
    uint64_t unk490;  // 490
    uint64_t unk498;  // 498
    uint64_t unk4A0;  // 4A0
    uint64_t unk4A8;  // 4A8
    uint64_t unk4B0;  // 4B0
    uint64_t unk4B8;  // 4B8
    uint64_t unk4C0;  // 4C0
    uint64_t unk4C8;  // 4C8
    uint64_t unk4D0;  // 4D0
    uint64_t unk4D8;  // 4D8
    uint64_t unk4E0;  // 4E0
    uint64_t unk4E8;  // 4E8
    uint64_t unk4F0;  // 4F0
    uint64_t unk4F8;  // 4F8
    uint64_t unk500;  // 500
    uint64_t unk508;  // 508
    uint64_t unk510;  // 510
    uint64_t unk518;  // 518
    uint64_t unk520;  // 520
    uint64_t unk528;  // 528
    uint64_t unk530;  // 530
    uint64_t unk538;  // 538
    uint64_t unk540;  // 540
    uint64_t unk548;  // 548
    uint64_t unk550;  // 550
    uint64_t unk558;  // 558
    uint64_t unk560;  // 560
    uint64_t unk568;  // 568
    uint64_t unk570;  // 570
    uint64_t unk578;  // 578
    uint64_t unk580;  // 580
    uint64_t unk588;  // 588
    uint64_t unk590;  // 590
    uint64_t unk598;  // 598
    uint64_t unk5A0;  // 5A0
    uint64_t unk5A8;  // 5A8
    uint64_t unk5B0;  // 5B0
    uint64_t unk5B8;  // 5B8
    uint64_t unk5C0;  // 5C0
    uint64_t unk5C8;  // 5C8
    uint64_t unk5D0;  // 5D0
    uint64_t unk5D8;  // 5D8
    uint64_t unk5E0;  // 5E0
    uint64_t unk5E8;  // 5E8
    uint64_t unk5F0;  // 5F0
    uint64_t unk5F8;  // 5F8
    uint64_t unk600;  // 600
    uint64_t unk608;  // 608
    uint64_t unk610;  // 610
    uint64_t unk618;  // 618
    uint64_t unk620;  // 620
    uint64_t unk628;  // 628
    uint64_t unk630;  // 630
    uint64_t unk638;  // 638
    uint64_t unk640;  // 640
    uint64_t unk648;  // 648
    uint64_t unk650;  // 650
    uint64_t unk658;  // 658
    uint64_t unk660;  // 660
    uint64_t unk668;  // 668
    uint64_t unk670;  // 670
    uint64_t unk678;  // 678
    uint64_t unk680;  // 680
    uint64_t unk688;  // 688
    uint64_t unk690;  // 690
    uint64_t unk698;  // 698
    uint64_t unk6A0;  // 6A0
    uint64_t unk6A8;  // 6A8
    uint64_t unk6B0;  // 6B0
    uint64_t unk6B8;  // 6B8
    uint64_t unk6C0;  // 6C0
    uint64_t unk6C8;  // 6C8
    uint64_t unk6D0;  // 6D0
    uint64_t unk6D8;  // 6D8
    uint64_t unk6E0;  // 6E0
    uint64_t unk6E8;  // 6E8
    uint64_t unk6F0;  // 6F0
    uint64_t unk6F8;  // 6F8
    uint64_t unk700;  // 700
    uint64_t unk708;  // 708
    uint64_t unk710;  // 710
    uint64_t unk718;  // 718
    uint64_t unk720;  // 720
    uint64_t unk728;  // 728
    uint64_t unk730;  // 730
    uint64_t unk738;  // 738
    uint64_t unk740;  // 740
    uint64_t unk748;  // 748
    uint64_t unk750;  // 750
    uint64_t unk758;  // 758
    uint64_t unk760;  // 760
    uint64_t unk768;  // 768
    uint64_t unk770;  // 770
    void*    value;  // 778
};

Inner* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();

void* TESObjectMISC_GetDefaultKeyword()
{
    return BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->value;
}

// @f4 0x140344d50  shared/tesforms/objects/TESObjectMISC.cpp:199
namespace ns_TESObjectMISC_SaveGame {
// Saves a misc item form for a save game: the form's own state, then its value component.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; the bases and their offsets after CommonLibF4
// TESBoundObjects.h and FormComponents.h.

class TESForm
{
public:
    virtual ~TESForm();
    void SaveGame(BGSSaveFormBuffer* buffer);   // TESForm::SaveGame (src: CommonLibF4 TESForms.h, slot 11)

    unsigned char unknown008[0x18];
};

class TESBoundObject : public TESForm
{
public:
    unsigned char unknown020[0x48];
};




class TESValueForm
{
public:
    virtual ~TESValueForm();
    void SaveGame(BGSSaveFormBuffer* buffer);

    unsigned char unknown008[0x8];
};

// src: RTTI (TESObjectMISC)
class TESObjectMISC :
    public TESBoundObject,
    public TESFullName,
    public BGSModelMaterialSwap,
    public TESIcon,
    public TESValueForm
{
public:
    void SaveGame(BGSSaveFormBuffer* buffer);
};

void TESObjectMISC::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    TESForm::SaveGame(apSaveGameBuffer);
    TESValueForm::SaveGame(apSaveGameBuffer);
}
}   // namespace ns_TESObjectMISC_SaveGame

// @f4 0x140344d90  shared/tesforms/objects/TESObjectMISC.cpp:207
struct Arg;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0xc8.  src: reasoned name
struct Owner {
    char unknown000[0xc8];
    Member member;

    void TESObjectMISC_LoadGame(Arg* arg);
};

void TESForm_LoadGame(Owner* owner, Arg* arg);
void TESValueForm_LoadGame(Member* member, Arg* arg);

// Lets the object and then its member handle the argument.
void Owner::TESObjectMISC_LoadGame(Arg* arg)
{
    TESForm_LoadGame(this, arg);
    TESValueForm_LoadGame(&member, arg);
}

// @f4 0x140344dd0  shared/tesforms/objects/TESObjectMISC.cpp:217
namespace ns_TESObjectMISC_GetDefaultMod {
// src: PC_PDB_2019 0x140344dd0
// Shared/TESForms/Objects/TESObjectMISC.cpp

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
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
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
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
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

// TESForm, only the members these functions read.  src: modding community (layout)
class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();

    static TESForm* GetFormByNumericID(unsigned int auiFormID);

    unsigned int GetFormID() const { return uiFormID; }
    bool GetFormFlag7() const { return ((uiFormFlags >> 7) & 1) != 0; }  // the flag bit 7 (meaning not known)

    TESFileArray* pSourceFiles;
    unsigned int uiFormFlags;
    unsigned int uiFormID;
    unsigned short usInGameFormFlags;
    unsigned char cFormType;
};

namespace BGSMod
{
    namespace Attachment
    {
        class Mod;
    }
}

class TESObjectMISC : public TESForm
{
public:
    BGSMod::Attachment::Mod* GetDefaultMod() const;
};

// the default mod of each loose-mod misc item, by form ID
extern BSTHashMap<unsigned int, BGSMod::Attachment::Mod*, BSTDefaultScatterTable> DefaultModMap;

BGSMod::Attachment::Mod* TESObjectMISC::GetDefaultMod() const
{
    BGSMod::Attachment::Mod* pMod = 0;
    if (cFormType == 0x23 && GetFormFlag7())
        DefaultModMap.GetValue(GetFormID(), pMod);
    return pMod;
}
}   // namespace ns_TESObjectMISC_GetDefaultMod

// @f4 0x140344e80  shared/tesforms/objects/TESObjectMISC.cpp:227
namespace ns_TESObjectMISC_SetDefaultMod {
// Global lookup table and its key.  src: reasoned name
extern "C" char DefaultModMap_at_8[];
extern "C" void* DefaultModMap_pTable;

// Builds a lookup key from the object's id.  src: reasoned name
void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t id, uint32_t mode);

// Looks the object up in the table.  src: reasoned name
bool BSTScatterTableKernel_SetAt_BGSMod_Attachment_Mod_NoOpPreviousValueFunctor(void* table, void* key, uint32_t id, uint32_t* value,
                   void** arg, uint32_t* outB);

// Advances the table to the next entry.  src: reasoned name
void BSTScatterTableBase_Rehash_uint_BGSMod_Attachment_Mod(void* table);

// One 32-bit lookup field.  src: reasoned name
struct LookupField {
    volatile uint32_t value;
    uint32_t pad;
};

// Object that feeds ids into the lookup table.  src: reasoned name
struct TESObjectMISC {
    char pad000[0x10];
    uint32_t iFormFlags;   // +0x10
    uint32_t iFormID;      // +0x14
    char pad018[2];
    uint8_t cFormType;     // +0x1a
    void SetDefaultMod(void* arg);
};

// Feeds the object's id into the table until the table accepts it.  src: reasoned name
void TESObjectMISC::SetDefaultMod(void* apMod)
{
    if (cFormType != 0x23)
        return;
    bool enabled = ((iFormFlags >> 7) & 1) != 0;
    if (!enabled)
        return;
    if (!apMod)
        return;

    uint32_t outB;
    uint32_t id = iFormID;
    LookupField value;
    LookupField key;
    value.value = id;
    BSCRC32_GenerateCRC_2((uint32_t*)&key.value, id, 0);
    uint32_t lookupKey = key.value;
    while (!BSTScatterTableKernel_SetAt_BGSMod_Attachment_Mod_NoOpPreviousValueFunctor(DefaultModMap_at_8, DefaultModMap_pTable, lookupKey,
                          (uint32_t*)&value.value, &apMod, &outB))
        BSTScatterTableBase_Rehash_uint_BGSMod_Attachment_Mod(DefaultModMap_at_8);
}
}   // namespace ns_TESObjectMISC_SetDefaultMod

// @f4 0x140344f50  shared/tesforms/objects/TESObjectMISC.cpp:261
namespace ns_TESObjectMISC_GetComponentsValue {
class TESObjectMISC;
// TESForm: base form type // src: PDB 1.10.155
struct TESForm
{
    char pad_0[0x1a];
    unsigned __int8 formType;     // offset 0x1a
    char pad_1b[0x65];
    unsigned int value;           // offset 0x80
};

// BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal> // src: PDB 1.10.155
// 16 bytes: 8-byte form pointer + 4-byte value + 4 bytes padding
struct ComponentTuple
{
    TESForm* pForm;       // offset 0
    int componentValue;   // offset 8
};

// BSTArray<ComponentTuple, BSTArrayHeapAllocator> // src: PDB 1.10.155
struct ComponentArray : BSTArrayHeapAllocator, BSTArrayBase
{
    ComponentTuple* Items() { return (ComponentTuple*)this->data; }
};

// TESObjectMISC::GetComponentsValue // src: PDB 1.10.155
// Returns the sum of component values where the form's type is 8.
unsigned int __fastcall TESObjectMISC_GetComponentsValue(const TESObjectMISC* thisPtr)
{
    ComponentArray* pComponentDataA = *(ComponentArray* *)&((fields::TESObjectMISC *)thisPtr)->pComponentDataA;
    unsigned int result = 0;

    if (pComponentDataA != nullptr)
    {
        unsigned int iSize = pComponentDataA->size;
        ComponentTuple* pBuffer = (iSize == 0) ? nullptr : pComponentDataA->Items();
        ComponentTuple* pEnd;
        if (iSize == 0)
        {
            pEnd = nullptr;
        }
        else
        {
            pEnd = pComponentDataA->Items() + iSize;
        }

        for (; pBuffer != pEnd; ++pBuffer)
        {
            TESForm* pForm = pBuffer->pForm;
            if (pForm != nullptr && pForm->formType == 8)
            {
                result += pBuffer->componentValue * pForm->value;
            }
        }
    }
    return result;
}
}   // namespace ns_TESObjectMISC_GetComponentsValue

// @f4 0x140344fc0  shared/tesforms/objects/TESObjectMISC.cpp:38
namespace ns_GetComponentsMISC {
class BaseFormComponent;
class TESForm;
extern "C" void* GetComponentsMISC(TESForm* apForm, uint32_t auiType)
{
    if (auiType == 0x4d494546)
    {
        if (apForm != nullptr)
        {
            return reinterpret_cast<uint8_t*>(apForm) + 0x148;
        }
    }
    return nullptr;
}
}   // namespace ns_GetComponentsMISC

// @f4 0x140344fe0  shared/tesforms/objects/TESObjectMISC.cpp:269
void* TESObjectMISC_lambda_caf8147c_ctor(void** self, void* value) { *self = value; return self; }

// @f4 0x140344ff0  shared/tesforms/objects/TESObjectMISC.cpp:264
uint32_t TESObjectMISC_lambda_caf8147c_operator_call(uint64_t self, uint64_t apForm, uint64_t auiCount)
{
    if (apForm == 0) {
        return 1;
    }
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(apForm + 0x1a);
    if (value1 != 8) {
        return 1;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(apForm + 0x80);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self);
    *reinterpret_cast<uint32_t*>(value3) = (*reinterpret_cast<const uint32_t*>(value3) + (value2 * static_cast<uint32_t>(auiCount)));
    return 1;
}

// @f4 0x140345020  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* TESObjectMISC_lambda_baf34b6d_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x140345030  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESObjectMISC_lambda_baf34b6d_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESObjectMISC_lambda_baf34b6d_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESObjectMISC_lambda_baf34b6d_operator_call

// @f4 0x1403450b0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESObjectMISC_lambda_ad4efa00_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESObjectMISC_lambda_ad4efa00_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESObjectMISC_lambda_ad4efa00_operator_call

// @f4 0x140345140  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectMISC_lambda_7d4c0776_operator_call {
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

bool TESObjectMISC_lambda_7d4c0776_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESObjectMISC_lambda_7d4c0776_operator_call

// @f4 0x140345190  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectMISC_lambda_7d4c0776_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESObjectMISC_lambda_7d4c0776_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_TESObjectMISC_lambda_7d4c0776_helper_func_cdecl

// @f4 0x140345210  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESObjectMISC_lambda_d29d5df3_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}

// @f4 0x140345230  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectMISC_lambda_d29d5df3_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool TESObjectMISC_lambda_d29d5df3_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESObjectMISC_lambda_d29d5df3_helper_func_cdecl

// @f4 0x1403452c0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSMod_Attachment_TESObjectMISC {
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
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSMod_Attachment_TESObjectMISC(TableHeader* table, TableEntry* apTable, uint32_t auiHashValue, const uint32_t* aKey, void** aValue)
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSMod_Attachment_TESObjectMISC

// @f4 0x140345330  bscore/BSTScatterTable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_KillTable_uint_BGSMod_Attachment_Mod {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

void BSTScatterTableBase_KillTable_uint_BGSMod_Attachment_Mod(unsigned char* table, void (*aFunctor)(void* key, void* value), bool abFreeMemory)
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
}   // namespace ns_BSTScatterTableBase_KillTable_uint_BGSMod_Attachment_Mod
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1403453f0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BGSMod_Attachment_Mod_NoOpPreviousValueFunctor {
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_uint_BGSMod_Attachment_Mod(HashTable* table, HashEntry* entries);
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
bool BSTScatterTableKernel_SetAt_BGSMod_Attachment_Mod_NoOpPreviousValueFunctor(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const uintptr_t* aValue)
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
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_uint_BGSMod_Attachment_Mod(table, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSMod_Attachment_Mod_NoOpPreviousValueFunctor

// @f4 0x140345560  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BGSMod_TESObjectMISC {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BGSMod_Attachment_Mod_NoOpPreviousValueFunctor(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_uint_BGSMod_Attachment_Mod(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BGSMod_TESObjectMISC(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BGSMod_Attachment_Mod_NoOpPreviousValueFunctor(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_uint_BGSMod_Attachment_Mod(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BGSMod_TESObjectMISC

// @f4 0x1403456f0  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_TESObjectMISC_35_ctor {
class TESObjectMISC;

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
ConcreteFormFactory<TESObjectMISC, 35>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(35, this);
}
}   // namespace ns_ConcreteFormFactory_TESObjectMISC_35_ctor

// @f4 0x1403457a0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_uint_BGSMod_Attachment_Mod {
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

void BSTScatterTableKernel_NoOpFunctor_uint_BGSMod_Attachment_Mod(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_uint_BGSMod_Attachment_Mod(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_uint_BGSMod_Attachment_Mod(entry, &entry->owner);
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
}   // namespace ns_BSTScatterTableBase_dtor_uint_BGSMod_Attachment_Mod

// @f4 0x140345890  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_TESObjectMISC_35_dtor {
class TESObjectMISC;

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
ConcreteFormFactory<TESObjectMISC, 35>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(35);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_TESObjectMISC_35_dtor

// @f4 0x140345924
namespace ns_TESObjectMISC_vector_deleting_dtor {
struct TESObjectMISCPrimaryBase {
    virtual ~TESObjectMISCPrimaryBase();
    char pad[0x60];
};

struct TESObjectMISCSecondaryBase {
    virtual ~TESObjectMISCSecondaryBase();
};

class TESObjectMISC : public TESObjectMISCPrimaryBase, public TESObjectMISCSecondaryBase {
public:
    // src: RTTI 0x140345924
    virtual ~TESObjectMISC();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<TESObjectMISC>();
}   // namespace ns_TESObjectMISC_vector_deleting_dtor

// @f4 0x140345930
namespace ns_TESObjectMISC_vector_deleting_dtor_2 {
// src: modding community, bound object components and their layout
namespace BGSMod {
namespace Template {
    class Item;
    class Items : public BaseFormComponent
    {
    public:
        Item* items;
        unsigned int size;
        unsigned int defaultIndex;
    };
}
}


class BGSSoundTagComponent : public BaseFormComponent
{
public:
    BGSSoundTagSet* tagSet;
};

class TESBoundObject : public TESForm
{
public:
    struct Bound
    {
        int16_t x, y, z;
    };

    Bound minimum;
    Bound maximum;
    BGSMod::Template::Items objectTemplate;
    BGSPreviewTransform previewTransform;
    BGSSoundTagComponent soundTag;
};



// src: reasoned layout of the portion preceding the model base.
// Only the model component needs a secondary vtable here.
struct MiscObjectPrefix : TESBoundObject
{
    TESFullName name;
};

// src: RTTI TESObjectMISC
class TESObjectMISC : public MiscObjectPrefix, public BGSModelMaterialSwap
{
public:
    virtual ~TESObjectMISC();
};

// src: PC_PDB_2019 0x1403444d0
// The virtual destructor provides the model base's deleting destructor thunk.
TESObjectMISC::~TESObjectMISC()
{}
}   // namespace ns_TESObjectMISC_vector_deleting_dtor_2

// @f4 0x140345980
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSMod_Attachment_Mod_BSTScatterTableDefaultKVStorage {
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

// BSTScatterTableEntry<uint, BGSMod::Attachment::Mod*>: one slot of the hash table.
struct UintBGSMod_Attachment_ModEntry {
    uint32_t key;
    void* value;
    UintBGSMod_Attachment_ModEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintBGSMod_Attachment_ModEntry* BSTScatterTableEntry_scalar_deleting_dtor_BGSMod_Attachment_Mod_BSTScatterTableDefaultKVStorage(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintBGSMod_Attachment_ModEntry* UintBGSMod_Attachment_ModEntry::BSTScatterTableEntry_scalar_deleting_dtor_BGSMod_Attachment_Mod_BSTScatterTableDefaultKVStorage(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSMod_Attachment_Mod_BSTScatterTableDefaultKVStorage

// @f4 0x1403459d0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_TESObjectMISC_35_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESObjectMISC;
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

ConcreteFormFactory<TESObjectMISC, 35>* ConcreteFormFactory_TESObjectMISC_35_scalar_deleting_dtor(ConcreteFormFactory<TESObjectMISC, 35>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESObjectMISC, 35>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_TESObjectMISC_35_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140345a40
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_TESObjectMISC_35_7_1_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESObjectMISC;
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

ConcreteFormFactory<TESObjectMISC, 35>* ConcreteObjectFormFactory_TESObjectMISC_35_7_1_scalar_deleting_dtor(ConcreteFormFactory<TESObjectMISC, 35>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESObjectMISC, 35>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_TESObjectMISC_35_7_1_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140345ab0
namespace ns_TESObjectMISC_scalar_deleting_dtor {
struct TESObjectMISC { uint8_t unknown0[8]; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void TESObjectMISC_dtor(TESObjectMISC* self);

// Runs the base destructor and optionally returns the object to the cache.
TESObjectMISC* TESObjectMISC_scalar_deleting_dtor(TESObjectMISC* self, int flag)
{
    TESObjectMISC_dtor(self);
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_TESObjectMISC_scalar_deleting_dtor

// @f4 0x140345b10  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSMod_Attachment_Mod_BSTScatterTableDefaultKVStorage {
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

// BSTScatterTableEntry<uint, BGSMod::Attachment::Mod*>: one slot of the hash table.
struct UintBGSMod_Attachment_ModEntry {
    uint32_t key;
    void* value;
    UintBGSMod_Attachment_ModEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint, BGSMod::Attachment::Mod*>>
struct UintBGSMod_Attachment_ModEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_BGSMod_Attachment_Mod_BSTScatterTableDefaultKVStorage(uint32_t count);
};

// Allocates the entry block for count entries.
void* UintBGSMod_Attachment_ModEntryAllocator::BSTScatterTableHeapAllocator_Allocate_BGSMod_Attachment_Mod_BSTScatterTableDefaultKVStorage(uint32_t auiCount)
{
    return GetMemoryManager().MemoryManager_Allocate(auiCount * sizeof(UintBGSMod_Attachment_ModEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSMod_Attachment_Mod_BSTScatterTableDefaultKVStorage

// @f4 0x140345b80  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_TESObjectMISC_35_Create {
class MemoryManager;
class TESObjectMISC;
enum class ENUM_FORM_ID : int;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESObjectMISC* TESObjectMISC_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESObjectMISC, static_cast<ENUM_FORM_ID>(35)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESObjectMISC* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESObjectMISC* ConcreteFormFactory<TESObjectMISC, static_cast<ENUM_FORM_ID>(35)>::DoCreate()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t formSize = 0x168;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, formSize, 0, false);
    if (storage) {
        return TESObjectMISC_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_TESObjectMISC_35_Create

// @f4 0x140345bd0  bscore/BSTScatterTable.h:1666
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_uint_BGSMod_Attachment_Mod(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}

// @f4 0x140345c30  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSMod_Attachment_TESObjectMISC_2 {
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

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSMod_Attachment_TESObjectMISC_2(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSMod_Attachment_TESObjectMISC_2(TableEntry* apTable, uint32_t aHashValue, const uint32_t& aKey) const {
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSMod_Attachment_TESObjectMISC_2

// @f4 0x140345c90  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_uint_BGSMod_Attachment_Mod {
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
bool BSTScatterTableBase_GetAtImpl_BGSMod_Attachment(HashTable* table, const uint32_t* aKey, uint64_t* aValue)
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
}   // namespace ns_BSTScatterTableBase_GetAtImpl_uint_BGSMod_Attachment_Mod

// @f4 0x140345d20  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_TESObjectMISC_35_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESObjectMISC factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESObjectMISCFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x23);
}
}   // namespace ns_ConcreteFormFactory_TESObjectMISC_35_GetFormID

// @f4 0x140345d30  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_TESObjectMISC_35_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_TESObjectMISC_35_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_TESObjectMISC_35_GetFormName

// @f4 0x140345d40  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_uint_BGSMod_Attachment_Mod {
// BSTScatterTableEntry<uint, BGSMod::Attachment::Mod*>: one slot of the hash table.
struct UintBGSMod_Attachment_ModEntry {
    uint32_t key;
    void* value;
    UintBGSMod_Attachment_ModEntry* next;
};

// BSTScatterTableKernel for keys uint and values BGSMod::Attachment::Mod*: the counts of a hash table.
struct UintBGSMod_Attachment_ModEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBGSMod_Attachment_ModEntry* BSTScatterTableKernel_GetNewEntry_uint_BGSMod_Attachment_Mod(UintBGSMod_Attachment_ModEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBGSMod_Attachment_ModEntry* UintBGSMod_Attachment_ModEntryKernel::BSTScatterTableKernel_GetNewEntry_uint_BGSMod_Attachment_Mod(UintBGSMod_Attachment_ModEntry* apTable)
{
    UintBGSMod_Attachment_ModEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_uint_BGSMod_Attachment_Mod

// @f4 0x140345da0  shared/formcomponents/TESForm.h:235
namespace ns_ConcreteObjectFormFactory_TESObjectMISC_35_7_1_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESObjectMISC factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESObjectMISCFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x1);
}
}   // namespace ns_ConcreteObjectFormFactory_TESObjectMISC_35_7_1_GetObjectCategory

// @f4 0x140345db0  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_TESObjectMISC_35_7_1_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_TESObjectMISC_35_7_1_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_TESObjectMISC_35_7_1_GetObjectName

// @f4 0x140345dc0  shared/formcomponents/TESForm.h:234
namespace ns_ConcreteObjectFormFactory_TESObjectMISC_35_7_1_GetObjectType {
class TESObjectMISC;

template <class Form, unsigned FormType, unsigned ObjectType, unsigned ObjectCategory>
class ConcreteObjectFormFactory;

template <>
class ConcreteObjectFormFactory<TESObjectMISC, 35, 7, 1> {
public:
    virtual unsigned GetObjectType() const;
};

unsigned ConcreteObjectFormFactory<TESObjectMISC, 35, 7, 1>::GetObjectType() const
{
    return OBJECT_MISCITEM;
}
}   // namespace ns_ConcreteObjectFormFactory_TESObjectMISC_35_7_1_GetObjectType

// @f4 0x140345dd0  bscore/BSTScatterTable.h:217
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_BGSMod_Attachment_TESObjectMISC(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}

// @f4 0x140345df0  bscore/BSTScatterTable.h:215
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_BGSMod_Attachment_TESObjectMISC_2(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}

// @f4 0x140345e10  bscore/BSTScatterTable.h:213
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_BGSMod(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}

// @f4 0x140345e20  bscore/BSTScatterTable.h:701
struct ArrayObject
{
    int32_t unk0;
    int32_t count;
};

void BSTScatterTableKernel_InitializeTable_BGSMod(ArrayObject* obj, void** data)
{
    if (!data)
        return;
    if (obj->count == 0)
        return;

    void** p = (void**)((uint8_t*)data + 0x10);
    int count = obj->count;
    while (count--)
    {
        *p = nullptr;
        p = (void**)((uint8_t*)p + 0x18);
    }
}

// @f4 0x140345e40  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_uint_BGSMod_Attachment_Mod {
void BSTScatterTableKernel_NoOpFunctor_uint_BGSMod_Attachment_Mod()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_uint_BGSMod_Attachment_Mod

// @f4 0x140345e50  bscore/BSTScatterTable.h:1615
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_unsigned_int_BGSMod_Attachment_Mod_QKey(void* self) { return self; }

// @f4 0x140345e60  bscore/BSTScatterTable.h:77
// Returns the object itself.
void* BSTScatterTableEntry_QKey_BGSMod_Attachment(void* self) { return self; }

// @f4 0x140345e70  bscore/BSTScatterTable.h:163
// src: reasoned name

extern unsigned char BSTScatterTableKernel_deadbeef_BGSMod_Attachment[];

void* BSTScatterTableKernel_QTerminatorAddr_BGSMod_Attachment()
{
    return BSTScatterTableKernel_deadbeef_BGSMod_Attachment;
}

// @f4 0x140345e80  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSMod_Attachment {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_BGSMod_Attachment(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSMod_Attachment

// @f4 0x140345e90  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BGSMod_Attachment {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BGSMod_Attachment(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BGSMod_Attachment

// @f4 0x140345ea0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_uint_BGSMod_Attachment_Mod {
struct MemoryManager;
extern "C" void  MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
extern "C" void  MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
extern "C" void  BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" uint32_t      MemoryManager_Instance_uiinitFence;

struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};


struct BSTScatterTable;
extern "C" void BSTScatterTableKernel_SetAt_BGSMod_Attachment_Mod_BSTScatterTableHeapAllocator(
    BSTScatterTable*   table,
    ScatterTableEntry* entries,
    uint32_t           hash,
    ScatterTableEntry* sourceEntry);

struct BSTScatterTable {
    uint32_t                 tableFlags;
    uint32_t                 capacity;
    uint32_t                 freeCount;
    uint32_t                 lastFree;
    const ScatterTableEntry* sentinel;
    uint64_t                 allocatorTag;
    ScatterTableEntry*       entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_uint_BGSMod_Attachment_Mod();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_uint_BGSMod_Attachment_Mod() {
    uint32_t           oldCapacity = capacity;
    ScatterTableEntry* oldEntries  = entries;
    uint32_t           newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterTableEntry* newEntries = static_cast<ScatterTableEntry*>(MemoryManager_Allocate(
        MemoryManager::GetSingleton(),
        static_cast<size_t>(newCapacity) * sizeof(ScatterTableEntry),
        0,
        false));
    capacity  = newCapacity;
    freeCount = newCapacity;
    entries   = newEntries;
    lastFree  = newCapacity;

    if (newEntries) {
        ScatterTableEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterTableEntry* entry     = oldEntries;
        uint32_t           remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BGSMod_Attachment_Mod_BSTScatterTableHeapAllocator(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_uint_BGSMod_Attachment_Mod

// @f4 0x140345fc0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BGSMod_Attachment_Mod_BSTScatterTableHeapAllocator {

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_uint_BGSMod_Attachment_Mod(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BGSMod_Attachment_Mod_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_uint_BGSMod_Attachment_Mod(table, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSMod_Attachment_Mod_BSTScatterTableHeapAllocator

// @f4 0x140346110  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BGSMod_TESObjectMISC_2 {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSMod_Attachment_Mod_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_uint_BGSMod_Attachment_Mod(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BGSMod_TESObjectMISC_2(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BGSMod_Attachment_Mod_NoOpPreviousValueFunctor(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_uint_BGSMod_Attachment_Mod(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BGSMod_TESObjectMISC_2

// @f4 0x1429c63f0  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectMISC();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectMISC()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectMISC);
}

// @f4 0x1429c6400  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectMISC {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectMISC();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectMISC()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectMISC);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectMISC

// @f4 0x1429c6410  shared/tesforms/objects/TESObjectMISC.cpp:51
namespace ns_init_DefaultModMap {
void atexit_DefaultModMap();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_DefaultModMap()
{
    atexit_atonexit(atexit_DefaultModMap);
}
}   // namespace ns_init_DefaultModMap

// @f4 0x1429c6420  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_TESObjectMISC[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESObjectMISC()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESObjectMISC, 0);
}

// @f4 0x1429c6430  shared/tesforms/objects/TESObjectMISC.cpp:49
extern unsigned char MISCregister[];
void RegisterComponentAccessFunction_ctor(void*, unsigned char, void (*)());
void GetComponentsMISC();

void init_MISCregister()
{
    RegisterComponentAccessFunction_ctor(MISCregister, 0x23, GetComponentsMISC);
}

// @f4 0x1429c6450  shared/tesforms/objects/TESObjectMISC.cpp:48
namespace ns_init_sMiscItemFactory {
extern void* sMiscItemFactory;
extern void* ConcreteObjectFormFactory_TESObjectMISC_35_7_1_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sMiscItemFactory();
int atexit_atonexit(void (*apFunc)());

void init_sMiscItemFactory()
{
	IFormFactory_RegisterFormFactory(0x23, &sMiscItemFactory);
	sMiscItemFactory = ConcreteObjectFormFactory_TESObjectMISC_35_7_1_vftable;
	atexit_atonexit(atexit_sMiscItemFactory);
}
}   // namespace ns_init_sMiscItemFactory

// @f4 0x142b65550
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectMISC {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectMISC()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectMISC

// @f4 0x142b65560
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectMISC {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectMISC()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectMISC

// @f4 0x142b65570
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DefaultModMap_at_8;
void BSTScatterTableBase_dtor_uint_BGSMod_Attachment_Mod(void *object);

void atexit_DefaultModMap() { BSTScatterTableBase_dtor_uint_BGSMod_Attachment_Mod(&DefaultModMap_at_8); }
